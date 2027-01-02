# 画面とペディア（Python / DLL）

## 社会制度の画面

- 社会制度の画面（`CvCivicsScreen.py`）: 元は各区分の枠が 5 行分の固定の高さで、6 行目がはみ出していた。`updateLayout()` で一番行数の多い区分に合わせて上の枠を伸ばし、大きいアイコンと説明の枠を下にずらす（5 行以下なら元と同じ座標）。9 行以上の区分は、その区分の一覧だけがスクロールする（2026-12-26。`addScrollPanel`。説明の枠を 170 ピクセル残す。幅に入らない名前は `getShortName` がかっこの中だけにして、まだ長ければ「...」で切る。全体の名前は説明の枠に出る）。`isCivicShown()` で、前提の志向（`PrereqOrTraits`）を持たない社会制度、置換先を採用できる元の社会制度（`ReplacedCivic`）、志向で採用できない（`DisableTraits`）置換先を一覧から外す（今採用中のものは表示）。`bFavoriteCivic` で志向が付く制度の名前は黄色（`CyPlayer.isFavoriteCivicWithTraits`）
- 社会制度の画面の説明の枠（2026-12-13、ハンムラビ法典の `CivicOptionExtraSlots` のため）: 枠が 2 つ以上ある区分では、画面で今選んでいる社会制度（革命の前の選び直しも映す）を全部並べる（`getHelpCivics()`）。大きいアイコンを採用中の数だけ横に並べ（入らなければ小さくする。どれもペディアへ飛ぶ）、説明には社会制度ごとに名前・維持費・効果を順に書く。見出しは区分の名前。枠が 1 つの区分と、採用が 1 つのときは BtS のまま
  - 採用していない社会制度にカーソルを乗せると、その社会制度の説明だけを出し、採用できるなら先頭に「クリックすると N つ目に加わる」（空きがあるとき）か「クリックすると「〜」と入れ替わる」（埋まっているとき。最後の枠）を足す。採用中の社会制度に乗せると、2 つ以上採用していれば先頭に「クリックすると「〜」を外す」を足す（`iHoverCivic`。キー `TXT_KEY_CIVICS_SCREEN_CLICK_ADD`・`_REPLACE`・`_REMOVE`）
- 画面の上の研究の選択ボタン（`CvMainInterface.py` の `updateResearchButtons`）: BtS は 20 個（15 個 + 2 列目に 5 個）まで。前提技術を無視する志向（`IgnoreTechPrereqs`）で研究できる技術が増えるので、2 列を埋める 30 個までにした（2026-12-13。並びは技術の番号順のまま）

## 企業担当相の画面

- `CvCorporationScreen.py`: 元は企業の列が 155 ピクセルから 116 ピクセルおきの固定で、7 つまでしか枠に入らない（8 つ目の東インド会社がはみ出した）。`setCorporationColumns()` で、入らないときだけ 130 ピクセルから始め、右端の余白 55 を残して列の間隔を詰める（7 つ以下なら元と同じ座標）。出す企業は都市画面と同じく、創設済みか、前提の志向（`PrereqOrTraits`）を持つプレイヤーが生きているもの（`CyGame.isCorporationInGame`）だけで、列はその数で詰める。2026-11-29

## 文明のペディア

- `CvPediaCivilization.py`: 固有の施設がある文明だけ、上の枠と歴史の文の間に「固有の施設」の段（高さ 110）を足し、歴史の文の枠をその分だけ下げて縮める。施設がない文明の配置は元のまま。アイコンはクリックで施設のページへ移動する
- 文明の志向（`CivilizationInfo/Traits`）がある文明だけ、固有の施設の段（なければ上の枠）の下に「志向」の段（高さ 130）を足し、歴史の文の枠をその分だけ下げて縮める。左は志向の名前の表（`WIDGET_PEDIA_JUMP_TO_TRAIT`。クリックで志向のページへ、マウスオーバーで効果。志向が `Button` を持てばそのアイコンも出す）、右は志向の説明文（`CyGameTextMgr().parseTraits(iTrait, iCiv, False)` を志向の順に並べたもの。長ければスクロール）。説明文の中の `<link=literal>` のリンクでは移動しなかったので、表にした。志向のアイコンはまだない（入れるときは `TraitInfo` の Schema に `Button` を足す。`CvInfoBase::read` は `Button` を読む）

- 指導者の一覧（`CvPediaMain.placeLeaders`）は、文明の一覧（`placeCivs` の `isPlayable`）と同じく、選べる文明の指導者だけを出す（`isLeaderOfPlayableCiv`。2026-11-29。神聖ローマの諸侯とアメリカの本国の指導者を隠すため）。リンクからはそのページに移れる。

## 志向のペディア

