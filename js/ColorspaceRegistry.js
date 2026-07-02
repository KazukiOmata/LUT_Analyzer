/**
 * ColorspaceRegistry — Extensible gamut and transfer-curve registry.
 *
 * Architecture:
 *   - All 3×3 matrices are stored as 9-element row-major arrays in
 *     column-vector (standard) convention: result = M × v
 *     i.e. result[0] = M[0]*v[0] + M[1]*v[1] + M[2]*v[2]
 *
 *   - Gamut matrices map linear RGB → linear RGB (src primaries → dst primaries).
 *     CAT (Bradford) is applied automatically when white points differ.
 *
 *   - Transfer curve functions:
 *       decode(v) : encoded signal  → linear light  (EOTF / log-to-lin)
 *       encode(v) : linear light    → encoded signal (OETF / lin-to-log)
 *
 * Extending at runtime:
 *   ColorspaceRegistry.registerGamut('My Gamut', { rx,ry,gx,gy,bx,by, wp:[wx,wy] });
 *   ColorspaceRegistry.registerTransfer('My Log', decodeFunc, encodeFunc);
 *
 * Math references:
 *   Gamut matrix : IEC/ISO colour primaries → XYZ NPM computation
 *   Bradford CAT : ACES specification (calculate_cat_matrix)
 *   Transfer curves: KO_CST.h (DaVinci Resolve DCTL reference)
 */
