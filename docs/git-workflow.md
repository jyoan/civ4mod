# git とブランチ運用の詳細

CLAUDE.md の「git」の補足。マージするとき、`civ-design` で作業するときに読む。

## ブランチ

- `master` がベース（DLL・Schema・Python の機能、タグ、検証用データ）。実在の文明のデザイン（日本の武士道など）は `civ-design` に入れる。`civ-design` は別の Mod（`Mods\Trait_Workshop_Civs`）として配置する
- 機能を足すときは `master` で実装してコミットし、そのあと `civ-design` で `git merge master` する。文明のデザインの途中で新しいタグが要るとわかったときも、先に `master` に入れる
- `civ-design` では `CvGameCoreDLL/`・Schema・`Assets/CvGameCoreDLL.dll` を変更しない（DLL の衝突を防ぐ）
- `build.bat` が配置するのは**今のブランチ**の `Assets\` なので、ブランチを切り替えたら配置し直し、Info の数が違うのでキャッシュも消す
- `civ-design` のテキストは `CIV4GameText_TraitWorkshop_Civs.xml`、記録は `docs/civ-design.md` に書く（`master` の追記と衝突しないように）。`docs/test-log.md` は `.gitattributes` の `merge=union` で両方の追記が残る

## 作業フォルダ（worktree）

ブランチごとにフォルダを分けてある。切り替え・配置し直し・キャッシュの削除を減らすため。

| フォルダ | ブランチ | 配置先 |
|---|---|---|
| `C:\claudeCode\civ4mod-master` | `master` | `Mods\Trait_Workshop` |
| `C:\claudeCode\civ4mod` | `civ-design` | `Mods\Trait_Workshop_Civs` |

- DLL・Schema・タグ・検証用データの作業とビルドは `civ4mod-master` で、文明のデザインと `git merge master` は `civ4mod` で行う。もう一方のフォルダで使っているブランチは checkout できない
- どちらの Mod を起動するかは、そのフォルダの `tools\launch.ps1` で決まる

## Info ファイルの末尾の目印

志向や昇進などの Info は両方のブランチで各ファイルの末尾に足すので、末尾の閉じタグの前に目印のコメントを置いてある:

```
<!-- Entries of the civ-design branch go below this line, entries of master above it -->
```

- **`master` の項目は目印の上、`civ-design` の項目は目印の下**に足す。両方の変更の間に目印の行が挟まるので、マージが自動で済む
- 目印のないファイルに `civ-design` で項目を足すときは、先に `master` で目印を置く
- それでも衝突したら、`master` のファイルに `civ-design` の項目を目印の下に足して作り直す
- `master` の Info が増えると `civ-design` の Info の番号がずれるので、古いセーブは使えなくなることがある。マージ後はキャッシュを消す

## リリース

- 配布物（zip）は、`master`（枠組み、Trait_Workshop）と `civ-design`（文明、Trait_Workshop_Civs）の先頭から `tools\package.py` で作る。先に `master` で直し、`civ-design` にマージしてから作る（手順と確認項目は `docs/release-checklist.md`。`civ-design` にだけある）
- **配布物を作ったコミットに、注釈付きタグを付ける**: `master` に `v<版>`、`civ-design` に `v<版>-civs`（2.0 は `v2.0`・`v2.0-civs`）。zip を作り直したら、タグも作った新しいコミットに付け直す（まだ push していなければ `git tag -d` で消してから）。配布物に入らない docs だけのコミットは、タグのあとに足してよい
- その版に入れない機能は別のブランチに置く（2.0 のときは `v3` を使い、公開後に `master` へ入れて消した）。`master` に入れたものは配布物に入る
- **2.0 の公開後（2026-12-20 から）は、`master` と `civ-design` が v3 の開発ブランチ**。2.0 の修正版を出すときは、タグから枝分かれさせる（`git worktree add -b 2.0-fix <フォルダ> v2.0`、文明は `v2.0-civs` から `2.0-fix-civs`）。直した内容のうち v3 にも要るものは `master` に入れる
- v3 のセーブは 2.0 の DLL では読めない。2.0 のセーブは v3 の DLL で読めるが、Info の番号が変わると中身がずれる
- 公開用の `jyoan/Trait_Workshop`（`C:\claudeCode\Trait_Workshop`）は、`master` の履歴を持たないスナップショット。GitHub の Release に zip と `docs/package/release_notes_<版>.md` を付ける。公開と Release は、ユーザーの許可を得てから行う

## その他

- `2b1bf36` が無改造の公式ソース。改造の全差分は `git diff 2b1bf36 -- CvGameCoreDLL` で見られる
- Unofficial 3.19 Patch 1.6 を取り込んである（`UNOFFICIAL_PATCH` の印）。取り込まなかった部分と、この Mod の改変と重なった箇所は `docs/tags/misc.md` の「BtS 本体の修正」
- リモートは `origin` = https://github.com/jyoan/civ4mod（非公開）
