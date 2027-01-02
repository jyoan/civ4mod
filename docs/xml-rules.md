# XML の詳細（タグの追加・読み込み順・キャッシュ・テキスト）

CLAUDE.md の「XML」の補足。タグを足すとき、キャッシュを疑うとき、テキストを書くときに読む。

## タグを追加する手順

次をすべて更新する。

1. `CvInfos.h`: メンバ変数と getter
2. `CvInfoBlocks.cpp`（志向は `CvTraitInfo.cpp`）: そのクラスの `initTraitWorkshop` での初期化（配列なら `uninitTraitWorkshop` で解放）と、`readTraitWorkshop(CvXMLLoadUtility* pXML)` 内の `pXML->GetChildXmlValByName(&m_iFoo, "iFoo");`。getter の本体は `CvInfoTags.cpp`。`CvInfos.cpp` の BtS の関数（コンストラクタ・`read` など）には書かない（v3 から）。ブロックの関数がまだないクラスなら、`CvInfoBlocks.cpp` に作り、BtS の関数から 1 行で呼ぶ
3. Schema（`Assets/XML/<分類>/CIV4*Schema.xml`）: `ElementType` の宣言と、親要素への `element` の追加（`minOccurs="0"`）
4. その Info クラスに `read(FDataStreamBase*)` / `write(FDataStreamBase*)` もある場合（Unit, Building, Tech, Promotion, Civic, Bonus など）: `CvInfoBlocks.cpp` の `writeTraitWorkshop` と `readTraitWorkshop(FDataStreamBase*)` の末尾にも同じ順序で追加し、ブロックの `uiFlag` を上げる（現在の値は下の「XML キャッシュ」）。クラスの `uiFlag`（`SAVE_FLAG_TRAIT_WORKSHOP_BLOCK`）は変えない
5. Python から使うなら `CyInfoInterface*.cpp` で公開する（上限に達しているファイルがある。`docs/code-layout.md`）
6. 検証用の項目に値を入れ、`docs/tags/` と `docs/test-data*.md` に書く（項目の形は `docs/xml-tags.md`）

タグの置き方:

- 関連するタグはなるべくノードにまとめる（`Conquest`・`Wander` など）。社会制度・建物と同じ名前のタグはノードに入れない（`docs/xml-tags.md`）
- 志向と昇進の Schema は見出しのコメントで分野ごとに並べてあるので、新しいタグは該当する見出しの下に置く（志向は `ElementType` の宣言と `TRAIT_TEST` の値も同じ見出しで分けてある）
- 後に読み込まれる Info を参照するタグは、次の「読み込み順」に従う

タグの名前（2026-12-31 のレビューで決めた。`tools\check_names.py` が、最後のリリースのタグより新しいものだけを調べ、check_refs の警告に出す）:

1. **型の頭文字**: 数値は `i`、真偽は `b`、ノードとテキスト・種類は大文字
2. **子は親の名前を繰り返さない**: `Commander/CommanderUnitClass` ではなく `Commander/UnitClassType`。一覧の項目（`Agendas/Agenda`）とその種類（`Agenda/AgendaType`）はよい
3. **上限・下限の数値には `iMax`・`iMin` を付ける**: `iCityDistance` ではなく `iMaxCityDistance`
4. **逆に読める語を使わない**: 得る金銭を `iLostGold` と書かない（`iCompensationGold`）
5. **出来事や逸話ではなく、働きを書く**: `goldRush` ではなく `attractImmigrants`。文明ごとの味付けは、テキストのタグや引数で付ける（機械では調べられない）
6. **省略したら、その効果はない**: 省略時の値が 0・偽・なし以外になるのは、ノードを書いた時点で必要になる数値だけにして、マニュアルの「省略したときに 0 にならないタグ」に足す。入り口のスイッチ（`ProvokeWar/bProvokeWar` のような）は作らず、ノードがあれば有効にする
7. **上限は、省略か -1 で「上限なし」**（2027-01-01）: `iMax…` の既定値は -1 にして、コードは `>= 0` のときだけ上限として扱う（`GetChildXmlValByName(&m_iMaxFoo, "iMaxFoo", -1)`）。0 は「1 つも・少しも得ない」の意味になる。3.0 までのタグのうち 0 を「上限なし」と読むもの（`iMaxCities`・`GoldInterest/iMax`・`TechShare/iMaxPerTurn` など）は、そのまま 0 も受け付ける。志向や昇進で足し合わせる上限は、読むときに -1 を 0 に直す（`std::max(0, …)`）。上限で効果のオン・オフを兼ねない（`TransitTrade` は `bSupplyBonuses` を別に持つ）

