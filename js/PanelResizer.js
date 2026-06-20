/**
 * Drag-to-resize between two horizontally adjacent flex panels.
 * - Pointer Events (mouse + touch)
 * - Double-click on handle to reset to default split
 */
class PanelResizer {
  /**
   * @param {HTMLElement} handle   The vertical drag bar element
   * @param {HTMLElement} leftEl   Left panel (flex-basis will be set)
   * @param {HTMLElement} rightEl  Right panel
   * @param {object}      opts
   * @param {number}      [opts.minPct=15]  Minimum left width in %
   * @param {number}      [opts.maxPct=85]  Maximum left width in %
   */
  constructor(handle, leftEl, rightEl, { minPct = 15, maxPct = 85 } = {}) {
    this._handle = handle;
    this._left   = leftEl;
    this._right  = rightEl;
    this._minPct = minPct;
    this._maxPct = maxPct;
    this._bind();
  }

  _bind() {
    this._handle.addEventListener('pointerdown', e => {
      if (e.button !== 0) return;
      e.preventDefault();
      this._handle.setPointerCapture(e.pointerId);
      this._handle.classList.add('dragging');

      const totalW    = this._left.parentElement.clientWidth - this._handle.offsetWidth;
      const startX    = e.clientX;
      const startLeft = this._left.getBoundingClientRect().width;

      const onMove = e => {
        const pct = Math.max(this._minPct,
                    Math.min(this._maxPct,
                    (startLeft + e.clientX - startX) / totalW * 100));
        this._left.style.flexBasis  = `${pct}%`;
        this._right.style.flexBasis = `${100 - pct}%`;
      };

      const onUp = () => {
        this._handle.classList.remove('dragging');
        this._handle.removeEventListener('pointermove', onMove);
        this._handle.removeEventListener('pointerup',   onUp);
        window.dispatchEvent(new Event('resize')); // re-sync canvas DPR buffers
      };

      this._handle.addEventListener('pointermove', onMove);
      this._handle.addEventListener('pointerup',   onUp);
    });

    // Double-click: reset to CSS default
    this._handle.addEventListener('dblclick', () => {
      this._left.style.flexBasis  = '';
      this._right.style.flexBasis = '';
      window.dispatchEvent(new Event('resize'));
    });
  }
}
