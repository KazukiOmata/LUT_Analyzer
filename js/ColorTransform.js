/**
 * Base class for all color processing steps in the pipeline.
 * Subclass and override apply() to implement transforms.
 */
class ColorTransform {
  /**
   * @param {string} type  Type identifier ('LUT' | 'Gamut' | 'Transfer')
   * @param {string} label Human-readable label shown in the pipeline panel
   */
  constructor(type, label) {
    this.type    = type;
    this.label   = label || type;
    this.enabled = true;
  }

  /**
   * Apply this transform to a normalized RGB triple.
   * Values may exceed [0,1] for HDR / log-encoded signals.
   * @param {number} r
   * @param {number} g
   * @param {number} b
   * @returns {[number, number, number]}
   */
  apply(r, g, b) {
    return [r, g, b]; // identity — override in subclasses
  }
}

// ─────────────────────────────────────────────────────────────────────────────

/**
 * Wraps a LUTData object as a pipeline layer.
 */
class LUTTransform extends ColorTransform {
  /** @param {LUTData} lutData */
  constructor(lutData) {
    super('LUT', lutData.filename || 'LUT');
    this.lutData = lutData;
  }

  apply(r, g, b) {
    return this.lutData.apply(r, g, b);
  }
}

// ─────────────────────────────────────────────────────────────────────────────

/**
 * Gamut (color primaries) conversion via a 3×3 matrix.
 *
 * Currently returns identity for all gamut pairs.
 * To add a gamut: implement its XYZ primaries in GAMUT_XY, then
 * computeMatrix() will derive the correct Bradford-adapted matrix.
 */
class GamutTransform extends ColorTransform {
  /**
   * @param {string} srcGamut  Source gamut name  (e.g. 'AP0', 'AP1', 'Rec.709', 'Rec.2020', 'P3-D65')
   * @param {string} dstGamut  Destination gamut name
   */
  constructor(srcGamut = 'Rec.709', dstGamut = 'Rec.709') {
    super('Gamut', `${srcGamut} → ${dstGamut}`);
    this.srcGamut = srcGamut;
    this.dstGamut = dstGamut;
    this._matrix  = GamutTransform.computeMatrix(srcGamut, dstGamut);
  }

  apply(r, g, b) {
    const m = this._matrix;
    return [
      m[0]*r + m[1]*g + m[2]*b,
      m[3]*r + m[4]*g + m[5]*b,
      m[6]*r + m[7]*g + m[8]*b,
    ];
  }

  /** Update src/dst gamuts and recompute the matrix */
  setGamuts(srcGamut, dstGamut) {
    this.srcGamut = srcGamut;
    this.dstGamut = dstGamut;
    this.label    = `${srcGamut} → ${dstGamut}`;
    this._matrix  = GamutTransform.computeMatrix(srcGamut, dstGamut);
  }

  /**
   * Compute a row-major 3×3 gamut conversion matrix (src linear RGB → dst linear RGB).
   * Placeholder: returns identity. Populate with Bradford-adapted primaries per gamut.
   *
   * Implementation steps when adding a gamut:
   *  1. Add xy chromaticities to GAMUT_XY below.
   *  2. Convert primaries + white to XYZ (from xy).
   *  3. Compute M_src = primaries→XYZ and M_dst = primaries→XYZ for dst.
   *  4. Optional: apply Bradford chromatic adaptation (D60↔D65↔DCI-P3 etc.).
   *  5. Final matrix = inv(M_dst) × M_src.
   *
   * @param {string} src
   * @param {string} dst
   * @returns {number[]} 9-element row-major matrix
   */
  static computeMatrix(src, dst) {
    if (src === dst) return [1,0,0, 0,1,0, 0,0,1];
    // TODO: implement Bradford-adapted gamut matrices per GAMUT_XY entries
    return [1,0,0, 0,1,0, 0,0,1];
  }

  /**
   * CIE xy chromaticities of primaries (R,G,B) and white point (W) per gamut.
   * Add new gamuts here; computeMatrix() will use them automatically once implemented.
   *
   * Format: { r:[x,y], g:[x,y], b:[x,y], w:[x,y] }
   */
  static get GAMUT_XY() {
    return {
      'Rec.709':  { r:[0.64,0.33], g:[0.30,0.60], b:[0.15,0.06], w:[0.3127,0.3290] }, // D65
      'Rec.2020': { r:[0.708,0.292], g:[0.170,0.797], b:[0.131,0.046], w:[0.3127,0.3290] }, // D65
      'P3-D65':   { r:[0.680,0.320], g:[0.265,0.690], b:[0.150,0.060], w:[0.3127,0.3290] }, // D65
      'P3-DCI':   { r:[0.680,0.320], g:[0.265,0.690], b:[0.150,0.060], w:[0.314,0.351]   }, // DCI
      'AP0':      { r:[0.7347,0.2653], g:[0.0000,1.0000], b:[0.0001,-0.0770], w:[0.32168,0.33767] }, // D60
      'AP1':      { r:[0.713,0.293], g:[0.165,0.830], b:[0.128,0.044], w:[0.32168,0.33767] }, // D60
    };
  }

