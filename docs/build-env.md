# ビルド環境・配置の詳細

CLAUDE.md の「ビルド」「配置」の補足。ビルドや配置で困ったとき、ツールチェーンに触れるときに読む。

## ビルド

- 出力: `CvGameCoreDLL\Release\CvGameCoreDLL.dll`（と `.pdb`）。成功時に `Assets\CvGameCoreDLL.dll` へコピーし、続けて `<BTS>\Mods\Trait_Workshop\` へ配置する
- 全ビルド約 2 分、変更なしなら 0 秒。ヘッダを 1 つでも変えると PCH 経由で全再コンパイルになる
- build.bat はビルド後に依存 DLL を検査し、MSVCR71.dll に依存しない／MSVCR80 以降に依存する DLL は失敗扱いにしてコピーしない
- `Makefile` は `CvGameCoreDLL.vcproj` の **Final Release**（製品版 DLL と同じ構成）を再現したもの。`CvGameCoreDLL.vcproj` は設定の参照用。新しい Visual Studio で開くと別のコンパイラ用に変換されるので開かない
- Debug 構成は未整備（Release のみ）。Release では `FAssert` は無効
- ビルド対象外: `CvTextScreens.cpp`（vcproj 未登録）、`CvGameCoreDLL.rc`（MFC の afxres.h が必要。中身はバージョン情報のみ）

## 英語版（2026-12-03 に方式を決定）

日本語版と英語版は、ブランチを分けず **1 つのソースからビルドと配布のときに切り替える**。差分は DLL の `CYBERFRONT`（5 ファイル 30 行。文字コード・日付・GameSpy・exe とのインターフェースの型）と、Python 4 ファイルの `CYBERFRONT` の囲みだけで、テキスト XML は両言語が同居している。

- DLL: `build.bat en`（`en rebuild`・`en clean` も可）。`Makefile` が `EDITION=EN` のとき `CYBERFRONT` を定義せず、出力を `CvGameCoreDLL\Release_en\` に分ける（日本語版の `Release\` と上書きし合わない）。`Assets\` へのコピーも配置もしない（日本語版 exe では動かない）。全ビルド約 2 分。リンクのときに `LNK4089: all references to 'KERNEL32.dll' discarded by /OPT:REF` が 1 行出るが、害はない（`KERNEL32` を使うのは、日本語版だけの文字コードの変換）
- Python: `tools\make_english.py`（Python 3、`-I` で実行）。`# >>> CYBERFRONT` と `# <<< CYBERFRONT` の間で、行頭が `#` の行（元の英語版の行）の `#` を外し、それ以外の行（日本語版で足した行）を捨てる。`--check` は囲みの対応だけを調べる。`python -I tools\make_english.py OUT_DIR` は、変更したファイルだけを `OUT_DIR\Assets\Python\...` に書く
- フォント: `tools\make_english_font.py`。英語版の `GameFont.tga`・`GameFont_75.tga` は日本語版と少し違う（狭い範囲）。Mod が足したシンボルは別の範囲なので、英語版のシートに、Mod が変えたピクセル（Mod と日本語版の元ファイルの差）だけを貼り込んで作る。範囲が重なったら失敗にする
- 英語版の Mod フォルダへの配置: `python -I tools\deploy_english.py "<英語版の Beyond the Sword フォルダ>"`。`Assets\` を一時フォルダに複製し、Python・フォント・DLL を英語版に差し替えて、`<英語版>\Mods\<MODNAME>\` へミラー同期する（先に `build.bat en`）。起動は `tools\launch.ps1 -EnglishBts "<同じフォルダ>"`
- 英語版の環境（Steam）: `C:\Program Files (x86)\Steam\steamapps\common\Sid Meier's Civilization IV Beyond the Sword\Beyond the Sword`。日本語版の元ファイルとの比較（2026-12-03）: Python は変換後に英語版と一致（この Mod が使うファイルはすべて）、置き換えている XML 37 ファイルは日本語版と英語版で同一、流用している画像も同一、違うのはフォントだけ
- **英語版の配布物を作るときの `--english-bts` は、日本語化パッチを入れる前のコピーを渡す**（2026-12-19 に判明）。Steam 版に日本語化パッチを入れると、そのフォルダの `GameFont.tga`・`GameFont_75.tga` が日本語版のシートで上書きされる。それで作った英語版のフォントは日本語版のシートになり、英語版 exe で産出（食料・生産力・商業）のアイコンがカタカナ（・ア コ）に化ける（ペディアの志向の説明、本体の「Financial」の説明など。パッチ入りの Steam 版では本体そのものも同じ症状）。パッチ前のコピーは `C:\claudeCode\jp-patch-test\backup\steam-full\Beyond the Sword`（親フォルダに `Warlords` と `Assets` もある）。`make_english_font.py` は英語版のシートが日本語版と同一なら失敗する
- 配布物（zip）: `python -I tools\package.py ja OUT.zip` / `python -I tools\package.py en OUT.zip --english-bts "<英語版の Beyond the Sword フォルダ>"`（先に `build.bat` / `build.bat en`）。今のブランチの Mod を、検証用データを外して `<MODNAME>\` の下に `Assets\` と `.ini` を入れた zip にする。`docs\manual\<ja または en>\`（Mod 作者向けマニュアル）があれば `<MODNAME>\Manual\` として入れ、章どうしのリンク切れと検証用データの名前（`TRAIT_TEST_〜` など。本体の `REVOLT_TEST_PROB` は除く）を調べる（ブランチにマニュアルがなければ飛ばす）。`docs\package\<MODNAME>\README_<ja または en>.txt` を `<MODNAME>\README.txt` として入れ、文中の `<MODNAME>` を Mod 名に置き換える（ファイルがなければ失敗。`<VERSION>`・`<AUTHOR>`・`<CONTACT>` が残っていれば警告）。コミットしていない変更（`docs\manual` を含む）があると失敗する
  - 外すもの: `<Type>` に単語の `TEST` を含む Info（`TRAIT_TEST_...`・`CIVILIZATION_TEST` など。`PROTEST` は対象外）、`<Tag>` に含む文言、含むコメント（無効にした検証用の呪文など）、ほかの Info に残った `TRAIT_TEST` のような 1 行の参照、`CIV4GameText_TraitWorkshop_Test.xml`、`Python\ct.py`、ほかの Python の `# >>> TEST DATA` から `# <<< TEST DATA` までの行（検証用の項目が呼ぶ関数は、この 2 行で囲む。2026-12-15）
  - 検査: 検証用の志向だけを書いた `PrereqOrTraits` などの前提の一覧が空になっていないこと（空の前提は「だれでも使える」になる。その Info の名前に `TEST` を入れて、丸ごと外れるようにする。2026-12-10）、XML と Python のコードに `TEST` が残っていないこと（Python の説明コメントは除く）、`tools\check_refs.ps1 -Assets <Assets>` のエラーが 0 件であること。どれかが失敗すると zip は作らない
  - マニュアルの入門の章（`first-trait.md`・`samples.md`）の XML は `python -I tools\make_sample_mod.py [ja|en] [--user]` で確かめる（2026-12-20。`--check` を付けると検査だけで、ゲームが起動中でも使える）。配布物と同じ中身の複製に、章の ```` ```xml ```` のブロックを、その前の文章に書いてある場所（ファイル・項目・終わりのタグの名前を `` ` `` で囲んだもの）へ足して、`Mods\Trait_Workshop_Samples` を作り（`--user` なら `ドキュメント\My Games\Beyond the Sword(J)\MODS`。日本語版もここを読む）、`check_refs`・`check_xml -Assets` を通し、日本語と英語のマニュアルのブロックが同じかも調べる。試すときに使わないブロックは ```` ``` ```` だけで始める。起動は `tools\launch.ps1 -Mod Trait_Workshop_Samples`。Info の数が変わるので、前と後にキャッシュを消す。終わったら `--remove` で消す
  - 確認用に配布物を Mods に入れて起動するときは `tools\launch.ps1 -Mod <フォルダ名>`。Info の数が変わるので XML キャッシュを消す
- 英語版の Python は git に入れず、配布物を作るときに生成する。この Mod が足した行は囲みの外にあるので、そのまま残る
- 未確認: 英語版 3.19 の元ファイルが、囲み以外の部分でも日本語版と違うかどうか（英語版のファイルがないと確かめられない）。英語版 exe での動作確認は、英語版の環境かテスターが必要

## Steam 版 + 非公式日本語化パッチ（2026-12-05 に確認）

Steam 版（英語）に Civ4 Multi Wiki の日本語化パッチ（for Steam 1.0.7）を入れた環境向けの配布物は `python -I tools\package.py ja-steam OUT.zip`（先に `build.bat en`）。README は `docs\package\<MODNAME>\README_ja-steam.txt`。

- パッチは正規の exe を変えず、`Civ4BeyondSword_japan.exe` と `Beyond the Sword(J)`・`Warlords(J)`（シンボリックリンク）を足す。`Assets\CvGameCoreDLL.dll` は変えない
- フォント（`GameFont*.tga`）は日本語版と同一。英語版のフォントを持つ Mod を入れると、都市画面などのアイコンが消える
- 日本語の文章は `<French>` に入っている（ゲームの言語はフランス語、ini は `Language = 1`）。`<Japanese>` は読まれない
- そのため配布物は、日本語版の Python とフォント、英語版 DLL（`Release_en`）、`<French>` を同じ項目の `<Japanese>` に差し替えたテキスト（`package.py` の `french_from_japanese`）の組み合わせ。マニュアルは日本語版
- 起動確認は `tools\launch.ps1 -EnglishBts "<Steam の Beyond the Sword>" -ExeName Civ4BeyondSword_japan.exe`。設定・ログ・キャッシュは `My Games\beyond the sword`（英語版と同じ）

## `tools/` の一覧

| ファイル | 内容 |
|---|---|
| `check_refs.ps1` | 名前の参照の検査（build.bat が実行。下の節） |
| `check_hooks.py` | XML の Python の式と `Actions` の検査（check_refs が実行） |
| `check_names.py` | 最後のリリースより新しいタグの名前の検査と、旧名の使用の警告（check_refs が実行。規則は `docs/xml-rules.md`）。`--docs` を付けると、`docs/tags` とマニュアルにないタグも出す |
| `check_xml.ps1` | XML の形式の検査（ゲームと同じ MSXML） |
| `make_actions_schema.py` | `tools\actions_schema.xml` の `Actions` の要素を、各スキーマに書き込む。`--check` で確認 |
| `launch.ps1` | Mod を指定して Civ4 を起動。起動中なら終了コード 2 で何もしない |
| `run_autotest.ps1` | 検証用シナリオを起動し、仕組みの値と動きをゲームの中で自動で確かめる。`-Cases SCREENS` で画面の写真、`-World` で地球の地図の AI だけのゲーム。項目は `tools\autotest\`（「ゲーム内の自動テスト」の節） |
| `picture_sheet.py` | 自動テストの写真を並べる |
| `ai_report.py` | AI だけのゲームで、どの指導者が何をしたか |
| `crashdump.py` | 強制終了のダンプを読む（「クラッシュの分析」の節） |
| `compare_dll.py` | 2 つの DLL で同じセーブから AI だけを進め、毎ターンの全状態（乱数・プレイヤー・ユニット・都市・タイル）が同じかと、1 ターンの秒数を調べる。速さだけの変更の確認に使う |
| `profile_game.py` | 動いているゲームの、DLL のどの関数に時間がかかっているか（`python -I tools\profile_game.py 20 [--callers CvPlayer::関数]`）。DLL をビルドしたフォルダで実行する（`symbols\` を読む） |
| `make_plot_lsystem.ps1` | ユニークの施設の地面の飾りと、`plot_lsystem*.xml` の断片（build.bat が実行。下の節） |
| `make_edge_wall_nif.py` | 辺の長城のモデル |
| `make_wall_test_map.py`・`make_wrap_test_map.py` | 長城・地図の端のつながりの検証用シナリオ |
| `make_sample_mod.py` | マニュアルの入門の章の XML から、動かして確かめる Mod `Trait_Workshop_Samples` を作る |
| `package.py` | 配布用の zip を作る（検証用データを外す。`docs/release-checklist.md`） |
| `make_english.py`・`make_english_font.py`・`deploy_english.py` | 英語版の Python・フォントの生成と、英語版 BtS への配置（「英語版」の節） |
| `claude_guard.py` | Claude Code が Bash / PowerShell のコマンドを実行する前のフック（`.claude\settings.json`）。繰り返したミスの形のコマンドを拒否する（下の「コマンドのフック」） |
| `make_autotest_mod.py`・`make_world_scenario.py` | 自動テスト用の Mod と、AI だけのゲームの地球の地図（run_autotest が実行） |
| `make_v3_test_map.py` | v3 の機能の検証用シナリオ |
| `save_symbols.ps1` | ビルドごとに DLL と `.pdb` を保存（build.bat が実行。「クラッシュの分析」の節） |
| `make_double_canoe.py`・`make_inca_tunnel_art.py` | 双胴カヌーとインカのトンネルのモデル |
| `copy_unit_art.py` | ゲームのユニットの 3D を `Assets/Art/Units/` に複製し、テクスチャの別名化と部品の非表示 |

## check_refs.ps1

build.bat がビルド後（配置の前）に実行する（約 2 秒。`build.bat deploy` では実行しない）。エラーがあっても配置は続け、終了コードも変えない。

調べるもの: ゲームが読む XML（`<BTS>` → `<WL>` → `<CIV4>` の順で最初のもの）の `<Type>` と `GlobalTypes.xml`（`ARTSTYLE_` / `CONTACT_` / `FLAVOR_` / `FORMATION_` など）、テキストの `<Tag>` と照合して、

- 定義されていない名前（接頭辞が既知のもの）、無いテキストキー、`<Type>` の重複
- 要素の種類と違う名前（警告。`<TraitType>` に `UNIT_` など）
- Mod のテキストキーの重複（警告）
- 志向の `RuleChanges` の `<DefineName>` が、DLL の表（`CvEnums.h` の `TRAIT_RULE_LIST`）にない。表の定数に説明文（`TXT_KEY_RULE_〜`）か `GlobalDefines` の値がない
- 志向の `ConditionalFreeTraits` の輪（警告。条件が外れても志向が残る）
- 最初の挨拶のない指導者（警告。2026-12-20）: `bPlayable` の文明の `Leaders`（`bLeaderAvailability` が 1）のうち、`AI_DIPLOCOMMENT_FIRST_CONTACT` の `Response` に `LeaderType`（または文明）がないもの。この型だけは全員に当てはまる `Response` がなく、抜けると AI は初対面で何も言わない。ゲームが読む `CIV4DiplomacyInfos.xml`（Mod になければ本体）を調べ、`TEST` を含む名前の指導者は除く。ほかの指導者別の型（会話拒否・和平拒否など）は共通の文があるので調べない
- 同じ引数を 2 回使うテキスト
- `ModNetMessage` の番号（`iData1`）の重複（2026-12-28）: DLL の `MOD_NET_MESSAGE_*` と Python の同名の定数は 1 つの番号の並びを共有し、DLL が先に受け取るので、重なると Python のポップアップの答えが DLL に取られる。Python の `sendModNetMessage` の第 1 引数が `MOD_NET_MESSAGE_` で始まる定数でないものもエラーにする
- Python と XML の `Py...` の式の中の引用符で囲んだ名前（コメント行を除く）
- XML の Python の式（2026-12-20。`tools\check_hooks.py` を呼ぶ。手で実行するなら `python -I tools\check_hooks.py`）: 文法の誤り、Python 2.4 にない書き方（`a if c else b` など）、無い名前（近い名前の候補を出す）、共通関数の引数の数、`pPlayer`・`pCity`・`pUnit`・`pPlot` の無いメソッド（`Cy*Interface*.cpp` の `.def` と照合）。使える引数は `CvTraitInterface.py` の `HOOK_ARGUMENTS`、`CvHookInterface.py` の `UNIT_HOOK_ARGUMENTS` と `INFO_HOOK_ARGUMENTS`、`CvHookErrors.py` の `INFO_HOOKS` から読む
- ゲームが何も言わずに受け取るが、見た目どおりに効かない値（2026-12-29。同じ `tools\check_hooks.py`）:
  - リストの項目の前のコメント（`<ProductionTraits>` のすぐ下など）。BtS の読み込みがコメントを 1 つ目と数え、最後の項目を読まない。コメントはリストの要素の前に書く
  - 戦闘力のあるユニットの `iCombatLimit` 0（労働者から複製したときの値）。`CvUnit::canAttack` が必ず断るので、一度も攻撃できない。100 にするか、`bOnlyDefensive` を 1 にする
  - Python 3 が要る。`build.bat` は PATH を絞るので、レジストリ（`Software\Python\PythonCore`）で探す。無ければ「not checked」と出して、ほかの検査は続ける
- ソースの形式（ASCII のみ・CRLF）

本体からコピーしたファイルにある本体と同じ誤りは数えるだけで表示しない。

## 施設の地面の飾り（make_plot_lsystem.ps1、2026-12-08）

- 農場の作物・牧草地の柵・プランテーションの木など、施設の地面の飾りは、本体の `XML\Buildings\CIV4PlotLSystem.xml` が `<Attribute Class="Improvement">IMPROVEMENT_FARM</Attribute>` のように施設の名前で決めている。そのままだと、ユニークの農場は農家だけが出て畑が出ない
- `build.bat` が配置の前に（`build.bat deploy` でも）`tools\make_plot_lsystem.ps1` を実行し、本体のファイルから `Assets\XML\Buildings\CIV4PlotLSystem.xml` を作る（git の対象外。手で編集しない）
- 本体の施設と同じ `ArtDefineTag` を持つ Mod の施設を、その施設の名前の横に足す（`!IMPROVEMENT_FARM` なら `!` 付きで）。各ブランチの施設から作るので、`civ-design` の文明の施設も自動で入る
- ボタンを変えるために専用の ArtDefine を作った施設は、NIF の**ファイル名**が本体の施設と同じなら同じ扱いにする（2026-12-14。それまでは `ArtDefineTag` が違うと一覧から落ちて、地面の飾りもモデルも出なくなった）。NIF が別のフォルダ（部品を消した複製など）なら、goal の `NIF`・`KFM` も専用のものに差し替える（全時代で同じモデル）。そのため、複製のファイル名は変えない
- 資源も同じ（2026-12-25）: 本体の資源と同じモデル（`CIV4ArtDefines_Bonus.xml` の `NIF`）を使う Mod の資源は、`<Attribute Class="Bonus">` の一覧と `goal:BONUS_〜` に、その本体の資源と並べて足す。香辛料・染料・絹などのプランテーションの作物が、Mod の資源でも出る
- 施設の名前で引かれる `<ArtRef Name="goal:IMPROVEMENT_FARM">`（農家と畑の広さ `iCropAreaMultiplier`。`Improvement` の属性を持たない）も、Mod の施設の名前で複製してすぐ後に置く。これがないと資源のない農場に畑が出ない（資源のある農場は資源ごとの作物の `ArtRef` で出る）
- 足す施設が 1 つもなければファイルを消し、ゲームは本体のものを使う
- `tools\package.py` は検証用データを外したあと、配布物の `Assets` でもう一度実行する（検証用の施設の名前を残さない）
- 見た目を変えたい施設（農場の美術で畑を出したくないなど）が出たら、このスクリプトに除外の仕組みを足す
- Mod 独自のノードと production は `tools\plot_lsystem*.xml`（断片。ファイルごと）に書き、スクリプトがファイルの末尾に足す（2026-12-13、長城の試作）。今は断片を使う Mod の施設はない。辺の長城（資源 `BONUS_EDGE_WALL_<部品>`。以前は施設もあった）は L システムを使わず、組み合わせごとの 1 つのモデル（`tools\make_edge_wall_nif.py`。下の「わかったこと」）。以前の断片とそれを書く `make_wall_lsystem.py` は 2026-12-16 に消した（歴史は git）。断片が参照する施設が 1 つでも Mod に無ければ（検証用データを外した配布物）、そのファイルは足さない（コメントの中の名前は数えない）。断片の `PLOT_ROOT` の production の施設は、本体の汎用の production（`IMPROVEMENT_ALL`）と、`fTwist` を持つ資源の goal から外す（下の「わかったこと」）
- 環境変数 `LSYSTEM_LOG=1` を付けて配置すると、`bEnableLogging:1` にする。ゲームが `Logs\LSystem.log` にタイルごとの配置の探索を書く（PowerShell: `$env:LSYSTEM_LOG = '1'; & 'C:\claudeCode\civ4mod-master\build.bat'`）。1 回の起動で数百万行になることがあるので、普段は付けない

### L システムでわかったこと（2026-12-13、長城の試作）

- `PLOT_ROOT` は 12×12。タイル 1 辺は 180（`PLOT_SIZE`）なので、`Translate` の 1 は 15。`0,6` が北の辺の中央、x が東
- 施設の配置は 2 段だけ。(1) `goal:IMPROVEMENT_〜` を持つノードを 1 つ深さ優先で探して置く、(2) その goal の `szExtra:art:〜` に書いた名前の `ArtRef` を 1 つずつ探して置く（`bExtraGoalOnly:1`。絹のプランテーションの糸車・干し棚と同じ）。同じ production の残りのノードは「Visit failed: IsTerminal」で置かれない。部品を複数置くなら、goal 以外は名前の違う extra にする
- extra の探索は、ノードを含む production を 1 つに決めてから辿るようで、同じノードを 2 つの production（資源あり・なしなど）に入れると見つからない（「Could not place the artref ... requested as an extra」）
- `goal:BONUS_CORN` など `fTwist:-0.785` を持つ資源の goal（トウモロコシ・綿・染料・オリーブ・絹・香辛料・砂糖・タバコ）があるタイルでは、配置全体が -45 度ねじれる。小麦・豚などはねじれない。`Rotate 45` を付けた中間ノード（12×12 でも 1×1 でも）は「ShouldExploreNode returned false」で拒否されたので、打ち消すのではなく、資源の goal に `Improvement` の条件を足してその施設のタイルで使わないようにした
- 何も付けないと 1 タイルの部品はすべて同じ高さに置かれ、丘陵のタイルでは持ち上がる。`bForceGround:1` は効かない。`szForceContourNode:BUILDING`（村の建物と同じ）で部品ごとに地面の高さに置かれる。`szForceContourGeometry:BUILDING`（要塞の影と同じ）で長い部品を地面に沿わせるのは、継ぎ目の段差が大きかった。`BUILDING` は万里の長城のモデルの形状の名前
- 万里の長城の部品は Warlords の `Art/Structures/Buildings/Great_Wall/` にファイルのまま置かれている。`Great_Wall_1Unit.nif` は 37×37 のブロック、`2Unit` は長さ 74、`4Unit` は 148（x 方向）、高さは -12〜33。塔 `Great_Wall_Tower.nif` と `Great_Wall_CornerTower.nif` は同じ形の正方形（約 67×67、高さ -12〜52）で、同じフォルダにある
- 1×1 のノードを辺の上（`Translate` の 6）に置くと、タイルからはみ出す半分だけ内側（5.5）に寄せられる。2 つのタイルが同じ角に置いた塔が 15 ずれて重なって見えた。ノードを 5.5 に置き、`ArtRef` の `<Translate>`（単位は `To` と同じ。ベースでは砂糖の池が 0,0 で使うだけ）でアートだけを 0.5 外に出すと、角と辺にぴったり乗る（2026-12-13、`tools\make_wall_lsystem.py`）
- `To` の `<Rotate>90</Rotate>` で回した 1×1 のノードは、その場で向きだけ変わる（東西の辺のブロックが塔の中心に入る）。回したノードの `ArtRef` の `<Translate>` がノードと一緒に回るかは確かめていない（東の辺は (0.5,-0.5) にして、どちらでも外に出るようにした）
- 汎用の production（`Node_12x12` 以下）を通ると、goal を探す総当たりで 1 タイルのログが数万〜数十万行になり、置くのが重い。外すと 1 タイル 45 行ほど
- L システムが何も置けなかった施設は、その施設のアートの NIF をタイルの中央に置く
- goal の名前（`goal:` と型の名前）は 31 文字まで。32 文字の `goal:IMPROVEMENT_EDGE_WALL_NESWT` では、シナリオを読み込むときに exe が 0xc0000409（スタックの上書き、`Civ4BeyondSword.exe+0x8535e`）で落ちた。施設の名前を `IMPROVEMENT_EDGEWALL_` に縮めた（2026-12-16）
- `<Attribute Class="Improvement">` の施設の一覧は 1 KB ほどまで。壁の施設 31 個を外す名前で汎用の production の一覧が 1164 文字（本体の最長は 182）になると、同じ場所（`+0x8535e`、0xc0000409）で落ちた。15 個（約 800 文字）では落ちなかった。壁の施設も組み合わせごとのモデルにして L システムから外した（2026-12-16）
- 資源も同じで、`bIsPartOfBonus` の部品を 1 つも置かなかった資源は、資源のアートの NIF をタイルの中央に置く（鉄と鉱山が並ぶ仕組み）。施設の配置とは別なので、施設と両立し、施設の `fTwist` でもねじれず、丘陵でも見た目は問題なかった。辺の壁の資源はこれを使い、組み合わせごとに部品を並べた 1 つの NIF にした（2026-12-16、`tools\make_edge_wall_nif.py`。塔の NIF に 1Unit の形状データを足し、部品ごとの `NiTriShape` がデータと材質を共有する）
- 資源のモデルは、ゲームがおよそ 0.9 倍に縮めて置く。辺の壁の部品は描くタイルの中央へ 1 割ほど寄り、角の北東側のタイルが描いた塔と南西側のタイルが描いた塔が 18 ずれた（2026-12-16、都市画面の真上からのスクリーンショットで測った。タイル 101 ピクセルに 10 ピクセル）。`make_edge_wall_nif.py` は部品の位置を `ENGINE_SCALE`（0.9）で割って置く
- 資源の壁を L システムで施設と並べる試みは失敗した（2026-12-15〜16）。(1) `PLOT_ROOT` は先に探した goal の production で 1 回だけ展開されるので、壁だけの production では施設が、施設の production では壁が置けない。本体の production の複製に壁のノードを足せば両方置ける。(2) ただし `fTwist` を持つ施設（小屋・村落・村・町・農場・要塞・プランテーション・ワイン農園・作業中の土地）はタイル全体を -45 度ねじり、壁も回る。ねじれのない goal の複製で防げる。(3) 部品を extra で置くと、extra ごとに未展開のノード全体（`Node_12x12` 以下）を探し直し、小屋のタイル 1 枚で数十万〜百数十万行、起動が極端に重くなった。(4) 一括の配置（BFS）は、本体の木の外に足したノードには入らず、部品を置かなかった（ノードの `bNotBFS` の有無にかかわらず）。(5) 資源の goal に絵を付けると、施設として探されて紫の球になる（本体の資源の goal は `bPlace:0`）

## 配置

- `Assets\` → `Mods\Trait_Workshop\Assets\` を robocopy `/MIR` で**ミラー同期**する。リポジトリから消したファイルは Mod 側からも消える（`*EXTRA File` と表示される）
- `Trait_Workshop.ini`（`ModularLoading = 0` など。civ-design では `Trait_Workshop_Civs.ini` で、`ModularLoading = 1`）→ `Mods\Trait_Workshop\Trait_Workshop.ini` を上書きコピーする。Mod フォルダ直下のその他のファイル（`Trait_Workshop.ini.bak` など）には触れない
- `PublicMaps\`（検証用のシナリオ。`tools\make_wall_test_map.py`・`tools\make_wrap_test_map.py`・`tools\make_v3_test_map.py` が書く）→ `Mods\Trait_Workshop\PublicMaps\` をミラー同期する。「シナリオをプレイ」で選ぶ。配布物（`tools\package.py`）には入らない
- `Mods\Trait_Workshop\` は普通のフォルダ（ジャンクションではない）
- Civ4 の起動中に、それでもファイルがロックされていた場合は `DEPLOY FAILED`（終了コード `1`）。ゲームを終了してから `build.bat deploy` を実行する
- Civ4 は DLL を起動時に読み込むので、起動中のゲームに新しい DLL は反映されない（反映には再起動が必要）
- `<BTS>\Mods` が無い環境では警告を出して配置をスキップする（ビルドは成功扱い）
- ゲーム本体のパスと Mod 名は `build.bat` の `BTS` / `MODNAME` で定義している
- `Mods\` は Users に書き込み権限があるので、管理者権限なしで配置できる（VirtualStore へのリダイレクトも起きない）
- `<BTS>\Assets\CvGameCoreDLL.dll` は製品版 DLL。上書きしない。`<BTS>\CvGameCoreDLL\` はインストール済みの SDK で、リポジトリの `2b1bf36` と同一

## ゲーム内の自動テスト（2026-12-29）

`powershell -ExecutionPolicy Bypass -File tools\run_autotest.ps1 [-AiTurns 30] [-Seconds 1800] [-Cases 名前,名前] [-Seed 1] [-Scenario 名前] [-World "指導者の一覧"] [-Package 配布用の zip] [-CodeFile x.py] [-Keep]`

- 検証用の Mod `Mods\Trait_Workshop_AutoTest` を作り（`tools\make_autotest_mod.py`。`Assets\` の複製に、`tools\autotest\` の Python・専用の `.ini`・シナリオを足したもの。項目の値を偶然で変えるので、`TRAIT_TEST_AI` から 2 つ外してある: 最初のターンに得るランダムな志向（`TraitGain/RandomBasic`）と、都市を動かすプロジェクト（`PROJECT_TEST_RELOCATE_*`。AI のマンサが首都を動かす）。配布物には入らない）、XML キャッシュを消して起動し、メニューの「今すぐプレイ！」を押す。`-Cases` がなければ全項目と、最後に AI だけのゲームを流し、合否を表示する。DLL を変えたあとは先に `build.bat`
- 項目のファイルは `tools\autotest\` にある。一覧の名前でも流せる（`-Cases CIVS`）。名前に Civ の付くものは `civ-design` だけにある。Mod は、実行したフォルダの `Assets\` で作るので、実在の文明は `civ-design` のフォルダから流す:

  | ファイル | 一覧 | 確かめること |
  |---|---|---|
  | `CvAutoTestCases.py` | `CASES`（`-Cases` がないときはこれ） | 仕組み（検証用データで） |
  | `CvAutoTestCivs.py` | `CIVS`（`CASES` にも入る） | 実在の文明・指導者の能力 |
  | `CvAutoTestCivAI.py` | `AIUSE` | 状況を作り、AI が実在の指導者の能力を自分から使うか |
  | `CvAutoTestScreens.py`・`CvAutoTestCivScreens.py` | `SCREENS` | 画面。写真を撮る（下の「画面の写真」） |
  | `CvAutoTestTexts.py` | `TEXTS`（`CASES` にも入る） | マウスを重ねて出る説明の文に、その行が正しい数字と名前で出るか |

- **終わるとゲームを閉じ、ユーザーのセーブを戻す**。続けて何度も試すときだけ `-Keep` を付けると、ゲームは起動したまま次の要求を待つ（最後の要求は `-Keep` なしで流すか、`-NoStart -Close` で閉じる）。項目（`CvAutoTestCases.py`・`CvAutoTestCivs.py`）と進行役（`CvAutoTest.py`）は要求のたびにリポジトリから読み直すので、起動し直さずに直してやり直せる（DLL・XML・`Assets\Python` の変更には起動し直しが要る）:
  - `-Cases 名前,名前`: その項目だけ（`-Cases all` で全部）。`-AiTurns 30` も付けると、そのあとに AI だけのゲームを 30 ターン流す
  - `-CodeFile x.py`: ゲームの中で Python を実行する。`show(値, ...)` でログに書き、`run(関数)` でその場の項目を、`runAI(ターン数)` で AI だけのゲームを実行する。ゲームが起動していなければ起動し、このファイルだけを流す
- 終了コード: `0` = すべて合格、`1` = 不合格・誤り・強制終了、`3` = 見張りが打ち切った（下）、`2` = テスト用でない Civ4 が起動中（何もしない。テスト用かどうかは、起動のコマンドラインの Mod 名で見分ける）
- **見張り**: 結果は出るたびに表示し、何も出ないときは 1 分ごとに「何番目のどの項目か、何ターン目か」を表示する。止まったと判断したら、理由・止まった項目・ログの最後の行を表示し、ウィンドウの写真（`Logs\AutoTest_pictures\stalled.png`。応答がなければ撮れない）を残し、ゲームを閉じて終了コード `3` で終わる。判断の基準（スクリプトの先頭の `$startSeconds` など）:
  - 起動してもログが 180 秒できない／メニューから 90 秒進まない
  - ログも生存の印（`Logs\AutoTest_alive.txt`。ゲーム側が 2 秒ごとに書く）も 120 秒ない（ゲームが固まった、または項目の 1 歩が終わらない）
  - 印はあるが、同じ項目の同じターンのまま、ログが 240 秒増えない
  - `-Seconds`（既定 1800）を過ぎた
- 1 分を超えそうな実行はバックグラウンドで流す（スクリプトが途中で切られると、ポップアップを閉じる人も見張りもいなくなる）
- 開いたままのテスト用のゲームを閉じるだけなら `-NoStart -Close`。閉じるのは、このスクリプトが起動した Civ4 だけ（起動したときのプロセスの番号と開始時刻を `Logs\AutoTest_game.txt` に控え、閉じる前に照合する）。ほかの Civ4 は閉じない
- 項目の前ごとに、クイックロードで最初の状態に戻る（約 2.5 秒）。1 ターンは約 1.5 秒
- 最初の状態に戻るたびに、乱数の種を同じ値（1）にするので、不合格はもう一度流しても出る。`-Seed 2`・`-Seed 3` などで別の乱数にできる。**項目を足したり直したりしたら、別の種でも流す**（AI の動きしだいで、たまたま合格していることがある）
- `-Scenario ROUND` などで、シナリオの始まりを変える（項目のファイルの `SCENARIOS` にある、シナリオのファイルの書き換え。`ROUND` は地図の端がつながり、`ZIUSUDRA` はそのうえマンサの代わりにジウスドラがいる）。ゲームを起動し直し、そのために作った項目だけを流す: `-Scenario ROUND -Cases worldEdges`。`STORIES` はランダムイベントのある始まりで、`storyChain`（千夜一夜物語を最後まで）用。ふだんの一覧（`all`・`CIVS`）には入らない
- ゲームが残すオートセーブは最新の数件だけで、テストはクイックセーブも使うので、起動前にユーザーのものを `Saves\single\auto_before_autotest`・`quick_before_autotest` に控える。ゲームを閉じたあとに `-NoStart` を付けて実行すると、テストのセーブを消して控えを戻し、最後の実行の結果をもう一度表示する（次に起動するときにも戻す）
- 結果は `Logs\AutoTest.log`（項目ごとの `ok`・`FAIL`・`RESULT`。最後の行が `END` でなければ、強制終了したか、何かを待っている）と、`Logs\AutoTest_ai.csv`（AI だけのゲームの、ターンとプレイヤーごとの値）
- `SCREENS` と `TEXTS` のほかは、数値と動きだけを確かめる（説明文や画面の表示は見ない）
- 検証用のシナリオの AI だけのゲームで分かるのは、落ちずに進むことだけ。土地は草原ばかりで都市の生産力が 1 しかなく、AI は労働者 1 体に約 60 ターンかかる。AI が仕組みを使うかどうかは、下の `-World` で見る
- ゲームを起動せずに Python の文法だけ調べるときは `python -I tools\make_autotest_mod.py --check`、検証用の Mod を消すときは `--remove`

画面の写真（`-Cases SCREENS`、または `screenCongress` などの項目名）:

- 写真は `Logs\AutoTest_pictures\名前.png`。項目の結果は `LOOK`（人か Claude が写真を見て決める）。`python -I tools\picture_sheet.py "congress_*"` で並べて 1 枚にできる。**合格した写真は消し、不合格のものと、ユーザーに相談するものだけを残す**
- 項目では `yield t.picture('名前')` で撮り、`yield t.click(x, y)` で押し、`yield t.wait(秒)` で待つ。ペディアは `t.openPedia('TRAIT_…')`・`t.closePedia()`。都市の画面は `openCity`、地図の場所は `lookAt`、ユニットの選択は `selectUnit`、ゲームのポップアップを出すのは `showPopups`（`CvAutoTestScreens.py`）
- 窓だけを写す（ほかの窓の後ろにあってもよい）。クリックは窓へのメッセージで、マウスは動かない。そのため、**マウスを重ねて出る説明は撮れない**（ゲームは本物のマウスの位置を見る）。ホイールも効かないので、長い文はスクロールバーの、つまみの下を押して進める
- キーは `yield t.key(仮想キーコード, くり返しの回数)`（`ord('W')` など）。押して離す。くり返しは押し続けたときと同じメッセージ。窓にメッセージを送るので、ゲームが本物のキーの状態を見る処理（矢印キーのスクロールなど）は動かない
- 重ねて出る説明は、文だけを項目で調べる（`CvAutoTestTexts.py`）。`overWidget(WidgetTypes.WIDGET_…, iData1, iData2)`（画面の部品）・`overPlot(x, y[, True])`（タイル。`True` は Alt を押したとき）・`overCityBar(pCity)` で文を得て、`says(t, 'どこの文か', 文, 'TXT_KEY_…', (数字や名前, ))` で、そのキーの行があるかを確かめる。DLL の `CyGameTextMgr.getWidgetHelp`・`getPlotHelp` を呼ぶ（本体が呼ぶのと同じ関数）。都市の画面の文は `openCity`、ユニットの文は `selectUnit` のあとに

AI だけのゲームを地球の地図で流す（`-World`）:

- `-World "MAUI HAWAII 53 57, DIDO CARTHAGE" -AiTurns 160 -Seconds 600`。指導者と文明の名前から `LEADER_`・`CIVILIZATION_` を省いて並べ、好きな開始位置を付けられる（17 人まで。同じ指導者を何人入れてもよい）。地図は BtS の `Earth1000AD`（都市・ユニット・道を除き、資源は毎回変わる。`tools\make_world_scenario.py`）。そのたびにゲームを起動し直す。160 ターンに 2〜5 分かかる
- 50 ターンごとに、最後のオートセーブを `Logs\AutoTest_turn50.CivBeyondSwordSave`・`AutoTest_turn100...` として残す。同じ `Assets\` で作った DLL の比較（`tools\compare_dll.py`）や、続きからのテストに使う。1 ターンが 120 秒で終わらないと、そのとき動いていたユニットをログに書き、セーブを `AutoTest_stalled` に残して終わる
- `-Package <zip>` を足すと、`Assets\` の代わりに、配布用の zip（`tools\package.py` で作った日本語版）の中身で動かす。検証用データを外した Mod が起動し、AI だけで進むかを、公開の前に確かめる。指導者の名前は今のブランチから引くので、文明 Mod の zip は `civ-design` のフォルダの、枠組みの zip は `master` のフォルダの道具で動かす。英語版の zip は、この道具では動かせない
- AI だけのゲームのあと、`python -I tools\ai_report.py` で、指導者ごとに何を何回したかを表示する（都市の建設・占領、作った施設・建造物・ユニット、宣戦、取引、呪文など。`CvAutoTestWatch.py` が `Logs\AutoTest_aiuse.tsv` と `AutoTest_history.tsv` に書く）。ユニットや施設のように多いものは、名前の一部を付けたときだけ出る（`python -I tools\ai_report.py CHINAMPA`）

項目の書き方（`tools\autotest\CvAutoTestCases.py` の関数。末尾の `CASES` にも足す）:

- `t.check(内容, 値, 期待値)` で比べ、`t.note(文)` で記録する。社会制度は `t.adopt` で変える（項目の終わりに元へ戻る）。志向だけなら `giveTrait`
- `yield N` で N ターン進め、`yield 0` で画面の次の更新まで待ち、`yield RELOAD` でセーブしてロードし、`yield RESTART` でテストの最初の状態に戻る（志向のあり・なしを同じ状態から比べるとき）。**`yield` が 1 つもない関数は項目にならない**ので、最後に `yield 0` を書く
- **ロードの前に取った都市・ユニット・プレイヤーは、ロードのあとに使えない**（強制終了することもある）。取り直す
- シナリオは `Claude_Test_V3` だけ（人間 0・インド 1・マンサ 2。すべて出会い済み。水なし。海は `makeSea` で作る）。別の文明は `CyGame().addPlayer(番号, 指導者, 文明)` で足せる（ゲームには残らない）
- `addPlayer` で足した文明は蛮族と平和なまま（ゲームの中で参加する文明は、すぐ属国か宗主国になり、その取引で戦争も引き継ぐ）。実在の指導者は `join(指導者, 文明, x, y)` で足す（蛮族との戦争・文明の技術・都市・全員との出会い付き）。能力は、`changeLeader` で同じ文明の別の指導者に替えるか、別の文明と比べて確かめる
- 人間の都市の占領や、人間の `found` はポップアップを出すので、AI のプレイヤーで試す
- 戦争をしてターンを進める項目と、AI に何ターンも任せる項目では、始めに `noOtherWars()` を呼ぶ。戦争を始めた AI は、最初の数ターンにほかの AI へ技術などを渡して参戦させることが多く（別の乱数で 16 回試して 12 回）、参戦のあった回だけ不合格になる。呼んだあとも `declareWar`・`makePeace` は使えるが、`canDeclareWar` は False になる（宣戦できるかを確かめる組は、引数で除く）
- 都市に何かを完成させるときは、その前提技術も与える（`pushOrder` は強制で入れられるが、作れないものは次のターンに取り消される）。世界遺産は、`setNumRealBuilding` で一度置くと、消しても二度と作れない
- 相手の領土に `setXY` で置いた軍は、講和すると領外へ戻される。もう一度戦争にするなら置き直す
- `maxCombatStr(pPlot, pAttacker)` の攻撃側の補正（森への攻撃など）は、`pPlot` ではなく防御側が立っているタイルで決まる。先に `setXY` で置く。人間の文明は攻撃志向で、ユニットは戦闘 I を最初から持つ。兵士は都市と砦（`bActsAsCity`）で +25% になる
- `signOpenBorders` は、どちらかが筆記を持たないと何もしない。AI の船は、それを造れる港町がないと別の役割に変わる
- 人間の番に AI のユニットへ `pushMission` を出しても、予約されるだけで実行されない。戦闘は人間のユニットから攻撃し、AI からの勝ち目は `getCombatOdds(攻撃側, 防御側)`（千分率）で見る
- ポップアップが開いていると、ゲームはセーブもロードもしない。テストの間、ゲームのポップアップは止め、Mod の Python が開くものはログに書く。残ったものは、進行役がログに `PRESS` と書き、`run_autotest.ps1` がゲームのウィンドウにだけクリックを送って閉じる（マウスは動かない）。ポップアップを撮る項目は、`showPopups` で出し、撮り終えたら `t.runner.holdPopups(True)` に戻す

## コマンドのフック（`tools\claude_guard.py`）

メモに書いても繰り返したミスを、コマンドの実行前に拒否し、代わりの書き方を返す。登録は `.claude\settings.json`（リポジトリで管理）。引用符・ヒアドキュメント・コメントの中の文字は見ない。

| 拒否するもの | 理由 |
|---|---|
| スクリプトを渡さない `python -`（空のヒアドキュメント、`< /dev/null`、入力なし） | REPL が起動して時間切れまで固まり、CPU を使い続ける。中身のあるヒアドキュメントやパイプは通す |
| このリポジトリのファイルへの `sed -i` | CRLF が LF になる。`sed -b -i` は通す |
| `git add .`・対象を書かない `git add -A` | Codex の作業中のファイルが混じる |
| `Civ4BeyondSword.exe` の直接の起動 | 引用符と作業フォルダを間違える。`launch.ps1` か `run_autotest.ps1` を使う |

規則を足したら、同じファイルの `test()` に例を足して `python -I tools\claude_guard.py --test` で確かめる。フックが失敗したときは、コマンドはそのまま実行される。

## クラッシュの分析

- ビルドが成功するたびに、`tools\save_symbols.ps1` が DLL と `.pdb` を `symbols\<日時>_<PE のタイムスタンプ>\` に保存する（git の対象外、新しい 40 個だけ残す）。`build.txt` にブランチとコミット（`CvGameCoreDLL` に未コミットの変更があればその旨）
- Civ4 が強制終了したら `python -I tools\crashdump.py`（引数なしで `%LOCALAPPDATA%\CrashDumps` の最新の `Civ4BeyondSword.exe.*.dmp`）。例外の種類・レジスタ・落ちた関数とソースの行・呼び出しの流れを出す
- シンボルはダンプに記録された DLL のタイムスタンプで `symbols\` から選ぶ。見つからなければ `CvGameCoreDLL\Release` を使って警告を出す（再ビルドでコードの位置がずれるので、関数名が違うことがある）
- 呼び出しの流れはスタックの走査（call 命令の直後のアドレスだけ）なので、古い値が少し混じる。デバッガは不要（Windows の `dbghelp.dll` を使う）
- ゲームのログ（`PythonErr.log` など）には DLL のクラッシュは残らない

## ツールチェーン（MSVC 7.1 固定）

| ツール | 場所 | 備考 |
|---|---|---|
| cl / link | `C:\Program Files (x86)\Microsoft Visual C++ Toolkit 2003\bin` | cl 13.10.3077 / link 7.10.3077 |
| CRT のインポートライブラリ | 同 `lib\` | msvcrt.lib / msvcprt.lib / msvcrtd.lib は後から追加したもの。MSVCR71 / MSVCP71 / MSVCR71D を参照することを確認済み |
| Platform SDK | `C:\Program Files\Microsoft Platform SDK` | Windows Server 2003 SP1 版。`windows.h`・`winmm.lib` など |
| nmake / rc | `C:\Program Files\Microsoft Platform SDK\Bin` | nmake 7.00.8882 |
| dumpbin の代わり | `link.exe /dump /dependents` `/exports` `/headers` | dumpbin.exe は入っていない |

- `C:\Program Files (x86)\Microsoft Visual Studio .NET 2003` は中身が空（PSDK のインストーラが作ったフォルダ）。使わない
- ライブラリの検索順は Toolkit → PSDK（両方に `kernel32.lib`・`libcp.lib` がある）
- パスの定義は `build.bat` の 1 か所だけ。Makefile は環境変数 `TOOLKIT` / `PSDK` を受け取る（nmake を直接実行するとエラーで止まる）
- Git Bash から `link.exe /dump` を実行すると `/dump` がパスに変換されて失敗する。PowerShell から実行する
