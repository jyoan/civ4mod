# 建物・文明のタグ

## 建物

### `BuildingInfo/iPlotRadius`

- ファイル: `CIV4BuildingInfos.xml`
- その建物（陳腐化していないもの）がある都市の都市圏の半径を ○ にする（持ち主の半径の方が広ければそちら。最大 4）。
- FFH2 と同じ名前。
- 説明文は `TXT_KEY_BUILDING_PLOT_RADIUS`（「都市圏の半径3」）。
- 建設は止めない。
- `PlotRadiusCultureLevel`（文化レベル）を書くと、都市がその文化レベル以上のときだけ効く（説明文 `TXT_KEY_BUILDING_PLOT_RADIUS_CULTURE`「文化レベルが未熟以上で都市圏の半径3」）

### `AngryYieldChanges`、`AngryCommerceChanges`、`UnhealthyYieldChanges`、`UnhealthyCommerceChanges`（`BuildingInfo`・`TraitInfo`・`CivicInfo`）

- ファイル: `CIV4BuildingInfos.xml`、`CIV4TraitInfos.xml`、`CIV4CivicInfos.xml`
- 怒っている市民 1 人（`angryPopulation()`）、または不衛生 1（`-healthRate()`。食料が減る分）につき、産出や商業を足す。
- FFH2 のカラビムの建物に近い。
- 建物はその都市だけ（数と陳腐化を反映）、志向と社会制度は全都市に効く。
- 基本値に足すので、都市の産出や商業の修正を受ける。
- `CvCity::updateMiseryChanges()` が、都市の `doTurn`（成長と生産の前）と、人間のプレイヤーの都市の `AI_updateAssignWork()` で計算する。
- 怒りや不衛生はさまざまな所で変わるが、その多くで市民の配置が再計算の対象（`AI_setAssignWorkDirty`）になるので、それに合わせて計算し直す（人口、建物、社会制度、幸福など）。
- これに乗らない変化（`changeFeatureGoodHealth` など）は次のターンから。
- AI の都市は `doTurn` だけ。
- 都市画面の建物の一覧にも出す（`CyCity.getMiseryYieldByBuilding`・`getMiseryCommerceByBuilding`）。
- 説明文は `TXT_KEY_MISERY_PER_ANGRY`・`TXT_KEY_MISERY_PER_UNHEALTHY`、都市の内訳は怒りと不衛生で別の行に出る（`TXT_KEY_MISC_HELP_YIELD_ANGRY`・`_UNHEALTHY`、`TXT_KEY_MISC_HELP_ANGRY_COMMERCE`・`TXT_KEY_MISC_HELP_UNHEALTHY_COMMERCE`）。
- 計算結果はセーブに入る（`CvCity` の `uiFlag` 4）

### `BuildingInfo/PrereqAndSettledSpecialists`、`PrereqOrSettledSpecialists`

- ファイル: `CIV4BuildingInfos.xml`
- `<PrereqAndSettledSpecialist>` / `<PrereqOrSettledSpecialist>`（`SpecialistType` + `iNumSettled`（省略時 1））を何個でも書ける。
- `PrereqAndSettledSpecialists` は書いたすべての種類、`PrereqOrSettledSpecialists` はどれか 1 つの種類の偉人が、その都市に ○ 人以上定住していないと建てられない（両方を書くと両方が必要。ex 氏の CivGoldEmpires の中心地を参考にした）。
- 数えるのは定住した偉人（`CvCity::getAddedFreeSpecialistCount`。建物が与える無償の専門家は含めない）。
- BtS の資源などの前提と同じく、建築中も毎ターン確かめ、満たさなくなると生産の列から外れる（生産力は建物に残る）。
- 都市の定住した偉人は占領でも引き継がれて減らないので、実際に外れるのは Python やイベントで減らしたときだけ。
- 生産の一覧には条件を満たさなくても灰色で出る（`bTestVisible` の後で判定）。
- 説明文は「必要条件: 定住した偉大な商人1人 と 定住した偉大な芸術家1人」「必要条件: 定住した偉大な科学者1人 または 定住した偉大な技術者2人」（`TXT_KEY_SETTLED_SPECIALIST_NUM` と BtS の `TXT_KEY_AND` / `TXT_KEY_OR`。`CvGameTextMgr::buildPrereqSettledSpecialistsString`）で、ペディアでは常に、ゲーム中はそれぞれ満たさないときだけ表示

### `BuildingInfo/PrereqOrBuildingClasses`、`PrereqNotInCityBuildingClasses`、`CityPrereqs/iPopulation`、`CityPrereqs/CultureLevel`

