/**
 * Main application controller.
 * Wires up the file input, parsers, and renderers.
 */
class App {
  constructor() {
    this.pipeline    = new Pipeline();
    this.toneCurve   = new ToneCurveRenderer(document.getElementById('toneCurveCanvas'));
    this.vectorScope = new VectorScopeRenderer(document.getElementById('vectorScopeCanvas'));

    this._setupUI();
    this._setupCollapse();
    this._setupResizer();
    this._setupInspector();
    this._setupPipeline();
    this._setupExposureTable();
    this.toneCurve.drawEmpty();
    this.vectorScope.drawEmpty();
  }

  // ── UI setup ─────────────────────────────────────────────────────────────

  _setupUI() {
    const dropZone  = document.getElementById('dropZone');
    const fileInput = document.getElementById('fileInput');

    // File picker
    fileInput.addEventListener('change', e => {
      const file = e.target.files[0];
      if (file) this._loadFile(file);
    });

    // Drag-and-drop
    dropZone.addEventListener('dragover', e => {
      e.preventDefault();
      dropZone.classList.add('dragover');
    });
    dropZone.addEventListener('dragleave', () => dropZone.classList.remove('dragover'));
    dropZone.addEventListener('drop', e => {
      e.preventDefault();
      dropZone.classList.remove('dragover');
      const file = e.dataTransfer.files[0];
      if (file) this._loadFile(file);
    });

    // Vectorscope standard toggle (BT.601 / BT.709 / BT.2020)
    document.getElementById('vecStdToggle').addEventListener('click', e => {
      const btn = e.target.closest('.std-btn');
      if (!btn) return;
      document.querySelectorAll('#vecStdToggle .std-btn').forEach(b => b.classList.remove('active'));
      btn.classList.add('active');
      this.vectorScope.standard = btn.dataset.std;
      if (this.pipeline.layers.length > 0) this.vectorScope.render(this.pipeline);
      else this.vectorScope.drawEmpty();
    });

    // Interpolation toggle (Trilinear / Tetrahedral) — applies to all 3D LUT layers
    document.getElementById('interpToggle').addEventListener('click', e => {
      const btn = e.target.closest('.std-btn');
      if (!btn) return;
      document.querySelectorAll('#interpToggle .std-btn').forEach(b => b.classList.remove('active'));
      btn.classList.add('active');
      this.pipeline.layers.forEach(l => {
        if (l instanceof LUTTransform && l.lutData.type === '3D') {
          l.lutData.interp = btn.dataset.interp;
        }
      });
      if (this.pipeline.layers.length > 0) {
        this._redraw();
        this._updateInspector(parseFloat(document.getElementById('inspectorSlider').value));
      }
    });

    // Redraw on resize to sync canvas buffer to new CSS size
    window.addEventListener('resize', () => this._redraw());
  }

  // ── panel collapse ────────────────────────────────────────────────────────

  _setupCollapse() {
    document.querySelectorAll('.panel-toggle').forEach(btn => {
      btn.addEventListener('click', () => {
        const panel = document.getElementById(btn.dataset.panel);
        if (!panel) return;
        panel.classList.toggle('collapsed');
        // After expand, re-sync canvas sizes on next frame
        if (!panel.classList.contains('collapsed')) {
          requestAnimationFrame(() => this._redraw());
        }
      });
    });
  }

  // ── pipeline panel ────────────────────────────────────────────────────────

  _setupPipeline() {
    this._pipelinePanel = new PipelinePanel(
      document.getElementById('pipelineBody'),
      this.pipeline,
      {
        onAddLUT:    ()  => this._openLUTFilePicker({ append: true }),
        onReloadLUT: (i) => this._openLUTFilePicker({ replaceIndex: i }),
      },
    );
    this._pipelinePanel.render();

    this.pipeline.onChange(() => {
      this._pipelinePanel.render();
      this._redraw();
      this._updateInfo();
      this._updateInspector(parseFloat(document.getElementById('inspectorSlider').value));
      this._updateExposureTable();
    });
  }

  // ── panel resizer ─────────────────────────────────────────────────────────

  _setupResizer() {
    this._resizer = new PanelResizer(
      document.getElementById('resizeHandle'),
      document.getElementById('toneCurvePanel'),
      document.getElementById('vectorScopePanel'),
    );
  }

