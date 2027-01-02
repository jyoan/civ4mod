# 検証用データ（社会制度・建物・技術・施設・ユニット・昇進・呪文など）

文明・指導者・志向は `docs/test-data.md`。


## `CIVIC_TEST`（検証用社会制度）

- 複製元: 専制政治
- 政治の区分。
- 前提技術なし・無政府期間 0・維持費なし・AI 評価 -10000。
- 白兵戦に経験値 +1・生産 +10%・アップグレード割引 25%、弓兵に領土外アップグレード（敵国の領土を除く）。
- 前提の志向 `TRAIT_TEST`。
- 採用している間、金融志向を得る（`FreeTraits`。検証用志向に金融志向はない）。
- 怒っている市民 1 人につき商業 +1（`AngryYieldChanges`）、不衛生 1 につき文化 +1（`UnhealthyCommerceChanges`）。
- 採用すると首都に労働者（`PyOnAdopt`）、やめると資金 +20（`PyOnRevoke`）
- 採用している間、検証用志向（大躍進）も得る（`FreeTraits`）。
- 採用している間、決議とスパイによる社会制度の強制を受けない（`bNoForcedCivics`）
- 採用している間、検証用志向（能力）も得る（`FreeTraits`）。
- 採用している間、検証用志向（建物の効果）も得る（`FreeTraits`）。

## `CIVIC_TEST_DESPOTISM`・`CIVIC_TEST_HEREDITARY_RULE`（検証用専制政治・検証用世襲統治）

- 複製元: 専制政治・世襲統治
- 前提の志向 `TRAIT_TEST`、`ReplacedCivic` が元の社会制度。
- 健康 +1 のほかは元と同じ。
- 専制政治の方は技術なしで初期の社会制度の置換を、世襲統治の方は技術（君主政治）のある置換を確かめる

## `CIVIC_TEST_NO_FORCED`（検証用社会制度（強制なし））

- 複製元: 地方分権
- 前提の志向 `TRAIT_TEST_AI`（検証用 AI 文明）、`ReplacedCivic` が地方分権。
- 検証用 AI 文明は最初からこれを採用する（初期の社会制度の置換）。
- `bNoForcedCivics` のほかは地方分権と同じ。
- 人間のスパイが検証用 AI 文明に体制変革を使えないことを確かめる

## `CIVIC_TEST_SAKOKU`（検証用社会制度（鎖国））

- 複製元: 重商主義
- 前提の志向 `TRAIT_TEST`（検証用文明）、技術なし、`ReplacedCivic` が重商主義。
- `bClosedBorders`・`bHiddenTerritory` のほかは重商主義と同じ。
- 検証用志向（遊牧）`TRAIT_TEST_NOMAD` を持つと採用できない（`DisableTraits`。2026-12-08）。社会制度の画面から消えて重商主義が出る（重商主義を置き換えるため）。志向の側の旧タグ `ForbiddenCivics`（`TRAIT_TEST_OLD_CITY_TAGS`。2026-12-10）は v3 で削除した。
- 確かめること: 採用で国内の他国のユニットが押し出される、相互通行の相手のユニットが入れない（戦争中・スパイ・私掠船は入れる）、AI 側から見て国土が未探索に戻る（`CyMap().plot(x, y).isRevealed(iTeam, False)` で確かめる）、人工衛星を持つ AI には戻らない

## 削除した検証用社会制度

- 2026-12-26。借金と海の都市は、実在の指導者（ウィリアム3世・マウイ）で確認できたので削除した: `CIVIC_TEST_DEBT`・`CIVIC_TEST_SEA_CITIES`。志向（`TRAIT_TEST_DEBT`・`TRAIT_TEST_SEA_CITIES`）は残してある。戻すときは git の履歴（`3efbbd2b` の `CIV4CivicInfos.xml` と `CIV4GameText_TraitWorkshop_Test.xml`）から。
- 2026-12-12。社会制度の画面が長くなったので、確認が終わったものを削除した: `CIVIC_TEST_RELIGION_RULES`・`CIVIC_TEST_FEATURE_ROUTES`・`CIVIC_TEST_ONE_CITY`・`CIVIC_TEST_EXCOMMUNICATION`（2026-12-13 に戻した）・`CIVIC_TEST_CITY_EFFECTS`・`CIVIC_TEST_OLD_CITY_TAGS`・`CIVIC_TEST_CITY_CONDITIONS`・`CIVIC_TEST_MORE_CITY_EFFECTS`・`CIVIC_TEST_FIELD_FORT`・`CIVIC_TEST_AQUEDUCT`・`CIVIC_TEST_TECH_GAP`・`CIVIC_TEST_SPACE`・`CIVIC_TEST_UPGRADE`・`CIVIC_TEST_BARBARIAN_PEACE`・`CIVIC_TEST_EVENT_TEXTS`。
- これらが配っていた志向（`TRAIT_TEST_*`）は残してある。もう一度確かめるときは、git の履歴（`cf255a6` の `CIV4CivicInfos.xml` と `CIV4GameText_ClaudeSample_Test.xml`）から戻す。

## `CIVIC_TEST_BARBARIAN_PACT`（検証用社会制度（蛮族同盟））

- 2026-12-12。複製元: 検証用社会制度（アップグレード）（前提の志向も区分も同じ。アイコンは言論の自由）
- 採用している間は `FreeTraits` で `TRAIT_TEST_BARBARIAN_PACT` を得る（`docs/test-data.md`）。

## `CIVIC_TEST_UNIT_UPKEEP`（検証用社会制度（維持費））

- 2026-12-12。複製元: 検証用社会制度（蛮族の平和）
- 採用している間は `FreeTraits` で `TRAIT_TEST_UNIT_UPKEEP` を得る（`docs/test-data.md`）。

## `CIVIC_TEST_STORY_EVENTS`（検証用社会制度（連続イベント））

- 2026-12-12。複製元: 検証用社会制度（維持費）
- 採用している間は `FreeTraits` で `TRAIT_TEST_STORY_EVENTS` を得る（`docs/test-data.md`）。

## `CIVIC_TEST_UNKNOWN_TECH`（検証用社会制度（未知の技術））

- 2026-12-13。複製元: 検証用社会制度（連続イベント）
- 採用している間は `FreeTraits` で `TRAIT_TEST_UNKNOWN_TECH` を得る（`docs/test-data.md`）。

## `CIVIC_TEST_SHIPWRECK`（検証用社会制度（漂着））

- 2026-12-13。複製元: 検証用社会制度（未知の技術）
- 採用している間は `FreeTraits` で `TRAIT_TEST_SHIPWRECK` を得る（`docs/test-data.md`）。

## `CIVIC_TEST_LEND_LEASE_RULES`（検証用社会制度（レンドリースの条件））

- 2026-12-13。複製元: 検証用社会制度（漂着）。ボタンは重商主義
- 採用している間は `FreeTraits` で `TRAIT_TEST_LEND_LEASE_RULES` を得る（`docs/test-data.md`）。

## `CIVIC_TEST_IGNORE_TECH_PREREQS`（検証用社会制度（前提技術なし））

- 2026-12-13。複製元: 検証用社会制度（レンドリースの条件）。ボタンは言論の自由
- 採用している間は `FreeTraits` で `TRAIT_TEST_IGNORE_TECH_PREREQS` を得る（`docs/test-data.md`）。

## `BUILDING_TEST` / `BUILDINGCLASS_TEST`（検証用建物）

- 複製元: 兵舎
- 前提技術なし・元の効果（攻撃志向の生産 2 倍、陸上ユニット経験値 +3）は削除・AI 評価 -10000。
- 騎乗に領土外アップグレード。
- 前提の志向 `TRAIT_TEST`。
- 5 ターンごとに都市の文化 +10（`PyOnBeginTurn`: `isEveryTurns(5) and addCulture(pCity, 10)`）

## `BUILDING_TEST_RADIUS` / `BUILDINGCLASS_TEST_RADIUS`（検証用建物（都市圏））

- 複製元: 検証用建物
- `iPlotRadius` 3（文化レベル未熟以上で）。
- 前提の志向 `TRAIT_TEST`（2026-11-29 から。AI に作らせないため。ほかの文明で確かめるときは、ワールドビルダーで検証用技術を与える）・費用 20。
- 検証用文明は志向で半径 3 になるので、建物の効果は他の文明（日本など）で確かめていた（確認済み）。確かめ直すときは、一時的に前提の志向を外す

## `BUILDING_TEST_CITY` / `BUILDINGCLASS_TEST_CITY`（検証用建物（新しい都市））

- 複製元: 検証用建物（都市圏）
- 都市圏の半径の代わりに、新しい都市の人口 +2・新しい都市に国教・占領した都市の反乱期間 +100%。
- 前提の志向 `TRAIT_TEST`（2026-11-29 から。AI に作らせないため。ほかの文明で確かめるときは、ワールドビルダーで検証用技術を与える）・費用 20。
- 新しい都市は文化レベル発展途上から。
- 志向と合わせると、検証用文明の新しい都市は人口 4（1 + 志向 1 + 建物 2）、反乱期間は +50%（-50 + 100）、文化レベルは発展途上（志向の未熟より高い方）。
- 2026-12-25 から: 占領した都市の反乱期間を、この建物のある都市 1 つにつき -25%（`iOccupationTimeModifierPerCity`）。検証用文明では、1 都市で +25%、2 都市で ±0%、3 都市で -25%。`CyPlayer.getOccupationTimeModifier()` でも見られる。
- 陳腐化していないものをどこかの都市に持つ間、博愛志向を得る（`FreeTraits`）。
- 世界遺産の数に比例する効果: この都市の世界遺産 1 つにつき商業 +4・金 +1、所有する世界遺産 1 つにつき生産 +1・文化 +1

## `BUILDING_TEST_GREAT_PEOPLE` / `BUILDINGCLASS_TEST_GREAT_PEOPLE`（検証用建物（偉人））

- 複製元: 検証用建物（新しい都市）
- 新しい都市の効果の代わりに、前提「定住した偉大な商人 1 人 と 偉大な芸術家 1 人」（`PrereqAndSettledSpecialists`）と「定住した偉大な科学者 1 人 または 偉大な技術者 2 人」（`PrereqOrSettledSpecialists`）。
- 効果はない。
- 前提の志向 `TRAIT_TEST`（2026-11-29 から。AI に作らせないため。ほかの文明で確かめるときは、ワールドビルダーで検証用技術を与える）・費用 20。
- 偉人はワールドビルダーで置いて定住させる

## `BUILDING_TEST_PREREQ` / `BUILDINGCLASS_TEST_PREREQ`（検証用建物（前提））

- 複製元: 検証用建物（偉人）
- 偉人の前提の代わりに、前提「兵舎 または 穀物庫」（`PrereqOrBuildingClasses`）、「検証用建物（都市圏）がない」（`PrereqNotInCityBuildingClasses`）、人口 3 以上（`CityPrereqs/iPopulation`）、文化レベル未熟以上（`CityPrereqs/CultureLevel`）。
- 効果はない。
- 前提の志向 `TRAIT_TEST`（2026-11-29 から。AI に作らせないため。ほかの文明で確かめるときは、ワールドビルダーで検証用技術を与える）・費用 20。
- 兵舎と検証用建物（都市圏）は技術なしで建てられる

