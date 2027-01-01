# Actions（Python なしで書く、出来事の効果）

使い方（出来事・条件・効果の表と例）は `docs/manual/ja/actions.md`。ここには作りと決まりだけを書く。設計と決定は `docs/archive/trigger-design.md`。


## `TraitInfo/Actions`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-20。V3 のトリガーの段階 A。`Action` の一覧で、それぞれ `When`（出来事）・`If`（条件）・`Do`（効果）・`bHidden` を持つ。
- コードは `CvActions.h` と `CvActions.cpp` にまとめてある。出来事・条件・効果は先頭の表に 1 行ずつ。`tools\check_hooks.py` が同じ表を読むので、1 行に 1 項目の形を崩さない。
- 志向から呼ぶ所: `CvPlayer::callTraitPythonHook` の 1 か所（`CvActionList::doActions`）。52 のフックがすべてここを通る。同じ出来事の Python フックより先に動く。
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
- AI は効果を得るが、狙って行動しない。Info を選ぶときの価値は `iAIValue`（下の項目）で書ける。
- 検証: 志向 `TRAIT_TEST_ACTIONS`・社会制度 `CIVIC_TEST_ACTIONS`（`docs/test-data.md`）。

## `UnitInfo/Actions`・`PromotionInfo/Actions`、`PyOnCreated` などユニットのフック（11 個。あとで 2 個足して 13 個）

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
- 毎回動く `OnTurnStart`・`OnBeginTurn`・`OnEndTurn`・`OnMove` は、標準のメッセージを出さない。
- 移動の経路（右クリックの予定表示と AI の経路）: `OnMove` の `bFinishMoves` のうち、確率・回数・ターン・`PyCondition` に頼らないものは、`CvUnit::isMoveStopAt(pPlot)`（`CvUnitEvents.cpp`）が経路の計算に教える。`pathCost` と `pathAdd`（`CvGameCoreUtils.cpp`）が、`movementCost` のあとに 3 行ずつ足した呼び出しで、そのタイルに入ると残りの移動力を 0 にする。実際の移動は変えず、止めるのは今までどおり Action。`CvPlot::movementCost` に入れなかったのは、攻撃の移動力の消費（`CvUnit.cpp` の `changeMoves(...movementCost...)`）にも効いてしまうため。
- 判定は `CvActionList::isMoveStop`（その場の条件を `isActionConditionMet` で評価）。ユニットの種類は `CvUnitEvents::hasMoveStop` の印（`resolveTypes` で作る）、昇進は `CvUnit::m_iMoveStopCount`（`updatePromotionCounts` と `setHasPromotion` で数える。保存しない）で、持たないユニットは経路の計算で何も調べない。
- `iCombatLevel`（2026-12-31）: 文明の戦闘レベル（`CvPlayer::changeActionCombatLevel`）。志向の `CombatLevel` が使う。`ACTION_EFFECT_LIST` の最後に置く（古いキャッシュは最後の 1 つがない。`ACTION_STREAM_VERSION` 5）。次に効果を足すときは、この下に足して、キャッシュを読む式も直す。
- `iMoves` の増減は経路に入れていない（1 ターンに 1 回などの回数と、場所の条件が絡むため）。
- `bKillUnit` は遅延死（`kill(true)`）。移動や戦闘の途中でユニットを消さないため。
- 説明文: ユニットの種類は `setBasicUnitHelp`、昇進は `parsePromotionHelp`（ペディアも）から `parseActions`。マップ上のユニットを指したときの説明は `setUnitHelp` から `setUnitHelpActions`（`CvGameTextMgrTags.cpp`）で、ユニットの種類と持っている昇進の Action を出す。`OnCreated` と昇進の `OnPromoted` は、もう終わっているので出さない。1 行だけの表示（`bOneLine`）には出ない。
- **ユニットの出来事を足すとき**: `UNIT_EVENT_LIST`、`g_aUnitActionEvents`（`CvActions.cpp`）、`UNIT_HOOK_ARGUMENTS`（`CvHookInterface.py`）に 1 行ずつ、Schema（`CIV4UnitSchema.xml`）に `PyOn〜` の宣言と要素、テキスト `TXT_KEY_ACTION_UNIT_〜`。check_hooks が 3 つの表と Schema を比べる。
- `If`・`Do` の要素を足すときは、Schema を 2 つとも直す（`CIV4CivilizationsSchema.xml` と `CIV4UnitSchema.xml`。内容は同じ）。
- 検証: `UNIT_TEST_EVENTS`・`PROMOTION_TEST_EVENTS`（`docs/test-data-other.md`）、`TRAIT_TEST_EVENTS`・`CIVIC_TEST_EVENTS`（`docs/test-data.md`）。