  // ── inspector ─────────────────────────────────────────────────────────────

  _setupInspector() {
    const slider   = document.getElementById('inspectorSlider');
    const numInput = document.getElementById('inspectorValue');

    const onSlider = () => {
      const v = parseFloat(slider.value);
      numInput.value = v.toFixed(3);
      this._updateInspector(v);
    };

    const onNumber = () => {
      const v = Math.max(0, Math.min(1, parseFloat(numInput.value) || 0));
      slider.value = v;
      this._updateInspector(v);
    };

    slider.addEventListener('input', onSlider);
    numInput.addEventListener('input', onNumber);
    numInput.addEventListener('change', onNumber); // handle manual entry + blur

    // Initialise swatch with default value
    this._updateInspector(parseFloat(slider.value));
  }

  _updateInspector(v) {
    // IRE: 0.0 → 0 IRE, 1.0 → 100 IRE (linear, no legal/extended range clamping)
    const toIRE  = val => (val * 100).toFixed(1);
    const gray   = Math.round(v * 255);
    const to8    = ch => Math.round(Math.max(0, Math.min(1, ch)) * 255);

    document.getElementById('inputSwatch').style.background = `rgb(${gray},${gray},${gray})`;
    document.getElementById('inputIRE').textContent = toIRE(v);

    if (this.pipeline.layers.length === 0) {
      ['outR', 'outG', 'outB', 'outY', 'outY2020'].forEach(id => {
        document.getElementById(id).textContent = '—';
      });
      ['outR8', 'outG8', 'outB8', 'outY8', 'outY20208'].forEach(id => {
        document.getElementById(id).textContent = '';
      });
      document.getElementById('outYIRE').textContent    = '—';
      document.getElementById('outY2020IRE').textContent = '—';
      document.getElementById('outputSwatch').style.background = '#222';
      return;
    }

    const [r, g, b] = this.pipeline.apply(v, v, v);
    const y709  = 0.2126 * r + 0.7152 * g + 0.0722 * b;  // BT.709
    const y2020 = 0.2627 * r + 0.6780 * g + 0.0593 * b;  // BT.2020

    document.getElementById('outR').textContent       = r.toFixed(4);
    document.getElementById('outG').textContent       = g.toFixed(4);
    document.getElementById('outB').textContent       = b.toFixed(4);
    document.getElementById('outY').textContent       = y709.toFixed(4);
    document.getElementById('outY2020').textContent   = y2020.toFixed(4);
    document.getElementById('outR8').textContent      = `(${to8(r)})`;
    document.getElementById('outG8').textContent      = `(${to8(g)})`;
    document.getElementById('outB8').textContent      = `(${to8(b)})`;
    document.getElementById('outY8').textContent      = `(${to8(y709)})`;
    document.getElementById('outY20208').textContent  = `(${to8(y2020)})`;
    document.getElementById('outYIRE').textContent    = `${toIRE(y709)} IRE`;
    document.getElementById('outY2020IRE').textContent = `${toIRE(y2020)} IRE`;

    document.getElementById('outputSwatch').style.background =
      `rgb(${to8(r)},${to8(g)},${to8(b)})`;
  }

  // ── file loading ──────────────────────────────────────────────────────────

  /**
   * Open a file picker and load a LUT file.
   * @param {Object}  [opts]
   * @param {boolean} [opts.append=false]       Always add as a new layer (ignores existing LUTs)
   * @param {number}  [opts.replaceIndex=-1]    Replace the layer at this pipeline index
   */
  _openLUTFilePicker({ append = false, replaceIndex = -1 } = {}) {
    const input = document.createElement('input');
    input.type   = 'file';
    input.accept = '.cube,.3dl';
    input.addEventListener('change', e => {
      const file = e.target.files[0];
      if (file) this._loadFile(file, { append, replaceIndex });
    });
    input.click();
  }