## `BUILDING_TEST_PREREQ_PLOT` / `BUILDINGCLASS_TEST_PREREQ_PLOT`（検証用建物（都市圏の前提））

- 複製元: 検証用建物（前提）
- 前提の代わりに、都市圏に「丘陵 または 山岳」（`CityPrereqs/OrTerrains`）、「森 または ジャングル」（`CityPrereqs/OrFeatures`）、「鉄 または 銅」（`CityPrereqs/RawVicinityBonuses`）、「開発済みの鉄 または 銅」（`CityPrereqs/VicinityBonuses`）、「農場 または 小屋」（`CityPrereqs/OrImprovements`）。
- はじめの 3 つを満たすまで一覧に出ず、残り 2 つを満たすまで灰色。
- 効果はない。
- 前提の志向 `TRAIT_TEST`（2026-11-29 から。AI に作らせないため。ほかの文明で確かめるときは、ワールドビルダーで検証用技術を与える）・費用 20。
- タイルと資源はワールドビルダーで置く

## `BUILDING_TEST_PREREQ_CIVIC` / `BUILDINGCLASS_TEST_PREREQ_CIVIC`（検証用建物（社会制度の前提））

- 複製元: 検証用建物（前提）
- 前提の代わりに、「原始部族社会 と 精霊崇拝」（`PrereqAndCivics`。初期の社会制度なので最初は満たす）と「世襲統治 または 検証用社会制度」（`PrereqOrCivics`）。
- 効果はない。
- 前提の志向 `TRAIT_TEST`（2026-11-29 から。AI に作らせないため。ほかの文明で確かめるときは、ワールドビルダーで検証用技術を与える）・費用 20。
- 検証用文明なら検証用社会制度を技術なしで採用できる

## `BUILDING_TEST_GROWTH` / `BUILDINGCLASS_TEST_GROWTH`（検証用建物（成長））

- 複製元: 検証用建物（前提）
- 前提の建物などはない。前提の志向 `TRAIT_TEST`（2026-11-29 から。AI に作らせないため。ほかの文明で確かめるときは、ワールドビルダーで検証用技術を与える）・費用 20。
- 技術で伸びる効果: `TECH_POTTERY` で金 +2・研究 +1、`TECH_MINING` で生産 +2、`TECH_MYSTICISM` で幸福 +2、`TECH_MASONRY` で不幸 +1（幸福 -1）、`TECH_HUNTING` で衛生 +2、`TECH_THE_WHEEL` で不衛生 +1（衛生 -1）、`TECH_WRITING` で科学者の枠 +1。
- 完成すると資金 +30（`PyOnBuilt`: `gainGold(pPlayer, 30)`）

## `BUILDING_TEST_GROWTH_BONUS` / `BUILDINGCLASS_TEST_GROWTH_BONUS`（検証用建物（資源で成長））

- 複製元: 検証用建物（成長）
- 前提の志向 `TRAIT_TEST`（2026-11-29 から。AI に作らせないため。ほかの文明で確かめるときは、ワールドビルダーで検証用技術を与える）・費用 20。
- 銅を使えると金 +2（`BonusCommerceChanges`）、鉄を使えると生産 +1（`BonusYieldChanges`）、都市圏に鉄が開発済みなら食料 +2（`VicinityBonusYieldChanges`）。
- 鉄の鉱山を道路でつながないと、都市圏の分だけが効く

## `BUILDING_TEST_GROWTH_POP` / `BUILDINGCLASS_TEST_GROWTH_POP`（検証用建物（人口で成長））

- 複製元: 検証用建物（成長）
- 前提の志向 `TRAIT_TEST`（2026-11-29 から。AI に作らせないため。ほかの文明で確かめるときは、ワールドビルダーで検証用技術を与える）・費用 20。
- 人口 2 につき幸福 +1（`iHappinessPercentPerPopulation` 50）、人口 4 につき不衛生 +1（`iHealthPercentPerPopulation` -25）

## `BUILDING_TEST_GROWTH_GLOBAL` / `BUILDINGCLASS_TEST_GROWTH_GLOBAL`（検証用建物（全都市の商業））

- 複製元: 検証用建物（成長）
- 前提の志向 `TRAIT_TEST`（2026-11-29 から。AI に作らせないため。ほかの文明で確かめるときは、ワールドビルダーで検証用技術を与える）・費用 20。
- 持つ間、全都市の兵舎 1 つにつき金 +1、検証用建物（都市圏）1 つにつき研究 +2（`GlobalBuildingExtraCommerces`）。
- 都市圏の森林のタイルの生産 +2、ジャングルのタイルの食料 +1・商業 +3（`FeatureYieldChanges`。2026-12-24）。森を切るとそのタイルの分が消える。
- `TECH_WRITING` で陳腐化する（陳腐化で効果が消えることの確認用）

## `BUILDING_TEST_MISERY` / `BUILDINGCLASS_TEST_MISERY`（検証用建物（怒りの恩恵））

- 複製元: 検証用建物（全都市の商業）
- 前提の志向 `TRAIT_TEST`（2026-11-29 から。AI に作らせないため。ほかの文明で確かめるときは、ワールドビルダーで検証用技術を与える）・費用 20。
- 怒っている市民 1 人につき生産 +1（`AngryYieldChanges`）、不衛生 1 につき金 +2（`UnhealthyCommerceChanges`）

## `BUILDING_TEST_GRANARY`（検証用穀物庫）

- 複製元: 穀物庫
- クラスは穀物庫のまま。
- 前提の志向 `TRAIT_TEST`（2026-11-29 から）。
- 費用 30。
- 検証用志向の固有建造物
- 無料ユニット維持枠 +2（`iBaseFreeUnits`）

## `TECH_TEST`（検証用技術）

- 複製元: 神秘主義
- 技術ツリーの 1 列目の空き（`iGridX` 1・`iGridY` 9）。
- 前提なし・費用 10・古代。
- 研究できない（`bDisable`。2026-11-29 から。蛮族が自動で得たり、ワールドビルダーの時代ごとの付与に入ったりしないように）・交換できない・小屋から出ない（`bTrade` / `bGoodyTech` 0）・AI 評価 -10000。
- 途中の時代から始めても与えられない（2026-12-10。それまでは古典以降から始めると全文明と蛮族が得て、検証用志向が付いていた。`CvGame::isStartEraTech`）。
- 与えるときはワールドビルダーで 1 つずつ選ぶ
- チームが持つ間、検証用志向を得る（`FreeTraits`）。
- 日本などに与えると検証用志向の効果がすべて付く（検証用文明は元から持つので変わらない）。
- 得ると資金 +20、最初に得たチームなら +50（`PyOnDiscovered`: `gainGold(pPlayer, 20 + 30 * bFirst)`）

## `TECH_TEST_DIPLOMACY`（検証用技術（外交））

- 複製元: 検証用技術
- 研究できない（`bDisable`）・交換できない・小屋から出ない。
- 地図・技術・資金・国境開放・防衛協定・永久同盟・属国の取引を解禁（`bMapTrading` など 7 個）。
- 技術ツリーの `iGridX` 2・`iGridY` 15。
- 検証用文明（`FreeTechs`）と検証用 AI 文明（`TRAIT_TEST_AI` の `FreeTechs`）が開始時に持つ。
- 取引の解禁はどちらかのチームが持てばよいが、属国は宗主国の側が持つ必要がある（`CvPlayer::canTradeItem`）。
- 永久同盟はゲームオプション「永久同盟」が必要

## `TECH_TEST_NOMAD_SETTLED`・`_AFTER`（検証用技術（定住）・検証用技術（定住の次））

- 複製元: 検証用技術。こちらは研究・交換ができ、小屋からも出る（費用 30・古代・AI 評価 0。`FreeTraits` と `PyOnDiscovered` なし）
- 2026-12-08。`TechInfo/DisableTraits` の確認用。技術ツリーの `iGridX` 1・2、`iGridY` 17。
- 定住: 検証用志向（遊牧）`TRAIT_TEST_NOMAD` を持つと存在しない（`DisableTraits`）。
- 定住の次: 定住が前提（`AndPreReqs`）

## `IMPROVEMENT_TEST_TERRACE`（検証用施設（棚田））

- 複製元: 農場
- 隣接する山岳 1 つにつき食料 +1・生産 +1（`AdjacentPeakYieldChanges`）。
- 隣接する棚田 1 つにつき商業 +1、隣接するコテージ（集落・村・町も）1 つにつき食料 +1（`AdjacentImprovementYieldChanges`）、隣接する森 1 つにつき生産 +1（`AdjacentFeatureYieldChanges`）。
- 隣接する山岳のタイルに食料 +1（`AdjacentPlotYieldChanges`。2026-12-11）。山岳を働かせるには、検証用志向などで山岳に産出を付ける。
- 作業は `BUILD_TEST_TERRACE`

## `IMPROVEMENT_TEST_FARM`（検証用施設（強化農場））

- 複製元: 農場
- 灌漑で食料 +2（農場は +1）。
- ほかは農場と同じ。
- `ReplacedImprovement` が農場なので、検証用志向の「農場に生産 +1」を受ける

## `IMPROVEMENT_TEST_TUNNEL`（検証用施設（トンネル））

- 複製元: 検証用施設（棚田）
- 山岳だけに作れる（`TerrainMakesValids`）。
- `bMakesPassable` 1、`iPassageMoveCost` 1。
- 産出なし。
- 作業は `BUILD_TEST_TUNNEL`

## `IMPROVEMENT_TEST_RANGE_TUNNEL`（検証用施設（山脈のトンネル））

- 2026-12-11。複製元: 検証用施設（トンネル）
- 山岳だけに作れる。`bTunnel` 1。産出なし。
- 作業は `BUILD_TEST_RANGE_TUNNEL`

## `IMPROVEMENT_TEST_POLDER`（検証用施設（ポルダー））

- 複製元: 検証用施設（トンネル）
- 湖と沿岸（`bWater` 1、`TerrainMakesValids` が `TERRAIN_COAST`）。
- `bMakesPassable` 1。
- 食料 +2・生産 +1。
- 見た目は漁船。
- 作業は `BUILD_TEST_POLDER`

## `IMPROVEMENT_TEST_LAKE`（検証用施設（湖））

- 複製元: 検証用施設（ポルダー）（2026-12-25）
- 湖だけに作れる（`bRequiresLake` 1。海の沿岸では作業のボタンが出ない）。資源の項目はなし。
- 完成した施設の上から隣の湖に入って、湖の中ほどのタイルにも作れる。
- 作業は `BUILD_TEST_LAKE`

## `IMPROVEMENT_TEST_CIV`（検証用施設（文明））

