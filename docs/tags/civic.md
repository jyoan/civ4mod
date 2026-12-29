# 社会制度・専門家・資源・イベント・生産の種類・プロジェクトのタグ

## 社会制度・資源・イベント

### `SpecialistInfo/iHappiness`、`iHealth`

- ファイル: `CIV4SpecialistInfos.xml`
- 専門家 1 人につき、その都市の幸福・衛生（負なら不満・不衛生）。
- 働かせている専門家と、無償の専門家（定住した偉人、建物の無償の専門家）の両方を数える（`CvCity::getSpecialistGoodHappiness` などで、聞かれたときに数えるのでセーブする値はない）。
- 都市の幸福・不満・衛生・不衛生の内訳に「専門家により」の行、専門家の説明とペディアに行を出す。
- `CIV4SpecialistInfos.xml` は BtS からコピーした

### `SpecialistInfo/YieldModifiers`、`iMaintenanceModifier`、`iEspionageDefense`、`bNoUnhappiness`、`iGreatPeopleRateModifier`、`iDefense`、`iBombardDefense`

- ファイル: `CIV4SpecialistInfos.xml`
- 2026-11-24。定住した偉人を「都市に駐留する人物」として使うためのタグ（諸子百家）。
- 専門家 1 人につき、その都市に建物の同名のタグと同じ効果（産出 %・維持費 %・諜報への防御 %・不満なし・偉人ポイント %・都市防御 %・砲撃への耐性 %）。
- 働かせている専門家と無償の専門家（定住した偉人など）の両方。
- 都市に加わる・抜けるときに `CvCity::processSpecialist` → `processSpecialistCityEffects` が建物と同じ都市の値（`changeYieldRateModifier` など）に足し引きするので、セーブの形は変わらない。
- `iGreatPeopleRateModifier` はほかの補正と足し合わせる（-100 でも、ほかに +50 があれば -50%）。合計が -100% 未満なら 0。
- 説明文は建物と同じキー（`TXT_KEY_BUILDING_MAINT_MOD` など）を専門家の説明（`CvGameTextMgr::parseSpecialistCityEffectsHelp`）に出す。
- Python: `CvSpecialistInfo.getYieldModifier(i)`・`getMaintenanceModifier()`・`getEspionageDefense()`・`isNoUnhappiness()`・`getGreatPeopleRateModifier()`・`getDefense()`・`getBombardDefense()`

### `SpecialistInfo/FeatureHappinessChanges`、`ExtraSpecialistCommerces`、`bNoAnarchyDisorder`

- ファイル: `CIV4SpecialistInfos.xml`
- 2026-11-24。
- `FeatureHappinessChanges`: 社会制度と同じ書式（`FeatureType` + `iHappinessChange`）。専門家 1 人につき、都市圏にあるその地形の特徴 1 つごとに幸福（`CvCity::updateFeatureHappiness`。地形の特徴の幸福の内訳に入る）。
- 地形の特徴は専門家より後に読み込まれるので、`CvSpecialistInfo::readPass3()`（地形の特徴の読み込みの直後）で番号に変える。
- `ExtraSpecialistCommerces`: `<iCommerce>` を 3 つ。この都市の専門家（働かせている・無償の両方、自分を含む）1 人につき商業（`CvCity::getSpecialistTypeExtraCommerce`。都市の商業の内訳では専門家の行に入る）。
- `bNoAnarchyDisorder`: 持ち主が無政府状態でも、その都市は止まらない（食料・生産・商業・偉人ポイント。`CvCity::isDisorder`）。占領による停止はそのまま。
- どれも都市の専門家からその場で数える（セーブする値はない）。
- 説明文: `TXT_KEY_CIVIC_FEATURE_HAPPINESS`（社会制度と同じ）、`TXT_KEY_SPECIALIST_PER_SPECIALIST_IN_CITY`、`TXT_KEY_SPECIALIST_NO_ANARCHY_DISORDER`。
- Python: `CvSpecialistInfo.getFeatureHappinessChange(i)`・`getExtraSpecialistCommerce(i)`・`isNoAnarchyDisorder()`、`CyCity.isNoAnarchyDisorder()`

### `SpecialistInfo/CommerceModifiers`、`FreeSpecialistCounts`

- ファイル: `CIV4SpecialistInfos.xml`
- 2026-11-24。建物の同名のタグと同じ書式・効果（商業 %、無償の専門家）を、専門家 1 人につきその都市に。
- `CommerceModifiers` は `CvCity::changeCommerceRateModifier` に足す。都市の商業の内訳に「専門家により」の行（`TXT_KEY_MISC_HELP_YIELD_SPECIALIST_MODIFIER`）。
- `FreeSpecialistCounts` は `CvCity::changeFreeSpecialistCount` に足す（建物の無償の専門家と同じ）。偉人ではないので、ユニットに戻せず、要人の殺害・誘拐の対象にもならない（`CvCity::getAddedFreeSpecialistCount` が建物と同じく差し引く）。
- 自分自身は指定できない。後に読み込まれる専門家も指定できるよう `CvSpecialistInfo::readPass3()` で番号に変える。
- 説明文は建物と同じ（`setCommerceChangeHelp` の %、`TXT_KEY_BUILDING_FREE_SPECIALIST`）。
- Python: `CvSpecialistInfo.getCommerceModifier(i)`・`getFreeSpecialistCount(i)`

### `SpecialistInfo/bExclusiveSettle`

- ファイル: `CIV4SpecialistInfos.xml`
- 2026-11-24。
- このフラグを持つ専門家は、1 つの都市に 1 人までしか定住できない（同じ種類でも別の種類でも、フラグを持つ専門家がいる都市には加われない。`CvUnit::canJoin`）。
- 0 にすれば重ねて定住できる（XML で切り替える）。
- 説明文 `TXT_KEY_SPECIALIST_EXCLUSIVE_SETTLE`。
- Python: `CvSpecialistInfo.isExclusiveSettle()`

### `SpecialistInfo/iDomesticGreatGeneralRateModifier`

- ファイル: `CIV4SpecialistInfos.xml`
- 2026-11-24。万里の長城（建物の同名タグ: 自国の領土）の 1 都市圏版。
- 専門家 1 人につき、その都市の都市圏のタイルでの戦闘で得る大将軍ポイント +%（`CvPlayer::getCityRadiusGreatGeneralRateModifier`、`CvUnit::changeExperience`）。
- 判定するのは戦闘したユニットのいるタイル。領土かどうかは問わない。複数の都市圏に入るタイルでは足し合わせる。
- 説明文 `TXT_KEY_SPECIALIST_CITY_GREAT_GENERAL_MOD`。Python: `CvSpecialistInfo.getDomesticGreatGeneralRateModifier()`

