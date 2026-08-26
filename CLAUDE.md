# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## System

- GitHub Pages で公開する静的サイト（HTML / CSS / JavaScript のみ）
- ビルドツールなし。`index.html` をブラウザで直接開けば動作する

## Project Overview

**LUT_Analyzer** — カラーグレーディング用 LUT ファイルを解析・可視化するツール。

### 機能

- **トーンカーブ**: グレースケール（R=G=B）を入力としてLUTを適用し、R・G・B・Y（輝度）各チャンネルの挙動を描画
- **ベクタースコープ**: RGBCMY 各色を 50% / 75% / 100% の輝度で LUT 適用後に Cb–Cr 平面上にプロット（BT.601 基準）

### 対応 LUT フォーマット

| 形式   | クラス            | 説明                               |
|--------|-------------------|------------------------------------|
| `.cube` | `CubeLUTParser`  | Adobe / DaVinci Resolve。1D・3D対応。R が最速変化 |
| `.3dl`  | `ThreeDLParser`  | Autodesk Flame。先頭行がメッシュ値、整数正規化 |

新フォーマット追加時は `LUTParser` を継承し、`LUTParserFactory.create()` に追記する。

## Architecture

```
index.html                 Home画面（ツール一覧）
analyzer.html              LUT Analyzer ページ
converter.html             LUT Converter ページ
css/
  home.css                 Home画面用スタイル
  style.css                LUT Analyzer用スタイル
  converter.css            LUT Converter用スタイル
js/
  LUTData.js              LUTデータ保持 + apply()（1D線形補間 / 3Dトリリニア補間, Tetrahedral）
  LUTParsers.js           LUTParser（基底）, CubeLUTParser, ThreeDLParser, LUTParserFactory
  ToneCurveRenderer.js    Canvas へトーンカーブ描画
  VectorScopeRenderer.js  Canvas へベクタースコープ描画（静的メソッド rgbToCbCr() 含む）
  App.js                  ファイル入力・DnD・リサイズ処理、各レンダラー呼び出し
  LUTConverter.js          チャンネル軸順の並べ替え＆.cubeエクスポート
```

### 重要な実装メモ

- **LUT インデックス順**: `(bI * size² + gI * size + rI) * 3`（R が最速）— `.cube` 仕様に準拠
- **ドメイン正規化**: `LUTData.apply()` 内で `domainMin/domainMax` を使って正規化してから補間
- **Canvas DPR 対応**: 各レンダラーの `_syncSize()` が `getBoundingClientRect()` + `devicePixelRatio` でバッファサイズを動的設定
- **ベクタースコープ軸**: Cb 右正方向 / Cr 上正方向（画面上は `y = cy - cr * scale`）
- **参照ボックス**: LUT 適用なし 75% 位置に白枠を描画（放送基準ターゲット）