- 複製元: 検証用施設（棚田）
- 効果は棚田と同じ（隣接の産出は書いていない）。
- 同じ施設と隣接できない（`iUniqueRange` 1）、1 つの都市圏に 2 つまで（`iMaxPerCity`）、自国の領土に 3 つまで（`iMaxPerPlayer`）。
- 作業は `BUILD_TEST_CIV`

## `IMPROVEMENT_TEST_FORT`（検証用砦）

- 複製元: 砦
- 効果は砦と同じ。
- 2 タイル以内の自チームのユニットの回復 +20%・防御 +25%（`iRange` 2、`iHealRateChange`・`iRangeDefenseModifier`）、持ち主の視界 +2（`iPlotVisibilityChange`。このタイルから 3 タイル先まで）。
- 2 タイル以内の各タイルに持ち主の文化 +10/ターン、そこまで国境が広がる（`iCulture`・`iCultureRange`）。
- `ReplacedImprovement` が砦。
- 作業は `BUILD_TEST_CIV_FORT`

## `IMPROVEMENT_TEST_FIELD_FORT`（検証用の陣城）

- 複製元: 検証用砦（2026-12-10）
- `bEnemyTerritory` 1、防御 +35%、上のユニットの回復 +15%（`iHealRateChange`。範囲なし）。視界・文化・`ReplacedImprovement` はなし。
- 作業は `BUILD_TEST_FIELD_FORT`

## `IMPROVEMENT_TEST_LANDMARK`・`IMPROVEMENT_TEST_WONDER`・`IMPROVEMENT_TEST_PEAK_WONDER`（検証用名所・検証用自然遺産・検証用名峰）

- 複製元: 検証用施設（トンネル）
- どれも `iUniqueChance` 100、`bPermanent` 1。
- どれも `PrereqOrTraits` `TRAIT_TEST`（2026-11-29 から）: 検証用文明がゲームにいるときだけ配置される。いないゲーム（better_trait_mod のふつうのゲームなど）には出ない
- 名所は草原と平原で食料 +2・商業 +3（砦の見た目）。
- 自然遺産は草原と平原で `bImpassable`、生産 +2・商業 +4（風車の見た目）。
- 名峰は山岳で商業 +6（水車の見た目）

## `IMPROVEMENT_TEST_NOMAD_FARM`・`_MINE`・`_LUMBERMILL`（検証用施設（焼畑）・検証用施設（露天掘り）・検証用施設（皆伐））

- 複製元: 農場・鉱山・製材所
- 2026-12-08。`Transform` の確認用。`ReplacedImprovement` がそれぞれの複製元。
- どれも市民が 3 ターン働くと変化する（`iTurns` 3）。地形は草原 → 平原、平原 → 砂漠、ツンドラ → 氷原（`TerrainChanges`）。
- 焼畑: 同じ施設に戻る（ループ）、`bAbsorbBonus`。
- 露天掘り: `NONE`（なくなる）、`bAbsorbBonus`、丘陵 → 平地。
- 皆伐: 露天掘りになる、森 → `NONE`、平地 → 丘陵

## シナリオ `Claude_Test_Walls`（辺の壁の見た目）

- 検証用の施設・資源はない。壁の見た目の資源 `BONUS_EDGE_WALL_<部品>`（63 個）はモジュール `Assets\Modules\EdgeWalls` にあり、検証用データではない（仕様は `docs/tags/trait-hooks.md` の「`raiseLabyrinth`」）。長城の絵で見るときは、配置先の ini の `ModularLoading = 1` にしてキャッシュを消す（線で見るときは 0）
- 作業はない。ワールドビルダーで置くか、シナリオ `Claude_Test_Walls`（`tools\make_wall_test_map.py`）で見る。シナリオは壁を辺で決め、各タイルに DLL と同じ規則の部品（`CvPlot::getEdgeWallPicture`）を置く（壁のないタイルが隣の資源のタイルの辺や角の塔を描くことがある）。シナリオには、辺の 15 通りを 1 つずつ（北の 2 行）、角でつながる形（2×2 の囲い・曲がり角・T 字・十字・階段）、平地の列、丘陵と平地の列、丘陵を含む囲い、改良した資源（トウモロコシの農場・絹の農園・豚の牧草地・丘陵の鉄の鉱山）の 4 辺（隣のタイルが描く。南西の角の塔は南西のタイルが北東の角の塔 `U` として描く）がある。一番下の行（y 1）は壁を資源として置き、施設（農場・小屋・丘陵の鉱山・丘陵の風車・砦・なし）と並べる。その右に、資源の北の辺（農場）と施設の北の辺（草原）を隣り合わせる

## `BONUS_TEST`（検証用資源）

- 複製元: 銀
- 前提の志向 `TRAIT_TEST`。
- 平地の草原と平原。
- 技術なし。
- `iPlacementOrder` 7、`iTilesPer` 16、`bNormalize` 0。
- 検証用施設（棚田）で幸福 +1 の資源として得られ、商業 +2。
- マナ資源の効果（累積 `bModifierPerBonus`）: 持つ都市の生産 +10%・研究 +10%、偉人ポイント +10%、維持費 -10%、作ったユニットに戦闘力Ⅰ（`FreePromotion`）、首都が持つと自国の領土での回復 +10%・敵の回復 -10%・施設で資源が見つかる確率 +100%。
- 幸福 +1 も持つ数だけ重なる

## `BONUS_TEST_WANDER`（検証用資源（移動））

- 複製元: 馬（グラフィック）
- 前提の志向 `TRAIT_TEST`。技術なし（最初から見える）。
- 平地の草原・平原・ツンドラ。
- `iPlacementOrder` 7、`iTilesPer` 32。商業 +1。
- 毎ターン、3 タイル以内に移動する（`Wander` の `iTurns` 1、`iRange` 3）。
- 検証用志向を持つ文明の文化圏に入るか、そのユニットが同じタイルにいると止まり、馬に変わる（`SettleBonus`・`bStopTerritory`・`bStopUnit`）

## `BUILD_TEST_FARM`（検証用施設（強化農場）の建設）

- 複製元: 農場の建設
- 前提の志向 `TRAIT_TEST`、`ReplacedBuild` が農場の建設（置換のパターン）。
- 検証用志向を持つと農場の建設の代わりに出る。
- 前提技術は農業のまま

## `BUILD_TEST_TERRACE`（検証用施設（棚田）の建設）

- 複製元: 農場の建設
- 前提の志向 `TRAIT_TEST`、`UnitsFromBuild` が農場の建設（新規のパターン。労働者の `Builds` は書き換えていない）。
- 前提技術なし、ホットキーなし
- 検証用志向（遊牧）`TRAIT_TEST_NOMAD` を持つとできない（`DisableTraits`。2026-12-08）

## `BUILD_TEST_TUNNEL`（検証用施設（トンネル）の建設）

- 複製元: 検証用施設（棚田）の建設
- 前提の志向 `TRAIT_TEST`、`UnitsFromBuild` が農場の建設（前提技術なし）

## `BUILD_TEST_RANGE_TUNNEL`（検証用施設（山脈のトンネル）の建設）

- 2026-12-11。複製元: 検証用施設（トンネル）の建設
- 前提の志向 `TRAIT_TEST`、`UnitsFromBuild` が農場の建設（前提技術なし）
- `bFromAdjacentPlot` 1（隣のタイルを選んで作る）

## `BUILD_TEST_POLDER`（検証用施設（ポルダー）の建設）

- 複製元: 検証用施設（トンネル）の建設
- 前提の志向 `TRAIT_TEST`、`UnitsFromBuild` が農場の建設（前提技術なし）

## `BUILD_TEST_LAKE`（検証用施設（湖）の建設）

- 複製元: 検証用施設（ポルダー）の建設（2026-12-25）
- 前提の志向 `TRAIT_TEST`、`UnitsFromBuild` が農場の建設（前提技術なし）

## `BUILD_TEST_CIV`（検証用施設（文明）の建設）

- 複製元: 検証用施設（棚田）の建設
- 前提の志向なし。
- `CIVILIZATION_TEST` の `UniqueBuilds` にだけ書いてある（文明から設定する新規のパターン）。
- `UnitsFromBuild` が農場の建設（前提技術なし）

## `BUILD_TEST_CIV_FORT`（検証用砦の建設）

- 複製元: 砦の建設
- 前提の志向なし。
- `CIVILIZATION_TEST` の `UniqueBuilds` にだけ書いてある（文明から設定する置換のパターン）。
- `ReplacedBuild` が砦の建設。
- 作業時間 300（砦は 1000）、ホットキーなし。
- 前提技術は数学のまま

## `BUILD_TEST_FIELD_FORT`（検証用の陣城の建設）

- 複製元: 検証用砦の建設（2026-12-10）
- 前提の志向 `TRAIT_TEST_FIELD_FORT`、前提技術なし。`ReplacedBuild`・`UnitsFromBuild` がないので、労働者は造れず、`PROMOTION_TEST_CONSTRUCTION` のユニットだけが造る。
- 作業時間 600（標準の速度で 1 体なら 4 ターン、4 体で 1 ターン。労働者速度の補正がないとき）

## `BUILD_TEST_CANAL_NORTH`・`_EAST`・`_SOUTH`・`_WEST`（検証用運河（北の辺）など）

- 新規。前提の志向 `TRAIT_TEST`、`UnitsFromBuild` が道路の建設（労働者ならどれでも）。
- `RiverEdge` がそれぞれの方向、`RiverFeature` が氾濫原、`iMaxPlotRiverEdges` 3。
- 前提技術なし、作業時間 100（エジプト用は工学・1000 の予定）、ホットキーなし。ボタンは農場の仮のもの

## `BUILD_TEST_NOMAD_FARM`・`_MINE`・`_LUMBERMILL`（検証用施設（焼畑）などの建設）

- 複製元: 農場・鉱山・製材所の建設
- 2026-12-08。前提の志向 `TRAIT_TEST_NOMAD`、`ReplacedBuild` がそれぞれの複製元（置換のパターン）。作業時間は複製元のまま。前提技術は焼畑・露天掘りが複製元のまま（農業・採鉱。検証用文明は最初から持つ）、皆伐はなし（2026-12-08。複製元の技術はルネサンスで、最初から持たせると時代が進むため）

## `EVENTTRIGGER_TEST_TRAIT` / `EVENT_TEST_TRAIT`（検証用志向の固有イベント）

- 複製元: 森林火災
- 前提の志向 `TRAIT_TEST`（`PrereqOrTraits`）。
- すべてのゲームで有効、`iWeight` 0 で止めてある（発生しない。確認済みで、ほかの確認の邪魔になるため 2026-11-23 に止めた。確かめるときは -1 に戻すと毎ターン必ず判定）、1 回だけ、都市もタイルも選ばない。
- 選ぶと資金 +10。
- 検証用文明は最初のターンに起きる。
- 日本などは検証用技術を得た次のターンに起きる

