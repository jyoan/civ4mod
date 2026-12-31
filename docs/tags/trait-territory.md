# 志向のタグ（領土・地形）

地形・地形の特徴・都市・都市圏・国境・移動・蛮族・資源の発見。

## `TraitInfo/iWorkerSpeedModifier`

- ファイル: `CIV4TraitInfos.xml`
- 労働者の作業速度 %（文明全体に 1 回だけ適用）

## `TraitInfo/FeatureEffects/ProductionChanges`、`FeatureEffects/GrowthChanges`、`FeatureEffects/HealthChanges`

- ファイル: `CIV4TraitInfos.xml`
- 三国志 Mod（The History of Three Kingdoms）の山越・南蛮の志向と同じ名前・同じ書式。
- どれも `<FeatureProductionChange>` / `<FeatureGrowthChange>` / `<FeatureHealthChange>` を何個でも書け、各項目は `FeatureType` と数値（`iProductionChange` / `iGrowthChange` / `iHealthPercent`）。
- 志向の合計（`CvPlayer::getFeatureProductionChange` など）。
- `FeatureEffects/ProductionChanges`: その特徴を労働者が取り除いたとき（伐採）の生産力に足す（`CvPlot::getFeatureProduction`。都市からの距離による減少の後、`iFeatureProductionModifier`・ゲーム速度・都市の人口の補正の前。生産力を受け取る都市の持ち主の志向で判定）。
- BtS で生産力の出ないジャングルの伐採でも生産力が出る。
- `FeatureEffects/GrowthChanges`: 地形の特徴が広がる確率（BtS の `iGrowth` と同じ 1/10000 単位。隣接する同じ特徴のタイル 1 つにつき足す。`CvPlot::doFeature`）に足す。
- そのタイルの持ち主の志向で判定するので、**領土内だけ**。
- BtS の森は 8、ジャングルは 16。
- BtS で広がらない特徴（氾濫原など。`canHaveFeature` を満たす場所だけ）も広がるようになる。
- UP のゲーム速度の補正もかかる。
- `FeatureEffects/HealthChanges`: 都市圏のその特徴の衛生（BtS の `iHealthPercent`、1/100 単位。森 +50、ジャングル -25、氾濫原 -40、死の灰 -50）に足す（`CvCity::updateFeatureHealth`。都市の持ち主の志向）。
- 足した結果が正なら衛生、負なら不衛生として数える（ジャングルに +25 で 0、+50 で森と同じ +0.25）。
- 志向が変わったときは全都市で計算し直す（`updateTraitDependents`）。
- そのつど判定するのでセーブデータは変わらない。
- 説明文は `TXT_KEY_TRAIT_FEATURE_PRODUCTION_CHANGE`（「ジャングルの伐採で得る生産力+30」）・`TXT_KEY_TRAIT_FEATURE_GROWTH_CHANGE`（確率は % に直して小数で出す）・`TXT_KEY_TRAIT_FEATURE_HEALTH_CHANGE`（衛生も小数で出す）。
- Python は `CvTraitInfo` / `CyPlayer` の `getFeatureProductionChange(iFeature)`・`getFeatureGrowthChange(iFeature)`・`getFeatureHealthChange(iFeature)`

## `TraitInfo/Borders/bNoPillage`

- ファイル: `CIV4TraitInfos.xml`
- その志向を持つプレイヤーの領土では、他のチームのユニット（蛮族を含む）が略奪できない（ex 氏の CivGoldEmpires の防衛志向「領内略奪不可」）。
- 施設も道路も対象。
- 誰の志向かはタイルの持ち主で決まる（`CvUnit::canPillage`。AI の略奪もここを通る）。
- 自国のユニットは今までどおり。
- そのつど判定（`CvPlayer::isNoPillageInBorders()`）。
- 説明文は `TXT_KEY_TRAIT_NO_PILLAGE_IN_BORDERS`（「自国の領土では他国のユニットが略奪できない」）

## `TraitInfo/Borders/bNoGlobalWarming`

- ファイル: `CIV4TraitInfos.xml`
- その志向を持つプレイヤーの領土のタイルでは、地球温暖化（`CvGame::doGlobalWarming`）が何も起こさない（地形の特徴の消失、`GLOBAL_WARMING_TERRAIN`（砂漠）への変化、施設の破壊のどれも）。
- 温暖化はランダムに選んだ陸のタイルに起こる仕組みで、選ばれたのが領土のタイルならその回は何も起きず、ほかのタイルにも回らない（他国の被害は増えない）。
- 乱数の消費は本体と同じ。
- 核の放射性降下物は対象外。
- 説明文 `TXT_KEY_TRAIT_NO_GLOBAL_WARMING_IN_BORDERS`。
- Python は `CyPlayer.isNoGlobalWarmingInBorders()`、`CvTraitInfo.isNoGlobalWarmingInBorders()`

## `TraitInfo/bInlandCanals`

- ファイル: `CIV4TraitInfos.xml`
- そのプレイヤーの艦船は、水に接していない要塞（`bActsAsCity`）や都市にも入れる。
- 本体では、船が陸のタイルに入れるのは「友好的な都市として扱われ（要塞は自分のチームか、相互通行・属国の相手の領土。敵のユニットがいない）、周囲 8 マスに水がある」タイルだけで、陸の幅が 3 マス以上だと要塞で運河を作れない。
- このタグは後半の条件だけを外す（`CvUnit::canMoveInto` の `DOMAIN_SEA`）。
- 2026-11-28 から、自分のチームの領土の外の要塞にも入れる（メフメド2世）:
  - どこの領土でもない要塞（BtS の `CvPlot::isFriendlyCity` は持ち主のいないタイルでは偽なので、本体では入れない）
  - 他国の領土の要塞（その領土に入れるとき。相互通行か戦争中）
  - どちらも都市でなく、敵のユニットがいないとき（`CvUnit::canEnterForeignCanalFort`）。攻撃はしない
  - 海に面した要塞が上陸地点と見なされないよう、`CvSelectionGroup::isAmphibPlot` でも同じ判定を使う
- 以前この項目に書いていた「どこの領土でもない場所」は誤りだった（本体の判定では入れなかった）
- 前半の条件と、船を作れる都市（水に接した都市）は本体のまま。
- AI: `CvUnitAI::AI_plotValid` で、入れる内陸の要塞・都市も船の行き先の候補になる（2026-11-29）。AI の労働者が要塞を並べて内陸の運河を作ることはしない（BtS の `AI_getPlotCanalValue` は 1 つで 2 つの水域をつなぐ要塞だけ。活躍が限られるので見送り）
- 船の持ち主の志向で判定する。
- 説明文 `TXT_KEY_TRAIT_INLAND_CANALS`。
- Python は `CyPlayer.isInlandCanals()`

## `TraitInfo/Barbarian/bAlly`

- ファイル: `CIV4TraitInfos.xml`
- 蛮族と平和（FFH2 と同じ名前。FFH2 の `TRAIT_BARBARIAN`）。
- チームの生きているプレイヤーの誰かがこの志向を持つと有効（`CvTeam::isBarbarianAlly`。その都度判定するのでセーブしない）。
- ゲーム開始時は蛮族が宣戦しない（`CvGame::initDiplomacy`。FFH2 はここで小文明も宣戦しないが、この Mod は蛮族だけ）。
- ゲームの途中で志向を得ると蛮族と和平し、失うと蛮族が宣戦する（`CvTeam::updateBarbarianAlly`。FFH2 は開始時だけ）。
- 蛮族と平和なチームと蛮族は、お互いの領土に入れる（`canEnterTerritory`。FFH2 と同じ。ほかのチームは蛮族と戦争中なので影響しない）。
- 動物も蛮族なので攻撃してこない（動物は本体どおり持ち主のある土地に入らない）。
- 平和なので蛮族の都市やユニットを攻撃できない。
- ゲームの途中で生まれた植民地などの新しいプレイヤーは本体の扱いのまま。
- 説明文 `TXT_KEY_TRAIT_BARBARIAN_ALLY`。
- Python は `CyTeam.isBarbarianAlly()`

## `TraitInfo/Barbarian/bVision`

- ファイル: `CIV4TraitInfos.xml`
- 蛮族の視界を共有する（2026-11-19）。
- 蛮族のユニット（動物も）と都市が見ているタイルが見える（見えないユニットは見えない）。
- `Barbarian/bAlly` と同じく、チームの生きているプレイヤーの誰かが持てばチーム全体に効く（`CvTeam::isBarbarianVision`）。
- BtS の「視界を盗む」仕組み（無印のスパイの「計画を盗む」の効果。`CvTeam::setStolenVisibilityTimer`。相手の視界の変化にも追従し、タイマーはチームのセーブにある）を使い、蛮族チームへのタイマーを 2 以上に保つ（`CvTeam::updateBarbarianVision`。志向を得た・失ったときにすぐ反映（`changeFreeTraitCount`）、ゲーム開始時（`PyOnGameStart` の前）、チームの `doTurn` でタイマーが減った直後に補充）。
- 志向を失うと 0 にするので、スパイが蛮族の都市から計画を盗んだ分の視界も消える。
- プレイヤーが死んで志向がなくなった場合などは 2 ターン以内に切れる。
- 説明文 `TXT_KEY_TRAIT_BARBARIAN_VISION`。
- Python は `CvTraitInfo.isBarbarianVision()`、`CyTeam.isBarbarianVision()`