- ファイル: `CIV4BuildingInfos.xml`
- 建物の前提（Caveman2Cosmos の同名に近いタグを参考にした。第 1 段階）。
- 別々のタグはすべて満たす必要がある。
- `PrereqOrBuildingClasses`（`<BuildingClassType>` の並び）: この都市にどれかの建物がある。
- `PrereqNotInCityBuildingClasses`（同じ書式）: この都市に書いた建物が 1 つもない。
- 片方向なので、お互いを排他にするには両方の建物に書く。
- どちらも BtS の `BuildingClassNeededs` と同じく建物クラスで書くので固有建物でも通り、陳腐化した建物も「ある」と数え、その文明に建物がないクラスは無視する（`PrereqOrBuildingClasses` で使えるクラスが 1 つもなければ条件なし）。
- `CityPrereqs/iPopulation`: 都市の人口が ○ 以上。
- **生産の列に入れるときだけ**確かめる（`bContinue`。奴隷制や飢餓で減っても途中で外れない）。
- `CityPrereqs/CultureLevel`（`CULTURELEVEL_*`）: 都市の文化レベルが ○ 以上。
- 4 つとも生産の一覧には灰色で出る（`CvCity::canConstruct` の `bTestVisible` の後で判定）。
- 人口以外は建築中も確かめ、満たさなくなると生産の列から外れる（生産力は建物に残る）。
- 両方の排他の建物を列に入れた場合は、先に完成した時点でもう片方が外れる。
- 無料で配られる建物には効かない。
- すでに建っている建物が条件を失って消えることもない。
- そのつど判定するのでセーブデータは変わらない。
- 説明文（`CvGameTextMgr::buildBuildingRequiresString`。ペディアでは常に、ゲーム中は満たしていない条件だけ）: `TXT_KEY_REQUIRES` + `TXT_KEY_OR`（「必要条件: 兵舎 または 穀物庫」）、`TXT_KEY_BUILDING_NOT_IN_CITY`（「同じ都市に建てられない: 兵舎, 城」）、`TXT_KEY_BUILDING_PREREQ_POPULATION`（「必要条件: 人口3以上」）、`TXT_KEY_BUILDING_PREREQ_CULTURE_LEVEL`（「必要条件: 文化レベル未熟以上」）。
- C2C の `PrereqInCityBuildings` は BtS の `BuildingClassNeededs` と同じ働きなので作っていない。
- キャッシュの形式: `CvBuildingInfo` `uiFlag=11`

### `BuildingInfo/CityPrereqs/OrTerrains`、`CityPrereqs/OrFeatures`、`CityPrereqs/RawVicinityBonuses`、`CityPrereqs/VicinityBonuses`、`CityPrereqs/OrImprovements`

- ファイル: `CIV4BuildingInfos.xml`
- 建物の前提の第 2 段階（C2C の Vicinity を参考にした）。
- 都市圏に条件を求める。
- リストの中はどれか 1 つ、別々のタグはすべて必要。
- 書式はそれぞれ `<TerrainType>`・`<FeatureType>`・`<BonusType>`・`<BonusType>`・`<ImprovementType>` の並び。
- 今の半径の内側（`getNumCityPlots`。3 周目も数える）の、自チームのタイルだけを数える。
- 別の都市が働かせているタイルも数える。
- `CityPrereqs/OrTerrains`: `TERRAIN_HILL` / `TERRAIN_PEAK` は丘陵・山岳のタイルを指す（丘陵のタイルは元の地形でも数える。山岳のタイルは `TERRAIN_PEAK` だけ）。
- `CityPrereqs/RawVicinityBonuses`: 資源があれば未開発でも可。
- チームに公開されている資源だけ数える（C2C と違い、一覧から隠れた資源が分からない）。
- `CityPrereqs/VicinityBonuses`: 開発済みの資源。
- `CvPlot::updatePlotGroupBonus` の条件のうち陳腐化・技術（`TechCityTrade`）・施設（都市のタイルなら施設なし）だけを見る。
- C2C と違い、交易網への接続と建物が生む資源は問わない。
- 表示: 地形・特徴・未開発の資源は満たさないと**一覧に出ない**（`CvCity::canConstruct` の `bTestVisible` より前。都市では変えにくいため）。
- 開発済みの資源と施設は灰色。
- どれも建築中に満たさなくなると生産の列から外れる（生産力は残る）。
- **`isValidBuildingLocation` には入れない**（`CvPlayer::acquireCity` が占領時に建物を残すかの判定に使うので、入れると建物が消える）。
- すでに建っている建物が消えることはない。
- そのつど判定するのでセーブデータは変わらない。
- リストが空の建物はタイルを調べない。
- 説明文（`CvGameTextMgr::buildPrereqVicinityString`。ペディアでは常に、ゲーム中は満たしていない条件だけ）: `TXT_KEY_BUILDING_PREREQ_VICINITY`（「必要条件: 都市圏に 森 または ジャングル」）・`TXT_KEY_BUILDING_PREREQ_VICINITY_DEVELOPED`（「必要条件: 都市圏に開発済みの 鉄 または 銅」）。
- キャッシュの形式: `CvBuildingInfo` `uiFlag=12`

### `BuildingInfo/PrereqAndCivics`、`PrereqOrCivics`

- ファイル: `CIV4BuildingInfos.xml`
- 建物の前提の第 3 段階（C2C の同名タグを参考にした）。
- 書式は `<CivicType>` の並び。
- `PrereqAndCivics` は書いた社会制度をすべて、`PrereqOrCivics` はどれか 1 つを採用していないと建てられない（`CvPlayer::canConstruct` の `bTestVisible` の後で判定するので灰色で出る）。
- 建築中に満たさなくなると生産の列から外れる（生産力は残る）。
- すでに建っている建物の効果は社会制度を変えても残る（C2C の `bRequiresActiveCivics` は作っていない）。
- 無料で配られる建物には効かない。
- そのつど判定するのでセーブデータは変わらない。
- 社会制度は建物より後に読み込まれるので、種類を文字列のまま持ち（キャッシュにも文字列で書く）、`CvBuildingInfo::readPass3()` で番号に変える。
- 名前の誤りは XML Error のメッセージで知らせる。
- 説明文は `TXT_KEY_REQUIRES` + `TXT_KEY_AND` / `TXT_KEY_OR`（「必要条件: 原始部族社会 と 精霊崇拝」「必要条件: 世襲統治 または 検証用社会制度」。`CvGameTextMgr::buildPrereqCivicsString`。ペディアでは常に、ゲーム中は満たしていない条件だけ）。
- キャッシュの形式: `CvBuildingInfo` `uiFlag=13`