## `EVENTTRIGGER_TEST_CHAIN_1`〜`3` / `EVENT_TEST_CHAIN_WISH_A_1`〜`C_3`・`EVENT_TEST_CHAIN_PART_1_DONE`・`_2_DONE`（検証用の連続イベント）

- 2026-12-12（ハールーン・アッ＝ラシードの物語のイベントのため）。複製元: 検証用志向の固有イベント。
- 前提の志向 `TRAIT_TEST_STORY_EVENTS`（`PrereqOrTraits`）。3 つとも `bNoIgnore` 1、都市を 1 つ選ぶ（`bPickCity`）。
- 1 段目は重み 10000（ほかのイベントより先に選ばれる）。願い A・B・C（資金 +11・+12・+13）。どれも 2 ターン後につなぎ `EVENT_TEST_CHAIN_PART_1_DONE`（効果なし）を予約する（`EventTimes`）。
- 2 段目は `PrereqEvents` が `PART_1_DONE`、重み -1。願い A・B・C（+21・+22・+23）は `PythonCanDo` が `canDoUnchosen`。どれも 2 ターン後に `PART_2_DONE`。
- 3 段目は `PrereqEvents` が `PART_2_DONE`、重み -1。願い A・B・C（+31・+32・+33）は `canDoUnchosen`、`PythonCallback` が `applyTestChainThieves`（都市から 2 タイル以内に蛮族の戦士 2 体。「[検証] applyTestChainThieves: 蛮族のユニット 2 体」）。

## `EVENTTRIGGER_TEST_BAD_EVENT` / `EVENT_TEST_BAD_EVENT`（検証用の悪いイベント）

- 2026-12-12。`Events/bAvoidBad` の確認用。複製元: 検証用志向の固有イベント。
- 前提の志向 `TRAIT_TEST_STORY_EVENTS`。重み 100000（外されなければ、新しいイベントが来るたびにほぼ必ず選ばれる）、都市を 1 つ選ぶ。
- 選択肢は 1 つ: その都市の幸福 -3（`iHappy`。AI の評価がマイナスになるように `iAIValue` 0）。`bAvoidBad` が効いていれば出ない。

## `UNIT_TEST_A` / `UNIT_TEST_B`（検証用ユニット A・B）

- 複製元: 戦士・斧兵
- 白兵戦。
- 前提技術・資源なし。
- A は B にだけアップグレードできる（1 ターン目からアップグレード関連を試せる）。
- AI 評価 -10000。
- B は前提の志向 `TRAIT_TEST`（2026-11-29 まではもう 1 つ `TRAIT_AGGRESSIVE` も並べて「どれか 1 つ」を確かめていた（確認済み）。攻撃志向の AI が作っていたので外した）。
- A は前提の志向 `TRAIT_TEST`（2026-11-29 から。それまでは前提がなく、蛮族や AI が作っていた）。検証用文明は B を作れるので、A は生産候補に出ない
- B を作れる文明では A は生産候補に出ない（BtS の仕様: アップグレード先がすべて作れるユニットは候補から外れる。`CvCity::canTrain` → `allUpgradesAvailable`）。
- A のアップグレードは検証用文明の開始ユニットで試す。
- A は検証用資源 1 つにつき戦闘力 +1（`BonusAffinities`）。
- A は死ぬと首都に斥候が出る（`PyOnDeath`）、B は生まれると戦闘術Ⅰを得る（`PyOnCreated`）。
- A を B にアップグレードしても、斥候は出ず、B に戦闘術Ⅰは付かない（同じユニットが続くとみなす）
- A は `iUpgradeDiscount` 100（B へのアップグレードが無料）
- A は生まれると経験値 +30 と、大将軍が合流したユニットの扱い（`PyOnCreated` の `gainExperience`・`keepExperienceOnUpgrade`）。B にアップグレードしても経験値は 30 のまま（10 に切り捨てられない）

## `UNIT_TEST_WARRIOR`・`UNIT_TEST_GENERAL`・`UNIT_TEST_SCIENTIST`（検証用戦士・大将軍・大科学者）

- 複製元: 戦士・大将軍・大科学者
- クラスは元のまま。
- 戦士は戦闘力 4、大将軍は `iLeaderExperience` 40、大科学者は `iBaseDiscover` 3000、定住すると `SPECIALIST_TEST`（検証用定住偉人）になる。
- 検証用志向の固有ユニット

## `UNIT_TEST_SPY`（検証用スパイ）

- 複製元: スパイ
- 無印 Civ4 の旧スパイの行動をすべて有効にした（`bSabotage`・`bDestroy`・`bStealPlans`・`bInvestigate` を 1。`bCounterSpy` は元から 1）。
- 前提技術なし（スパイはアルファベット）、生産コスト 10（スパイは 40）。
- `iStationedAttitudeChange` 3（ほかの文明の都市にいる間、その AI の態度 +3）。検証用呪文（和平）を使える。
- 行動の費用の金は `GlobalDefines.xml` の共通の値（破壊工作 `BASE_SPY_SABOTAGE_COST` 200、生産の破壊 `BASE_SPY_DESTROY_COST` 50 から、計画を盗む `BASE_SPY_STEAL_PLANS_COST` 100 から）。
- 検証用志向の固有ユニット

## `SPECIALIST_TEST`（検証用定住偉人）

- 複製元: 定住した大科学者
- 1 人につき都市の幸福 +2・不衛生 +1（`iHappiness` 2・`iHealth` -1）。
- ほかは定住した大科学者と同じ。
- 検証用大科学者が都市に加わるとこれになる

## `SPECIALIST_TEST_SCHOOL_A`・`SPECIALIST_TEST_SCHOOL_B`（検証用学派A・B（定住））

- 複製元: 定住した大預言者・定住した大技術者（テクスチャだけ）
- 2026-11-24。諸子百家の検証用。
- A: 食料 +20%・生産 +25%（`YieldModifiers`）、維持費 -50%、諜報への防御 +50%、不満なし、偉人ポイント -100%、都市圏の森 1 つにつき幸福 +1、研究 +25%（`CommerceModifiers`）、無償の科学者 1 人（`FreeSpecialistCounts`）、無政府状態でも止まらない、排他。
- B: 大将軍の偉人ポイント +3（既存の `GreatPeopleUnitClass` と `iGreatPeopleRateChange`）、新しいユニットに経験値 +4（既存の `iExperience`）、幸福 +1、都市防御 +50%、砲撃への耐性 50%、この都市の専門家 1 人につき研究 +2、都市圏での戦闘の大将軍ポイント +100%、排他。
- A と B は同じ都市に定住できない。

## `UNIT_TEST_SCHOOL_A`・`UNIT_TEST_SCHOOL_B` / `UNITCLASS_TEST_SCHOOL_A`・`_B`（検証用学派A・B）

- 複製元: 検証用大科学者
- 2026-11-24。
- 世界ユニット（`iMaxGlobalInstances` 1）、生産コスト 30、前提の志向 `TRAIT_TEST`（検証用文明だけが作れる）。前提技術なし。
- 黄金時代・技術・建物の行動はない。定住するとそれぞれ `SPECIALIST_TEST_SCHOOL_A` / `_B` になる。
- 検証用志向（暦）の `UnsettleSpecialists` で、定住したあとユニットに戻せる

## `PROMOTION_TEST_STACK`（検証用随行）

- 複製元: 検証用状態Ⅱ
- 2026-11-24。状態の昇進（`UnitCombats` は空）、戦闘力 +25%、移動力 +1・敵の道路を使える・移動コスト -1（2026-11-26。スタックで動くときの移動力の確認用）。
- `iCostGrowthPercent` 50 と `CostGrowthUnitClasses`（学派A・B）。A と B のどちらかを作るたびに、次の A・B のコストが 1.5 倍になる（2026-12-03）
- 検証用志向（暦）の `StackPromotions` で、検証用学派Bと同じタイルにいる白兵戦・騎乗ユニット（と学派B 自身。`bStackUnitsToo`）と、検証用学派Aと同じタイルにいる兵科のあるユニットに付く

## `UNIT_TEST_WORKER`（検証用労働者）

- 複製元: 労働者（2026-11-28）
- 検証用文明の `UNITCLASS_WORKER` を置き換える（固有ユニット）。検証用文明は開始時に 2 体持つ。
- 偉人の任務: 生産の加速 20 + 1×人口、交易任務 20 + 5×交易の利益、傑作 文化 30。
- `iGreatWorkOccupationTurns` 1（傑作で反乱の期間を 1 ターン短くするだけ）。
- `FreePromotions` に `PROMOTION_TEST_FORCED_LABOR`。
- ペディアは `TXT_KEY_CLAUDE_TEST_PEDIA`

## `UNIT_TEST_PREREQ` / `UNITCLASS_TEST_PREREQ`（検証用ユニット（前提））

- 複製元: 検証用ユニット A
- アップグレードなし。
- 前提に人口 3 以上（`CityPrereqs/iPopulation`）、文化レベル未熟以上（`CityPrereqs/CultureLevel`）。
- 満たすまで生産の一覧に灰色で出る。
- 前提技術・資源なし。前提の志向 `TRAIT_TEST`（2026-11-29 から。AI に作らせないため）。
- AI 評価 -10000

## `UNIT_TEST_PREREQ_PLOT` / `UNITCLASS_TEST_PREREQ_PLOT`（検証用ユニット（都市圏の前提））

- 複製元: 検証用ユニット A
- アップグレードなし。
- 前提に都市圏の「丘陵 または 山岳」（`CityPrereqs/OrTerrains`）、「森 または ジャングル」（`CityPrereqs/OrFeatures`）、「鉄 または 銅」（`CityPrereqs/RawVicinityBonuses`）、「開発済みの鉄 または 銅」（`CityPrereqs/VicinityBonuses`）、「農場 または 小屋」（`CityPrereqs/OrImprovements`）。
- はじめの 3 つを満たすまで一覧に出ず、残り 2 つを満たすまで灰色。
- 前提の志向 `TRAIT_TEST`（2026-11-29 から。AI に作らせないため）。
- タイルと資源はワールドビルダーで置く

## `UNIT_TEST_EVENTS` / `UNITCLASS_TEST_EVENTS`（検証用ユニット（Actions））

- 2026-12-20。`UnitInfo/Actions` とユニットのフックの確認用（複製元は戦士。戦闘力 6、移動力 3、撤退 50%、コスト 15、道・農場・小屋を作れる）。`TRAIT_TEST_EVENTS` を持つ間だけ生産できる。社会制度 `CIVIC_TEST_EVENTS` を採用すると 3 体もらえる。
- Action は 15 個。数値がすべて違うので、メッセージの数でどれが動いたか分かる:
  - `OnCreated`: 経験値 +3
  - `OnDeath`: そのタイルに斥候 1 体
  - `OnCombatWin`: 攻撃側なら資金 +21・30% 回復・移動力 +1／防御側なら資金 +22
  - `OnCombatLoss`: 相手に 20% のダメージ（`OPPONENT`）
  - `OnWithdraw`: 資金 +23
  - `OnBeginTurn`: 負傷していれば 5% 回復（メッセージなし）
  - `OnMove`: 森・密林で移動力 +1（1 ターンに 1 回。メッセージなし）／自国の領土の都市の外で道を敷く（1 体につき 5 回まで）／丘で行動終了（メッセージなし。移動経路の表示にも反映される: 丘の先へ右クリックすると、丘のタイルで止まって次のターンの分として表示される）
  - `OnImprovementBuilt`: 農場で資金 +24／小屋でユニットを使い切る
  - `OnPillage`: 経験値 +2
  - `OnCityCaptured`: その都市の人口 +1 と防壁
  - `OnPromoted`: 戦闘術Ⅰを得ると `PROMOTION_TEST_EVENTS` も得る