## `TraitInfo/Barbarian/bPermanentAlliance`

- ファイル: `CIV4TraitInfos.xml`
- 蛮族と永久同盟（2026-12-12。ヴァンダルの案）。`Barbarian/bAlly` と一緒に使う（同盟していないと効かない）。
- チームの誰かが持てば、そのチームと蛮族はどちらからも宣戦できない（`CvTeam::isPermanentBarbarianPeace`）。
  - `canDeclareWar` が偽になるので、蛮族のユニットや都市に向かって移動しても宣戦の確認は出ない。
  - `declareWar` も何もしないので、属国・防衛協定・チームの合流・イベント・Python からの戦争も起きない。
- 志向を失うと解ける（`bAlly` を失えば、蛮族が宣戦する）。
- 説明文 `TXT_KEY_TRAIT_BARBARIAN_PERMANENT_ALLIANCE`。Python は `CvTraitInfo.isBarbarianPermanentAlliance()`。

## `TraitInfo/Barbarian/bNoAIBonus`

- ファイル: `CIV4TraitInfos.xml`
- 蛮族と戦う AI の戦闘ボーナス（`HandicapInfo` の `iAIBarbarianBonus`。どの難易度も +25%）をなくす（2026-12-12）。
- **世界全体に効く**: 生きているプレイヤーの誰かがこの志向を持てば、すべての AI に効く（`CvGame::hasPlayerTraitFlag`。セーブしない）。
- 人間の難易度の補正と、蛮族に対する必勝の回数（`iFreeWinsVsBarbs`）は変えない。
- 動物に対しては本体のまま（AI は動物にも蛮族のボーナスと動物のボーナスの両方を持つ）。
- 説明文 `TXT_KEY_TRAIT_BARBARIAN_NO_AI_BONUS`。Python は `CvTraitInfo.isBarbarianNoAIBonus()`。

## `TraitInfo/Barbarian/bNoCityFlip`

- ファイル: `CIV4TraitInfos.xml`
- 蛮族の都市が文化で反乱・寝返りをしない（2026-12-12）。BtS では、蛮族の都市は他国の文化が優勢になると、警告の反乱も守備の判定もなしで寝返り、守備の蛮族は消える。
- **世界全体に効く**: 生きているプレイヤーの誰かが持てば、すべての蛮族の都市が寝返らない（`CvCity::getRevoltTestProbability` が 0）。持ち主自身の文化でも取り込めない。
- タイルの文化による国境の変化は本体のまま。
- 説明文 `TXT_KEY_TRAIT_BARBARIAN_NO_CITY_FLIP`。Python は `CvTraitInfo.isBarbarianNoCityFlip()`、反乱の判定の確率は `CyCity.getRevoltTestProbability(ePlayer)`。

## `TraitInfo/Barbarian/bHeal`

- ファイル: `CIV4TraitInfos.xml`
- 蛮族の領土と都市で、自国と同じように回復する（2026-12-12）。
- チームの誰かが持てば、チーム全体に効く。蛮族と戦争していない間だけ（`CvTeam::isBarbarianHeal`）。
- 回復量は自国の領土の値（`FRIENDLY_HEAL_RATE` 15、昇進の自国での回復、資源の `iHealChange`）。同じ同盟だけでタグがないと、中立の値（10）。
- 説明文 `TXT_KEY_TRAIT_BARBARIAN_HEAL`。Python は `CvTraitInfo.isBarbarianHeal()`。

## `TraitInfo/Barbarian/bHandOverCities`

- ファイル: `CIV4TraitInfos.xml`
- 占領した都市を蛮族に引き渡せる（2026-12-12。ヴァンダルの案）。`Barbarian/bAlly` と一緒に使う（同盟していて、戦争していない間だけ。`CvTeam::isBarbarianHandOver`）。チームの誰かが持てば、チーム全体に効く。
- 占領した時のポップアップに「蛮族に引き渡す」が出る（都市の破壊が選べないときもポップアップが開く）。占領した時だけで、あとからは引き渡せない。自動で破壊される都市（人口が 1 を超えたことのない都市など）は本体どおり破壊される（`Conquest/bNoAutoRaze` を持てば自動で破壊されないので、引き渡せる）。破壊の条件（都市の破壊なしのオプション、自分の文化の割合）とは別なので、破壊を選べない都市も引き渡せる。
- AI は、破壊を選ぶはずの都市を引き渡す（`CvPlayerAI::AI_conquerCity`）。残すはずの都市も、人口 4 以下か、首都から 8 タイルより遠ければ引き渡す（2026-12-14。`CvPlayerAI::AI_isHandOverCity`。数は `HAND_OVER_CITY_POPULATION`・`HAND_OVER_CITY_DISTANCE`）。聖都、世界遺産の都市、自分が建てた都市、自分の唯一の都市は残す。
- 引き渡した都市は、贈与と同じ形で蛮族に移る（建物は残る。反乱の残りターンは引き継ぐ。周囲 1 マスの自分の文化は消える）。難易度の `iBarbarianDefenders` の数の守備兵が置かれる（蛮族が建てた都市と同じ）。
- 処理は `CvCity::doTask` の `TASK_GIFT` に蛮族を指定 → `CvPlayer::handOverToBarbarians`。
- 説明文 `TXT_KEY_TRAIT_BARBARIAN_HAND_OVER_CITIES`、ボタン `TXT_KEY_POPUP_HAND_OVER_CITY_TO_BARBARIANS`、メッセージ `TXT_KEY_MISC_CITY_HANDED_TO_BARBARIANS`。Python は `CvTraitInfo.isBarbarianHandOverCities()`。

## `TraitInfo/Barbarian/bCityView`

- ファイル: `CIV4TraitInfos.xml`
- 蛮族の都市の画面を開ける（閲覧のみ。2026-12-12）。
- チームの誰かが持てば、発見した蛮族の都市をダブルクリックして開ける（`CvCity::canBeSelected`）。スパイの「都市の調査」と同じ画面で、操作はできない。
- 地図の都市の表示にも、生産などの表示が出る。
- 説明文 `TXT_KEY_TRAIT_BARBARIAN_CITY_VIEW`。Python は `CvTraitInfo.isBarbarianCityView()`。

## `TraitInfo/Barbarian/bUnitsJoin`

- ファイル: `CIV4TraitInfos.xml`
- 領土に入った蛮族が、自分のターンの始めに配下になる（2026-12-12。ヴァンダルの案）。`Barbarian/bAlly` と一緒に使う（同盟していて、戦争していない間だけ。`CvTeam::isBarbarianUnitsJoin`）。チームの誰かが持てば、チームの全員がそれぞれ自分の領土で配下にする。
- 対象は、自分が持ち主のタイルにいる蛮族のユニット。動物と、輸送中・輸送しているユニットは除く。
- 同じ種類のユニットが同じタイルに作り直される（`CvUnit::joinPlayer`）。経験値・昇進・損傷を引き継ぎ、自分の無料昇進（志向など）も付く。UnitAI はユニットの既定。そのターンから行動できる（回復はしない）。
- 処理は `CvPlayer::doTurn` → `CvPlayer::doBarbarianUnitsJoin`。
- 説明文 `TXT_KEY_TRAIT_BARBARIAN_UNITS_JOIN`、メッセージ `TXT_KEY_MISC_BARBARIAN_JOINED`。Python は `CvTraitInfo.isBarbarianUnitsJoin()`。

## `TraitInfo/Barbarian/iGatherRange`

- ファイル: `CIV4TraitInfos.xml`
- 襲う相手が近くにいない蛮族が、この距離（マス。斜めも 1）以内の都市に寄ってくる（2026-12-12）。`Barbarian/bAlly` と一緒に使う。チームの値は、プレイヤーごとの合計の最大（`CvTeam::getBarbarianGatherRange`）。
- 蛮族の AI（`CvUnitAI::AI_barbGather`）: 近くの攻撃・略奪と、蛮族の都市の守りのほうが先。遠くの敵都市を狙う行動と徘徊よりは、寄ってくるほうが先。陸のユニットは同じ大陸の都市へ、船は都市の隣の水のタイルへ向かう。1 ターン分ずつ動く。
- 寄ってきた蛮族は、領土に入れば `bUnitsJoin` で配下になる（`bUnitsJoin` がなければ、都市のまわりにとどまる）。
- 万里の長城があるなど、道がない都市は対象にしない。
- 説明文 `TXT_KEY_TRAIT_BARBARIAN_GATHER_RANGE`。Python は `CvTraitInfo.getBarbarianGatherRange()`。

## `TraitInfo/Barbarian/bShareMilitaryTech`

- ファイル: `CIV4TraitInfos.xml`
- 蛮族と平和な間、自分のチームが持つ軍事技術を、ターンの始めに蛮族が覚える（2026-12-12。`CvPlayer::doBarbarianTechShare`）。蛮族の技術は世界中の蛮族に共通。
- 軍事技術: 蛮族の文明の、建造できる戦闘ユニット（陸・海・空。核と動物を除く）の前提の技術と、その前提の資源を見つける・使うための技術（`TechReveal`・`TechCityTrade`）。`bDisable` の技術は除く。
- 覚えた技術はメッセージ `TXT_KEY_MISC_BARBARIAN_LEARNED_TECH` で知らせる。説明文 `TXT_KEY_TRAIT_BARBARIAN_SHARE_MILITARY_TECH`。Python は `CvTraitInfo.isBarbarianShareMilitaryTech()`。