## `If/bDefensivePact`（防衛協定による宣戦）

- ファイル: `Actions` を持つ XML（`If`、`bAggressor` の次）
- 2026-12-31。`OnWarDeclared` だけで使える。防衛協定で参戦した宣戦と、それに続く宣戦なら 1（宣戦した側にも、された側にも）。防衛協定による参戦を除くには `<bDefensivePact>0</bDefensivePact>`。
- キャッシュ（`ActionStream`）の版は 4。旗の一覧 `g_aActionFlags` の最後に置く。
- 検証: `TRAIT_TEST_RALLY`（自動テスト `warEffort`）

## `If/iVoyagePercent`（最遠の航海）

- ファイル: `CIV4TraitInfos.xml`（`Actions` の `If`、`bBarbarian` の次）
- 2026-12-24（エンリケ航海王子の「岬の向こう」）。志向の出来事 `OnFarthestVoyage`（`trait-hooks.md` の `PyOnFarthestVoyage`）だけで使える。
- 自分の船が初めて、首都から地図の最大距離のこの %（1〜100）離れた所に届いたときだけ起きる。書かなければ、記録が伸びるたびに起きる。
- 前の記録がこの値より小さく、今回の記録がこの値以上のとき（引数 `ACTION_ARG_VOYAGE`・`ACTION_ARG_OLD_VOYAGE`）。1 回だけなので `iMaxTimes` は要らない。
- 説明文: 出来事の文が「自分の船が初めて、首都から地図の最大距離の 15%（11 タイル）離れた所に届いたとき」になる。タイル数はゲーム中だけ。志向を持つプレイヤーには「今の記録は 7%」か「達成済み」も付く（`TXT_KEY_ACTION_VOYAGE_*`）。
- キャッシュ（`ActionStream`）には書かない（この出来事は志向だけにあり、志向にはキャッシュがない）。
- 検証: `TRAIT_TEST_VOYAGE`

## `If/iTimeZones`（都市のある時間帯の数）

- ファイル: `CIV4TraitInfos.xml`（`Actions` の `If`、`iVoyagePercent` の次）
- 2026-12-24（フェリペ2世の「世界では足りない」）。志向の出来事 `OnTimeZones`（`trait-hooks.md` の `PyOnTimeZones`）だけで使える。
- 自分の都市がある時間帯（`TimeZones`）が、初めてこの数になったときだけ起きる。書かなければ、過去最多になるたびに起きる。
- 前の記録がこの値より小さく、今回の記録がこの値以上のとき（引数 `ACTION_ARG_TIME_ZONES`・`ACTION_ARG_OLD_TIME_ZONES`）。1 回だけなので `iMaxTimes` は要らない。
- 説明文: 「自分の都市がある時間帯が、初めて12になったとき（都市を建てられる陸のない時間帯は、残りのすべてに都市があれば数に入る）」。届いたあとは「達成済み」も付く。今の数は `TimeZones` の行に出る。
- キャッシュ（`ActionStream`）には書かない（`iVoyagePercent` と同じ）。
- 検証: `TRAIT_TEST_TIME_ZONES`

## 功業のための条件（`Description`・`PlotCondition/Bonuses`・`iMinPlots`・`CityCondition/iMinReligions`・`PrereqAndTraits`）と進み具合