- Python のフック: `PyOnImprovementBuilt`・`PyOnPromoted`（`[検証] …` と出る）。
- 説明文は自動。

## `PROMOTION_TEST_EVENTS`（検証用昇進（Actions））

- 2026-12-20。`PromotionInfo/Actions` の確認用（複製元なし。レベルアップでは選べない）。`UNIT_TEST_EVENTS` が戦闘術Ⅰを得ると付く。
- Action は 6 個:
  - `OnPromoted`: 資金 +31
  - `OnCombatWin`: 白兵戦・弓術ユニットに勝つと、ユニットのタイルに戦士 1 体（1 体につき 2 回まで。`OpponentCondition`）
  - `OnBeginTurn`: 3 ターンごとに資金 +32
  - `OnMove`: 1 タイルおきに 50% で資金 +33（`PyCondition` で `pPlot` を使う）
  - `OnDeath`: 都市の外なら、そのタイルに森
  - `OnPillage`: この昇進を失う
- 説明文は自動。

## `PROMOTION_TEST`（検証用昇進）

- 複製元: 戦闘術Ⅰ
- 戦闘力 +10%。
- `UnitCombats` が空なので通常のレベルアップでは誰も選べず、昇進の組でだけ付く。
- 勝利すると `PROMOTION_TEST_STATE1` を得る。
- 生き残った戦闘相手に `PROMOTION_TEST_POISON` を与える。
- 毎ターン経験値 +1（10 まで）。
- 撤退率 +100%（攻撃で負けそうになると必ず撤退するので、相手が生き残って毒を受ける）。
- 勝利すると資金 +5、50% で捕獲。
- 自国の領土で戦闘力 +15%。
- 検証用資源 1 つにつき戦闘力 +1（`BonusAffinities`。白兵戦の A は種類の分と合わせて +2）。
- 海外で戦闘力 +25%（`ConditionalCombat/iOverseas`）。
- 他国の領土で戦闘力 +20%（`ConditionalCombat/iForeignTerritory`。2026-12-22）。
- 平地での戦闘で戦闘力 +35%（`ConditionalCombat/iFlatland`。2026-12-24）。攻撃されたタイルで判定。森林・ジャングル・丘陵のタイルでは付かず、平地の都市では付く。勝率の説明に「平地: +35%」。
- 国教が違う文明との戦闘で戦闘力 +20%（`ConditionalCombat/iOtherReligion`）、自国の国教が広まった都市への攻撃 +30%（`ConditionalCombat/iStateReligionCityAttack`）。
- 自国が黄金期のとき、黄金期でない文明との戦闘で戦闘力 +20%（`ConditionalCombat/iGoldenAgeAdvantage`。2026-11-26）。
- 2026-11-28 の分: 丘陵から攻撃すると +50%（`ConditionalCombat/AttackFromTerrains` の `TERRAIN_HILL`）、森から攻撃すると +25%（`ConditionalCombat/AttackFromFeatures`）。森の丘陵からなら +75%。検証用資源 1 つにつき戦闘力 +10%、最大 +20%（`ConditionalCombat/BonusCombatPercents`・`ConditionalCombat/iBonusCombatMaxPercent`）。相手との厭戦感情が生むはずの不満の割合 1% につき、その相手との戦闘力 +1%、最大 +50%（`ConditionalCombat/iWarWeariness`・`ConditionalCombat/iWarWearinessMax`）。軍事力が自分より上の文明との戦闘力 +20%（`ConditionalCombat/iStrongerEnemy`）。
- 2026-11-29 の分（志向の検証用データから移した）: 自国の都市を征服した相手との戦闘力 +25%（`ConditionalCombat/iRevenge`）、防衛時の戦闘力 +10%（`ConditionalCombat/iDefense`）。自分への態度が激怒している AI の文明 1 つにつき戦闘力 +20%、いらだっている +10%、警戒している +5%（開始直後から確かめられるように）、上限 +60%（`ConditionalCombat/AttitudeCombatPercents`）。無政府期間中の戦闘力 +25%（`ConditionalCombat/iAnarchy`）、黄金期中の戦闘力 +10%（`ConditionalCombat/iGoldenAge`）。
- 2026-11-30 の分: 元の持ち主と今の持ち主が違う都市への攻撃 +25%（`ConditionalCombat/iConqueredCityAttack`）。
- 勝つたびに、倒したユニットの基本の戦闘力 × 2 の金（`CombatSpoils/iGoldPerStrength` 200。標準の速度。2026-11-28）。
- 国境を開いていない他国の領土にも入れる（`bRivalTerritory`）

## `PROMOTION_TEST_STATE1` / `STATE2`（検証用状態Ⅰ・Ⅱ）

- 複製元: 検証用昇進
- 状態の昇進（`UnitCombats` は空）。
- Ⅰ: 戦闘力 +20%、毎ターン 50% で消える、勝利すると 50% でⅡを得る・資金 +3・捕獲 50%（検証用昇進と合わせて資金 +8・捕獲 100%）。
- Ⅱ: 戦闘力 +10%、戦闘すると消える。
- ボタンは戦闘術Ⅱ・Ⅲ

## `PROMOTION_TEST_POISON`（検証用毒）

- 複製元: 検証用状態Ⅱ
- 状態の昇進。
- 戦闘力 -20%、完全に回復すると消える、生き残った戦闘相手に 50% でうつる（毒を受けた敵と戦うと自分も受けることがある）。
- ボタンは戦闘術Ⅳ

## `PROMOTION_TEST_COMBAT`（検証用昇進（戦闘結果））

- 複製元: 検証用状態Ⅱ
- 第 4 段階の戦闘結果の昇進（`UnitCombats` は空。検証用志向の昇進の組で弓兵ユニットに付く）。
- 勝利すると 25 回復、50% で奴隷化（労働者。弓兵を倒すと斥候、戦士は捕らえない）、相手の国庫の 10%（最大 30）を奪う、100% で相手の昇進を 1 つ得る。
- 戦闘力の補正はなし。
- ボタンはコマンドー

## `PROMOTION_TEST_PASSAGE`（検証用昇進（通行不可タイル））

- 複製元: 検証用昇進（戦闘結果）
- 状態の昇進（`UnitCombats` は空。ワールドビルダーで付ける）。
- 山岳に入れて最大 HP の 34% のダメージ（3 回で死ぬ）、氷河に入れてダメージなし（`Movement/ImpassablePlotPassages`）。
- 戦闘の効果はない。
- 川を渡るたびに最大 HP の 20% のダメージ（`Movement/iRiverCrossingDamagePercent`）

## `PROMOTION_TEST_ICEBREAKER`（検証用昇進（砕氷船））

- 複製元: 検証用昇進（通行不可タイル）
- 状態の昇進（ワールドビルダーで船に付ける）。
- 氷河に入れ、移動コスト +1、入ると氷河が消える（`iExtraMoveCost`・`bRemoveFeature`）。
- ダメージなし

## `PROMOTION_TEST_NO_PENALTY`（検証用昇進（傷の影響なし））

- 複製元: 検証用昇進（砕氷船）
- 状態の昇進（`UnitCombats` は空。ワールドビルダーで付ける）。
- `bNoDamagePenalty` 1。
- ほかの効果はない

## `PROMOTION_TEST_CHOOSE_GOODY`（検証用昇進（部族集落））

- 複製元: 検証用昇進（傷の影響なし）
- `bChooseGoody` 1。
- 検証用志向の昇進の組で偵察ユニット（斥候・探検家）に付く

## `PROMOTION_TEST_FEATURE`（検証用昇進（地形の特徴））

- 複製元: 検証用昇進（傷の影響なし）
- 状態の昇進（ワールドビルダーで付ける）。
- `FeatureSpreads`: いるタイルに森 100%、周囲 1 マス（いるタイルを除く）に死の灰 25%（`bForce`）

## `PROMOTION_TEST_HIDDEN`（検証用昇進（国籍秘匿））

- 複製元: 検証用昇進（傷の影響なし）
- 状態の昇進（ワールドビルダーで付ける）。
- `bHiddenNationality` 1。
- Python フックのサンプル: 戦闘に勝つと資金 +10（`PyOnCombatWin`）、負けると持ち主に資金 +5（`PyOnCombatLoss`）、森にいると毎ターン 10% 回復（`PyOnBeginTurn`: `isOnFeature(pUnit, 'FEATURE_FOREST') and healUnit(pUnit, 10)`）

## `PROMOTION_TEST_RIVER`（検証用昇進（川））

- 複製元: 検証用昇進（部族集落）
- `Movement/bRiverNavigation` 1。
- `Movement/bRiverAttack` 1（2026-11-28）: 川の陸のタイルにいる陸のユニットを攻撃・捕獲できる。
- 検証用志向の昇進の組で、作業船・ガレー船・三段櫂船に付く。
- ボタンは航海術Ⅰ

## `PROMOTION_TEST_RAIDER`（検証用昇進（略奪者））

- 複製元: 検証用昇進（部族集落）
- `Movement/bFreeEmbark` 1、`Pillage/bNoMoveCost` 1、`Pillage/iHealPercent` 20、`Pillage/iExperience` 2（2026-11-28 から、自分のチームの領土の略奪では得ない）。
- 検証用志向の昇進の組で、陸上ユニット（弓兵・白兵戦・騎乗・偵察・銃火器・攻城・装甲と、兵科のない陸上ユニット）に付く。
- ボタンは水陸両用

## `PROMOTION_TEST_BUILDING`（検証用昇進（建造物））

- 複製元: 検証用昇進（略奪者）
- `ConditionalCombat/BuildingCombatPercents`: 兵舎 1 つにつき +5%、国教の寺院 1 つにつき +3%（`SPECIALBUILDING_TEMPLE`・`bStateReligion`）、僧院（全宗教）1 つにつき +2%。
- 合計の上限 +20%（`ConditionalCombat/iBuildingCombatMaxPercent`）。
- 検証用志向の昇進の組で騎乗ユニットに付く。
- 検証用志向は僧院を陳腐化させない（科学的手法の後も僧院の分が残る。陳腐化で外れることは、検証用昇進をワールドビルダーで他の文明のユニットに付けて確かめる）。
- ボタンは都市守備隊Ⅰ