## `TraitInfo/Barbarian/bTrade`

- ファイル: `CIV4TraitInfos.xml`
- 蛮族と平和な間、交易網（道・川・海岸）でつながる蛮族の都市と交易路を組める（2026-12-12。`CvPlayer::canHaveTradeRoutesWith`）。外国との交易なので、外国交易路なし（重商主義など）では組めない。蛮族の側は交易路を組まない。
- 説明文 `TXT_KEY_TRAIT_BARBARIAN_TRADE`。Python は `CvTraitInfo.isBarbarianTrade()`。

## `TraitInfo/Barbarian/bUseBonuses`

- ファイル: `CIV4TraitInfos.xml`
- 首都の交易網につながる蛮族の都市の、働けるタイルのうち蛮族の領土にある資源を使える（2026-12-12）。改善も道も要らない。その資源を使う技術は要る。
- ターンの始めに数えて（`CvPlayer::updateBarbarianBonuses`）、輸入した資源と同じように首都の交易網に足す（`CvPlot::updatePlotGroupBonus`）。志向の `FreeBonuses` と同じく、ほかの文明への輸出にも使える。セーブする（`CvPlayer` の `uiFlag` 28）。
- 説明文 `TXT_KEY_TRAIT_BARBARIAN_USE_BONUSES`。Python は `CvTraitInfo.isBarbarianUseBonuses()`。

## `TraitInfo/Barbarian/bSpawnInSight`

- ファイル: `CIV4TraitInfos.xml`
- 蛮族と平和な間、蛮族のユニットの出現が、このチームの視界とユニットに妨げられない（2026-12-12）。本体では、どの文明のチームにも見えていないタイルで、どのユニットからも `MIN_BARBARIAN_STARTING_DISTANCE`（2）より離れた所にだけ現れる（`CvGame::createBarbarianUnits`・`CvMap::syncRandPlot` の `RANDPLOT_BARBARIAN_SPAWN`）。
- 自分の領土にも現れる（`bUnitsJoin` があれば、次の自分のターンの始めに配下になる）。ほかの文明に見えているタイル、ほかの文明のユニットの近く、ユニットのいるタイル、文明の都市には現れない。
- `bVision` で共有する蛮族の視界も、本体の扱いでは出現を妨げる。このタグはそれもなくす。
- 現れる数は変わらない。蛮族の都市と動物の出現は本体のまま。
- 説明文 `TXT_KEY_TRAIT_BARBARIAN_SPAWN_IN_SIGHT`。Python は `CvTraitInfo.isBarbarianSpawnInSight()`。

## `TraitInfo/Borders/PassableTerrains`、`Borders/PassableFeatures`

- ファイル: `CIV4TraitInfos.xml`
- 自国の領土の通行不能なタイルにユニットが入れる（2026-11-19。カパック・ニャンの案）。
- 地形（`TerrainType`）・地形の特徴（`FeatureType`）の一覧。
- `TERRAIN_PEAK` は山岳のタイル。
- 判定は `CvPlot::isImpassable` と同じ順（山岳 → 地形の特徴 → 地形。`CvPlayer::isTraitPassableInBorders`）。
- そのチームの領土のタイルだけで、**ダメージも追加の移動コストもない**（昇進の `Movement/ImpassablePlotPassages` の `iDamagePercent` 0 と同じ扱い。`CvUnit::getImpassablePlotPassageDamage` / `getImpassablePlotPassageMoveCost` で 0 を返す）。
- 陸上ユニットすべて（兵科のない労働者なども）。
- 昇進の `Movement/ImpassablePlotPassages`（ハンニバル）は領土の外でも入れるがダメージを受ける。
- 説明文 `TXT_KEY_TRAIT_PASSABLE_IN_BORDERS`。
- Python は `CvTraitInfo.isPassableTerrainInBorders(i)`・`isPassableFeatureInBorders(i)`

## `TraitInfo/Borders/Wall`（`iGateEdges`）

- ファイル: `CIV4TraitInfos.xml`（`Borders` の中、`EnemyAttrition` の前）
- 2026-12-24（五賢帝のハドリアヌス）。コードは `CvLabyrinth.cpp`（迷宮と同じ辺の壁。壁の効果・表示・資源との関係は `trait-hooks.md` の `raiseLabyrinth`）。
- 志向を持つ間、陸の国境（自国の陸のタイルと、他国・無主の陸のタイルの間の辺）に壁が立つ。水・山岳・同じチームの領土との辺には立たない。
- `iGateEdges`: 辺が何本に 1 本、門として開くか。省略時 4、0 なら門なし。陸でつながった領土ごとに、最低 1 本は開く。複数の志向が持つときは、一番小さい数（門のない志向と、ある志向なら、ある方）。
- 門の場所は、辺の座標だけから決まる（`getBorderWallHash`）。乱数は使わない。国境がほかの場所で動いても、門は動かない。
- 壁は、持ち主と交戦中のチームのユニット（蛮族も）だけを止める。
- 建て直すのは、毎ターン（`CvPlayer::doTurn`）と、志向が変わったとき（`updateTraitDependents`）の `CvPlayer::updateBorderWalls`。国境でなくなった辺の壁は消える。
- 志向を失うと建て直しが止まり、その時の壁が残る。タイルの持ち主が変われば消える（`CvPlot::setOwner`）。
- データ: `CvPlot::m_iLabyrinthWalls` の、迷宮の 4 ビットの上の 4 ビット（`BORDER_WALL_SHIFT`）。セーブの形は変わらない。和平で消えるのは迷宮の壁だけ。
- タイルの説明: 壁のある辺に接するタイルに「辺に壁がある（…）」（`CvGameTextMgr::setPlotHelpEdgeWall`）。迷宮の壁でも出る。
- 説明文: `TXT_KEY_TRAIT_BORDER_WALL`（門なしは `_NO_GATE`）。初めて壁が立ったときに、本人へ `TXT_KEY_MISC_BORDER_WALL_BUILT`。
- Python: `CvTraitInfo.isBorderWall()`・`getBorderWallGateEdges()`、`CyPlayer.getBorderWallGateEdges()`（壁の志向がなければ -1）・`hasBorderWalls()`
- 検証: `TRAIT_TEST_BORDER_WALL`

## `TraitInfo/Borders/Occupation`（`iTurnsAfterPeace`・`iTurnsWithoutUnit`・`bRetakeOnEnter`）

- ファイル: `CIV4TraitInfos.xml`（`Borders` の中、`Wall` の後）
- 2026-12-25。コードは `CvOccupation.cpp`。使う指導者: ティグラト・ピレセル3世（`civ-design`）。
- 戦争中の相手の領土のタイルで、志向を持つプレイヤーの陸の戦闘ユニットがターンを終えると、そのタイルを占領する。占領したタイルは、文化に関係なく自国の領土になる（`CvPlot::calculateCulturalOwner` が占領者を返す）。ユニットが離れても残る。
- 領土と同じに扱われるもの: 自国の都市が働ける、資源と道が自国の交易網に入る、自国の領土としての回復と移動、制覇勝利と得点の土地。施設は壊れない。自国の都市も建てられる（都市になったタイルは返さない）。
- タイルの文化の数値は変えない。元の持ち主（文化での持ち主）は `calculateCulturalOwner(false)`。
- `iTurnsWithoutUnit`（2026-12-26）: 占領者の戦闘ユニット（`canOccupyLand`）がそのタイルにいない状態でターンの終わりを続けてこの回数迎えると、元の持ち主に戻る（戦争中でも）。省略時と 0 は戻らない。占領したターンは数えない。複数の志向が持つときは、1 つでも 0 なら戻らず、そうでなければ一番長いもの。タイルの説明に残りのターン数（`TXT_KEY_PLOT_OCCUPIED_UNHELD`）。
- `bRetakeOnEnter`（同）: 占領者と戦争中の戦闘ユニットがタイルに入った時点（通り抜けるだけでも）で、元の持ち主に戻る（`CvPlot::doOccupationEntered`。`CvUnit::setXY` から）。志向はいらない。ただし元の持ち主が、入ったユニットと戦争中でない別の文明のときは、戻らない（ターンの終わりの判定に任せる）。複数の志向が持つときは、すべてが持つ場合だけ。なくても、敵がそこでターンを終えれば戻る。AI はこの 2 つを考えて占領地を守ることはしない。
- 占領できないタイル: 都市、水、無主の土地、迷宮の壁があるタイル（`raiseLabyrinth`。持ち主が変わると壁が消えるため）。`Borders/Wall` の壁だけのタイルは占領できる。
- 占領できるユニット: `CvUnit::canOccupyLand`（陸・戦闘できる・都市を占領できる。動物・国籍を隠すユニット・輸送中を除く）。
- 占領が終わるとき:
  - 占領者の敵の同じようなユニットが、そのタイルでターンを終えた（占領者のユニットがいないとき）。志向はいらない。元の持ち主に戻る。その敵が志向を持ち、元の持ち主とも戦争中なら、その敵が占領する。
  - 元の持ち主と講和して、`iTurnsAfterPeace` ターンたった。再び戦争になれば、数え直す。
  - 占領者が志向を失った、または滅んだ。
  - 文化で占領者かそのチームの領土になった、都市が建った（何も言わずに終わる）。