### `BuildingInfo/bPrereqMetAllCivs`

- ファイル: `CIV4BuildingInfos.xml`（`PrereqOrCivics` の次）
- 2026-12-25（平和宮）。生き残っているすべての文明に出会っていないと、建て始められない（`CvTeam::hasMetAllCivs`）。属国も数える。蛮族・小文明・滅びた文明は数えない。
- 生産の一覧には灰色で出る（`CvPlayer::canConstruct` の `bTestVisible` の後で判定）。
- 確かめるのは生産の列に入れるときだけ。建て始めてから新しい文明（独立した植民地など）が現れても、列から外れない。
- 説明文: ペディアでは「存在するすべての文明との遭遇が必要」（`TXT_KEY_BUILDING_REQUIRES_MET_ALL_CIVS`）、ゲーム中は満たしていないときだけ「まだ出会っていない文明がある」（`TXT_KEY_BUILDING_HAVENT_MET_ALL_CIVS`）。まだ知らない文明の数や名前は出さない。
- Python: `CvBuildingInfo.isPrereqMetAllCivs()`、`CyTeam.hasMetAllCivs()`
- キャッシュの形式: `CvBuildingInfo` `uiFlag=25`
- 検証: `BUILDING_TEST_CONGRESS`

### `BuildingInfo/TechChanges/Commerces`、`TechChanges/Yields`、`TechChanges/Happiness`、`TechChanges/Health`、`TechChanges/Specialists`

- ファイル: `CIV4BuildingInfos.xml`
- 建物の成長の第 1 段階（C2C の同名タグを参考にした）。
- チームがその技術を持つ間、陳腐化していない建物 1 つにつき効果が増える。
- 書式はそれぞれ `<TechCommerceChange>`（`TechType` + `CommerceChanges`）、`<TechYieldChange>`（`TechType` + `YieldChanges`）、`<TechHappinessChange>`（`TechType` + `iHappiness`。マイナス可）、`<TechHealthChange>`（`TechType` + `iHealth`。マイナス可）、`<TechSpecialistChange>`（`TechType` + `SpecialistType` + `iSpecialistCount`）を何個でも。
- C2C の商業は 100 で +1 だが、この Mod は BtS の商業と同じ整数（`CommerceChanges` の 1 で +1）。
- 読み込むと 1 つの `CvBuildingInfo::m_aBuildingChanges`（`BuildingChange`: 何に依存するか・効果の種類・番号・値）にまとめる。
- 判定は `CvCity::isBuildingChangeActive`、1 つの建物の合計は `CvCity::getBuildingChangeTotal`。
- 商業は `getBuildingCommerceByBuilding` でそのつど計算する。
- 産出は世界遺産の分と同じく `CvCity::calculateDynamicBuildingYield` / `updateDynamicBuildingYields` が差分だけ `m_aiBaseYieldRate` に足す（`m_aiDynamicBuildingYield`）。
- 幸福・衛生は `updateExtraBuildingHappiness` / `updateExtraBuildingHealth` に足す。
- 専門家の枠は `CvCity::updateBuildingChangeSpecialists` が差分だけ足す（`m_paiBuildingChangeSpecialist`。セーブに保存、`CvCity` の `uiFlag=3`）。
- 計算し直すのは、建物の増減と陳腐化（`processBuilding`）、技術の増減（`CvTeam::processTech` の最後の `CvPlayer::updateBuildingChangeEffects`。チームの全プレイヤー）。
- 都市画面の産出の内訳では「建造物」の小計に含まれる。
- 説明文は `CvGameTextMgr::buildBuildingChangesString` が常にすべて出す（「技術「陶器」で: +2[金] +1[研究]」「技術「筆記」で: 科学者の枠+1」。`TXT_KEY_BUILDING_CHANGE_TECH` / `TXT_KEY_BUILDING_CHANGE_SPECIALIST`）。
- キャッシュの形式: `CvBuildingInfo` `uiFlag=14`。
- Python は `CvBuildingInfo.getNumBuildingChanges()` と `getBuildingChangeSourceType(i)` / `Source` / `Effect` / `Index` / `Value`

### `BuildingInfo/BonusCommerceChanges`、`BonusYieldChanges`、`VicinityBonusYieldChanges`

- ファイル: `CIV4BuildingInfos.xml`
- 建物の成長の第 2 段階（C2C の `BonusCommercePercentChanges`・`BonusYieldChanges`・`VicinityBonusYieldChanges` を参考にした。商業は C2C と違い整数）。
- 書式はそれぞれ `<BonusCommerceChange>`（`BonusType` + `CommerceChanges`）、`<BonusYieldChange>` / `<VicinityBonusYieldChange>`（`BonusType` + `YieldChanges`）を何個でも。
- `BonusCommerceChanges` / `BonusYieldChanges` は都市がその資源を使えるとき（`hasBonus`。交易網）、`VicinityBonusYieldChanges` は都市圏にその資源が開発済みのとき（`CvCity::hasVicinityBonus`。`CityPrereqs/VicinityBonuses` と同じ判定で、交易網への接続は問わない）に、陳腐化していない建物 1 つにつき増える。
- 第 1 段階と同じ `m_aBuildingChanges` に入る（依存先 `BUILDINGCHANGE_SOURCE_BONUS` / `VICINITY_BONUS`）。
- 計算し直すのは、資源の増減（`CvCity::updateBuildingChangesForBonus`。`processBonus` の中ではなく呼び出し側に置く。`changeNoBonusCount` は資源を失う前に `processBonus` を呼ぶため）、建物の増減。
- 都市圏の資源はターンの初め（`CvCity::doTurn`）にも計算し直すので、施設を作ったりタイルを失ったりした分は**次のターンに**反映される。
- ただし、その変化で都市が資源を使えるようになった・使えなくなったときは、同じ建物が `BonusCommerceChanges` / `BonusYieldChanges` でその資源に依存していれば、`updateBuildingChangesForBonus` がすべて計算し直すので、都市圏の分もその時点で変わる。
- 説明文は `TXT_KEY_BUILDING_CHANGE_BONUS`（「資源「銅」で: +2[金]」）・`TXT_KEY_BUILDING_CHANGE_VICINITY_BONUS`（「都市圏に開発済みの資源「鉄」で: +2[食料]」）。
- データの形式は第 1 段階と同じなので、キャッシュの `uiFlag` は上げていない

