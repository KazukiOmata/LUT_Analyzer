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

    // Interpolation toggle (Trilinear / Tetrahedral)
    document.getElementById('interpToggle').addEventListener('click', e => {
      const btn = e.target.closest('.std-btn');
      if (!btn) return;
      document.querySelectorAll('#interpToggle .std-btn').forEach(b => b.classList.remove('active'));
      btn.classList.add('active');
      const lutLayer = this.pipeline.firstLUT;
      if (lutLayer) {
        lutLayer.lutData.interp = btn.dataset.interp;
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
    );
    this._pipelinePanel.render();

    this.pipeline.onChange(() => {
      this._pipelinePanel.render();
      this._redraw();
      this._updateInfo();
      this._updateInspector(parseFloat(document.getElementById('inspectorSlider').value));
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

  _loadFile(file) {
    const reader = new FileReader();
    reader.onload = e => {
      try {
        const parser    = LUTParserFactory.create(file.name);
        const lutData   = parser.parse(e.target.result, file.name);
        const transform = new LUTTransform(lutData);

        // Replace existing LUT layer in-place to preserve ordering; append if none
        const existingIdx = this.pipeline.layers.findIndex(l => l instanceof LUTTransform);
        if (existingIdx >= 0) {
          this.pipeline.replace(existingIdx, transform); // triggers onChange
        } else {
          this.pipeline.add(transform); // triggers onChange
        }

        // Reset interp toggle UI to match fresh LUT (always trilinear on load)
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
    const lutLayer = this.pipeline.firstLUT;
    if (!lutLayer) {
      document.getElementById('lutInfo').hidden    = true;
      document.getElementById('interpToggle').hidden = true;
      return;
    }
    const lutData = lutLayer.lutData;
    const sizeStr = lutData.type === '3D'
      ? `${lutData.size}³ (${lutData.size ** 3} points)`
      : `${lutData.size} points`;

    document.getElementById('lutInfo').hidden       = false;
    document.getElementById('infoName').textContent = lutData.filename;
    document.getElementById('infoType').textContent = lutData.type;
    document.getElementById('infoSize').textContent = sizeStr;
    if (lutData.title) {
      document.getElementById('infoTitle').textContent = lutData.title;
      document.getElementById('infoTitleRow').hidden   = false;
    } else {
      document.getElementById('infoTitleRow').hidden = true;
    }
    document.getElementById('errorMsg').hidden     = true;
    document.getElementById('interpToggle').hidden = (lutData.type !== '3D');
  }

  _showError(msg) {
    const el = document.getElementById('errorMsg');
    el.textContent = `エラー: ${msg}`;
    el.hidden = false;
    document.getElementById('lutInfo').hidden = true;
  }
}

document.addEventListener('DOMContentLoaded', () => new App());