## `PROMOTION_TEST_ENCIRCLE`（検証用昇進（包囲））

- 複製元: 検証用昇進（建造物）
- `ConditionalCombat/Encirclement`: 横 1 体につき +5%（`iSidePercent`）、背後 1 体につき +10%（`iRearPercent`）、1 タイル 3 体まで（`iMaxUnitsPerPlot`）。上限の確認用に、シャカの予定（1・2・10）より大きく、体数は少なくしてある。
- 現在・かつての宗主国との戦闘力 +25%（`ConditionalCombat/iFormerMaster`。2026-11-28）。
- 検証用志向の昇進の組で、陸上と海洋のユニット（全兵科と海洋）に付く。
- ボタンは側面攻撃Ⅰ

## `PROMOTION_TEST_FORCED_LABOR`（検証用昇進（強制労働））

- 複製元: 検証用昇進（包囲）（2026-11-28）
- `bForcedLabor` 1。ほかの効果なし。
- 検証用労働者の `FreePromotions` で付く。
- ボタンは側面攻撃Ⅰ（複製元のまま）
- 2026-11-29: 省略できる項目の確認用に、`Type`・`Description`・`bForcedLabor`・`Button` だけにした（`Sound` もなし）

## `PROMOTION_TEST_CONSTRUCTION`（検証用昇進（築城））

- 2026-12-10。`Construction`: 道路の建設と検証用の陣城の建設、`iWorkRate` 150。ほかの効果なし。
- `TRAIT_TEST_FIELD_FORT` が白兵のユニットに配る。
- ボタンは戦闘術Ⅰ

## `PROMOTION_TEST_CRUSADE`（検証用昇進（十字軍））

- 状態の昇進（`UnitCombats` は空）。戦闘力 +10%。
- 十字軍の決議 `VOTE_TEST_CRUSADE`（`VoteInfo/Crusade/PromotionType`。前提は `TRAIT_TEST_EXCOMMUNICATION`）で、期間中に参加国のユニットが持つ。Python から始める `VOTE_TEST_HOLY_WAR`（2026-12-17）も。
- ボタンは戦闘術Ⅰ

## `PROMOTION_TEST_TECH_GAP`（検証用昇進（技術の差））・`PROMOTION_TEST_TECH_GAP_COST`（検証用昇進（技術の差・費用））

- 2026-12-11。複製元なし。`ConditionalCombat/TechGap` の確認用。
- `PROMOTION_TEST_TECH_GAP`: `iPerTech` 4、`iMax` 40（技術 10 個の差で頭打ち）。ボタンは戦闘術Ⅰ
- `PROMOTION_TEST_TECH_GAP_COST`: `iPerTechCost` 6、上限なし。ボタンは戦闘術Ⅲ
- `TRAIT_TEST_TECH_GAP` が、前者を白兵、後者を弓兵に配る。

## `PROMOTION_TEST_SHIPWRECK`（検証用昇進（漂着））

- 2026-12-13。複製元なし。`Shipwreck` の確認用。
- `iRange` 2、`iHealthPercent` 50、`DeadlyTerrains` は `TERRAIN_OCEAN`。ボタンは航海術Ⅰ
- `TRAIT_TEST_SHIPWRECK` が全部の船に配る。

## `PROMOTION_TEST_SPOILS`（検証用昇進（戦利品））・`PROMOTION_TEST_SPOILS_ONE`（検証用昇進（戦利品・1 個））

- 2026-12-22。複製元なし。`CombatSpoils/CostCommercePercents`・`iExperiencePercent`・`bUpgradeToLoser`、`CombatPromotions/iStealCount` の確認用（マプチェのラウタロ）。
- `PROMOTION_TEST_SPOILS`: 倒したユニットの生産コストの金 10%・研究 50%・文化 20%・諜報 30%、経験値 100%、昇進を全部奪う（`iStealCount` -1）、アップグレードの先なら倒した相手の種類に変わる。ボタンは戦闘術Ⅲ
- `PROMOTION_TEST_SPOILS_ONE`: 昇進を 1 個だけ奪う（`iStealCount` 1）。ボタンは戦闘術Ⅰ
- `TRAIT_TEST_SPOILS` が、前者を白兵、後者を弓兵に配る（`docs/test-data.md`）。

## `PROMOTION_TEST_BARBARIAN`（検証用昇進（蛮族））

- 2026-12-24。社会制度「検証用社会制度（劣勢・蛮族）」の間、全戦闘ユニットに付く（`TRAIT_TEST_LAST_STAND`）。
- 蛮族との戦闘で戦闘力 +45%（`ConditionalCombat/iBarbarian`）。動物にも効く。勝率の説明に「対蛮族: +45%」。
- 倒した蛮族を 80% で捕獲（`CombatSpoils/iBarbarianCapturePercent`）。斥候が蛮族の弓兵を守って倒しても仲間になる。動物は捕獲しない。
- 騎乗の技術を得てから、倒したユニットを 40% で捕獲（`iCapturePercent` と `CapturePrereqTech`）。技術の後は、蛮族は合わせて 100% を超えるので必ず捕獲する。技術の前は、ほかの文明のユニットは捕獲しない。
- 蛮族・動物との戦闘の経験値に上限がない（`BarbarianExperience/bNoCap`。2026-12-28）。

## `PROMOTION_TEST_BARBARIAN_GENERAL`（検証用昇進（蛮族と大将軍））

- 2026-12-28。複製元なし。ボタンは戦闘術Ⅰ
- 蛮族・動物との戦闘でも大将軍のポイントが入る（`BarbarianExperience/bGreatGeneral`）。
- `TRAIT_TEST_LAST_STAND` が白兵ユニットにだけ配る（ほかの兵科は、経験値の上限なしだけで、大将軍のポイントは入らない）。

## `PROMOTION_TEST_WITHDRAWAL`（検証用昇進（退却））

- 2026-12-24。社会制度「検証用社会制度（退却）」の間、全戦闘ユニットに付く（`TRAIT_TEST_WITHDRAWAL`）。
- 平地の敵を攻撃するとき退却のチャンス +60%（`ConditionalCombat/iFlatlandWithdrawal`）。
- 撤退すると経験値 +4（`Actions` の `OnWithdraw` と `iExperience`）。BtS の 1 と合わせて 5。

## `PROMOTION_TEST_COASTAL`（検証用昇進（沿岸））

- 2026-12-24。社会制度「検証用社会制度（嵐）」の間、全戦闘ユニットに付く（`TRAIT_TEST_STORM`）。
- 海に面した陸と近海の船の戦闘力 +20%（`ConditionalCombat/iCoastal`）。

## `PROMOTION_TEST_JUST_WAR`（検証用昇進（正戦））・`PROMOTION_TEST_FACING`（正面戦士）

- 2026-12-25。複製元なし。ボタンは戦闘術Ⅰ
- `PROMOTION_TEST_JUST_WAR`: 正戦の大義 1 つごとに戦闘力 +7%（`ConditionalCombat/iJustWar`）。社会制度「検証用社会制度（正戦）」の間、全戦闘ユニットに付く。
- `PROMOTION_TEST_FACING`: 正面 +53%、真横 +7%、背後 −47%（`ConditionalCombat/Facing`）。社会制度「検証用社会制度（正面戦士）」の間、全戦闘ユニットに付く。名前は「不思議のダンジョン 風来のシレン」の敵から。

## `PROMOTION_TEST_CIVIC_COMBAT`（社会制度の敵（検証用））

- 2027-01-02。複製元なし。ボタンは戦闘術Ⅰ。兵科がないので、ゲームの中では取れない（自動テスト `civicCombat`・`textsCivicCombat` が直接与える）。
- 世襲統治の文明との戦闘力 +20%（`bNotOwnCivic` 1）、神権政治の文明との戦闘力 +5%（`ConditionalCombat/CivicCombatPercents`）。

## `UNIT_TEST_STORM`（検証用の嵐）・`PROMOTION_TEST_AI_CONTROL`（検証用昇進（自動行動））・`SPELL_TEST_STORM`（検証用呪文（嵐））

- 2026-12-24。`UNIT_GALLEY` を元に、戦闘力 100、移動力 4、`bOnlyDefensive`、`bRivalTerritory`、生産不可。絵とボタンは潜水艦。初期昇進は `PROMOTION_TEST_AI_CONTROL`（`bAIControl`）。
- 志向 `TRAIT_TEST_STORM` のフックが出す（`docs/test-data.md`）。ワールドビルダーで置いても、自分で動く（消えない）。
- 呪文は嵐だけが使う（`UnitClassPrereq`）。周囲 1 タイルの敵に平均 20 のダメージ。ほかの検証用呪文とは違い、有効にしてある（ほかのユニットにはボタンが出ない）。

## 検証用呪文（`SPELL_TEST_*`）は無効

- 2026-11-26 に `CIV4SpellInfos.xml` で項目をすべてコメントアウトした（確認済み。行動ボタンがほかの確認の邪魔になるため）。使うときはコメントの印を外し、キャッシュを消す。
- 以下の各項目の中身はそのまま残してある。
- `SPELL_TEST_FORCE_CIVICS`（2026-11-26）だけはコメントの外にあり、有効。

## `SPELL_TEST_FORCE_CIVICS`（検証用呪文（社会制度の強制））

- 検証用スパイ（`UNIT_TEST_SPY`）が使える。
- 言論の自由と環境保護主義を、国連の決議と同じように強制する。強制中なら解除する（`spellToggleForcedCivics`。`CyGame.changeForceCivicCount`）。
- 強制されると、`bNoForcedCivics` の社会制度を採用していないプレイヤーは、技術がなくてもすぐにその社会制度になる。
- ボタンは言論の自由

## `SPELL_TEST_GOLD`（検証用呪文（資金））

- 検証用文明の白兵戦ユニットが、自国の領土で資金 +25（`spellGainGold(pCaster, 25)`。`PyRequirement` なし）。
- 使えないときも無効のボタンで出る（`bDisplayWhenDisabled`）。
- 実行済みになる。
- ボタンは「富」

## `SPELL_TEST_PROMOTION`（検証用呪文（昇進））

- 検証用昇進を持つユニットが、都市で、検証用状態Ⅰを持っていなければ得る（`reqNotHasPromotion` / `spellAddPromotion`）。
- 使えないときはボタンが出ない。
- 実行済みになる。
- ボタンは戦闘術Ⅱ

## `SPELL_TEST_CONVERT`（検証用呪文（変身））

- ユニット A が、資金 10 で検証用状態Ⅱを得てからユニット B に変わる（状態Ⅱ・経験値・実行済みは B に引き継ぐ。B はそのターン動けない）。
- 演出 `EFFECT_SETTLERSMOKE`、音 `AS2D_GOODY_WARRIOR`。
- 使えないときも無効のボタンで出る。
- 実行済みになる

## `SPELL_TEST_CITY`（検証用呪文（都市））