### `BuildingInfo/iHappinessPercentPerPopulation`、`iHealthPercentPerPopulation`

- ファイル: `CIV4BuildingInfos.xml`
- 建物の成長の第 3 段階（C2C の同名タグを参考にした）。
- 陳腐化していない建物 1 つにつき、都市の人口 × ○ ÷ 100 の幸福・衛生（0 に向けて切り捨て。50 なら人口 2 につき +1、-25 なら人口 4 につき不幸・不衛生 +1）。
- `CvCity::getBuildingPopulationHappiness` / `getBuildingPopulationHealth` の値を `getBuildingHappiness`・`getBuildingGoodHealth` / `getBuildingBadHealth` と `updateExtraBuildingHappiness` / `updateExtraBuildingHealth` に足す。
- 人口が変わると `CvCity::setPopulation` で計算し直し、建物の増減と陳腐化は `processBuilding` が計算し直す。
- セーブデータは変わらない。
- 説明文は `TXT_KEY_BUILDING_PER_POPULATION`（「人口2につき: +1[幸福]」。100 を割り切れない値は「人口100につき: +30[幸福]」。`CvGameTextMgr::buildPerPopulationString`）。
- キャッシュの形式: `CvBuildingInfo` `uiFlag=15`

### `BuildingInfo/GlobalBuildingExtraCommerces`

- ファイル: `CIV4BuildingInfos.xml`
- 建物の成長の第 4 段階（C2C の同名タグを参考にした。C2C は建物の種類で書くが、固有建物でも効くようにクラスで書く。商業は整数）。
- `<GlobalBuildingExtraCommerce>`（`BuildingClassType` + `CommerceChanges`）を何個でも。
- この建物（陳腐化していないもの）を持つ間、持ち主の**全都市**の指定した建物クラスの建物の商業が、1 つにつき +○ 増える。
- この建物を複数持てば足し算。
- 効果を受ける建物も陳腐化していない間だけ。
- 合計は `CvPlayer::m_paiBuildingClassExtraCommerce`（クラス × 商業。セーブに保存、`CvPlayer` の `uiFlag=5`）に持ち、`CvCity::processBuilding` で足し引きする（建設・破壊・陳腐化・都市の獲得と喪失）。
- 変わると持ち主の全都市の `updateBuildingCommerce` を呼ぶ。
- `getBuildingCommerceByBuilding` に足すので、都市画面の建物の一覧にも出る。
- 説明文は `TXT_KEY_BUILDING_GLOBAL_EXTRA_COMMERCE`（「全都市の図書館: +1[研究]」。`CvGameTextMgr::buildGlobalBuildingExtraCommercesString`。その文明に建物がないクラスは出さない）。
- キャッシュの形式: `CvBuildingInfo` `uiFlag=16`。
- Python は `CyPlayer.getBuildingClassExtraCommerce(eBuildingClass, eCommerce)`、`CvBuildingInfo.getNumGlobalBuildingExtraCommerces()` / `getGlobalBuildingExtraCommerceClass(i)` / `Type` / `Value`

### `BuildingInfo/FeatureYieldChanges`

- ファイル: `CIV4BuildingInfos.xml`（`GlobalBuildingExtraCommerces` の次）
- 2026-12-24。イロコイのロングハウスのため（Civ5 の「働いている森のタイルの生産力 +1」）。
- `<FeatureYieldChange>`（`FeatureType` + `YieldChanges`）を何個でも。負の値も可（タイルの産出は 0 より下がらない）。
- この建物（陳腐化していないもの）のある都市の都市圏で、その地形の特徴（森林など）のタイルの産出が変わる。BtS の `RiverPlotYieldChanges` と同じ仕組み（市民が働いているかに関係なくタイルの値が変わり、産出になるのは働いているタイルだけ。通行できないタイルは除く）。
- 1 つのタイルに 2 つの都市の都市圏が重なるときは、そのタイルを受け持つ都市（`getWorkingCity`）の建物だけが効く。
- 値は保存しない。タイルが都市に聞き（`CvPlot::getBuildingFeatureYieldChange` → `CvCity::getFeaturePlotYield`）、都市はタグを持つ建物だけを調べる。建物の建設・破壊・陳腐化で都市圏のタイルを計算し直す（`CvCity::processBuilding` の `updateYield`）。
- 志向の `FeatureEffects/YieldChangeList` と足し算。黄金期の判定（産出が 1 以上のタイル）にも入る。
- AI: 建物の価値に、都市圏のその特徴のタイルの数 × 産出 × 4 を足す（川沿いのタイルと同じ。`CvCityAI::AI_buildingFeatureYieldValue`）。AI の労働者が伐採するかどうかには入れていない（志向の産出も同じ）。
- 説明文: `TXT_KEY_BUILDING_FEATURE_PLOTS`（「森林のタイル: +1[生産力]」）。
- キャッシュの形式: `CvBuildingInfo` `uiFlag=22`。
- Python は `CvBuildingInfo.isFeatureYieldChange()`・`getFeatureYieldChange(iFeature, iYield)`、`CyCity.getFeaturePlotYield(eFeature, eYield)`