### `CivicInfo/ReplacedCivic`

- ファイル: `CIV4CivicInfos.xml`
- 固有の社会制度の置換。
- `PrereqOrTraits` と組み合わせて、志向を持つプレイヤーには元の社会制度の代わりに出す。
- 書けるのは同じ区分で、ファイル内で先に書かれた社会制度だけ。
- **置換先を採用できるときだけ**元が消える（`CvPlayer::isCivicReplaced`）ので、置換先の技術がまだなら元を採用できる。
- 元を採用中に置換先が採用できるようになると、次のターンに無政府状態なしで切り替わる（`verifyCivics`）。
- 初期の社会制度は、技術のいらない置換先があればそれから始まる（`getInitialCivic`。置換先が志向の `DisableTraits` で採用できないときは元から。2026-12-10）。
- 建物の前提（`PrereqAndCivics`・`PrereqOrCivics`）、志向の条件、イベント、投票の前提では、置換先を元として数える（`isCivicOrReplacing`）。
- 効果は引き継がないので、置換先に複製して書く。
- AI の好みの社会制度と、国連で強制される社会制度は元のまま。
- 技術ツリー・技術の説明は `canDoCivicByTraits`、社会制度の画面は `CvCivicsScreen.isCivicShown` で絞る。
- 置換先が志向の `DisableTraits` で採用できないときは、どの画面でも置換先を出さず、元を出す（2026-12-10、ユーザーの指摘。それまでは、社会制度の画面に両方が出て、技術ツリー・技術の説明にはどちらも出なかった）。
- 技術ツリーは永続画面なので、志向の組み合わせが変わると開いたときに作り直す（`CvTechChooser.getTraitKey`）。
- これは固有ユニット・固有建造物・固有の施設のアイコンにも効く。
- 説明文は `TXT_KEY_TRAIT_UNIQUE_CIVIC`・`TXT_KEY_TRAIT_UNIQUE_CIVIC_REPLACES`・`TXT_KEY_CIVIC_REPLACES`

### `BonusInfo/PrereqOrTraits`

- ファイル: `CIV4BonusInfos.xml`
- 固有資源（FFH2 のラヌーンの真珠に近い）。
- FFH2 は研究できない技術を `TechReveal` にする XML だけの作りだが、開始時代より前の技術は全員に与えられる（`CvGame::initFreeState`）ので、公開の判定に志向を足した（`CvPlot::getBonusType`）。
- その志向を持つプレイヤーのいないチームには、資源が見えず、産出もなく、資源としても得られない。
- **取引はできる**ので、持つ文明の輸出品になる。
- **地図に置くのは、ゲームに登場する文明・指導者の志向の資源だけ**（`CvGame::isTraitBonusInGame`。`addBonuses` で判定するので再生成にも効く。ランダムのスロットがあれば置く）。
- ゲームが始まった時点（`CvGame::setFinalInitialized`）で、志向を持つプレイヤーが生きていない資源は地図から取り除く（`removeUnusedTraitBonuses`。ランダムのスロットで置かれ、別の文明に決まった場合。シナリオの地図を除く）。
- あとから志向を持つプレイヤーが現れたとき（帝国の分裂、`FreeTraits`）は、地図にまだなければターンの終わりに置く（`updateTraitBonuses`。シナリオの地図を除く）。
- 他の資源の枠を奪わないよう `iPlacementOrder` を BtS の最大の 6 より大きくする。
- マップスクリプトが `addBonuses` を丸ごと置き換える場合はこの判定を通らない。
- 説明文は `TXT_KEY_TRAIT_UNIQUE_BONUS`

### `BonusInfo/bModifierPerBonus`、`YieldModifiers`、`CommerceModifiers`、`iGreatPeopleRateModifier`、`iMaintenanceModifier`、`FreePromotion`、`iHealChange`、`iHealChangeEnemy`、`iDiscoverRandModifier`

- ファイル: `CIV4BonusInfos.xml`
- FFH2 のマナ資源の効果（FFH2 と同じ名前。FFH2 の `iResearchModifier` は建物と同じ名前の `YieldModifiers` / `CommerceModifiers` に一般化した。FFH2 の `iBadAttitude`（AI の態度）・`DamageType`（属性ダメージ）・`iMutateChance`（変異）は入れていない）。
- **都市の効果**（その資源を持つ都市ごと。`CvCity::processBonus`）: `YieldModifiers` / `CommerceModifiers`（都市の産出・商業 %）、`iGreatPeopleRateModifier`（都市の偉人ポイント %）、`iMaintenanceModifier`（都市の維持費 %）。
- 都市画面の内訳: 産出は建物の `BonusYieldModifiers` と同じ資源の補正（`changeBonusYieldRateModifier`）に足すので「資源により」の行に出る。
- 商業と偉人ポイントは都市の補正の合計に足し、内訳に「資源により」の行を足した（`CvCity::getBonusCommerceRateModifier`・`getBonusGreatPeopleRateModifier`、`TXT_KEY_MISC_HELP_YIELD_BONUS`・`TXT_KEY_MISC_HELP_GREATPEOPLE_BONUS`）。
- 維持費は維持費のマウスオーバーの合計の % に入る。
- `FreePromotion`: その資源を持つ都市で作ったユニットが昇進を得る（建物の `FreePromotion` と同じ。`processBonusPresence`。持つ数によらず 1 回）。
- **プレイヤーの効果**（FFH2 と同じく首都が持つ資源で判定。`CvPlayer::getCapitalBonusEffect`。首都がなければ 0）: `iHealChange`（自国の領土でのユニットの回復 % / ターン。`CvUnit::healRate`）、`iHealChangeEnemy`（自国の領土にいる敵のユニットの回復。マイナスで遅くする）、`iDiscoverRandModifier`（施設で資源が見つかる確率 %。+100 で確率 2 倍。`CvPlot::doImprovement`）。
- `bModifierPerBonus`（**累積**）: その資源の効果を、都市が使える数（交易網の中の数。輸入・企業が生む分も含む。`getNumBonuses`）の回数だけ数える。
- 対象は幸福・衛生と上の都市・プレイヤーの効果、建物の `BonusHappinessChanges` / `BonusHealthChanges` / `BonusYieldModifiers`・電力（`FreePromotion` は 1 回のまま）。
- 数の増減・建物による無効化（`NoBonus`）・企業の資源の更新のたびに、数えた回数の差だけ足し引きする（`CvCity::getBonusEffectCount`）。
- 建物の `BonusCommerceChanges` など、この Mod の建物の成長のタグは累積しない。
- 都市の値はセーブに入るので、既存のセーブで資源に `bModifierPerBonus` を付けると数がずれる（新しいゲームで確かめる）。
- 説明文は資源の説明（ペディアとマウスオーバー）に `TXT_KEY_BONUS_CITY_MODIFIERS` などで出す（`CvGameTextMgr::buildBonusEffectsString`）。
- キャッシュの形式: `CvBonusInfo` `uiFlag=2`。
- Python は `CvBonusInfo` の同名の関数、`CyPlayer.getBonusHealChange()`・`getBonusHealChangeEnemy()`・`getBonusDiscoverRandModifier()`

