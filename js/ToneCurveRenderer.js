/**
 * Renders an RGB + Luma tone curve on a <canvas>.
 * Feeds a gray ramp (R=G=B) through the LUT and plots each output channel.
 */
class ToneCurveRenderer {
  constructor(canvas) {
    this.canvas  = canvas;
    this.padding = { top: 30, right: 30, bottom: 46, left: 50 };
    this.steps   = 512; // samples along the gray ramp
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

  // ── grid ────────────────────────────────────────────────────────────────

  _drawGrid(ctx) {
    const { top, right, bottom, left } = this.padding;
    const pw = this._w - left - right;
    const ph = this._h - top - bottom;

    // Grid lines
    ctx.strokeStyle = '#252525';
    ctx.lineWidth   = 1;
    for (let i = 0; i <= 4; i++) {
      const x = left + pw * i / 4;
      const y = top  + ph * i / 4;
      ctx.beginPath(); ctx.moveTo(x, top);        ctx.lineTo(x, top + ph); ctx.stroke();
      ctx.beginPath(); ctx.moveTo(left, y);        ctx.lineTo(left + pw, y); ctx.stroke();
    }

    // Diagonal identity
    ctx.strokeStyle = '#333';
    ctx.setLineDash([5, 5]);
    ctx.beginPath();
    ctx.moveTo(left, top + ph);
    ctx.lineTo(left + pw, top);
    ctx.stroke();
    ctx.setLineDash([]);

    // Axis tick labels
    ctx.fillStyle    = '#555';
    ctx.font         = '11px monospace';
    ctx.textAlign    = 'center';
    ctx.textBaseline = 'top';
    for (let i = 0; i <= 4; i++) {
      ctx.fillText(`${i * 25}%`, left + pw * i / 4, top + ph + 6);
    }
    ctx.textAlign    = 'right';
    ctx.textBaseline = 'middle';
    for (let i = 0; i <= 4; i++) {
      ctx.fillText(`${100 - i * 25}%`, left - 6, top + ph * i / 4);
    }

    // Axis titles
    ctx.fillStyle    = '#666';
    ctx.font         = '12px sans-serif';
    ctx.textAlign    = 'center';
    ctx.textBaseline = 'bottom';
    ctx.fillText('Input (gray ramp)', left + pw / 2, this._h - 2);

    ctx.save();
    ctx.translate(13, top + ph / 2);
    ctx.rotate(-Math.PI / 2);
    ctx.textBaseline = 'top';
    ctx.fillText('Output', 0, 0);
    ctx.restore();
  }

  // ── public ──────────────────────────────────────────────────────────────

  drawEmpty() {
    this._syncSize();
    const ctx = this._ctx();
    ctx.fillStyle = '#111';
    ctx.fillRect(0, 0, this._w, this._h);
    this._drawGrid(ctx);

    ctx.fillStyle    = '#333';
    ctx.font         = '13px sans-serif';
    ctx.textAlign    = 'center';
    ctx.textBaseline = 'middle';
    ctx.fillText('LUT ファイルを読み込むとトーンカーブが表示されます', this._w / 2, this._h / 2);
  }

  render(lutData) {
    this._syncSize();
    const ctx = this._ctx();
    const { top, right, bottom, left } = this.padding;
    const pw = this._w - left - right;
    const ph = this._h - top - bottom;

    ctx.fillStyle = '#111';
    ctx.fillRect(0, 0, this._w, this._h);
    this._drawGrid(ctx);

    const toX = v => left + Math.max(0, Math.min(1, v)) * pw;
    const toY = v => top  + (1 - Math.max(0, Math.min(1, v))) * ph;

    // ch: 0/1/2 = R/G/B, -1 = BT.709 luma, -2 = BT.2020 luma
    const CHANNELS = [
      { label: 'Y BT.2020', color: '#cc9944', ch: -2, width: 1.0, dash: [4, 3] },
      { label: 'Y BT.709',  color: '#888888', ch: -1, width: 1.0, dash: [] },
      { label: 'R',         color: '#e05555', ch: 0,  width: 1.5, dash: [] },
      { label: 'G',         color: '#55c855', ch: 1,  width: 1.5, dash: [] },
      { label: 'B',         color: '#4477dd', ch: 2,  width: 1.5, dash: [] },
    ];

    for (const { ch, color, width, dash } of CHANNELS) {
      ctx.beginPath();
      ctx.strokeStyle = color;
      ctx.lineWidth   = width;
      ctx.setLineDash(dash);

      for (let i = 0; i < this.steps; i++) {
        const t         = i / (this.steps - 1);
        const [r, g, b] = lutData.apply(t, t, t);
        const out =
          ch === -1 ? 0.2126 * r + 0.7152 * g + 0.0722 * b :  // BT.709
          ch === -2 ? 0.2627 * r + 0.6780 * g + 0.0593 * b :  // BT.2020
          [r, g, b][ch];
        const x = toX(t);
        const y = toY(out);
        i === 0 ? ctx.moveTo(x, y) : ctx.lineTo(x, y);
      }
      ctx.stroke();
      ctx.setLineDash([]);
    }

    // Legend (bottom-right of plot area)
    const lx = left + pw - 8;
    const ly = top + ph - 8;
    [...CHANNELS].reverse().forEach(({ label, color, width, dash }, i) => {
      const y = ly - i * 18;
      ctx.strokeStyle = color;
      ctx.lineWidth   = width;
      ctx.setLineDash(dash);
      ctx.beginPath();
      ctx.moveTo(lx - 72, y);
      ctx.lineTo(lx - 52, y);
      ctx.stroke();
      ctx.setLineDash([]);
      ctx.fillStyle    = color;
      ctx.font         = '11px monospace';
      ctx.textAlign    = 'left';
      ctx.textBaseline = 'middle';
      ctx.fillText(label, lx - 48, y);
    });
  }
}
