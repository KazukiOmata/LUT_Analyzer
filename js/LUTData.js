/**
 * Holds parsed LUT data and applies it to RGB values via interpolation.
 */
class LUTData {
  constructor() {
    this.type      = null;        // '1D' or '3D'
    this.size      = 0;
    this.data      = null;        // Float32Array, length = size^3*3 (3D) or size*3 (1D)
    this.domainMin = [0, 0, 0];
    this.domainMax = [1, 1, 1];
    this.title     = '';
    this.filename  = '';
    this.interp    = 'trilinear'; // '3D only' — 'trilinear' | 'tetrahedral'
  }

  /**
   * Apply LUT to normalized RGB [0, 1].
   * @param {number} r
   * @param {number} g
   * @param {number} b
   * @returns {[number, number, number]} output RGB [0, 1]
   */
  apply(r, g, b) {
    // Normalize to [0, 1] within domain
    r = (r - this.domainMin[0]) / (this.domainMax[0] - this.domainMin[0]);
    g = (g - this.domainMin[1]) / (this.domainMax[1] - this.domainMin[1]);
    b = (b - this.domainMin[2]) / (this.domainMax[2] - this.domainMin[2]);
    r = Math.max(0, Math.min(1, r));
    g = Math.max(0, Math.min(1, g));
    b = Math.max(0, Math.min(1, b));

    if (this.type === '1D') return this._apply1D(r, g, b);
    return this.interp === 'tetrahedral' ? this._apply3DTetrahedral(r, g, b) : this._apply3D(r, g, b);
  }

  _apply1D(r, g, b) {
    const n = this.size - 1;
    const d = this.data;
    const lerp = (a, b, t) => a + (b - a) * t;
    const sample = (ch, v) => {
      const i  = v * n;
      const i0 = Math.floor(i);
      const i1 = Math.min(i0 + 1, n);
      return lerp(d[i0 * 3 + ch], d[i1 * 3 + ch], i - i0);
    };
    return [sample(0, r), sample(1, g), sample(2, b)];
  }

  // Trilinear: weighted average of all 8 cube corners
  _apply3D(r, g, b) {
    const n = this.size - 1;
    const s = this.size;
    const d = this.data;

    const ri = r * n, gi = g * n, bi = b * n;
    const r0 = Math.floor(ri), g0 = Math.floor(gi), b0 = Math.floor(bi);
    const r1 = Math.min(r0 + 1, n), g1 = Math.min(g0 + 1, n), b1 = Math.min(b0 + 1, n);
    const rf = ri - r0, gf = gi - g0, bf = bi - b0;

    // .cube convention: R varies fastest, B slowest
    const idx = (ri, gi, bi) => (bi * s * s + gi * s + ri) * 3;

    const result = [0, 0, 0];
    for (let c = 0; c < 3; c++) {
      result[c] =
        d[idx(r0, g0, b0) + c] * (1 - rf) * (1 - gf) * (1 - bf) +
        d[idx(r1, g0, b0) + c] * rf       * (1 - gf) * (1 - bf) +
        d[idx(r0, g1, b0) + c] * (1 - rf) * gf       * (1 - bf) +
        d[idx(r1, g1, b0) + c] * rf       * gf       * (1 - bf) +
        d[idx(r0, g0, b1) + c] * (1 - rf) * (1 - gf) * bf +
        d[idx(r1, g0, b1) + c] * rf       * (1 - gf) * bf +
        d[idx(r0, g1, b1) + c] * (1 - rf) * gf       * bf +
        d[idx(r1, g1, b1) + c] * rf       * gf       * bf;
    }
    return result;
  }

  // Tetrahedral (Sakamoto): selects 1 of 6 tetrahedra by ordering of (rf, gf, bf).
  // Uses 4 corners instead of 8 → smoother gradients, standard in pro LUT engines.
  _apply3DTetrahedral(r, g, b) {
    const n = this.size - 1;
    const s = this.size;
    const d = this.data;

    const ri = r * n, gi = g * n, bi = b * n;
    const r0 = Math.floor(ri), g0 = Math.floor(gi), b0 = Math.floor(bi);
    const r1 = Math.min(r0 + 1, n), g1 = Math.min(g0 + 1, n), b1 = Math.min(b0 + 1, n);
    const rf = ri - r0, gf = gi - g0, bf = bi - b0;

    const idx = (ri, gi, bi) => (bi * s * s + gi * s + ri) * 3;

    // Pre-fetch the 8 corner offsets
    const c000 = idx(r0, g0, b0), c100 = idx(r1, g0, b0);
    const c010 = idx(r0, g1, b0), c110 = idx(r1, g1, b0);
    const c001 = idx(r0, g0, b1), c101 = idx(r1, g0, b1);
    const c011 = idx(r0, g1, b1), c111 = idx(r1, g1, b1);

    const result = [0, 0, 0];
    for (let c = 0; c < 3; c++) {
      let v;
      if (rf >= gf && gf >= bf) {                       // rf ≥ gf ≥ bf
        v = (1-rf)*d[c000+c] + (rf-gf)*d[c100+c] + (gf-bf)*d[c110+c] + bf*d[c111+c];
      } else if (rf >= bf && bf > gf) {                 // rf ≥ bf > gf
        v = (1-rf)*d[c000+c] + (rf-bf)*d[c100+c] + (bf-gf)*d[c101+c] + gf*d[c111+c];
      } else if (bf > rf && rf >= gf) {                 // bf > rf ≥ gf
        v = (1-bf)*d[c000+c] + (bf-rf)*d[c001+c] + (rf-gf)*d[c101+c] + gf*d[c111+c];
      } else if (gf > rf && rf >= bf) {                 // gf > rf ≥ bf
        v = (1-gf)*d[c000+c] + (gf-rf)*d[c010+c] + (rf-bf)*d[c110+c] + bf*d[c111+c];
      } else if (gf > bf && bf > rf) {                  // gf > bf > rf
        v = (1-gf)*d[c000+c] + (gf-bf)*d[c010+c] + (bf-rf)*d[c011+c] + rf*d[c111+c];
      } else {                                           // bf ≥ gf > rf
        v = (1-bf)*d[c000+c] + (bf-gf)*d[c001+c] + (gf-rf)*d[c011+c] + rf*d[c111+c];
      }
      result[c] = v;
    }
    return result;
  }
}