### `BonusInfo/Wander`（`iTurns`・`iRange`・`SettleBonus`・`bStopTerritory`・`bStopUnit`・`bStopImprovement`）

- ファイル: `CIV4BonusInfos.xml`
- 移動する資源（2026-11-28。モンゴルの名馬）。
- 子のタグを `<Wander>` のノードにまとめて書く。
- 毎ターンの終わり（`CvGame::doWanderingBonuses`。`updateTraitBonuses` の後）に、まず止まる条件を見て、満たしていなければ移動する。
- 移動するのはゲームのターン数が `iTurns` で割り切れるターン（セーブに何も足さない。資源はすべて同じターンに動く）。
- 移動先: 同じ地域の `iRange` タイル以内（`plotDistance`）で `CvPlot::canHaveBonus` が通るタイルから、同期した乱数で 1 つ選ぶ。
  - 地形・平地・丘陵・緯度・`iMinAreaSize` は配置と同じ判定。候補がなければ動かない。陸か海かのフラグはない（同じ地域で決まる）。
- 移動した直後にも止まる条件を見る。
- 止まる条件（どれかを満たせば止まる）:
  - `bStopTerritory`: その資源が見える文明の文化圏の中にある
  - `bStopUnit`: その資源が見える文明のユニットが同じタイルにいる（ターンの終わりに。通り抜けは数えない）
  - `bStopImprovement`: その資源を有効にする施設（`isImprovementBonusTrade`）がタイルにある
- 「見える」は `CvPlot::getBonusType(チーム)`（`PrereqOrTraits` の志向と `TechReveal`。志向の `Reveal/Bonuses` も効く）。
- 止まった資源は `SettleBonus` に変わり、それまでその資源が見えていたプレイヤーにメッセージ（`TXT_KEY_MISC_WANDERING_BONUS_SETTLED`）。
  - 変わった先は普通の資源なので、文化圏の外で変わればほかの文明も国境で覆って取れる。
  - `SettleBonus` が `NONE` なら変わらず、条件を満たしている間だけ動かない。
- `SettleBonus` を持つ資源は使い切りで、`updateTraitBonuses` で置き直さない（ゲームの途中で志向を持つプレイヤーが現れても置かれない）。
- `SettleBonus` は `FindInInfoClass` で読むので、ファイルの中でこの資源より前にある資源を書く。
- 資源の説明（ペディアとマウスオーバー）に `TXT_KEY_BONUS_WANDER`・`TXT_KEY_BONUS_WANDER_SETTLE`（`NONE` なら `TXT_KEY_BONUS_WANDER_STOP`）と条件の行。
- AI のコードはない（国境が広がれば止まる）。
- キャッシュの形式: `CvBonusInfo` `uiFlag=3`。
- Python は `CvBonusInfo` の `Wander` を頭に付けた関数（`getWanderTurns()`・`getWanderRange()`・`getWanderSettleBonus()`・`isWanderStop...()`）

### `CivicInfo/FreeTraits`（`BuildingInfo`・`TechInfo` にも同名タグ）

- ファイル: `CIV4CivicInfos.xml`、`CIV4BuildingInfos.xml`、`CIV4TechInfos.xml`
- `<TraitType>` を何個でも書ける（`PrereqOrTraits` と同じ書式）。
- その志向を、社会制度は採用している間、建物は陳腐化していないものをどこかの都市に持つ間（建物 1 つにつき 1 回分）、技術はチームが持つ間、持つ。
- 志向の付け外しの仕組み（`misc.md`）で `CvPlayer::changeFreeTraitCount` を呼ぶ: 社会制度は `CvPlayer::processCivics`、建物は `CvCity::processBuilding`（陳腐化したとき・都市が奪われたときも外れる）、技術は `CvTeam::processTech`（チームの全プレイヤー。BtS の技術の労働者速度などと同じ）。
- 志向の効果はすべて使える（例: 不思議の `FreeTraits` に陳腐化を無視する志向を書けば、その不思議がある間だけ城が陳腐化しない）。
- 建物が与えた志向で別の建物が陳腐化しなくなり、その建物がまた志向を与える、という連鎖も処理する（`updateTraitDependents` が変化がなくなるまで繰り返す）。
- 説明文は `TXT_KEY_FREE_TRAITS`（「次の志向を得る: 金融志向」。志向名はリンク）で、3 つで共通（`CvGameTextMgr::buildFreeTraitsString`）。
- 技術は志向より先に読み込まれるので、種類を文字列のまま持ち（キャッシュにも文字列で書く）、志向の読み込み直後に `CvTechInfo::readPass3()` で番号に変える。
- 技術の XML と Schema（`CIV4TechInfos.xml` / `CIV4TechnologiesSchema.xml`）はこのために Mod に追加した。
- キャッシュの形式: `CvCivicInfo` `uiFlag=5`、`CvBuildingInfo` `uiFlag=9`、`CvTechInfo` `uiFlag=1`。
- 既存のセーブに、すでに持っている社会制度・建物・技術へ `FreeTraits` を足しても反映されない（得たときに数えるため）。
- ゲーム中に表示する「今の志向」（国旗の説明 `CvDLLWidgetData::parseFlagHelp`、勝利条件の画面の設定 `CvVictoryScreen.py`、他の指導者の説明 `parsePlayerTraits`）は、得た志向も含む（`CvGameTextMgr::parsePlayerLeaderTraits`、Python は `CyGameTextMgr().parsePlayerLeaderTraits(iPlayer, bDawnOfMan)`。exe に公開している `parseLeaderTraits` は変えていない）。
- 文明の夜明けの画面とペディアは指導者・文明の志向のまま

### `EventTriggerInfo/PrereqOrTraits`