### `BuildingInfo/WorldWonderYieldChanges`、`WorldWonderCommerceChanges`、`GlobalWorldWonderYieldChanges`、`GlobalWorldWonderCommerceChanges`

- ファイル: `CIV4BuildingInfos.xml`
- 世界遺産の数に比例する効果（ex 氏の CivGoldEmpires の博物館・観光案内所）。
- `WorldWonder…` はその都市にある世界遺産 1 つにつき、`GlobalWorldWonder…` は持ち主の全都市の世界遺産 1 つにつき、`Yield…`（`<iYield>` は食料・生産・商業）は都市の産出に、`Commerce…`（`<iCommerce>` は金・研究・文化・諜報）は建物の商業に足す。
- 世界遺産は陳腐化したものも数える（`CvCity::getNumWorldWonders`。BtS の 1 都市の世界遺産の上限と同じ数え方）。
- 効果を持つ建物は陳腐化していない間だけ効く。
- 商業は `CvCity::getBuildingCommerceByBuilding` でそのつど計算する。
- 産出は `m_aiBaseYieldRate` に足した分を都市ごとに `CvCity::m_aiDynamicBuildingYield` に持ち（セーブに保存、`CvCity` の `uiFlag=2`）、差分だけ足し引きする（`CvCity::updateDynamicBuildingYields`）。
- 計算し直すのは、世界遺産の数が変わったとき（`CvCity::changeNumWorldWonders`。建設・破壊・都市の獲得と喪失）と、効果を持つ建物が増減・陳腐化したとき（`CvCity::processBuilding`）で、持ち主の全都市（`CvPlayer::updateWorldWonderEffects`）。
- 既存のセーブでは、産出の分は次に世界遺産か効果を持つ建物が増減したときに付く。
- 説明文は BtS の産出・商業の書式で「この都市の世界遺産1つにつき: +4[商業]」「所有する世界遺産1つにつき: +1[文化]」（`TXT_KEY_BUILDING_PER_CITY_WORLD_WONDER` / `TXT_KEY_BUILDING_PER_WORLD_WONDER`）。
- キャッシュの形式: `CvBuildingInfo` `uiFlag=10`。
- Python は `CyPlayer.getNumWorldWonders()`

### `BuildingInfo/PyOnBuilt`、`PyOnBeginTurn`、`PyOnCityAcquired`、`PyOnCityLost`

- ファイル: `CIV4BuildingInfos.xml`
- 建物の Python フック（Python の式）。2026-12-20 から `Actions` と同じ出来事になった（`CvInfoEvents.h`。`docs/tags/actions.md`）。旧 getter `getPyOnBuilt` などは無い（`getPythonHookByTag`）。
- `PyOnCityAcquired` / `PyOnCityLost`（2026-12-20）: その建物がある都市を手に入れた / 失ったとき（`CvPlayer::acquireCity`。名前は `pCity`（新しい持ち主の都市）・`pPlayer`・`eBuilding` と `iOldOwner` か `iNewOwner`・`bConquest`・`bTrade`）。
- `PyOnBuilt`: 都市が生産で建物を完成したとき（`CvCity::popOrder`。無料の建物・イベント・Python で置いた建物では呼ばない）。
- `PyOnBeginTurn`: その建物を持つ都市（陳腐化していないもの。`getNumActiveBuilding`）の毎ターン、成長と生産の前（`CvCity::doTurn`。建物 1 種類につき 1 回）。
- 使える名前は `pCity`・`pPlayer`（持ち主）・`eBuilding`。
- フックで都市を消さない。
- 式は `EntryPoints\CvHookInterface.py` が `eval` する（ファイルの先頭に、フックごとの呼ばれる時点・使える名前・サンプル・決まりをまとめてある）。
- 共通の関数は `CvHookUtils.py`（`gainGold`・`createUnits`・`addPromotion`・`healUnit`・`addCulture`・`isOnFeature` など。志向・呪文の Python からも使える）。
- ワールドビルダーでは呼ばない。
- キャッシュには文字列で書く。
- 説明文にはフックの効果を出さないので、`Help` に書く

### `BuildingInfo/iBaseFreeUnits`

- 社会制度・志向の同じ名前のタグと同じく、ユニット費のかからないユニットの数。建物 1 つにつきその数だけ増える（都市を失えば減る）。
- 軍事ユニットの追加の維持費（平和主義）の枠には効かない。
- 説明文は社会制度の行（`TXT_KEY_CIVIC_FREE_UNITS`）。
- キャッシュの形式: `CvBuildingInfo` `uiFlag=19`

### `BuildingInfo/ExtraTrainedUnits`

- 志向の同名のタグと同じ（`docs/tags/trait-military.md`）。その建物がある都市だけで効き、`iEveryTimes` は都市ごとに数える。

## 文明

### `CivilizationInfo/Traits`