- 2026-12-31（ヘラクレスの十二の功業のため）。どの Info の `Actions` でも使える。
- `Action/Description`: その Action の名前のテキストキー（`When` の前に書く）。説明文の行の頭とメッセージの「どの志向によるか」に出る。
- `PlotCondition/Bonuses`: タイルの資源（`BonusType` の一覧）。チームにまだ見えない資源は当てはまらない。
- `PlotCondition/iMinPlots`: 出来事のタイルが条件を満たし、そのうえで、自分の領土に条件を満たすタイルが N か所以上ある。回数（`iEveryTimes`）と違い、同じタイルで建て直しても増えない。
- `CityCondition/iMinReligions`: `docs/tags/trait-cities.md`。
- `PrereqAndTraits`: 並べた志向をすべて持っている。`ConditionalFreeTraits` の条件でもある（`docs/tags/trait-hooks.md`）。
- 説明文: その志向を持つプレイヤーが読むと、回数・タイルの数・持っている志向の数の進み具合（`TXT_KEY_ACTION_PROGRESS`・`TXT_KEY_CONDITION_RECORD_NOW_OF`）が出て、`iMaxTimes` に達した Action は「達成済み」になる。志向の `Actions` だけ。`iEveryTimes` と `iMaxTimes` 1 の組は「N 回目」と書く。
- キャッシュの形式: `ACTION_STREAM_VERSION` 6。`CvTechInfo` 10、`CvUnitInfo` 16、`CvCivicInfo` 19、`CvBuildingInfo` 29、`CvPromotionInfo` 48、`CvImprovementInfo` 22

## `Do/LeaderType`（指導者の交代）

- ファイル: `Actions` を持つすべての XML（`Do` のプレイヤーの効果、`FreeTraits` の次）
- 2026-12-24（五賢帝）。`Target` のプレイヤーの指導者が、この指導者に替わる（`CvPlayer::changeLeader`、`CvLeaderChange.cpp`）。蛮族・小文明と、もうその指導者のプレイヤーには何も起きない。
- 志向: 前の指導者だけが持つ志向は失い、新しい指導者だけが持つ志向を得る（`changeFreeTraitCount` を通るので、`PyOnGained`・`PyOnLost`、1 回だけ適用される効果の足し引き、付けた条件の志向も普通に動く）。両方が持つ志向は付いたまま。文明の志向と、ゲーム中に得た志向は変わらない。
- 名前: 前の指導者の名前のままなら、新しい指導者の名前になる。プレイヤーが自分で入力した名前は残る。
- AI の性格・好きな社会制度: 新しい指導者のもの。「ランダムなキャラクター」で別の指導者の性格なら、性格はそのまま。
- 顔・色: 外交の画面の顔とアイコンは新しい指導者。文明の色と都市の名前は変わらない。
- 相手の AI の態度の記録は残る。
- メッセージ: その文明を知っている全員に `TXT_KEY_MISC_LEADER_CHANGED` とリプレイの記録。Action の標準のメッセージ（`Message` を書かないとき）も本人に出るので、いらなければ `<Message>NONE</Message>`。
- 替わる先の指導者は、文明の `Leaders` に書かなくてよい（書かなければ、ゲームの始まりには選べない。`StartLeader` は `building-civ.md`）。
- Python: `CyPlayer.changeLeader(eLeader)`
- キャッシュ: `ACTION_STREAM_VERSION` 3（`docs/xml-rules.md` のブロックの `uiFlag`）
- 検証: `PROJECT_TEST_SUCCESSION`（`docs/test-data-other.md`）、`LEADER_TEST_SUCCESSION_1`・`_2`（`docs/test-data.md`）

## `BuildingInfo/Actions`・`TechInfo/Actions`・`CivicInfo/Actions`、建造物・技術・社会制度のフック（段階 C1）

