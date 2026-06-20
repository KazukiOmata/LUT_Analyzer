/**
 * Base class for all LUT parsers.
 */
class LUTParser {
  /**
   * @param {string} text  - raw file text
   * @param {string} filename
   * @returns {LUTData}
   */
  parse(text, filename) { // eslint-disable-line no-unused-vars
    throw new Error('Not implemented');
  }
}

// ---------------------------------------------------------------------------
// Adobe / Resolve .cube
// ---------------------------------------------------------------------------
class CubeLUTParser extends LUTParser {
  parse(text, filename) {
    const lut = new LUTData();
    lut.filename = filename;

    const dataRows = [];

    for (const raw of text.split('\n')) {
      const line = raw.trim();
      if (!line || line.startsWith('#')) continue;

      if (line.startsWith('TITLE')) {
        lut.title = line.slice(5).trim().replace(/^"|"$/g, '');
      } else if (line.startsWith('LUT_3D_SIZE')) {
        lut.type = '3D';
        lut.size = parseInt(line.split(/\s+/)[1]);
      } else if (line.startsWith('LUT_1D_SIZE')) {
        lut.type = '1D';
        lut.size = parseInt(line.split(/\s+/)[1]);
      } else if (line.startsWith('DOMAIN_MIN')) {
        const p = line.split(/\s+/);
        lut.domainMin = [parseFloat(p[1]), parseFloat(p[2]), parseFloat(p[3])];
      } else if (line.startsWith('DOMAIN_MAX')) {
        const p = line.split(/\s+/);
        lut.domainMax = [parseFloat(p[1]), parseFloat(p[2]), parseFloat(p[3])];
      } else if (/^[-\d]/.test(line)) {
        const p = line.split(/[\s,]+/);
        if (p.length >= 3) dataRows.push(p);
      }
    }

    if (!lut.type) throw new Error('No LUT_3D_SIZE or LUT_1D_SIZE found in .cube file');

    const count = lut.type === '3D' ? lut.size ** 3 : lut.size;
    lut.data = new Float32Array(count * 3);
    for (let i = 0; i < dataRows.length && i < count; i++) {
      lut.data[i * 3]     = parseFloat(dataRows[i][0]);
      lut.data[i * 3 + 1] = parseFloat(dataRows[i][1]);
      lut.data[i * 3 + 2] = parseFloat(dataRows[i][2]);
    }

    return lut;
  }
}

// ---------------------------------------------------------------------------
// Autodesk .3dl
// ---------------------------------------------------------------------------
class ThreeDLParser extends LUTParser {
  parse(text, filename) {
    const lut = new LUTData();
    lut.type     = '3D';
    lut.filename = filename;

    const lines = text.split('\n')
      .map(l => l.trim())
      .filter(l => l && !l.startsWith('#'));

    if (lines.length === 0) throw new Error('Empty .3dl file');

    // First line: space-separated mesh input values (e.g., "0 64 128 … 1023")
    const meshValues = lines[0].split(/\s+/).map(Number);
    lut.size = meshValues.length;
    const maxVal = meshValues[meshValues.length - 1];

    const dataLines = [];
    for (let i = 1; i < lines.length; i++) {
      const parts = lines[i].split(/\s+/);
      if (parts.length >= 3 && /^\d/.test(parts[0])) {
        dataLines.push(parts);
      }
    }

    const count = lut.size ** 3;
    lut.data = new Float32Array(count * 3);
    for (let i = 0; i < dataLines.length && i < count; i++) {
      lut.data[i * 3]     = parseInt(dataLines[i][0]) / maxVal;
      lut.data[i * 3 + 1] = parseInt(dataLines[i][1]) / maxVal;
      lut.data[i * 3 + 2] = parseInt(dataLines[i][2]) / maxVal;
    }

    return lut;
  }
}

// ---------------------------------------------------------------------------
// Factory
// ---------------------------------------------------------------------------
class LUTParserFactory {
  /** @returns {LUTParser} */
  static create(filename) {
    const ext = filename.split('.').pop().toLowerCase();
    switch (ext) {
      case 'cube': return new CubeLUTParser();
      case '3dl':  return new ThreeDLParser();
      default:     throw new Error(`Unsupported LUT format: .${ext}`);
    }
  }

  static get supportedExtensions() {
    return ['.cube', '.3dl'];
  }
}