  /** List of known gamut names (for UI dropdowns) */
  static get GAMUT_NAMES() {
    return Object.keys(GamutTransform.GAMUT_XY);
  }
}

// ─────────────────────────────────────────────────────────────────────────────

/**
 * Transfer curve conversion: src standard → dst standard.
 *
 * Internally applies two steps per channel:
 *   1. decode(src) : encoded signal  → linear light  (EOTF)
 *   2. encode(dst) : linear light    → encoded signal (OETF)
 *
 * Use 'Linear' as src or dst to skip the decode or encode step.
 *
 * Currently returns identity for all standards.
 * Add curve math per standard in _decodeFn() / _encodeFn().
 */
class TransferCurveTransform extends ColorTransform {
  /**
   * @param {string} srcStandard  Input  transfer curve (e.g. 'S-Log3', 'Linear')
   * @param {string} dstStandard  Output transfer curve (e.g. 'sRGB',   'Linear')
   */
  constructor(srcStandard = 'Linear', dstStandard = 'sRGB') {
    super('Transfer', `${srcStandard} → ${dstStandard}`);
    this.srcStandard = srcStandard;
    this.dstStandard = dstStandard;
  }

  apply(r, g, b) {
    const decode = TransferCurveTransform._decodeFn(this.srcStandard);
    const encode = TransferCurveTransform._encodeFn(this.dstStandard);
    return [encode(decode(r)), encode(decode(g)), encode(decode(b))];
  }

  /** Update src / dst standards */
  set(srcStandard, dstStandard) {
    this.srcStandard = srcStandard;
    this.dstStandard = dstStandard;
    this.label       = `${srcStandard} → ${dstStandard}`;
  }

  /**
   * Return a decode function (encoded → linear) for the given standard.
   *
   * Implementation guide:
   *   sRGB    : v<=0.04045 ? v/12.92 : ((v+0.055)/1.055)^2.4
   *   BT.709  : v<0.081    ? v/4.5   : ((v+0.099)/1.099)^(1/0.45)
   *   PQ      : SMPTE ST 2084 inverse EOTF (maps [0,1] → [0, 10000 nit relative])
   *   HLG     : ARIB STD-B67 EOTF
   *   S-Log3  : Sony S-Log3 to linear
   *   S-Log2  : Sony S-Log2 to linear
   *   Log3G10 : RED Log3G10 to linear
   *   ACEScct : ACEScct to linear
   *   ACEScc  : ACEScc to linear
   *   Linear  : identity (no-op)
   *
   * @param {string} standard
   * @returns {function(number): number}
   */
  static _decodeFn(standard) {
    // TODO: implement per standard
    return v => v; // identity placeholder
  }

  /**
   * Return an encode function (linear → encoded) for the given standard.
   * Inverse of _decodeFn. See implementation guide above (reversed direction).
   *
   * @param {string} standard
   * @returns {function(number): number}
   */
  static _encodeFn(standard) {
    // TODO: implement per standard
    return v => v; // identity placeholder
  }

  /** All selectable transfer curve names */
  static get STANDARD_NAMES() {
    return ['Linear', 'sRGB', 'BT.709', 'PQ', 'HLG', 'S-Log3', 'S-Log2', 'Log3G10', 'ACEScct', 'ACEScc'];
  }
}

// ─────────────────────────────────────────────────────────────────────────────

/**
 * Combined colorspace transform: src (gamut + transfer) → dst (gamut + transfer).
 *
 * Processing order per channel:
 *   1. TransferCurveTransform._decodeFn(srcTransfer)  — encoded  → linear
 *   2. GamutTransform matrix (srcGamut → dstGamut)    — primaries conversion
 *   3. TransferCurveTransform._encodeFn(dstTransfer)  — linear   → encoded
 *
 * Use 'Linear' for srcTransfer or dstTransfer to skip that step.
 * Use the same gamut for src and dst to skip the matrix step.
 */
