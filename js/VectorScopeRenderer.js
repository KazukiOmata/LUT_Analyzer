/**
 * Renders a vectorscope on a <canvas>.
 *
 * Selectable via `this.standard`:
 *
 * ── Component (Cb/Cr) ───────────────────────────────────────────────────────
 *   'BT.601'  Y = 0.299R + 0.587G + 0.114B       SD / 伝統的放送規格
 *   'BT.709'  Y = 0.2126R + 0.7152G + 0.0722B    HD (1080p以下)
 *   'BT.2020' Y = 0.2627R + 0.6780G + 0.0593B    UHD / HDR
 *   Cb = (B−Y)/(2(1−Kb))  [−0.5, +0.5]  → horizontal axis
 *   Cr = (R−Y)/(2(1−Kr))  [−0.5, +0.5]  → vertical   axis
 *   参照ボックス: 1/6〜100% の 6段階
 *
 * ── Composite (U/V) ─────────────────────────────────────────────────────────
 *   NTSC・PAL いずれも BT.601 YUV 空間で表示:
 *     U = (B−Y)×0.493  [−0.436, +0.436]  → horizontal (+U = Blue方向 = 右)
 *     V = (R−Y)×0.877  [−0.615, +0.615]  → vertical   (+V = Red方向  = 上)
 *
 *   スケール: 最大振幅色 (Red/Cyan, |UV|≈0.632) が plotRadius に収まるよう調整
 *   参照ボックス: 75% と 100% の 2レベル (放送標準 / 最大飽和度)
 *
 *   'NTSC'  SMPTE カラーバー: 75% バー基準 (1セット)
 *   'PAL'   EBU カラーバー : 75%/100% 各 2セット
 *           PAL は V 成分が1行ごとに位相反転するため
 *           実ハードスコープは (U,+V) と (U,−V) の2位置にトレースが現れる
 *           → 実線ボックス = +V (奇数行), 破線ボックス = −V (偶数行)
 *
 * 参考文献:
 *   [1] HandWiki "Engineering:Vectorscope" — NTSC/PAL box sets, burst position
 *   [2] Wikipedia "Vectorscope" — U/V axis convention, −U = 9 o'clock
 *   [3] Wikipedia "PAL" / HandWiki "EBU colour bars" — V-phase alternation
 *
 * 表示規則: 水平正方向 = 右 (+U/+Cb), 垂直正方向 = 上 (+V/+Cr, canvas y 反転)
 * □ Hollow boxes = LUT なし参照位置  ● Filled dots = LUT 適用後出力 (小→大)
 */
class VectorScopeRenderer {
  constructor(canvas) {
    this.canvas   = canvas;
    this.standard = 'BT.601';
  }

  // ── canvas helpers ──────────────────────────────────────────────────────

  _syncSize() {
    const dpr  = window.devicePixelRatio || 1;
    const rect = this.canvas.getBoundingClientRect();
    const w    = Math.max(1, Math.round(rect.width));
    const h    = Math.max(1, Math.round(rect.height));
    if (this.canvas.width !== w * dpr || this.canvas.height !== h * dpr) {
      this.canvas.width  = w * dpr;
      this.canvas.height = h * dpr;
    }
    this._dpr = dpr;
    this._w   = w;
    this._h   = h;
  }

  _ctx() {
    const ctx = this.canvas.getContext('2d');
    ctx.setTransform(this._dpr, 0, 0, this._dpr, 0, 0);
    return ctx;
  }

  // ── color math ──────────────────────────────────────────────────────────

  /** Component luma coefficients per standard */
  static get STANDARDS() {
    return {
      'BT.601':  { yr: 0.299,  yg: 0.587,  yb: 0.114  },
      'BT.709':  { yr: 0.2126, yg: 0.7152, yb: 0.0722 },
      'BT.2020': { yr: 0.2627, yg: 0.6780, yb: 0.0593 },
    };
  }

  /** Component: RGB [0,1] → [Cb, Cr] ∈ [−0.5, +0.5] */
  static rgbToCbCr(r, g, b, standard = 'BT.601') {
    const { yr, yg, yb } = VectorScopeRenderer.STANDARDS[standard];
    const y  = yr * r + yg * g + yb * b;
    const cb = (b - y) / (2 * (1 - yb));
    const cr = (r - y) / (2 * (1 - yr));
    return [cb, cr];
  }

  /**
   * Composite YUV (BT.601): RGB [0,1] → [U, V]
   * U = (B−Y)×0.493  ∈ [−0.436, +0.436]   +U → Blue  (horizontal, right)
   * V = (R−Y)×0.877  ∈ [−0.615, +0.615]   +V → Red   (vertical,   up)
   * NTSC・PAL 共通 — 色相位置はどちらも同じ U/V 空間で表示
   */
  static rgbToUV(r, g, b) {
    const y = 0.299 * r + 0.587 * g + 0.114 * b;
    const u = -0.147 * r - 0.289 * g + 0.436 * b;
    const v =  0.615 * r - 0.515 * g - 0.100 * b;
    return [u, v];
  }