- 検証用建物のある都市（検証用文明の首都）で、オベリスクを建て、仏教を広め、人口 +1、資金 +50（`iCost` -50）。
- 実行したユニットは消える。
- オベリスクがあると使えない（ボタンも出ない）。
- 音 `AS2D_GOODY_GOLD`

## `SPELL_TEST_FOREST`（検証用呪文（森））

- 検証用建物を持つ文明が、自国の領土の水に隣接したタイルで、資金 5 で森を作り、検証用毒を外す（どちらかが効けば使える）。
- 使えないときも無効のボタンで出る。
- 実行済みになる

## `SPELL_TEST_FORT`（検証用呪文（砦））

- 検証用文明の、検証用昇進を持たないユニット（開拓者など）が、検証用昇進を持つ自国のユニットと同じタイルにいるとき、森かジャングルのタイルに砦を作る。
- 使えないときも無効のボタンで出る（同じタイルの条件を満たさないとボタンは出ない）。
- 実行済みになる

## `SPELL_TEST_REFRESH`（検証用呪文（再実行））

- 検証用文明のユニットが、砦のタイルで、資金 20 で実行済みを取り消す（`bIgnoreHasCasted`・`bRemoveHasCasted`）。
- 実行済みでないときは無効のボタン（砦のタイルでないとボタンは出ない）

## `SPELL_TEST_BLESS`（検証用呪文（祝福））

- 検証用文明のユニットが、1 タイル以内の自国（と同じチーム）のユニットに検証用状態Ⅱを与え、検証用毒を外す（`bImmuneEnemy`。兵科のないユニットには状態Ⅱは付かない）。
- 演出 `EFFECT_PROMOTION_UNIT`。
- 使えないときも無効のボタンで出る。
- 実行済みになる

## `SPELL_TEST_FIREBALL`（検証用呪文（火球））

- 検証用文明のユニットが、周囲 1 タイル（自分のタイルを除く）の交戦中の相手（動物・蛮族）に 40 前後のダメージ（`bImmuneTeam`。上限なしなので倒すこともある）。
- 演出 `EFFECT_ARTILLERY_SHELL_EXPLODE`。
- 使えないときも無効のボタンで出る。
- 実行済みになる

## `SPELL_TEST_SNARE`（検証用呪文（足止め））

- 検証用文明のユニットが、周囲 2 タイル（自分のタイルを除く）の交戦中の相手を 2 ターン動けなくし、10 前後のダメージ（25 まで）を与える（`bImmuneTeam`・`bImmuneFlying`）。
- 使えないときも無効のボタンで出る。
- 実行済みになる

## `SPELL_TEST_SUMMON`（検証用呪文（召喚））

- 検証用文明の、検証用昇進を持つユニットが、戦士を 2 体召喚する（2 ターンで消える: 既定 1 + 検証用志向 1）。
- 戦士は術者の昇進をすべて得る（`bCopyCastersPromotions`）。
- 召喚した戦士は実行できない（`bCasterNoDuration`）。
- 25% で失敗し、術者が 20 のダメージ（`spellDamageCaster`）。
- 演出 `EFFECT_SETTLERSMOKE`。
- 使えないときも無効のボタンで出る。
- 実行済みになる

## `SPELL_TEST_PERMANENT`（検証用呪文（永続召喚））

- 検証用文明の、検証用昇進を持つユニットが、資金 10 で、次のターンの初めに探検家を召喚する（`iDelay` 1。消えない。検証用状態Ⅱが付く。召喚したターンは動けない）。
- 検証用昇進を持つ自国のユニットの数まで。
- 使えないときも無効のボタンで出る。
- 実行済みになる

## `SPELL_TEST_WORLD`（検証用呪文（世界））

- 検証用文明のユニットが、資金 +100（世界呪文。確認のポップアップ。使うとボタンが出なくなる）。
- 音 `AS2D_GOODY_GOLD`。
- 実行済みになる

## `SPELL_TEST_TRAIT`（検証用呪文（志向））

- 検証用昇進を持つユニット（どの文明でも。日本のユニットにはワールドビルダーで検証用昇進を付ける）が、持ち主に検証用志向を与える。
- 与えてあれば取り上げる（`spellToggleFreeTrait(pCaster, 'TRAIT_TEST')` → `CyPlayer.changeFreeTraitCount`）。
- 実行済みにならないので、同じターンに何度でも切り替えられる。
- AI は使わない。
- 検証用文明は検証用志向を元から持つので、使っても効果は変わらない（二重に効かないことの確認）。
- ボタンは「研究」

検証用呪文は、検証用呪文（砦）以外すべて `bAllowAI`（AI も使う。確かめるには AI に検証用文明を割り当てる）。Python の効果しかない資金・昇進と、敵がいないと評価が 0 の永続召喚は `iAIWeight` を持つ（資金 100・昇進 50・永続召喚 100）。砦は `bAllowAI` がない（評価は正なので、AI が使わないことで `bAllowAI` を確かめる）。再実行は評価が負（資金 20）なので AI は使わない

検証用文明が `CIVIC_TEST` を採用したあと、白兵戦ユニット（都市で生産）で期待される値: 生産直後の経験値 5（志向 +2、白兵戦 +2、社会制度 +1。その後は毎ターン +1 で 10 まで増える）、ユニット A → B のアップグレード割引 75%（志向 50% + 社会制度 25%）、`PROMOTION_TEST` が付く

ゲームルールの確認: `GlobalDefinesAlt.xml` の `RIVER_CROSSING_MOVE_COST` はコミット時は 0（BtS と同じ）。確かめるときだけ一時的に 1 にする

## `SPELL_TEST_PEACE`（検証用呪文（和平））

- 2026-11-24。検証用スパイだけ。
- 戦争中の文明の都市にいるときに使える（`reqInWarEnemyCity`）。その文明と和平し、術者は消える（`spellForcePeaceWithCityOwner`）

## `TRAIT_TEST_EVENTS` の `FreeBonuses`（検証用企業の前提の資源）

- 2026-12-20。`TRAIT_TEST_EVENTS` に `BONUS_TEST` を 1 つ与える `FreeBonuses` を足した（検証用企業 `CORPORATION_TEST_EVENTS` の前提の資源。ほかの検証には影響しない）。

## `BUILDING_TEST_CONGRESS` / `BUILDINGCLASS_TEST_CONGRESS`（検証用世界遺産（国際会議））

- 2026-12-25。複製元なし。絵は国連。費用 10。技術は不要。
- 国際会議（`DIPLOVOTE_CONGRESS`）の建物で、持ち主が議長になる。
- `PrereqOrTraits` は `TRAIT_TEST_CONGRESS`、`bPrereqMetAllCivs` 1。確認することは `docs/test-data.md` の `TRAIT_TEST_CONGRESS`。
- 法（`VOTE_LAW_*`）と国際会議は検証用ではなく、`civ-design` の平和宮も使う（名前に `TEST` がないので、配布物にも残る）。

## `BUILDING_TEST_EVENTS` / `BUILDINGCLASS_TEST_EVENTS`（検証用建造物（Actions））

- 2026-12-20。V3 のトリガーの段階 C1 の、`BuildingInfo/Actions` と建造物のフックの確認用（複製元は検証用建造物 `BUILDING_TEST`。費用 10）。`TRAIT_TEST_EVENTS` を持つ（社会制度 `CIVIC_TEST_EVENTS` を採用している）間だけ建てられる。
- Action は 6 個。数値がすべて違うので、メッセージの数でどれが動いたか分かる:
  - `OnBuilt`: 資金 +51
  - `OnBeginTurn`: 3 ターンごとに資金 +52
  - `OnBeginTurn`: 1 つの都市につき 2 回まで資金 +53（都市ごとの回数。2 つの都市に建てると、それぞれ 2 回ずつ）
  - `OnCityAcquired`: 占領して手に入れたら資金 +54／占領以外（交換・文化）なら +55
  - `OnCityLost`: 資金 +56
- Python のフック（`[検証] …` と出る）: `PyOnBuilt`・`PyOnBeginTurn`（4 ターンごと）・`PyOnCityAcquired`・`PyOnCityLost`。
- `iConquestProb` は 100（占領されても必ず残る。0 だと占領のたびに壊れ、`OnCityAcquired` を占領では確かめられない）。
- 説明文は自動。
- 確かめ方: 建てる（+51 と `PyOnBuilt`）→ ターンを進める（3 ターンごとに +52、最初の 2 回だけ +53）。都市を手に入れる・失う: ワールドビルダーでほかの文明の都市にこの建造物を足し、占領する（+54。占領で建造物が残ったときだけ起こる。この建造物は必ず残る）／自分の都市（この建造物がある）を外交で AI に渡すか、AI に占領される（+56）

## `BUILDING_TEST_EXTRA_TRAINED` / `BUILDINGCLASS_TEST_EXTRA_TRAINED`（検証用建造物（追加のユニット））

- 2027-01-02。`BuildingInfo/ExtraTrainedUnits` の確認用（複製元は `BUILDING_TEST_EVENTS`。費用 10）。`TRAIT_TEST_EXTRA_TRAINED` を持つ間だけ建てられる。
- 値: `UnitCombats` の弓兵と `UnitTypes` の槍兵（どちらも `Domains` の陸）。2 体ごとに 1 体付き、コスト +20%、経験値は 100%。
- 自動テスト: `extraTrainedUnits`、説明文は `textsExtraTrainedUnits`。

## `TECH_TEST_EVENTS`（検証用技術（Actions））

- 2026-12-20。V3 のトリガーの段階 C1 の、`TechInfo/Actions` の確認用（複製元は検証用技術 `TECH_TEST`。技術ツリーの `iGridX` 1・`iGridY` 19。研究できる（`bDisable` 0。ワールドビルダーで与えても `OnDiscovered` は起きないため）が、費用 10・AI 評価 -10000・交換できない・小屋から出ない。`FreeTraits` なし）。
- Action は 2 個: `OnDiscovered` 資金 +61／最初に得たチームなら資金 +62（`bFirst`）
- Python のフック: `PyOnDiscovered`（`[検証] …` と `bFirst` が出る）。
- 説明文は自動。
- 確かめ方: 技術画面の 1 列目の下の方で研究する（最初に得たチームなら +61 と +62、遅れたら +61 だけ。AI は研究しにくいので、普通は最初になる）。ワールドビルダーで与えても起きない（仕様）。時代を進めて始めると、古代の技術は全文明が持った状態で始まるので研究できない（古代で始める）。

## `TECH_TEST_FOUNDING`・`RELIGION_TEST_EVENTS`・`CORPORATION_TEST_EVENTS`（検証用技術（創始）・検証用宗教（Actions）・検証用企業（Actions））