- ファイル: `CIV4EventTriggerInfos.xml`
- どれか 1 つの志向を持つプレイヤーにだけ起きるイベント（`CvPlayer::getEventTriggerWeight`）。
- 新しいトリガーとイベントを足す方式で、既存のイベントの置き換えはない。
- 説明文には出ない。
- キャッシュの形式: `CvEventTriggerInfo` `uiFlag=1`。
- Python は `CvEventTriggerInfo.getNumPrereqOrTraits()` / `getPrereqOrTraits(i)`

### `EventTriggerInfo/bNoIgnore`、連続イベントの関数 `canDoUnchosen`

- ファイル: `CIV4EventTriggerInfos.xml`
- 2026-12-12。ハールーン・アッ＝ラシードの物語のイベント（連続イベント）のため。
- `bNoIgnore` 1 のトリガーには、志向の `Events/bIgnore` の選択肢（無視する・夢にする）が画面に出ず、AI も無視しない。志向の `Events/bAvoidBad` でも外されない（`CvDLLButtonPopup::launchEventPopup`・`CvPlayer::trigger`・`ignoreEvent`・`isBadEventTriggered`）。
- 連続イベントが途中で止まらないようにするもの。
- `bNoIgnore` のトリガーで選んだ選択肢と、それが `EventTimes` で予約したつなぎ（同じトリガーのデータで記録される）は、選んだ記録がずっと残る（`CvPlayer::checkExpireEvent`・`isChainEventTriggered`）。BtS では、クエストでない選択肢の記録は 2 ターンを過ぎると消え、その後の `PrereqEvents` や `getEventOccured` では見えなくなる（2026-12-12 の確認で、2 段目が来なかった原因）。
- 説明文には出ない。Python には出していない（`CyInfoInterface3.cpp` がコンパイラの上限のため）。
- キャッシュの形式: `CvEventTriggerInfo` `uiFlag=2`。
- 連続イベントの作り方（BtS のタグ。検証用の `EVENTTRIGGER_TEST_CHAIN_1`〜`3`）:
  - 2 段目からのトリガーは `PrereqEvents`（書いた選択肢を全部選んでいると起きる。AND）と `iWeight` -1（条件がそろったターンにすぐ起きる。発生率の判定と最初の 20 ターンの待ちを通らない）。
  - 前の段のどの選択肢にも、効果のない「つなぎ」の選択肢（検証用は `EVENT_TEST_CHAIN_PART_1_DONE`）を `EventTimes` で付ける。N ターン後（ゲームの速度で伸びる）に画面なしで適用され、選んだ記録になる。`EventTimes` だけで予約される（`AdditionalEvents` は要らない）。
  - つなぎが適用されるのは `CvPlayer::doEvents` のトリガーの判定の後なので、次の段の画面はさらに 1 ターン後に出る。
- `canDoUnchosen`（`EntryPoints\CvRandomEventInterface.py`。選択肢の `PythonCanDo` に書く）: 同じ物をほかの段で選んでいたら選べない（画面では灰色で残る）。同じ物は、選択肢の種類の名前から末尾の番号を除いたもの（`EVENT_X_WISH_GOLD_1`・`_2`・`_3` は 3 段にある 1 つの願い）。
- イベントの Python（`PythonCallback`・`PythonCanDo` など）は関数の名前しか書けず、`CvRandomEventInterface.py` の中からしか引けない。文明ごとのイベントの関数は、このファイルの目印（`# Entries of the civ-design branch go below this line`）の下に、`CvHookUtils.py` の共通関数を呼ぶ短い関数として書く。

### `TechInfo/PyOnDiscovered`、`CivicInfo/PyOnAdopt`・`PyOnRevoke`、`UnitInfo/PyOnCreated`・`PyOnDeath`

- ファイル: `CIV4TechInfos.xml`、`CIV4CivicInfos.xml`、`CIV4UnitInfos.xml`
- Python フック。
- `PyOnDiscovered`: チームが技術を得たとき（研究・交換・小屋など）、チームの各プレイヤーに 1 回（`CvTeam::setHasTech` の最後。技術の効果の後）。
- 名前は `pPlayer`・`eTech`・`bFirst`（そのチームが最初に持った: BtS の `bFirst` かつ持つチームが 1 つだけ。交換では 0）。
- ゲーム開始時の技術では呼ばない。
- `PyOnAdopt` / `PyOnRevoke`: 社会制度を採用した / やめたとき（`CvPlayer::setCivics`。やめる方が先）。
- `PyOnBeginTurn`（2026-12-20）: 採用している間、持ち主のターンごと（`CvPlayer::doTurn` の `doCivicBeginTurnEvents`）。
- 名前は `pPlayer`・`eCivic`。
- 技術・社会制度・建造物のフックは 2026-12-20 から `Actions` と同じ出来事（`CvInfoEvents.h`）。旧 getter `getPyOnDiscovered`・`getPyOnAdopt`・`getPyOnRevoke` は無い（`getPythonHookByTag`）。
- ゲーム開始時の社会制度では呼ばない。
- `PyOnCreated` / `PyOnDeath`（2026-12-20 にユニットのフックは 11 個になり、昇進と共通になった。`docs/tags/actions.md`）: その種類のユニットが生まれた（`CvUnit::init` の最後。生産・Python・偉人など）/ 死んだ（`CvUnit::kill`。倒された・解散など。遅延の死では最初の 1 回だけ、まだタイルにいる）とき。
- 名前は `pUnit`・`pPlayer`（持ち主）、`PyOnDeath` は `iKiller`（倒したプレイヤー、なければ -1）も。
- アップグレード・贈与・呪文の `ConvertUnit`（`initUnit` して `convert` する。同じユニットが続くとみなす）では、新しいユニットの `PyOnCreated` も古いユニットの `PyOnDeath` も呼ばない（`CvUnit.cpp` の `s_bReplacingUnit`）。
- 滅びたプレイヤーのユニットでは `PyOnDeath` を呼ばない。
- 式は `EntryPoints\CvHookInterface.py` が `eval` する（ファイルの先頭に、フックごとの呼ばれる時点・使える名前・サンプル・決まりをまとめてある）。
- 共通の関数は `CvHookUtils.py`（`gainGold`・`createUnits`・`addPromotion`・`healUnit`・`addCulture`・`isOnFeature` など。志向・呪文の Python からも使える）。
- ワールドビルダーでは呼ばない。
- キャッシュには文字列で書く。
- 説明文にはフックの効果を出さないので、`Help` に書く

### `ProcessInfo/PrereqOrTraits`