- `iTurnsAfterPeace`: 省略時は平和条約と同じ（`GlobalDefines.xml` の `PEACE_TREATY_LENGTH`、10）。0 で講和のターンの終わりに返す。-1 で返さない。ゲーム速度では変わらない（平和条約も変わらないため）。複数の志向が持つときは、一番長いもの。
- 判定は全員が動いたあとの 1 回（`CvMap::doTurn` の先頭の `CvMap::doOccupation`）。乱数は使わない。
- 降伏して属国になった相手も、講和と同じ扱い。
- データ: `CvPlot::m_eOccupier`・`m_iOccupationTurns`・`m_iOccupationUnheldTurns`（`CvPlot` のブロックの `uiFlag` 3）。World Builder のシナリオには保存しない。
- 表示: 取った・取られた・返したタイルの数を、相手ごとに 1 行のメッセージで出す（`TXT_KEY_MISC_OCCUPATION_〜`）。タイルの説明に「占領地（元は〜の土地）」と、返すまでのターン数（`CvGameTextMgr::setPlotHelpOccupation`）。
- 説明文: `TXT_KEY_TRAIT_OCCUPATION` に、返し方の `_KEEP_TURNS`・`_NO_KEEP`・`_KEEP` を続ける。
- AI: `CvUnitAI::AI_occupyLand`。攻撃・略奪・対抗のユニット（`AI_attackMove`・`AI_pillageMove`・`AI_counterMove`）が、3 ターン以内の土地へ行ってターンを終える。志向を持つ AI は敵の土地、持たない AI も占領された自国の土地を狙う（産出・資源・都市圏のタイルほど優先し、敵が多いところは避ける）。占領された自国の土地は略奪しない（`AI_pillageValue`）。
- Python: `CvTraitInfo.isOccupation()`・`getOccupationKeepTurns()`、`CyPlot.getOccupier()`（なければ -1）・`getOccupationTurns()`
- 検証: `TRAIT_TEST_OCCUPATION`

## `TraitInfo/Borders/ExtendAlong`（`Features`・`Routes`・`iRange`）

- ファイル: `CIV4TraitInfos.xml`（`Borders` の中、`Occupation` の後）
- 2026-12-30（V4 の段階 1 の試作。使う文明は未定）。コードは `CvBorderFollow.cpp`。
- 都市の国境が、文化圏の外へ、指定した地形の特徴と道に沿って伸びる。都市から、そのタイルが 8 方向につながっている必要がある（文化圏の中の区間も含む）。混ぜてたどれる（道 → 森 → 道）。
- 伸びる長さは、文化圏の外へ数えて `iRange` マス。省略時と 0 は、その都市の文化圏の広がりと同じマス数。文化圏の中のマスは数えない。伸びたタイルから先へは連鎖しない。
- `Routes` は、並べた道だけをたどる（鉄道も使うなら `ROUTE_ROAD` と `ROUTE_RAILROAD` の両方を書く）。道はだれが作ったものでもよい。
- 複数の志向が持つときは、特徴と道は合わせたもの、長さは一番長いもの。
- 持ち主は、ふつうの国境と同じく文化で決まる。伸びた先のタイルは文化圏の中と同じ扱いになり、都市は毎ターン、文化圏の一番外のマスと同じ量の文化を置く。ほかの文明の土地へは、文化が上回るまで入らない。
- 伸びるのは次のターン（都市が文化を置くとき）。一度文化を置いたタイルは、つながり直すとすぐ戻る。森を切る・道を壊す・都市がなくなる・志向を失うと、その先はすぐに失う。
- 反乱中や建てた直後の都市（文化圏の広がりが 0）は伸びない。
- データ: `CvPlot::m_iFollowedBorders`（届いているプレイヤーのビット。`CvPlot` のブロックの `uiFlag` 4）。`CvMap::updateFollowedBorders` が、特徴・道・文化圏・志向・都市の移動の変化と、毎ターン（`CvMap::doTurn`）に計算し直す。乱数は使わない。
- AI: 特別な考え方はない（伸びた土地はふつうの領土として使う。伸ばすために森を残す・道を作ることはしない）。
- 説明文: `TXT_KEY_TRAIT_FOLLOW_BORDERS`（`iRange` があるときは `_RANGE`）。
- Python: なし
- 検証: `TRAIT_TEST_FOLLOW_BORDERS`・`TRAIT_TEST_FOLLOW_RANGE`

## `TraitInfo/FeatureEffects/HealChanges`

- ファイル: `CIV4TraitInfos.xml`
- その地形の特徴にいるユニットの回復 +%（2026-11-19。ドルイドの森の案）。
- `<FeatureHealChange>` が `FeatureType` + `iHealChange`。
- どの領土でも、毎ターンの回復量（`CvUnit::healRate`）に足す。
- 説明文 `TXT_KEY_TRAIT_FEATURE_HEAL`（「森にいるユニットの回復 +20%」）。
- Python は `CvTraitInfo.getFeatureHealChange(iFeature)`

## `TraitInfo/Regions/iNewWorldCityPopulation`、`Regions/iOverseasCityPopulation`、`Regions/iOverseasMaintenanceModifier`、`Regions/iDistantTradeRouteModifier`

- ファイル: `CIV4TraitInfos.xml`
- 地域区分（「タグのない機能」の節）を使う効果。
- `Regions/iNewWorldCityPopulation`: 新世界に建てた都市の人口 +N。
- `Regions/iOverseasCityPopulation`: 海外（首都と別の地域）に建てた都市の人口 +N。
- どちらも建設したときだけ（`CvPlayer::found`。`iNewCityPopulation` と合計する）。
- 最初の都市は首都なので海外にならない。
- `Regions/iOverseasMaintenanceModifier`: 海外の都市の維持費 %（距離・都市数・植民地・企業の維持費すべてにかかる）。
- `CvCity::getMaintenanceModifier` に足すので、維持費の計算・都市画面の説明・財務顧問がすべて含む。
- 都市画面の維持費の説明には内訳の 1 行（`TXT_KEY_MISC_OVERSEAS_MAINT_MODIFIER`）も出す。
- 遷都すると海外かどうかが変わり、BtS の遷都の処理が維持費を計算し直す。
- BtS の植民地の維持費（首都と別の陸塊 `CvArea`）はそのまま。
- `Regions/iDistantTradeRouteModifier`: 遠く離れた都市との交易路の収入 %。
- 交易路の 2 つの都市の距離が、マップの最大距離の `REGION_DISTANT_PERCENT`% 以上のとき（`CvCity::isDistantTradeRoute`。首都は関係ない。`CvCity::totalTradeModifier`。交易路の説明にも 1 行）。
- 自国の都市にも外国の都市にも効く。
- 志向が変わったときは `updateTraitDependents` が維持費と交易路を計算し直す。
- Python: `CyPlayer.get〜`