- ファイル: `CIV4CivilizationInfos.xml`
- 文明が持つ志向（書式は指導者の `<Traits>` と同じ）。
- `CvPlayer::hasTrait()` は「指導者 または 文明」が持っていれば真。
- 両方が同じ志向を持っても効果は 1 回分。
- カスタムゲームの指導者の一覧の略称（`parseLeaderShortTraits`。exe は指導者だけを渡す）にも出す。
- 指導者が複数の文明に属するときは、すべての文明に共通する志向だけ。
- 「指導者制限なし」で別の文明と組み合わせても、略称は元の文明のまま

### `CivilizationInfo/UniqueBuilds`

- ファイル: `CIV4CivilizationInfos.xml`
- 文明から固有の施設を設定する。
- `<UniqueBuild>`（`BuildType` + `bUniqueBuild`）を何個でも書ける。
- 書いた作業は、その文明のプレイヤーが実行できる。
- `PrereqOrTraits` と併用すると、どちらかを満たせばよい。
- どの文明にも書かれず `PrereqOrTraits` もない作業は従来どおり全員ができるが、**どこかの文明に書かれた作業は、その文明（と `PrereqOrTraits` の志向）だけ**になる（`CvBuildInfo::isCivilizationUnique`、`CvPlayer::hasBuildPrereq`）。
- 作業に `ReplacedBuild` を書けば、その文明では元の作業の代わりに出る。
- `UnitsFromBuild`・`ReplacedImprovement` などはこれまでと同じ。
- 作業は文明より先に読み込まれるので、名前を直接書ける。
- 説明文: 文明の説明に `TXT_KEY_UNIQUE_IMPROVEMENTS`（施設がある文明だけ。文明の志向 `Traits` で得る施設も含む。指導者の志向は含まない）、施設の説明に `TXT_KEY_IMPROVEMENT_CIVILIZATIONS`（`UniqueBuilds` の文明）。
- ペディアの文明のページに「固有の施設」の段を出す（`CvPediaCivilization.py`。施設がない文明は従来と同じ配置）。
- 道路などの施設でない作業も設定できるが、説明文とペディアには出ない。
- キャッシュの形式: `CvCivilizationInfo` `uiFlag=2`。
- Python は `CvCivilizationInfo.isUniqueBuild(i)` / `isBuildOfCivilization(i)`

### 文明: `iStartBiasCoastal`・`iStartBiasRiver`・`iStartBiasLake`・`StartBiasLatitudes`・`StartBiasTerrains`・`StartBiasFeatures`・`StartBiasBonuses`。志向: `StartBias`（`iCoastal`・`iRiver`・`iLake`・`Latitudes`・`Terrains`・`Features`・`BonusBiases`）

- ファイル: `CIV4CivilizationInfos.xml` / `CIV4TraitInfos.xml`
- 志向の側は 2026-11-23 に `<StartBias>` の子に移し、名前から `StartBias` を省いた（`StartBiasBonuses` は `BonusBiases`。`<NoObsolescence><Bonuses>` と Schema の要素名が重なるため）。
- 中の項目（`StartBiasTerrain` など）は文明と同じ。
- `<StartBias>` には `SeaStart`（`trait-territory.md`）も書く。
- 以下は文明の名前で書く。
- 開始位置のバイアス（Civ5・6）。
- 開始位置は、プレイヤーごとに都市を建てる価値の一番高いタイルを選ぶ（`CvPlayer::findStartingPlot`）ので、その価値に % を足す（合計が -100% 未満なら 0）。
- `iStartBiasCoastal`: 開始タイルが海（湖でない。`MIN_WATER_SIZE_FOR_OCEAN`）に面していれば。
- `iStartBiasRiver`: 川沿いなら。
- `iStartBiasLake`（2026-12-25）: 都市圏（既定の半径の 21 タイル）の湖 1 タイルごとに。湖と海の沿岸は同じ地形なので、`StartBiasTerrains` では湖だけを好めない。説明文は `TXT_KEY_START_BIAS_LAKE`。文明のキャッシュの `uiFlag` 4。
- `StartBiasLatitudes`（志向は `Latitudes`。中は `StartBiasLatitude`。2026-12-31）: 開始タイルの緯度が `iMinLatitude`〜`iMaxLatitude`（両端を含む。省略は -90 と 90）なら `iStartBias` %。最初は南半球だけの `iStartBiasSouth` だったが、同じ日に緯度の範囲に変えた（公開していないので旧名は読まない）。
  - 緯度は南が負（`CvPlot::getLatitude` の絶対値をとる前の値）。重なる範囲は足す。最小が最大より大きいと、起動時に「XML Error」で知らせる。
  - プラスは都市圏の大きさ（21 タイル）以上の陸地だけに掛ける（小島を選ばないように）。
  - DLL の開始位置（Continents など）では、先に大陸を選ぶ `findStartingArea` の価値にも、大陸のタイルの平均の % を足す（`CvPlayer::getStartBiasAreaValue`）。その緯度のない地図（南半球なら Great Plains・Oasis・Boreal）では効かない。
  - 説明文は `CvGameTextMgr::getStartBiasLatitudeText`（Python も同じ。「南緯20度から南緯45度+100%」。半球全体なら「南半球」「北半球」）。文明のキャッシュの `uiFlag` 6。