- ファイル: `CIV4ProcessInfo.xml`
- 生産の種類（富・研究など）の固有。
- `<TraitType>` を何個でも書け、どれかの志向を持つプレイヤーだけが都市で選べる（`CvPlayer::canMaintain`。省略で誰でも）。
- 生産の種類は志向より後に読み込まれるので `read` で番号に変える。
- 技術の説明の「生産可能」と技術ツリーのアイコンには、選べないプレイヤーのゲーム中は出さない（2026-12-24。`CvPlayer::isProcessTraitAllowed`、`CvTechChooser.py`）。メインメニューのシヴィロペディアには出る。
- `CIV4ProcessInfo.xml` は Warlords(J) のものを Mod に入れた（BtS(J) には無い）。
- あわせて `TechPrereq` を `NONE` にすると技術なしで選べるようにした（BtS では `NONE` を考えていない）。
- BtS には諜報ポイントの生産が無いので、`ProductionToCommerceModifiers` の 4 つ目（諜報）に値を書いた生産を足せば、ハンマーを諜報ポイントに変えられる（検証用 `PROCESS_TEST_ESPIONAGE`）。
- 志向の説明文に `TXT_KEY_TRAIT_UNIQUE_PROCESSES` と `TXT_KEY_TRAIT_PROCESS_CONVERTS`（「固有の生産: 諜報（検証用）（[生産]の100%を[諜報]に変換）」）。2026-12-10 から、メインメニューのシヴィロペディアや文明選択の画面にも出る（`docs/xml-rules.md`）

### `ProcessInfo/ProductionTransfer`

- ファイル: `CIV4ProcessInfo.xml`
- 2026-12-24。ドイツの志向の見直しから。「富」「研究」のように都市で選ぶ生産で、ハンマーを**自分のほかの都市へ送る**。コードは `CvProductionTransfer.cpp`。
- `iPercent`: 送る都市の生産力（すべての補正の後の `getYieldRate(YIELD_PRODUCTION)`）のうち、届く %。
- `TechPercents`: `<TechPercent>`（`TechType` と `iPercent`）を何個でも書ける。チームがその技術を持つと、`iPercent` の代わりにその % になる（足し算ではなく、持っている技術の中でいちばん高い値。`CvPlayer::getProductionTransferPercent`）。生産は 1 つのままなので、技術を得たターンに、続けている都市の生産も送り先も変わらずに % だけが上がる。生産を選べるようになる技術は、いつもの `TechPrereq` に書く。`iPercent` を書かずに `TechPercents` だけにすると、どれかの技術を得るまで選べない。
- `bTradeNetwork`: 1 なら、同じ交易網でつながった都市だけへ送れる。
- 受け取る都市では、届いたハンマーを**生産の補正の後に足す**（開拓者の食料と同じ位置。`CvCity::getProductionDifference` の `getReceivedProduction`）。送る側と受け取る側の % が二重に掛からない。残りのターン数と生産のバーにも入る。
- 受け取れるのは、同じ持ち主の都市で、富・研究などの生産（送る生産も）をしていない都市。受け取る都市が何も作っていないときや無政府状態・反乱のときは、届いた分は失われる。送る都市が反乱・無政府状態なら送らない。
- 送り先は都市の ID（`CvCity::m_iProductionTarget`）。セーブに保存（`CvCity` のブロックの `uiFlag=4`）。生産をやめても覚えていて、また選ぶと同じ都市へ送る。
- **送り先の選び方**
  - 都市の画面か、生産を選ぶポップアップでこの生産を選ぶと、送り先を選ぶポップアップが出る（候補が 2 つ以上のとき。`CvPlayer::launchProductionTargetPopup`、`BUTTONPOPUP_PYTHON`。Python は呼ばない）。都市ごとに、作っている物と残りのターン数、いま受け取っている量を並べる。もう一度この生産をクリックすれば、送り先を選び直せる。
  - 選択は `ModNetMessage`（`MOD_NET_MESSAGE_PRODUCTION_TARGET` = -20261224。DLL が処理する）で全員のコンピューターに送る。
  - 選ばないとき、送り先が受け取れなくなったとき（富を作り始めた・失った・交易網が切れた）は、いちばん向いた都市へ自動で送り、ターンの初めに変わったときは本人にメッセージを出す（`CvCity::updateProductionTarget`）。
  - AI と生産の自動化は、毎ターンの初めに選び直す。
  - 向いた都市の順（`CvCity::getProductionTargetValue`）: 世界遺産・プロジェクト > 国家遺産、戦争中の軍事ユニット > 建造物 > そのほかのユニット > 何も作っていない。自力でも 2 ターン以内に終わる都市は後回し。同じなら、残りの多い都市。
- 受け取れる都市が 1 つもなければ、この生産は選べず、続けている途中なら終わる（`canMaintain`）。
- AI: `AI_processValue` に `iPercent` × 送り先の価値 / 100 を足す（富・研究の 100% が 100）。50% なら、世界遺産を作っている都市があるときに富より上になる。
- 表示: 生産の説明（「[生産]の50%を、選んだ自分の都市へ送る」「鉄道の獲得後は100%」と、いまの送り先）、`TechPercents` の技術の説明（「ルール工業地帯: 送る[生産]が100%になる」）、都市の一覧の生産の名前（「ルール工業地帯（ベルリンへ）」）、受け取る都市の生産の内訳（「ハンブルクから+12」）、固有の生産を持つ志向の説明文（「（[生産]をほかの都市へ送る: 鋼鉄で50%, 鉄道で100%）」）。
- Python: `CyCity.getProductionTargetID()`・`getReceivedProduction()`、`CyPlayer.getProductionTransferPercent(iProcess)`（いまの %）、`CvProcessInfo.getProductionTransferPercent()`・`getProductionTransferTechPercent(iTech)`・`isProductionTransferTradeNetwork()`

### `ProjectInfo/PrereqOrTechs`、`PrereqOrTraits`

- ファイル: `CIV4ProjectInfo.xml`
- 2026-11-24（トルデシリャス条約の案）。
- `PrereqOrTechs`: `<TechType>` を何個でも書け、チームがどれか 1 つを持てば作れる（`TechPrereq` もあればそれも必要。`NONE` にすれば OR だけ）。
- `PrereqOrTraits`: どれかの志向を持つプレイヤーだけが作れる（省略で誰でも）。
- 判定は `CvPlayer::canCreate`。
- 技術の説明文の「プロジェクトを作れる」と技術ツリー（`isTechRequiredForProject`）は OR の技術でも出る。
- プロジェクトの説明文に、満たしていないとき「必要: 光学 または 紙」「必要: 〜志向」。
- 志向の説明文に「固有プロジェクト: X」（`TXT_KEY_TRAIT_UNIQUE_PROJECT`）。
- Python は `CvProjectInfo.getNumPrereqOrTechs()` / `getPrereqOrTechs(i)` / `getNumPrereqOrTraits()` / `getPrereqOrTraits(i)`（`CyInfoInterface4.cpp`）。
- プロジェクトは志向・技術より後に読み込まれるので `read()` で番号に変える。
- キャッシュなし。
- Mod に `CIV4ProjectInfo.xml` を入れたのはこのとき（末尾に civ-design の目印）