  /**
   * Max chroma amplitude across the 6 primaries in U/V space.
   * Red and Cyan reach sqrt(0.147²+0.615²) ≈ 0.6323.
   * Used to calibrate the composite scope scale.
   */
  static get COMPOSITE_SCALE() { return 1 / 0.6323; } // ≈ 1.582

  /**
   * Converts RGB to normalized display coordinates for the current standard.
   * canvas_x = cx + h * radius * scale
   * canvas_y = cy − v * radius * scale  (y-flipped)
   */
  _toDisplayCoords(r, g, b) {
    switch (this.standard) {
      case 'NTSC':
      case 'PAL': {
        // Both composite standards use the same BT.601 U/V colour space.
        // Scale calibrated so max-chroma primaries (Red/Cyan, |UV|≈0.632) land at plotRadius.
        const [u, v] = VectorScopeRenderer.rgbToUV(r, g, b);
        return { h: u, v, scale: VectorScopeRenderer.COMPOSITE_SCALE };
      }
      default: { // Component Cb/Cr
        const [cb, cr] = VectorScopeRenderer.rgbToCbCr(r, g, b, this.standard);
        return { h: cb, v: cr, scale: 2.0 };     // Cb/Cr ∈ [−0.5,+0.5] × 2 → fills radius
      }
    }
  }

  // ── axis metadata per standard ───────────────────────────────────────────

  _axisLabels() {
    const STD_COLORS = {
      'BT.601': '#5577ee', 'BT.709': '#55c855', 'BT.2020': '#cc9944',
      'NTSC': '#dd6644', 'PAL': '#6688ee',
    };
    switch (this.standard) {
      case 'NTSC': return {
        // U = B−Y (horizontal), V = R−Y (vertical); +V up — same convention as Component
        // Burst at 180° = −U (9 o'clock). Target boxes: 75% SMPTE bars (1 set)
        top: '+V (R)', bottom: '−V (Cy)', right: '+U (B)', left: '−U (Yw)',
        badge: 'Composite · NTSC', color: STD_COLORS.NTSC,
      };
      case 'PAL': return {
        // Same U/V axes. PAL burst alternates ±135° from −U (10:30 / 7:30 positions)
        // Target boxes: 75%+100% EBU bars, 2 sets per colour (±V alternation)
        top: '+V (R)', bottom: '−V (Cy)', right: '+U (B)', left: '−U (Yw)',
        badge: 'Composite · PAL  □±V', color: STD_COLORS.PAL,
      };
      default: return {
        // Cb = horizontal (B↔Yw), Cr = vertical (R↔Cy)
        top: '+Cr (R)', bottom: '−Cr (Cy)', right: '+Cb (B)', left: '−Cb (Yw)',
        badge: `Component · ${this.standard}`, color: STD_COLORS[this.standard] || '#888',
      };
    }
  }

  // ── scope background ────────────────────────────────────────────────────

  _scopeGeometry() {
    const pad    = 36;
    const radius = Math.min(this._w, this._h) / 2 - pad;
    const cx     = this._w / 2;
    const cy     = this._h / 2;
    return { cx, cy, radius };
  }

  _drawBackground(ctx, cx, cy, radius) {
    const labels = this._axisLabels();

    // Outer circle
    ctx.beginPath();
    ctx.arc(cx, cy, radius, 0, Math.PI * 2);
    ctx.strokeStyle = '#333';
    ctx.lineWidth   = 1;
    ctx.stroke();

    // Inner rings — 6 levels: 1/6, 2/6, … 6/6
    const RING_LABELS = ['17%', '33%', '50%', '67%', '83%', '100%'];
    for (let ri = 1; ri <= 6; ri++) {
      const pct = ri / 6;
      ctx.beginPath();
      ctx.arc(cx, cy, radius * pct, 0, Math.PI * 2);
      ctx.strokeStyle = ri === 6 ? '#2a2a2a' : '#1e1e1e';
      ctx.lineWidth   = ri % 3 === 0 ? 1 : 0.5; // emphasise 33%, 67%, 100%
      ctx.stroke();

      ctx.fillStyle    = ri % 3 === 0 ? '#444' : '#2a2a2a';
      ctx.font         = '9px monospace';
      ctx.textAlign    = 'left';
      ctx.textBaseline = 'middle';
      ctx.fillText(RING_LABELS[ri - 1], cx + radius * pct + 3, cy);
    }

    // Crosshairs
    ctx.strokeStyle = '#252525';
    ctx.lineWidth   = 1;
    ctx.beginPath(); ctx.moveTo(cx - radius, cy); ctx.lineTo(cx + radius, cy); ctx.stroke();
    ctx.beginPath(); ctx.moveTo(cx, cy - radius); ctx.lineTo(cx, cy + radius); ctx.stroke();

    // Axis labels
    ctx.fillStyle    = '#444';
    ctx.font         = '10px monospace';
    ctx.textAlign    = 'center';
    ctx.textBaseline = 'middle';
    ctx.fillText(labels.top,    cx,               cy - radius - 18);
    ctx.fillText(labels.bottom, cx,               cy + radius + 18);
    ctx.fillText(labels.right,  cx + radius + 30, cy);
    ctx.fillText(labels.left,   cx - radius - 30, cy);

    // Badge (top-right)
    ctx.fillStyle    = labels.color;
    ctx.font         = 'bold 10px monospace';
    ctx.textAlign    = 'right';
    ctx.textBaseline = 'top';
    ctx.fillText(labels.badge, this._w - 8, 8);
  }

