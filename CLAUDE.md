# MyMod — Civ4 Beyond the Sword（日本語版）DLL Mod

Civilization IV: Beyond the Sword 日本語版（CyberFront 版）向けの Mod。公式 SDK の CvGameCoreDLL を改造し、XML / Python も改修する。

**ユーザーへの返答は常に日本語で書く**（ツールの出力やソースが英語でも切り替えない）。コード・ソースのコメント・コミットメッセージは従来どおり英語。

このファイルには、どの作業でも守る規則だけを書く。詳細は `docs/`（末尾の表）にあり、**該当する作業の前に読む**。規則を足すときも、特定の作業だけのものは `docs/` に書く。

## トークンを節約する読み方

- `docs/` の大きなファイル（`docs/tags/*`・`test-data*.md`・`civ-design.md`・`graphics-list.md` など）は丸ごと Read しない。Grep で該当箇所を探し、`offset` / `limit` でその付近だけ読む（タグと検証用データは見出し 1 つが 1 項目）
- `docs/archive/` は役目を終えた文書。過去の経緯を調べるときだけ見る
- 大きなソース（`CvInfos.cpp` 約 2.7 万行、`CvPlayer.cpp`・`CvGameTextMgr.cpp` など）も同じ。関数名を Grep してから範囲を指定して読む
- 一度読んだファイルを同じ会話で読み直さない

## フォルダ構成

| パス | 内容 |
|---|---|
| `CvGameCoreDLL/` | 公式 SDK ソース（日本語版、`CYBERFRONT` 定義）。`Boost-1.32.0/` と `Python24/` 同梱。`Makefile` は nmake 用 |
| `build.bat` | ビルドと Mod フォルダへの配置の入口 |
| `Trait_Workshop.ini` | Mod 設定（`ModularLoading = 0` など）。配置時に Mod フォルダへコピーされる |
| `Assets/` | Mod 本体（XML・Python・ビルドした `CvGameCoreDLL.dll`） |
| `tools/` | 検査（`check_refs.ps1`・`check_xml.ps1`）・起動（`launch.ps1`）・ゲーム内の自動テスト（`run_autotest.ps1`）・強制終了の解析（`crashdump.py`）など。一覧は `docs/build-env.md` |

## ビルド

```
build.bat            差分ビルド → Assets\CvGameCoreDLL.dll にコピー → Mod フォルダへ配置
build.bat rebuild    クリーン後に全ビルド → 配置
build.bat deploy     配置だけ（ビルドしない）
build.bat clean      CvGameCoreDLL\Release\ を削除（配置はしない）
build.bat en         英語版 DLL を CvGameCoreDLL\Release_en\ にビルド（コピーも配置もしない。`en rebuild`・`en clean` も可）
```

- Claude のツールからはフルパスで実行する。Bash: `cmd //c 'C:\claudeCode\civ4mod\build.bat'`、PowerShell: `& 'C:\claudeCode\civ4mod\build.bat'`
- 終了コード: `0` = 完了、`1` = ビルドまたは配置に失敗、`2` = ビルドは成功したが **Civ4 が起動中なので配置を飛ばした**
- **Claude は Civ4 を終了させない**（強制終了になり、最後のオートセーブ以降の進行が失われる）。終了コード `2` のときは、ユーザーにゲームの終了を頼み、終了したと言われてから `build.bat deploy` を実行する。例外は `tools\run_autotest.ps1` が起動したテスト用のゲームだけで、テストのあとに閉じてよい（2026-12-29 にユーザーが許可。スクリプトが、自分の起動したプロセスかどうかを見分け、終わると自分で閉じる）
- XML / Python だけを変えたときも `build.bat` を実行する（DLL は 0 秒で終わり、配置だけが行われる）
- 出力の `check_refs:` の行を見て、エラーが出ていたら直す（配置は続くので見落としやすい）
- 元ソースは `/W3` で**警告 0 件**。警告が出たら自分の変更が原因
- 新しい `.cpp` を追加したら Makefile の `OBJS` に 1 行足す（ワイルドカードは使っていない）
- `Cy*Interface*.cpp` に `.def` を足す前に、上限に達しているファイルを `docs/code-layout.md` で確かめる（C1067・C1204）
- `Makefile` と `build.bat` は ASCII のみ・CRLF
- `CYBERFRONT` と `FINAL_RELEASE` の定義は外さない（日本語版 exe に合わせた構成）。英語版は `build.bat en` で `CYBERFRONT` だけを外す。Python の英語版は `tools\make_english.py` が日本語版から生成する