- `StartBiasTerrains`（`TerrainType` + `iStartBias`）・`StartBiasFeatures`（`FeatureType` + `iStartBias`）・`StartBiasBonuses`（`BonusType` + `iStartBias`）: 都市圏（既定の半径の 21 タイル）の 1 タイルごとに。
- 丘陵は `TERRAIN_HILL` と下の地形の両方、山岳は `TERRAIN_PEAK` として数える。
- 文明と、そのプレイヤーの志向（指導者・文明・開始時の志向）の値を合計する。
- マイナスで避ける。
- 大きな値ならほぼ必ずそこになる。
- 開始位置を決めたあとの BtS の調整は、そのプレイヤーのバイアスが正の地形の特徴・地形・山岳を消さない・変えない（`CvPlayer::getStartBiasFeature` / `getStartBiasTerrain`。`CvGame::normalizeRemoveBadFeatures` は食料も生産も上がらない特徴（ジャングルなど）を都市圏からすべて、その外側 2 タイルからは半分ほど消し、`normalizeRemoveBadTerrain` は食料の少ない地形（砂漠など）を変え、`normalizeRemovePeaks` は 3 タイル以内の山岳を丘陵にするので、BtS のままではジャングルや砂漠や山岳のバイアスがほとんど効かなかった）。
- 地図スクリプトがこれらの調整を Python で置き換える場合は効かない。
- Python で開始位置を決める地図スクリプト（`findStartingPlot` を上書き）の多く（Pangaea・Terra・Earth2・Tectonics・Archipelago・Highlands など）は共通の `CvMapGeneratorUtil.findStartingPlot` を呼ぶので、そこでも同じバイアスを掛ける（`CyPlayer.hasStartBias()`・`getStartBiasValue(pPlot, iFoundValue)`。`CvMapGeneratorUtil.py` は Warlords(J) のコピー）。
- 独自の方法で開始位置を決める地図スクリプト（Inland_Sea、`assignStartingPlots` を上書きするものの一部）では効かない。
- DLL の `findStartingPlot`（Continents・Fractal など）は、先に `findStartingArea` で大陸を選び、その中でだけバイアスを掛ける（選ばれた大陸に好む地形がなければ効かない）。
- チームの仲間を近づける開始位置の入れ替え（`normalizeStartingPlotLocations`）で崩れることがある。
- 説明文: 志向に `TXT_KEY_START_BIAS`、文明の説明（開始時の画面以外）に `TXT_KEY_START_BIAS_HEADING`。
- 志向の資源のリストは `readPass3()` で番号に変える。
- キャッシュの形式: `CvCivilizationInfo` `uiFlag=3`

## 指導者

### `LeaderHeadInfo/DislikedCivics`、`LeaderHeadInfo/DislikedReligions`、`LeaderHeadInfo/BonusPreferences`

- ファイル: `CIV4LeaderHeadInfos.xml`（`FavoriteReligion` の次）
- 2026-12-23。v3 の「AI を XML で調整する」の段階 3。AI が操作する指導者の好き嫌い。
- 3 つの一覧の項目は同じ形: `DislikedCivic`（`CivicType`）・`DislikedReligion`（`ReligionType`）・`BonusPreference`（`BonusType`）と、`iAttitude`（初期値 0）、`iValuePercent`（初期値 100、0 未満は 0）。
- `CvLeaderHeadInfo::m_aPreferences[LeaderPreferenceTypes]` に入る。指導者は性格（`getPersonalityType`）で決まる（ゲームオプション「ランダムなキャラクター」では、性格のもとの指導者）。
- 態度（`CvPlayerAI::AI_getPreferenceAttitude`。`AI_getAttitudeVal` に足す）:
  - 社会制度: 相手が採用していて、自分は採用していない間。`ReplacedCivic` で置き換えた社会制度も同じに数える（`isCivicOrReplacing`）
  - 宗教: 相手の国教で、自分の国教ではない間
  - 資源: 相手の都市のどれかが持つ間（`CvPlayer::hasBonus`。輸入も含む。FFH2 の `AI_getBadBonusAttitude` と同じ判定）。自分が持っているかは見ない
- 価値（`CvPlayerAI::AI_preferenceValue`。値の絶対値 × (`iValuePercent` - 100)% を足すので、負の値も 100% 未満で下がる）:
  - 社会制度: `AI_civicValue` の最後。革命・技術の評価・取引・投票・諜報に効く。`ReplacedCivic` の元の社会制度が嫌いなら、置き換えた社会制度にも効く
  - 宗教: `AI_religionValue` の最後（国教を選ぶ `AI_bestReligion` など）。宗教を創始する技術の乱数の幅（`AI_bestTech`。「宗教を選択」がオフのとき）と、「宗教を選択」で創始する宗教（`AI_removeDislikedReligions`。100% 未満の宗教は、ほかに残っていないときだけ）にも効く
  - 資源: `AI_bonusVal` の最後。取引の値段（`AI_bonusTradeVal`）・都市の場所選び（`AI_foundValue`）・労働者・略奪など、`AI_bonusVal` を使うすべての所に効く。負の価値にはならないので、嫌いな資源も避けない
- 人間のプレイヤーの値は変えない（オートの労働者・都市、AI から見た人間の値段）。
- 態度の内訳に 1 項目 1 行（`TXT_KEY_MISC_ATTITUDE_DISLIKED_CIVIC`・`..._DISLIKED_RELIGION`・`..._LIKED_BONUS`・`..._DISLIKED_BONUS`。`getAttitudeStringModParts`）。
- ペディアの指導者のページの、志向の下に「好き嫌い（AI が操作するとき）」（`CvGameTextMgr::parseLeaderPreferences`）。文明選択の画面などには出さない（人間が操作すると関係ないため）。
- Python は `CvLeaderHeadInfo.getNumPreferences(iList)`・`getPreferenceType(iList, i)`・`getPreferenceAttitude(iList, i)`・`getPreferenceValuePercent(iList, iType)`。`iList` は 0 が `DislikedCivics`、1 が `DislikedReligions`、2 が `BonusPreferences`。
- キャッシュの形式: `CvLeaderHeadInfo` `uiFlag=1`（ブロックはこの版から）
- 検証: `LEADER_TEST_NORMAL`（`docs/test-data.md`）

