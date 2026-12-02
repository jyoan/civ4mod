# AGENTS.md — Codex Image Asset Workflow

## 1. 基本ルール

- 作業開始時に `CLAUDE.md` を読み、プロジェクトの開発規約を理解すること。
- Codex の担当は画像関連の作業に限定する。
- Codex の作業範囲については、本ファイルの制限を `CLAUDE.md` の作業指示より優先する。
- ユーザーへの返答は常に日本語とする。
- スクリプトのコードおよびコメントは英語・ASCII のみとする。
- 新規テキストファイルは CRLF とする。Markdown は UTF-8 とする。

## 2. 担当範囲

Codex は以下の作業のみを担当する。

- PNG 画像素材の整理、命名、一覧取得。
- PNG 画像の縮小および枠の合成。
- DDS への画像変換。
- 画像変換スクリプトの作成、修正、実行。
- 画像のサイズ、圧縮形式、ミップマップ、透過情報の検証。
- 不足画像、重複画像、ファイル名の不一致の調査。

## 3. 書き込み許可範囲

以下のパスに限り、作業に必要なファイルを作成・変更できる。

- `art-src/` — 元画像および画像処理用素材。
- `tools/image/` — 画像処理専用スクリプト。
- `Assets/Art/Interface/Buttons/` — ユーザーが指定した DDS 画像の出力のみ。

既存の画像を上書き、削除、移動する場合は、事前にユーザーの許可を得ること。

上記以外のパスは読み取り専用とする。

## 4. 禁止事項

- C++、DLL、XML、ゲーム内 Python の変更。
- `CvGameCoreDLL/` 内のファイルの変更。
- `Assets/XML/` および `Assets/Python/` の変更。
- `tools/image/` 以外の既存スクリプトの変更。
- `CLAUDE.md`、`AGENTS.md`、`.claude/` の変更。
- `docs/` 内のファイルの変更。
- `build.bat` の変更および実行。
- Mod のビルド、配置、ゲームの起動および終了。
- ゲーム本体やインストール済み Mod の直接変更。
- サンドボックスや承認設定の変更。
- ユーザーの許可を得ていない外部ツールやパッケージのインストール。

## 5. Git と Claude Code

- Git リポジトリの管理は Claude Code が担当する。
- Codex は `git status`、`git diff`、`git branch --show-current` などの読み取り専用操作のみ実行できる。
- git add、commit、push、pull、fetch、merge、checkout、switch、reset、restore、clean、stash、rebase など、リポジトリの状態を変更する操作は禁止する。
- 他のエージェントによる変更を取り消さない。
- 自分が変更していないファイルを修正しない。
- 作業開始時に現在のブランチを確認する。原則として civ-design ブランチで作業する。
- 作業終了時に、自分が作成・変更したファイルの一覧を報告する。

## 6. 画像仕様

元画像:

- 形式: PNG
- 標準サイズ: 1024 x 1024
- ファイル名: 対応する Type 名 + .png
- 例: PROMOTION_BUSHIDO.png

完成画像:

- 形式: DDS（非圧縮 A8R8G8B8、32bit）
- サイズ: 64 x 64
- ミップマップ: なし
- 出力先: `Assets/Art/Interface/Buttons/<分類>/<Type名>.dds`
  - 分類のフォルダ: 昇進 `Promotions/`、社会制度 `Civics/`、ユニット `Units/`、建物 `Buildings/` など。既存のフォルダ名に合わせる
  - 例: `Assets/Art/Interface/Buttons/Promotions/PROMOTION_BUSHIDO.dds`


## 7. 画像処理スクリプト

- 開発ツール用の Python 3.14 を使用できる。ゲーム内の Python 2.4 とは区別すること。
- 元画像を破壊しないこと。
- 画像変換は再実行可能な設計とすること。
- 一括変換には、実際に書き込まず処理対象を確認できる dry-run 機能を設けること。
- 既存画像は明示的な許可なしに上書きしないこと。
- DDS の仕様は拡張子だけで判断せず、実際のファイルヘッダーを検証すること。
- 仕様に適合しない画像があれば報告すること。

## 8. 判断に迷った場合

- 担当範囲外の変更が必要な場合は、変更せずユーザーに報告する。
- XML や DLL の変更が必要な場合は、Claude Code に引き継ぐための情報をユーザーに提示する。
- 指示の矛盾や不明点がある場合は、独断で作業範囲を拡大しない。

## 9. 画像生成プロンプトの管理

- 画像生成用の共通プロンプトは `art-src/prompts/` に保存する。
- 画像のカテゴリに対応するプロンプトファイルを参照する。
- 各画像の Type 名と題材は `docs/graphics-list.md` を参照する。
- 画風の参考画像は `art-src/reference/` を参照する。
- 共通プロンプトの `{subject}` を対象画像の題材に置き換える。
- 個別の題材に応じた配色や構図の調整を許可する。
- ユーザーが画像生成AIに貼り付けられる完成プロンプトを出力できるようにする。
- 共通プロンプトの変更はユーザーの指示に基づいて行う。

## 10. Claude Code への引き継ぎ

DDS を配置したら、作業の最後に次の形でユーザーに報告する（ユーザーがそのまま Claude Code に渡す）。

- 配置したファイルの一覧と、検証の結果（ヘッダーの形式・サイズ・ミップマップ、変換元とのバイト一致）
- 対象の XML ファイルと、Type 名ごとの `<Button>` の値の表:

| Type 名 | `<Button>` に設定する相対パス |
|---|---|
| PROMOTION_BUSHIDO | Art/Interface/Buttons/Promotions/PROMOTION_BUSHIDO.dds |

- 先行して反映済みで、変更しないものがあれば明記する
- `docs/graphics-list.md` の一覧と食い違う点（Type 名の不一致、未作成の画像）があれば報告する。graphics-list.md は自分では直さない

## 11. git で管理されるもの

- 管理される: `Assets/Art/` の DDS、`tools/image/`、`art-src/templates/`、`art-src/prompts/`
- 管理されない（`.gitignore`）: `art-src/` 直下の PNG、`art-src/civ4_promotion_icons_zip/`、`art-src/converted*/`、`art-src/quality-test/`、`art-src/reference/`
- 管理されない元画像は git から復元できない。削除・上書きしない
- `tools/image/`・`art-src/templates/`・`art-src/prompts/` の変更は、Claude Code が master にコミットする。作業中のブランチは気にしなくてよい