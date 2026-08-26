/**
 * Manages the Pipeline panel UI.
 *
 * Each layer row shows:
 *   [⠿]  [●/○]  [TYPE]  <middle content>  [▲▼]  [✕]
 *
 * Middle content per type:
 *   LUT      — filename label (read-only)
 *   Gamut    — <src select> → <dst select>
 *   Transfer — <src select> → <dst select>
 *
 * Reordering: drag the ⠿ grip — a live floating clone follows the pointer.
 * ▲▼ buttons also work for keyboard-friendly reordering.
 */
class PipelinePanel {
  /**
   * @param {HTMLElement} container  The panel body element (e.g. #pipelineBody)
   * @param {Pipeline}    pipeline
   */
  /**
   * @param {HTMLElement} container
   * @param {Pipeline}    pipeline
   * @param {Object}      [callbacks]
   * @param {function}    [callbacks.onAddLUT]     Called when '＋ LUT' is clicked
   * @param {function(i)} [callbacks.onReloadLUT]  Called when ⟳ on a LUT row is clicked
   */
  constructor(container, pipeline, callbacks = {}) {
    this.container  = container;
    this.pipeline   = pipeline;
    this.callbacks  = callbacks;

    // Drag state
    this._dragIndex = null;
    this._dropIndex = null;
    this._ghost     = null;
    this._pointerId = null;
    this._ghostOffY = 0;

    // Bound document-level handlers (added / removed dynamically)
    this._boundMove   = e => this._onPointerMove(e);
    this._boundUp     = e => this._onPointerUp(e);
    this._boundCancel = e => this._cancelDrag();

    container.addEventListener('click',       e => this._handleClick(e));
    container.addEventListener('change',      e => this._handleChange(e));
    container.addEventListener('pointerdown', e => this._onPointerDown(e));
  }

  // ── rendering ─────────────────────────────────────────────────────────────

  render() {
    const { container, pipeline } = this;
    container.innerHTML = '';

    // Fixed start row (always present, not removable)
    container.appendChild(this._makeStartRow());

    if (pipeline.layers.length === 0) {
      const empty = document.createElement('div');
      empty.className   = 'pipeline-empty';
      empty.textContent = 'レイヤーなし — LUT を読み込むか下のボタンで追加';
      container.appendChild(empty);
    } else {
      pipeline.layers.forEach((layer, i) => {
        container.appendChild(this._makeRow(layer, i));
      });
    }

    container.appendChild(this._makeAddRow());
  }

  // ── start row ────────────────────────────────────────────────────────────

  _makeStartRow() {
    const { pipeline } = this;
    const row = document.createElement('div');
    row.className = 'pipeline-row pipeline-start-row';

    const badge = document.createElement('span');
    badge.className   = 'pipeline-type-badge pipeline-type-start';
    badge.textContent = 'START';

    const middle = document.createElement('div');
    middle.className = 'pipeline-middle';

    const group = document.createElement('div');
    group.className = 'pipeline-cs-group';
    group.appendChild(this._makeSelect(
      GamutTransform.GAMUT_NAMES, pipeline.startGamut,
      { 'data-start-gamut': '' }, 'pipeline-select pipeline-select--gamut',
    ));
    group.appendChild(this._makeSelect(
      TransferCurveTransform.STANDARD_NAMES, pipeline.startTransfer,
      { 'data-start-transfer': '' }, 'pipeline-select pipeline-select--transfer',
    ));
    middle.appendChild(group);
    row.append(badge, middle);
    return row;
  }

  // ── row factory ───────────────────────────────────────────────────────────

  _makeRow(layer, i) {
    const last = this.pipeline.layers.length - 1;

    const row = document.createElement('div');
    row.className = 'pipeline-row' + (layer.enabled ? '' : ' disabled');
    row.dataset.i = i;

    row.append(
      this._makeDragHandle(i),
      this._makeToggle(layer, i),
      this._makeBadge(layer),
      this._makeMiddle(layer, i),
      this._makeOrder(i, last),
      this._makeRemove(i),
    );
    return row;
  }

  _makeDragHandle(i) {
    const span = document.createElement('span');
    span.className        = 'pipeline-drag-handle';
    span.dataset.dragSrc  = i;
    span.title            = 'ドラッグで並べ替え';
    span.textContent      = '⠿';
    return span;
  }

  _makeToggle(layer, i) {
    const btn = document.createElement('button');
    btn.className   = 'pipeline-toggle-btn ' + (layer.enabled ? 'on' : 'off');
    btn.dataset.i   = i;
    btn.title       = layer.enabled ? '無効化' : '有効化';
    btn.textContent = layer.enabled ? '●' : '○';
    return btn;
  }

  _makeBadge(layer) {
    const span = document.createElement('span');
    span.className   = `pipeline-type-badge pipeline-type-${layer.type.toLowerCase()}`;
    span.textContent = layer.type;
    return span;
  }

