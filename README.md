# Synthesizer Practice — Windows / Desktop (C++ + JUCE)

DTM におけるシンセサイザーを学べるネイティブアプリ。**Standalone `.exe` と VST3 プラグイン**を同時に生成します。

姉妹リポジトリ: [synthesizer_practice (Web 版)](https://github.com/fewlio-LLUNA/synthesizer_practice)
公開 Web 版: https://synthesizer-practice.vercel.app/

## 状態

- ✅ ビルド成功 / Standalone 起動 / 音声再生
- ✅ 11 セクション（Osc / Noise / Filter / Filter Env / Amp Env / LFO / Drive / Delay / Reverb / Voice / Master）
- ✅ 5 プリセット（Basic Lead, Super Saw, Wobble Bass, Acid Bass, Dreamy Pad）
- ✅ ビジュアライザ（時間波形 + 周波数スペクトラム）
- ✅ VST3 として DAW 読み込み可能
- ⚠ **既知の制約**: JUCE 8 + Windows での日本語表示が困難なため、UI ラベルは英語表記。`Descriptions.cpp` には日本語解説が含まれているが現状 InfoPanel には表示していない（paramId のみ表示）

## 開発環境

- Windows 11
- Visual Studio 2022 / 2026（C++ デスクトップ開発ワークロード）
- CMake 3.22 以上
- JUCE 8.0.4（GitHub: `juce-framework/JUCE`）

## ビルド手順

### 1. JUCE をクローン（共通の場所に）

```powershell
git clone --depth 1 --branch 8.0.4 https://github.com/juce-framework/JUCE.git C:\dev\JUCE
setx JUCE_PATH "C:\dev\JUCE"
# 環境変数反映のため PowerShell を新規ウィンドウで開き直す
```

### 2. このリポジトリをクローン

```powershell
git clone https://github.com/fewlio-LLUNA/synthesizer_practice_win.git C:\dev\synthesizer_practice_win
cd C:\dev\synthesizer_practice_win
```

### 3. Noto Sans JP フォントを配置（必須）

`Resources/README.md` の指示に従って `Resources/NotoSansJP-Regular.ttf` を配置してください。

### 4. configure + ビルド

```powershell
cmake -B build -G "Visual Studio 17 2022" -A x64
# または VS 2026 の場合
# cmake -B build -G "Visual Studio 18 2026" -A x64

cmake --build build --config Debug -j 8
```

### 5. 起動

```powershell
& "build\synthesizer_practice_artefacts\Debug\Standalone\Synthesizer Practice.exe"
```

VST3 プラグインは:

```
build\synthesizer_practice_artefacts\Debug\VST3\Synthesizer Practice.vst3
```

これを `C:\Program Files\Common Files\VST3\` にコピーすると DAW から読み込めます。

## ファイル構成

```
synthesizer_practice_win/
├── CMakeLists.txt          # CMake プロジェクト（JUCE 8 + VST3 + Standalone）
├── Source/
│   ├── PluginProcessor.{h,cpp}  # AudioProcessor 本体
│   ├── PluginEditor.{h,cpp}     # GUI ルート
│   ├── Parameters.{h,cpp}        # APVTS パラメータ定義
│   ├── PresetManager.{h,cpp}     # 内蔵プリセット + ユーザー保存
│   ├── Descriptions.{h,cpp}      # パラメータ解説（日本語、現状未表示）
│   ├── dsp/                      # オシレーター・フィルター・LFO・エフェクト
│   └── ui/                       # 各セクション Panel・ビジュアライザ
├── Resources/
│   ├── NotoSansJP-Regular.ttf   # ← 別途配置（SIL OFL）
│   ├── OFL.txt                   # ← 別途配置
│   └── README.md
├── docs/
│   ├── desktop-plan.md
│   └── desktop-design.md
└── README.md
```

## 既知の課題と将来の作業

### 日本語表示問題
JUCE 8 + Windows では `Font(Typeface::Ptr)` で埋め込みフォントを直接指定しても日本語が表示できない（`getTypefaceForFont`、`setFallbackFontName`、`AttributedString`、`GlyphArrangement` すべて未解決）。

検討中の対策:
- JUCE 7 にダウングレード（API書き換え必要）
- Descriptions を英訳
- 別のフレームワーク（Dear ImGui など）への移植

### 未完成の機能
- Glide の pitch glide ロジック（パラメータ登録のみ）
- 各 Panel の Slider → `RotaryKnob` 置換
- ユーザープリセット保存 UI

## ライセンス

- 本プロジェクトのソースコード: MIT
- 埋め込み Noto Sans JP: SIL Open Font License 1.1 (`Resources/OFL.txt`)
- JUCE: Personal License (個人利用無料)