## `TraitInfo/ExplorationRewards`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-22。
- 探検の報酬。
- `<ExplorationReward>` に `ExplorePlotType`・`CommerceType`・`iPercent` を書き、複数並べられる。
- ターン中にチームに初めて明らかになったタイルを種類ごとに数え（`CvPlot::setRevealed` → `CvPlayer::onPlotExplored`。チームの全員が数える）、プレイヤーのターンの終わり（`doTurn` の `doGold` の前。`doExplorationRewards`）に、枚数 × `iPercent` ÷ 100 を与える。
- 種類と商業の組ごとに全志向の `iPercent` を合計し（`getExplorationRewardPercentFor`）、1 未満の端数は次のターンに持ち越す（`m_aiExplorationRemainder`）。
- `iPercent` が 0 以下の行は無視。
- **種類**（`CvPlayer::getExplorePlotType`）: `EXPLORE_PLOT_WATER`（水タイルすべて。外洋・沿岸・湖）、`EXPLORE_PLOT_HOME`（本国の陸地。`!isOverseas`）、`EXPLORE_PLOT_OVERSEAS_OLD_WORLD`（海外で新世界でない陸地）、`EXPLORE_PLOT_OVERSEAS_NEW_WORLD`（海外で新世界の陸地）。
- 本国が優先するので、首都が新世界にあればその地域は本国（SeaStart の文明で起こりやすい）。
- `bOverseasByLandmass`（`TraitInfo` の直下。`ExplorationRewards` の後。2026-12-26）: 地域は浅い海でもつながるので、群島では海外の陸地がほとんど残らない。これがあると、本国の地域の陸地でも、首都（建てる前は開始位置）と別の陸塊（`CvArea`）なら `EXPLORE_PLOT_OVERSEAS_OLD_WORLD` に数える。探検の報酬だけに効き、ほかの「海外」の判定は変わらない。首都を移すと本国の島も変わる。説明文は `TXT_KEY_TRAIT_OVERSEAS_BY_LANDMASS`、Python は `CvTraitInfo.isOverseasByLandmass()`。
- 種類は明らかになった時点で決める。
- **報酬**: 金は国庫、研究は研究中の技術（なければ `changeOverflowResearch`。使うときに研究の補正が掛かるので、補正を割って入れる）、文化は首都、諜報は BtS の商業と同じく相手ごとの比重で分ける（`receiveEspionage`。`getEspionageSpending` に配る総量の引数を足した）。
- **最初の都市の前**（2026-12-10）: 報酬は失われない。金は国庫、研究は溢れた研究に入り、最初の都市を建てると使われる。文化は、首都ができるまで端数ごと持ち越す（`m_aiExplorationRemainder`）。
- **最初の接触の前**: 諜報は BtS の商業と同じく失われ、メッセージにも出ない（2026-12-10 までは、失われるのに出ていた）。志向の `bStockEspionageBeforeContact`（`trait-diplomacy.md`）があれば、最初の接触まで貯まる。
- 諜報なしのオプションでは、諜報の報酬を文化にする（BtS の商業と同じ）。
- 人間には「探検の報酬: +3[金]」のメッセージを 1 行出す。最初の都市を建てるまでは研究の画面が出ないので、研究の報酬があれば「（最初の都市を建てるまでの蓄え: 12[研究]）」を続ける（`TXT_KEY_MISC_EXPLORATION_REWARD_KEPT`）。
- **数えないもの**: ゲーム開始前（`isFinalInitialized` が false。開始時の視界）、他のチームから（`eFromTeam` あり。地図の取引・永久同盟の合流・植民地の独立）、地形だけ（`bTerrainOnly`。技術の `bMapVisible`、Advanced Start で買う視界）、Advanced Start 中のプレイヤー（視界を売り戻せる）。
- 部族集落の地図・国境の拡大は数える（国境の拡大は `doTurn` 中なので次のターンの分）。
- カウンタは志向に関係なく全プレイヤーが持ち、セーブする（`CvPlayer` の `uiFlag=17`）。
- **説明文**: 行ごとに「ターン中に明らかにした水タイル（海・湖）10枚ごとに+1[金]」（`iPercent` が 100 の約数なら「N 枚ごとに +1」、それ以外は「1 枚ごとに +2.5」）、最後に注釈 1 行（数えないもの・持ち越し・概念「地域区分」へのリンク）。
- `parseTraitExplorationRewards`。
- Python: `CvTraitInfo.getNumExplorationRewards` / `getExplorationRewardPlotType` / `getExplorationRewardCommerceType` / `getExplorationRewardPercent` / `getExplorationRewardPercentFor`、`CyPlayer.getExploredPlotCount`

## `TraitInfo/Borders/iRouteMovementModifier`、`Conquest/bStateReligion`、`Conquest/ReligionBuildings`、`NoTechCivics`

- ファイル: `CIV4TraitInfos.xml`
- RFC の固有能力から。
- `Borders/iRouteMovementModifier`: 自国のチームの領土の 2 タイルの間の道路・鉄道の移動コスト %（`CvPlot::movementCost`。-50 で 2 倍の速さ: BtS の道路は移動力 1 で 2 タイル、-50 なら 4 タイル。鉄道の 0 コストの移動はそのまま。経路探索も同じ。RFC のローマ）。
- `bStateReligion`（2026-11-23 に `<Conquest>` の子に移し、名前を `bConquestStateReligion`・`ConquestReligionBuildings` から変えた（getter と Python の名前は元のまま）。）: 占領した都市に国教が広まる。
- `ReligionBuildings`: 占領した都市に建てる国教の建物を、特殊建造物（`SpecialBuildingType`。`SPECIALBUILDING_TEMPLE`・`_MONASTERY`・`_CATHEDRAL`）で何個でも書く。
- 国教でその特殊建造物の建物（文明の固有建物ならその版）を、**建設の条件を満たすときだけ**建てる（`CvCity::canConstruct` の費用以外の判定: 技術、都市の宗教、大聖堂に要る寺院の数など。ここで建てた寺院も数えるように 2 回まわす）。
- どちらも征服のときだけ（`CvPlayer::acquireCity`。RFC のアラビア）。
- `NoTechCivics`: 技術なしで採用できる社会制度（`CivicType` を何個でも。`CvPlayer::canDoCivics`。社会制度の説明にも志向の名前。RFC のエジプト）

## `TraitInfo/FeatureEffects/Maintain`

- ファイル: `CIV4TraitInfos.xml`
- FFH2 の文明の同名タグと同じ書式（`<MaintainFeature>` が `FeatureType` + `bMaintain`）。
- その志向を持つプレイヤーの領土では、施設を作る作業をしても、その地形の特徴（森・ジャングルなど）が消えず、施設の下に残る（`CvPlot::isBuildKeepsFeature`。誰の志向かはタイルの持ち主で決まる。FFH2 と同じ）。
- 誰の領土でもないタイルと、施設のない作業（伐採だけ）では今までどおり消える。
- 残すときは、特徴を取り除く時間を足さず（FFH2 は足す）、伐採の生産は入らず、取り除くための技術（青銅器など）も要らない（FFH2 と同じ）。
- 産出は特徴の分も足され、衛生（森 +0.5・ジャングル -0.25）も残る。
- 作業ボタンの説明は「森は残ります」（`TXT_KEY_ACTION_KEEP_FEATURE`）になり、産出の予測も特徴を残した値。
- アドバンスドスタートで施設を置いても特徴は消えない。
- そのつど判定（`CvPlayer::isMaintainFeatures`）。
- AI の作業の判断は変えていない。
- 説明文は `TXT_KEY_TRAIT_MAINTAIN_FEATURES`（「施設を作っても残る: 森, ジャングル」）

## `TraitInfo/FeatureEffects/Routes`

- ファイル: `CIV4TraitInfos.xml`
- `<FeatureRoute>`（`FeatureType` + `RouteType`）を何個でも書ける。
- その志向を持つプレイヤーの領土では、その地形の特徴のタイルを、道路がなくても `RouteType` の道として扱う（Civ5 のイロコイの「領内の森・ジャングルを道路として扱う」）。
- 移動: 同じチームのユニット（労働者・開拓者を含む）だけが道のコストで移動できる（`CvPlot::getUnitRouteType`。本物の道路もあれば良い方（`iValue`）。川を渡るときは本物の道路と同じく橋梁建設が必要。本物の道路と違い、他チームのユニットは使えない）。
- 交易網: 同じチームの都市のつながりと資源のつながりに使える（`CvPlot::isNetworkRoute`。`isTradeNetworkConnected` と `isBonusNetwork`。森の中の資源も道路なしで交易網に入る）。
- 特徴が変わると交易網を計算し直す（`setFeatureType`。領土が変わるときは BtS がもともと計算し直す）。
- 地図に道路は描かれず、道路で増える産出（鉄道 + 鉱山など）は本物の道路だけ。
- AI の作業の判断は変えていない（経路探索は移動コストを使う）。
- 道の種類は志向より後に読み込まれるので、`readPass3()` で番号に変える。
- そのつど判定（`CvPlayer::getFeatureRouteType`）。
- 説明文は `TXT_KEY_TRAIT_FEATURE_ROUTES`（「自国の領土で道路として扱う（移動と交易網）: 森, ジャングル」）

## `TraitInfo/Reveal/Bonuses`

- ファイル: `CIV4TraitInfos.xml`
- 資源の種類（`BonusType`）を何個でも書ける。
- その志向を持つプレイヤーのチームは、資源の `TechReveal` の技術なしでその資源が見える（ランダムイベントの資源の発見 `BonusRevealed` と同じ扱い。`CvPlot::getBonusType(eTeam)` で `CvTeam::isTraitRevealedBonus` を見る）。
- タイルの産出（資源の産出、施設の資源の産出）を得られ、鉱山などの施設が資源を発見することもある（`CvPlot::doImprovement`）。
- 資源を使う（交易網につなぐ）には、これまでどおり `TechCityTrade` の技術が要る。
- 志向を持つ間だけ効き、志向を失えば見えなくなる（イベントの発見と違い、チームに記録しない）。
- 志向が変わると `updateTraitBonusPlots` が資源のタイルの交易網・産出・表示を更新する。
- 後で `TechReveal` の技術を得ても「資源を発見」のメッセージは出さない。
- 資源は志向より後に読み込まれるので `readPass3()` で番号に変える。
- 説明文 `TXT_KEY_TRAIT_REVEAL_BONUSES`（「技術なしで見える資源: 石油, ウラン」。リンク）。
- Python は `CyPlayer.isTraitRevealBonus(eBonus)`、`CvTraitInfo.isRevealBonus(iBonus)`

## `TraitInfo/TerrainTrades`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-19。
- `TerrainTrades`: 技術の同名のタグと同じ書式（`<TerrainTrade>` が `TerrainType` + `bTerrainTrade`）。
- その地形がチームの交易網をつなぐ（川・海と同じく、道路がなくても資源と交易路がつながる）。
- `TERRAIN_HILL` / `TERRAIN_PEAK` は丘陵・山岳のタイルを指す（`TerrainYieldChanges` と同じ。2026-11-19 に追加。それまでは本当の地形でだけ判定していたので効かなかった。`CvPlot::isNetworkTerrain`）。
- `TERRAIN_PEAK` があると、山岳は通行不能でも交易網を止めない（`isTradeNetworkImpassable`）。
- `CvPlayer::processTrait` で技術と同じ `CvTeam::changeTerrainTradeCount` に足すので、交易網はその場で計算し直される（ゲーム開始時の `init` で適用するので、既存のセーブの指導者・文明に足しても反映されない。永久同盟でチームが合わさると、合わさった側の志向の分は数え直さない）。
- 説明文 `TXT_KEY_TRAIT_TERRAIN_TRADE`（「交易網をつなぐ地形: 砂漠」）。
- 同じ日に足した `CapitalTerrainYieldPercents`（首都の都市圏の地形 1 タイルにつき首都の産出。マリの案）は、v2 で `CityEffects/CityEffect/TerrainYieldPercents` に替え、v3 で削除した（`trait-cities.md`）。
- Python は `CvTraitInfo.isTerrainTrade(iTerrain)`

