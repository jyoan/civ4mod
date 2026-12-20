# Actions（Python なしで書く、出来事の効果）

使い方（出来事・条件・効果の表と例）は `docs/manual/ja/actions.md`。ここには作りと決まりだけを書く。設計と決定は `docs/trigger-design.md`。


## `TraitInfo/Actions`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-20。V3 のトリガーの段階 A。`Action` の一覧で、それぞれ `When`（出来事）・`If`（条件）・`Do`（効果）・`bHidden` を持つ。
- コードは `CvActions.h` と `CvActions.cpp` にまとめてある。出来事・条件・効果は先頭の表に 1 行ずつ。`tools\check_hooks.py` が同じ表を読むので、1 行に 1 項目の形を崩さない。
- 志向から呼ぶ所: `CvPlayer::callTraitPythonHook` の 1 か所（`CvActionList::doActions`）。50 のフックがすべてここを通る。同じ出来事の Python フックより先に動く。
- 出来事の引数の意味は `g_aActionEvents` の各行。`HOOK_ARGUMENTS`（`CvTraitInterface.py`）と同じ順で、数が違えば check_hooks がエラーにする。**志向のフックを足したら、ここにも 1 行足す**（テキスト `TXT_KEY_ACTION_ON_〜` も）。
- 型の名前は、読み込みでは文字列のまま持ち、すべての Info を読み終えてから番号に変える（`CvTraitInfo::resolveActions`。呼ぶのは `CvXMLLoadUtilitySet.cpp`）。志向より後に読まれる Info も書ける。
- プレイヤーの条件は `ConditionalFreeTrait`（`readConditions`・`resolveConditions`・`isConditionalFreeTraitActive` を共用）、都市の条件は `CityCondition`。`ConditionalFreeTraits` に条件を足せば、Schema の `If` に足すだけでここでも使える。
- `bConquest` などの 7 つのフラグは 3 状態: 1 = そうである、0 = そうでない、タグなし = どちらでも。
- 間違い（存在しない `When`、出来事に合わない条件、効果なし、知らない型など）は、読み込みのときにメッセージボックスと `xml.log` に出し、その Action だけを止める（`showActionError`・`checkAction`）。
- 回数（`iEveryTimes`・`iMaxTimes`・`bOncePerTurn`）は `CvActionRecordList` に持ち、セーブする。志向は `CvPlayer::m_kActionRecords`（`CvPlayer` のブロックの `uiFlag` 3）、ユニットと昇進は `CvUnit::m_kActionRecords`（`CvUnit` のブロックの `uiFlag` 2。アップグレードで引き継ぐ）。必要な Action だけ、最初に条件が成り立ったときに作る。志向の番号と Action の番号で引くので、公開したあとで志向の途中に Action を挟むと、古いセーブの回数がずれる（末尾に足す）。
- `iChance` の乱数は同期乱数で、ほかの条件と回数がすべて成り立ったときだけ引く。
- 同じ Action は、同じプレイヤーについて動いている最中は呼ばない（`isActionRunning`。深さは 16 まで）。
- 減る効果は今ある量まで（`limitActionLoss`）。人口は 1 残る。
- 説明文は `CvGameTextMgr::parseTraitActions`（`CvGameTextMgrTrait.cpp`）と `CvActionList::getHelpText`。テキストは `CIV4GameText_TraitWorkshop_Actions.xml` の `TXT_KEY_ACTION_〜`。ゲーム中の数値はそのゲームの速度に直したもの（`SpeedScale`）、ゲーム開始前は XML の数値のまま。
- `Do/Python` と `If/PyCondition` は `CvPlayer::evalHookPython` からフックと同じ `onTraitHook`・`onUnitHook`（条件は `isTraitHookTrue`・`isUnitHookTrue`）に渡す。タグは `Py` なしの `OnCityFounded`。間違いの場所は `Actions/OnCityFounded`、条件なら `Actions/OnCityFounded/PyCondition` と出る。`PyCondition` はほかの条件のあとに評価する。
- `UnitCondition`・`OpponentCondition`・`PlotCondition` と、ユニット・タイルへの効果は、志向でも使える（出来事にユニットやタイルがあるとき）。死ぬユニット（引数の種類 `ACTION_ARG_DYING_UNIT`・`ACTION_ARG_DYING_ENEMY`・`ACTION_ARG_VICTIM`）への効果は、読み込みのときにエラーにする。
- 新しいユニットの場所: 出来事に都市があればその都市、なければ自分のユニットのタイル、どちらもなければ首都（`isActionUnitsAtUnit`）。
- AI は効果を得るが、狙って行動しない。
- 検証: 志向 `TRAIT_TEST_ACTIONS`・社会制度 `CIVIC_TEST_ACTIONS`（`docs/test-data.md`）。