  _makeMiddle(layer, i) {
    const wrap = document.createElement('div');
    wrap.className = 'pipeline-middle';

    if (layer instanceof LUTTransform) {
      const lbl = document.createElement('span');
      lbl.className   = 'pipeline-label';
      lbl.title       = layer.label;
      lbl.textContent = layer.label;

      const reload = document.createElement('button');
      reload.className        = 'pipeline-reload-btn';
      reload.dataset.reloadI  = i;
      reload.title            = 'LUTファイルを差し替え';
      reload.textContent      = '⟳';

      wrap.append(lbl, reload);

    } else if (layer instanceof ColorspaceTransform) {
      // Input group: [Gamut▼] [Transfer▼]
      const inGroup = document.createElement('div');
      inGroup.className = 'pipeline-cs-group';
      inGroup.appendChild(this._makeSelect(
        GamutTransform.GAMUT_NAMES,             layer.srcGamut,
        { 'data-i': i, 'data-cs-src-gamut': ''    }, 'pipeline-select pipeline-select--gamut',
      ));
      inGroup.appendChild(this._makeSelect(
        TransferCurveTransform.STANDARD_NAMES,  layer.srcTransfer,
        { 'data-i': i, 'data-cs-src-transfer': '' }, 'pipeline-select pipeline-select--transfer',
      ));
      wrap.appendChild(inGroup);

      wrap.appendChild(this._makeArrow());

      // Output group: [Gamut▼] [Transfer▼]
      const outGroup = document.createElement('div');
      outGroup.className = 'pipeline-cs-group';
      outGroup.appendChild(this._makeSelect(
        GamutTransform.GAMUT_NAMES,             layer.dstGamut,
        { 'data-i': i, 'data-cs-dst-gamut': ''    }, 'pipeline-select pipeline-select--gamut',
      ));
      outGroup.appendChild(this._makeSelect(
        TransferCurveTransform.STANDARD_NAMES,  layer.dstTransfer,
        { 'data-i': i, 'data-cs-dst-transfer': '' }, 'pipeline-select pipeline-select--transfer',
      ));
      wrap.appendChild(outGroup);

    } else {
      const lbl = document.createElement('span');
      lbl.className   = 'pipeline-label';
      lbl.textContent = layer.label;
      wrap.appendChild(lbl);
    }

    return wrap;
  }

  _makeArrow() {
    const span = document.createElement('span');
    span.className   = 'pipeline-arrow';
    span.textContent = '→';
    return span;
  }

  _makeSelect(options, selected, attrs, cls) {
    const sel = document.createElement('select');
    sel.className = cls;
    for (const [k, v] of Object.entries(attrs)) {
      const key = k.replace(/^data-/, '').replace(/-([a-z])/g, (_, c) => c.toUpperCase());
      sel.dataset[key] = v;
    }
    for (const opt of options) {
      const el = document.createElement('option');
      el.value       = opt;
      el.textContent = opt;
      if (opt === selected) el.selected = true;
      sel.appendChild(el);
    }
    return sel;
  }

  _makeOrder(i, last) {
    const wrap = document.createElement('div');
    wrap.className = 'pipeline-order';
    wrap.innerHTML =
      `<button class="pipeline-order-btn" data-dir="up"   data-i="${i}" title="上へ"${i === 0   ? ' disabled' : ''}>▲</button>` +
      `<button class="pipeline-order-btn" data-dir="down" data-i="${i}" title="下へ"${i === last ? ' disabled' : ''}>▼</button>`;
    return wrap;
  }

  _makeRemove(i) {
    const btn = document.createElement('button');
    btn.className   = 'pipeline-remove-btn';
    btn.dataset.i   = i;
    btn.title       = '削除';
    btn.textContent = '✕';
    return btn;
  }

  _makeAddRow() {
    const row = document.createElement('div');
    row.className = 'pipeline-add-row';

    const lbl = document.createElement('span');
    lbl.className   = 'pipeline-add-label';
    lbl.textContent = '追加';

    const btnLUT = document.createElement('button');
    btnLUT.className   = 'pipeline-add-btn';
    btnLUT.dataset.add = 'lut';
    btnLUT.textContent = '＋ LUT';

    const btnCS = document.createElement('button');
    btnCS.className   = 'pipeline-add-btn';
    btnCS.dataset.add = 'colorspace';
    btnCS.textContent = '＋ Colorspace';

    row.append(lbl, btnLUT, btnCS);
    return row;
  }

  // ── click / select interaction ────────────────────────────────────────────

