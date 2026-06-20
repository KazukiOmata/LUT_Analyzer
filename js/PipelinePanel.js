/**
 * Manages the Pipeline panel UI.
 *
 * Each layer row shows:
 *   [▲▼]  [●/○]  [TYPE]  <middle content>  [✕]
 *
 * Middle content per type:
 *   LUT      — filename label (read-only)
 *   Gamut    — <src select> → <dst select>
 *   Transfer — <standard select>  <direction select>
 *
 * All interaction is handled via delegated click/change listeners
 * that persist across render() calls.
 */
class PipelinePanel {
  /**
   * @param {HTMLElement} container  The panel body element (e.g. #pipelineBody)
   * @param {Pipeline}    pipeline
   */
  constructor(container, pipeline) {
    this.container = container;
    this.pipeline  = pipeline;

    container.addEventListener('click',  e => this._handleClick(e));
    container.addEventListener('change', e => this._handleChange(e));
  }

  // ── rendering ─────────────────────────────────────────────────────────────

  render() {
    const { container, pipeline } = this;
    container.innerHTML = '';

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

  // ── row factory ───────────────────────────────────────────────────────────

  _makeRow(layer, i) {
    const last = this.pipeline.layers.length - 1;

    const row = document.createElement('div');
    row.className = 'pipeline-row' + (layer.enabled ? '' : ' disabled');

    row.append(
      this._makeOrder(i, last),
      this._makeToggle(layer, i),
      this._makeBadge(layer),
      this._makeMiddle(layer, i),
      this._makeRemove(i),
    );
    return row;
  }

  _makeOrder(i, last) {
    const wrap = document.createElement('div');
    wrap.className = 'pipeline-order';
    wrap.innerHTML =
      `<button class="pipeline-order-btn" data-dir="up"   data-i="${i}" title="上へ"${i === 0    ? ' disabled' : ''}>▲</button>` +
      `<button class="pipeline-order-btn" data-dir="down" data-i="${i}" title="下へ"${i === last  ? ' disabled' : ''}>▼</button>`;
    return wrap;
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
    span.className  = `pipeline-type-badge pipeline-type-${layer.type.toLowerCase()}`;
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
      wrap.appendChild(lbl);

    } else if (layer instanceof GamutTransform) {
      wrap.appendChild(this._makeSelect(
        GamutTransform.GAMUT_NAMES, layer.srcGamut,
        { 'data-i': i, 'data-gamut-src': '' }, 'pipeline-select',
      ));
      const arrow = document.createElement('span');
      arrow.className   = 'pipeline-arrow';
      arrow.textContent = '→';
      wrap.appendChild(arrow);
      wrap.appendChild(this._makeSelect(
        GamutTransform.GAMUT_NAMES, layer.dstGamut,
        { 'data-i': i, 'data-gamut-dst': '' }, 'pipeline-select',
      ));

    } else if (layer instanceof TransferCurveTransform) {
      wrap.appendChild(this._makeSelect(
        TransferCurveTransform.STANDARD_NAMES, layer.standard,
        { 'data-i': i, 'data-transfer-std': '' }, 'pipeline-select pipeline-select--wide',
      ));
      wrap.appendChild(this._makeSelect(
        ['decode', 'encode'], layer.direction,
        { 'data-i': i, 'data-transfer-dir': '' }, 'pipeline-select',
      ));

    } else {
      // Generic fallback
      const lbl = document.createElement('span');
      lbl.className   = 'pipeline-label';
      lbl.textContent = layer.label;
      wrap.appendChild(lbl);
    }

    return wrap;
  }

  /**
   * Build a <select> element.
   * @param {string[]} options   Option values (value === text)
   * @param {string}   selected  Currently selected value
   * @param {Object}   attrs     dataset attributes to set (key → value)
   * @param {string}   cls       className string
   */
  _makeSelect(options, selected, attrs, cls) {
    const sel = document.createElement('select');
    sel.className = cls;
    for (const [k, v] of Object.entries(attrs)) {
      // data-foo-bar → dataset.fooBar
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

    const btnGamut = document.createElement('button');
    btnGamut.className    = 'pipeline-add-btn';
    btnGamut.dataset.add  = 'gamut';
    btnGamut.textContent  = '＋ Gamut';

    const btnTransfer = document.createElement('button');
    btnTransfer.className   = 'pipeline-add-btn';
    btnTransfer.dataset.add = 'transfer';
    btnTransfer.textContent = '＋ Transfer';

    row.append(lbl, btnGamut, btnTransfer);
    return row;
  }

  // ── interaction ───────────────────────────────────────────────────────────

  _handleClick(e) {
    const { pipeline } = this;

    const orderBtn = e.target.closest('[data-dir]');
    if (orderBtn && !orderBtn.disabled) {
      const i = +orderBtn.dataset.i;
      pipeline.move(i, orderBtn.dataset.dir === 'up' ? i - 1 : i + 1);
      return;
    }

    const togBtn = e.target.closest('.pipeline-toggle-btn');
    if (togBtn) {
      pipeline.toggle(+togBtn.dataset.i);
      return;
    }

    const rmBtn = e.target.closest('.pipeline-remove-btn');
    if (rmBtn) {
      pipeline.remove(+rmBtn.dataset.i);
      return;
    }

    const addBtn = e.target.closest('[data-add]');
    if (addBtn) {
      if (addBtn.dataset.add === 'gamut')    pipeline.add(new GamutTransform());
      if (addBtn.dataset.add === 'transfer') pipeline.add(new TransferCurveTransform());
    }
  }

  _handleChange(e) {
    const sel = e.target;
    if (sel.dataset.i === undefined) return;
    const i     = +sel.dataset.i;
    const layer = this.pipeline.layers[i];

    if ('gamutSrc' in sel.dataset) {
      layer.setGamuts(sel.value, layer.dstGamut);
    } else if ('gamutDst' in sel.dataset) {
      layer.setGamuts(layer.srcGamut, sel.value);
    } else if ('transferStd' in sel.dataset) {
      layer.set(layer.direction, sel.value);
    } else if ('transferDir' in sel.dataset) {
      layer.set(sel.value, layer.standard);
    } else {
      return;
    }

    this.pipeline._emit(); // triggers App.js onChange → redraw + updateInfo
  }
}