### `CivicInfo/bNoForcedCivics`

- ファイル: `CIV4CivicInfos.xml`
- 2026-11-26（毛沢東の大躍進の案）。
- その社会制度を採用しているプレイヤーは、どの区分でも、社会制度の強制を受けない。
- 国連の決議（`CvPlayer::isForcedCivicOption`。`CvGame::isForceCivicOption` の代わりに `canDoCivics` と枠の数で使う）: 決議中の社会制度に切り替わらず、自由に変更できる。
- この社会制度自体は、その区分が強制されていても採用できる。
- 革命の判定（`canRevolution`）は新しい社会制度の組で見るので、この社会制度をやめる革命では、強制されている区分を同時に強制の社会制度にする必要がある。
- スパイの体制変革（BtS の任務、`bSwitchAnyCivic` の体制転覆）: 対象にできない（`CvPlayer::canForceCivics`）。
- スパイの任務の一覧に理由の行を出す（`TXT_KEY_ESPIONAGE_NO_FORCED_CIVICS`。社会制度を強制する任務が志向の条件で使える場合だけ）。
- 国教の強制は対象外。
- 説明文 `TXT_KEY_CIVIC_NO_FORCED_CIVICS`。
- キャッシュの形式: `CvCivicInfo` `uiFlag=9`。
- Python: `CvCivicInfo.isNoForcedCivics()`、`CyPlayer.isNoForcedCivics()`・`isForcedCivicOption(eCivicOption)`、`CyGame.changeForceCivicCount(eCivic, iChange)`（決議と同じく強制する。検証用・シナリオ用）

### `CivicInfo/bClosedBorders`、`bHiddenTerritory`

- ファイル: `CIV4CivicInfos.xml`
- 2026-11-29（徳川の鎖国の案）。
- `bClosedBorders`: その社会制度を採用しているプレイヤーのチームの領土に、他のチームのユニットは相互通行があっても入れない（`CvUnit::canEnterTerritory`。チームの誰かが採用していれば `CvTeam::hasPlayerCivicFlag`）。
  - 入れるのは、戦争中の相手（`isEnemy`）、常に不可視のユニット（`alwaysInvisible`。スパイ・大スパイ）、国籍を隠したユニット（`isHiddenNationality`。私掠船・昇進の `bHiddenNationality`）、蛮族、同じチーム・属国と宗主国（`isFriendlyTerritory`）。
  - 昇進の `bRivalTerritory`（オランダの東インド会社の船など）や、ユニットの `bRivalTerritory` だけで不可視でないユニットは入れない。大商人・宣教師・重役も入れない。
  - 採用した時点で中にいる他国のユニットは、`CvMap::verifyUnitValidPlot` で外に押し出す（`setCivicSlot`）。
  - 自国のユニットが他国に入るのは変えない。
- `bHiddenTerritory`: その社会制度を採用しているプレイヤーの毎ターンの処理（`CvPlayer::doTurn` → `doHiddenTerritory`）に、そのプレイヤーのタイルのうち、他のチームに今見えていないものを、そのチームの未探索に戻す（`setRevealed(false)`。持ち主・施設・道路・都市の表示も消える）。
  - 対象外のチーム: 自分のチーム、属国と宗主国（`isFriendlyTerritory`）、蛮族、`bMapVisible` の技術（人工衛星）を持つチーム（`CvTeam::hasMapVisibleTech`）。
  - 交易網は明らかなタイルしか通らないので、他国との交易網・資源の取引が切れやすい（戻したチームのプレイヤーの `updatePlotGroups` を呼ぶ）。
  - AI が狙う都市は `isRevealed` で選ぶので、攻められにくくなる。
  - 探検の報酬（`ExplorationRewards`）は、明らかになり直したタイルも数える（承知の上）。
- 説明文 `TXT_KEY_CIVIC_CLOSED_BORDERS`・`TXT_KEY_CIVIC_HIDDEN_TERRITORY`。
- キャッシュの形式: `CvCivicInfo` `uiFlag=10`。
- Python: `CvCivicInfo.isClosedBorders()`・`isHiddenTerritory()`

### `ProjectInfo/bPrereqHolyCity`

- ファイル: `CIV4ProjectInfo.xml`
- 2026-12-25。どれかの宗教の聖都だけが作れる。ほかの都市の生産の一覧には出ない（`CvCity::canCreate`）。建設中に聖都でなくなると、キューから外れる。
- 説明文 `TXT_KEY_PROJECT_REQUIRES_HOLY_CITY`（「宗教の聖都が必要」。ペディアと、満たしていない都市）。
- Python: `CvProjectInfo.isPrereqHolyCity()`

### `ProjectInfo/iStockPerEra`

- ファイル: `CIV4ProjectInfo.xml`
- 2026-12-25。各プレイヤーが作れる回数が、時代ごとに N 回分ずつたまる。使わなかった分は持ち越す。0（省略時）なら制限なし。`iMaxGlobalInstances` と `iMaxTeamInstances` は -1 にする。
- 残りの回数 = N ×（ゲームの開始時代から今の時代までの数）- 作った数（`CvPlayer::getProjectStock`）。開始時代の分も数えるので、古代から始めると、古典時代で 2 回分になる。前提技術や志向を得る前の時代の分もたまっている。
- 残りがなければ、生産の一覧に出ない。残りの数まで、複数の都市で同時に作れる（作っている数はチームで数える `getProjectMaking`）。
- 作った数 `CvPlayer::m_paiProjectsCreated`（`getProjectsCreated`）は、都市で完成させた数をプレイヤーごとに数える（`CvCity::popOrder`）。`RelocateDirection` のプロジェクトも数える。セーブに保存（`CvPlayer` のブロックの `uiFlag` 15。古いセーブは 0 から）。
- 開始の時代も数えるので、ゲームの最初から `iStockPerEra` 回分ある（後の時代の開始でも同じ）。
- 説明文 `TXT_KEY_PROJECT_STOCK_PER_ERA`（「最初の時代から、1つの時代につき1回分たまり、使わなかった分は持ち越す」）。都市の生産の一覧では、残りの回数 `TXT_KEY_PROJECT_STOCK_LEFT` も出る。
- Python: `CvProjectInfo.getStockPerEra()`、`CyPlayer.getProjectStock(eProject)`（制限なしは -1）・`getProjectsCreated(eProject)`