## `TraitInfo/StartBias/SeaStart`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-23 に `<StartBias>` の子に移した（名前は同じ）。
- `<SeaStart>` に `ShipUnitClass`（必須。`NONE` で船なし）を書く。陸からの距離 `iMinLandDistance`・`iMaxLandDistance`（省略時 2・5。2026-12-27）も書ける。
- 書けば有効（ブーリアンの代わり）。
- Civ6 のマオリ。
- 海で開始し、初期ユニット（難易度による AI の追加ユニットを含む）が `ShipUnitClass` の船に乗っている。
- 船は文明のユニット（固有ユニットに置き換わる）。
- 艦船でないユニットや文明に無いクラスは船なしと同じ。
- **開始位置**: 陸の開始位置を BtS どおりに割り当てて調整した後（`normalizeStartingPlots` の後。チームの仲間を近づける入れ替えで海の開始位置が他の文明に移らないように）、海のタイルに移す（`CvPlayer::moveStartingPlotToSea`。`CvGame::setInitialItems` から）。
- 候補は湖でない（`MIN_WATER_SIZE_FOR_OCEAN`）・通行可能（氷なし）・船が入れる・ユニットのいない・他の開始位置でないタイル。
- まず外洋（`DEEP_WATER_TERRAIN`）、無ければ近海（`SHALLOW_WATER_TERRAIN`）から、`getSorenRandNum` で選ぶ（`findSeaStartingPlot`）。
- 条件は 陸から `iMinLandDistance`〜`iMaxLandDistance` タイル（省略時 2〜5。近海は 1 から）で他の開始位置から `startingPlotRange()` 以上 → 1〜`iMaxLandDistance` + 3 タイルでその半分以上 → どこでも、の順に緩める。
- 外洋も近海も選べなければ陸で普通に開始する。
- 最初に割り当てた陸の開始位置は空き地になり、地域の区分では誰も開始していない新世界になりうる。
- 海の開始位置は地域に属さない。
- 開始時のカメラは海の開始位置を映す。
- **開始位置のバイアス**: このプレイヤーは文明・志向のバイアスを使わない（`buildStartBias`）。
- ただし地図に海（湖でない水域）がなければ陸で開始するのでバイアスも効く。
- **船**: 陸上ユニットを全員開始タイルに置き（人間の探索ユニットなどを周りに散らさない）、乗れるユニット（`iCargo`・`SpecialCargo`・`DomainCargo`）が乗り切るだけ船を作って乗せる（`loadSeaStartUnits`）。
- 乗れないユニット（キャラベル船に開拓者など）は船に乗らずに海上に残る（ワールドビルダーで置いたのと同じ。陸に隣接していれば上陸できる。宣戦や国境の変化などで `CvPlot::verifyUnitValidPlot` がそのタイルを調べると、最寄りの陸に移される）。
- 乗れるユニットが 1 体もないときも船は 1 隻作る。
- 船の UnitAI は、陸上ユニットを積めるなら `UNITAI_SETTLER_SEA`。
- **AI**: 都市が 1 つもない間、開拓者を乗せた船はすぐに都市の候補地へ運ぶ（`CvUnitAI::AI_settlerSeaMove`。BtS は満載か、防衛ユニットと労働者も乗るまで待つので、都市を建てなかった）。
- 候補地を知らなければ、未探索のタイルと見えている陸に近い水のタイルへ 1 ターン分だけ進み、毎ターン候補地を探し直す（`AI_seaStartExplore`。BtS の `AI_explore` は何ターンもかかる移動を命じるので、見えた陸を素通りする）。
- 候補地は都市を建てる価値が `AI_getMinFoundValue` を超える見えているタイル（都市のない大陸では沿岸だけ）で、価値はターンのはじめに計算し直す。
- **制覇勝利**: まだ最初の都市を建てていない海で開始したプレイヤーは、都市を持つチームと同じく制覇勝利を妨げる（`CvGame::testVictory`。BtS は都市を持つチームがほかにいなければ成立するので、AI が上陸する前に人間が都市を建てると勝利になった）。
- 乗ったユニットは移動力が残るので 1 ターン目に降ろせる。
- **効かない場合**: 上級スタート（`GAMEOPTION_ADVANCED_START`）、開始位置を決めてあるシナリオ（WB マップでプレイヤーを含むもの）。
- 指導者・文明の志向だけが対象（`TraitGain/RandomBasic`・`ConditionalFreeTraits` で得る志向は初期ユニットの後に付くので効かない）。
- 複数の志向が持つときは番号の小さい志向の船。
- 説明文: `TXT_KEY_TRAIT_SEA_START`（船なしは `TXT_KEY_TRAIT_SEA_START_NO_SHIP`）。
- 説明文の船の名前（2026-12-10。それまでは常に既定のユニット）: 文明の分かる画面（文明選択・文明のページ・ゲーム中）では、その文明のユニット（固有ユニット）。志向のページでは、この志向を `CivilizationInfo/Traits` に持つ文明のユニットがすべて同じならそのユニット、違うときと持つ文明がないときは既定のユニット（`CvGameTextMgrTrait.cpp` の `getTraitHelpUnit`。`CityFoundedUnits` も使う）。
- Python: `CvTraitInfo.isSeaStart()`・`getSeaStartUnitClass()`・`getSeaStartMinLandDistance()`・`getSeaStartMaxLandDistance()`

## `TraitInfo/MapWrap`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-15。`<MapWrap>` の子 `bWrapX`（東西の端をつなぐ）・`bWrapY`（南北の端をつなぐ）・`bMeltIce`（端をつないでいる間、地図の氷を解かす。下の「氷」）。持ち主のユニットだけが端を越える `bOwnerWrapX`・`bOwnerWrapY` は、次の見出し。書いた方向だけ有効（0 にしても、地図スクリプトのつながりを切ることはない。切るのは `bNoWrapX`・`bNoWrapY`）。
- **ゲームの全員に効く**: 地図は志向を持つプレイヤーより先に作られるので、新しい地図を作るとき（`CvMap::reset` の `pInitInfo` なし）に、ゲーム設定の枠（`SS_TAKEN`・`SS_COMPUTER`）の指導者と文明の志向を調べる（`CvGame::isMapWrapInGame`。判定は `isStartingTrait` と同じなので、「文明の志向なし」「指導者の志向なし」のオプションが効く）。持つ枠が 1 つでもあれば、地図スクリプトの設定に加えて、その方向の端がつながる。
- **ゲームの途中で得た志向**（2026-12-15。実験版）: `FreeTraits`・`TraitGain`・`ConditionalFreeTraits` などで志向を得るか失うとき（`CvPlayer::changeFreeTraitCount`）、志向を持つプレイヤーが滅ぶか生き返るとき（`CvPlayer::setAlive`）と、ゲームの開始時（`CvGame::setFinalInitialized`）に、生きているプレイヤーの志向から端のつながりを計算し直す（`CvMap::updateTraitWrap`）。地図を作ったときのつながり（地図スクリプトと最初から持つ志向。`m_bBaseWrapX`・`m_bBaseWrapY` に保存）は残り、その上に、志向を持つ生きているプレイヤーがいる方向の端がつながる。持つプレイヤーがいなくなれば（志向を失うか滅ぶ）、地図を作ったときのつながりに戻る。
  - 切り替え（`CvMap::setWrap`）: 視界をいったん全部外して戻す（`CvTeam::changeExtraWaterSeeFromCount` と同じ形）。都市圏が切り替わる端に届く都市は、市民がタイルを離れ、都市圏の数を数え直してから付け直す（`CvCity::beginMapWrapChange`・`endMapWrapChange`。都市の移動と同じ手順）。
  - 文化圏が切り替わる端に届く都市は、新しいつながりで文化圏を数えてから、古いつながりの文化圏を外す（都市の移動と同じ順なので、両方に入るタイルの持ち主は変わらない）。持ち主が変わるタイルは持ち主の視界を動かすので、視界を戻したあとに行う。
    - つながりがなくなった端の向こうのタイルは、すぐに国境から外れる。
    - 新しくつながった端の向こうのタイルはまだ文化がないので、ターンの終わりに都市が文化を広げたとき（`CvCity::doPlotCulture`）に国境に入る。一度国境だったタイルは文化が残っているので、つなぎ直すとすぐに戻る。
  - そのほかに計算し直すもの: 経路探索の初期化（`CvMap::setup`）、大陸と海の区分（`recalculateAreas`）、山脈（トンネル）、働くタイル、灌漑、産出、交易網、交易路、維持費、近くの都市の商業、建物の大陸の効果を計算し直し、地形を描き直す（`RebuildAllPlots`。ワールドビルダーの `setAllPlotTypes` と同じ）。人間のプレイヤーにメッセージ（`TXT_KEY_MAP_WRAP_X_ON` など）。
  - 氷: `bMeltIce` がなければ、南北をあとからつないでも、最初につながっていなかった地図は北端と南端の海に氷（通行不可）が残る。
  - 描画（exe）: 途中の変更に追従する（2026-12-15 に確認。南北と東西のスクロールが入り切りし、継ぎ目の地形もきれいにつながり、ユニットが端をまたいで行き来できる。exe は `CvMap::isWrapX`・`isWrapY`・`isWrap` を DLL に問い合わせる）。ミニマップは未確認。