汎用のタグにするための確かめ方:

- 1 つのタグ（ノード）に、別々に使える働きを 2 つ入れない（領土にする `bClaimsPlot` と、場所を絞る `Outpost`）
- 値を増やすきっかけを 1 つに決めない（`CombatLevel` のレベルは、大将軍でも `Actions` でも上がる）
- 似たものが増えそうなら、専用の子ではなく種類の一覧にする（`Agendas`）
- わざと規則から外すときは、`check_names.py` の `ALLOWED` に理由と一緒に足す

名前を変えるとき:

- **公開していないタグ**（最後のリリースのタグにない）: そのまま変える
- **公開したタグ**: 旧名も読み続ける。`readRenamedValue` で両方を読み、Schema に旧名を残し（コメント付き）、`TRAIT_TEST_OLD_NAMES` に旧名の値を足し、`check_names.py` の `OLD_NAMES`、`docs/xml-tags.md`、マニュアルの README の表に足す

## 読み込み順

- XML は `CvXMLLoadUtility::LoadPreMenuGlobals`（`CvXMLLoadUtilitySet.cpp`）に書かれた順に読み込まれ、`FindInInfoClass` で引けるのは**先に読み込まれた Info だけ**
- 例えば志向より後に読み込まれるのは施設・建物・社会制度・指導者・ユニット・文明など、先に読み込まれるのは地形・地形の特徴・昇進・兵科など
- 後に読み込まれる Info を参照するタグは、種類を文字列のまま持っておき、`readPass3()` で番号に変える（`CvTraitInfo::readPass3` が例）
- 志向の `readPass3()` は指導者・文明より**前**に呼ばれる（`CvXMLLoadUtility::LoadPreMenuGlobals`）。指導者・文明を参照する志向のタグは、文明の読み込みの直後に呼ぶ `CvTraitInfo::readFoundingVassalTypes()` で番号に変える（2026-11-23。`readPass3()` で引くと「Tag: ... was incorrect」のエラーが出た）
- 生産の種類（`ProcessInfo`）は `readPass3()` より後に読み込まれるので、`CvTraitInfo::readPass4()` で番号に変える
- 昇進の `readPass3()` は社会制度より**前**に呼ばれる（建物の種類の読み込みの直後）。社会制度を参照する昇進のタグは、社会制度の読み込みの直後に呼ぶ `CvPromotionInfo::readCivicCombatTypes()` で番号に変える（2027-01-02）
- `LoadPostMenuGlobals`（ゲームを始めるとき）で読み込まれる Info（決議・イベントなど）は、メインメニューのシヴィロペディアや文明選択の画面ではまだ無い（数が 0）。志向の説明文に出す Info は `LoadPreMenuGlobals` で読み込む。生産の種類と諜報任務は、そのために BtS の `LoadPostMenuGlobals` から移した（2026-12-10）

## 元ファイル

