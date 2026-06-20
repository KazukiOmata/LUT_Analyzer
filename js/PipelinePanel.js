/**
 * Manages the Pipeline panel UI.
 *
 * Renders layer rows (enable toggle, up/down reorder, type badge, label, remove button)
 * and add-layer controls. All interaction is handled via a single delegated click listener.
 *
 * Usage:
 *   const panel = new PipelinePanel(bodyEl, pipeline);
 *   panel.render(); // call once to initialise; pipeline.onChange handles subsequent updates
 */
class PipelinePanel {
  /**
   * @param {HTMLElement} container  The panel body element (e.g. #pipelineBody)
   * @param {Pipeline}    pipeline
   */
  constructor(container, pipeline) {
    this.container = container;
    this.pipeline  = pipeline;

    // Single delegated listener — persists across render() calls
    container.addEventListener('click', e => this._handleClick(e));
  }

  // ── rendering ─────────────────────────────────────────────────────────────

  render() {
    const { container, pipeline } = this;
    container.innerHTML = '';

    if (pipeline.layers.length === 0) {
      const empty = document.createElement('div');
      empty.className = 'pipeline-empty';
      empty.textContent = 'レイヤーなし — LUT を読み込むか下のボタンで追加';
      container.appendChild(empty);
    } else {
      pipeline.layers.forEach((layer, i) => {
        container.appendChild(this._makeRow(layer, i));
      });
    }

    container.appendChild(this._makeAddRow());
  }

  _makeRow(layer, i) {
    const { pipeline } = this;
    const last = pipeline.layers.length - 1;

    const row = document.createElement('div');
    row.className = 'pipeline-row' + (layer.enabled ? '' : ' disabled');

    // Up / Down buttons
    const order = document.createElement('div');
    order.className = 'pipeline-order';
    order.innerHTML =
      `<button class="pipeline-order-btn" data-dir="up"   data-i="${i}" title="上へ"${i === 0    ? ' disabled' : ''}>▲</button>` +
      `<button class="pipeline-order-btn" data-dir="down" data-i="${i}" title="下へ"${i === last  ? ' disabled' : ''}>▼</button>`;

    // Enable toggle
    const tog = document.createElement('button');
    tog.className = 'pipeline-toggle-btn ' + (layer.enabled ? 'on' : 'off');
    tog.dataset.i = i;
    tog.title     = layer.enabled ? '無効化' : '有効化';
    tog.textContent = layer.enabled ? '●' : '○';

    // Type badge
    const badge = document.createElement('span');
    badge.className = `pipeline-type-badge pipeline-type-${layer.type.toLowerCase()}`;
    badge.textContent = layer.type;

    // Label
    const label = document.createElement('span');
    label.className = 'pipeline-label';
    label.title     = layer.label;
    label.textContent = layer.label;

    // Remove button
    const rm = document.createElement('button');
    rm.className = 'pipeline-remove-btn';
    rm.dataset.i = i;
    rm.title     = '削除';
    rm.textContent = '✕';

    row.append(order, tog, badge, label, rm);
    return row;
  }

  _makeAddRow() {
    const row = document.createElement('div');
    row.className = 'pipeline-add-row';

    const lbl = document.createElement('span');
    lbl.className = 'pipeline-add-label';
    lbl.textContent = '追加';

    const btnGamut = document.createElement('button');
    btnGamut.className = 'pipeline-add-btn';
    btnGamut.dataset.add = 'gamut';
    btnGamut.textContent = '＋ Gamut';

    const btnTransfer = document.createElement('button');
    btnTransfer.className = 'pipeline-add-btn';
    btnTransfer.dataset.add = 'transfer';
    btnTransfer.textContent = '＋ Transfer';

    row.append(lbl, btnGamut, btnTransfer);
    return row;
  }

  // ── interaction ───────────────────────────────────────────────────────────

  _handleClick(e) {
    const { pipeline } = this;

    // Up / Down reorder
    const orderBtn = e.target.closest('[data-dir]');
    if (orderBtn && !orderBtn.disabled) {
      const i = +orderBtn.dataset.i;
      pipeline.move(i, orderBtn.dataset.dir === 'up' ? i - 1 : i + 1);
      return;
    }

    // Enable / disable toggle
    const togBtn = e.target.closest('.pipeline-toggle-btn');
    if (togBtn) {
      pipeline.toggle(+togBtn.dataset.i);
      return;
    }

    // Remove layer
    const rmBtn = e.target.closest('.pipeline-remove-btn');
    if (rmBtn) {
      pipeline.remove(+rmBtn.dataset.i);
      return;
    }

    // Add layer
    const addBtn = e.target.closest('[data-add]');
    if (addBtn) {
      if (addBtn.dataset.add === 'gamut')    pipeline.add(new GamutTransform());
      if (addBtn.dataset.add === 'transfer') pipeline.add(new TransferCurveTransform());
    }
  }
}
