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
    return ColorspaceRegistry.computeGamutMatrix(src, dst);
  }

  /** List of known gamut names (for UI dropdowns) */
  static get GAMUT_NAMES() {
    return ColorspaceRegistry.gamutNames;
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

  static _decodeFn(standard) {
    return ColorspaceRegistry.getTransfer(standard).decode;
  }

  static _encodeFn(standard) {
    return ColorspaceRegistry.getTransfer(standard).encode;
  }

  /** All selectable transfer curve names */
  static get STANDARD_NAMES() {
    return ColorspaceRegistry.transferNames;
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
    this.layers       = [];
    this._listener    = null;

    /** Fixed start colorspace — defines the input signal format */
    this.startGamut   = 'AP0';
    this.startTransfer = 'Linear';
  }

  /** Update start colorspace and notify */
  setStart(gamut, transfer) {
    this.startGamut   = gamut;
    this.startTransfer = transfer;
    this._emit();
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