- 地図を作るときに効かない場合: シナリオ（WB マップ。地図の端のつながりは地図に保存されている）と、文明か指導者が未決定（ランダム）の枠（地図を作る時点では分からない）。これらのプレイヤーの志向は、ゲームの開始時に、ゲームの途中で得た志向と同じ扱いで端をつなぐ（持つプレイヤーが生きている間。地図スクリプトが北端と南端に置いた氷は残る）。保存したゲームは、保存したときのつながりのまま読み込む。
- つながった端は、エンジンが移動・経路・視界・都市圏・川・周回（`isCircumnavigationMap`）を BtS の東西のつながりと同じに扱う。南北がつながる地図には、地図スクリプトが氷河を置かない（`CvMapGeneratorUtil.py` の `addIceAtPlot`。BtS の仕様）ので、北の雪原と南の雪原が隣り合う。
  - 地図スクリプトの氷（`addIceAtPlot`）: 東西だけつながる地図は、北端と南端の行がすべて氷で、その内側の数行にも極に近いほど高い確率で氷がある（気候の `fRandIceLatitude`）。南北だけつながる地図は東端と西端の列が氷。両方つながる地図には氷がない。どちらもつながらない地図は極の近くの確率の氷だけ。
- **Python から**（2026-12-17。V3 の段階 B）: `CyMap.setExtraWrap(bWrapX, bWrapY, bMeltIce)`・共通関数 `setMapWrap(bWrapX, bWrapY, bMeltIce)`。地図を作ったときのつながりと志向の `MapWrap` に OR で足す（`CvMap::updateTraitWrap`。False にしても、地図や志向がつないだ端は切らない）。`bMeltIce` は端のつながりと関係なく、地図の氷をすべて解かす（志向の `bMeltIce` と違い、つないでいる方向を問わない）。値は `CvMap` に保存（v3 の保存ブロックの `CvMap` の 2）。読むのは `isExtraWrapX()`・`isExtraWrapY()`・`isExtraMeltIce()`。
- **氷（`bMeltIce`）**（2026-12-15）: この志向の `bWrapX`・`bWrapY` が、地図を作ったときにつながっていなかった方向の端をつないでいる間（生きているプレイヤーが持つ間）、地図の氷がすべて解ける（`CvMap::setIceMelted`。`updateTraitWrap` が呼ぶ）。持つプレイヤーがいなくなると、元の場所に氷が戻る。0（書かない）なら氷は変わらない（氷が戻ると船が閉じ込められることがあるので、志向ごとに選べるようにしてある）。
  - 順序: 氷は端をつなぐ前に解け、端のつながりを切ったあとに戻る。メッセージは「つながりました」→「氷が解けました」、「つながりがなくなりました」→「氷が戻りました」→ 船の移動の順。
  - 描画: 端をつないだあと（`setWrap` が地形を作り直したあと）に解かすと、南端の行の氷の絵が画面に残った（データは近海。2026-12-15、ゲームの開始時に南北をつなぐシナリオで確認）。氷の絵（`TILE_ART_TYPE_HALF_TILING`。`CvPlot::updateFeatureSymbol` の `RebuildTileArt`）は、絵を作ったときと同じ端のつながりのうちに消す。端のつながりが変わらずに氷だけが変わるとき（同じ端を `bMeltIce` のない志向もつないでいるとき）は、つないだまま解ける・戻るので、絵が残ることがある（未確認）。
  - 氷は「水上の通れない地形の特徴」（`bImpassable`。BtS では `FEATURE_ICE` だけ）。解かすときに、タイル・地形の特徴・見た目の番号を覚えておき（`m_aiMeltedIcePlots` など。セーブに保存。`CvMap` の `uiFlag` 3）、戻すときにそのタイルへ置き直す。その間に資源・施設・ほかの地形の特徴ができたタイルには戻さない。
  - 地図を作ったときにつながっていた方向だけをつなぐ志向では解けない（新しいゲームで最初から持つ南北の志向は、地図スクリプトが氷を置かないので不要）。シナリオと、ランダムに決まった指導者が持つとき（地図を作ったときはまだ決まっていない）は、持つプレイヤーがいればゲームの開始時に解ける。
  - 氷は交易網を切る（`isTradeNetworkImpassable`）ので、交易網（plot group）を作り直す。大陸と海の区分（area）は氷で変わらない。産出・働くタイル・都市の健康は `CvPlot::setFeatureType` が直す。人間のプレイヤーにメッセージ（`TXT_KEY_MAP_ICE_MELTED`・`TXT_KEY_MAP_ICE_FROZEN`）。
  - **閉じ込められた船**（`rescueIceTrappedUnits`）: 氷が戻ったあと、氷が戻ったタイルがある海（area）で、通れる水のタイルを 8 方向につないだ「部分」を作り、いちばん大きい部分を外の海とする。戻った氷の上にいる船と、外の海から切り離された部分にいる船は、外の海のいちばん近いタイルへ移る（`CvUnit::jumpToNearestValidPlot` と同じ条件。積み荷も一緒。移れるタイルがなければそのまま）。人間のプレイヤーにメッセージ（`TXT_KEY_MAP_ICE_UNIT_MOVED`）。もともと氷で切り離されていた入り江で造った船も外の海へ移る。通れないタイルを通れる船（`canMoveImpassable`）は移さない。
- 説明文: `TXT_KEY_TRAIT_MAP_WRAP_X`・`TXT_KEY_TRAIT_MAP_WRAP_Y`・`TXT_KEY_TRAIT_MAP_MELT_ICE`（`CvGameTextMgrTrait.cpp`）。
- Python は公開していない（`CvTraitInfo::isWrapX()`・`isWrapY()`・`isMeltIce()` は DLL の中だけ）

## `TraitInfo/MapWrap` の `bOwnerWrapX`・`bOwnerWrapY`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-25（国境・都市圏・交易網は 2026-12-26。ユニットの移動・攻撃とあわせてゲーム内で確認）。`<MapWrap>` の子。この志向を持つプレイヤーの**ユニット・都市圏・国境・交易網だけ**が、つながっていない東西の端（`bOwnerWrapX`）・南北の端（`bOwnerWrapY`）を越える（名前は `Units` だが、ユニットに限らない）。始めからつながっている端には何も足さない（普通の円筒の地図では、効くのは `bOwnerWrapY` だけ）。`bWrapX`・`bWrapY` と違い、ほかのプレイヤーには効かない。
- **越えるもの**: 移動と経路、端をまたぐ攻撃・上陸、ユニットの視界、このプレイヤーの画面のスクロールと継ぎ目の地形。このプレイヤーの都市の**都市圏**（市民の配置、産出、資源のないタイルと同じ扱いの衛生・幸福、都市圏の数）と**文化圏**（国境。`iCulture` の施設の文化も）。端の向こうの都市圏のすぐそばには、自分の都市を作れない。このプレイヤーの**交易網**（道路・鉄道・沿岸と海）。端の向こうの資源がつながり、都市どうしの交易路ができる。
- **越えないもの**（このプレイヤーも）: 川による交易のつながり、都市の視界、交易の利益などの距離（首都からの距離の維持費だけは、持ち主は端を越えて数える。2026-12-27。`CvMap::getUnitsPlotDistance`）、大陸と海の区分、航空ユニットの航続距離、端をまたぐ川・囲み・向きの効果。ほかのプレイヤーのユニット・都市圏・文化圏・交易網は、端をまたがない。交易の利益の距離は端を越えずに数える（端の向こうの隣の都市も遠い都市の扱い）。ほかの文明の交易網は端を越えないので、端の向こうでしかつながらない相手とは、資源の取引や交易路が片方だけになることがある（未確認）。
- 仕組み（`CvMapWrap.cpp`）: 地図のデータ（`m_bWrapX`・`m_bWrapY`）は切れたままにし、次の場所だけが端の向こうを見る。
  - `CvMap::updateUnitsWrap`: 生きているプレイヤーの志向から、端を越えるプレイヤーの一覧（`m_abUnitsWrapX`・`m_abUnitsWrapY`）を作り直す。`updateTraitWrap` が呼ぶ（志向の増減、滅亡・復活、ゲームの開始時）。変わるときは、視界をいったん全部外して戻す。一覧はセーブに保存する（`CvMap` のブロックの `uiFlag` 3）。視界の数を、そのときの一覧で数えてあるため。
  - 経路: ユニットの経路探索（`getPathFinder`・`getInterfacePathFinder`）だけに、つながった端を渡す（`CvMap::setup`。1 人でも持っていれば）。持たないプレイヤーの端の 1 歩は `pathValid` で止める（`isEdgeStepBlocked`）。`pathHeuristic` は `getUnitsStepDistance`。
  - 隣かどうか: `CvSelectionGroup::groupAttack`・`groupAmphibMove` は `isUnitsEdgeStep` も見る。向きは `estimateDirection`（`adjustEdgeStep`）。
  - 視界: `CvPlot::changeAdjacentSight` と `canSeeDisplacementPlot` が、ユニットの持ち主の `plotForUnitsINLINE` でタイルを引く。
  - 都市圏と文化圏: 都市からタイルを引くとき（`CvCity::getCityIndexPlot`、文化を広げる `doPlotCulture` など）は、都市の持ち主の `plotCityForUnits`・`plotXYForUnits`。タイルから周りの都市を探すとき（`CvPlot::calculateCulturalOwner` など）は `plotCityForAnyUnits` で探してから、`CvCity::getCityPlotIndex`（`plotCityXY` が持ち主の端を越えて数える）で都市圏かどうかを確かめる。**都市のマスを引く新しいコードは、`plotCity` ではなく `getCityIndexPlot` を使う**。
  - 交易網: `CvPlot::updatePlotGroup` は隣のタイルを持ち主の端の向こうまで見る。交易網の経路探索（`getPlotGroupFinder`）にもつながった端を渡し、持たないプレイヤーは `plotGroupValid` で止める。切り替わるときは `updateSight` の中の `updatePlotGroups` が作り直す。
  - 大陸の区分: 地図の区分は端で切れたままなので、端をまたいで接する区分は同じとみなす（`findAreasAcrossEdges`）。文化が届くかどうか（`isPotentialCityWorkAcrossEdges`）、都市を作れる距離、自分の都市圏のタイルへ行く労働者（`AI_plotValid`・`pathDestValid`）で使う。
  - 志向の増減で切り替わるときは、端に届く都市の市民と都市圏の数、文化圏の数を付け直す（`updateUnitsWrap`。`setWrap` と同じ形）。新しく越えた先のタイルは、ターンの終わりに都市が文化を広げたときに国境に入る。国境の線は地形と一緒に描き直す（`CultureBorders_DIRTY_BIT`）。
  - 画面: exe が呼ぶ `CvMap::isWrapX`・`isWrapY`・`isWrap`・`plot`・`pointToPlot` は、見ているプレイヤー（`getActivePlayer`）が越える端をつながっていると答える。**DLL の中のコードは `isWrapXINLINE`・`plotINLINE` などを使う**（INLINE でない方は人ごとに答えが違うので、ゲーム状態に使うと OOS になる）。見ているプレイヤーが変わるとき（`CvGame::setActivePlayer`）は `updateViewWrap` が地形を描き直す。
  - 端がつながっていない画面では、端をまたいだユニットは滑らずに移る（`isEdgeStepOffView`）。AI が端をまたいで攻撃する戦闘は、アニメーションを出さない（`CvUnit::isCombatVisible`）。