- カテゴリ「志向」（`CIVILOPEDIA_PAGE_TRAIT`、テキスト `TXT_KEY_PEDIA_CATEGORY_TRAIT`）。一覧の位置は最後（ヒントの下）。`listCategories` の位置がそのまま `CivilopediaPageTypes` の値として使われるので、途中に挟めない
- 志向のページ（`CvPediaTrait.py`）: 左に「指導者」「文明」（その志向を持つもの。クリックで移動）、右上に「生産可能」（`PrereqOrTraits` にその志向を書いたユニット・建物・社会制度のボタン）、右下に「特殊能力」（`CyGameTextMgr().parseTraits()` の先頭の名前行を除いたもの）、右端に志向の一覧
- DLL 側: `WIDGET_PEDIA_JUMP_TO_TRAIT`（クリックで Python の `pediaJumpToTrait`、マウスオーバーで志向の効果）、`CyGameTextMgr.parseTraits(iTrait, iCiv, bDawnOfMan)` を追加。列挙型はどちらも末尾に足した（既存の値は変わらない。`NUM_WIDGET_TYPES` は DLL 側だけの定義）
- **画面番号の落とし穴**: `CvScreenEnums.py` では `PEDIA_X = CIVILOPEDIA_PAGE_X + 200` だが、`PEDIA_HISTORY = PEDIA_HINTS + 1` が決め打ち。末尾に足したページ種別に + 200 すると `PEDIA_HISTORY` と同じ値になるので、`PEDIA_TRAIT = PEDIA_HISTORY + 1` にしている（呪文のペディアは `PEDIA_SPELL = PEDIA_TRAIT + 1`）
- 志向の名前は説明文の中で `<link=literal>` のリンクになっている（`parseTraits` の見出し、文明の説明の志向一覧）。ペディアでクリックすると志向のページへ移動する

## Mod に入れている Python

元の Python ファイルをどこからコピーしたか（`Assets\Python\` からの相対パス）。

- BtS(J) のコピーに追記: `Screens\CvMilitaryAdvisor.py`（指揮官の戦術を普及するボタン。`Commander`）・`Screens\CvEspionageAdvisor.py`（志向の条件で使えない任務の行を出さない。2027-01-01）・`Screens\CvCorporationScreen.py`・`Screens\CvPediaMain.py`・`Screens\CvPediaCivilization.py`・`Screens\CvPediaLeader.py`（志向の欄を `CvPediaTextWrap` で折り返す。2026-12-03）・`Screens\CvScreenEnums.py`・`EntryPoints\CvScreensInterface.py`・`Screens\CvVictoryScreen.py`・`Screens\CvMainInterface.py`・`Screens\CvTechChooser.py`・`CvEventManager.py`・`CvGameUtils.py`（`updateColoredPlots` から優先地域の色分け。2026-11-24）・`CvDiplomacy.py`（指導者との会話の選択肢。`ProvokeWar`。2026-12-24。宣戦と参戦の選択肢の正戦の表示 `addWarUserComment`。2026-12-25）
- 無印 Civ4(J) のコピーに追記: `Screens\CvCivicsScreen.py`（BtS(J)・Warlords(J) には無く、無印のものが使われている）
- Warlords(J) のコピーに追記: `Screens\CvFinanceAdvisor.py`（BtS(J) には無い）
- BtS(J) のコピーに Unofficial Patch の修正: `CvAdvisorUtils.py`（`SplitEmpire` の解放の提案も）・`Screens\CvDomesticAdvisor.py`（`iGreatPeopleToCapitalPercent` のターン数も）・`EntryPoints\CvRandomEventInterface.py`
- Warlords(J) のコピーに Unofficial Patch の修正: `CvMapGeneratorUtil.py`
- 無印 Civ4(J) のコピーに Unofficial Patch の修正: `pyHelper\Popup.py`
- 新規: `Screens\CvPediaTrait.py`・`Screens\CvPediaSpell.py`・`Screens\CvPediaTextWrap.py`（ペディアの説明文を先に折り返し、折り返した部分を • の後ろにそろえる。志向・指導者・文明のページが使う）・`EntryPoints\CvSpellInterface.py`・`EntryPoints\CvTraitInterface.py`・`EntryPoints\CvHookInterface.py`・`CvSouthUp.py`（首都が南半球にある間、地図を 180 度回す隠し要素。回すとメッセージを出す。`CvEventManager.py` から呼ぶ。2026-12-31）・`CvCameraTurn.py`（Ctrl＋←／→ でカメラを 45 度ずつ回し、産出のアイコンの位置を合わせる。`CvEventManager.py` から呼ぶ。2027-01-02。`docs/tags/misc.md`）・`CvWasdCamera.py`（オプションがオンの間、W・A・S・D でカメラを動かす。`CvEventManager.py` から呼ぶ。2027-01-01。`docs/tags/misc.md`）・`CvHookErrors.py`（XML の式の評価と、誤りの場所の表示。2026-12-20）・`CvHookUtils.py`・`CvHookGameOptions.py`・`CvHookCalendar.py`・`CvHookTreaty.py`・`CvHookReligion.py`（2026-12-25）（XML の Python の式の共通の関数は `CvHookUtils.py`。ゲームオプション・暦の偉人・優先地域の部分は 2026-12-03 に別ファイルに分け、`CvHookUtils.py` の末尾で `import *` するので、式とポップアップのコールバックの名前は変わらない。新しい共通関数は、分野が合えばそのファイルに、合わなければ `CvHookUtils.py` に足す）
- 新規・検証用（配布には入れない）: `ct.py`（Python コンソール用の短いコマンド。`import ct` のあと `ct.ls()`（プレイヤーとチームの一覧、戦争・宣戦した側・宗主国の印）・`ct.war(t)`（チーム t が自分に宣戦）・`ct.dow(t)`（自分が t に宣戦）・`ct.peace(t)`・`ct.free(t)`（t をかつての宗主国にする）。2026-11-28。コンソールはコピペがきかないため。コンソールを開くには `CivilizationIV.ini` の `CheatCode = chipotle` と Shift + ~）