  // ── reference targets ───────────────────────────────────────────────────

  static get BASE_COLORS() {
    return [
      { name: 'R',  rgb: [1, 0, 0], color: '#e05555' },
      { name: 'G',  rgb: [0, 1, 0], color: '#55c855' },
      { name: 'B',  rgb: [0, 0, 1], color: '#5577ee' },
      { name: 'Cy', rgb: [0, 1, 1], color: '#44cccc' },
      { name: 'Mg', rgb: [1, 0, 1], color: '#cc44cc' },
      { name: 'Yw', rgb: [1, 1, 0], color: '#cccc44' },
    ];
  }

  _drawReferences(ctx, cx, cy, radius) {
    const isComposite = this.standard === 'NTSC' || this.standard === 'PAL';
    if (isComposite) {
      this._drawCompositeReferences(ctx, cx, cy, radius);
    } else {
      this._drawComponentReferences(ctx, cx, cy, radius);
    }
  }

  // Component: 6-level graduated boxes (same for BT.601 / BT.709 / BT.2020)
  _drawComponentReferences(ctx, cx, cy, radius) {
    const PERCENTAGES = [1/6,  2/6,  3/6,  4/6,  5/6,  1.00];
    const BOX_HALF    = [2,    3,    4,    5,    6,    8   ];
    const OPACITIES   = ['1a', '2a', '33', '44', '66', '99'];

    for (const c of VectorScopeRenderer.BASE_COLORS) {
      for (let pi = 0; pi < PERCENTAGES.length; pi++) {
        const pct  = PERCENTAGES[pi];
        const half = BOX_HALF[pi];
        const { h, v, scale } = this._toDisplayCoords(...c.rgb.map(x => x * pct));
        const x = cx + h * radius * scale;
        const y = cy - v * radius * scale;
        ctx.strokeStyle = c.color + OPACITIES[pi];
        ctx.lineWidth   = 1;
        ctx.strokeRect(x - half, y - half, half * 2, half * 2);
      }
    }

    // Labels at 100% positions
    for (const c of VectorScopeRenderer.BASE_COLORS) {
      const { h: h1, v: v1, scale } = this._toDisplayCoords(...c.rgb);
      const x1    = cx + h1 * radius * scale;
      const y1    = cy - v1 * radius * scale;
      const angle = Math.atan2(y1 - cy, x1 - cx);
      ctx.fillStyle    = c.color + '99';
      ctx.font         = '10px monospace';
      ctx.textAlign    = 'center';
      ctx.textBaseline = 'middle';
      ctx.fillText(c.name, cx + Math.cos(angle) * (radius + 14), cy + Math.sin(angle) * (radius + 14));
    }
  }