- 氷: 円筒の地図の北端と南端の海は、地図スクリプトがすべて氷にする。船が越えるには、氷に入れる昇進（`PromotionInfo/Movement/ImpassablePlotPassages`）を `FreePromotionSets` で配る。`bMeltIce` は `bWrapX`・`bWrapY` にだけ効く。
- AI: 船は、経路が端を越える目標も選ぶ。陸のユニットは、自分の都市圏のタイル（労働者の改善）のほかは、端の向こうを別の大陸とみなして目標にしないことが多い。ほかの文明の AI は、端の向こうの敵を近くの危険に数えない。
- 説明文: `TXT_KEY_TRAIT_MAP_UNITS_WRAP_X`・`TXT_KEY_TRAIT_MAP_UNITS_WRAP_Y`。
- Python は公開していない（`CyMap.isWrapX()`・`isWrapY()` は地図のつながりを答え、このタグでは変わらない）

## `TraitInfo/MapWrap` の `bNoWrapX`・`bNoWrapY`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-27。端がつながったシナリオで確認（2026-12-29、自動テストの `worldEdges`。初めからいるとき・途中で参加したとき・ロードのあと・滅んだあと。地図スクリプトの地図は、同じ日にユーザーがジウスドラで確認）。`<MapWrap>` の子。東西の端（`bNoWrapX`）・南北の端（`bNoWrapY`）を、ゲームの全員に対して切る。`bOwnerWrapX`・`bOwnerWrapY` と合わせて「持ち主だけが端を越える世界」にする（ディルムンの岸）。
- 地図を作るとき（`CvMap::applyTraitMapWrap`）: 志向を持つ指導者がいれば、地図スクリプトより優先してつながりを切り、初めからつながらない地図を作らせる。
- ゲームの開始時と志向の増減（`CvMap::updateTraitWrap`）: 生きているプレイヤーが持てば、`m_bBaseWrapX`・`m_bBaseWrapY` を false にする（指導者がランダムの枠とシナリオはここで切る）。保存される値なので、持ち主が滅んでも志向を失っても、つながりは戻らない。
- `bWrapX`・`bWrapY` の志向と Python の `setExtraWrap` は、切った地図の上につなぐ（そちらが勝つ）。
- 通知（`CvMap::addNoWrapMessages`。`CvGame::update` の `getTurnSlice() == 0` から）: ゲームの開始直後に、端を越えられない人間のプレイヤーへ `TXT_KEY_MAP_NOT_CONNECTED`（片方だけなら `_X`・`_Y`。`%s1` 端を切った指導者、`%s2` その志向）。`forceGameOption` の通知と同じ形で、緑のメッセージ（画面とイベントログ）と「OK」のポップアップ（`BUTTONPOPUP_TEXT`）の両方で知らせる（2026-12-29 から。それまでは水色のメッセージだけで、見落としやすかった）。開始時に切ったときは「つながりがなくなりました」を出さない。
- 東西も南北もつながらない地図では、世界一周（`isCircumnavigationMap`）はない（`bOwnerWrapX`・`bOwnerWrapY` の持ち主にもない。地図のデータは切れたまま）。片方の向きがつながっていれば、その向きで判定する（列か行のすべてに、明らかなタイルが 1 つ以上）。

## `TraitInfo/bImprovementUpgradeUnworked`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-23。
- その志向を持つプレイヤーの文化圏（タイルの所有者がそのプレイヤー）の施設は、市民を配置していなくても毎ターン成長する（小屋 → 集落 → 村 → 町など、`ImprovementUpgrade` のある施設）。
- 都市圏の外のタイルも含む。
- 速度は BtS と同じ `CvPlayer::getImprovementUpgradeRate`（`iImprovementUpgradeRateModifier` も効く）。
- 配置されていないタイルは `CvPlot::doTurn` で進め、配置されているタイルは BtS どおり `CvCity::doTurn` で進める（その都市が暴動中なら進まない）。
- 説明文 `TXT_KEY_TRAIT_IMPROVEMENT_UPGRADE_UNWORKED`。
- Python: `CyPlayer.isImprovementUpgradeUnworked()`、`CvTraitInfo.isImprovementUpgradeUnworked()`

## `TraitInfo/TerritoryRoutes`

- ファイル: `CIV4TraitInfos.xml`
- `<TerritoryRoute>`（`TerrainType` + `RouteType`）を何個でも書ける（2026-11-28。ワイナ・カパックのインカ道）。
- その地形のタイルがそのプレイヤーの領土になったとき（都市の建設・文化圏の拡大・征服・取引）、1 回だけその道を敷く（`CvPlot::setOwner`）。
- 技術は要らない。よりよい道（`iValue`）がすでにあればそのまま。略奪された道は直さない。
- 丘陵は `TERRAIN_HILL` と下の地形の両方、山岳は `TERRAIN_PEAK` として数える（`CvPlayer::getTerritoryRouteType`）。
- 道の種類は志向より後に読み込まれるので、`readPass3()` で番号に変える。
- 説明文 `TXT_KEY_TRAIT_TERRITORY_ROUTES`（「領土になったタイルに道路を敷く: 丘陵」）。
- Python は `CvTraitInfo.getTerritoryRouteType(iTerrain)`

## `TraitInfo/FeatureEffects/Conversions`

- ファイル: `CIV4TraitInfos.xml`
- `<FeatureConversion>`（`FeatureType` + `ConvertFeatureType` + `iConversionChance`）を何個でも書ける（2026-11-28。スーリヤヴァルマン2世の森のジャングル化）。
- そのプレイヤーの領土で、毎ターン、その地形の特徴のタイルが `iConversionChance`（1/10000）の確率で別の特徴になる（`CvPlot::doFeature`。乱数は `getSorenRandNum`）。
- 変わらないタイル: 変わる先の特徴を置けない地形（`isTerrain`・`bNoCoast`・`bNoRiver`）、山岳、都市、元の特徴を条件にする施設（`getFeatureMakesValid`。森の製材所など）があるタイル。
- 志向の値の合計（`CvPlayer::getFeatureConversionChance`）。
- 説明文 `TXT_KEY_TRAIT_FEATURE_CONVERSION`（「毎ターン、自国の領土の森が 1% の確率でジャングルになる」）。
- Python は `CvTraitInfo.getNumFeatureConversions()`・`getFeatureConversionFrom(i)`・`getFeatureConversionTo(i)`・`getFeatureConversionChance(i)`