  _handleClick(e) {
    const { pipeline } = this;

    const orderBtn = e.target.closest('[data-dir]');
    if (orderBtn && !orderBtn.disabled) {
      const i = +orderBtn.dataset.i;
      pipeline.move(i, orderBtn.dataset.dir === 'up' ? i - 1 : i + 1);
      return;
    }

    const togBtn = e.target.closest('.pipeline-toggle-btn');
    if (togBtn) { pipeline.toggle(+togBtn.dataset.i); return; }

    const rmBtn = e.target.closest('.pipeline-remove-btn');
    if (rmBtn) { pipeline.remove(+rmBtn.dataset.i); return; }

    const reloadBtn = e.target.closest('[data-reload-i]');
    if (reloadBtn) {
      this.callbacks.onReloadLUT?.(+reloadBtn.dataset.reloadI);
      return;
    }

    const addBtn = e.target.closest('[data-add]');
    if (addBtn) {
      if (addBtn.dataset.add === 'colorspace') pipeline.add(new ColorspaceTransform());
      if (addBtn.dataset.add === 'lut')        this.callbacks.onAddLUT?.();
    }
  }

  _handleChange(e) {
    const sel = e.target;
    const { pipeline } = this;

    // Start row selects
    if ('startGamut' in sel.dataset) {
      pipeline.setStart(sel.value, pipeline.startTransfer);
      return;
    }
    if ('startTransfer' in sel.dataset) {
      pipeline.setStart(pipeline.startGamut, sel.value);
      return;
    }

    if (sel.dataset.i === undefined) return;
    const i     = +sel.dataset.i;
    const layer = pipeline.layers[i];

    if      ('csSrcGamut'     in sel.dataset) layer.set(sel.value,       layer.srcTransfer, layer.dstGamut,    layer.dstTransfer);
    else if ('csSrcTransfer'  in sel.dataset) layer.set(layer.srcGamut,  sel.value,         layer.dstGamut,    layer.dstTransfer);
    else if ('csDstGamut'     in sel.dataset) layer.set(layer.srcGamut,  layer.srcTransfer, sel.value,         layer.dstTransfer);
    else if ('csDstTransfer'  in sel.dataset) layer.set(layer.srcGamut,  layer.srcTransfer, layer.dstGamut,    sel.value);
    else return;

    pipeline._emit();
  }

  // ── pointer drag-and-drop ─────────────────────────────────────────────────

  _onPointerDown(e) {
    const handle = e.target.closest('.pipeline-drag-handle');
    if (!handle) return;
    e.preventDefault();

    const i   = +handle.dataset.dragSrc;
    const row = handle.closest('.pipeline-row');
    const rect = row.getBoundingClientRect();

    this._dragIndex = i;
    this._dropIndex = null;
    this._pointerId = e.pointerId;
    this._ghostOffY = e.clientY - rect.top;

    // Create floating clone
    const ghost = row.cloneNode(true);
    ghost.className += ' pipeline-ghost';
    ghost.style.width = rect.width + 'px';
    ghost.style.left  = rect.left  + 'px';
    ghost.style.top   = rect.top   + 'px';
    document.body.appendChild(ghost);
    this._ghost = ghost;

    // Mark original row as placeholder
    row.classList.add('pipeline-dragging');

    document.addEventListener('pointermove',   this._boundMove);
    document.addEventListener('pointerup',     this._boundUp);
    document.addEventListener('pointercancel', this._boundCancel);
  }

  _onPointerMove(e) {
    if (e.pointerId !== this._pointerId) return;

    // Move ghost
    this._ghost.style.top = (e.clientY - this._ghostOffY) + 'px';

    // Determine drop target: hide ghost briefly so it doesn't block hit-test
    this._ghost.style.visibility = 'hidden';
    const el = document.elementFromPoint(e.clientX, e.clientY);
    this._ghost.style.visibility = '';

    // Clear previous indicators
    this.container.querySelectorAll('.pipeline-row').forEach(r => {
      r.classList.remove('drag-over-top', 'drag-over-bottom');
    });

    const targetRow = el?.closest('.pipeline-row[data-i]');
    if (!targetRow) { this._dropIndex = null; return; }

    const ti = +targetRow.dataset.i;
    if (ti === this._dragIndex) { this._dropIndex = null; return; }

    // Show indicator line above or below depending on cursor position
    const tRect    = targetRow.getBoundingClientRect();
    const isTop    = e.clientY < tRect.top + tRect.height / 2;
    this._dropIndex = isTop ? ti : ti + (ti > this._dragIndex ? 0 : 1);
    // Simpler: just highlight whole row and place after
    this._dropIndex = ti;
    targetRow.classList.add(isTop ? 'drag-over-top' : 'drag-over-bottom');
  }

  _onPointerUp(e) {
    if (e.pointerId !== this._pointerId) return;
    this._finishDrag();
  }

  _cancelDrag() {
    this._finishDrag(true);
  }

  _finishDrag(cancel = false) {
    document.removeEventListener('pointermove',   this._boundMove);
    document.removeEventListener('pointerup',     this._boundUp);
    document.removeEventListener('pointercancel', this._boundCancel);

    this._ghost?.remove();
    this._ghost = null;

    const from = this._dragIndex;
    const to   = this._dropIndex;
    this._dragIndex = null;
    this._dropIndex = null;
    this._pointerId = null;

    if (!cancel && to !== null && to !== from) {
      this.pipeline.move(from, to); // triggers onChange → render()
    } else {
      this.render(); // clean up dragging classes
    }
  }
}