class ColorspaceTransform extends ColorTransform {
  /**
   * @param {string} srcGamut     Source color primaries  (e.g. 'AP1', 'Rec.709')
   * @param {string} srcTransfer  Source transfer curve   (e.g. 'ACEScct', 'S-Log3', 'Linear')
   * @param {string} dstGamut     Destination primaries   (e.g. 'Rec.709')
   * @param {string} dstTransfer  Destination transfer    (e.g. 'sRGB', 'Linear')
   */
  constructor(srcGamut = 'Rec.709', srcTransfer = 'Linear', dstGamut = 'Rec.709', dstTransfer = 'Linear') {
    super('CS', `${srcGamut}/${srcTransfer} → ${dstGamut}/${dstTransfer}`);
    this.srcGamut    = srcGamut;
    this.srcTransfer = srcTransfer;
    this.dstGamut    = dstGamut;
    this.dstTransfer = dstTransfer;
    this._matrix     = GamutTransform.computeMatrix(srcGamut, dstGamut);
  }

  apply(r, g, b) {
    // 1. Decode input transfer (encoded → linear)
    const decode = TransferCurveTransform._decodeFn(this.srcTransfer);
    let lr = decode(r), lg = decode(g), lb = decode(b);

    // 2. Gamut matrix (src primaries → dst primaries)
    const m = this._matrix;
    [lr, lg, lb] = [
      m[0]*lr + m[1]*lg + m[2]*lb,
      m[3]*lr + m[4]*lg + m[5]*lb,
      m[6]*lr + m[7]*lg + m[8]*lb,
    ];

    // 3. Encode output transfer (linear → encoded)
    const encode = TransferCurveTransform._encodeFn(this.dstTransfer);
    return [encode(lr), encode(lg), encode(lb)];
  }

  /** Update any combination of the four parameters */
  set(srcGamut, srcTransfer, dstGamut, dstTransfer) {
    this.srcGamut    = srcGamut;
    this.srcTransfer = srcTransfer;
    this.dstGamut    = dstGamut;
    this.dstTransfer = dstTransfer;
    this._matrix     = GamutTransform.computeMatrix(srcGamut, dstGamut);
    this.label       = `${srcGamut}/${srcTransfer} → ${dstGamut}/${dstTransfer}`;
  }
}

// ─────────────────────────────────────────────────────────────────────────────

/**
 * Ordered pipeline of ColorTransform layers.
 * Applies each enabled layer in sequence: out = layerN( ... layer1( layer0(rgb) ) )
 */
class Pipeline {
  constructor() {
    /** @type {ColorTransform[]} */
    this.layers    = [];
    this._listener = null;
  }

  /**
   * Register a single callback invoked whenever the pipeline changes.
   * Call this once from App; the callback handles all downstream updates.
   * @param {function} fn
   */
  onChange(fn) { this._listener = fn; }

  _emit() { if (this._listener) this._listener(); }

  /**
   * Append a transform, or insert before `index`.
   * @param {ColorTransform} transform
   * @param {number} [index]
   */
  add(transform, index) {
    if (index === undefined || index >= this.layers.length) {
      this.layers.push(transform);
    } else {
      this.layers.splice(index, 0, transform);
    }
    this._emit();
  }

  /** Replace layer at index with a new transform (does not change position) */
  replace(index, transform) {
    this.layers[index] = transform;
    this._emit();
  }

  /** Remove layer at index */
  remove(index) {
    this.layers.splice(index, 1);
    this._emit();
  }

  /** Move layer from `from` to `to` */
  move(from, to) {
    if (from === to || to < 0 || to >= this.layers.length) return;
    const [item] = this.layers.splice(from, 1);
    this.layers.splice(to, 0, item);
    this._emit();
  }

  /** Toggle enabled state for layer at index */
  toggle(index) {
    this.layers[index].enabled = !this.layers[index].enabled;
    this._emit();
  }

  /**
   * Apply all enabled layers in sequence.
   * @param {number} r
   * @param {number} g
   * @param {number} b
   * @returns {[number, number, number]}
   */
  apply(r, g, b) {
    let out = [r, g, b];
    for (const layer of this.layers) {
      if (layer.enabled) out = layer.apply(out[0], out[1], out[2]);
    }
    return out;
  }

  /** The first LUTTransform in the pipeline, or null */
  get firstLUT() {
    return this.layers.find(l => l instanceof LUTTransform) || null;
  }

  /** True if pipeline contains a 3D LUTTransform */
  get has3DLUT() {
    return this.layers.some(l => l instanceof LUTTransform && l.lutData.type === '3D');
  }
}