### `ProjectInfo/iCostGrowthPercent`

- ファイル: `CIV4ProjectInfo.xml`
- 2026-12-25。そのプレイヤーが 1 回作るたびに、次のコストが `iCostGrowthPercent`% ずつ**複利**で増える（50 なら 200、300、450、675…）。ユニットの同じ名前のタグ（`docs/tags/unit.md`。諸子百家）と同じ計算。
- 数えるのは `iStockPerEra` と同じ `getProjectsCreated`。計算は `CvPlayer::growProjectCost`（`getProductionNeeded(ProjectTypes)` から呼ぶ）。
- 完成したときの余りの生産は、上がる前のコストで計算する（数えるのは余りの計算の後）。複数の都市で同時に作っていると、1 つ完成したときに、残りの都市のコストも上がる。
- 説明文 `TXT_KEY_UNIT_COST_GROWTH`（ユニットと共通）。
- Python: `CvProjectInfo.getCostGrowthPercent()`

### `ProjectInfo/RelocateDirection`

- ファイル: `CIV4ProjectInfo.xml`
- 2026-12-07（遊牧民の文明の、移動する都市の案）。
- 値は `DIRECTION_NORTH`〜`DIRECTION_NORTHWEST`（`GlobalTypes.xml` の 8 方向）。省略すると普通のプロジェクト。
- 完成すると、作った都市がその方向へ 1 タイル移る（`CvCity::relocate`。`CvCityRelocate.cpp`）。
- 同じ `CvCity` のまま座標を書き換える。`kill` / `init` を通さないので、都市のデータはすべて残る。
  - 人口・蓄積した食料・偉人ポイント・文化・建造物・定住偉人・生産・都市番号など。
- 廃墟、都市を失ったイベント、新しい都市名、宮殿の移動、反乱は起きない。
- 移転先の条件（`CvCity::canRelocate`）。満たさない方向は生産の一覧に出さない:
  - 陸のタイル。水上に都市を置ける設定でも海の上へは移れない。志向の `RelocateWaterRanges` があれば、水を越えた先の陸にも移れる（`trait-cities.md`。2026-12-15）。
  - 見えている敵のユニットがいない。
  - 都市の建設と同じ判定（`CvPlayer::canFoundPlot`）: 地形、地形の特徴の `bNoCity`、名所、他国の領土、`cannotFoundCity`。
  - 都市間の距離は持ち主の `getMinCityRange()`（志向の `iMinCityRangeChange` を含む）で判定する。
  - 移る都市自身は距離に数えない。ほかの文明の志向は見ない（都市の建設と同じ）。
  - 都市の数の上限（一都市チャレンジ、`iMaxCities`）は見ない。
- `CvPlayer::canFound` を、都市の数の判定と `canFoundPlot`（タイルの判定）に分けた。
- 建設中に条件が崩れると、BtS の通常の仕組みでキューから外れる（ハンマーは残る）。
- 完成時にもう一度確かめ、だめなら移らずに `TXT_KEY_MISC_CITY_RELOCATE_FAILED` を出す。
- 移転先は都市の建設と同じに整える:
  - 文化 `FREE_CITY_CULTURE` と隣のタイルの文化、地形の特徴の除去（`citiesDestroyFeatures`）、施設の消滅、道路。
- 元のタイルは廃墟にしない。道路は残る。氾濫原は戻す（`kill` と同じ）。
- 文化範囲は新しいタイルの周りで数えてから元のタイルの周りで外す（両方の範囲に入るタイルの持ち主が途中で変わらない）。
- タイルの文化は動かさない。旧地のまわりの国境は、新しい文化範囲から外れたところだけ縮む。
- 都市にいたチームのユニットは、グループのまま一緒に移る（積み荷も）。
  - 船は、その船を作れる広さ（`iMinAreaSize`）の水域に移転先が面しているときだけ（2026-12-29。それまでは内陸の都市にも一緒に入り、出られなくなっていた）。
- 移れないユニット（内陸へ移ったときの船など）と他のチームのユニットは `verifyUnitValidPlot` が動かす。船は積み荷ごと最寄りの海へ出る。
- 都市の視界（属国の宗主国、諜報）は `CvPlot::updateSight` で新しいタイルへ移す。
- 軍隊による幸福のユニット数は、移転先にいたユニットと移ってきたユニットで数え直す。
- 働くタイルは選び直す（`AI_assignWorkingPlots`）。
- 計算し直すもの: 真水と地形の特徴の健康・幸福、電力、維持費（首都からの距離）、交易路、`NearbyCityCommerce`、交易網。
- 3D の都市はエンティティを作り直す（コンストラクタと `setupGraphical` と同じ手順）。
- プロジェクトの通常の処理はしない:
  - `projectBuilt` イベント（ムービーのポップアップ）、チームのプロジェクト数、全プレイヤーへの完成の通知。