### `LeaderHeadInfo/StartLeader`

- ファイル: `CIV4LeaderHeadInfos.xml`（`FavoriteReligion` の次、`DislikedCivics` の前）
- 2026-12-24（五賢帝）。ゲームの途中で `Actions` の `LeaderType` によって就く指導者に、最初の指導者を書く。
- どの文明の `Leaders` にも書かない指導者は、普通は選べない。ゲームオプション「指導者と文明の自由な組み合わせ」（`GAMEOPTION_LEAD_ANY_CIV`）では選べるので、そのときだけ、ゲームの始まりに `StartLeader` の指導者に替える（`CvPlayer::replaceByStartLeader`。呼ぶ所は `replaceReservedLeader`、`CvFoundingVassal.cpp`）。人間も AI も同じ。AI では、ほかのプレイヤーがその指導者を持っていれば替えない。
- 名前（文字列）のまま持ち、使うときに番号にする（自分より後の指導者も書ける）。
- ペディア: `StartLeader` の指導者がいる文明の指導者として、一覧と文明のページに出る（`CvPediaMain.isLeaderOfCiv`）。
- Python は `CvLeaderHeadInfo.getStartLeader()`（なければ空）。
- キャッシュの形式: `CvLeaderHeadInfo` `uiFlag=2`
- 検証: `LEADER_TEST_SUCCESSION_2`

## `LeaderHeadInfo/Agendas`（`Agenda`）、`LiberateAttitudeThreshold`

- ファイル: `CIV4LeaderHeadInfos.xml`（`BonusPreferences` の後ろ、`Traits` の前）
- 2026-12-31（ジョン・カーティン。Civ6 の「Perpetually on Guard」から）。AI が操作する指導者が、相手のどんな行いを好み、嫌うか。同じ日のレビューで、`LiberationAgenda/Liberator`・`Occupier` を種類の一覧に変えた。
- 種類を足すとき: `CvEnums.h` の `AgendaTypes`、名前は `CvLeaderHeadInfo::getAgendaType`、数えるものは `CvPlayer::getAgendaCityNames`、文は `CvGameTextMgr` の態度の内訳とペディアの表、`check_refs.ps1` の名前の一覧。知らない種類と、同じ種類の 2 つ目は、起動時に「XML Error」で知らせる。

| 要素 | 内容 |
|---|---|
| `AgendaType` | `AGENDA_LIBERATED_CITIES`: 相手が征服して解放した都市。`AGENDA_OCCUPIED_CITIES`: 相手が交戦中の敵から征服した都市（元の持ち主がその敵）で、いま持っているもの。講和すれば消える。自分の味方が共通の敵の都市を持っていても同じく数える。 |
| `iAttitudeChange` | 1 つごとに、相手への態度に足す（0 以外。負なら嫌う）。 |
| `iMaxAttitudeChange` | 合計の上限を正の数で書く（0 からこれより離れない）。省略か -1 なら上限なし（2027-01-01 に 0 から変えた）。 |
| `AttitudeText` | 態度の内訳の文のテキストキー。引数は `%D1` 態度、`%s2` 都市の名前。省略なら `TXT_KEY_MISC_ATTITUDE_AGENDA_LIBERATOR`（負の値なら `_BAD`）・`_OCCUPIER`（正の値なら `_GOOD`）。 |
| `PediaText` | ペディアの指導者のページの行。引数は `%D1` 1 都市あたりの値、`%D2` 上限（`%D1` と同じ符号。なければ 0）。省略なら「都市の解放を好む（1都市につき+2、最大+3）」の形。 |
| `LiberateAttitudeThreshold` | AI がこの態度以上の相手に、征服した都市を解放する（下）。 |

- 態度の内訳の都市の名前: 解放は、征服した都市を解放した順（セーブする。`CvPlayer` のブロックの `uiFlag` 19）。占領は、いま持っている該当の都市。区切りは `TXT_KEY_MISC_AGENDA_NAMES`。
- ペディア: 「好き嫌い（AI が操作するとき）」の下に 1 行ずつ。
- AI の解放: `LiberateAttitudeThreshold` がある指導者か、解放に反応する志向（`PyOnCityLiberated`・`Actions` の `OnCityLiberated`・`Liberation`）を持つ AI は、征服した都市を、人間の解放の確認と同じ条件（同じチーム・属国・通行条約）で解放する。通行条約の相手には、態度が `LiberateAttitudeThreshold`（なければ「普通」）以上のときだけ（`CvPlayerAI::AI_liberateCity`）。
- 指導者のキャッシュのブロック `uiFlag` 3。処理は `CvLiberation.cpp`。
- Python: `CvLeaderHeadInfo.getAgendaAttitudeChange(i)`・`getAgendaMaxAttitudeChange(i)`・`getAgendaAttitudeText(i)`・`getAgendaPediaText(i)`（`i` は `AgendaTypes` の番号。0 が `AGENDA_LIBERATED_CITIES`、1 が `AGENDA_OCCUPIED_CITIES`）・`getLiberateAttitudeThreshold()`、`CyPlayer.getNumLiberations()`・`getNumOccupiedCities()`
- 検証: `LEADER_TEST_NORMAL`（解放者 +2・上限 +3、占領者 -3・上限 -4、`ATTITUDE_PLEASED`）、`LEADER_TEST_SUCCESSION_2`（逆の符号と専用の文）。自動テスト `agenda`・`liberateAI`。