## 同じミスを繰り返さない

- **同じミスが 2 回目なら、メモを足すのではなく仕組みで防ぐ**: コマンドの書き方なら `tools\claude_guard.py`（実行前に拒否するフック）、XML・Python の間違いなら `check_refs.ps1`・`check_hooks.py`・`check_xml.ps1`、テストの使い方なら `run_autotest.ps1` を直す
- フックに拒否されたら、返された書き方に直す（言い換えて通そうとしない）。正しいコマンドまで止めたときは、規則のほうを直す
- ゲームのテストは `run_autotest.ps1` で、バックグラウンドで流す（止まれば自分で打ち切り、終了コード `3` で終わる）

## ゲーム本体と Mod の配置先

`<CIV4>` = `C:\Program Files (x86)\CYBERFRONT\Sid Meier's Civilization 4(J)`、`<BTS>` = `<CIV4>\Beyond the Sword(J)`、`<WL>` = `<CIV4>\Warlords(J)`。

- 元ファイルを探す順は **`<BTS>` → `<WL>` → `<CIV4>`**（`Assets\XML\`・`Assets\Python\`）。最初に見つかったものが実際に使われている（BtS(J) は自分に無いファイルを Warlords(J)、無印から読む）
- 配置先は `<BTS>\Mods\Trait_Workshop\`（`civ-design` ブランチは `Mods\Trait_Workshop_Civs\`）。`Assets\` を robocopy `/MIR` でミラー同期する
- **Mod フォルダ側で直接編集しない**（次の配置で消える）。`<BTS>\Assets\CvGameCoreDLL.dll`（製品版）は上書きしない
- ゲームのログは `%USERPROFILE%\Documents\My Games\Beyond the Sword(J)\Logs`（`xml.log`・`PythonErr.log` など）

## ツールチェーン（MSVC 7.1 固定）

Civ4 本体が MSVC 7.1 ランタイムなので、**新しい MSVC や Windows Kits のヘッダ・ライブラリは使わない**。Visual C++ Toolkit 2003（cl 13.10）と Platform SDK（Windows Server 2003 SP1）を使う。パスは `build.bat` にだけ書いてある（nmake を直接実行しない）。dumpbin は無いので `link.exe /dump`（PowerShell から）。詳細は `docs/build-env.md`。

## C++ のルール（C++03 / MSVC 7.1）

- 使えない: `auto`（型推論）、`nullptr`、ラムダ、range-based for、`override` / `final`、`enum class`、`static_assert`、`{}` による一様初期化と `std::initializer_list`（配列・構造体の集成体初期化は可）、`std::unique_ptr` / `std::shared_ptr` / `std::unordered_map`、可変引数マクロ（`__VA_ARGS__`）
- 入れ子テンプレートの閉じ括弧は `> >` と空白を入れる
- `for` のループ変数のスコープは非標準（`/Zc:forScope` なし）。ループ変数は関数の先頭で宣言する（例: `int iI;`）
- **ソースは ASCII のみ**。コメントも文字列も英語で書く（コードページ 932 なので、UTF-8 の日本語を cl 7.1 が誤解釈する）
- 既存のスタイルに合わせる: ハンガリアン記法（`m_iFoo`, `eUnit`, `pCity`, `szText`）、タブインデント、関数の波括弧は改行
- Mod で足した・変えたコードには、コメントで `(added by Trait Workshop)` と書く（BtS のコードと見分け、ほかの Mod に移すときの目印にする）。Python・XML のコメントも同じ

## マルチプレイ同期（OOS 防止）

- ゲーム状態に影響する乱数は必ず `GC.getGameINLINE().getSorenRandNum(iNum, "reason")`（0〜iNum-1）。Python からは `CyGame().getSorenRandNum(iNum, "reason")`
- `rand()` / `srand()` や `GC.getASyncRand()` をゲーム状態に使わない（ASyncRand は演出・UI 専用）
- 表示用のコード（`CvGameTextMgr`、`CvDLLWidgetData` など）からゲーム状態を変更しない。プレイヤー操作による変更は `CvMessageControl` 経由で送る

## セーブデータ

**メンバを足す前に `docs/code-layout.md` の「セーブデータ」を読む。**

- Mod のデータは `CvSaveBlocks.cpp` のブロックに書く（初期化は `resetTraitWorkshop`、読み書きは `readTraitWorkshop` / `writeTraitWorkshop` の**末尾**に同じ順序で）。BtS のコンストラクタ・`reset()`・`uninit()`・`read`・`write` には書かない
- 足したらブロックの `uiFlag` を上げ、読み込みを `if (uiFlag > N)` で分岐する。クラスの `uiFlag`（`SAVE_FLAG_TRAIT_WORKSHOP_BLOCK`）は変えない

## XML

**タグを足す前に `docs/xml-rules.md` の「タグを追加する手順」を読む**（ソース・Schema・キャッシュ・検証用データ・docs のすべてを更新する）。

- XML や Schema を変えたら、起動の前に `powershell -ExecutionPolicy Bypass -File tools\check_xml.ps1` を実行する（ゲームと同じ MSXML で形式を検証する。名前の参照は build.bat の check_refs が調べる）
- 新しいタグの名前は `docs/xml-rules.md` の「タグの名前」に従う（`tools\check_names.py` が警告する）。公開したタグの名前を変えるときは、旧名も読み続ける
- XML 内のタグの順序は Schema の順序に合わせる。新しいタグは Schema で `minOccurs="0"` にする
- 「なし」を表す値は型名ではなく **`NONE`** と書く（`UPKEEP_NONE` は存在しない）。既存の値を書き換えるときは、元の XML でその要素がどう書かれているかを先に確かめる
- **後に読み込まれる Info を参照するタグは `readPass3()`（`ProcessInfo` などは `readPass4()`）で番号に変える**。`FindInInfoClass` で引けるのは先に読み込まれた Info だけ
- Mod の XML は本体の同名ファイルを丸ごと置き換える。`<BTS>` → `<WL>` → `<CIV4>` の順に探して最初に見つかったものを、同じ相対パスで `Assets\XML\...` にコピーしてから編集する（Schema も同様）
- コピーした直後に**未改変のままコミット**し、編集は次のコミットにする
- 元の XML はすべて ASCII・CRLF。Mod 側も ASCII・CRLF を保つ
- テキスト XML は ASCII。日本語は `<Japanese>` の中に **10 進の数値文字参照**で書く。キーの置き場所、`%F2`、同じ引数を 2 回使わないことなどは `docs/xml-rules.md` の「テキスト」
- 日本語版の用語: Trait は「〜志向」

### XML キャッシュ

- **Info の数が変わる変更（志向・昇進・技術・ユニットなどの追加や削除）をしたら、必ずキャッシュを消す**。Civ4 が起動していないことを確認してから、`%LOCALAPPDATA%\My Games\Beyond the Sword(J)\cache` 内の `*.dat` だけを消す（フォルダは残す）
- キャッシュが原因と思われる不具合が出たときも同じ手順で消す。理由と観察は `docs/xml-rules.md`

## Python（2.4）

- Python 2.4 の構文だけを使う。`with` 文、条件式（`a if c else b`）、`except E as e`、`str.format` は使えない
- `Assets\Python\` に置いたファイルは本体の同名ファイルを置き換える。元ファイルを同じ相対パスでコピーしてから編集する。どのファイルを入れているかは `docs/python-screens.md`
- 元の Python はすべて ASCII・CRLF。日本語を書く必要があるなら、ファイル先頭に coding 宣言を入れる
- DLL の機能を Python に公開するには `Cy*.cpp` と `Cy*Interface*.cpp`（boost::python）に追加する
- 文法チェック: Python 3.14（`python -I`）。BtS のファイルには `print` 文があるので、`print` 行を `pass` に置き換えた複製で、**編集前と編集後の両方**をチェックして比べる

## Mod の設計方針

この Mod の狙いは、FFH2 のような大規模なソース改変ではなく、**XML から設定できる要素を増やすこと**（SDK を編集せずに、XML のタグと Python だけで遊び方を変えられるようにし、効果を志向にまとめて扱いやすくする）。志向の効果は AI も使えるようにする（2026-11-27 から。判断の要る効果には AI のコードも足す）。

**C++ を書く前、志向の効果や Python のフックを足す前に `docs/code-layout.md` を読む**（置き場所のファイル、志向の値を調べる関数、説明文、フックの書き方）。

- 新しい効果は、**志向などの Info に専用のタグを足す方式**で実装する
- どれで書くか: 1 つの文明だけが使う、出来事で 1 回起きる効果は、まず `Actions`（`docs/manual/ja/actions.md`）、書けなければ Python のフック。複数の文明で使い回す数値や仕組み、ずっと効く数値、計算の途中に入るもの、許可を決めるもの、状態を保存するものは DLL のタグ
- **BtS のクラスに足す関数は、BtS のファイルに書かない**（v3 から）。機能ごとのファイルか `Cv<クラス>Tags.cpp` に書く。BtS の関数の中に足すコードは 3 行ほどまでで、それより長ければ関数にして 1 行で呼ぶ
- 志向の合計や「どれかが持っているか」のループを自分で書かない（`sumTraitValues`・`hasTraitFlag`・`getHeldTraits` を使う）
- 志向の説明文はゲーム開始前の画面からも呼ばれ、そこで `hasTrait` などを呼ぶと強制終了する。`isFinalInitialized()` と指導者（`NO_LEADER`）を先に確かめる
- **ダミー建物（全都市に無料で置く建物）で効果を代用しない**（建設候補に出る、未来の時代の開始で前提技術が与えられる、遷都に対応できない、イベントやスパイの対象になる）
- **価値がゲーム速度や開始時代で変わる値（開始時の資金など）は、固定値の XML タグにしない**。志向の Python フック（`PyOnGameStart` など。`EntryPoints\CvTraitInterface.py`）で計算式として書く。`Actions` に書くなら `SpeedScale` を付ける
- Python のフックは、XML には共通関数を呼ぶ 1 行だけを書き、処理は `CvHookUtils.py` の関数にする

### 検証用データ

**動作確認は検証用データで行い、既存の Info（日本・兵舎・専制政治など）には検証用の値を入れない。** 新しいタグを足したら、検証用の項目（文明・指導者・志向は `docs/test-data.md`、それ以外は `docs/test-data-other.md`）に値を入れて確かめる。検証用の項目は各ファイルの末尾にあり、テキストは `CIV4GameText_TraitWorkshop_Test.xml`（説明文は共通の `TXT_KEY_CLAUDE_TEST_PEDIA`）。アイコン・グラフィックは複製元のものを使う。

- 新しい Info は既存の番号を変えないため常に各ファイルの末尾に足す。末尾に目印のコメント（`Entries of the civ-design branch go below this line`）があるファイルでは、`master` の項目は目印の**上**、`civ-design` の項目は**下**に足す

## git

- **ブランチ**: `master` がベース（DLL・Schema・Python の機能、タグ、検証用データ）。実在の文明のデザインは `civ-design`。機能は `master` で実装・コミットしてから `civ-design` で `git merge master` する。`civ-design` では `CvGameCoreDLL/`・Schema・DLL を変更しない。詳細は `docs/git-workflow.md`
- コミットの前に今のブランチを確かめる。ブランチを切り替えたら配置し直し、キャッシュも消す
- `2b1bf36` が無改造の公式ソース（`git diff 2b1bf36 -- CvGameCoreDLL`）。Unofficial 3.19 Patch 1.6 を取り込んである（`UNOFFICIAL_PATCH` の印）
- Edit ツールは、書き換えた既存行の**行末の空白・タブを消す**ことがある。編集後は `git diff` で意図しない削除行がないか確認し、あれば元に戻す
- `Assets/CvGameCoreDLL.dll` も git で管理する。DLL を作り直したら、元になったソース変更と同じコミットに含める
- `core.autocrlf=false`。既存ファイルは CRLF なので、新しいテキストファイルも CRLF で作る
- リモートは `origin`（非公開）。**コミットはユーザーの指示があったときに行い、そのあとの push は Claude が行ってよい**

## Codex との並行作業

このリポジトリでは OpenAI Codex CLI も使う。Codex の担当は**画像関連作業に限る**。Claude Code は C++、DLL、XML、ゲーム内 Python、ビルド、配置、Git 管理を担当する。

- 原則として Codex が管理するもの: `art-src/`、`tools/image/`、`Assets/Art/Interface/Buttons/` 内の Codex が生成する画像
- Codex の作業中にブランチを切り替えない
- Codex の画像変換中にビルド・配置を行わない
- Codex の作業ファイルを無断で変更・削除しない
- `git add .` や `git add -A` は原則として使わず、コミット対象を明示する
- Codex が作成した画像のコミットは、ユーザーの指示に基づいて Claude Code が行う
- `AGENTS.md` は Codex 専用の指示ファイルとして扱う（Claude は編集しない）

## 詳細ドキュメント（docs/）

該当する作業のときだけ、必要な部分を読む。

| ファイル | 内容 |
|---|---|
| `docs/code-layout.md` | コードの置き場所、セーブするメンバの足し方、志向の値を調べる関数、説明文、`Actions` / フックの使い分け |
| `docs/xml-rules.md` | タグを追加する手順、XML の読み込み順、XML キャッシュと `uiFlag` の現在の値、テキストの書き方 |
| `docs/xml-tags.md` | 追加した XML タグの索引。仕様は `docs/tags/` の分野ごとのファイル（タグ名で Grep する） |
| `docs/source-review.md` | リリースの前のソースレビューの手順（タグの名前と汎用性、C++、セーブ、文書） |
| `docs/build-env.md` | ビルド・`tools/` の一覧・check_refs・配置・自動テスト・ツールチェーンの詳細 |
| `docs/git-workflow.md` | ブランチ運用とマージの目印 |
| `docs/test-data.md`・`test-data-other.md` | 検証用データの中身（文明・指導者・志向／それ以外） |
| `docs/test-log.md` | 動作確認の記録（2026-12-31 までは `docs/archive/test-log-2026.md`） |
| `docs/city-radius.md` | 都市圏の半径（都市圏のタイルを扱うコードを書くとき） |
| `docs/spells.md` | 呪文 |
| `docs/python-screens.md` | 社会制度の画面、ペディア（画面番号の落とし穴）、Mod に入れている Python の一覧 |
| `docs/ai-hidden-behavior.md` | AI の隠れた態度補正・宣戦の判定・狙う文明と都市・世界遺産・難易度補正 |
| `docs/manual/`・`docs/package/` | 配布物に入るマニュアルと README、リリースノート |
| `docs/archive/` | 役目を終えた文書（`Actions` の設計 `trigger-design.md` など） |

`civ-design` ブランチだけにあるもの:

| ファイル | 内容 |
|---|---|
| `docs/civ-design.md` | 実在の文明のデザイン |
| `docs/planning/` | 計画とアイデア（`v4-plan.md`・`v4-ideas.md`・`post-v3-ideas.md`・`balance-notes.md`、文明の案は `brainstorm/`） |
| `docs/v2-ideas.md`・`docs/civ4_mod_design_handoff.md` | 古いアイデアのメモ（実装済みの項目も混じる） |
| `docs/graphics-list.md` | 画像の一覧と Codex への依頼（`tools/image/convert_buttons.py` が Type 名を読む） |
| `docs/release-checklist.md` | リリースの手順と確認項目 |
| `docs/trait_workshop_mod_research_verified.md`・`docs/reference-ashes-of-erebus-traits.md` | ほかの Mod の調査 |

- タグを足したら `docs/tags/` の該当ファイルと `docs/test-data*.md` を更新する（項目の形は `docs/xml-tags.md`）。ユーザーが動作確認したら `docs/test-log.md` に 1 行足す（コミットの前）
- docs のファイルも UTF-8・CRLF