- 志向の `PyOnProjectBuilt` は呼ぶ（移動に効果を付けられる）。
- 持ち主へのメッセージ `TXT_KEY_MISC_CITY_RELOCATED`（「X が北へ移動しました。」）。
- 元のタイルか移転先が見えているほかのプレイヤーには `TXT_KEY_MISC_CITY_RELOCATED_OTHER`（「日本の都市京都が北へ移動しました。」）。
- 作れる文明は `PrereqOrTraits` で決める。何度でも作れるように `iMaxTeamInstances` と `iMaxGlobalInstances` を -1 にする。
- 説明文に「都市を北へ 1 タイル移す」（`TXT_KEY_PROJECT_RELOCATE_CITY`）。
- 移動を生産している自分の都市を選ぶと（都市画面でも）、移転先のタイルを緑で塗り、移転先の都市圏を緑の枠で囲む（`CvCity::showRelocateColoredPlots`。2026-12-15）。
- 都市の中では、移転先の地形と、失われる地形の特徴・施設も出す（`TXT_KEY_PROJECT_RELOCATE_PLOT`・`_LOSES`）。
- AI（`CvCityAI::AI_chooseRelocateProject`）は生産を選ぶとき、最初の防衛ユニットと労働者のあと、危険がなければ移動を考える:
  - 候補は、作れて、移転先の 2 タイル以内に敵がいなくて、15 ターン（ゲーム速度で変わる）以内に完成する方向。
  - 取れる資源（`AI_relocateBonusWeight`）: 見えている資源で、他国のタイルでも、ほかの自分の都市の都市圏でもなく、今作れる施設（砦などの `bActsAsCity` は除く）で接続できるもの。未所持は 3、所持済みは 1。
  - **都市圏に取れる資源があるうちは、とどまる**。隣の候補が同じ数以上の資源を持ち、価値が 20 点以上高いときだけ移る（資源の重み 1 は 24 点）。
  - 取れる資源がなくなったら、順に:
    1. 隣に取れる資源があれば、すぐそこへ。
    2. なければ、12 タイル以内の資源へ向かう方向（近いものと未所持を優先。`重み * 1000 / (距離 + 2)`。移転先の価値が今の半分未満の方向は除く）。生産を選ぶたびに 2/3 の確率。
    3. 向かう資源もなければ、価値が今の 3/4 以上の方向からランダムに 1 歩（1/2 の確率）。
  - 移転先の価値（`AI_relocateSiteValue`）は、働かせる見込みのタイル（人口 + 2、最低 3）の産出（食料 3・生産 2・商業 1）と資源。食料 1 の差が 12 点。
  - 乱数は `getSorenRandNum`（2026-12-15。それまでは「隣が 20 点以上よいときだけ移る」で、森などの均質な地形では動かなかった）。
  - ほかの自分の都市と共有するタイルは半分、他国のタイルと都市のタイルは数えない。今いるタイルは移動後の素の産出で数える。
  - 中心のタイル: 地形の特徴を除いた産出、真水 +24（草原 1 つ分）、海沿い +16、丘 +12、資源 +8。移転先で壊れる施設の産出の分を引く。
  - 人間の都市の自動生産（総督）は移動を選ばない。
  - `AI_projectValue` は 0 のままなので、ほかのプロジェクトの選び方からは選ばれない。
- キャッシュなし。
- Python: `CvProjectInfo.getRelocateDirection()`、`CyCity.canRelocate(eDirection)`・`relocate(eDirection)`（全マシンで呼ぶ）。

### `CivicInfo/DisableTraits`

- ファイル: `CIV4CivicInfos.xml`
- 2026-12-08。それまでの志向の `ForbiddenCivics` を、禁止される側に書く形にした（諜報任務の `DisableTraits` と同じ形。`PrereqOrTraits` と対になる）。
- `<TraitType>` を何個でも書ける。どれかの志向を持つプレイヤーは、その社会制度を採用できない（ex 氏の CivGoldEmpires の機巧志向「奴隷制採用不可」。ある区分を 1 つに固定するなら、その区分のほかの社会制度にすべて書く）。
- `CvPlayer::canDoCivics`（`PrereqOrTraits` の後）で判定し、社会制度の画面では採用できない社会制度として出る。ただし、ほかの社会制度を置き換えるもの（`ReplacedCivic`）は出さず、元の社会制度が出る（2026-12-10）。技術の一覧（`canDoCivicByTraits`）には、どちらも出さない。
- 技術を得たときの採用のポップアップは出ない（`canRevolution` の修正。`misc.md` の「BtS 本体の修正」）。
- ゲームの途中でその志向を得たときは、BtS の `verifyCivics` がターンの初めに、その区分で採用できる最初の社会制度に無政府期間なしで変える（採用できるものがなければそのまま）。
- 初期の社会制度は止めない。
- 説明文: 社会制度に `TXT_KEY_CIVIC_DISABLE_TRAITS`（「次の志向を持つと採用できない: 検証用志向（遊牧）」。ペディアではすべての志向、ゲーム中は自分の志向だけ）、志向に `TXT_KEY_TRAIT_DISABLED_CIVICS`（「採用できない社会制度: 検証用社会制度（鎖国）」。社会制度の一覧から作る）。
- 志向は社会制度より先に読み込まれるので `read` で番号に変える。キャッシュの `uiFlag` 11。
- 判定は `CvPlayer::hasDisableTrait`（作業・諜報任務と共通）。
- **v1.0 の志向の `ForbiddenCivics`** は、v2 では非推奨として読み替え（2026-12-10）、v3 で削除した（2026-12-17。`CvCivicInfo::addDisableTrait` も削除）。
- Python は `CvCivicInfo.getNumDisableTraits()` / `getDisableTraits(i)`

### `TechInfo/DisableTraits`

- ファイル: `CIV4TechInfos.xml`
- 2026-12-08（遊牧民の文明）。`<TraitType>` を何個でも書ける。
- どれかの志向を持つプレイヤーのチームでは、その技術は存在しないものとして扱う（`CvTeam::isTechDisabled`）。
  - 研究・交換・窃盗ができない。小屋・偉人の発見・無料の技術・イベントでも得られない（本体の文明の `DisableTechs` と同じ `CvPlayer::canEverResearch` で止める）。
  - チームが得ることもない（`CvTeam::setHasTech` で止める。開始時の技術、チームの仲間の研究、永久同盟・属国による技術の共有も）。
  - 後の技術の前提にならない。`AndPreReqs` からは外し、`OrPreReqs` では無いものとして扱う（すべて無効なら OR の条件なし）。研究の予約（`pushResearch`）と道のりの計算（`findPathLength`）も同じ。
  - その技術を前提とするユニット・建物・作業などは作れないまま（前提を飛ばすのは技術どうしだけ）。技術で陳腐化する建物は陳腐化しない。
- 志向を得る前から持っていた技術は失わない。
- チーム単位なので、同じチームのほかのプレイヤーもその技術を研究できない。
- 技術ツリーの画面の前提の矢印はそのまま出る（研究できない技術として表示される）。
- 説明文: 技術に `TXT_KEY_TECH_DISABLE_TRAITS`（「次の志向を持つと存在しない（研究・交換・窃盗できない）: 検証用志向（遊牧）」。ペディアではすべての志向、ゲーム中は自分の志向だけ）、志向に `TXT_KEY_TRAIT_DISABLED_TECHS`（「存在しない技術（研究・交換・窃盗できず、後の技術の前提にもならない）: 検証用技術（定住）」）。
- 技術は志向より先に読み込まれるので、名前のまま持ち `readPass3` で番号に変える（`FreeTraits` と同じ）。キャッシュの `uiFlag` 3。
- 判定は `CvPlayer::hasDisableTrait`（社会制度・作業・諜報任務と共通）。
- Python は `CvTechInfo.getNumDisableTraits()` / `getDisableTraits(i)`