- 2026-12-20。V3 のトリガーの段階 C2 の、`ReligionInfo/Actions`・`CorporationInfo/Actions` の確認用。技術 `TECH_TEST_FOUNDING`（複製元は `TECH_TEST_EVENTS`。技術ツリーの `iGridX` 1・`iGridY` 21。研究できる。費用 10・AI 評価 -10000）を研究したチームが、検証用の宗教と企業を創始する（`TechPrereq`）。
- 宗教（複製元はユダヤ教。`CIV4ReligionInfo.xml` は本体から複製した）: 記号はユダヤ教のもの（`FontSymbolOf`。新しい宗教がフォントの升を取ると、あとの企業の記号がずれる）。自由ユニット（`FreeUnitClass`）は検証用宣教師 2 人。`OnFounded` 資金 +71、`OnSpread` 資金 +72（創始のときの聖都にも起きるので、創始で +72 と +71 が出る）。Python のフック `PyOnFounded`・`PyOnSpread`（`[検証] …` と都市の名前）。
- 企業（複製元は企業 1。維持費 0・産出 0）: 記号は企業 1 のもの（`FontSymbolOf`）。前提の資源は `BONUS_TEST`（都市にその資源がないと広められない）で、`TRAIT_TEST_EVENTS` が `FreeBonuses` で 1 つ与える（首都の交易網。道か海でつながった都市に届く）。広めるのに資金 50 が要る。自由ユニットは検証用経営者 2 人。`OnFounded` 資金 +73、`OnSpread` 資金 +74。Python のフックは同じ。
- 検証用宣教師・検証用経営者（`UNITCLASS_TEST_MISSIONARY`・`UNIT_TEST_MISSIONARY`、`UNITCLASS_TEST_EXECUTIVE`・`UNIT_TEST_EXECUTIVE`。複製元はユダヤ教の宣教師と企業 1 の経営者）: 検証用宗教・企業を必ず広める（`iReligionSpread`・`iCorporationSpread` 100）。作れない（`iCost` -1）。広めると `OnSpreadReligion` 資金 +81（宣教師）、`OnSpreadCorporation` 資金 +82（経営者）と、Python のフック（`[検証] …` に都市の名前と宗教・企業の名前）。広める都市の持ち主には宗教・企業の `OnSpread`（+72・+74）が起きるので、自分の都市に広めると +81 と +72 の両方が入る。
- 確かめ方: 検証用文明で `TECH_TEST_FOUNDING` を研究する（宗教と企業の `OnFounded`、聖都の `OnSpread`）→ 自由ユニットの宣教師・経営者をほかの都市に入れて広める（`OnSpread`）。古代より後の時代で始めると、古代の技術は全文明が持った状態で始まるので研究できない。

## `PROJECT_TEST_EVENTS`（検証用プロジェクト（Actions））

- 2026-12-20。`ProjectInfo/Actions` の確認用（複製元は `PROJECT_TEST_TREATY`。前提の志向 `TRAIT_TEST_EVENTS`、技術の前提なし、費用 20、チームの上限なし）。
- `OnBuilt` 資金 +75、海沿いの都市なら続けて +79（`CityCondition` の `bCoastal`）。Python のフック `PyOnBuilt`。

## `PROJECT_TEST_SUCCESSION`（検証用プロジェクト（指導者の交代））

- 2026-12-24（複製元: `PROJECT_TEST_EVENTS`）。`Actions` の `LeaderType` の確認用。前提の志向 `TRAIT_TEST_SUCCESSION_1`（検証用指導者（初代）が持つ）、技術の前提なし、費用 10、`iAIWeight` 50。
- 完成すると、指導者が `LEADER_TEST_SUCCESSION_2` に替わる。志向を失うので、もう作れない。確認の手順は `docs/test-data.md`。
- 確認（説明文）: 「完成したとき: 指導者が検証用指導者（二代目）に替わる」。

## `IMPROVEMENT_TEST_EVENTS`・`BUILD_TEST_EVENTS`（検証用施設（Actions））

- 2026-12-20。`ImprovementInfo/Actions` の確認用（複製元は工房。草原・平原の平地。前提の志向 `TRAIT_TEST_EVENTS`。`ReplacedBuild` が `BUILD_WORKSHOP` なので、その志向を持つプレイヤーの労働者は工房の代わりにこの作業を作る。作業時間は 1 ターンほど）。
- `iAIWeight` 1000（2026-12-22）: 産出のない施設なので、ふつうはオートの労働者も AI も作らない。重みで作るようになることを確かめる。
- `iAIValue` -3000（2026-12-23）: 平原（`PlotCondition`）で `OnBuilt` 資金 -1 の Action に付けてある。オートの労働者は、草原にはこの施設を作り、平原には作らない。手で平原に作ると、資金 -1 の行も出る。
- `OnBuilt` 資金 +76、ユニットが労働者（`UNITCLASS_WORKER`）なら続けて +80（`UnitCondition`）。`OnPillage` 資金 +77。`OnPillaged` 資金 +78。Python のフック: `PyOnBuilt`・`PyOnPillage`（`iPlotOwner`）・`PyOnPillaged`（`iPillager`）が `[検証] …` と出る。
- 確かめ方: `CIVIC_TEST_EVENTS` を採用して労働者で作る（+76 と +80）→ 検証用の戦士などで略奪する（+77。国境内なら `iPlotOwner` に持ち主）。`OnPillaged` は、他のプレイヤーのユニットに自分の領土の施設を略奪されたときで、略奪される側のプレイヤーにしか出ない（AI に略奪されるのを待つか、人間のプレイヤーが 2 人いる場合で確かめる。難しければ省略）。

## `PROCESS_TEST_TRANSFER`（検証用プロセス（生産力を送る））・`PROCESS_TEST_FREIGHT`（検証用プロセス（交易網で送る））

- 2026-12-24（複製元: `PROCESS_TEST_ESPIONAGE`）。`ProcessInfo/ProductionTransfer` の確認用。技術なしで選べる。
- 生産力を送る: `TRAIT_TEST` か `TRAIT_TEST_AI`。100% を、どの自分の都市へも送る。
- 交易網で送る: `TRAIT_TEST`。60% を、交易網でつながった都市へだけ送る。陶器で 80%、君主政治で 100% になる（`TechPercents`）。
- 確認:
  - 都市が 1 つの間は、どちらも選べない。都市が 2 つなら、ポップアップなしで、もう 1 つの都市へ送る。3 つなら、送り先を選ぶポップアップが出る。
  - 都市の画面の生産の一覧で「検証用プロセス（生産力を送る）（X へ）」。受け取る都市の生産のバーの説明に「Y から+N」、残りのターン数が短くなる。
  - 送った次のターンに、受け取る都市の生産が、自分の生産力 + 届いた分だけ増える。兵舎などの生産の補正（+25% など）は、届いた分には掛からない。
  - もう一度クリックして、送り先を変えられる。「選ばない」を選ぶと、いまの送り先のまま。
  - 送り先の都市を富に変えると、次のターンの初めに別の都市へ変わり、メッセージが出る。受け取れる都市がなくなると、送る都市で次に作る物を聞かれる。
  - 送り先の都市で送る生産を選んでも、2 つの都市が送り合うことはない。
  - 交易網で送る: 道のない都市は候補に出ない。道を壊すと、次のターンに送り先が変わるか、生産が終わる。
  - 交易網で送る生産を続けている間に陶器を得ると、次のターンから 80%。生産も送り先もそのまま。君主政治が先なら 100% で、陶器を得ても 80% に下がらない。
  - 陶器と君主政治の説明に「検証用プロセス（交易網で送る）: 送る[生産]が80%（100%）になる」。検証用の志向のない文明では出ない。
  - セーブしてロードしても、送り先が残る。
  - AI（検証用 AI 文明）: 世界遺産を作っている都市があると、ほかの都市がこの生産を選ぶ。

## `UNIT_TEST_GUARD_WORKER`（検証用ユニット（武装労働者））・`TRAIT_TEST_GUARD_WORKER`・`CIVIC_TEST_GUARD_WORKER`

- 労働者の複製（`iCombatLimit` は 100。複製元の 0 のままだと攻撃できない）。`EraCombats` 3・4・6・9・14・20・24、`bAttackOnlyInOwnBorders`、`RefugeImprovements` は要塞。検証用社会制度で志向を得ると、新しく作る労働者がこのユニットになる。
- 確認: 戦闘力が時代で上がる／領土の中では攻撃でき、外ではできない／労働者をオートにして敵を近づけると要塞へ移る。

## `UNIT_TEST_COMMANDER`（検証用指揮官）・`UNITCOMBAT_TEST_COMMANDER`・`PROMOTION_TEST_TACTIC_CITY`・`PROMOTION_TEST_TACTIC_HOME`

- 2026-12-30。志向の `Commander` の確認用（`docs/test-data.md` の `TRAIT_TEST_COMMANDER`）。
- 指揮官: 戦闘力 0・移動 2・建造不可（大将軍の 3D を流用）。`bNoGrantedExperience`（2027-01-02）。兵科は「検証用指揮官」で、2 つの戦術の昇進はこの兵科だけが取れる。
- `PROMOTION_TEST_TACTIC_CITY`: 都市攻撃 +20%。`PROMOTION_TEST_TACTIC_HOME`: 自国の領土で +20%（`ConditionalCombat/iInBorders`）。
- `PROMOTION_TEST_PRESENCE_OWN`・`PROMOTION_TEST_PRESENCE_FOREIGN`・`PROMOTION_TEST_PRESENCE_ENEMY`（2027-01-01）: `Presences` と `FreeXP/iTurns` の確認用。この兵科が取れる。自国の都市で軍事ユニットの生産 +20%・2 マス以内の戦闘力 +10%・3 ターンごとに経験値 1 ／ 他国の首都で 2 ターンごとに態度 +1（+3 まで、去ると 1 ターンに 1 戻る）・隠れた態度 ／ 敵の都市への攻撃 +10%・戦争計画・必ず交渉に応じる。自動テスト `presence`・`presenceAI`、説明文は `textsPresence`（大スパイに昇進を直接与える）。
- `CIVIC_TEST_COMBAT_LEVEL`: `TRAIT_TEST_COMBAT_LEVEL` を与える（`docs/test-data.md`）。

## `IMPROVEMENT_TEST_OUTPOST`・`IMPROVEMENT_TEST_OUTPOST_GROWN`・`BUILD_TEST_OUTPOST`（検証用アウトバック）

- 2026-12-31。`docs/tags/improvement.md` の `Outpost`。陸の資源の上だけ（`BonusTypeStructs`）。`BUILD_TEST_OUTPOST` は `TRAIT_TEST_OUTPOST` を持つ文明の労働者が作れる（`UnitsFromBuild` は `BUILD_ROAD`）。
- `bClaimsPlot` 1。`Outpost`: 都市圏の外（`bOutsideCityRadius`）、都市から 6 マス以内、他の文明の都市は 2 マス、失ったときの金銭は成長前 50・成長後 150（標準速度）。`iCulture` 20、成長後は `iCultureRange` 1。成長は 30 ターン（`bUpgradeUnworked`）。
- `IMPROVEMENT_TEST_CLAIM`・`BUILD_TEST_CLAIM`（検証用の領有）: `Outpost` のない `bClaimsPlot`。金の上ならどこでも作れて、領土になる。成長しない。自動テスト `claimsPlot`。