- `<CIV4>\Assets\XML\Civilizations\CIV4TraitInfos.xml` は 8 志向しかない古い版なので使わない。BtS(J) は自分に無いファイルを Warlords(J) から読む（例: `XML\Civilizations\CIV4TraitInfos.xml`、`TXT_KEY_UNIQUE_BUILDINGS` を含む `CIV4GameText_Warlords.xml`）。テキスト XML の多くは `<CIV4>\Assets\` にある
- 「なし」の値の失敗例: 維持費なしの社会制度に `UPKEEP_NONE` と書いて、起動時に「Tag: UPKEEP_NONE in Info class was incorrect」になった（正しくは `<Upkeep>NONE</Upkeep>`）
- 志向（`TraitInfo`）で省略できないのは `Type`・`Description`・`ShortDescription` だけ。BtS では必須だった `iHealth`〜`iMaxPlayerBuildingProductionModifier` の 11 個と `ExtraYieldThresholds`・`TradeYieldModifiers`・`CommerceChanges`・`CommerceModifiers`・`FreePromotions`・`FreePromotionUnitCombats` も、2026-11-23 に Schema で `minOccurs="0"` にした。省略すると 0 か空になる。ただし `iMaxAnarchy` は省略すると -1（上限なし）で、0 は「無政府期間なし」（精神志向）。志向の XML には、0・空・`iMaxAnarchy` の -1 を書かない
- 昇進（`PromotionInfo`）で省略できないのは `Type`・`Description` だけ（2026-11-29 に、BtS では必須だった 58 個を Schema で `minOccurs="0"` にした）。省略すると数値・フラグは 0、`NONE` の項目と一覧は空になる。`Sound` を省略すると昇進したときに音を鳴らさない（`CvUnit::promote`）。`iHotKeyPriority` は省略すると -1（ホットキーのない昇進では違いがない）。`Button` も省略できるが、ペディアや画面にアイコンが出なくなるので書く

## 追加読み込みのモジュール（`Assets\Modules\`）

- ini の `ModularLoading = 1` のときだけ、DLL が `modules\*_<ファイル名>.xml`（テキストは `*_CIV4GameText.xml`）を本体のファイルのあとに読む。新しい `Type` は末尾に足され、同じ `Type` は置き換わる。配置する ini は、枠組みの Mod が 0、文明の Mod（`Trait_Workshop_Civs.ini`）が 1（2026-12-29 から）。モジュールは `EdgeWalls`（迷宮の壁の長城の絵。`docs/manual/ja/labyrinth-walls.md`）だけ
- スキーマはモジュールのフォルダに写しを置いて参照する（`EdgeWalls_CIV4TerrainSchema.xml` など）。本体のスキーマを変えても写しは変わらないので、モジュールの定義に新しいタグを書くときは写しも直す
- 2 回に分けて読む Info（技術・昇進・施設・プロジェクト・文明・イベント）の 2 回目は、`Type` で当てる（2026-12-16、`SetGlobalClassInfo`）。BtS はファイルの先頭の Info から順に当てるので、モジュールを読むと先頭の Info の昇格先などが壊れる
- `tools\check_xml.ps1` はモジュールも検査する。`check_refs.ps1` はモジュールの名前を見ない

## テキスト

- テキスト XML（`XML\Text\`）は `encoding="ISO-8859-1"` 宣言の ASCII ファイル。日本語は `<Japanese>` の中に **10 進の数値文字参照**で書く（例: 「戦士」→ `&#25126;&#22763;`）。他の言語タグ（`<English>` など）も元ファイルに倣って残す
- 日本語をそのまま書くなら Shift_JIS で保存する（マニュアルの入門の章はこの形。この Mod のファイルは ASCII のまま）。UTF-8 は使えない: `encoding="UTF-8"` と書いて UTF-8（BOM なし）で保存したファイルは、起動中に「XML Load Error」（FXml.cpp:133）になる。`encoding` の宣言は効かず、Windows の文字コード（932）として読まれるようで、日本語の直後の `<` が壊れる。MSXML で直接開く `check_xml.ps1` では見つからない（2026-12-20 にゲームで確認）
- 新しいテキストキーの置き場所（`Assets\XML\Text\`。`XML\Text\` の xml はすべて読み込まれる）:
  - 志向（`TXT_KEY_TRAIT_*`・`TXT_KEY_CONDITION_*`・`TXT_KEY_START_BIAS*`）: `CIV4GameText_TraitWorkshop_Traits.xml`
  - `Actions`（`TXT_KEY_ACTION_*`）: `CIV4GameText_TraitWorkshop_Actions.xml`
  - 昇進: `_Promotions.xml`、呪文: `_Spells.xml`、検証用の項目の名前: `_Test.xml`
  - それ以外（メッセージ、建物、社会制度、ゲームオプションなど）: `CIV4GameText_TraitWorkshop.xml`
  - `civ-design` ブランチ: `CIV4GameText_TraitWorkshop_Civs.xml`
- 商業・産出のアイコン（`GC.getCommerceInfo(e).getChar()` など）を引数で渡すときは `%F2` と書く（`%c2` ではアイコンが「?」になる。BtS の「建造物により%F2%D1」と同じ）
- 志向の `Help` は志向の名前のすぐ後ろに付く（DLL の自動の行より前）。自動の行（`appendTraitLine` が `改行 + 空白 2 つ` を付ける）と同じ形にするため、各行を `[NEWLINE][SPACE][SPACE][ICON_BULLET]` で始める。その下の補足は `[NEWLINE][SPACE][SPACE][SPACE][SPACE][ICON_BULLET]`。ペディアは `Screens\CvPediaTextWrap.py` が折り返した部分を `•` の後ろにそろえるが、そろうのは `•` で始まる行だけ（2026-12-03）
- テキストの末尾の空白は、ゲームが XML を読むときに落ちる。後ろに名前の一覧などを続けるテキストは、BtS と同じく `[SPACE]` で終える（`[ICON_BULLET]使える諜報任務:[SPACE]`。区切りの `,[SPACE]` も）。2026-12-29 に 31 個のキーを直した
- 日本語の長い文（`_PEDIA`・`_STRATEGY`）では、数字・英字の前後に半角の空白を入れない（`1500年2月24日`）。ゲームは半角の空白のある所で行を折り返すので、数字の手前や後ろで行が早く終わってしまう。「見出し: 説明」の `: ` は全角の「：」にし、段落は `[PARAGRAPH:1]`（行の初めに空白が入り、長い文では空の行ができる）でなく `[NEWLINE]` で分ける。1 行の表示や、志向の説明（`CvPediaTextWrap.py` が折り返す）の空白はそのままでよい
- 名前（`Description`・`ShortDescription`・`Adjective` が指すテキスト）に半角の `:` を入れない。ゲームは名前を「形:形:形」と読むので、`:` から後ろが表示されない（英語版の `The Heir: Trajan` が `The Heir` になっていた。2026-12-29）
- テキストの中で同じ引数を 2 回使わない（`%s1_Feature … %s1_Feature`）。ゲームは片方しか置き換えず、もう片方が `%s1_Feature` のまま出る。2 回目はコードから同じ値を別の番号（`%s3`）で渡す
- 日本語版の用語: Trait は「〜志向」（例: `TRAIT_INDUSTRIOUS` = 勤労志向）。ペディアの見出し `TXT_KEY_PEDIA_TRAITS` は「特性」

## XML キャッシュ

- `CvCivilizationInfo` などストリーム版 `read` / `write` を持つ Info クラスは、exe が XML キャッシュ（`%LOCALAPPDATA%\My Games\Beyond the Sword(J)\cache`）経由でも読み込む。exe は `CvGlobals::read/write*InfoArray` を呼び、そこから各 Info の `read` / `write` が使われる
- v3 から、これらのクラスの `write` は BtS のデータを BtS と同じ形で書き、クラスの `uiFlag` を `SAVE_FLAG_TRAIT_WORKSHOP_BLOCK` にして、最後に Mod のデータを 1 つのブロックとして書く（`CvInfoBlocks.cpp` の `writeTraitWorkshop`。ブロックは自分の `uiFlag` を持つ）。BtS のキャッシュ（クラスの `uiFlag` が 0）や 3.0 より前のキャッシュでは、Mod のデータがフラグなしで BtS のデータの直後にあるので、`readTraitWorkshop(stream, uiFlag)` はクラスの `uiFlag` をブロックの `uiFlag` の代わりに使って読む
- これらのクラスに項目を足したら、ブロックの `uiFlag` を上げ、`readTraitWorkshop` では `uiFlag` を見て古いキャッシュも読めるようにする。ブロックの `uiFlag` は 3.0 より前のクラスの `uiFlag` の続きの番号。現在の値: `CvCivilizationInfo`=6、`CvCivicInfo`=19、`CvBuildingInfo`=30、`CvUnitInfo`=17、`CvPromotionInfo`=50、`CvTechInfo`=10、`CvImprovementInfo`=22、`CvEventTriggerInfo`=2、`CvBonusInfo`=3、`CvLeaderHeadInfo`=3（上げたらここも直す）
- Info の数が変わるとキャッシュを消す理由: ユニット・建物・指導者・文明などのキャッシュは「志向の数」などの数だけ配列を読むため、XML を変えていないファイルの古いキャッシュがずれて読まれ、データ破損や強制終了の原因になる
- キャッシュを消すときは、Civ4 が起動していないことを確認してから、cache フォルダ内の `*.dat` だけを消す（フォルダは残す。次回起動時に作り直される。BtS 本体や他の Mod も次回の起動が少し遅くなるだけ）
- 観察（2026-10-31）: cache フォルダにあるのは `catalogCiv4BeyondSword*.dat`（ファイル一覧のキャッシュ）だけで、XML の Info ごとのキャッシュは見当たらなかった。Mod 実行時は XML キャッシュが使われていない可能性が高い。ただし確証はないので、`uiFlag` による形式の区別とキャッシュ削除のルールは守る。2026-12-31 も、何も変えずに起動し直して `xml.log` は `Wrote ... to cache` だけで、`Read ... from cache` は出なかった（`DisableCaching = 0`、`DisableFileCaching = 1`）。キャッシュを読む側は、この環境のゲームでは確かめられない
- exe がどの Info クラスを直接使っているかは `link.exe /dump /imports <BTS>\Civ4BeyondSword.exe` で確認できる（PowerShell から）。`CvCivilizationInfo` は getter 8 個だけで、コンストラクタは使っていない（メンバ追加は安全）。`CvUnitInfo`・`CvBuildingInfo`・`CvCivicInfo`・`CvTraitInfo`・`CvPromotionInfo`・`CvProjectInfo` は 1 つも使っていない（2026-10-31 確認）