- ファイル: `CIV4BuildingInfos.xml`、`CIV4TechInfos.xml`、`CIV4CivicInfos.xml`
- 2026-12-20。V3 のトリガーの段階 C1。出来事は `CvInfoEvents.cpp` の `g_aszBuildingEventTags`・`g_aszTechEventTags`・`g_aszCivicEventTags`（Info の種類ごとの表。Python のフックのタグと同じ）: 建造物 `Built`・`BeginTurn`・`CityAcquired`・`CityLost`、技術 `Discovered`、社会制度 `Adopt`・`Revoke`・`BeginTurn`。既存のタグ `PyOnBuilt`・`PyOnBeginTurn`・`PyOnDiscovered`・`PyOnAdopt`・`PyOnRevoke` は名前も呼ばれる時点も変えていない。新しいフックは `PyOnCityAcquired`・`PyOnCityLost`（建造物）と社会制度の `PyOnBeginTurn`。
- Info は `CvInfoEvents`（式の文字列の配列と `CvActionList`。`CvUnitEvents` の汎用版）を 1 つ持つ（`getEvents()`）。種類（`ActionOwnerTypes` の `ACTION_OWNER_BUILDING`・`ACTION_OWNER_TECH`・`ACTION_OWNER_CIVIC`）は最初の `read` / `resolveTypes` で覚える。キャッシュはブロックの `uiFlag`: `CvBuildingInfo` 20、`CvTechInfo` 4、`CvCivicInfo` 12（それより前のキャッシュの式の文字列は `setPython` で移す）。
- 出来事の表は `CvActions.cpp` の `g_aBuildingActionEvents`・`g_aTechActionEvents`・`g_aCivicActionEvents`。**Info 自身は引数にしない**（Python では `eBuilding`・`eTech`・`eCivic` が `iInfo` から付く）ので、`BuildingClasses`・`Techs`・`Civics` の条件は「この出来事には使えない」になる。Python の引数の名前は `INFO_HOOK_ARGUMENTS`（`CvHookInterface.py`）。check_hooks が両方と `CvInfoEvents.cpp` の表を照合する。
- Python: `CvPlayer::evalHookPython` が、この 3 種類では先頭に種類の名前（`"Building"`）を付けて `onInfoHook` / `isInfoHookTrue`（`CvHookInterface.py`）を呼ぶ。以前の `onBuildingBuilt`・`onTechDiscovered`・`onCivicAdopt` などの関数と、`CvHookErrors.py` の `INFO_HOOKS` の 5 行は無くなった（`allHookExpressions` が `INFO_HOOK_ARGUMENTS` から読む）。
- 呼ぶ所（`doEvent(kPlayer, iInfo, iEvent, kArgs)`。Action が先、フックが後。Action の Python が都市を消したときはフックを呼ばない）:
  - 建造物 `OnBuilt`: `CvCity::popOrder`（生産で完成）。`OnBeginTurn`: `CvCity::doTurn`（陳腐化していない建造物ごと、成長と生産の前）。どちらも `CvCity::doBuildingEvent`。
  - `OnCityAcquired` / `OnCityLost`: `CvPlayer::acquireCity` の、志向の `CITY_ACQUIRED` / `CITY_LOST` のすぐ後（`CvPlayer::doBuildingCityEvents`）。新しい都市に残った建造物（`getNumRealBuilding`。占領で壊された建造物には起こらない。残る確率は建造物の `iConquestProb`）と、古い都市が持っていた建造物（`paiNumRealBuilding`。壊される建造物にも起こる）。都市が壊される前なので、`OnCityLost` の `pCity` は新しい持ち主の都市（壊される都市も渡る）。
  - 技術 `OnDiscovered`: `CvTeam::setHasTech`（`CvPlayer::doTechEvent`。志向の `TECH_ACQUIRED` の前）。
  - 社会制度 `OnAdopt` / `OnRevoke`: `CvPlayer::setCivics`（`CvPlayer::doCivicEvent`）。`OnBeginTurn`: `CvPlayer::doTurn` の `doCivicBeginTurnEvents`（持っている社会制度ごと）。
  - 観察者は動かさない。蛮族は社会制度の `OnBeginTurn` だけ飛ばす。