  /**
   * @param {File}   file
   * @param {Object} [opts]
   * @param {boolean} [opts.append]        Append regardless of existing LUT layers
   * @param {number}  [opts.replaceIndex]  Replace pipeline layer at this index
   */
  _loadFile(file, { append = false, replaceIndex = -1 } = {}) {
    const reader = new FileReader();
    reader.onload = e => {
      try {
        const parser    = LUTParserFactory.create(file.name);
        const lutData   = parser.parse(e.target.result, file.name);
        const transform = new LUTTransform(lutData);

        if (replaceIndex >= 0) {
          this.pipeline.replace(replaceIndex, transform);
        } else if (append) {
          this.pipeline.add(transform);
        } else {
          // Drop-zone default: replace first LUT layer, or add if none exists
          const existingIdx = this.pipeline.layers.findIndex(l => l instanceof LUTTransform);
          if (existingIdx >= 0) {
            this.pipeline.replace(existingIdx, transform);
          } else {
            this.pipeline.add(transform);
          }
        }

        // Reset interp toggle to trilinear for the freshly loaded LUT
        document.querySelectorAll('#interpToggle .std-btn').forEach(btn => {
          btn.classList.toggle('active', btn.dataset.interp === 'trilinear');
        });
      } catch (err) {
        this._showError(err.message);
      }
    };
    reader.onerror = () => this._showError('ファイルの読み込みに失敗しました');
    reader.readAsText(file);
  }

  _redraw() {
    if (this.pipeline.layers.length > 0) {
      this.toneCurve.render(this.pipeline);
      this.vectorScope.render(this.pipeline);
    } else {
      this.toneCurve.drawEmpty();
      this.vectorScope.drawEmpty();
    }
  }

  // ── info panel ────────────────────────────────────────────────────────────

  _updateInfo() {
    const lutLayers = this.pipeline.layers.filter(l => l instanceof LUTTransform);
    if (lutLayers.length === 0) {
      document.getElementById('lutInfo').hidden      = true;
      document.getElementById('interpToggle').hidden = true;
      return;
    }

    // Show first LUT's metadata; suffix count if multiple
    const lutData = lutLayers[0].lutData;
    const sizeStr = lutData.type === '3D'
      ? `${lutData.size}³ (${lutData.size ** 3} points)`
      : `${lutData.size} points`;
    const nameStr = lutLayers.length > 1
      ? `${lutData.filename}  (+${lutLayers.length - 1})`
      : lutData.filename;

    document.getElementById('lutInfo').hidden       = false;
    document.getElementById('infoName').textContent = nameStr;
    document.getElementById('infoType').textContent = lutData.type;
    document.getElementById('infoSize').textContent = sizeStr;
    if (lutData.title) {
      document.getElementById('infoTitle').textContent = lutData.title;
      document.getElementById('infoTitleRow').hidden   = false;
    } else {
      document.getElementById('infoTitleRow').hidden = true;
    }
    document.getElementById('errorMsg').hidden     = true;
    document.getElementById('interpToggle').hidden = !this.pipeline.has3DLUT;
  }

  // ── Exposure reference table ──────────────────────────────────────────────

  // Transfer curves shown as encoded-value columns
  static _EXP_CURVES = ['S-Log3', 'LogC3', 'V-Log', 'ACEScct'];

  _setupExposureTable() {
    this._expOutY = [];  // cached Out Y values for clipboard copy

    const flashBtn = (btn) => {
      const orig = btn.textContent;
      btn.textContent = 'Copied!';
      setTimeout(() => { btn.textContent = orig; }, 1200);
    };

    document.getElementById('copyOutYBtn').addEventListener('click', () => {
      if (this._expOutY.length === 0) return;
      const header = 'Stop\tOut Y';
      const lines = this._expOutY.map(row => `${row.stop}\t${row.y}`);
      navigator.clipboard.writeText([header, ...lines].join('\n'))
        .then(() => flashBtn(document.getElementById('copyOutYBtn')));
    });

    document.getElementById('copyOutYPctBtn').addEventListener('click', () => {
      if (this._expOutY.length === 0) return;
      const header = 'Stop\tOut Y %';
      const lines = this._expOutY.map(row => {
        const pct = row.yRaw !== null ? (row.yRaw * 100).toFixed(2) : '';
        return `${row.stop}\t${pct}`;
      });
      navigator.clipboard.writeText([header, ...lines].join('\n'))
        .then(() => flashBtn(document.getElementById('copyOutYPctBtn')));
    });

    this._updateExposureTable();
  }