## `UnitInfo/Actions`・`PromotionInfo/Actions`、`PyOnCreated` などユニットの 11 個のフック

- ファイル: `CIV4UnitInfos.xml`、`CIV4PromotionInfos.xml`
- 2026-12-20。V3 のトリガーの段階 B。出来事は `CvUnitEvents.h` の `UNIT_EVENT_LIST`（ユニットの種類と昇進で共通）: `Created`・`Death`・`CombatWin`・`CombatLoss`・`Withdraw`・`BeginTurn`・`Move`・`ImprovementBuilt`・`Pillage`・`CityCaptured`・`Promoted`。いつ起きるかと名前の表は `docs/manual/ja/actions.md`。
- Info は `CvUnitEvents`（式の文字列と `CvActionList`）を 1 つ持つ（`getEvents()`）。キャッシュは `CvUnitInfo` のブロックの `uiFlag` 9、`CvPromotionInfo` は 33。
- 呼ぶ所は `CvUnit::doUnitEvent(eEvent, kArgs)`。ユニットの種類が先、持っている昇進が後（番号の順）。途中で遅延死になったら残りは動かさない。
- BtS の関数の中の呼び出し: `init` の最後、`kill`、`updateCombat` の最後（勝ち・負け・撤退）、`doTurn` の最後、`move` の最後、`pillage`、`build`、`setXY` の最後（都市の占領）、`setHasPromotion`。
- `OnBeginTurn` は `doTurn` の最後（`setMoves(0)` のあと）に移した。前は `doTurnPromotions` の中（`FreeXP` の前）だったので、移動力を足しても消えた。
- `OnPromoted` は、ユニットを作っている最中（`m_bInSetup`）、アップグレード・贈与・呪文の変換（`s_bReplacingUnit`）、`StackPromotions` の付け外し（`setHasPromotion` の 3 つ目の引数が偽）では起きない。昇進の側は、得たその昇進だけ。
- 戦闘の昇進は、`doCombatPromotions` の前に集めておく（`getEventPromotions`）。
- ユニットの持ち主は蛮族のこともある。蛮族と滅びた文明には、ユニットとタイルへの効果と、ユニットのそばに出る新しいユニットだけが起きる。
- `OnMove` の負担: どの Info も `has(eEvent)` を先に見るので、何も書いていないユニットでは昇進の数だけの確認で終わる。
- 毎回動く `OnBeginTurn`・`OnEndTurn`・`OnMove` は、標準のメッセージを出さない。
- 移動の経路（右クリックの予定表示と AI の経路）: `OnMove` の `bFinishMoves` のうち、確率・回数・ターン・`PyCondition` に頼らないものは、`CvUnit::isMoveStopAt(pPlot)`（`CvUnitEvents.cpp`）が経路の計算に教える。`pathCost` と `pathAdd`（`CvGameCoreUtils.cpp`）が、`movementCost` のあとに 3 行ずつ足した呼び出しで、そのタイルに入ると残りの移動力を 0 にする。実際の移動は変えず、止めるのは今までどおり Action。`CvPlot::movementCost` に入れなかったのは、攻撃の移動力の消費（`CvUnit.cpp` の `changeMoves(...movementCost...)`）にも効いてしまうため。
- 判定は `CvActionList::isMoveStop`（その場の条件を `isActionConditionMet` で評価）。ユニットの種類は `CvUnitEvents::hasMoveStop` の印（`resolveTypes` で作る）、昇進は `CvUnit::m_iMoveStopCount`（`updatePromotionCounts` と `setHasPromotion` で数える。保存しない）で、持たないユニットは経路の計算で何も調べない。
- `iMoves` の増減は経路に入れていない（1 ターンに 1 回などの回数と、場所の条件が絡むため）。
- `bKillUnit` は遅延死（`kill(true)`）。移動や戦闘の途中でユニットを消さないため。
- **ユニットの出来事を足すとき**: `UNIT_EVENT_LIST`、`g_aUnitActionEvents`（`CvActions.cpp`）、`UNIT_HOOK_ARGUMENTS`（`CvHookInterface.py`）に 1 行ずつ、Schema（`CIV4UnitSchema.xml`）に `PyOn〜` の宣言と要素、テキスト `TXT_KEY_ACTION_UNIT_〜`。check_hooks が 3 つの表と Schema を比べる。
- `If`・`Do` の要素を足すときは、Schema を 2 つとも直す（`CIV4CivilizationsSchema.xml` と `CIV4UnitSchema.xml`。内容は同じ）。
- 検証: `UNIT_TEST_EVENTS`・`PROMOTION_TEST_EVENTS`（`docs/test-data-other.md`）、`TRAIT_TEST_EVENTS`・`CIVIC_TEST_EVENTS`（`docs/test-data.md`）。