- 回数: 建造物の `OnBuilt`・`OnBeginTurn` だけ都市ごと（`CvCity::m_kActionRecords`。`CvCity` のブロックの `uiFlag` 2。都市は持ち主が変わると新しい `CvCity` になるので、数え直しになる）。そのほか（`OnCityAcquired`・`OnCityLost`・技術・社会制度）はプレイヤーごと（`CvPlayer::m_kActionRecords`）。`isActionCountedPerCity`・`getActionRecordList`。
- 新しいユニットの場所・`CityCondition`: 出来事に都市があればその都市（`OnCityLost` では新しい持ち主の都市。そのときは持ち主の首都に替わる）、なければ首都。
- 説明文: `parseActions` を `setBuildingHelp`・`setTechHelp`・`parseCivicInfo`（ペディアも）から呼ぶ。テキストは `TXT_KEY_ACTION_BUILDING_〜`・`TXT_KEY_ACTION_TECH_DISCOVERED`・`TXT_KEY_ACTION_CIVIC_〜`・`TXT_KEY_ACTION_IF_MAX_TIMES_CITY`。
- Schema: `Actions` の要素は `tools\actions_schema.xml` に 1 か所だけあり、`tools\make_actions_schema.py` がユニット・建造物・技術・GameInfo・Terrain の各 Schema の `<!-- Actions: begin ... -->` から `<!-- Actions: end -->` の間に書き込む（そのスキーマが同じ名前を自分で定義しているときは、同じなら足さない）。建造物のスキーマは `PrereqBuildingClass` を別の意味で使うので、建造物の Action では `If/PrereqBuildingClass` は使えない（check_hooks がエラーにする）。ユニットのスキーマの `UnitClasses`・`UnitCombats` は、`EnslavementUnitClass` なども入れられる広い定義をそのまま使う。志向のスキーマは自分の要素を持ち、check_hooks が `tools\actions_schema.xml` と同じかを調べる。
- **出来事を足すとき**: `CvInfoEvents.h` の列挙と `CvInfoEvents.cpp` のタグの表、`CvActions.cpp` の表、`INFO_HOOK_ARGUMENTS`、Schema の `PyOn〜` の宣言と要素、`TXT_KEY_ACTION_〜`、そのゲーム中の場所で `doEvent`。種類を足すとき（C2）は `ActionOwnerTypes` の末尾に値、`g_aInfoEventKinds` に 1 行、Info に `CvInfoEvents m_kEvents` と読み書きと `resolveActions`、`CvHookErrors.py` の `allHookExpressions` に 1 行。
- 検証: `BUILDING_TEST_EVENTS`・`TECH_TEST_EVENTS`・`CIVIC_TEST_EVENTS`（`docs/test-data-other.md`・`docs/test-data.md`）。

## `ReligionInfo`・`CorporationInfo`・`ProjectInfo`・`ImprovementInfo` の `Actions` と Python のフック（段階 C2）

- ファイル: `CIV4ReligionInfo.xml`（本体から複製。Mod には C2 まで無かった）、`CIV4CorporationInfo.xml`、`CIV4ProjectInfo.xml`（以上 `GameInfo`）、`CIV4ImprovementInfos.xml`（`Terrain`）
- 2026-12-20。V3 のトリガーの段階 C2。段階 C1 の `CvInfoEvents` に 4 種類を足しただけ（`ActionOwnerTypes` の `ACTION_OWNER_RELIGION`・`CORPORATION`・`PROJECT`・`IMPROVEMENT`、`CvInfoEvents.cpp` の `g_aszReligionEventTags` など 4 つの表と `g_aInfoEventKinds`、`CvActions.cpp` の `g_aReligionActionEvents` など 4 つの表）。
- 出来事（Python のフックのタグ。`pPlayer` と `eReligion` などのあとの名前）:
  - 宗教: `PyOnFounded`（`pCity` = 聖都）、`PyOnSpread`（`pCity`）
  - 企業: `PyOnFounded`（`pCity` = 本社）、`PyOnSpread`（`pCity`）
  - プロジェクト: `PyOnBuilt`（`pCity`）
  - 施設: `PyOnBuilt`（`pUnit`, `pPlot`）、`PyOnPillage`（`pUnit`, `pPlot`, `iPlotOwner`）、`PyOnPillaged`（`pPlot`, `iPillager`）
- 呼ぶ場所（`doEvent` = Action が先、フックが後。志向の同じ出来事のフックのすぐあと）:
  - 宗教 `OnFounded`: `CvPlayer::foundReligion`（`PyOnReligionFounded` の所。`CvPlayer::doReligionEvent`）。`OnSpread`: `CvCity::setHasReligion`（`bAnnounce` のとき。創始のときの聖都にも起きる）
  - 企業 `OnFounded`: `CvGame::makeCorporationFounded`（`CvPlayer::doCorporationEvent`）。`OnSpread`: `CvCity::setHasCorporation`（ゲーム開始前とワールドビルダーでは起こさない）
  - プロジェクト `OnBuilt`: `CvCity::popOrder`（`CvPlayer::doProjectEvent`）
  - 施設 `OnBuilt`: `CvUnit::doImprovementBuiltEvent`（ユニットの `OnImprovementBuilt` のあと）。`OnPillage`・`OnPillaged`: `CvUnit::doImprovementPillageEvents`（`CvUnit::pillage`。ユニットの `OnPillage` の前。持ち主が別のプレイヤーのときだけ `OnPillaged`）。どちらも `CvPlayer::doImprovementEvent`。道だけの作業・略奪は起こさない（`eImprovement` が `NO_IMPROVEMENT`）
