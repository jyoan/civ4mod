# Actions（Python なしで書く、出来事の効果）

使い方（出来事・条件・効果の表と例）は `docs/manual/ja/actions.md`。ここには作りと決まりだけを書く。設計と決定は `docs/trigger-design.md`。


## `TraitInfo/Actions`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-20。V3 のトリガーの段階 A。`Action` の一覧で、それぞれ `When`（出来事）・`If`（条件）・`Do`（効果）・`bHidden` を持つ。
- コードは `CvActions.h` と `CvActions.cpp` にまとめてある。出来事・条件・効果は先頭の表に 1 行ずつ。`tools\check_hooks.py` が同じ表を読むので、1 行に 1 項目の形を崩さない。
- 呼ぶ所: `CvPlayer::callTraitPythonHook` の 1 か所（`CvActionList::doActions`）。50 のフックがすべてここを通る。同じ出来事の Python フックより先に動く。
- 出来事の引数の意味は `g_aActionEvents` の各行。`HOOK_ARGUMENTS`（`CvTraitInterface.py`）と同じ順で、数が違えば check_hooks がエラーにする。**志向のフックを足したら、ここにも 1 行足す**（テキスト `TXT_KEY_ACTION_ON_〜` も）。
- 型の名前は、読み込みでは文字列のまま持ち、すべての Info を読み終えてから番号に変える（`CvTraitInfo::resolveActions`。呼ぶのは `CvXMLLoadUtilitySet.cpp`）。志向より後に読まれる Info も書ける。
- プレイヤーの条件は `ConditionalFreeTrait`（`readConditions`・`resolveConditions`・`isConditionalFreeTraitActive` を共用）、都市の条件は `CityCondition`。`ConditionalFreeTraits` に条件を足せば、Schema の `If` に足すだけでここでも使える。
- `bConquest` などの 7 つのフラグは 3 状態: 1 = そうである、0 = そうでない、タグなし = どちらでも。
- 間違い（存在しない `When`、出来事に合わない条件、効果なし、知らない型など）は、読み込みのときにメッセージボックスと `xml.log` に出し、その Action だけを止める（`showActionError`・`checkAction`）。
- 回数（`iEveryTimes`・`iMaxTimes`・`bOncePerTurn`）は `CvPlayer::m_aActionRecords` に持ち、セーブする（`CvPlayer` のブロックの `uiFlag` 3）。必要な Action だけ、最初に条件が成り立ったときに作る。志向の番号と Action の番号で引くので、公開したあとで志向の途中に Action を挟むと、古いセーブの回数がずれる（末尾に足す）。
- `iChance` の乱数は同期乱数で、ほかの条件と回数がすべて成り立ったときだけ引く。
- 同じ Action は、同じプレイヤーについて動いている最中は呼ばない（`isActionRunning`。深さは 16 まで）。
- 減る効果は今ある量まで（`limitActionLoss`）。人口は 1 残る。
- 説明文は `CvGameTextMgr::parseTraitActions`（`CvGameTextMgrTrait.cpp`）と `CvActionList::getHelpText`。テキストは `CIV4GameText_TraitWorkshop_Actions.xml` の `TXT_KEY_ACTION_〜`。ゲーム中の数値はそのゲームの速度に直したもの（`SpeedScale`）、ゲーム開始前は XML の数値のまま。
- `Do/Python` は `CvPlayer::evalTraitPython` からフックと同じ `onTraitHook` に渡す（タグは `Py` なしの `OnCityFounded`。間違いの場所は `Actions/OnCityFounded` と出る）。
- AI は効果を得るが、狙って行動しない。
- 検証: 志向 `TRAIT_TEST_ACTIONS`・社会制度 `CIVIC_TEST_ACTIONS`（`docs/test-data.md`）。