  // Composite: 75% and 100% colour-bar targets.
  // PAL adds a second dashed box set mirroring V (±V phase alternation per line).
  _drawCompositeReferences(ctx, cx, cy, radius) {
    const isPAL = this.standard === 'PAL';
    const SCALE = VectorScopeRenderer.COMPOSITE_SCALE;

    // Ref [1,3]: 75% bars = broadcast standard; 100% bars = max saturation
    const LEVELS = [
      { pct: 0.75, half: 4, opacPri: '88', opacMir: '44' },
      { pct: 1.00, half: 7, opacPri: 'cc', opacMir: '55' },
    ];

    for (const c of VectorScopeRenderer.BASE_COLORS) {
      for (const lv of LEVELS) {
        const [r, g, b] = c.rgb.map(x => x * lv.pct);
        const [u, v]    = VectorScopeRenderer.rgbToUV(r, g, b);
        const px   = cx + u * radius * SCALE;
        const py   = cy - v * radius * SCALE;
        const half = lv.half;

        // Primary box (+V, or NTSC single set)
        ctx.strokeStyle = c.color + lv.opacPri;
        ctx.lineWidth   = 1;
        ctx.setLineDash([]);
        ctx.strokeRect(px - half, py - half, half * 2, half * 2);

        // PAL mirrored box at (U, −V) — even-line phase reversal [Ref 3]
        if (isPAL) {
          const pyM = cy + v * radius * SCALE;
          ctx.strokeStyle = c.color + lv.opacMir;
          ctx.setLineDash([2, 2]);
          ctx.strokeRect(px - half, pyM - half, half * 2, half * 2);
          ctx.setLineDash([]);
        }
      }
    }

    // Labels at 100% positions, outside the circle
    for (const c of VectorScopeRenderer.BASE_COLORS) {
      const [u, v] = VectorScopeRenderer.rgbToUV(...c.rgb);
      const px     = cx + u * radius * SCALE;
      const py     = cy - v * radius * SCALE;
      const angle  = Math.atan2(py - cy, px - cx);
      ctx.fillStyle    = c.color + '99';
      ctx.font         = '10px monospace';
      ctx.textAlign    = 'center';
      ctx.textBaseline = 'middle';
      ctx.fillText(c.name, cx + Math.cos(angle) * (radius + 14), cy + Math.sin(angle) * (radius + 14));
    }
  }

  // ── public ──────────────────────────────────────────────────────────────

  drawEmpty() {
    this._syncSize();
    const ctx = this._ctx();
    ctx.fillStyle = '#111';
    ctx.fillRect(0, 0, this._w, this._h);

    const { cx, cy, radius } = this._scopeGeometry();
    this._drawBackground(ctx, cx, cy, radius);
    this._drawReferences(ctx, cx, cy, radius);

    ctx.fillStyle    = '#333';
    ctx.font         = '13px sans-serif';
    ctx.textAlign    = 'center';
    ctx.textBaseline = 'middle';
    ctx.fillText('LUT ファイルを読み込むとベクタースコープが表示されます', cx, cy);
  }

  render(lutData) {
    this._syncSize();
    const ctx = this._ctx();
    ctx.fillStyle = '#111';
    ctx.fillRect(0, 0, this._w, this._h);

    const { cx, cy, radius } = this._scopeGeometry();
    this._drawBackground(ctx, cx, cy, radius);
    this._drawReferences(ctx, cx, cy, radius);

    // 6 levels: ~17%, ~33%, 50%, ~67%, ~83%, 100%
    const PERCENTAGES  = [1/6,  2/6,  3/6,  4/6,  5/6,  1.00];
    const PCT_LABELS   = ['17%', '33%', '50%', '67%', '83%', '100%'];
    const DOT_SIZES    = [2,    3,    4,    5,    6,    7   ];
    const ALPHAS       = [0.30, 0.40, 0.52, 0.64, 0.78, 0.92];

    for (const base of VectorScopeRenderer.BASE_COLORS) {
      for (let pi = 0; pi < PERCENTAGES.length; pi++) {
        const pct           = PERCENTAGES[pi];
        const [r, g, b]     = base.rgb.map(x => x * pct);
        const [oR, oG, oB]  = lutData.apply(r, g, b);
        const { h, v, scale } = this._toDisplayCoords(oR, oG, oB);

        const x = cx + h * radius * scale;
        const y = cy - v * radius * scale;

        ctx.beginPath();
        ctx.arc(x, y, DOT_SIZES[pi], 0, Math.PI * 2);
        ctx.fillStyle   = base.color;
        ctx.globalAlpha = ALPHAS[pi];
        ctx.fill();
        ctx.globalAlpha = 1;
      }
    }

    // Legend — compact single row: dot + label per level
    const lx = 8;
    const ly = this._h - 12;

    PERCENTAGES.forEach((_, i) => {
      const x = lx + i * 40;

      ctx.beginPath();
      ctx.arc(x + DOT_SIZES[i], ly, DOT_SIZES[i], 0, Math.PI * 2);
      ctx.fillStyle   = '#999';
      ctx.globalAlpha = ALPHAS[i];
      ctx.fill();
      ctx.globalAlpha = 1;

      ctx.fillStyle    = '#555';
      ctx.font         = '9px monospace';
      ctx.textAlign    = 'left';
      ctx.textBaseline = 'middle';
      ctx.fillText(PCT_LABELS[i], x + DOT_SIZES[i] * 2 + 2, ly);
    });

    ctx.fillStyle    = '#3a3a3a';
    ctx.font         = '9px monospace';
    ctx.textAlign    = 'left';
    ctx.textBaseline = 'middle';
    ctx.fillText('● LUT out  □ ref', lx + PERCENTAGES.length * 40 + 4, ly);
  }
}