- ユニットが Action で消える（`bKillUnit`）ことがあるので、`CvUnit::doImprovementBuiltEvent` と `doImprovementPillageEvents` は「ユニットがまだあるか」を返し、あとのユニットの出来事・`kill(true)` はそのときだけ行う（`CvUnit::build`・`CvUnit::pillage`）。
- 回数はすべてプレイヤーごと。キャッシュは施設だけ（ブロックの `uiFlag` 13。`m_kEvents` を最後に書く）。宗教・企業・プロジェクトにはキャッシュがない。`CvReligionInfo`・`CvCorporationInfo` には `readTraitWorkshop(CvXMLLoadUtility*)` を新しく作り（`CvInfoBlocks.cpp`）、BtS の `read` から 1 行で呼ぶ。
- Python の `.def`（`getPythonHookByTag`・`getNumActions` など 5 つ）は `CyInfoInterface4.cpp`（`CyInfoPythonInterfaceReligion2` など）。`CyInfoInterface2.cpp`・`CyInfoInterface3.cpp` のクラスは名前を付けた変数にして、そこから呼ぶ。
- 説明文: `setReligionHelp`・`setCorporationHelp`・`setProjectHelp`・`setImprovementHelp`（ペディアも）から `parseActions`。テキストは `TXT_KEY_ACTION_RELIGION_〜`・`CORPORATION_〜`・`PROJECT_BUILT`・`IMPROVEMENT_〜`。
- Schema: `PyOnFounded`・`PyOnSpread`・`PyOnBuilt`（GameInfo）、`PyOnBuilt`・`PyOnPillage`・`PyOnPillaged`（Terrain）と、4 つの `Info` の要素の末尾の `Actions`。共通の要素は C1 のとおり `tools\make_actions_schema.py` が書き込み済み。
- 検証: `RELIGION_TEST_EVENTS`・`CORPORATION_TEST_EVENTS`・`PROJECT_TEST_EVENTS`・`IMPROVEMENT_TEST_EVENTS`、創始する検証用技術 `TECH_TEST_FOUNDING`（`docs/test-data-other.md`）。

## `UnitInfo`・`PromotionInfo` の `OnSpreadReligion`・`OnSpreadCorporation`（宗教・企業を広めたユニット）

- ファイル: `CIV4UnitInfos.xml`、`CIV4PromotionInfos.xml`。Python のフックは `PyOnSpreadReligion`（`pCity`、`eReligion`）・`PyOnSpreadCorporation`（`pCity`、`eCorporation`）。
- 2026-12-20。段階 C2 の検証で、宗教・企業の `OnSpread` は広まった都市の持ち主に起きる（広めた側ではない）と分かり、広めた側のために足した（ユーザーの指示）。ユニットの出来事に 2 つを足しただけ（`UNIT_EVENT_LIST` の末尾。キャッシュは出来事の数を書くので、古いキャッシュも読める）。
- 呼ぶ所: `CvUnit::spread`・`CvUnit::spreadCorporation` の、`kill(true)` の前（`CvUnit::doSpreadReligionEvent`・`doSpreadCorporationEvent`、`CvUnitEvents.cpp`）。広める試みが失敗したときは起きない（都市にその宗教（企業）がない）。
- Action が `bKillUnit` でユニットを消すことがあるので、関数は「ユニットがまだあるか」を返し、あるときだけ `kill(true)` する（`doImprovementBuiltEvent` と同じ）。
- 引数の `Religions`・`Corporations`（「宗教」「企業」のリスト）で広めたものを絞れる。`pCity` は広めた先の都市で、持ち主が別の文明のこともある（`CityCondition` はその都市で判定する）。
- 説明文: 自動（`TXT_KEY_ACTION_UNIT_SPREAD_RELIGION`・`_CORPORATION`）。
- 検証: `UNIT_TEST_MISSIONARY`（資金 +81）、`UNIT_TEST_EXECUTIVE`（資金 +82）。

## `Action/iAIValue`（AI がその Info を選ぶときの価値）