  _updateExposureTable() {
    const MID     = 0.18;          // ACES AP0 Linear scene-referred middle grey
    const STOP_LO = -8;
    const STOP_HI =  8;
    const curves  = App._EXP_CURVES;
    const hasPipe = this.pipeline.layers.length > 0;

    this._expOutY = [];
    document.getElementById('copyOutYBtn').hidden = !hasPipe;
    document.getElementById('copyOutYPctBtn').hidden = !hasPipe;

    // ── Header ─────────────────────────────────────────────────────────────
    const thead = document.getElementById('exposureTableHead');
    let th = '<tr>'
      + '<th>Stop</th>'
      + '<th>Linear (AP0)</th>';
    curves.forEach(name => { th += `<th>${name}</th>`; });
    if (hasPipe) th += '<th>Out R</th><th>Out G</th><th>Out B</th><th>Out Y<sub>BT.709</sub></th>';
    th += '</tr>';
    thead.innerHTML = th;

    // ── Body ───────────────────────────────────────────────────────────────
    const tbody = document.getElementById('exposureTableBody');
    const fmtLin = v => {
      if (v >= 100)   return v.toFixed(1);
      if (v >= 10)    return v.toFixed(2);
      if (v >= 1)     return v.toFixed(4);
      if (v >= 0.001) return v.toFixed(5);
      return v.toExponential(3);
    };
    const fmtOut = (v, extraCls = '') => {
      if (!isFinite(v)) return `<td class="exp-pipe exp-neg${extraCls}">—</td>`;
      const cls = v > 1 ? ' exp-clip' : v < 0 ? ' exp-neg' : '';
      return `<td class="exp-pipe${cls}${extraCls}">${v.toFixed(4)}</td>`;
    };

    // Build stop list in 1/3-stop increments
    const STEP = 1 / 3;
    const stops = [];
    for (let s = STOP_HI; s >= STOP_LO - 0.001; s -= STEP) {
      stops.push(Math.round(s * 3) / 3);  // avoid float drift
    }

    const fmtStop = (s) => {
      if (s === 0) return '0';
      const whole = Math.trunc(s);
      const frac  = Math.round(Math.abs(s % 1) * 3);
      if (frac === 0) return `${whole}`;
      return `${whole} ${frac}/3`;
    };

    let rows = '';
    for (const stop of stops) {
      const linear  = MID * Math.pow(2, stop);
      const isMid   = stop === 0;
      const isWhole = Math.abs(stop - Math.round(stop)) < 0.01;
      const rowCls  = isMid ? 'exp-mid' : (stop > 0 ? 'exp-hi' : 'exp-lo');
      const subCls  = isWhole ? '' : ' exp-sub';
      const stopLbl = fmtStop(stop);

      let row = `<tr class="${rowCls}${subCls}">`;
      row += `<td>${stopLbl}</td>`;
      row += `<td class="exp-linear">${fmtLin(linear)}</td>`;

      // Log-encoded columns
      curves.forEach(name => {
        const enc = ColorspaceRegistry.getTransfer(name).encode(linear);
        if (!isFinite(enc)) {
          row += `<td class="exp-neg">—</td>`;
        } else if (enc < 0) {
          row += `<td class="exp-neg">${enc.toFixed(3)}</td>`;
        } else if (enc > 1) {
          row += `<td class="exp-clip">${enc.toFixed(3)}</td>`;
        } else {
          row += `<td>${enc.toFixed(3)}</td>`;
        }
      });

      // Pipeline output: R, G, B, Y
      if (hasPipe) {
        const [r, g, b] = this.pipeline.apply(linear, linear, linear);
        const y = 0.2126 * r + 0.7152 * g + 0.0722 * b;
        row += fmtOut(r, ' exp-r');
        row += fmtOut(g, ' exp-g');
        row += fmtOut(b, ' exp-b');
        row += fmtOut(y, ' exp-y');
        this._expOutY.push({ stop: stopLbl, y: isFinite(y) ? y.toFixed(4) : '', yRaw: isFinite(y) ? y : null });
      }

      row += '</tr>';
      rows += row;
    }
    tbody.innerHTML = rows;
  }

  _showError(msg) {
    const el = document.getElementById('errorMsg');
    el.textContent = `エラー: ${msg}`;
    el.hidden = false;
    document.getElementById('lutInfo').hidden = true;
  }
}

document.addEventListener('DOMContentLoaded', () => new App());
