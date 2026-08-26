/**
 * LUT channel-order converter.
 *
 * 3D LUT data is stored as a flat array indexed by three axes.
 * The "order" defines which channel varies fastest (innermost loop).
 *
 * Example orders (fastest → slowest):
 *   R>G>B  →  index = bI*S² + gI*S + rI   (.cube standard)
 *   B>G>R  →  index = rI*S² + gI*S + bI
 *
 * All 6 permutations of {R,G,B} are supported.
 */
class LUTConverter {

  /** All 6 orderings, fastest-first.  Label shown in UI. */
  static ORDERS = [
    { id: 'RGB', label: 'R > G > B', axes: [0, 1, 2] },  // fastest=R
    { id: 'RBG', label: 'R > B > G', axes: [0, 2, 1] },
    { id: 'GRB', label: 'G > R > B', axes: [1, 0, 2] },
    { id: 'GBR', label: 'G > B > R', axes: [1, 2, 0] },
    { id: 'BRG', label: 'B > R > G', axes: [2, 0, 1] },
    { id: 'BGR', label: 'B > G > R', axes: [2, 1, 0] },
  ];

  /**
   * Build a flat-index from 3 axis indices given an order.
   * axes[] maps position (fastest=0, mid=1, slowest=2) → channel (0=R,1=G,2=B).
   * So the index formula is:  idx[slowest]*S² + idx[mid]*S + idx[fastest]
   * We need the *inverse*: given (rI,gI,bI), which slot does each go into?
   */
  static _makeIndexFn(axes, size) {
    // inv[channel] = position (0=fastest,1=mid,2=slowest)
    const inv = [0, 0, 0];
    inv[axes[0]] = 0; // fastest
    inv[axes[1]] = 1; // mid
    inv[axes[2]] = 2; // slowest

    const s2 = size * size;
    // weights: position 0 (fastest) = 1, position 1 (mid) = size, position 2 (slowest) = size²
    const weights = [1, size, s2];
    const wR = weights[inv[0]];
    const wG = weights[inv[1]];
    const wB = weights[inv[2]];
    return (rI, gI, bI) => (rI * wR + gI * wG + bI * wB) * 3;
  }

  /**
   * Reorder a 3D LUT's data array from srcOrder to dstOrder.
   * @param {Float32Array} srcData  – source data (size³ × 3)
   * @param {number}       size     – LUT grid size
   * @param {number[]}     srcAxes  – source order axes, e.g. [0,1,2] for R>G>B
   * @param {number[]}     dstAxes  – destination order axes
   * @returns {Float32Array} reordered data
   */
  static reorder(srcData, size, srcAxes, dstAxes) {
    const count = size * size * size;
    const dst = new Float32Array(count * 3);

    const srcIdx = this._makeIndexFn(srcAxes, size);
    const dstIdx = this._makeIndexFn(dstAxes, size);

    for (let rI = 0; rI < size; rI++) {
      for (let gI = 0; gI < size; gI++) {
        for (let bI = 0; bI < size; bI++) {
          const si = srcIdx(rI, gI, bI);
          const di = dstIdx(rI, gI, bI);
          dst[di]     = srcData[si];
          dst[di + 1] = srcData[si + 1];
          dst[di + 2] = srcData[si + 2];
        }
      }
    }
    return dst;
  }

  /**
   * Format a float as decimal string, never using exponential notation.
   * Keeps at least 6 decimal places; extends further for very small values.
   */
  static _toDecimal(v) {
    if (v === 0) return '0.000000';
    if (v === 1) return '1.000000';
    const abs = Math.abs(v);
    // For small values, use enough decimals to preserve ~6 significant digits
    const decimals = abs < 1e-4 ? 10 : 6;
    let s = v.toFixed(decimals);
    // Trim trailing zeros but keep at least 6 decimal places
    const dot = s.indexOf('.');
    const minLen = dot + 7;  // dot + 6 digits + 1
    let end = s.length;
    while (end > minLen && s[end - 1] === '0') end--;
    return s.slice(0, end);
  }

  /**
   * Count how many values in raw .cube text use exponential notation.
   * @param {string} rawText – original file text
   * @returns {number}
   */
  static countExponential(rawText) {
    const matches = rawText.match(/[-+]?\d+\.?\d*e[+-]?\d+/gi);
    return matches ? matches.length : 0;
  }

  /**
   * Export reordered LUT as .cube text.
   * @param {LUTData}     lut      – original parsed LUT
   * @param {Float32Array} data    – reordered data
   * @param {string}       orderId – e.g. 'BGR'
   * @param {object}       [opts]
   * @param {boolean}      [opts.decimalNotation=false] – convert exponential to decimal
   * @returns {string} .cube file content
   */
  static exportCube(lut, data, orderId, opts = {}) {
    const lines = [];
    const title = lut.title || lut.filename.replace(/\.[^.]+$/, '');
    lines.push(`# Converted channel order: ${orderId} (fastest first)`);
    lines.push(`TITLE "${title}_${orderId}"`);
    lines.push('');

    if (lut.type === '3D') {
      lines.push(`LUT_3D_SIZE ${lut.size}`);
    } else {
      lines.push(`LUT_1D_SIZE ${lut.size}`);
    }

    const fmtV = opts.decimalNotation
      ? (v) => this._toDecimal(v)
      : (v) => {
          if (v === 0) return '0.000000';
          if (v === 1) return '1.000000';
          return v.toFixed(6);
        };

    const domMin = lut.domainMin;
    const domMax = lut.domainMax;
    if (domMin[0] !== 0 || domMin[1] !== 0 || domMin[2] !== 0) {
      lines.push(`DOMAIN_MIN ${fmtV(domMin[0])} ${fmtV(domMin[1])} ${fmtV(domMin[2])}`);
    }
    if (domMax[0] !== 1 || domMax[1] !== 1 || domMax[2] !== 1) {
      lines.push(`DOMAIN_MAX ${fmtV(domMax[0])} ${fmtV(domMax[1])} ${fmtV(domMax[2])}`);
    }

    lines.push('');

    const count = lut.type === '3D' ? lut.size ** 3 : lut.size;
    for (let i = 0; i < count; i++) {
      const r = data[i * 3];
      const g = data[i * 3 + 1];
      const b = data[i * 3 + 2];
      lines.push(`${fmtV(r)} ${fmtV(g)} ${fmtV(b)}`);
    }

    return lines.join('\n') + '\n';
  }
}