- ファイル: `Actions` を持つすべての XML（`Action` の最後の要素）
- 2026-12-23。v3 の「AI を XML で調整する」の段階 2。その Info の `iAIWeight` を足す所で、続けて `iAIValue` の合計を足す（`CvActionList::AI_getValue`）。大きさの単位も `iAIWeight` と同じ（社会制度は都市の数が掛かる）。
- 足す所: 技術（`AI_bestTech`）・ユニット（`AI_unitValue`）・社会制度（`AI_civicValue`）・宗教（`AI_religionValue`）・企業（`AI_corporationValue`）・建造物（`AI_buildingValueThreshold`。人間のオートの都市では `iAIWeight` と同じく足さない）・プロジェクト（`AI_projectValue`）・施設（`AI_bestPlotBuild`。育つ施設では最後の段階の Info）・昇進（`AI_promotionValue`）。
- 志向の `Actions` では使わない（AI は志向を選ばない）。check_hooks がエラーにする。
- 出来事の前にわかる条件を、評価の時点で満たす Action だけを数える（`isActionPossible`）:
  - プレイヤーの条件（`isConditionalFreeTraitActive`。`PyCondition` は評価しない）
  - `CityCondition`: 出来事に都市があれば、作る都市（建造物・プロジェクト・企業。技術などで都市がわからないときは満たすとみなす）。なければ、実際の判定と同じく首都
  - `UnitCondition`: 昇進を得るユニット。`iMinLevel` と `bWounded` は、出来事のときには変わっているので見ない
  - `PlotCondition`: 施設を作るタイル、都市の出来事では都市のタイル。`Improvements` は、作ると置き換わるので見ない
  - `iMaxTimes`: 使い切った Action は 0（建造物の `OnBuilt`・`OnBeginTurn` は都市の記録、昇進はユニットの記録、そのほかはプレイヤーの記録）
- 見ないもの（満たすとみなす）: 出来事の中身の一覧とフラグ、`OpponentCondition`、`iChance`、`iEveryTimes`、`iEveryTurns`、`bOncePerTurn`、`PyCondition`。書く人が、その分小さい値にする。
- 1 回だけの効果（社会制度の `OnAdopt` など）も、採用中と採用前の両方で数える。片方だけにすると、AI が切り替えを繰り返すため。`iMaxTimes` を付ければ、使い切ったあとはどちらでも 0 になる。
- 説明文には出さない。
- キャッシュの形式: `CvTechInfo` `uiFlag=5`、`CvUnitInfo` 10、`CvCivicInfo` 13、`CvBuildingInfo` 21、`CvPromotionInfo` 37、`CvImprovementInfo` 15（`CvActionList::read` の `bAIValues`）
- 検証: `IMPROVEMENT_TEST_EVENTS`（`docs/test-data-other.md`）

## `TraitInfo/bActionProgressScreen`

- ファイル: `CIV4TraitInfos.xml`（`Actions` の前）
- 2027-01-01（ヘラクレスの功業の画面）。持ち主のメイン画面の右上に、ボタン「志向の短い名前 4/12」が出る。押すと目標の一覧の画面が開く（名前・進み具合・報酬の表、指導者の顔、選んだ目標の説明）。
- 目標になるのは、名前（`Action/Description`）があり `bHidden` でない Action。同じ名前の Action は 1 つの目標で、どれか 1 つが `iMaxTimes` に達すれば達成。`iMaxTimes` のない Action は達成にならない。
- `PrereqAndTraits` のある目標は仕上げとして扱い、達成数に数えない。
- 進み具合が出る条件: `iEveryTimes`・`iMinPlots`・`PrereqAndTraits`・`iVoyagePercent`（%）・`iTimeZones`・`UnitCondition/iMinLevel`（いちばん高いレベル）・`CityCondition/iMinReligions`（いちばん宗教の多い都市）。ほかは達成か未達成だけ。
- 報酬の欄は、`Do` で与える志向の名前。志向を与えない目標は、効果の説明文。
- 持てる画面は 1 つ。このタグのある志向を 2 つ持つと、番号の小さい志向の画面になる。
- DLL: `CvActionList::getGoals`。Python: `CyPlayer.getTraitActionGoals(eTrait, bDetails)`、`CvActionProgressScreen.py`、`CvMainInterface.updateActionProgressButton`
- 検証: `TRAIT_TEST_LABORS`。自動テスト `labors`、画面は `screenActionProgress`（`-Cases SCREENS`）
