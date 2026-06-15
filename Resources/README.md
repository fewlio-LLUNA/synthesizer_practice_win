# Resources

このディレクトリにはアプリにバイナリ埋め込みするリソースを置きます。

## 必要なファイル

### NotoSansJP-Regular.ttf

CJK 描画用の日本語フォント。`CMakeLists.txt` の `juce_add_binary_data` で参照されるため、ビルドに必須です。

#### 入手方法

PowerShell:
```powershell
Invoke-WebRequest `
  -Uri "https://github.com/notofonts/noto-cjk/raw/main/Sans/OTF/Japanese/NotoSansJP-Regular.otf" `
  -OutFile "$env:USERPROFILE\Downloads\NotoSansJP-Regular.otf"
```

OTF が入手できれば OTF、Google Fonts 経由で配布されている TTF（[公式ページ](https://fonts.google.com/specimen/Noto+Sans+JP)）でも可。**ファイル名は `NotoSansJP-Regular.ttf` または `.otf` に統一**してください（CMakeLists.txt と一致させる）。

#### 配置

```powershell
# .ttf 版を入手した場合
copy "$env:USERPROFILE\Downloads\NotoSansJP-Regular.ttf" "C:\dev\synthesizer_practice_win\Resources\"
```

ライセンス（SIL Open Font License 1.1）は `OFL.txt` として同梱しています。

## なぜ埋め込みフォント？

JUCE 8 + Windows 環境で OS のシステムフォントから日本語グリフを安定して引き出せない問題があり、フォント本体をアプリにバンドルする方針を取りました。なお、現状この埋め込みフォントを使った日本語描画は JUCE 8 の制約で機能しておらず、`Descriptions.cpp` の日本語解説は **UI には表示されていません**。フォント自体はバンドル済みなので、将来の JUCE バージョンや別の描画ルートで対応できる可能性があります。