const ColorspaceRegistry = (() => {
  'use strict';

  // ── 3×3 matrix utilities (row-major, column-vector convention) ─────────────

  /** M × v  (matrix × column-vector) */
  function mv(M, v) {
    return [
      M[0]*v[0] + M[1]*v[1] + M[2]*v[2],
      M[3]*v[0] + M[4]*v[1] + M[5]*v[2],
      M[6]*v[0] + M[7]*v[1] + M[8]*v[2],
    ];
  }

  /** A × B  (matrix × matrix) */
  function mm(A, B) {
    const r = [0,0,0, 0,0,0, 0,0,0];
    for (let i = 0; i < 3; i++)
      for (let j = 0; j < 3; j++)
        for (let k = 0; k < 3; k++)
          r[i*3+j] += A[i*3+k] * B[k*3+j];
    return r;
  }

  /** Invert 3×3 matrix (Cramer's rule) */
  function inv(M) {
    const [a,b,c, d,e,f, g,h,i_] = M;
    const det = a*(e*i_-f*h) - b*(d*i_-f*g) + c*(d*h-e*g);
    const t = 1 / det;
    return [
      (e*i_-f*h)*t, (c*h-b*i_)*t, (b*f-c*e)*t,
      (f*g-d*i_)*t, (a*i_-c*g)*t, (c*d-a*f)*t,
      (d*h-e*g)*t,  (b*g-a*h)*t,  (a*e-b*d)*t,
    ];
  }

  // ── Normalized Primary Matrix (NPM) ────────────────────────────────────────

  /**
   * Compute RGB→XYZ NPM from CIE xy chromaticities.
   * Returns a 9-element row-major matrix for use with column-vector multiplication.
   * @param {{ rx,ry,gx,gy,bx,by,wx,wy }} p  CIE xy of primaries + white point
   */
  function computeNPM({ rx, ry, gx, gy, bx, by, wx, wy }) {
    // Primary xyz (z derived from x+y+z=1)
    const rz = 1-rx-ry, gz = 1-gx-gy, bz = 1-bx-by;
    // Column-vector matrix: columns = primary XYZ triplets
    const Mc = [rx, gx, bx,  ry, gy, by,  rz, gz, bz];
    // White point XYZ (Y=1)
    const W = [wx/wy, 1, (1-wx-wy)/wy];
    // Solve Mc × s = W  →  s = Mc⁻¹ × W
    const s = mv(inv(Mc), W);
    // NPM = Mc × diag(s)  — scale each column by its coefficient
    return [
      Mc[0]*s[0], Mc[1]*s[1], Mc[2]*s[2],
      Mc[3]*s[0], Mc[4]*s[1], Mc[5]*s[2],
      Mc[6]*s[0], Mc[7]*s[1], Mc[8]*s[2],
    ];
  }

  // ── Bradford Chromatic Adaptation Transform ────────────────────────────────

  /** Bradford matrix (column-vector form, as used in ACES spec) */
  const BRADFORD = [
     0.89510, -0.75020,  0.03890,
     0.26640,  1.71350, -0.06850,
    -0.16140,  0.03670,  1.02960,
  ];
  const BRADFORD_INV = inv(BRADFORD);

  /**
   * Compute 3×3 chromatic adaptation matrix (Bradford Von Kries) from srcWP to dstWP.
   * @param {[number,number]} srcWP  CIE xy of source white point
   * @param {[number,number]} dstWP  CIE xy of destination white point
   */
  function computeCAT(srcWP, dstWP) {
    const toXYZ = ([x, y]) => [x/y, 1, (1-x-y)/y];
    const sLMS  = mv(BRADFORD, toXYZ(srcWP));
    const dLMS  = mv(BRADFORD, toXYZ(dstWP));
    const VK = [
      dLMS[0]/sLMS[0], 0, 0,
      0, dLMS[1]/sLMS[1], 0,
      0, 0, dLMS[2]/sLMS[2],
    ];
    // CAT = B⁻¹ × VK × B
    return mm(BRADFORD_INV, mm(VK, BRADFORD));
  }

  function wpClose(a, b, eps = 1e-5) {
    return Math.abs(a[0]-b[0]) < eps && Math.abs(a[1]-b[1]) < eps;
  }

  // ── Gamut registry ─────────────────────────────────────────────────────────

  const D65 = [0.3127,  0.3290];
  const D60 = [0.32168, 0.33767];

  const _gamuts = {};   // name → { rx,ry,gx,gy,bx,by,wx,wy, wp:[wx,wy] }
  const _npmCache = {}; // name → NPM matrix (cached)

  function registerGamut(name, { rx, ry, gx, gy, bx, by, wp }) {
    const [wx, wy] = wp;
    _gamuts[name] = { rx, ry, gx, gy, bx, by, wx, wy, wp };
    _npmCache[name] = null;
  }

  function getNPM(name) {
    if (!_npmCache[name]) _npmCache[name] = computeNPM(_gamuts[name]);
    return _npmCache[name];
  }

  /**
   * Compute the src→dst gamut conversion matrix (linear RGB to linear RGB).
   * Applies Bradford CAT when source and destination white points differ.
   * Returns the 9-element row-major identity if either gamut is unknown.
   */
  function computeGamutMatrix(srcName, dstName) {
    if (srcName === dstName) return [1,0,0, 0,1,0, 0,0,1];
    const src = _gamuts[srcName];
    const dst = _gamuts[dstName];
    if (!src || !dst) return [1,0,0, 0,1,0, 0,0,1];

    const src2XYZ = getNPM(srcName);
    const XYZ2dst = inv(getNPM(dstName));

    if (!wpClose(src.wp, dst.wp)) {
      const CAT = computeCAT(src.wp, dst.wp);
      return mm(mm(src2XYZ, CAT), XYZ2dst);
    }
    return mm(src2XYZ, XYZ2dst);
  }

  // ── Built-in gamuts ────────────────────────────────────────────────────────
  // Source: KO_CST.h primaries + ITU-R specifications

  [
    ['Rec.709',          { rx:0.64,      ry:0.33,      gx:0.30,      gy:0.60,      bx:0.15,      by:0.06,       wp:D65 }],
    ['Rec.2020',         { rx:0.708,     ry:0.292,     gx:0.170,     gy:0.797,     bx:0.131,     by:0.046,      wp:D65 }],
    ['P3-D65',           { rx:0.680,     ry:0.320,     gx:0.265,     gy:0.690,     bx:0.150,     by:0.060,      wp:D65 }],
    ['P3-DCI',           { rx:0.680,     ry:0.320,     gx:0.265,     gy:0.690,     bx:0.150,     by:0.060,      wp:[0.314, 0.351] }],
    ['AP0',              { rx:0.7347,    ry:0.2653,    gx:0.0000,    gy:1.0000,    bx:0.0001,    by:-0.0770,    wp:D60 }],
    ['AP1',              { rx:0.713,     ry:0.293,     gx:0.165,     gy:0.830,     bx:0.128,     by:0.044,      wp:D60 }],
    ['S-Gamut3',         { rx:0.730,     ry:0.280,     gx:0.140,     gy:0.855,     bx:0.100,     by:-0.050,     wp:D65 }],
    ['S-Gamut3.Cine',    { rx:0.766,     ry:0.275,     gx:0.225,     gy:0.800,     bx:0.089,     by:-0.087,     wp:D65 }],
    ['AWG3',             { rx:0.684,     ry:0.313,     gx:0.221,     gy:0.848,     bx:0.0861,    by:-0.102,     wp:D65 }],
    ['AWG4',             { rx:0.7347,    ry:0.2653,    gx:0.1424,    gy:0.8576,    bx:0.0991,    by:-0.0308,    wp:D65 }],
    ['DWG',              { rx:0.800,     ry:0.313,     gx:0.1682,    gy:0.9877,    bx:0.079,     by:-0.1155,    wp:D65 }],
    ['V-Gamut',          { rx:0.730,     ry:0.280,     gx:0.165,     gy:0.840,     bx:0.100,     by:-0.030,     wp:D65 }],
    ['REDWideGamutRGB',  { rx:0.780308,  ry:0.304253,  gx:0.121595,  gy:1.493994,  bx:0.095612,  by:-0.020,     wp:D65 }],
    ['E-Gamut',          { rx:0.800,     ry:0.3177,    gx:0.180,     gy:0.900,     bx:0.065,     by:-0.0805,    wp:D65 }],
  ].forEach(([name, p]) => registerGamut(name, p));

  // ── Transfer curve registry ────────────────────────────────────────────────

  const _transfers = {};

  function registerTransfer(name, decode, encode) {
    _transfers[name] = { decode, encode };
  }

  function getTransfer(name) {
    return _transfers[name] || { decode: v => v, encode: v => v };
  }

  // ── Built-in transfer curves ───────────────────────────────────────────────
  // decode : encoded signal  → linear (EOTF / log-to-lin)
  // encode : linear          → encoded signal (OETF / lin-to-log)

  // Linear (identity)
  registerTransfer('Linear', v => v, v => v);

  // sRGB  (IEC 61966-2-1)
  // ref: KO_CST.h Srgb_to_Lin / Lin_to_Srgb
  registerTransfer('sRGB',
    v => {
      const a = 1.055010718947587, b = 0.003041282560128;
      return v >= 12.92 * b
        ? Math.pow((v + a - 1) / a, 2.4)
        : v / 12.92;
    },
    v => {
      const a = 1.055010718947587, b = 0.003041282560128;
      return v >= b
        ? a * Math.pow(v, 1/2.4) - (a - 1)
        : v * 12.92;
    },
  );

  // BT.709 OETF  (ITU-R BT.709)
  // ref: KO_CST.h Rec709oetf_to_Lin / Lin_to_Rec709oetf
  registerTransfer('BT.709',
    v => {
      const a = 1.09929682680944, b = 0.018053968510807;
      return v < 4.5 * b
        ? v / 4.5
        : Math.pow((v + a - 1) / a, 1/0.45);
    },
    v => {
      const a = 1.09929682680944, b = 0.018053968510807;
      return v < b
        ? v * 4.5
        : a * Math.pow(v, 0.45) - (a - 1);
    },
  );

  // PQ / ST.2084  (SMPTE ST 2084)
  // Normalized: 1.0 = 100 nits (SDR reference white)
  // ref: KO_CST.h ST2084_to_Y / Y_to_ST2084
  {
    const REF = 100;  // nits
    const m1 = 2610/16384, m2 = 2523/4096*128;
    const c2 = 2413/4096*32, c3 = 2392/4096*32, c1 = c3-c2+1;

    const PQ2Y = pq => {
      if (pq <= 0) return 0;
      const Np = Math.pow(pq, 1/m2);
      return Math.pow(Math.max(0, Np-c1) / (c2-c3*Np), 1/m1) * 10000; // nits
    };
    const Y2PQ = Y => {
      if (Y <= 0) return 0;
      const L = Y / 10000, Lm = Math.pow(L, m1);
      return Math.pow((c1 + c2*Lm) / (1 + c3*Lm), m2);
    };

    registerTransfer('PQ',
      v => PQ2Y(v) / REF,
      v => Y2PQ(v * REF),
    );
  }

  // HLG  (ITU-R BT.2100 — scene-linear OETF/EOTF, no OOTF)
  // ref: KO_CST.h HLG_to_ST2084_1000nits_f3 (OETF portion)
  {
    const a = 0.17883277, b = 0.28466892, c = 0.55991073;
    registerTransfer('HLG',
      v => v <= 0.5          // HLG signal → scene-linear
        ? v*v / 3
        : (Math.exp((v - c) / a) + b) / 12,
      v => v <= 1/12         // scene-linear → HLG signal
        ? Math.sqrt(3 * Math.max(0, v))
        : a * Math.log(12 * v - b) + c,
    );
  }

  // S-Log3  (Sony)
  // ref: KO_CST.h SLog3_to_Lin / Lin_to_SLog3
  registerTransfer('S-Log3',
    v => v >= 171.2102946929 / 1023
      ? Math.pow(10, (v * 1023 - 420) / 261.5) * (0.18 + 0.01) - 0.01
      : (v * 1023 - 95) * 0.01125 / (171.2102946929 - 95),
    v => v >= 0.01125
      ? (420 + Math.log10((v + 0.01) / 0.19) * 261.5) / 1023
      : (v * (171.2102946929 - 95) / 0.01125 + 95) / 1023,
  );

  // S-Log2  (Sony)
  // ref: Sony S-Log2 specification
  registerTransfer('S-Log2',
    v => {
      const CUT = 0.030001222851889303;
      return v >= CUT
        ? (Math.pow(10, (v - 0.616596 - 0.03) / 0.432699) - 0.037584) / 0.9
        : (v - CUT) / 3.538812785388128;
    },
    v => v >= 0
      ? 0.432699 * Math.log10(0.9 * v + 0.037584) + 0.616596 + 0.03
      : v * 3.538812785388128 + 0.030001222851889303,
  );

  // LogC3  (ARRI ALEXA, EI800)
  // ref: KO_CST.h LogC3_to_Lin / Lin_to_LogC3
  {
    const cut=0.010591, a=5.555556, b=0.052272, c=0.247190, d=0.385537, e=5.367655, f=0.092809;
    registerTransfer('LogC3',
      v => v > e * cut + f
        ? (Math.pow(10, (v - d) / c) - b) / a
        : (v - f) / e,
      v => v > cut
        ? c * Math.log10(a * v + b) + d
        : e * v + f,
    );
  }

  // LogC4  (ARRI ALEXA 35)
  // ref: KO_CST.h LogC4_to_Lin / Lin_to_LogC4
  {
    const a = (Math.pow(2,18)-16) / 117.45;
    const b = (1023-95) / 1023;
    const c = 95 / 1023;
    const s = 7 * Math.log(2) * Math.pow(2, 7 - 14*c/b) / (a*b);
    const t = (Math.pow(2, 14*(-c/b) + 6) - 64) / a;

    registerTransfer('LogC4',
      v => v < 0
        ? v * s + t
        : (Math.pow(2, 14 * (v - c) / b + 6) - 64) / a,
      v => v < t
        ? (v - t) / s
        : (Math.log2(a * v + 64) - 6) / 14 * b + c,
    );
  }

  // Log3G10  (RED)
  // ref: KO_CST.h Log3G10_to_Lin / Lin_to_Log3G10
  {
    const a=0.224282, b=155.975327, c=0.01, g=15.1927;
    registerTransfer('Log3G10',
      v => v < 0
        ? v / g - c
        : (Math.pow(10, v / a) - 1) / b - c,
      v => {
        const x = v + c;
        return x < 0 ? x * g : a * Math.log10(x * b + 1);
      },
    );
  }

  // ACEScct  (Academy S-2014-003)
  // ref: KO_CST.h Acescct_to_Lin / Lin_to_Acescct
  {
    const A = 10.5402377416545, B = 0.0729055341958355;
    const X_BRK = 0.0078125, Y_BRK = 0.155251141552511;
    registerTransfer('ACEScct',
      v => v <= Y_BRK
        ? (v - B) / A
        : Math.pow(2, v * 17.52 - 9.72),
      v => v <= X_BRK
        ? A * v + B
        : (Math.log2(v) + 9.72) / 17.52,
    );
  }

  // ACEScc  (Academy S-2014-003)
  // ref: KO_CST.h Acescc_to_Lin / Lin_to_Acescc
  {
    const a = 9.72, b = 17.52;
    const cut_a = (a - 15) / b;
    registerTransfer('ACEScc',
      v => {
        if (v <= cut_a) return (Math.pow(2, v*b - a) - Math.pow(2, -16)) * 2;
        return Math.pow(2, v*b - a);
      },
      v => {
        if (v <= 0)              return (Math.log2(Math.pow(2, -16)) + a) / b;
        if (v < Math.pow(2,-15)) return (Math.log2(Math.pow(2, -16) + v * 0.5) + a) / b;
        return (Math.log2(v) + a) / b;
      },
    );
  }

  // DaVinci Intermediate  (Blackmagic Design)
  // ref: KO_CST.h DaVinciIntermediate_to_Lin / Lin_to_DaVinciIntermediate
  {
    const A=0.0075, B=7.0, C=0.07329248, M=10.44426855, LOG_CUT=0.02740668, LIN_CUT=0.00262409;
    registerTransfer('DaVinci Intermediate',
      v => v > LOG_CUT
        ? Math.pow(2, v/C - B) - A
        : v / M,
      v => v > LIN_CUT
        ? (Math.log2(v + A) + B) * C
        : v * M,
    );
  }

  // V-Log  (Panasonic VariCam / AU-EVA)
  // ref: KO_CST.h VLog_to_Lin / Lin_to_VLog
  {
    const b=0.00873, c=0.241514, d=0.598206;
    registerTransfer('V-Log',
      v => v < 0.181
        ? (v - 0.125) / 5.6
        : Math.pow(10, (v - d) / c) - b,
      v => v < 0.01
        ? 5.6 * v + 0.125
        : c * Math.log10(v + b) + d,
    );
  }

  // F-Log  (Fujifilm)
  // ref: KO_CST.h FLog_to_Lin / Lin_to_FLog
  {
    const a=0.555556, b=0.009468, c=0.344676, d=0.790453, e=8.735631, f=0.092864;
    registerTransfer('F-Log',
      v => v >= 0.100537775223865
        ? Math.pow(10, (v - d) / c) / a - b/a
        : (v - f) / e,
      v => v >= 0.00089
        ? c * Math.log10(a * v + b) + d
        : e * v + f,
    );
  }

  // F-Log2  (Fujifilm GFX / X series)
  // ref: KO_CST.h FLog2_to_Lin / Lin_to_FLog2
  {
    const a=5.555556, b=0.064829, c=0.245281, d=0.384316, e=8.799461, f=0.092864;
    registerTransfer('F-Log2',
      v => v >= 0.100686685370811
        ? Math.pow(10, (v - d) / c) / a - b/a
        : (v - f) / e,
      v => v >= 0.000889
        ? c * Math.log10(a * v + b) + d
        : e * v + f,
    );
  }

  // D-Log  (DJI)
  // ref: KO_CST.h DLog_to_Lin / Lin_to_DLog
  registerTransfer('D-Log',
    v => v <= 0.14
      ? (v - 0.0929) / 6.025
      : (Math.pow(10, 3.89616*v - 2.27752) - 0.0108) / 0.9892,
    v => v <= 0.0078
      ? 6.025 * v + 0.0929
      : Math.log10(v * 0.9892 + 0.0108) * 0.256663 + 0.584555,
  );

  // ── Public API ─────────────────────────────────────────────────────────────

  return {
    /**
     * Register a custom gamut.
     * @param {string} name  Display name used in dropdowns
     * @param {{ rx,ry,gx,gy,bx,by, wp:[wx,wy] }} primaries  CIE xy chromaticities
     */
    registerGamut,

    /**
     * Compute src→dst gamut conversion matrix (linear RGB→linear RGB).
     * Automatically applies Bradford CAT when white points differ.
     * @returns {number[]} 9-element row-major matrix
     */
    computeGamutMatrix,

    /** Ordered list of registered gamut names for UI dropdowns */
    get gamutNames() { return Object.keys(_gamuts); },

    /**
     * Register a custom transfer curve.
     * @param {string}   name    Display name
     * @param {function} decode  encoded → linear
     * @param {function} encode  linear → encoded
     */
    registerTransfer,

    /**
     * Get { decode, encode } functions for a named transfer curve.
     * Falls back to identity if the name is not registered.
     */
    getTransfer,

    /** Ordered list of registered transfer curve names for UI dropdowns */
    get transferNames() { return Object.keys(_transfers); },
  };
})();
