# 実在の文明のデザイン（civ-design ブランチ）

`master` の機能を使って、実在の文明を XML でデザインする。機能の追加は `master` に入れてからマージする（`CLAUDE.md` の git の節）。

## Mod：Trait Workshop: Civilizations（旧 better_trait_mod）

このブランチは、既存の BtS 文明を強化する Mod「Trait Workshop: Civilizations」として配置する（2026-11-14 から。2026-12-04 に better_trait_mod から改名）。

- 配置先は `<BTS>\Mods\Trait_Workshop_Civs\`。`build.bat` の `MODNAME` をこのブランチだけ `Trait_Workshop_Civs` にし、設定ファイル `Trait_Workshop_Civs.ini` を置いた（中身は `Trait_Workshop.ini` と同じ）。`master` は `Trait_Workshop` に配置する
- 起動: `& "<BTS>\Civ4BeyondSword.exe" "mod= mods\Trait_Workshop_Civs"`
- ブランチを切り替えたら、配置し直してキャッシュを消す（`CLAUDE.md`）
- `master` から入る検証用データ（検証用文明など）も含まれる。配布するときに外す

### 作るもの

1. BtS の 11 志向そのものの強化（全指導者に効く）
2. 文明固有の志向（文明の `Traits`）
3. 指導者固有の志向（指導者の志向に 3 つ目として足す）
4. （見送り）文明固有の施設（文明の `UniqueBuilds`。必要ならほかの Mod からグラフィックを持ってくる）
5. （見送り）文明固有のランダムイベント（文明志向を `PrereqOrTraits` に書く。時代の違うものを 1 文明につき 2 つ以上）

2026-11-15 に方針を変え、4 と 5 は見送って、1〜3 の志向だけで先に完成させる。

数文明で型を作ってから広げる。試作は日本・エジプト・モンゴル・オランダ。遊ぶたびに違いが出るよう、効果の重複を避ける（下の「使った効果」と照らし合わせる）。作った能力はあとで入れ替えることもある。

### 11 志向の強化（廃止）

2026-11-30 に廃止。基本志向 11 個は BtS の効果だけに戻した（ゲームオプション「旧志向」と旧版の志向 `TRAIT_*_CLASSIC` も削除）。強化に使っていたタグは、ほかの志向で使ってよい。

### 使った効果（重複を避けるための一覧）

文明志向・指導者志向・固有施設を決めるときは、ここにある効果を使わない。使ったら書き足す。同じタグでも、対象（地形・地形の特徴・資源・配る昇進の中身・条件など）が違えば重複としない。数値だけが違うものは重複とする（2026-11-15 に決定）。

| 効果（タグ） | 使ったところ |
|---|---|
| `FreePromotionSets` + `bNoDamagePenalty` の昇進 | 日本の武士道（2026-12-24 から白兵と火器だけ） |
| `bMilitaryFoodProduction`（余った食料も軍事ユニットの生産に入る）、`iFreeUnitsPopulationPercent` | 日本の石高制（2026-12-24） |
| `bInlandCanals`（2026-11-28 から中立地帯・他国の領土の要塞も） | メフメド２世 |
| `Water/LakeYieldChanges`、`Abilities/bWaterWork`、施設の `bRequiresLake`・`bMakesPassable`（湖の上） | イツコアトル |
| 文明の `iStartBiasLake`（開始位置の湖の好み） | アステカ |
| `MapWrap/bNoWrapX`・`bNoWrapY`・`bOwnerWrapX`・`bOwnerWrapY`（全員の地図の端を切り、自分のユニット・国境・都市圏・交易網だけが越える） | ジウスドラ |
| `Enslavement/iChance` の昇進 | モンテスマ |
| `GoldenAge/iAnarchyPercent`、昇進の `ConditionalCombat/iAnarchy` | フランス |
| `Movement/bRiverNavigation`・`Movement/bFreeEmbark` の昇進 | ヴァイキング |
| `Shipwreck` の昇進 | ヴァイキング |
| `Pillage/bNoMoveCost`・`Pillage/iHealPercent`・`Pillage/iExperience` の昇進 | ラグナル |
| `Hurrys`（`bWondersOnly`・`bIgnoreCostModifier`）、`WonderReplica`（2026-12-25） | 始皇帝 |
| `FeatureEffects/Routes`・`FeatureEffects/Maintain` の森 | イロコイ（2026-12-24 まではアメリカ先住民） |
| `FeatureEffects/Routes`・`Maintain`・`HealthChanges`・`YieldChangeList` のジャングル、`FeatureEffects/Conversions`（森 → ジャングル）、`StartBias/Features` のジャングル | ブラジル（2026-12-24 まではクメールとスーリヤヴァルマン2世） |
| 昇進の `TerrainDoubleMoves`・`TerrainDefenses` の砂漠、`StartBias/Terrains` の砂漠、石油の `Reveal/Bonuses`・`StartBias/BonusBiases`・`BonusYieldChanges`、オアシスの `FeatureEffects/YieldChangeList` | アラブ |
| `bClaimLastReligion`、`PyOnLastReligionClaimed` | アラブ（2026-11-27 に文明の志向を最後の預言者に替えた。上の行のベドウィンは XML に残るが誰も持たない） |
| `Religion/iHappiness`、`Religion/Commerces`、`Religion/CommercePercents`、`SpecialBuildingNotRequireds` | インド |
| `TerrainYieldChanges`・`StartBias/Terrains` の丘陵・山岳、`TerrainYieldChangesPerEra` の山岳 | インカ |
| `iCorporationSpreadChange`、幹部への `bRivalTerritory` の昇進、`PyOnCorporationFounded` | オランダ |
| `PrereqBonus`（鉄・石炭・石油）+ `YieldModifiers` の生産 | ドイツ（2026-11-28 に `PrereqTech` から替えた） |
| `FeatureEffects/YieldChangeList`・`FeatureEffects/HealthChanges`・`StartBias/Features` の氾濫原 | エジプト |
| `iCityRadiusChange`（文化レベルの条件なし）、`TerrainYieldChanges` のツンドラ・雪原 | ロシア（2026-11-28 に `iCultureRangeChange` から替えた） |
| `ImprovementYieldChanges` の牧草地、`UnitCombatFreeExperiences` の騎乗、`StartBias/BonusBiases` の馬 | モンゴル |
| `iCapitalBuildingProductionModifier` | アウグストゥス |
| `Regions/iOverseasCityPopulation`、`Regions/iNewWorldCityPopulation` | スペイン |
| `ExplorationRewards` の海外の旧世界・新世界、金・研究、艦船への歩哨の昇進 | ポルトガル |
| `Conquest/bStateReligion`、`Conquest/ReligionBuildings`、`Conquest/iBuildingSurviveModifier`、`Conquest/bNoPopulationLoss` | サラディン |
| `FeatureEffects/GrowthChanges` の森、陸の非戦闘ユニットへのウッドマンⅡ（`FreePromotionSets` の `bFreePromotionNoUnitCombat`） | ハイアワサ（2026-12-24 まではシッティング・ブル） |
| 外洋艦への目印の昇進と、`bHiddenNationality` の昇進を付け外しする呪文（`PromotionPrereq1`・`AddPromotionType1`・`RemovePromotionType1`・`PyResult`） | エリザベス |
| `bDefensiveWar`・`bOutmatched`・`bInvaded`（2 つは 2026-12-24） + `YieldModifiers` の生産、航空ユニットへの迎撃Ⅰ（`FreePromotionSets`） | チャーチル |
| 昇進の `Movement/ImpassablePlotPassages` の山岳・`iEnemyHealChange`・`ConditionalCombat/AttackFromTerrains` の山岳 | ハンニバル |
| `PyOnCityAcquired`・`PyOnPlayerEliminated`（`startGoldenAge`。占領で半分・滅亡で全部の黄金期） | 大キュロス |
| `UnitCombatProductionModifiers` の銃火器・装甲、`iNonAggressionTurns`・`ProvokeWar`（相互不可侵条約と挑発） | ビスマルク |
| `UpgradeAnywhereUnitCombats` の白兵戦・銃火器 | 誰も持たない（2026-11-28 にフリードリッヒから外した） |
| `UpgradeAnywhereUnitCombats` の弓兵・騎乗・白兵戦（敵国でも可）、`UnitCombatUpgradeDiscounts` の弓兵・騎乗・白兵戦、`iExpOutsideBordersChange`、`iMaxExperienceAfterUpgrade` -1 | ハンニバル（2026-12-12） |
| 全戦闘ユニットへの `ConditionalCombat/iStrongerEnemy` の昇進 | フリードリッヒ |
| 騎乗ユニットへの `ConditionalCombat/BonusCombatPercents`（馬）の昇進 | モンゴル |
| 移動する資源（`BonusInfo/Wander`）、`Reveal/Bonuses` の馬 | モンゴル |
| 昇進の `ConditionalCombat/iOtherReligion`・`ConditionalCombat/iStateReligionCityAttack` | イザベル |
| `NoObsolescence/BuildingClasses` の城壁・城、`BuildingHappinessChanges` の城壁・城、`bStackCityDefense`（2026-11-30 に王建から移した） | ギルガメッシュ |
| `bNewCityStateReligion`、`bOtherReligionsToCapital` | ザラ・ヤコブ |
| `ConditionalCombat/iBarbarian`・`CombatSpoils/iBarbarianCapturePercent` の昇進（2026-12-24）、`PrereqTech`（騎乗）+ `Barbarian/bVision`、`Submission/bBeforeWar`（2026-12-25） | チンギス・ハーン |
| `EspionageMissionInfo/SmuggleBonuses`（暦の資源の密輸） | ビザンチン（2026-12-24） |
| `ProcessInfo/ProductionTransfer`（都市の生産力をほかの都市へ送る） | ドイツ（2026-12-24） |
| `Borders/EnemyAttrition` | オラニエ公ヴィレム1世 |
| `iEnemyWarWearinessModifier`、`Religion/iGreatPeopleRate`、`iDenounceAttitudeChange` | ガンジー（`iDefenseCombatPercent` は 2026-11-28 に外した） |
| `NoObsolescence/BuildingClasses` の世界遺産 | ラムセス２世 |
| `PrereqTech` + `iFreeSpecialist`、`NoTechCivics`・`NoAnarchyCivics`（奴隷解放）、社会制度の `DisableTraits`（奴隷制） | リンカーン |
| `iImprovementUpgradeRateModifier`、`bImprovementUpgradeUnworked` | アメリカ |
| `Regions/iDistantTradeRouteModifier` | エンリケ航海王子（ヴェルデ岬。2026-12-24。前はハトシェプストが持っていたが、2026-11-28 に `iForeignTradeRouteModifier`・`TradeYieldModifiers` の食料・生産に替えた） |
| `iCityRadiusChange` | スーリヤヴァルマン2世（アンコールは 2026-11-28 にロシアへ移した）。ロシア |
| `FoodProduction/bWorldWonders`（余った食料も世界遺産の生産に入る） | スーリヤヴァルマン2世（2026-12-24） |
| `CityPlotBuildingProductionModifiers` のジャングル・世界遺産 | 誰も持たない（2026-12-24 まではスーリヤヴァルマン2世） |
| `CityPlotBuildingProductionModifiers` の丘陵・宗教建築 | 誰も持たない（2027-01-02 まではエチオピア） |
| `TransitTrade`（他の 2 国の交易の収入と資源） | エチオピア（2027-01-02） |
| 昇進の `Presences`（都市での駐在）・`FreeXP/iTurns`、ユニットの `bNoGrantedExperience`、`OnTechAcquired` で現れるユニット | スレイマン（イブラヒム。2027-01-02） |
| `GoldenAge/iLandMovesChange`、昇進の `ConditionalCombat/iGoldenAge`、`GoldenAge/UnitClasses`（大将軍）、`GoldenAge/iUnitsChange`、昇進の `ConditionalCombat/iGoldenAgeAdvantage` | ペルシャ |
| `WorldWonderCommerceChanges` の文化、`iWonderProductionCulturePercent`、`iGreatPeopleToCapitalPercent`（2026-12-25） | ルイ14世 |
| `Water/RiverEdgeYieldPercents` | シュメール |
| 偵察ユニットへの `bChooseGoody`・歩哨の昇進、首都の建設時の斥候（`PyOnCityFounded`） | ジョアン2世 |
| `Hurrys` の資金（制限なし）、大商人の `UniqueUnits` | マンサ・ムサ |
| 征服した都市の徴兵ユニット、国教以外の宗教の数だけ追加（`PyOnCityAcquired` の `createConscripts`・`countCityReligions`） | オスマン |
| `SpecialistYieldChanges`（技術者・聖職者）、`SpecialistCommerceChanges`（科学者・商人・芸術家・スパイ）と定住した偉人 | ギリシャ |
| `Conquest/bLearnUniqueUnits`、`Conquest/bLearnUniqueBuildings` | アレクサンドロス |
| `Borders/iRouteMovementModifier` | ローマ |
| 昇進の `ConditionalCombat/iOverseas`、艦船への `iMovesChange` の昇進と戦闘術Ⅰ、`UnitCombatProductionModifiers` の海洋 | イギリス |
| 都市のタイルを丘陵にする（`PyOnCityFounded` の `makeCityPlotHills`） | エチオピア |
| `Conscription` の一式（`iMaxConscript`・`iPopulationModifier`・`iMinCityPopulationChange`・`iMinCulturePercentChange`・`iPopAngerChange`・`iAngerLengthPercent`・`bNoExperiencePenalty`） | ズールー |
| プロジェクトの `iTechShare`（技術共有）、`addCultureForGreatPeople`（世界の偉人の数だけ文化）、`iWonderGreatPeopleTurns` | ヴィクトリア |
| `iGoldenAgeModifier`、`GoldenAge/iGreatPeopleRateModifier`、`PyOnGreatPersonBorn` の `extendGoldenAge`、`bGoldenAge` + `CommerceModifiers` の文化 | ペリクレス |
| 昇進の `CombatSpoils/iGoldStealPercent`・`CombatSpoils/iGoldPerStrength`（2026-11-28 に `CombatSpoils/iGold` から替えた） | ブレヌス |
| `NoObsolescence/SpecialBuildings` の僧院、`PyOnReligionFounded`、`PyOnBuildingBuilt` の僧院で宣教師、`SpecialBuildingProductionModifiers` の大聖堂 | ユスティニアヌス1世 |
| 昇進の `ConditionalCombat/BuildingCombatPercents`（国教の僧院・寺院・大聖堂・聖地） | ビザンチン |
| `iStateReligionHappiness`、`iStateReligionHealth` | 誰も持たない（2026-11-28 にアショーカから外した） |
| `Religion/iExperience` | アショーカ |
| `GreatPeopleClassRateModifiers` の大技術者、`CultureFlip/bNoRevoltAndNoFlip`、`bNoForeignCultureAnger` | スレイマン |
| `Borders/iEnemyMoveCost` | オラニエ公ヴィレム1世 |
| `iWarWearinessModifier` -100、全戦闘ユニットへの `ConditionalCombat/iRevenge`・`iWarWeariness` の昇進 | ブーディカ |
| `KnownTechCost` | ピョートル |
| `Conquest/bHeal` | ユリウス・カエサル |
| `CityEffects` の `TerrainYieldPercents`（条件なし）、`TerrainTrades` の砂漠 | マリ |
| `Hurrys` の資金（ユニットだけ、`iExperience`） | カルタゴ |
| 昇進の `FeatureDoubleMoves`・`FeatureDefenses` の森、`FeatureHappinessChanges`・`StartBias/Features`・`FeatureEffects/HealChanges` の森 | ケルト |
| `TerrainTrades` の丘陵・山岳、`Borders/PassableTerrains` の山岳、陸の非戦闘ユニットへのゲリラⅡ | ワイナ・カパック |
| `SpecialistSlotChanges`（全専門家）、`ConditionalFreeTraits` の `PrereqTech`（教育） | 朝鮮 |
| `Conquest/iCulturePercent`、`NationalWonderMaxChanges`・`CityEffects`（`bFormerCapital`）の紫禁城 | 王建 |
| `PyOnCityLost`（`createPartisans`）、昇進の `ConditionalCombat/iConqueredCityAttack`、`Liberation` | ド・ゴール |
| `bAtWar` + `PyOnGained`（`createCityConscripts`）、陸の戦闘ユニットへの `bRiver` の昇進、全戦闘ユニットへの `ConditionalCombat/iFormerMaster` の昇進 | ワシントン |
| `bAtWar` + `PyOnLost` で期間つきの志向（`CommerceModifiers` の文化、`iHappiness`） | アショーカ（2026-11-29 に徳川家康から移った） |
| `bStockEspionageBeforeContact`（接触前の諜報の蓄積） | スターリンとハワイ（2 つに付けるのはユーザーの指定） |
| `StartBias/SeaStart`、`ExplorationRewards` の水のタイル（研究・金・諜報）、`TerrainYieldChanges`・`TerrainTrades` の外洋 | ハワイ |
| `Borders/bNoPillage`、`Regions/iOverseasMaintenanceModifier`、`CityEffects` の `bOverseas` + `iHappiness` | カメハメハ1世 |
| 昇進の `Construction`（白兵・火器の道路と砦）、施設の `bEnemyTerritory`・`iHealRateChange`、`PyOnWarDeclared` で期間つきの志向（`iLandMovesChange`） | 豊臣秀吉 |
| `iOccupationTimeModifier`、`iWorkerSpeedModifier`、`CityFoundedUnits`（労働者）、施設の `AdjacentPeakYieldChanges`・`AdjacentPlotYieldChanges`（アンデネス）・`bTunnel`（トンネル） | パチャクティ |
| 志向の `UniqueBuildings`（民族叙事詩）、建物の `FreeTraits`、`Events/bIgnore`・`iChancePercent`・`IgnoreButton`・`IgnoreMessages` | ハールーン・アッ＝ラシード |
| `BuildingEraChanges`（図書館の研究。建てたあとに時代が進むごと） | バビロニア（2026-12-24） |
| `HealthyCommercePercents`（研究）、`PyOnBuildingBuilt`（`isBuildingClassIn`） | （なし。2026-12-24 までバビロニア） |
| `CivicOptionExtraSlots`（法律） | ハンムラビ |
| `chooseGreatPeopleByCalendar`（`PyOnBeginTurn`。暦の周期ごとに選んだ偉人。`szTechTrait` で子の志向）、`bLongCountCalendar` | マヤ |
| `LendLease`（レンドリース） | ルーズヴェルト |
| 昇進の `ConditionalCombat/Encirclement`（包囲と支援） | シャカ |
| 昇進の `ConditionalCombat/AttitudeCombatPercents`（AI の態度ごとの戦闘力）、`StackPromotions` の大将軍（`bStackUnitsToo`） | ナポレオン |
| `TraitGain/bOnCapitalCapture`、`TraitGain/bOnElimination`、`iTradeRoutes` | クビライ |
| `Deals`（`bBuyCities`・`iGoldValueModifier`）、`iInflationModifier` | ダレイオス1世 |
| `Deals`（`bReexport`・`iGoldLimitModifier`）、`BuildingCosts`（企業の本社） | ヴェネツィア |
| `HireWar`（AI を雇った戦争と、都市の引き渡し） | エンリコ・ダンドロ |
| `Marriage`（婚姻と、都市の継承） | オーストリア |
| `TraitGain/OnFriendly`（親密な AI の基本志向） | マリア・テレジア |
| `OnFarthestVoyage`・`iVoyagePercent`（最遠の航海。`Actions` の出来事） | エンリケ航海王子 |
| `PersonalUnion`（2 つの文明を 1 人で動かす） | カルロス1世 |
| `TimeZones`（都市のある時間帯の数による首都の産出）・`OnTimeZones`・`iTimeZones`（`Actions` の出来事） | フェリペ2世 |
| `CityEffects` の `iMaxPopulation` + `YieldChanges` の食料（小さい都市） | ネルウァ |
| `iNumCitiesMaintenanceModifier`、`OnCityAcquired` + `iProduction`（占領すると首都にハンマー） | トラヤヌス |
| `Borders/Wall`（国境の壁） | ハドリアヌス |
| `Water/LongAqueduct`（長い水道橋） | ハドリアヌス・アントニヌス・ピウス・マルクス・アウレリウス |
| `bAtPeace` + `GoldInterest`（国庫の利子） | アントニヌス・ピウス |
| `bAtWar` + `CommerceModifiers` の研究・`iWarWearinessModifier` | マルクス・アウレリウス |
| `Actions` の `LeaderType`（指導者の交代）、`EraMin` で解禁する固有プロジェクト | 五賢帝 |
| `FoodSharing`（余った食料を、飢えた都市と小さい都市へ） | ミノア |
| `PyOnWarDeclared` の `raiseLabyrinth`（迷宮）、`PeaceTribute`（講和の後の貢ぎ物） | ミノス |
| `SeaCities`（外洋の都市。内陸には建てられない）、`PyOnCityFounded` の `addCityBonuses`（都市のそばに資源が湧く） | マウイ |
| `PyOnTurnStart` の `summonAtEnemyFleet`（敵の艦隊のそばに、自分で動くユニットを出す）、昇進の `bAIControl`（AI が動かすユニット）と `ConditionalCombat/iCoastal`（海に面した陸と近海の戦闘力） | 北条時宗 |
| `JustWar`（大義のある戦争）と昇進の `ConditionalCombat/iJustWar`、国際会議の法（`VoteInfo/Law`・`DIPLOVOTE_CONGRESS`）、建造物の `bPrereqMetAllCivs` | グロティウス |
| 諜報任務の `BuyCity`（戦争中に、軍が隣にいる都市を買う）、昇進の `ConditionalCombat/Facing`（ユニットの正面と背後） | フィリッポス2世 |
| `NearbyCityCommerce`（研究・文化、首都 2 倍）、`iMinCityRangeChange`、`HealthyCommercePercents`（金） | パカル2世 |
| `CultureFlip`（`bInstantFlip`・`iRevoltChance`）、`GreatPeopleHurry`（偉大な芸術家） | エカチェリーナ2世 |
| 固有の社会制度（国有化の置換、`bNoForcedCivics`、`FreeTraits`）、`LockedImprovements`（工房）、`PyOnImprovementChanged`（小屋系・農地 → 工房） | 毛沢東 |
| 固有の大将軍（`UniqueUnits`、`UniqueNames` 12 人、`UnitClassUpgrades` で陸上の全軍事ユニットへ、`FreePromotions` で大将軍の昇進）、`PyOnCreated` の `gainExperience`・`keepExperienceOnUpgrade`、昇進の `FreeXP/iPerTurn`・`FreeXP/iCap` | シャルルマーニュ |
| `KnownTechCost/iUnknownModifier`、`BuildingEffects/iGlobalSpaceProductionModifier`、`Spaceship/iLaunchDelayPercent`・`Spaceship/iLaunchSuccessChange` | ケネディ |
| `IgnoreTechPrereqs/iEras` | フリードリヒ2世 |
| `iDebtTurns`（借金） | ウィリアム3世 |
| 昇進の `ConditionalCombat/iFlatland`・`iHillsAttack`・`iHillsDefense`（平地と丘陵） | スー族 |
| 昇進の `ConditionalCombat/iInBorders`（自国の領土） | シッティング・ブル |
| 建物の `FeatureYieldChanges`（森のタイルの生産、ジャングルのタイルの商業） | イロコイのロングハウス、ブラジルの植物園 |
| `iWeLoveTheKingChance`（国王感謝祭） | ペドロ2世 |
| `CityEffects` の `bCapital` + `bAddsFreshWater`（首都と隣の 8 タイルの淡水）、`iFreeCitizen`・`FreeCitizenPlots`（無償の市民） | クメール |
| `IgnoreTechPrereqs/Techs` の鉄器、`RivalTechCosts`、鉄の `Reveal/Bonuses` | ヒッタイト |
| 建物の `ObsoleteSafeCommerceChanges`（時代遅れの後も残る文化） | ヒッタイトの獅子の門 |
| `Abilities/bDefensivePactTrading`（前提技術なしの防衛協定）、`forceGameOption` の永久同盟 | ハットゥシリ3世 |
| `BuildingEffects/iAirlift` とノード `Airlift`（`iRange`・`CityCondition`・`bNoOcean`・`OceanTech`）（海辺の都市どうしの空輸） | インドネシア |
| 志向だけの資源（`PrereqOrTraits`）と `StartBias/BonusBiases`、`grantNextBonus`（離れた都市に資源） | ガジャ・マダ |
| ユニットの `Actions` の `OnCombatWin` + `iMaxTimes` 1、`addRandomPromotion`（昇進を 1 つランダムに） | インドネシアのクリス剣士 |
| `CityFoundedTerrains`（都市を建設すると周りの地形が変わる）、全ユニットの `ImpassablePlotPassages`（氷河） | 赤毛のエイリーク |
| `PyOnCityAcquired` の `offerReligionErasure`（宗教を世界から消す）、`Religion/bNoStateReligion`（国教を持てない）、プロジェクトの `bPrereqHolyCity` | 織田信長 |
| プロジェクトの `iStockPerEra`（時代ごとに回数がたまる）・`iCostGrowthPercent`（作るたびにコスト増）、共通関数 `stopTheWorld`（世界を止める） | メイヴ |
| `Conquest/Knowledge`（征服した都市の技術と研究） | アッシリア |
| `Borders/Occupation`（敵の土地の占領） | ティグラト・ピレセル3世 |
| `Siege`（都市の包囲と開城） | アッシュールバニパル |
| `SplitEmpire`（`bSameArea`・`bColonyArea`・`iRange`・`CivilizationTypes`）、`VassalLoyalty/bNoIndependence` | 周公旦 |
| `TechShare`（友好的な相手の技術） | プトレマイオス3世 |
| `MultipleMasters`（複数の国の属国） | 琉球 |
| `CapitalBuildingEffects`（ほかの都市の建物が首都に与える効果） | 尚真王 |
| 建物の `iOccupationTimeModifierPerCity`（建てた都市の数だけ、占領した都市の反乱が短くなる） | アッシリアのエカル・マシャルティ |
| `Conquest/bLearnFromVassals`（属国の固有も学ぶ）、`bStackUniques`（固有を並べて使う） | アレクサンドロス |
| `SpecialistGreatPeoplePoints`（定住した偉人の偉人ポイント）、`CityEffects` の `PopulationCommercePercents`（人口ごとの研究） | 世宗大王 |
| `bFoundInForeignTerritory`（他国の文化圏に都市）、`NewCityCultureLevel`、`iNonMilitaryProductionModifier` | ディードー |
| 施設の `iRange`（周りを守る砦）・`iPlotVisibilityChange`・`iMaxPerCity`・`iAIWeight`、`AdjacentImprovementYieldChanges` の農場 | ビザンチン |

### 新しい志向で決まったこと（2026-11-15）

| 対象 | 内容 | タグ | 状態（志向） |
|---|---|---|---|
| メフメド２世 | 艦隊の山越え: 艦船が、水に面していない要塞・都市にも入れる。どこの領土でもない要塞と、入れる他国の領土（相互通行か戦争中）の要塞にも入れる（2026-11-28） | `bInlandCanals` | 実装済み `TRAIT_OVERLAND_FLEET` |
| アステカ（文明） | テノチティトラン: 湖のタイルの産出が増える。時代が 1 つ進むごとに湖の商業 +1（2026-11-19 に追加） | `Water/LakeYieldChanges`、`Water/LakeYieldChangesPerEra` | 実装済み `TRAIT_CHINAMPA` |
| モンテスマ | 花の戦争: 倒した敵を捕虜（労働者）にする | 昇進の `Enslavement/iChance` | 実装済み `TRAIT_FLOWER_WAR` |
| イツコアトル（アステカの 2 人目。2026-12-25 に追加） | 湖上の都（短縮名「湖都」）: 最初から水上のタイルを使える。湖の食料 +1・生産 +1。建築学で固有の施設「チナンパ」（湖だけ。食料 +1・生産 +1、上を歩ける） | `Abilities/bWaterWork`、`Water/LakeYieldChanges`、作業の `PrereqOrTraits`、施設の `bRequiresLake`・`bMakesPassable` | 実装済み、自動テストで確認（2026-12-29） `TRAIT_LAKE_CAPITAL` |
| フランス（文明） | 革命: 無政府期間が明けると黄金期。無政府期間中は全ユニットの戦闘力が上がる | `GoldenAge/iAnarchyPercent`、`FreePromotionSets`（`bFreePromotionAllUnitCombats`）で昇進 `PROMOTION_REVOLUTIONARY_FERVOR`（`ConditionalCombat/iAnarchy` 25。2026-11-29 に条件付きの志向から移した） | 実装済み `TRAIT_REVOLUTION` |
| ヴァイキング（文明） | 作業船・ガレー船・三段櫂船・キャラベル船・ガレオン船・私掠船が川を進める（2026-11-28 から、川の陸のタイルにいる陸のユニットを攻撃・捕獲できる）。乗船・下船で移動力を余分に使わない。2026-12-13 から、艦船が沈むと積み荷が 3 タイル以内の陸（航空機は自分か味方の都市）に漂着する。外洋で沈んだときは漂着しない | `FreePromotionSets` で、`Movement/bRiverNavigation`・`Movement/bRiverAttack` の昇進を作業船・ガレー船・三段櫂船・キャラベル船・ガレオン船・私掠船に、`Movement/bFreeEmbark` の昇進を陸上ユニットに、`Shipwreck`（`iRange` 3、`DeadlyTerrains` は外洋、体力は変えない）の昇進「難破の心得」（`PROMOTION_SHIPWRECK_LORE`）を全部の艦船に配る | 実装済み `TRAIT_LONGSHIP` |
| ラグナル | 略奪で移動力を使わない。略奪するとユニットが回復する。自分のチームの領土の外で施設を略奪すると経験値 +1（2026-11-28。2027-01-01 に +3 から下げた。町 1 つを 1 ターンに 4 回略奪でき、経験値 +12 になっていた） | `FreePromotionSets` で、`Pillage/bNoMoveCost`・`Pillage/iHealPercent`・`Pillage/iExperience` の昇進を陸上の戦闘ユニットに配る | 実装済み `TRAIT_RAIDING` |
| 赤毛のエイリーク（ヴァイキングの 2 人目。2026-12-25 に追加） | 緑の島（短縮名「緑」）: 都市を建設すると、都市のタイルと周囲 1 マスのツンドラが草原に、氷土が平原になる。陸上・海上の全ユニットに無料の昇進「流氷渡り」（氷河を通れる） | `CityFoundedTerrains`、`FreePromotionSets`、昇進の `Movement/ImpassablePlotPassages` | 実装済み、自動テストで確認（2026-12-29） `TRAIT_GREEN_ISLAND` |
| 始皇帝 | 奴隷制なしで、遺産（世界遺産・国家遺産）を人口で緊急生産できる。遺産の人口による緊急生産に追加の費用がかからない（生産 0 のときの +50% と人口を使ったときの不満は残る。2026-11-19 に `Hurrys` へ書き換えたので、追加の費用の無視は人口による緊急生産だけになった。以前は資金による緊急生産にも効いていた）。破った文明の世界遺産を、コスト +50% で自国にも建てられる（2026-12-25） | `Hurrys`（`HURRY_POPULATION`、`bWondersOnly`、`bIgnoreCostModifier`）、`WonderReplica`（`bDefeatedOnly` 1、`iCostModifier` 50） | 実装済み、自動テストで確認（2026-12-29）。遺産の複製はゲームで確認済み `TRAIT_CORVEE` |
| スー族（文明。2026-12-24 にアメリカ先住民から改名） | クーを数える（短縮名「クー」）: 騎乗ユニットとヘリコプターは、平地（森林・ジャングルのないタイル。平地の都市を含む）の敵を攻撃するとき撤退率 +25%。撤退に成功すると経験値 3（通常は 1）。丘陵での攻撃と防御 -20%。騎乗の技術を得ると馬 1 つ。平原と馬の近くから始まりやすい | `FreePromotionSets`（`UNITCOMBAT_MOUNTED`・`UNITCOMBAT_HELICOPTER` に `PROMOTION_COUNTING_COUP`）、`StartBias`（`TERRAIN_PLAINS` 10・`BONUS_HORSE` 50）、`ConditionalFreeTraits`（`TECH_HORSEBACK_RIDING` で `TRAIT_COUNTING_COUP_HORSE`） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_COUNTING_COUP` |
| イロコイ（文明。2026-12-24 に追加。志向はアメリカ先住民から移した） | 森の民: 自国の領土の森を道路として扱う（移動と交易網）。施設を作っても森が残る | `FeatureEffects/Routes`（森 → `ROUTE_ROAD`）、`FeatureEffects/Maintain`（森） | 実装済み `TRAIT_FOREST_PEOPLE` |
| クメール（文明。2026-12-24） | 水利都市（短縮名「水利」。名前は**仮**）: 首都のタイルと隣の 8 タイルが、いつでも淡水になる。全都市に無償の市民 1 人（人口に含まれず、食料を消費せず、不満や不衛生の原因にもならない。働けるのは農場と施設のないタイルだけ） | `CityEffects`（`bCapital` + `bAddsFreshWater`、条件なしの `iFreeCitizen` 1 + `FreeCitizenPlots`） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_HYDRAULIC_CITY` |
| ブラジル（文明。2026-12-24 に追加。志向はクメールから移した） | 密林の民: 自国の領土のジャングルを道路として扱う。ジャングルの不衛生がなくなり、衛生 +0.5（2026-12-26）。ジャングルの食料 +2（BtS の -1 と合わせて +1）。施設を作ってもジャングルが残る。自国の領土の森が毎ターン 1% でジャングルになる（草原だけ）。ジャングルの近くから始まりやすい（1 タイルにつき +20%）。最後の 2 つは「大寺院」から | `FeatureEffects/Routes`（ジャングル → `ROUTE_ROAD`）、`FeatureEffects/HealthChanges`（ジャングル +25。BtS の -25 と合わせて 0）、`FeatureEffects/YieldChangeList`（ジャングル 食料 +2）、`FeatureEffects/Maintain`（ジャングル）、`FeatureEffects/Conversions`（森 → ジャングル 100）、`StartBias/Features`（ジャングル 20） | 実装済み、ゲームで確認済み（食料・道路・森の変化はクメールのとき、衛生はブラジルで） `TRAIT_JUNGLE_PEOPLE` |
| ペドロ2世 | カーニバル（短縮名「祝祭」。2026-12-24）: 人口 8 以上で、怒っている市民も不衛生もない都市は、必ず国王感謝祭を開く（その間は都市の維持費が 0） | `iWeLoveTheKingChance` 100 | 実装済み、ゲームで確認済み `TRAIT_CARNIVAL` |
| ヴェネツィア（文明。2026-12-24 に追加） | リアルト（短縮名「市場」）: 取引で輸入した資源を、ほかの文明に輸出できる（中継貿易）。AI が 1 回の取引で出す金の上限 2 倍。企業の本社を、偉人なしで、生産力 600 で建設できる（7 社。技術と資源の条件は同じ）。技術がなくても資金の取引ができる（2026-12-26）。自国の都市では、同じ資源を使う企業どうしも競合しない（2026-12-28。ゲームで確認済み） | `Abilities/bGoldTrading`、`bNoCorporationCompetition`、`Deals`（`bReexport`、`iGoldLimitModifier` 100）、`BuildingCosts`（`BUILDING_CORPORATION_1`〜`7` が 600） | 実装済み、ゲームで確認済み `TRAIT_RIALTO` |
| エンリコ・ダンドロ | 第四回十字軍（短縮名「十字軍」。2026-12-24）: AI は、態度に関係なく、取引で宣戦布告を引き受ける。雇った AI がその戦争で相手から最初に奪った海沿いの都市 1 つが、ヴェネツィアのものになる（守備のユニット 2 体付き） | `HireWar`（`bIgnoreAttitude`、`iMaxCities` 1、`bCoastalOnly`、`iGarrison` 2） | 実装済み、ゲームで確認済み `TRAIT_FOURTH_CRUSADE` |
| オーストリア（文明。2026-12-24 に追加） | 汝は結婚せよ（短縮名「婚姻」）: 取引で「婚姻」（30 ターン）を結べる。1 つの文明と 1 回だけで、AI は態度が満足以上なら応じる。婚姻中はお互いの態度 +2。満期になると、相手の都市（3 つ以上あるとき。首都は除く）のうち、首都に一番近い 1 つを継承する。婚姻中に相手の AI の首都がほかの勢力に征服されると、残りの都市をすべて継承する。守備のユニットが 1 体ずつ付く。戦争になると、婚姻も継承もなくなる。ほかの指導者からの態度 +2（2026-12-26） | `iAttitudeChange` 2、`Marriage`（`iTurns` 30、`AttitudeThreshold` 満足、`iAttitudeChange` 2、`iMinCities` 3、`iMaxCities` 1、`bExtinction`、`iGarrison` 1） | 実装済み、ゲームで確認済み `TRAIT_TU_FELIX_AUSTRIA` |
| マリア・テレジア | 国母（短縮名も同じ。2026-12-24）: 態度が親密になった AI から、その指導者と文明の基本志向のうち、持っていないものを 1 つ得る（1 人の AI につき 1 回。失わない） | `TraitGain/OnFriendly`（`bAll` 0） | 実装済み `TRAIT_MOTHER_OF_THE_REALM` |
| ミノア（文明。2026-12-24 に追加） | 宮殿の倉（短縮名「倉」）: 毎ターン、交易網でつながった都市の余った食料の 30% を、飢えている都市へ、残りを成長できる都市へ小さい順に送る。次の市民が怒る都市からは 100% を送る。届く食料は 1.5 倍（2026-12-26。移すだけでは国全体のプラスがないため） | `FoodSharing`（`iPercent` 30、`iFullCityPercent` 100、`iDeliveryBonus` 50） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_PALACE_STORES` |
| ミノス | 迷宮と貢ぎ物（短縮名「迷宮」。2026-12-24）: 宣戦されると国土が迷宮になる（交戦中の敵はタイルの間の壁を越えられない。内側の辺の 25% は開いたまま、外周は 6 本に 1 本が門）。優勢のまま講和すると、9 ターンごとに 3 回、相手のいちばん大きい都市の人口 1 が首都に移る | `PyOnWarDeclared`（`raiseLabyrinth(pPlayer, bAggressor, 25, 6)`）、`PeaceTribute`（`iTurns` 9、`iPayments` 3、`iPopulation` 1、`iMinWarSuccess` 10） | 実装済み、ゲームで確認済み `TRAIT_LABYRINTH_AND_TRIBUTE` |
| マウイ（ハワイの 2 人目。2026-12-24 に追加） | 神の釣り針（短縮名「釣り針」）: 船に乗った開拓者が、外洋で都市を建てられる（そのタイルが平原の丘陵の島になり、まわりの外洋が近海になる）。海に面していない陸には、都市を建てられない。都市を建てると、そばの海に魚・蟹・貝のうち 2 種類の資源が湧き、1 つには漁船が付く | `SeaCities`（`bFoundInOcean`、`IslandTerrain` 平原、`bIslandHills`、`bNoInlandCities`）、`PyOnCityFounded`（`addCityBonuses(pCity, [...], 2, 'IMPROVEMENT_FISHING_BOATS', 1)`） | 実装済み、ゲームで確認（2026-12-26） `TRAIT_FISHHOOK_OF_MAUI` |
| 北条時宗（日本の 3 人目。2026-12-24 に追加） | 神風: ほかの文明に宣戦された戦争で、積み荷も入れて 3 ユニット以上の敵の艦隊が領海に入ると、そのそばに台風が現れる（3 ターン、1 つの戦争に 2 回まで）。台風は自分で動いて敵の船を追い、毎ターン、隣の敵すべてに平均 30 のダメージ。全戦闘ユニットに昇進「異国警固」（海に面した陸と近海の船で戦闘力 +15%） | `PyOnTurnStart`（`summonAtEnemyFleet(pPlayer, eTrait, 'UNITCLASS_TYPHOON', 3, 2, 3)`）、`FreePromotionSets`（`PROMOTION_COASTAL_GUARD`: `ConditionalCombat/iCoastal` 15） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_DIVINE_WIND` |
| 織田信長（日本の 4 人目。2026-12-25 に追加） | 比叡山焼き討ち（短縮名「焼討」）: 聖都を征服すると、その宗教を世界から消し去れる（人間は選ぶ。AI は必ず）。信仰・宗教の建造物・宣教師・使徒宮殿が失われ、二度と創始されない。破壊した建造物 1 つにつき金 +10。国教にしていた文明は 1 ターンの無政府状態、態度 -3。固有プロジェクト「聖都焼き討ち」で、すでに持っている聖都の宗教も消せる。自分は国教を持てない | `PyOnCityAcquired`（`offerReligionErasure`）、`Religion/bNoStateReligion`、`PROJECT_BURN_HOLY_CITY`（`bPrereqHolyCity`、`eraseHolyCityReligions`） | 実装済み、ゲームで確認済み `TRAIT_BURNING_OF_HIEI` |
| グロティウス（オランダの 2 人目。2026-12-25 に追加） | 戦争と平和の法（短縮名「国際法」）: 大義のある戦争（正戦）で、全戦闘ユニットの戦闘力が大義 1 つにつき +10%（最大 +30%）、厭戦感情の不幸なし、宣戦しても相手の友好国に嫌われない。大義は防衛・回復・懲罰。存在するすべての文明に出会うと、世界遺産「平和宮」を建てられ、国際会議の議長として、全員を縛る法を約 10 ターンごとに 1 つ定めるか廃止するよう提案できる | `JustWar`、`FreePromotionSets`（`PROMOTION_JUST_WAR`: `ConditionalCombat/iJustWar` 10）、建造物の `PrereqOrTraits`・`bPrereqMetAllCivs`・`DiploVoteType`（`DIPLOVOTE_CONGRESS`） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_LAW_OF_WAR_AND_PEACE` |
| フィリッポス2世（ギリシャの 3 人目。2026-12-25 に追加） | 黄金のロバ（短縮名「ロバ」）: 固有の諜報任務「都市買収」。戦争中の相手の都市のうち、自分の陸上ユニットが隣にいるものを諜報ポイントで買う（首都は対象外。人口と守備隊が多いほど高い）。いちばん強い 1 体が入城し、守備隊は外へ出され、人口も建造物も減らない。槍兵・長槍兵・ファランクス（斧兵の代わり）に昇進「サリッサ」（守るとき、正面の 3 タイルから +50%、背後の 3 タイルから -50%。都市の中では効かない） | 諜報任務の `PrereqOrTraits` と `BuyCity`、`FreePromotionSets`（`PROMOTION_SARISSA`: `ConditionalCombat/Facing`） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_GOLDEN_DONKEY` |
| ヘラクレス（ギリシャの 4 人目。2027-01-01 に追加） | 十二の功業（短縮名「功業」）: 基本志向なしで始まり、功業 1 つごとに基本志向を 1 つ得る（最大 12）。すべて終えると黄金期 | `Actions` | 実装済み `TRAIT_TWELVE_LABORS` |
| ヒッタイト（文明。2026-12-25 に追加） | 鉄の秘密（短縮名「鉄」）: 鉄が最初から見え、鉄器を前提技術なしで研究できる（取引でも受け取れる）。ヒッタイトが鉄器を持つか滅びるまで、ほかの文明の鉄器の研究費 +100% | `IgnoreTechPrereqs/Techs`、`RivalTechCosts`、`Reveal/Bonuses` | 実装済み、自動テストで確認（2026-12-29） `TRAIT_SECRET_OF_IRON` |
| ハットゥシリ3世 | カデシュ条約（短縮名「条約」）: 職業軍人がなくても防衛協定を結べる。ゲーム開始時に、ゲーム全体の「永久同盟」を有効にする | `Abilities/bDefensivePactTrading`、`PyOnGameStart`（`forceGameOption`） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_TREATY_OF_KADESH` |
| インドネシア（文明。2026-12-25 に追加） | ヌサンタラ（短縮名「群島」）: 海に面した都市から、10 マス以内の海に面した自分の都市へ、毎ターン 1 体を空輸できる。外洋は越えられず、天文学で越えられる | `BuildingEffects` の `iAirlift` 1・ノード `Airlift`（`iRange` 10・`CityCondition`・`bNoOcean`・`OceanTech`） | 実装済み、ゲームで確認済み `TRAIT_NUSANTARA` |
| ガジャ・マダ | 香料諸島（短縮名「香料」）: ナツメグ・クローブ・シナモン（幸福 +1。志向を持つ文明にだけ見える暦の資源）が熱帯の森とジャングルに分布する。首都と別の陸地か、首都から 10 マス以上離れた沿岸に建設した最初の 3 都市が、1 種類ずつ 2 つ産出する | 資源の `PrereqOrTraits`、`StartBias/BonusBiases`、`PyOnCityFounded`（`grantNextBonus`） | 実装済み、ゲームで確認済み `TRAIT_SPICE_ISLANDS` |
| アッシリア（文明。2026-12-25 に追加） | 粘土板の戦利品（短縮名「粘土板」）: 都市を征服すると、相手の技術を 1 つ得る（今すぐ研究できるものから選ぶ）。なければ研究を得る（人口 1 につき 20・建造物の費用の 20%・文化の 10%）。都市につき 1 回。蛮族の都市は研究だけ | `Conquest/Knowledge` | 実装済み、ゲームで確認済み `TRAIT_TABLET_SPOILS` |
| ティグラト・ピレセル3世 | 帝国の属州（短縮名「属州」）: 戦争中、敵の領土でターンを終えた戦闘ユニットが、そのタイルを占領する。講和の 10 ターン後に返す。ユニットがいないまま 5 ターンでも返る（2026-12-26） | `Borders/Occupation`（`iTurnsAfterPeace` 10、`iTurnsWithoutUnit` 5） | 実装済み、ゲームで確認済み `TRAIT_IMPERIAL_PROVINCES` |
| アッシュールバニパル | バビロンの包囲（短縮名「包囲」）: 都市の周囲をふさぐと食料が入らなくなり、食料が尽きて 5 ターンで、人口と建造物を残して開城する | `Siege`（`iMaxOpenPlots` 1・`iSurrenderTurns` 5・`iGarrisonDamage` 10・`iGarrisonDamageLimit` 90） | 実装済み、ゲームで確認済み `TRAIT_SIEGE_OF_BABYLON` |
| 周公旦（中国。2026-12-25 に追加） | 封建（短縮名「封建」）: 首都以外の都市を選び、4 タイル以内の自国の都市と一緒に属国として独立させる。周の諸侯の 6 国のどれかになる。諸侯は自分から離れられない | `SplitEmpire`（`bSameArea`・`bColonyArea`・`iRange` 4・`CivilizationTypes` 6 国）、`VassalLoyalty`（`bNoIndependence`） | 実装済み、ゲームで確認済み `TRAIT_ENFEOFFMENT` |
| プトレマイオス3世（エジプト。2026-12-25 に追加。**2026-12-28 に v3 から見送り**） | 船の書物（短縮名「書物」）: 態度が「親しみを感じている」以上の AI の指導者 2 人が知っている技術を、1 ターンに 1 つまで自動で得る | `TechShare`（`iTeams` 2・`ATTITUDE_FRIENDLY`・`iMaxPerTurn` 1） | 実装済み、ゲームでは未確認 `TRAIT_BOOKS_OF_THE_SHIPS` |
| 琉球（文明。2026-12-25 に追加） | 万国津梁（短縮名「津梁」）: 筆記から、同時に何か国の属国にもなれる。宗主国どうしの戦争には加わらない。宗主国 1 か国ごとに全都市の幸福 +1・衛生 +1、首都に宗主国の外国交易路の商業の 25%。貢物の要求は 20 ターンに 1 回まで | `MultipleMasters`・`bHumanCanBeVassal`・`iTributeDemandTurns` | 実装済み、ゲームで確認済み `TRAIT_BRIDGE_OF_NATIONS` |
| 尚真王 | 首里に集う按司（短縮名「按司」）: 首都以外の都市の城（グスク）1 つごとに、首都の無償の専門家 +1・幸福 +1・衛生 +1 | `CapitalBuildingEffects` | 実装済み、ゲームで確認済み `TRAIT_AJI_OF_SHURI` |
| 世宗大王（朝鮮の 2 人目。2026-12-25 に追加） | 集賢殿（短縮名「集賢」）: 定住した偉人 1 人につき、同じ種類の偉人ポイント +3。紙で「訓民正音」（短縮名「正音」）を得る: 全都市で人口 1 につき研究 +0.2 | `SpecialistGreatPeoplePoints`、`ConditionalFreeTraits` の `PrereqTech`（`TECH_PAPER`）で `TRAIT_HUNMINJEONGEUM`（`CityEffects` の `PopulationCommercePercents`） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_HALL_OF_WORTHIES` |
| ディードー（カルタゴの 2 人目。2026-12-25 に追加） | 牛の皮（短縮名「牛皮」）: 他国の文化圏にも都市を建てられる。新しい都市は文化レベル「未熟」から。軍事以外のユニットの生産 +25%（2026-12-26 に +50% から下げた） | `bFoundInForeignTerritory`、`NewCityCultureLevel`、`iNonMilitaryProductionModifier` | 実装済み、ゲームで確認済み `TRAIT_OXHIDE` |
| ビザンチン（文明の 2 つ目。2026-12-28。2026-12-25 から 27 まではバシレイオス2世の志向） | テマ制（短縮名「テマ」）: 要塞が固有の「テマの砦」に替わる。2 タイル以内の味方の防御 +25%・回復 +10%、視界 2 タイル、隣の農場 1 つにつき商業 +1、1 つの都市圏に 1 つまで。労働者が固有の「ストラティオティス」に替わる（2026-12-26。戦闘力は時代で 3・4・6・9・14・20・24、領土の外では攻撃できない、AI と自動化は敵が来ると砦にこもる） | 作業の `PrereqOrTraits`・`ReplacedBuild`、施設の `iRange` など、`UniqueUnits`、`EraCombats`・`bAttackOnlyInOwnBorders`・`RefugeImprovements` | 実装済み。労働者の置き換えと砦の建造はゲームで確認（2026-12-28）、砦の効果とストラティオティスの戦闘は自動テストで確認（2026-12-29） `TRAIT_THEMATA` |
| エンリケ航海王子（ポルトガルの 2 人目。2026-12-24 に追加） | 岬の向こう（短縮名「岬」）: 自分の船が初めて、首都から決まった距離（地図の最大距離に対する %）に届くたびに、永続の能力を 1 つ得る。ボジャドール岬 15%: 光学を前提技術なしで研究できる。ブランコ岬 25%: 艦船の移動力 +1。ヴェルデ岬 35%: 遠く離れた都市との交易路の収入 +50%。喜望峰 50%: 沿岸の都市の交易路 +1 | `Actions`（`OnFarthestVoyage`、`iVoyagePercent`、`FreeTraits`）、`IgnoreTechPrereqs/Techs`、`iSeaMovesChange` 1、`Regions/iDistantTradeRouteModifier` 50、`iCoastalTradeRoutes` 1 | 実装済み、ゲームで確認済み `TRAIT_BEYOND_THE_CAPE`・`TRAIT_CAPE_*` |
| カルロス1世（スペインの 2 人目。2026-12-24 に追加） | 同君連合（短縮名「同君」）: 最初の都市を建てると、カール5世の神聖ローマ帝国が 6～10 タイル離れた所に参加し、同じチームになる。人間は、スペインの手番のすぐ後に、神聖ローマの手番も動かす。研究は共同（技術のコストは 2 人のチームと同じ +50%）。首都同士が交易網でつながっている間、国庫と資源も共同で使える。基本志向はない | `PersonalUnion`（`CIVILIZATION_HOLY_ROMAN`・`LEADER_CHARLES_V`・`iRange` 10・`iMinRange` 6・`bPlayBoth`・`bShareGold`・`bShareBonuses`） | 実装済み、ゲームで確認済み `TRAIT_PERSONAL_UNION` |
| カール5世（神聖ローマの 3 人目。2026-12-26 から選べる） | 同君連合（逆向き）: 最初の都市を建てると、カルロス1世のスペインが同じように参加する。ほかはカルロス1世と同じ | `PersonalUnion`（`CIVILIZATION_SPAIN`・`LEADER_CHARLES_I`） | 実装済み、ゲームで確認済み `TRAIT_PERSONAL_UNION_SPAIN` |
| フェリペ2世（スペインの 3 人目。2026-12-24 に追加） | 世界では足りない（短縮名「世界」）: 地図を東西に 12 の時間帯に分ける。自分の都市がある時間帯 1 つにつき、首都の生産 +5%・商業 +5%。初めて 12 の時間帯すべてに都市を持つと、黄金時代が 1 回。陸が 10 タイル未満の時間帯は、自分の艦船が一度入れば数に入る（2026-12-26。首都の % にも）。開拓者を選ぶと、時間帯が縞模様で見える | `TimeZones`（`iNumZones` 12、`iMinLandPlots` 10、`YieldModifiers` 0・5・5）、`Actions`（`OnTimeZones`、`iTimeZones` 12、`iGoldenAgePercent` 100） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_WORLD_NOT_ENOUGH` |
| サラディン | 共存: 占領した都市に国教が広まり寺院が建つ、建物が残りやすい（+50%）。占領しても人口が減らない（2026-11-28） | `Conquest/bStateReligion`、`Conquest/ReligionBuildings`（寺院）、`Conquest/iBuildingSurviveModifier`、`Conquest/bNoPopulationLoss` | 実装済み `TRAIT_COEXISTENCE` |
| アラブ（文明） | ベドウィン: 騎乗ユニットが砂漠で移動 2 倍・防御 +25%。砂漠のバイアス。2026-11-19 に追加: 石油がゲーム開始時から見え、石油のバイアス（1 つにつき +50%）、石油のタイルの商業 +2、オアシスのタイルの生産 +1・商業 +1（マリの内向きの砂漠経済と分けて、資源とオアシスに寄せた。数値は仮） | 昇進の `TerrainDoubleMoves`・`TerrainDefenses`、`StartBias/Terrains`、`Reveal/Bonuses`・`StartBias/BonusBiases`・`BonusYieldChanges`（石油）、`FeatureEffects/YieldChangeList`（オアシス） | 実装済み `TRAIT_BEDOUIN`（2026-11-27 に下の行の最後の預言者に替えた。XML に残るが誰も持たない） |
| アラブ（文明） | 最後の預言者（短縮名「預言者」。2026-11-27 にベドウィンから替えた）: 他の文明が残り 2 つの宗教の一方を創始すると、最後の宗教の技術を無償で得て創始する。もう一方の技術も 1 ターン以内に第三の文明が終えそうなら、研究費の高い方を先に奪う。創始した聖地に大預言者 | `bClaimLastReligion`、`PyOnLastReligionClaimed` の `createUnits`（大預言者。偉人の誕生に数えない）。Help に大預言者を手で書く | 実装済み `TRAIT_LAST_PROPHET` |
| インド（文明） | 多宗教の受容: 都市の宗教 1 つにつき幸福 +1・文化 +1・研究 +5%。僧院なしで宣教師を作れる（どの宗教でも。2026-11-28） | `Religion/iHappiness`、`Religion/Commerces`、`Religion/CommercePercents`、`SpecialBuildingNotRequireds`（僧院） | 実装済み `TRAIT_MULTI_RELIGION` |
| インカ（文明） | アンデスの民: 丘陵 食料 +1、山岳 食料 +2・生産 +1、時代が 1 つ進むごとに山岳の商業 +1（山岳も働かせられる）。丘陵・山岳のバイアス（2026-11-19 に山岳を食料 +1・生産 +1 から変更） | `TerrainYieldChanges`、`TerrainYieldChangesPerEra`、`StartBias/Terrains` | 実装済み `TRAIT_ANDES` |
| パチャクティ | タワンティンスーユ: 占領した都市の反乱の期間 -50%、都市を建てるたびに労働者 1 人、労働者の作業速度 +50%（2026-12-11） | `iOccupationTimeModifier`、`CityFoundedUnits`、`iWorkerSpeedModifier` | 実装済み `TRAIT_TAWANTINSUYU` |
| ハールーン・アッ＝ラシード | 千夜一夜物語: 固有建造物の千夜一夜物語（民族叙事詩の代わり）。建てるとシェラザード志向を得る: ランダムイベントが 3 倍、どのイベントも夢だったことにできる（物語の一節が出る）（2026-12-12） | `UniqueBuildings`、建物の `FreeTraits`、`Events` | 実装済み `TRAIT_THOUSAND_AND_ONE_NIGHTS`・`TRAIT_SCHEHERAZADE` |
| ケネディ | ニューフロンティア: 出会った文明がまだ誰も持っていない技術の研究費 -15%。宇宙船の部品の生産 +50%、到着までのターン -25%、成功率 +10（2026-12-13） | `KnownTechCost/iUnknownModifier`、`BuildingEffects/iGlobalSpaceProductionModifier`、`Spaceship` | 実装済み `TRAIT_NEW_FRONTIER` |
| フリードリヒ2世 | 世界の驚異: 前提技術がなくても、今の時代の 1 つ先の時代までの技術を研究できる（研究費は同じ。無料の技術と偉人の技術発見にも効き、取引と部族集落には効かない）（2026-12-13） | `IgnoreTechPrereqs/iEras` 1 | 実装済み `TRAIT_STUPOR_MUNDI` |
| ワイナ・カパック | カパック・ニャン: 丘陵と山岳が交易網をつなぐ（山岳は通行不能でも交易網を止めない）。自国の領土の山岳にユニットが入れる（ダメージなし。ハンニバルは領土の外でも入れるがダメージを受ける）（2026-11-19）。陸の非戦闘ユニットにゲリラⅡ。丘陵のタイルが領土になると道路を敷く（技術不要、1 回だけ）（2026-11-28） | `TerrainTrades`（`TERRAIN_HILL`・`TERRAIN_PEAK`）、`Borders/PassableTerrains`（`TERRAIN_PEAK`）、`FreePromotionSets`（`PROMOTION_GUERILLA2`）、`TerritoryRoutes`（`TERRAIN_HILL` → `ROUTE_ROAD`） | 実装済み `TRAIT_QHAPAQ_NAN` |
| ケルト（文明） | ドルイドの森: 全陸上ユニットが森で移動 2 倍・防御 +25%、森にいるユニットの回復 +20%、都市圏の森 1 つにつき幸福 +1、森のバイアス（2026-11-19。数値は仮。丘陵は固有ユニット・固有建造物に任せる） | `FreePromotionSets`（`PROMOTION_DRUID_FOREST`: `FeatureDoubleMoves`・`FeatureDefenses`）、`FeatureHappinessChanges`、`StartBias/Features`、`FeatureEffects/HealChanges` | 実装済み `TRAIT_DRUID_FOREST` |
| オランダ（文明） | 東インド会社: 幹部の成功率 +50%、幹部が国境を閉じた国にも入れる、企業を設立すると本社に幹部 3 体 | `iCorporationSpreadChange`、昇進の `bRivalTerritory`、`PyOnCorporationFounded` | 実装済み `TRAIT_VOC` |
| ドイツ（文明） | 産業化: 鉄があれば全都市の生産 +5%、石炭 +10%、石油 +10%（2026-11-28 に「産業主義で +10%」から替えた。`TRAIT_INDUSTRIAL_POWER` は誰も持たない） | `ConditionalFreeTraits` の `PrereqBonus` で `TRAIT_INDUSTRY_IRON`・`_COAL`・`_OIL`（`YieldModifiers`） | 実装済み、ゲームで確認済み `TRAIT_INDUSTRIALIZATION` |
| ドイツ（文明の 2 つ目。2026-12-24） | ルール工業地帯（短縮名「ルール」）: 鋼鉄を得ると、固有の生産「ルール工業地帯」で、都市の生産力の 50% を、交易網でつながった別の都市へ送れる。鉄道を得ると 100% になる | `PROCESS_RUHR`（`PrereqOrTraits` `TRAIT_RUHR`、`TechPrereq` 鋼鉄、`ProductionTransfer` の `iPercent` 50・`TechPercents` 鉄道 100・`bTradeNetwork`） | 実装済み `TRAIT_RUHR` |
| エジプト（文明） | ナイルの賜物: 氾濫原 生産 +1、不衛生なし。氾濫原のバイアス。工学で労働者が運河を掘れる（自国の領土で、川か湖につながる辺。沿った平地の砂漠は氾濫原に。どのタイルも川の辺は 3 本まで） | `FeatureEffects/YieldChangeList`、`FeatureEffects/HealthChanges`、`StartBias/Features`、作業 `BUILD_NILE_CANAL_*`（`RiverEdge`・`RiverFeature`・`iMaxPlotRiverEdges` 3、`iTime` 1000） | 実装済み `TRAIT_NILE`。運河のボタンは仮（農場） |
| ロシア（文明） | 広大な大地: 都市圏の半径 +1（3。文化レベルの条件なし）、ツンドラ・雪原の食料 +1（2026-11-28 に文化圏 +1 から替えた。アンコールの効果を移した） | `iCityRadiusChange`、`TerrainYieldChanges` | 実装済み、ゲームで確認済み `TRAIT_VAST_LAND` |
| モンゴル（文明） | 騎馬の民: 牧草地 食料 +1、騎乗ユニットの経験値 +2。馬のバイアス。騎乗ユニットに昇進「駿馬」: 馬 1 つにつき戦闘力 +10%（輸入した馬も数える。上限 +50%）（2026-11-28）。移動する固有の資源「名馬」: 5 ターンごとに 3 タイル以内へ移り、モンゴルの文化圏に入るかモンゴルのユニットが同じタイルで手番を終えると馬になる。馬と名馬は畜産なしで見える（2026-11-29） | `ImprovementYieldChanges`、`UnitCombatFreeExperiences`、`StartBias/BonusBiases`、`FreePromotionSets`（`PROMOTION_FINE_HORSES`。`ConditionalCombat/BonusCombatPercents`・`ConditionalCombat/iBonusCombatMaxPercent`）、`Reveal/Bonuses`、資源 `BONUS_FAMOUS_HORSE`（`PrereqOrTraits`・`Wander`） | 実装済み `TRAIT_HORSE_PEOPLE` |
| ローマ（文明） | アッピア街道: 自国の領土の道路・鉄道の移動コスト -50%（道路で 2 倍進める）。都市を建設すると、陸路 6 タイル以内で首都とつながるなら首都までの道路が最初から敷かれる（技術は不要。Civ6 のローマの能力から。2026-11-23） | `Borders/iRouteMovementModifier`、`PyOnCityFounded` の `buildRouteToCapital(pCity, 'ROUTE_ROAD', 6)` | 実装済み `TRAIT_APPIAN_WAY` |
| アウグストゥス | ローマの栄光（2026-11-29 にパクス・ロマーナから改名。Civ5 のローマの能力が元なので、英語名も Civ5 の The Glory of Rome。短縮名「羅」はそのまま）: 首都にある建物を他の都市で建てるとき生産 +50%（2026-11-17 にローマの文明志向から移した） | `iCapitalBuildingProductionModifier` | 実装済み `TRAIT_PAX_ROMANA` |
| ネルウァ（ローマの 3 人目。2026-12-24 に追加。五賢帝の 1 人目） | アリメンタ（短縮名「養育」）: 人口 5 以下の都市の食料 +1（2026-12-28。+2 は強すぎる）。基本志向は拡張だけ。古典時代から、プロジェクト「トラヤヌスを養子に迎える」（費用 250）で次の皇帝に替わる | `CityEffects`（`iMaxPopulation` 5、`YieldChanges` 食料 1）、`ConditionalFreeTraits`（`EraMin` → `TRAIT_ADOPTION_TRAJAN`）、`PROJECT_ADOPT_TRAJAN`（`Actions` の `LeaderType`） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_ALIMENTA` |
| トラヤヌス（五賢帝の 2 人目） | 最大版図（短縮名「版図」）: 都市を占領すると首都に生産力 +100（ゲーム速度で変わる）、都市の数による維持費 -50%。基本志向は拡張・攻撃。中世から「ハドリアヌスを養子に迎える」（450） | `Actions`（`OnCityAcquired`、`bConquest`、`Target` `CAPITAL`、`iProduction` 100、`SpeedScale` `Construct`）、`iNumCitiesMaintenanceModifier` -50 | 実装済み、自動テストで確認（2026-12-29） `TRAIT_LARGEST_EXTENT` |
| ハドリアヌス（五賢帝の 3 人目） | ハドリアヌスの長城（短縮名「長城」）: 陸の国境に壁が立ち、4 本に 1 本が門。交戦中の敵と蛮族は門からしか入れない。国境が動くと建て直し、次の皇帝に替わると、その時の壁が残る。＋ハドリアヌスの水道（短縮名「水道」。後の 2 人も持つ）: 水道橋が 4 タイル先の水源まで届く。基本志向は拡張・攻撃・防衛。ルネサンスから「アントニヌス・ピウスを養子に迎える」（750） | `Borders/Wall`（`iGateEdges` 4）、`Water/LongAqueduct`（`iRange` 4、淡水、1 タイルにつき衛生 +1、水道のタイルの商業 +1） | 実装済み、長城はゲームで確認済み、水道は自動テストで確認（2026-12-29） `TRAIT_HADRIANS_WALL`・`TRAIT_HADRIANS_AQUEDUCT` |
| アントニヌス・ピウス（五賢帝の 4 人目） | 満ちた国庫（短縮名「国庫」）: 平和な間、毎ターン国庫の 5% の利子（最大 50）。＋水道。基本志向は拡張・攻撃・防衛・金融。工業化時代から「マルクス・アウレリウスを養子に迎える」（1150） | `ConditionalFreeTraits`（`bAtPeace` → `TRAIT_FULL_TREASURY_PEACE`）、`GoldInterest`（`iPercent` 5、`iMax` 50） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_FULL_TREASURY` |
| マルクス・アウレリウス（五賢帝の 5 人目。最後） | 自省録（短縮名「自省」）: 戦争中、全都市の研究 +20%、厭戦感情 -50%。＋水道。基本志向は拡張・攻撃・防衛・金融・哲学 | `ConditionalFreeTraits`（`bAtWar` → `TRAIT_MEDITATIONS_WAR`）、`CommerceModifiers`（研究 20）、`iWarWearinessModifier` -50 | 実装済み、自動テストで確認（2026-12-29） `TRAIT_MEDITATIONS` |
| ポルトガル（文明） | 大航海時代: そのターンに初めて見えた海外の陸地 1 タイルにつき、旧世界なら金 +1・研究 +1、新世界なら金 +2・研究 +2（ターンの終わりにまとめて。端数は持ち越し）。首都と陸続きでない陸地も海外（旧世界）に数える（2026-12-26。群島で弱いため）。艦船に歩哨（2026-11-22 に作り直した。歩哨のほかの前の内容はスペインへ移した。地図によって弱く、外洋に出られるのも遅いので数値は大きめ。数値は仮） | `ExplorationRewards`（`EXPLORE_PLOT_OVERSEAS_OLD_WORLD` 金・研究 100、`EXPLORE_PLOT_OVERSEAS_NEW_WORLD` 金・研究 200）、`bOverseasByLandmass`、`FreePromotionSets`（`PROMOTION_SENTRY`） | 実装済み `TRAIT_AGE_OF_DISCOVERY` |
| スペイン（文明） | 新世界探検: 海外に建てた都市の人口 +1、新世界に建てた都市の人口 +1（重なる）。そのうち沿岸の都市には灯台、新世界なら港も。最初に世界一周を達成すると黄金時代（2026-11-23 に追加。2 番目以降は何もない）（2026-11-22 にポルトガルの前の志向「大航海時代」を移して改名。艦船の歩哨はポルトガルに残した） | `Regions/iOverseasCityPopulation`、`Regions/iNewWorldCityPopulation`、`PyOnCityFounded`、`PyOnCircumnavigated`（`iOrder == 1 and startGoldenAge(pPlayer)`） | 実装済み `TRAIT_NEW_WORLD_EXPLORATION` |
| ハイアワサ | 森を育む: 領土の森が広がりやすい。陸の非戦闘ユニットにウッドマンⅡ（2026-11-28。2026-12-24 にシッティング・ブルから移した） | `FeatureEffects/GrowthChanges`、`FreePromotionSets`（`PROMOTION_WOODSMAN2`） | 実装済み、ゲームで確認済み `TRAIT_FOREST_KEEPER` |
| シッティング・ブル | ブラックヒルズの守り（短縮名「黒い丘」。2026-12-24。それまでの「森を育む」はハイアワサへ移した）: 陸上の戦闘ユニットは、自国の領土にいるとき戦闘力 +20%（攻撃でも防御でも） | `FreePromotionSets`（陸の全兵科に `PROMOTION_BLACK_HILLS`。`ConditionalCombat/iInBorders`） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_BLACK_HILLS` |
| エリザベス | 私掠免状: 外洋に出られる艦（キャラベル船以降。私掠船を除く）が、行動「私掠免状を交付」「私掠免状を返上」で国籍を隠す・戻す（どちらも移動力をすべて使い、1 ターンに 1 回）（2026-11-28 に「フリゲートが国籍を隠す」から替えた） | `FreePromotionSets` で目印の昇進 `PROMOTION_BLUE_WATER`（外洋艦隊）を 12 の艦船のクラスに配る。呪文 `SPELL_ISSUE_LETTERS_OF_MARQUE`（条件は外洋艦隊と `reqNotHasPromotion`）・`SPELL_RETURN_LETTERS_OF_MARQUE` が `PROMOTION_LETTERS_OF_MARQUE`（`bHiddenNationality`）を付け外しし、`PyResult` で `finishMoves`。`Help` | 実装済み、ゲームで確認済み `TRAIT_LETTERS_OF_MARQUE` |
| チャーチル | ネバーサレンダー（2026-11-28 に「最も輝ける時」から改名。短縮名「不屈」）: 次のどちらかの間は全都市の生産 +15%: 自分に宣戦してきた相手と交戦中（2026-11-28 に「戦時」から変更）、敵の軍事力の合計が自国より上（2026-12-24）。敵の陸上部隊が自国の領土にいる間はさらに +15%（どちらが宣戦した戦争でも。2026-12-24）。航空ユニットに迎撃Ⅰ（2026-11-28） | `ConditionalFreeTraits` の `bDefensiveWar` と `bOutmatched` で `TRAIT_FINEST_HOUR_WAR`、`bInvaded` で `TRAIT_FINEST_HOUR_INVADED`（どちらも `YieldModifiers`）、`FreePromotionSets` で `UNITCOMBAT_AIR` に `PROMOTION_INTERCEPTION1` | 実装済み、自動テストで確認（2026-12-29） `TRAIT_FINEST_HOUR` |
| ウィリアム3世 | イングランド銀行（短縮名「国債」。2026-12-24）: 国庫がマイナスになっても、支出の 20 ターン分まではストライキが起きない（借金。利子はない。借りた分では買い物できない）。銀行（証券取引所）の生産速度 2 倍（2026-12-26） | `iDebtTurns` 20、建造物の `ProductionTraits`（`BUILDING_BANK`・`BUILDING_ENGLISH_STOCK_EXCHANGE`） | 借金はゲームで確認（2026-12-26）、銀行と証券取引所は自動テストで確認（2026-12-29） `TRAIT_BANK_OF_ENGLAND` |
| ハンニバル | アルプス越え: 陸上ユニットが山岳に入れる（山岳でターンを迎えると 20% のダメージ）。敵の領土での回復 +10。山岳のタイルから攻撃すると戦闘力 +50%（奇襲。2026-11-28） | 昇進の `Movement/ImpassablePlotPassages`・`iEnemyHealChange`・`ConditionalCombat/AttackFromTerrains`（`TERRAIN_PEAK`） | 実装済み `TRAIT_ALPS` |
| ハンニバル | イタリア遠征（短縮名「遠征」。4 つ目の志向。2026-12-12。アルプス越えは相手の土地に山岳がないと効かず弱いので足した）: 本国からの補給なしに 15 年戦い、ローマ兵の装備で再武装した。弓兵・騎乗・白兵戦ユニットは自分の領土の外（敵国でも）でアップグレードできる。自分の領土の外の戦闘で経験値 +1。アップグレードしても経験値が減らない。弓兵・騎乗・白兵戦のアップグレード費 -25%（どこでも）。アップグレードしても移動力が残り、移動力を使い切ったユニットもアップグレードできる。AI も戦地でアップグレードする（`AI_upgrade` が `canUpgrade` を通る） | `UpgradeAnywhereUnitCombats`（`UNITCOMBAT_ARCHER`・`MOUNTED`・`MELEE`、`bExcludeEnemyTerritory` なし）、`iExpOutsideBordersChange` 1、`iMaxExperienceAfterUpgrade` -1、`UnitCombatUpgradeDiscounts` 25（3 兵科）、`bUpgradeKeepMoves`、`bUpgradeWithoutMoves` | 実装済み `TRAIT_ITALIAN_CAMPAIGN` |
| 大キュロス | 四方世界の王（短縮名「四」。2026-11-26 に寛容王（都市を占領しても人口が減らない。サラディンと印象が重なる）から作り直した）: 都市（蛮族を除く）を占領すると、通常の半分の期間の黄金期。最後の都市を占領して文明を滅ぼすと、通常の期間の黄金期（最後の都市では両方起きる）。黄金期の最中なら延び、次に必要な偉人の数は増えない | `PyOnCityAcquired`・`PyOnPlayerEliminated` の `startGoldenAge`（`getGoldenAgeLength` なのでゲーム速度などの補正が乗る）。Help に手で書く | 実装済み `TRAIT_FOUR_QUARTERS` |
| ビスマルク | 鉄と血: 銃火器・装甲ユニットの生産 +25%。外交の取引で「相互不可侵条約」（20 ターン。お互いに宣戦布告できない）を結べる。会話の「エムス電報を公表する」で、AI の指導者をこちらに宣戦布告させる（外交は 2026-12-24） | `UnitCombatProductionModifiers`、`iNonAggressionTurns` 20、`ProvokeWar`（`OptionText`・`MessageText` はエムス電報の文） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_BLOOD_AND_IRON` |
| フリードリッヒ | 軍隊を持つ国家: 白兵戦・銃火器ユニットが戦地でアップグレードできる（2026-11-28 に外した。データは残し、誰も持たない） | `UpgradeAnywhereUnitCombats` | 実装済み `TRAIT_ARMY_STATE` |
| フリードリッヒ | ブランデンブルクの奇跡（短縮名「奇跡」。2026-11-28）: 軍事力が自分より上の文明との戦闘力 +20% | `FreePromotionSets`（`bFreePromotionAllUnitCombats`）で昇進 `PROMOTION_BRANDENBURG_MIRACLE`（`ConditionalCombat/iStrongerEnemy`） | 実装済み、ゲームで確認済み `TRAIT_BRANDENBURG_MIRACLE` |
| イザベル | レコンキスタ: 異教徒との戦闘力 +25%、国教の広まった都市への攻撃 +25% | 昇進の `ConditionalCombat/iOtherReligion`・`ConditionalCombat/iStateReligionCityAttack` | 実装済み `TRAIT_RECONQUISTA` |
| ギルガメッシュ | ウルクの城壁: 城壁と城が陳腐化しない。城壁・城に幸福 +1 ずつ（2026-11-29）。都市の文化による防御と建造物の防御を合計する（2026-11-30 に王建から移した） | `NoObsolescence/BuildingClasses`、`BuildingHappinessChanges`、`bStackCityDefense` | 実装済み `TRAIT_WALLS_OF_URUK` |
| ジウスドラ（シュメールの 2 人目。2026-12-25 に追加） | ディルムンの岸（短縮名「彼岸」）: ゲームの全員に対して地図の東西南北の端を切り、自分のユニット・国境・都市圏・交易網だけが越える（2026-12-27 から）。艦船に無料の昇進「死の水の渡し」（氷に入れる） | `MapWrap/bNoWrapX`・`bNoWrapY`・`bOwnerWrapX`・`bOwnerWrapY`、`FreePromotionSets`、昇進の `Movement/ImpassablePlotPassages` | 実装済み、自動テストで確認（2026-12-29）。画面のつながり方は 2026-12-26 に検証用のシナリオで確認 `TRAIT_SHORE_OF_DILMUN` |
| ザラ・ヤコブ | 信仰の王: 新しい都市に国教が広まる。ほかの文明が宗教を創始すると、首都にその宗教が広まる（さかのぼらない。2026-11-28） | `bNewCityStateReligion`、`bOtherReligionsToCapital` | 実装済み `TRAIT_KING_OF_FAITH` |
| チンギス・ハーン（2026-12-25） | 草原の統一: 陸上の戦闘ユニット（斥候も）は、蛮族との戦闘力 +25%、倒した蛮族（動物は除く）を 50% で配下にする。封建制度を得ると、宣戦の前でも AI の文明に降伏を求められる（2026-12-25 に、ほかの文明のユニットの 15% の捕獲と入れ替えた）。騎乗を得ると蛮族の視界を共有する（蛮族のユニット・動物・都市が見ているタイルが見える。2026-11-19 から） | `FreePromotionSets`（`DOMAIN_LAND` の全兵科に `PROMOTION_STEPPE_UNITY`。`ConditionalCombat/iBarbarian` 25、`CombatSpoils/iBarbarianCapturePercent` 50）、`Submission/bBeforeWar` 1、`ConditionalFreeTraits` の `PrereqTech`（`TECH_HORSEBACK_RIDING`）で `TRAIT_STEPPE_UNITY_VISION`（`Barbarian/bVision`） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_STEPPE_UNITY` |
| チンギス・ハーン（2026-12-24 まで） | 草原の統一: 蛮族と平和。騎乗を得ると蛮族の視界を共有する（蛮族のユニット・動物・都市が見ているタイルが見える。2026-11-19 に追加。視界は強力なので騎乗を条件にした）。ゲーム開始時にゲーム全体を破壊的な蛮族にする（2026-11-29。AI のチンギスでも。「蛮族なし」が有効なら何もしない） | `Barbarian/bAlly`、`ConditionalFreeTraits` の `PrereqTech`（`TECH_HORSEBACK_RIDING`）で `TRAIT_STEPPE_UNITY_VISION`（`Barbarian/bVision`）、`PyOnGameStart` の `forceGameOption(pPlayer, eTrait, 'GAMEOPTION_RAGING_BARBARIANS')`。Help `TXT_KEY_TRAIT_STEPPE_UNITY_HELP` | 実装済み `TRAIT_STEPPE_UNITY` |
| スターリン | NKVD（2026-12-24 に「チェカ」から改名。チェカは 1917〜22 年の組織で、スターリンの時代は NKVD。短縮名も「NKVD」。固有ユニット「チェキスト」の名前はそのまま）: 最初から生産「諜報」（ハンマーを諜報ポイントに）を選べる。固有ユニット「チェキスト」（スパイ。移動力 2、コスト 30）。諜報ポイント +25%。諜報任務「要人の殺害」「要人の誘拐」「体制転覆」（相手が採用できる社会制度を何でも押し付ける）「国教転覆」（自分の国教でない宗教か国教なしを押し付ける）を使える（ほかの文明は使えない。後の 2 つは 2026-11-23 に追加）。水源への毒混入・不満を煽るの値が 8 → 12。ほかの文明と接触する前の諜報ポイントも貯まる（2026-12-10、ユーザーの指定） | 生産の `PrereqOrTraits`（`PROCESS_ESPIONAGE`）、`UniqueUnits`（`UNIT_CHEKIST`）、`CommerceModifiers`、`bStockEspionageBeforeContact`、諜報任務の `PrereqOrTraits`・`DisableTraits`（`ESPIONAGEMISSION_CHEKA_CITY_POISON_WATER`・`_UNHAPPINESS`） | 実装済み `TRAIT_CHEKA`（2026-11-22。焦土 `TRAIT_SCORCHED_EARTH` は同日に削除し、`Borders/EnemyAttrition` はヴィレムへ移した） |
| ガンジー | 非暴力不服従: 敵の厭戦感情 +100%。都市の宗教 1 つにつき偉人率 +10%（2026-11-28 に防衛時の戦闘力 +10% を外し、+50% から上げた）。非難: ガンジーに宣戦した文明への、ほかの文明の態度 -2（その戦争が続く間。2026-11-28） | `iEnemyWarWearinessModifier`、`Religion/iGreatPeopleRate`、`iDenounceAttitudeChange` -2 | 実装済み `TRAIT_SATYAGRAHA` |
| ラムセス２世 | 我が名はオジマンディアス（2026-11-28 に「永遠の記念碑」から改名。短縮名「王」）: すべての世界遺産が陳腐化しない（BtS で陳腐化する 13 個を並べた） | `NoObsolescence/BuildingClasses` | 実装済み `TRAIT_ETERNAL_MONUMENTS` |
| リンカーン | 奴隷解放: 社会制度「奴隷制」を採用できない代わりに、「奴隷解放」を技術（民主主義）なしで最初から採用できる（2026-12-24、ユーザーの指定。奴隷解放を採用していない文明に出る BtS の不満は、民主主義を得ていない文明にもそのまま出る）。奴隷解放に変えても無政府状態にならない（2026-11-29、`NoAnarchyCivics`）。自由主義を得ると全都市に無償の専門家 +1（奴隷解放の採用を条件にすると遅すぎるので、条件は技術だけ） | 社会制度「奴隷制」の `DisableTraits`、`NoTechCivics`、`NoAnarchyCivics`、`PrereqTech` で `TRAIT_EMANCIPATION_ACT`（`iFreeSpecialist`） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_EMANCIPATION` |
| アメリカ（文明） | ホームステッド法: 小屋などの成長 +50%。文化圏の施設は市民を配置しなくても成長する（2026-11-23 に追加） | `iImprovementUpgradeRateModifier`、`bImprovementUpgradeUnworked` | 実装済み、ゲームで確認済み `TRAIT_HOMESTEAD` |
| ハトシェプスト | プント遠征: 他国との交易路 +50%。交易路の収入の 25% を食料に、25% を生産にも（2026-11-28 に「遠く離れた都市との交易路 +50%」から替えた） | `iForeignTradeRouteModifier`、`TradeYieldModifiers`（食料 25・生産 25） | 実装済み、ゲームで確認済み `TRAIT_PUNT` |
| スーリヤヴァルマン2世 | アンコール: 文化レベル「洗練」以上の都市は都市圏の半径 +1（2026-11-28 に外した。効果はロシアの文明の志向へ。データは残し、誰も持たない） | `iCityRadiusChange` + `CityRadiusCultureLevel` | 実装済み、ゲームで確認済み `TRAIT_ANGKOR` |
| スーリヤヴァルマン2世 | 神王の造営（短縮名「造営」。名前は仮。2026-12-24）: 世界遺産を作っている都市では、余った食料も生産力になる。その間、都市は成長しない（開拓者を作るときと同じ） | `FoodProduction/bWorldWonders` | 実装済み、自動テストで確認（2026-12-29） `TRAIT_GOD_KING_WORKS` |
| スーリヤヴァルマン2世（2026-12-24 まで。データは残し、誰も持たない。森の変化と開始位置のバイアスは、ブラジルの「密林の民」に入れた） | 大寺院（短縮名「寺」。2026-11-28）: 都市圏のジャングル 1 つにつき世界遺産の生産 +5%（自国の領土、施設の下のジャングルも数える）。自国の領土の森が毎ターン 1% でジャングルになる（草原だけ）。開始位置のバイアス ジャングル 1 タイルにつき +10%（密林の民と合わせて +20%） | `CityPlotBuildingProductionModifiers`（`FEATURE_JUNGLE`・`bWorldWonders`・5）、`FeatureEffects/Conversions`（森 → ジャングル 100）、`StartBias/Features` | 実装済み、ゲームで確認済み `TRAIT_GREAT_TEMPLE` |
| ペルシャ（文明） | 黄金の帝国（2026-11-26 に作り直した。黄金期を起こしやすく、強くする）: 黄金期は陸上ユニットの移動力 +1、全ユニットの戦闘力 +10%（+15% から下げた）。大将軍でも黄金期を起こせる（偉人とは別の種類）。偉人で起こす黄金期に必要な人数 -1（1・1・2 人…）。自国の黄金期に、黄金期でない文明との戦闘で戦闘力 +20%（戦闘ユニット） | `GoldenAge/iLandMovesChange`、`GoldenAge/UnitClasses`、`GoldenAge/iUnitsChange` -1、`FreePromotionSets` で `PROMOTION_GOLDEN_EMPIRE`（`ConditionalCombat/iGoldenAgeAdvantage` 20・`iGoldenAge` 10。2026-11-29 に条件付きの志向 `TRAIT_GOLDEN_EMPIRE_AGE` から移した） | 実装済み `TRAIT_GOLDEN_EMPIRE` |
| ダレイオス1世 | ダレイコス金貨（短縮名「貨」。2026-11-26。金で領土を得る）: 平時でも AI から都市を金で買える。AI はダレイオスの出す金を 1.25 倍に評価する（都市の値段は 8 割）。インフレ率 -50% | `Deals/bBuyCities`、`Deals/iGoldValueModifier` 25、`iInflationModifier` -50 | 実装済み `TRAIT_DARIC` |
| ルイ14世 | 太陽王: 世界遺産のある都市は、遺産 1 つにつき文化 +3。世界遺産を生産で完成させると、生産コストの 50% をその都市の文化に足す（2026-11-28）。全都市の偉人ポイントが首都のバーに集まる（2026-12-25） | `WorldWonderCommerceChanges`、`iWonderProductionCulturePercent` 50、`iGreatPeopleToCapitalPercent` 100 | 実装済み、自動テストで確認（2026-12-29） `TRAIT_SUN_KING` |
| ジョアン2世 | 探検王: 偵察ユニットが部族集落の報酬を選べ、歩哨の昇進も持つ。首都を建設すると斥候 1 体。固有プロジェクト「トルデシリャス条約」（2026-11-24。光学か紙。コスト 300・数値は仮）: 完成時の首都を通る線で地図を東西に分け、選んだ側（AI は陸の多い側）が優先地域。優先地域の他文明の都市 1 つにつき毎ターン金 +1。他文明が優先地域に都市を建てると、建てた側が 25 ×（建てた側の時代 + 1）× 都市の人口（ゲーム速度で変わる）の金を払う・技術を 1 つ渡す・その都市に「教皇の非難」（`BUILDING_TORDESILLAS_VIOLATION`。不満 +3、建設不可、占領されても残る、核で消えない。2026-11-24 に「トルデシリャス条約違反」から改名。条約が教皇の勅書を下敷きにしていたため）が建つ、から選ぶ | `FreePromotionSets`（`bChooseGoody` の昇進 `PROMOTION_EXPLORER_KING`、`PROMOTION_SENTRY`）、`PyOnCityFounded`、`PROJECT_TORDESILLAS`（`PrereqOrTechs`・`PrereqOrTraits`）、`PyOnProjectBuilt` の `chooseTreatyZone`・`PyOnBeginTurn` の `treatyZoneTurn`・`PyOnOtherCityFounded` の `offerTreatyTerms`、`BUILDING_TORDESILLAS_VIOLATION` | 実装済み `TRAIT_EXPLORER_KING` |
| マンサ・ムサ | 黄金の巡礼: 普通選挙なしで資金による緊急生産ができる（2026-11-19 に「普通選挙を最初から採用できる」から変更）。大商人の代わりにワンガラ商人（移動力 3、交易任務の金 1.5 倍） | `Hurrys`（`HURRY_GOLD`）、`UniqueUnits`（`UNIT_WANGARA_TRADER`） | 実装済み `TRAIT_GOLDEN_PILGRIMAGE` |
| オスマン（文明） | デヴシルメ: 都市を征服すると、その都市で徴兵できるユニットが 1 体と、その都市の国教以外の宗教 1 つにつき 1 体加わる（国教がなければすべての宗教を数える。2026-11-28） | `PyOnCityAcquired`（`createConscripts`・`countCityReligions`） | 実装済み `TRAIT_DEVSHIRME` |
| ギリシャ（文明） | アゴラ: 専門家 1 人につき、科学者 研究 +1、商人 金 +1、技術者 生産 +1、芸術家 文化 +1、スパイ 諜報 +1、聖職者 商業 +1。定住した偉人はそれぞれ 2 倍 | `SpecialistYieldChanges`、`SpecialistCommerceChanges` | 実装済み `TRAIT_AGORA` |
| カルタゴ・イギリス・ヴァイキング・日本・ポルトガル・オランダ・スペイン（文明） | 開始位置のバイアス: 沿岸 +100%（2026-11-28 にヴァイキング・日本・ポルトガル・オランダ・スペインを足した） | 文明の `iStartBiasCoastal` | 実装済み、ゲームで確認済み |
| アステカ（文明。2026-12-25） | 開始位置のバイアス: 都市圏の湖 1 タイルごとに +30%。2026-12-26 から、開始位置の都市圏に湖が 2 タイル以上あることも保証（足りない分は湖にする。バイアスだけでは湖のない所から始まった） | `iStartBiasLake`、`TRAIT_HUMAN_SACRIFICE` の `PyOnGameStart`（`addStartLakes(pPlayer, 2)`） | ゲームで確認（2026-12-26） |
| シュメール（文明） | 両河の間: タイルの川の辺 1 本につき商業 +1、3 本で食料 +1。開始位置のバイアス 川沿い +100%（文明に直接） | `Water/RiverEdgeYieldPercents`（商業 100・食料 34）、文明の `iStartBiasRiver` | 実装済み `TRAIT_MESOPOTAMIA`（バイアスはゲームで確認済み） |
| アレクサンドロス | コスモポリタニズム（2026-12-24 に「オリエンタリズム」から改名。短縮名「世界市民」）: 都市を征服すると、奪った相手の文明の固有ユニット・固有建造物を学ぶ。既存の建物も建て替え（立地の条件は見ない）、作りかけのハンマーも引き継ぐ。今いるユニットはそのまま。2026-12-25 から、相手が属国になったとき（降伏・自発的・独立させた植民地）も学び、自国の固有や先に学んだ固有と並べて使う（オデオンと球技場を同じ都市に建てられる） | `Conquest/bLearnUniqueUnits`・`bLearnUniqueBuildings`・`bLearnFromVassals`・`bStackUniques` | 実装済み、自動テストで確認（2026-12-29） `TRAIT_ORIENTALISM` |
| イギリス（文明） | 日の沈まぬ帝国: 海外（首都と別の地域）で戦うユニットの戦闘力 +15%。艦船の移動力 +1。艦船の生産 +25%、艦船に戦闘術Ⅰ（2026-11-28。作業船は兵科がないので対象外） | 昇進の `ConditionalCombat/iOverseas`（全戦闘ユニット）、BtS の昇進の `iMovesChange`（海洋）、`UnitCombatProductionModifiers`（海洋）、`FreePromotionSets`（`PROMOTION_COMBAT1`） | 実装済み、ゲームで確認済み `TRAIT_SUN_NEVER_SETS` |
| エチオピア（文明） | 高地の王国: 建設した都市のタイルが平原の丘陵になる（2026-11-19 にアドワの戦い（自国の領土の経験値 +50%・戦闘力 +15%）から作り直した。名前は仮）。エリュトゥラー海案内記（2027-01-02。弱かった「丘陵 1 つにつき宗教建築の生産 +10%」と置き換え）: 自分が両方と国境開放している 2 国の間の交易路の商業の 10% を金で得る。2 国が取引している資源が首都にも 1 種類 1 つ届く | `PyOnCityFounded` の `makeCityPlotHills`、`TransitTrade`（10・`bSupplyBonuses`・`iMaxBonuses` 1） | 実装済み `TRAIT_HIGHLAND_KINGDOM`・`TRAIT_PERIPLUS` |
| ズールー（文明） | アマブト（年齢連隊）: 社会制度なしで毎ターン 2 体まで徴兵できる（マップの大きさで補正。デュエル・タイニーでも 1 体）。失う人口の計算 -50%（歩兵・機械化歩兵も 1 人）、必要な人口 -2（徴兵の分と合わせて 4）、必要な自国の文化 -10%（0%）、不満 -1 人（2 人）、不満の期間 -25%、徴兵したユニットも都市の経験値を全部得る（イカンダの +3 で昇進 1 つ）。2026-11-26 に `iFreeExperience` +2 から作り直した | `Conscription` の一式 | 実装済み、ゲームで確認済み `TRAIT_AMABUTHO` |
| ヴィクトリア | 万国博覧会: 世界遺産を生産で完成させると、その都市に遺産の偉人ポイント 10 ターン分（ゲームの速度で調整。2026-11-28）。固有プロジェクト「水晶宮の万国博覧会」（2027-01-01。蒸気機関。コスト 1000・数値は仮）: 完成すると、以後、出会った 3 文明が持つ技術を得る。完成させた都市に、世界で生まれた偉人 1 人につき文化 100。2027-01-01 まであった「世界遺産 1 つにつき全都市の研究 +1」は、遺産の数×都市の数で伸びて強すぎたので外した | `iWonderGreatPeopleTurns` 10、`PROJECT_CRYSTAL_PALACE`（`iTechShare` 3、`Actions` の `addCultureForGreatPeople(pCity, 100)`） | 実装済み `TRAIT_GREAT_EXHIBITION` |
| ペリクレス | ペリクレス時代: 黄金時代の期間 +50%、黄金時代の偉人ポイント +100%。黄金時代中に偉人（大将軍を除く）が生まれると黄金時代が 2 ターン延びる（ゲームの速度で調整。1 回の黄金時代で通常の長さまで）。黄金時代中は文化 +25%（2026-11-28） | `iGoldenAgeModifier`、`GoldenAge/iGreatPeopleRateModifier`、`PyOnGreatPersonBorn`（`extendGoldenAge`）・`PyOnGoldenAgeStart`（カウンターを 0 に）、`bGoldenAge` で `TRAIT_AGE_OF_PERICLES_GOLDEN`（`CommerceModifiers`）、`Help` | 実装済み、ゲームで確認済み `TRAIT_AGE_OF_PERICLES` |
| ブレヌス | 敗者に災いあれ: 戦闘に勝つたびに、負けた側の国庫の 5% を奪い、倒したユニットの基本の戦闘力 × 2 の金を得る（生産の速度で調整。2026-11-28 に金 +5 から替えた） | 昇進の `CombatSpoils/iGoldStealPercent`（上限なし）・`CombatSpoils/iGoldPerStrength` 200（全戦闘ユニット） | 実装済み、ゲームで確認済み `TRAIT_VAE_VICTIS` |
| ユスティニアヌス1世 | ハギア・ソフィア: 僧院が陳腐化しない。宗教を創始すると、聖都にその宗教の宣教師 +2 体（BtS の 1 体と合わせて 3 体。2026-11-22 に追加）。僧院を生産（購入を含む）で建てると、その都市にその宗教の宣教師が 1 体（上限を無視）。大聖堂の生産 +100%（2026-11-28） | `NoObsolescence/SpecialBuildings`（`SPECIALBUILDING_MONASTERY`）、`PyOnReligionFounded`（`createMissionaries(pPlayer, eReligion, 2, pCity)`）、`PyOnBuildingBuilt`（`isSpecialBuildingIn`・`createMissionaries`）、`SpecialBuildingProductionModifiers`（大聖堂）、`Help` | 実装済み `TRAIT_HAGIA_SOPHIA`（僧院はゲームで確認済み） |
| ビザンチン（文明） | 位階（Civ6 の位階から。2026-11-29 に英語名を Court Ranks から Civ6 の Taxis に替えた。昇進も同じ）: 航空以外の全戦闘ユニットが、国教の僧院 1 つにつき戦闘力 +2%、寺院 +3%、大聖堂 +5%、聖地 +10%（合計の上限 +50%）。陳腐化した僧院は数えないが、ユスティニアヌス1世なら僧院が陳腐化しないので残る。固有の諜報任務「絹の密輸」（2026-12-24）: 相手の領土にある暦の資源（バナナ・染料・香・絹・香辛料・砂糖）のうち、自国が持っていないもののタイルの上でスパイが行うと、その資源が 1 つ首都に加わる。前提は暦。取引で受け取っている資源は「持っている」に数えない | `FreePromotionSets`（`PROMOTION_RANKS`。昇進の `ConditionalCombat/BuildingCombatPercents` の `bStateReligion`、聖地は 7 宗教の建物クラスを 1 つずつ、`ConditionalCombat/iBuildingCombatMaxPercent` 50）、`ESPIONAGEMISSION_SILK_SMUGGLERS`（`PrereqOrTraits` `TRAIT_RANKS`・`SmuggleBonuses`） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_RANKS` |
| アショーカ | ダルマの勅令: 都市の宗教 1 つにつき、その都市で作ったユニットの経験値 +1（2026-11-28 に「国教の都市の幸福 +1・衛生 +1」から替えた。経験値は戦争の準備中に要るので平時も効く）。2026-11-29 に徳川家康と同じ天下泰平（戦争が終わると 20 ターン泰平志向）を足した（カリンガ戦争の悔恨）。徳川はリメイクするので、共有する子の志向の表示名をアショーカ向けに替えた（`TRAIT_PAX_TOKUGAWA_WAR` は「ダルマの勅令（戦時）」、`TRAIT_PAX_TOKUGAWA_PEACE` は「ダルマの治世」。種類名と徳川の本体「天下泰平」はそのまま） | `Religion/iExperience`、`ConditionalFreeTraits`（`TRAIT_PAX_TOKUGAWA_WAR` を共有）、Help は `TXT_KEY_TRAIT_PAX_TOKUGAWA_HELP` を共有 | 実装済み、ゲームで確認済み `TRAIT_DHAMMA` |
| スレイマン | 立法者（2026-11-28 に「大建築家スィナン」から改名。短縮名「立法」）: 大技術者の偉人ポイント +100%。自国の都市が文化で反乱・寝返りを起こさない。他国の文化による不満がない（2026-11-28）。イブラヒム（2027-01-02）: 官吏を得ると首都に 1 人だけ現れる。見えないユニットで、都市に駐在している間だけ称号が働く（下の「イブラヒム」） | `GreatPeopleClassRateModifiers`（大技術者）、`CultureFlip/bNoRevoltAndNoFlip`、`bNoForeignCultureAnger`、`Actions`（`UNIT_IBRAHIM`） | 実装済み `TRAIT_SINAN` |
| オラニエ公ヴィレム1世 | 洪水線: 自国の領土では、交戦中の敵の陸上ユニットの移動コスト +1。自国の領土にいる交戦中の敵が毎ターン最大 HP の 10% を失う（50% まで） | `Borders/iEnemyMoveCost`、`Borders/EnemyAttrition` | 実装済み `TRAIT_RELIEF_OF_LEIDEN`（移動コストはゲームで確認済み。2026-11-22 に「ライデンの解放」から改名し、損耗をスターリンから移した） |
| ブーディカ | 復讐の女王: 自分の都市を一度でも征服した文明との戦闘力 +25%。厭戦感情による不満がない。その相手との厭戦感情が生むはずの不満の割合 1% につき戦闘力 +1%（上限 +50%）（2026-11-28） | `iWarWearinessModifier` -100、`FreePromotionSets`（`bFreePromotionAllUnitCombats`）で昇進 `PROMOTION_REVENGE_QUEEN`（`ConditionalCombat/iRevenge` 25・`ConditionalCombat/iWarWeariness` 100・`ConditionalCombat/iWarWearinessMax` 50） | 実装済み、ゲームで確認済み `TRAIT_REVENGE_QUEEN` |
| メイヴ（ケルトの 3 人目。2026-12-25 に追加） | クアルンゲの牛捕り（短縮名「牛捕り」）: 固有プロジェクト「マハの呪い」（多神教、費用 200。最初の時代から 1 回分あり、時代ごとに 1 回分たまる。使わない分は持ち越す。作るたびに費用 +50%）が完成すると、自分のチームと属国を除く全文明が 2 ターン（速度が普通の場合。迅速 1・優雅 3・マラソン 4。メイヴと交戦中の文明は 2 倍）無政府状態になり、その全ユニットと蛮族が動けない（防御と回復はできる）。AI は戦争中だけ作る | `PROJECT_CURSE_OF_MACHA`（`iStockPerEra` 1、`iCostGrowthPercent` 50、`Actions` の `OnBuilt` で `stopTheWorld`、`bAtWar` の `iAIValue`） | 実装済み、ゲームで確認済み `TRAIT_CATTLE_RAID` |
| ピョートル | 大使節団: その技術を持つ既知の文明 1 つにつき研究費 -5%（-40% まで。2027-01-01 に -10%・-75% から下げた。7 文明が持つ技術が約 3.3 倍の速さになっていた） | `KnownTechCost` | 実装済み、ゲームで確認済み `TRAIT_GRAND_EMBASSY` |
| ユリウス・カエサル | 来た、見た、勝った: 都市を征服すると全ユニットが全回復 | `Conquest/bHeal` | 実装済み、ゲームで確認済み `TRAIT_VENI_VIDI_VICI` |
| マリ（文明） | サハラ交易: 全都市で、都市圏の砂漠 1 タイルにつき、その都市の食料 +0.5・商業 +1（砂漠のタイルそのものは変わらない。2026-12-10 に首都だけから全都市に広げた。都市圏が重なる砂漠は、それぞれの都市で数える）。砂漠が交易網をつなぐ。砂漠のバイアス | `CityEffects` の条件なしの項目の `TerrainYieldPercents`（砂漠 食料 50・商業 100）、`TerrainTrades`（砂漠）、`StartBias/Terrains`（砂漠 10） | 実装済み `TRAIT_TRANS_SAHARAN` |
| カルタゴ（文明） | 傭兵: 普通選挙なしで、資金でユニットを緊急生産できる。資金で緊急生産したユニットは経験値 +2（普通選挙で緊急生産した場合も）（2026-11-19） | `Hurrys`（`HURRY_GOLD`、`bUnitsOnly`、`iExperience` 2） | 実装済み `TRAIT_MERCENARIES` |
| ド・ゴール | レジスタンス: 都市を占領される（破壊される）と、その近くにパルチザンが（人口 + 2）体現れる。首都で徴兵できるユニットで、都市の文化レベルに応じて戦闘術Ⅰ～Ⅵを持つ（2026-11-19。人口と文化レベルは占領される前のもの）。解放者（2026-11-30）: 元の持ち主から奪われた都市への攻撃 +25%（全戦闘ユニットに昇進「解放者」）。征服した都市を解放すると、首都に無償の大将軍 1 人、受け取った文明の態度 +2（ずっと） | `PyOnCityLost` で `createPartisans`、`FreePromotionSets` で `PROMOTION_LIBERATOR`（`ConditionalCombat/iConqueredCityAttack` 25）、`Liberation`（`iGreatGenerals` 1・`iAttitudeChange` 2） | 実装済み `TRAIT_RESISTANCE` |
| ワシントン | ミニットマン: 戦争が始まると（交戦相手がいない状態から）、首都と人口 3 以上の都市に、その都市で徴兵できるユニットが 1 体ずつ現れる（2026-11-19。2026-11-28 に人口 5 → 3）。陸の戦闘ユニットに昇進「デラウェア渡河」（渡河の攻撃の -25% を打ち消す。2026-11-28）。全戦闘ユニットに昇進「自由の息子たち」（現在・かつての宗主国との戦闘力 +25%。数値は仮。2026-11-28） | `bAtWar` で `TRAIT_MINUTEMEN_WAR`、その `PyOnGained` で `createCityConscripts`。`FreePromotionSets` で `bRiver` だけの昇進 `PROMOTION_DELAWARE`、`bFreePromotionAllUnitCombats` で `PROMOTION_SONS_OF_LIBERTY`（`ConditionalCombat/iFormerMaster` 25） | 実装済み `TRAIT_MINUTEMEN` |
| 日本（文明。2026-12-24） | 武士道: 白兵と火器のユニットは、傷ついても戦闘力が落ちない。石高制（短縮名「石高」。数値は仮）: 軍事ユニットを作っている都市では、余った食料も生産力になる（その間、都市は成長しない）。総人口の 20% の数のユニットに維持費が掛からない | `FreePromotionSets`（`UNITCOMBAT_MELEE`・`UNITCOMBAT_GUN`）、`bMilitaryFoodProduction`、`iFreeUnitsPopulationPercent` 20 | 実装済み、自動テストで確認（2026-12-29） `TRAIT_BUSHIDO`・`TRAIT_KOKUDAKA` |
| 徳川家康 | 鎖国: 固有の社会制度「鎖国」が重商主義に替わる（2026-11-29 に天下泰平から替えた）。重商主義の効果（都市ごとに専門家 1 人、外国との交易路なし、外国の企業なし）に加えて、相互通行があっても他国のユニットは領土に入れない（戦争中の相手、スパイ・大スパイ、私掠船など国籍を隠したユニットは入れる。オランダの東インド会社の船・大商人・宣教師は入れない）。領土は、見えていない他国の地図では毎ターン未探索に戻る（人工衛星を持つ文明には戻らない）。ポルトガルの探検の報酬で毎ターン稼げるのは承知の上。元の天下泰平の本体 `TRAIT_PAX_TOKUGAWA` は使わずに残し、子の志向はアショーカが使う | `CIVIC_SAKOKU`（`PrereqOrTraits`・`ReplacedCivic` が重商主義、`bClosedBorders`・`bHiddenTerritory`） | 実装済み `TRAIT_SAKOKU` |
| 朝鮮（文明） | 両班: ゲーム開始時から全都市で全専門家（聖職者・芸術家・科学者・商人・技術者・スパイ）の枠 +1。教育を得ると全専門家の枠が無制限になる（2026-11-21。名前は仮） | `SpecialistSlotChanges`（各 1）、`PrereqTech`（`TECH_EDUCATION`）で `TRAIT_MUNBAN`（文班。`SpecialistSlotChanges` 各 -1） | 実装済み、ゲームで確認済み `TRAIT_YANGBAN` |
| 王建 | 後三国統一: 征服した都市のほかの文明の文化の 50% を自分の文化に移す（2026-11-21。新羅の帰順・甄萱の亡命を受け入れた統一）。文化と建造物の防御の合計は 2026-11-30 にギルガメッシュへ移した。三京制・西京（2026-11-30。開京・西京・東京）: 紫禁城を 3 つまで建設でき、他国の首都だった都市では紫禁城の生産 +100% | `Conquest/iCulturePercent` 50、`NationalWonderMaxChanges`（紫禁城 +2）、`CityEffects` の `bFormerCapital` の項目の `BuildingProductionModifiers`（紫禁城 100） | 実装済み、ゲームで確認済み `TRAIT_LATER_THREE_KINGDOMS` |
| バビロニア（文明。2026-12-24） | 天文日誌（短縮名「天文」。名前と数値は仮）: 図書館が、建てたあとに時代が進むごとに研究 +2（古代に建てたら、中世で +4、ルネサンスで +6） | `BuildingEraChanges`（`BUILDINGCLASS_LIBRARY`、研究 2） | 実装済み、自動テストで確認（2026-12-29） `TRAIT_ASTRONOMICAL_DIARIES` |
| バビロニア（文明。2026-12-24 まで。データは残し、誰も持たない） | 空中庭園: 余剰の衛生 2 につき、その都市の研究 +1。穀物庫・水道橋・雑貨商・病院・リサイクル施設を生産で建てるたびに、その都市の人口 +1（2026-11-22） | `HealthyCommercePercents`（研究 50）、`PyOnBuildingBuilt` で `isBuildingClassIn` と `pCity.changePopulation(1)` | 実装済み、ゲームで確認済み `TRAIT_HANGING_GARDENS` |
| ハンムラビ | 法典: 法律の社会制度を同時にさらに 1 つ採用できる | `CivicOptionExtraSlots`（`CIVICOPTION_LEGAL` 1） | 実装済み、ゲームで確認済み `TRAIT_LAW_CODE` |
| 神聖ローマ（文明） | 帝国諸侯: 最初の都市を建てると、5 タイル以内に諸侯の 6 文明のどれかが AI の初期ユニットを連れて参加し、自発的な属国になる（2026-12-24 から。それまでは永久同盟で同じチーム）。諸侯の AI 補正は、どの難易度でも貴族（2026-12-24 から。それまでは開拓者）。技術と研究は別々で、国力の差では離反しない。離反するのは、皇帝が AI で、態度が「激怒」まで落ちたときだけ（皇帝が人間なら、自分からは離反しない） | `FoundingVassal`（`HANDICAP_NOBLE`・`iRange` 5・`CivilizationTypes` 諸侯の 6 文明・`bVassalState` 1）、諸侯の指導者の `VassalRefuseAttitudeThreshold` を `ATTITUDE_FURIOUS` | 実装済み、自動テストで確認（2026-12-29） `TRAIT_IMPERIAL_ESTATES` |
| マヤ（文明） | 長期暦: 神学を得た後、マヤ長期暦の周期（394 年。西暦 830・1224・1618・2012 年）が終わるたびに、偉人を 1 人選んで首都に出す（選んだ偉人は、全員を選ぶまで選べない。全員を選ぶとまた全員を選べる）。神学を得た次のターンから、右上の日付が長期暦になり、マウスを重ねると西暦が出る（Civ5 のマヤ。2026-11-23。2026-11-26 に、暦も偉人と同じ神学から切り替わるようにした。それまではゲーム開始時から長期暦だった） | `PyOnBeginTurn` の `chooseGreatPeopleByCalendar(pPlayer, eTrait, 'TECH_THEOLOGY', 394, 2012, 'TRAIT_LONG_COUNT_CALENDAR')`、子の `TRAIT_LONG_COUNT_CALENDAR`（マヤ暦、短縮名「マヤ暦」）の `bLongCountCalendar`。技術名は Python の 1 か所だけに書く | 実装済み `TRAIT_LONG_COUNT` |
| ルーズヴェルト | 民主主義の兵器廠（短縮名「廠」）: 自国の都市にいるユニットを、行動ボタン「レンドリース」で平和な文明の首都に送る（積み荷も一緒、UnitAI は既定に戻る）。送ったユニットの生産コストの 50% を研究、25% を金として得る。送るたびに相手の態度（取引）+1、+4 まで（2026-11-26。数値は仮。財政難にさせる抜け道は防がない）。2026-12-13 から、相互通行条約を結んだ文明（チームメイトと自分の属国は条約なしで）にだけ、軍事ユニットだけを送れる | `LendLease`（`iResearchPercent` 50・`iGoldPercent` 25・`iAttitudeChange` 1・`bOpenBordersOnly` 1・`bMilitaryOnly` 1） | 実装済み `TRAIT_ARSENAL_OF_DEMOCRACY` |
| シャカ | 牛の角の陣（短縮名「角」）: 陸上の戦闘ユニットが、攻撃するときは相手の、守るときは自分の周囲にいる自軍の陸上ユニット（戦闘力 1 以上）1 体につき戦闘力 +1%、攻撃側の反対側の 3 タイル（背後）では +2%。1 タイル 10 体まで（横 4 タイルで最大 +40%、背後 3 タイルで +60%、計 +100%）。攻撃側のタイルは数えない。都市の攻撃・防御にも効く（2026-11-26。Civ6 の側面攻撃・支援から） | `FreePromotionSets`（`PROMOTION_BULL_HORNS`。昇進の `ConditionalCombat/Encirclement` 1・2・10。陸上の 8 兵科と `DOMAIN_LAND`） | 実装済み、ゲームで確認済み `TRAIT_BULL_HORNS` |
| ナポレオン | 大陸軍（短縮名「陸」）: 対仏大同盟 — 自分への態度が「激怒している」AI の文明 1 つにつき全ユニットの戦闘力 +20%、「いらだっている」1 つにつき +10%（上限 +60%。人間・自分のチームは数えない。交戦中かどうかは別に数えない）。大陸軍 — ユニットのままの大将軍と同じタイルにいる白兵戦・騎乗・攻城・銃兵ユニットと、その大将軍自身に昇進「大陸軍」（移動力 +1）（2026-11-26。数値は仮。カリスマ志向の態度 +1 と向きが逆なのは演出として残す） | `FreePromotionSets`（`bFreePromotionAllUnitCombats`）で昇進 `PROMOTION_COALITION`（`ConditionalCombat/AttitudeCombatPercents`）、`StackPromotions`（`UNITCLASS_GREAT_GENERAL` → `PROMOTION_GRANDE_ARMEE`、`bStackUnitsToo`） | 実装済み `TRAIT_GRANDE_ARMEE` |
| クビライ | 大元ウルス（短縮名「元」）: 戦争で相手の首都を占領すると、相手の基本志向のうち持っていないものから 1 つをランダムに得る。相手を滅ぼすと、持っていない基本志向をすべて得る。ジャムチ（駅伝制）— 全都市の交易路 +1（2026-11-26。設計は 2026-11-25。渡るのは基本志向 11 個だけで、文明志向・指導者固有の志向はクセが強いので渡さない。`TraitGain/OnFriendly` は別の文明のために残す → 2026-12-24 にマリア・テレジアの「国母」に使った） | `TraitGain/bOnCapitalCapture`、`TraitGain/bOnElimination`、`iTradeRoutes` 1 | 実装済み `TRAIT_YUAN_ULUS` |
| パカル2世 | 密集する都市国家（短縮名「邦」）: 都市どうしの最低距離 -1（間に 1 マスで建てられる）。余剰の衛生 2 につき、その都市の金 +1（2026-11-26 に 1 につき +1 から下げた。都市数の維持費を払い、狭い都市圏で余る拡張志向の衛生 +2 を生かす）。3 タイル以内にある自分のほかの都市 1 つにつき、その都市の研究 +1・文化 +1、首都では 2 倍（都市を詰めて建てる動機。2026-11-26。設計は 2026-11-25。数値は仮。バビロニアの `HealthyCommercePercents` は研究なので重複としない） | `iMinCityRangeChange` -1、`HealthyCommercePercents`（金 50）、`NearbyCityCommerce`（`iRange` 3・研究 1・文化 1）と、首都の 2 倍の分の `CityEffects`（`bCapital` の項目に同じ `NearbyCityCommerce`） | 実装済み `TRAIT_CITY_STATES` |
| エカチェリーナ2世 | 啓蒙専制（短縮名「啓」）: ポーランド分割 — 文化で上回った他国の都市は反乱が起きやすく（+100%）、1 回目の反乱で寝返る。エルミタージュ — 都市画面の偉人のプログレスバーをクリックすると、足りない偉人ポイントを 1 ポイントあたり 3 ゴールドで買い、その場で偉大な芸術家が生まれる（1 都市につき 1 ターンに 1 回）。金で芸術家を買い、国境の都市で傑作を使って隣の都市を寝返らせる（スターリンは諜報、ピョートルは技術と分ける。2026-11-26。設計は 2026-11-25。数値は仮） | `CultureFlip`（`bInstantFlip` 1・`iRevoltChance` 100）、`GreatPeopleHurry`（`iGoldPerPoint` 3・`UNITCLASS_ARTIST`） | 実装済み `TRAIT_ENLIGHTENED_ABSOLUTISM` |
| 毛沢東 | 大躍進（短縮名「進」）: 国有化の代わりに固有の社会制度「大躍進」を採用できる。国有化の効果に加えて工房の生産 +1、決議とスパイによる社会制度の強制を受けない。採用している間は人民公社（短縮名「公社」）を持つ: 小屋・集落・村・町を工房に替えると金（町で大商人の交易任務の平均の 4 分の 1。交易の利益 5 として `(iBaseTrade + iTradeMultiplier × 5) × 速度 / 4`、通常の速度で 375。村 40%・集落 15%・小屋 5%）、農地を工房に替えるとそのタイルの都市に生産（30 × `iTrainPercent`）。工房はほかの施設に変えられず、自分で略奪もできない（敵の略奪は BtS どおり）。都市の将来を売って、いまの工業を買う。共産主義の前は効果がない（承知の上。設計はユーザー、2026-11-25。2026-11-26） | 固有の社会制度 `CIVIC_GREAT_LEAP`（`ReplacedCivic` 国有化、`PrereqOrTraits`、`bNoForcedCivics`、`FreeTraits`）、`LockedImprovements`、`PyOnImprovementChanged` | 実装済み、ゲームで確認済み `TRAIT_GREAT_LEAP`・`TRAIT_PEOPLES_COMMUNE` |
| シャルルマーニュ | 十二聖騎士（短縮名「聖騎士」）: 大将軍の代わりに固有の大将軍「聖騎士」が生まれる。『ローランの歌』『狂えるオルランド』の 12 人（ローラン、オリヴィエ、テュルパン、オジエ、ネーム、ルノー、アストルフォ、ブラダマンテ、ルッジェーロ、マルフィーザ、ブランディマルテ、ドゥドーネ）の名前が付き、13 人目からは名前なし。経験値 30・大将軍の昇進・武勇（毎ターン経験値 +1、100 まで）を持ち、陸上の軍事ユニットに無料でアップグレードできる（名前・経験値・昇進は残り、大将軍の能力は失う）。両方の作品にいる人物はフランス語の名前にした（2026-11-26） | `UniqueUnits`、`UnitClassUpgrades`、`FreePromotions`（大将軍の昇進は BtS で `iUpgradeDiscount` 100 なので無料）、`PyOnCreated`（`gainExperience`・`keepExperienceOnUpgrade`。大将軍が合流したユニットの扱いにして、アップグレードで経験値が 10 に切り捨てられないようにした）、昇進の `FreeXP/iPerTurn`・`FreeXP/iCap` | 実装済み `TRAIT_TWELVE_PALADINS` |

- 2026-11-15 に XML に入れた。文明志向は文明の `Traits`、指導者志向は指導者の `Traits` の 3 つ目。テキストは `CIV4GameText_TraitWorkshop_Civs.xml`。昇進は `PROMOTION_FLOWER_WAR`（花の戦争）・`PROMOTION_LONGSHIP`（ロングシップ）・`PROMOTION_SEA_RAIDER`（上陸の心得）・`PROMOTION_RAIDING`（略奪行）。フランスの無政府期間中の志向は `TRAIT_REVOLUTIONARY_FERVOR`（革命の熱狂）
- 2 回目（2026-11-15）に入れた 34 件の仮の数値: 砂漠の移動 2 倍・防御 +25%、インカ・アラブ・エジプトのバイアス 1 タイルにつき +10%、馬のバイアス +50%、産業化 +10%、首都の建物 +50%、幹部 +50%、サラディンの建物 +50%、森の広がり +40、戦時の生産 +15%、山岳のダメージ 20%、銃火器・装甲 +25%、異教徒 +25%、損耗 10%（50% まで）、防衛 +10%、敵の厭戦感情 +50%
- 3 回目（2026-11-15）の仮の数値: 小屋の成長 +50%、遠い交易路 +50%、アンコールは文化レベル「洗練」から、黄金時代の戦闘力 +15%、沿岸・川のバイアス +100%
- 4 回目（2026-11-15）の仮の数値: ワンガラ商人の移動力 3（大商人は 2）、交易任務の金 1.5 倍（基本 750・倍率 300。大商人は 500・200）
- ギリシャの前の案（都市の間隔 `iMinCityRangeChange`）は空いた。ペリクレスの前の案（芸術家 文化 +2）はギリシャと数値の違いしかなくなったので、別の案にする（黄金時代の案など）
- カルタゴ（2026-11-19 に傭兵）・スペイン（2026-11-22 に新世界探検）とユスティニアヌス1世（サラディンと同じタグになった）は別の案を考える
- 数値はユーザーが決めていないものを仮に入れた（変えてよい）: 湖のタイル 食料 +1・生産 +1、花の戦争 25% で労働者、革命 黄金期は無政府期間の 200%・無政府期間中の戦闘力 +25%、略奪 1 回で HP 25% 回復、開始位置のバイアス 森・ジャングル 1 タイルにつき +10%
- これからは、確定したものをその都度 XML に入れる（2026-11-15 にユーザーの指示）
- 2026-11-17: ローマの文明志向をアッピア街道に替え、パクス・ロマーナはアウグストゥスに移した（ユーザーの管理票のメモから）。仮の数値: 道路の移動コスト -50%。移す先の指導者はユーザーが指定していないので、パクス・ロマーナを始めたアウグストゥスにした
- 5 回目（2026-11-17）の仮の数値: エチオピアの経験値 +50%、イギリスの海外の戦闘力 +15%、ズールーの経験値 +2、ヴィクトリアの研究 +1、ペリクレスの黄金時代 +50%・偉人ポイント +100%、ブレヌスの金 +5（エチオピアの領土内 +15% と艦船の移動力 +1 はユーザーの指定）。新しいタグの分: アショーカの幸福・衛生 +1、スレイマン +100%、ヴィレム +1、ブーディカ +25% は提案の値。ピョートルの -10%・-75% はユーザーの指定。ユスティニアヌス1世の寺院・大聖堂の生産 +100% は宗教志向（BtS）と同じ効果なので入れず、代わりの案を待つ。黄金時代の期間はゲーム開始時に 1 回だけ適用する
- 始皇帝の最初の案「長城線」（万里の長城が陳腐化しない）は取り下げた。BtS の万里の長城はもともと陳腐化しない（`ObsoleteTech` が `NONE`）
- 2026-11-19: マリの文明志向（ユーザーの管理票の記入「都市圏内の砂漠タイル 1 つにつき、首都タイルの食料と商業にボーナス」から）。仮の数値: 砂漠 1 タイルにつき食料 +0.5・商業 +1、砂漠のバイアス 1 タイルにつき +10%（アラブと同じ）。砂漠を交易網にするのはユーザーの指示
- 2026-11-22: バビロニアの文明志向（ユーザーの指定）。余剰の衛生は UB の庭園（衛生 +2）・世界遺産の空中庭園と合う。建物で人口を得る効果のために、master に志向のフック `PyOnBuildingBuilt` を足した
- 2026-11-22: ハンムラビの指導者志向「法典」（ユーザーの指定）。このために master に社会制度の枠（`CivicOptionExtraSlots`）を足した。略称の「法」はアショーカのダルマ志向が使っているので「典」
- 2026-11-23: 神聖ローマの文明志向「帝国諸侯」（ユーザーの指定。master に `FoundingVassal` を足した）。ドイツとフリードリッヒの志向は、バランスのため後半に効くものにしたほうがよいかもしれない（ユーザーの余談。ドイツの産業化は後半向け、フリードリッヒの軍隊を持つ国家は火薬以降で効く）
- 2026-11-29: 批評を受けて調整。開始位置のバイアスを志向の `StartBias` に足した: アラブ（最後の預言者。砂漠 10・オアシス 10。ベドウィンの置き換えでバイアスが無くなっていた）、ヴァイキング（ロングシップ。川 100。沿岸 100 は文明のまま）、エチオピア（高地の王国。丘陵 10）、マリ（サハラ交易。川 100 を砂漠 10 に足した）、ドイツ（産業化。鉄・石炭 1 つにつき 50）。ハンニバルとメフメド2世には足さない（山岳・内陸は開始位置でなく征服先にあるべき地形）。マンサ・ムサの金の緊急生産を建造物だけ（`bBuildingsOnly`）にして、カルタゴの傭兵（ユニットだけ）と分けた。ハンニバルとワイナ・カパックの山岳は、自国内だけ・ダメージなしと、敵国内も可・山岳からの攻撃ボーナスで分かれているので変えない

## リリースに向けたリメイク（2026-11-27〜28 に決定、未実装）

civfanatics での公開（`master` を枠組み、この Mod をその使用例として出す）に向けて、文明と指導者の志向を見直した。ユーザーの管理票 `docs/better_trait_mod_civs_v5.xlsx` の赤字をもとに、1 文明ずつ決めた。

- 進め方: まず理想の設計で志向を確定し、AI への対応はそのあとの段階で行う（2026-11-27 にユーザーが決定）
- 2026-11-27〜28 のセッションは設計だけ。実装は次以降のセッションで行う
- 管理票の「状態」の欄は古い。11-24〜27 に実装したもの（ペルシャの文明、ズールー・シャカ、中国・毛沢東、アラブの文明）は解決済み
- 上の「使った効果」と「新しい志向で決まったこと」の表は、実装したときに書き換える
- 外した志向（チナンパ `TRAIT_CHINAMPA`、ホームステッド法 `TRAIT_HOMESTEAD`、軍隊を持つ国家 `TRAIT_ARMY_STATE`）は、データを消さずに誰も持たない状態で残す（ベドウィンと同じ）。アンコール `TRAIT_ANGKOR` の効果はロシアの文明の志向に移す

### 実装の順番

新しいタグとフックは `master` で作ってから `civ-design` にマージし、文明の XML はそのあと `civ-design` で書く（`CLAUDE.md` の git の節）。`master` にいるときは `git show civ-design:docs/civ-design.md` でこの節を読む。

#### 段階 1: XML・Python だけ（DLL の変更なし）

共通関数が要るものは `master` の `CvHookUtils.py` に足す。

2026-11-28: 19 件すべてを実装し、ゲームで確認した（共通関数 `createConscripts`・`countCityReligions`・`isSpecialBuildingIn`・`extendGoldenAge` は `master`）。

- シッティング・ブル: 非戦闘ユニットにウッドマンⅡ
- イギリス（文明）: 艦船の生産 +25%、海洋ユニットに戦闘術Ⅰ
- エリザベス: 私掠免状の付け外しの呪文
- ガンディー: 防衛 +10% を外す、敵の厭戦感情 50 → 100（非難は段階 3）
- ラムセス2世: 改名だけ
- ドイツ（文明）: 資源ごとの生産
- フリードリッヒ: 軍隊を持つ国家を外す（新しい志向は段階 2）
- ロシア（文明）: 文化圏 +1 を外し、都市圏の半径 +1 とツンドラ・雪原の食料 +1
- ヴァイキング（文明）: キャラベル船・ガレオン船・私掠船も川を進める
- オスマン（文明）: デヴシルメの宗教の数
- スレイマン: 反乱・寝返りなし、改名（他国の文化による不満は段階 2）
- サラディン: 占領しても人口が減らない
- ワイナ・カパック: 非戦闘ユニットにゲリラⅡ（道路は段階 2）
- ハンニバル: 敵の領土での回復 +10（奇襲は段階 2）
- ペリクレス: 黄金時代の延長、黄金時代の文化 +25%
- ブレヌス: 国庫から奪う 5%（戦利品は段階 2）
- ブーディカ: 厭戦感情 -100%（戦闘力は段階 2）
- ユスティニアヌス1世: 僧院で宣教師、大聖堂の生産 +100%
- ワシントン: ミニットマンの人口 5 → 3、渡河の昇進（宗主国への戦闘力は段階 3）

#### 段階 2: 小さな DLL のタグ（`master`）

計算の 1 か所に入るもの。近いものをまとめて作る。

2026-11-28: 戦闘力の 4 件を実装し、ゲームで確認した（master `2dd37b9`）。戦闘の結果と移動の 5 件（戦利品・略奪の経験値・川の攻撃・運河・道）も実装し、確認した（master `f055185`）。都市と宗教の 5 件（インドの 3 つ・宣教師・ザラ・ヤコブ・スレイマン）も実装し、確認した（master `83a39a8`。未使用のフック `PyOnOtherReligionFounded` も作った）。生産・世界遺産・企業の分（エチオピア・クメール・ヴィクトリア・ルイ14世・企業の `PrereqOrTraits`）も実装し、確認した（master `da2e41e`。クメールの森のジャングル化 `FeatureEffects/Conversions` も足した）。ハトシェプストは既存のタグで書いた。これで段階 2 は終わり。厭戦感情と軍事力は志向のタグではなく昇進のタグにし、志向が `bFreePromotionAllUnitCombats`（全戦闘ユニット）で配る形にした。

- 戦闘力（`CvUnit::maxCombatStr` の周り）
  - 攻撃する側のいる地形・地形の特徴による攻撃ボーナス（昇進。ハンニバル）
  - 厭戦感情の値に比例した戦闘力（志向。ブーディカ）
  - 軍事力が自分より高い文明への戦闘力（志向。フリードリッヒ）
  - 資源 1 つにつき戦闘力、上限あり（昇進。モンゴル）
- 戦闘の結果
  - 倒したユニットの戦闘力に比例した金（昇進。ブレヌス）
  - 他国の領土での略奪で経験値（昇進。ラグナル）
  - 川の陸のタイルにいる船が陸のユニットを攻撃・捕獲できる（昇進 `Movement/bRiverAttack`。ヴァイキング。2026-11-28 に段階 1 の確認で判明し、まとまり B で実装）
- 都市の宗教の数（インド）: 宗教 1 つにつき商業 %、作ったユニットの経験値、偉人率。僧院なしで宣教師
- 都市圏の地形・地形の特徴の数による建物の生産 %（指定した建物クラスか分類。エチオピアの宗教建築、クメールの世界遺産。数は Python にも公開）
- 世界遺産の完成時（`CvCity::popOrder`）: 偉人ポイント × N ターン（ヴィクトリア）、ハンマーの ○% を文化に（ルイ14世）
- 他国との交易路 +%（ハトシェプスト）
- 他国の文化による不満なし（スレイマン）
- 領土になった地形に道路（ワイナ・カパック）
- `bInlandCanals` を文化圏の外の要塞にも（メフメド2世）
- ほかの文明が宗教を創始すると首都に広まる（ザラ・ヤコブ）
- 企業の `PrereqOrTraits`（オランダ）

#### 段階 3: 状態を保存する仕組み（`master`。セーブデータが変わる）

2026-11-28: 3 つとも実装し、ゲームで確認した（master `6dbc2cc` 宣戦した側の記録・`bDefensiveWar`・`iDenounceAttitudeChange`、`8aecc0a` かつての宗主国・`ConditionalCombat/iFormerMaster`、`27a52f9` `FoundingVassal` の `CivilizationTypes`・`TraitGain/RandomBasic` の `iTurns` 0）。チャーチル・ガンディー・ワシントンを civ-design で書き換えた。神聖ローマの諸侯の文明は段階 4 で作る（そのとき `TRAIT_IMPERIAL_ESTATES` の `HandicapType` を外し、`CivilizationTypes` に諸侯を並べ、諸侯の指導者に `TraitGain/RandomBasic`（`iTurns` 0・`iCount` 1）の志向を持たせる）。

- 戦争を宣言した側の記録と、`ConditionalFreeTraits` の条件「自分に宣戦した相手と交戦中」（チャーチル）。ガンディーの非難にも使う
- チームごとのかつての宗主国の記録と、現在・かつての宗主国への戦闘力（ワシントン）
- `FoundingVassal` の拡張: AI 補正を省略可能に（省略時はゲームのほかの AI と同じ）、候補の文明からランダムに選ぶ、その指導者に基本志向を 1 つランダムに与える（神聖ローマ。AI 補正の省略はアメリカの宗主国でも使う）

#### 段階 4: 大きな仕組み

1 つずつ設計を詰めてから作る。

2026-11-28: アステカを作った（master `7cbe66d` 昇進の `bForcedLabor`・ユニットの `iGreatWorkOccupationTurns`。civ-design で人身供犠とマセワリ）。
2026-11-28: アメリカを作った（master `b304722` 志向の `FoundingOverlord`・`iTributeDemandTurns`。civ-design で独立宣言と宗主国の「本国」）。
2026-11-28: エジプトを作った（master `e33e8fb` 作業の `RiverEdge`・`RiverFeature`・`iMaxPlotRiverEdges`。都市を堀で囲めないよう、どのタイルも川の辺は 3 本まで。civ-design でナイルの賜物に運河の作業 4 つ）。
2026-11-29: モンゴルを作った（master `e68963f` 資源の `Wander`。civ-design で名馬 `BONUS_FAMOUS_HORSE` と騎馬の民の `Reveal/Bonuses`）。
2026-11-29: オランダを作った（master で企業の前提資源 6 つ、都市画面と技術ツリーで出ない企業を隠す `isCorporationInGame`・`isCorporationTraitAllowed`。civ-design で東インド会社 `CORPORATION_VOC`）。
2026-11-29: 神聖ローマを作った（master `efcef8f` 予約された指導者を「どの指導者でも全文明を指導できる」から外す。civ-design でシャルルマーニュのシナリオの諸侯 6 文明と封臣 `TRAIT_IMPERIAL_PRINCE`）。これで段階 4 は終わり。

- アステカ: 労働者の小さな偉人化と強制労働
- アメリカ: 宗主国のダミー文明と独立戦争の黄金期
- エジプト: 運河の掘削（川を作る作業）
- モンゴル: 名馬（移動する固有の資源）
- オランダ: 東インド会社（海上の重役、沿岸だけの本社、GameFont のアイコン）
- 神聖ローマ: シャルルマーニュのシナリオの諸侯の文明（段階 3 の `FoundingVassal` の拡張を使う）

#### そのあと

- 昇進の XML で、使わない項目（値 0 や NONE）も書かないといけないのを、省略できるようにする（Schema の `minOccurs="0"` と読み込みの既定値。2026-11-28 にユーザーの要望）→ 2026-11-29 に完了（master `02f091b`。省略できないのは `Type`・`Description` だけ。Mod で足した昇進から 0・NONE・空のタグを消した。BtS の元の昇進はそのまま）
- 既存の志向の戦闘のタグ（`iRevengeCombatPercent`・`AttitudeCombatPercents`・`iCombatPercent`・`iDefenseCombatPercent` など）を、昇進のタグにして志向が `FreePromotionSets` で配る形に移す（2026-11-28 に方針を決定。兵科・領域で絞れ、ほかの Info からも配れる）。兵科を並べて全戦闘ユニットに配っている志向（ブレヌス・ハンニバルなど）も `bFreePromotionAllUnitCombats` に書き換える → 2026-11-29 に完了（master で `ConditionalCombat/iRevenge`・`iDefense`・`AttitudeCombatPercents`・`iAnarchy`・`iGoldenAge`、志向の 4 つのタグは削除。civ-design で条件付きの志向 `TRAIT_REVOLUTIONARY_FERVOR`・`TRAIT_GOLDEN_EMPIRE_AGE` を削除し、昇進 `PROMOTION_REVOLUTIONARY_FERVOR`・`PROMOTION_COALITION` を追加。兵科を並べた 14 の組は、航空以外の 9 兵科を陸・海、陸の 7・8 兵科を陸の領域にした。ヘリが入るようになった組がある）
- 運河の作業の進み具合を、同じ辺を掟んだ 2 つのタイルで合算するか検討する（今はタイルごとに別々。南・東の辺の作業を隣のタイルの北・西の辺の作業に読み替えて保存する。2026-11-29 にユーザーが合算に決定。AI の労働者に掘らせるのと一緒に作る）→ 2026-11-29 に完了
- AI への対応。判断コードが要るもの: アステカの生贄と強制労働、アメリカの独立、インドのほかの宗教の宣教師、オランダの海上の重役
  - 2026-11-29 に調べた今の AI: 運河は掘らない（`CvCityAI::AI_bestPlotBuild` は施設・道・地形の特徴の除去だけを見る）。強制労働は判断なしで効く。生贄（加速・傑作・交易）は労働者の AI から呼ばれない。アメリカは属国の AI が戦争を計画せず、要求に必ず応じる（BtS の規則で、宗主国より強くなると解消することはある）。オランダの重役は `UNITAI_MISSIONARY` のまま動く可能性がある（自分と相互通行の相手の沿岸都市だけ。ゲームで確かめる）。スターリンは不満・要人の殺害と誘拐・体制転覆・国教転覆の任務を AI が評価しない（毒と諜報の生産は使う）。エリザベスの私掠免状の呪文は AI に使わせない（輸送船や護衛の船に付けると動きが崩れるため。2026-11-29 にユーザーが了承）
  - 2026-11-29 に済ませたもの（master `4085581`、ゲームで確認）: エカテリーナの偉人の購入、パカルの都市の密集、クメールのジャングルを伐採しない、中国の思想家の生産と別々の都市への定住、マヤ暦の候補から前提の志向のあるユニットを外す。インドの宣教師（宗教の数で効くタグの価値を足した）と張儀の連衡（`bAllowAI`。負けていない戦争では使わない）は書いたが、ゲームでは確かめていない
  - 2026-11-29 に済ませたもの 2（master `4967be2`、ゲームで確認）: インドの宣教師（宗教の数で効くタグの価値を 3 倍にし、宣教の成功率で増減）、スターリンのスパイ（不満・要人の殺害と誘拐・体制転覆・国教転覆を評価する。要人の任務は費用が高いので、価値が上ならポイントが貯まるまで都市で待つ）
  - 2026-11-29 に済ませたもの 3（ゲームで確認）: アステカの生贄（労働者が大陸の必要数より多く、単独でいるとき、世界遺産の加速・ユニットのコストの半分以上の交易任務・文化の圧力のある都市の傑作の順に使う）、アメリカの独立（宣戦できるようになったあと、戦力が宗主国以上で全面戦争の準備を始め、10 ターン後に宣戦。3/4 を下回ると中止。資源の要求にはこれまでどおり応じる）
  - 2026-11-29 に済ませたもの 4（ゲームで確認）: エジプトの運河（労働者が都市の改善のあとに掘る。氾濫原・真水の農場・都市の真水で評価し、湖からは 1 手先の辺の価値で伸ばす）と、進み具合の辺ごとの合算。企業担当相の画面で出ない企業を外し、8 つでも収まるようにした
  - 2026-11-29 に済ませたもの 5（ゲームで確認）: オランダの海上の重役は BtS の重役の AI のままで創設・沿岸の都市への布教をする（コードの変更なし）
  - 2026-11-29 に済ませたもの 6: ヴァイキングの川の遡行とメフメト2世の要塞の運河は、`AI_plotValid` で川・内陸の要塞を船の行き先の候補にしただけ（陸に上がる船は少し確認）。立地に左右され活躍が限られるので、川を使う計画や要塞の列で運河を作る AI は見送り（ユーザーの判断）
  - 残りの順番（2026-11-29 に決定）: アステカの生贄・アメリカの独立（済み）→ エジプトの運河（済み）→ オランダ（済み）
  - 追加（2026-11-29 にユーザーの要望、できるか調べるところから）: ヴァイキングの川の遡行（`Movement/bRiverNavigation`・`bRiverAttack`）とメフメト2世の要塞の運河（`bInlandCanals`）を AI が使えるか。どちらも `CvUnit::canMoveInto` に入っているので経路探索には効く見込みだが、海上ユニットの AI が目的地を選ぶ `CvUnitAI::AI_plotValid` は水のタイルか水に面した味方の都市しか認めないので、川の上や内陸の要塞を目的地にしない見込み。まずゲームで確かめる
- ゲームバランス（2026-11-30 に方針を決定: リリース前は壊れているものと強すぎるものだけ直し、細かい数値はリリース後に XML の値だけで直す。弱い志向は後で強化する）
  - 2026-11-30 に済ませたもの（ゲームで確認）: ロシアの都市圏の半径 +1 を文化レベル「洗練」以上の都市だけに、チンギスの蛮族の激化の強制をコメントアウト（リリース後にプレイヤーに見つけてもらう）、メフメト2世の志向を「コンスタンティノープル攻城戦」に改名し攻城ユニットに都市攻撃Ⅰ、シュメールに川の開始位置の補正。キュロスの征服の黄金時代はそのまま
  - 文明・指導者の固有の志向の名前から「志向」を外し（基本の 11 志向とその旧版は「志向」のまま）、略称を 3 文字までで振り直した
  - 自動プレイで様子を見るもの: 神聖ローマの属国、モンゴルの蛮族との平和、インカ、ポルトガルの部族集落の選択
- 英語版（`CYBERFRONT` なしの DLL、英語版をもとにした Python）、配布の準備（検証用データを外す）

### 文明ごとの決定

#### アステカ

文明（労働者の生贄）。チナンパは外す。

- 労働者を小さな偉人として使う: 大技術者の生産の加速、大芸術家の傑作（文化）、大商人の交易任務（金）
- BtS の偉人の式をそのまま使い、基礎値は控えめにする（`iBaseHurry` + `iHurryMultiplier` × 人口、`iGreatWorkCulture`、`iBaseTrade` + `iTradeMultiplier` × 交易の利益。どれもゲームの速度で調整）
- どれも都市の中でだけ使える。得るものは労働者のコスト（ハンマー 60、食料で作れる）の半分くらいにして、作って生贄にするループにならないようにする。特別な捕虜ユニットは作らない
- 金（奴隷売買）: 大商人と同じく外国の都市だけ。労働者は `bRivalTerritory` 0 なので相互通行が要る（新しいコードは不要）
- 文化: BtS の傑作は反乱の期間を 0 にするが、労働者の分は 1 ターン短くするだけ（新しいコード）
- 強制労働（常に有効）: 地形改善（森の伐採も）がすぐに終わり、本来かかったターン数だけ労働者が動けなくなる（BtS の移動できないタイマー）。スタックなら、できればターン数を均等に割る（同じグループの労働者）。都市には施設を作れないので、生贄とぶつからない
- 作り方（2026-11-28 に決定）: アステカの固有の労働者（`UNITCLASS_WORKER` の置き換え）に偉人の値を XML で持たせる。奴隷化と捕獲は文明のそのクラスのユニットを作るので、モンテスマの花の戦争（25% で労働者）ともかみ合う。新しいタグは 1 ターンの短縮と強制労働だけになる
- AI: 偉人の任務は偉人の UnitAI でしか使わないので、AI の段階で判断コードが要る
- 実装（2026-11-28）: 固有ユニット「マセワリ」`UNIT_AZTEC_MACEHUALLI`（`UNITCLASS_WORKER` の置き換え。加速 20 + 1×人口、交易任務 20 + 5×交易の利益、傑作 文化 30、`iGreatWorkOccupationTurns` 1）。文明の志向は人身供犠 `TRAIT_HUMAN_SACRIFICE`（チナンパの置き換え）で、`FreePromotionSets` で労働者に昇進「強制労働」`PROMOTION_FORCED_LABOR`（`bForcedLabor`）を配る
- 強制労働はすべての作業（道・伐採も）が対象。完成が早いだけで、労働者が再び動けるのは強制労働なしと同じターン（前借り）

#### アメリカ

文明（植民地からの独立）。ホームステッド法は外す。

- 最初の都市を建てると、遠く（いちばん遠い開始位置。できれば別の大陸）に固有のダミー文明が現れ、アメリカはその属国になる。ダミー文明はイギリスではなく、選べず、ランダムの AI にもならない
- 取引の属国（`TRADE_VASSAL`）にして、解消のボタンが出るようにする（外交顧問の取引の一覧。属国は `PEACE_TREATY_LENGTH` のあと解消でき、宗主国はできない）。人間が属国になるには志向の `bHumanCanBeVassal`。属国なしのオプションのときや、空きの枠がないときは何もしない
- BtS がすでにすること: 宗主国は技術をくれる。AI の宗主国は属国が取引できる資源を要求し（`CvPlayerAI::AI_doDiplo`）、人間の属国が断ると宗主国に宣戦する。足すのは、要求の間隔を空ける待ち時間（アメリカの志向のタグ）だけで、基本のルールは変えない
- どの形で属国を抜けても（解消でも拒否でも）宗主国と戦争になる。属国が解消したら宗主国が宣戦する
- 黄金期は独立戦争に勝ったときだけ: 有利な条件で講和 = 通常の期間、宗主国の都市を占領 = 2 倍、講和なしで宗主国を滅ぼす = 3 倍。「有利な条件」の判定は実装のときに決める
- 宗主国の AI 補正は XML で指定でき、なければほかの AI と同じ
- 実装（2026-11-28）: 文明の志向は独立宣言 `TRAIT_DECLARATION_OF_INDEPENDENCE`（ホームステッド法の置き換え）。`FoundingOverlord` で宗主国は「本国」`CIVILIZATION_MOTHER_COUNTRY` の「国王」`LEADER_KING`、`HandicapType` は省略（ほかの AI と同じ）、黄金期は既定の 100・200・300%、`iTributeDemandTurns` 10
- 決まったこと（2026-11-28）: 「有利な条件」は戦果（`AI_getWarSuccess`）で比べる。2 倍は奪った都市を講和の時点で持っていること。判定は最初の独立戦争の 1 回きり。要求の待ち時間は属国の側の志向のタグ。属国になって 10 ターン後からは、属国のまま宗主国に宣戦もできる（外交の会話・領土に入るときの確認。ユーザーの要望で動線を増やした）
- 宗主国の場所: 陸のタイルが 20 以上ある別の大陸を優先し、いちばん遠い候補の半分以上離れたタイルのうち開始位置の価値が最も高いところ（最初の案は極地の小島を選んだ）
- 宗主国は、イギリスと直接は書かないがイギリスを連想させる形（ユーザーの指定）: 旗・ユニットの見た目・固有ユニット（レッドコート）・固有建物・都市名はイギリスのもの、文明の志向はなし。国王の立ち絵は、ジョージ 3 世に似せた AI 生成の画像をユーザーが用意する予定（それまではヴィクトリアの絵）

ワシントン:

- ミニットマンの人口の条件 5 → 3
- 現在とかつての宗主国への戦闘力ボーナス（かつての宗主国はチームごとに保存する汎用の仕組み）
- 渡河の攻撃: BtS の昇進の `bRiver` だけを持つ昇進を配る（`RIVER_ATTACK_MODIFIER` -25% を打ち消す。新しいコードなし）

AI: AI のアメリカはいつも要求に応じ、戦争なしで属国を抜けるので、強くなったら拒否して戦争を始めるルールが要る。

#### アメリカ先住民

（2026-12-24 にスー族とイロコイに分けた。下の「スー族とイロコイ」）

- 文明の森の民: そのまま
- シッティング・ブル: 森を育むはそのまま。`FreePromotionSets`（`bFreePromotionNoUnitCombat` と `FreePromotionDomains` の `DOMAIN_LAND`）で、非戦闘ユニット（労働者・開拓者・宣教師・重役・偉人・スパイ）に `PROMOTION_WOODSMAN2` を配る

#### イギリス

- 文明の日の沈まぬ帝国: 海外 +15% と艦船の移動力 +1 はそのまま。艦船の生産 +25%（`UnitCombatProductionModifiers` の `UNITCOMBAT_NAVAL`）と、海洋ユニットに無償の戦闘術Ⅰ（`FreePromotionSets`）を足す
- エリザベス: 私掠免状を「`bHiddenNationality` を持つ昇進」にし、外洋に出られる全艦船が呪文で付け外しする
  - 切り替えると移動力をすべて使う（呪文の `PyResult` で `finishMoves`）
  - 「外洋に出られる」の条件: 外洋の艦船のクラスに `FreePromotionSets` で目印の昇進を配り、呪文の `PromotionPrereq` にする
  - 国籍を隠した船の輸送や、港への出入りは実装のときに確かめる
- チャーチル: 名前を「ネバーサレンダー」に変える
  - 自分に宣戦した相手と交戦中なら、生産 +15%。宣戦した側の記録が要る（防衛協定と属国は宣戦して参戦するので注意）
  - 航空ユニットには BtS の既存の昇進（迎撃Ⅰなど）を `FreePromotionSets` で配る
  - いつも配る（`FreePromotionSets`。2026-11-28 にユーザーが決定）。昇進は迎撃Ⅰ（Claude の選択）
- ヴィクトリア: 万国博覧会（世界遺産 1 つにつき研究 +1）に足す
  - 世界遺産を建てると、その都市にその遺産の偉人ポイント × N ターン分を与える（XML で N = 10。ストーンヘンジは大預言者 2 → 20）
  - 都市の偉人の進み具合と、ユニットの種類ごとの進み具合の両方に足す
  - BtS の世界遺産はすべて偉人ポイントを持つ（2。聖地と企業の本社は 1）
  - 既定: 補正なしの値、ゲームの速度の偉人の % で調整、征服で得た遺産は数えない
  - 未決定: 聖地と本社を数えるか

#### インド

3 つとも都市の宗教の数で効く。数値は目安。

- 文明の多宗教の受容: 宗教 1 つにつき幸福 +1・文化 +1 はそのまま。足す:
  - 宗教 1 つにつき研究 +5% くらい（商業の %。新しいタグ）
  - 僧院なしで宣教師を作れる（都市にあるどの宗教でも）
- アショーカ: ダルマの勅令を「都市の宗教 1 つにつき、その都市で作ったユニットに経験値 +1」に替える（新しいタグ）
- ガンディー:
  - 防衛 +10%（チャーチルと被る）を外す
  - 都市の宗教 1 つにつき偉人率 +10%（新しいタグ）
  - 敵の厭戦感情 +100%（今は 50）
  - 非難: ガンディーに宣戦した文明への、ほかの文明の態度が下がる（チャーチルの宣戦の記録を使う）
- AI: AI のインドがほかの宗教の宣教師を使うようにする

#### エジプト

- 文明のナイルの賜物: 今の効果はそのまま。労働者が運河を掘る
  - `BuildInfo` の作業にする（施設ではないので農地と両立する）。自国の文化圏だけ
  - 新しい川の辺は、端（角）が既存の川の辺か湖に接していること。源流を伸ばす、支流、湖から、をまとめて扱う。海岸からは掘れない
  - 辺の両側のタイルが自国の領土であること
  - 方向は 4 つの作業（労働者のタイルの北・東・南・西の辺）で選び、できるものだけ出す。流れは合流する川・湖に向かう
  - 新しい辺に接する、自国の文化圏の平地の砂漠は氾濫原になる
  - 技術は工学、作業時間は要塞くらい（`BUILD_FORT` の `iTime` 1000）。川は強いので厳しめにする
  - `CvPlot::setNOfRiver` / `setWOfRiver` とエンジンの `RebuildRiverPlotTile` で作れる見込み（BtS のワールドビルダーはゲーム中に川を描ける）
- ハトシェプスト: 遠い交易路 +50%（`Regions/iDistantTradeRouteModifier`）を、他国との交易路 +50% に替える（新しい志向のタグ。建物の `iForeignTradeRouteModifier` と同じ名前）。古いタグは残す
- ラムセス2世: 改名だけ（永遠の記念碑 → 我が名はオジマンディアス）

#### エチオピア

指導者は 1 人なので、文明と指導者はいつも組になる。

- 文明の高地の王国: 都市のタイルの丘陵はそのまま。岩窟教会を足す: 都市圏の丘陵 1 つにつき宗教建築の生産 +10%（都市のタイルは数えない）
  - 「丘陵の都市でボーナス」は、すべての都市が丘陵になるので不採用。丘陵の食料 +1 はインカが使っている
  - タグは汎用にする: 「都市圏の地形・地形の特徴 1 つにつき、指定した建物クラスか分類（宗教建築など）の生産 +%」。生産の計算は頻繁に呼ばれ、BtS の `getBuildingCostMod` の Python のコールバックは全体に効いて既定で無効なので、DLL にする（生産の内訳にも出る）。数は Python にも公開する
- ザラ・ヤコブ: 「ほかの文明が宗教を創始すると、エチオピアの首都にその宗教が広まる」を足す。さかのぼらない。`PyOnReligionFounded` は創始した側にしか呼ばれないので、DLL のタグか、ほかの文明の創始で呼ぶフックが要る

#### オランダ

- 文明の東インド会社: 固有の企業「東インド会社」をオランダだけが設立できる（企業の `PrereqOrTraits`。新しいタグ）
  - 設立は大商人、技術は経済学（最初に得た文明に大商人）
  - 暦の資源（バナナ・染料・香・絹・香辛料・砂糖）をすべて消費し、資源 1 つにつき金 +1・文化 +1。砂糖はスタンダード・エタノールと競合する
  - 維持費で破産しないようにする（都市ごとの維持費を金より小さく）
  - 重役は海上ユニットなので、沿岸の都市にしか広まらない。本社の建物は `bWater`（沿岸だけ）
  - アイコン: GameFont.tga に 2 つ（企業と本社）足す。8 つ目の企業を足しても、ほかのフォントの記号はずれない（`CvGameTextMgr` が行を詰めて割り当てる）。絵はユーザーが描くか、フリーのものを探す
  - 今の 3 つの効果（重役の成功率 +50%、ライバルの領土に入れる昇進、設立で重役 3 体）はそのまま
- 実装（2026-11-29）: `CORPORATION_VOC`（`iMaintenance` 30・本社に金 +2（`HeadquarterCommerce`）、本社 `BUILDING_CORPORATION_VOC`（経済学、`bWater`、大商人とワンガラ商人が建てる）、重役「東インド会社の船」`UNIT_EXECUTIVE_VOC`（`DOMAIN_SEA`、移動力 4、ガレオン船の見た目、東インド会社の昇進を `FreePromotionSets` で得る）。アイコンは仮にシド寿司の絵を `Assets\res\Fonts\` の GameFont に複製した。維持費が金を上回ることがある（地図・人口・難易度で増える）のは妥協した（ユーザーの判断）
- AI: 海上の重役は BtS の重役の AI のままで動く（2026-11-29 にゲームで確認）

#### ドイツ

- 文明: 産業化を、資源による生産に替える。鉄 +5%、石炭 +10%、石油 +10%（それぞれ `ConditionalFreeTraits` の既存の条件 `PrereqBonus` で、`YieldModifiers` を持つ子の志向を与える。XML だけ）
- ビスマルク: そのまま（外交は 2026-12-24 に足した。下の「ビスマルクの外交」）
- フリードリッヒ: 新しい志向「ブランデンブルクの奇跡」（七年戦争）: 軍事力が自分より高い文明との戦闘力 +20%（BtS の軍事力の値。ナポレオンは態度なので被らない）。今の軍隊を持つ国家（`UpgradeAnywhereUnitCombats`）は外して残す（ほかの指導者に回すかもしれない）

#### フランス

- 文明の革命: そのまま（無政府期間の戦闘力 +25% は仮。バランスの段階で見る）
- ナポレオン、ド・ゴール: そのまま
- ルイ14世: 遺産 1 つにつき文化 +3 はそのまま。世界遺産が完成した瞬間、そのハンマーの N% をその都市の文化に足す
  - 都市の生産コストを使うので、文化レベルの閾値と同じくゲームの速度に合う
  - 征服した遺産は数えない。聖地・本社はコスト 0
  - ヴィクトリアと同じきっかけで、効果は別

#### モンゴル

- 文明の騎馬の民: 牧草地の食料 +1、騎乗ユニットの経験値 +2、馬のバイアスはそのまま。移動する固有の資源「名馬」を足す
  - 既存の `BonusInfo/PrereqOrTraits`（モンゴルだけが見えて使える。モンゴルがゲームにいるときだけ置かれる）。数は BtS の配置の設定で、地図の大きさに比例する（`iTilesPer` 50（250・100 では少なかったので 2026-11-29 に増やした。Pangaea の標準は 64 × 40 で 100 のとき 2 頭）・`iConstAppearance` 100・`iRandApp1` 50。地図は文明より先に作られるので `iPlayer` は効かない。ユーザーが 2026-11-29 に地図の大きさに合わせる案を選んだ）。分類は `BONUSCLASS_GENERAL`、`iUnique` 3、`bNoRiverSide` 0（馬の複製のままだと、分類 RUSH の 4 タイル以内に馬・鉄などがあると置けず、配置の最後なので標準の地図でも 1 頭しか置けなかった）。使い切りで置き直さない。モンゴルがいないゲームでは開始時に取り除く（`removeUnusedTraitBonuses`）
  - 新しい汎用の `BonusInfo` のタグ（DLL。同期した乱数）: N ターンごとに、同じ地域の M タイル以内のランダムな置ける場所（`CvPlot::canHaveBonus`、その資源の地形。雪原には行かない）へ移る。使えるプレイヤーの領土に入ったときに変わる資源（馬）。陸か海かのフラグは同じ地域の判定で足りるので作らなかった。実装は `Wander`（`iTurns` 5・`iRange` 3・`SettleBonus`）
  - 止まるのはモンゴルの文化圏の中だけ（モンゴルの国境が広がって覆ったときも）。ほかの文化圏は通り抜ける
  - モンゴルのユニットが同じタイルで手番を終えても止まる（`bStopUnit`。文化圏の外でも馬になる）
  - `TechReveal` は畜産のまま、騎馬の民の `Reveal/Bonuses` で馬と名馬を畜産なしで見せる
- 戦闘: 新しい昇進のタグ「資源 1 つにつき戦闘力 +X%（上限あり）」を、`FreePromotionSets` で騎乗ユニットに配る。輸入した馬も数える（交易画面の数、`getNumAvailableBonuses`）
- 指導者: そのまま

#### ロシア

- 文明の広大な大地: 文化圏 +1（`iCultureRangeChange`）を外し、次にする
  - クメールのアンコールの効果（都市圏の半径 +1 で 3 に。`iCityRadiusChange` と `CityRadiusCultureLevel`）。文化レベル「洗練」の条件は残す前提（ユーザーは未確認）
  - ツンドラ・雪原の食料 +1（`TerrainYieldChanges`）
- エカチェリーナ2世、スターリン、ピョートル: そのまま

#### ヴァイキング

- 文明のロングシップ: 川を進める艦船に、キャラベル船・ガレオン船・私掠船を足す（固有ユニットもクラスで含む）。フリゲート・戦列艦は入れない
  - 私掠船で川沿いの労働者を襲うのがユーザーの狙い。川の陸のタイルにいる船が陸のユニットを攻撃・捕獲できるか、国籍を隠した船との関係は実装のときに確かめる
- 文明のロングシップに足した（2026-12-13）: 艦船が沈むと積み荷が漂着する昇進「難破の心得」。輸送艦・空母を含む全部の艦船に配る。仕様は `docs/v2-ideas.md` の「沈んだ船の乗員が漂着する」
- ラグナル: 新しい昇進のタグ: 他国の領土で略奪すると経験値 +3（戦争の行為としての略奪。BtS は自分の施設も略奪できるので、自国の領土では何も得ない）

#### 神聖ローマ

- 文明の帝国諸侯: `FoundingVassal` で参加するのを、ドイツ・フリードリッヒから、毎回ランダムな諸侯の文明に替える
  - 諸侯は公式シナリオ「Charlemagne」から。絵は BtS 本体の Assets にある（`Art/Leaderheads/Charlemagne_Scenario/*.dds` の 2D の静止画、`Art/Interface/Buttons/Charlemagne_Atlas.dds`）。英語版でも確実に表示させるため、使う 13 ファイル（指導者の絵 6・アトラス・旗 6）を同じパスで Mod の `Assets/Art` にコピーした（2026-12-03）。readme にクレジットを書く
  - 候補: アウストラシア（シナリオの指導者がシャルルマーニュ本人）以外の公国すべて（ネウストリア・キルペリク1世、アキテーヌ・ワイファリウス、ブルグント・グンドバド、ランゴバルド・アルボイン、ザクセン、バイエルン）
  - 諸侯の文明: 選べず、ランダムの AI にもならない。文明の志向なし。指導者は毎回、BtS の基本志向から 1 つだけランダムに得る
  - AI 補正は省略可能にする（省略時はほかの AI と同じ）
- シャルルマーニュ: 実装済み
- 実装（2026-11-29、XML だけ）: ネウストリア王国（キルペリク1世）・アキテーヌ公国（ワイファリウス）・ブルグント王国（グンドバド）・ランゴバルド王国（アルボイン）・ザクセン公国（ヴィドゥキント）・バイエルン公国（タシロ3世）。ザクセンとバイエルンの指導者はシナリオでは名前がないので、史実の人物にした（ユーザーの選択）
  - 2026-12-03: アキテーヌの指導者を、時代が違うアリエノール（12 世紀）から、ピピン3世と戦ったアキテーヌ公ワイファリウス（在位 745〜768）に替えた（`LEADER_WAIFAR`）。絵はシナリオで未使用のアングロ・サクソンの王（`Anglo_Saxon.dds`、アトラスの 1, 4）
  - 文明はシナリオの定義を元に、自分のキー・`bPlayable`・`bAIPlayable` 0・初期ユニットは開拓者 1 だけ（シナリオは開拓者 3・弓兵 3）・文明の志向なし。初期の技術・色・都市の見た目はシナリオのまま
  - 都市名はカタカナ（ユーザーの選択。キーは `TXT_KEY_CITY_NAME_HRE_*`）。シナリオの綴りの誤りは直した（Tolouse → Toulouse、Angsburg → Augsburg）。バイエルンにないヴィッテンはランツフートに替えた
  - 指導者はシナリオの AI の性格を元に、志向を封臣 `TRAIT_IMPERIAL_PRINCE` だけにした（`TraitGain/RandomBasic` の `iTurns` 0・`iCount` 1）
  - 絵: `CIV4ArtDefines_Civilization.xml`・`CIV4ArtDefines_Leaderhead.xml` を Mod に入れ、シナリオの行（BtS 本体の `Charlemagne_Scenario/*.dds`・`Charlemagne_Atlas.dds`・`FlagDECAL_*.dds` を指す）を複製した
  - テキストはシナリオ（`Mods\Charlemagne` 側、英語だけ）を使わず、`CIV4GameText_TraitWorkshop_Civs.xml` に書いた
  - AI 補正は開拓者のまま（ユーザーの選択）→ 2026-12-24 に貴族に替えた
- 諸侯を属国にする（2026-12-24、ユーザーの指示: チームではなく属国としてプレイする。難易度も開拓者ではなく貴族に）
  - master の `FoundingVassal` に `bVassalState` を足した。BtS の植民地の独立と同じ規則の、自発的な属国になる
  - チームでなくなるので、研究コスト 1.5 倍（`bTechCostMember`）は外した。技術・研究・地図も共有しない。諸侯は自分の初期技術から始まる
  - 代わりに属国の利点がある: 自分の都市の幸福 +1、資源の要求、戦争への参加、都市の視界。支配による勝利の面積と人口にも、諸侯の半分が入る
  - 元のシナリオの諸侯は、態度が「満足」以下だと属国をやめる性格（ヴィドゥキントは「親密」でもやめる）なので、そのままだと、AI が皇帝のときは 20 ターンほどで全員離れる（2026-12-25 に確認: 人間が皇帝なら、態度が悪くても自分からは離れず、資源の要求を断って戦争になることがあるだけ。`docs/tags/trait-diplomacy.md`）。6 人とも「激怒」のときだけ離れるようにした（Claude の案、ユーザーの確認待ち）
  - ゲームオプション「属国なし」では、諸侯は参加しない（アメリカの独立宣言と同じ）

#### オスマン

- 文明のデヴシルメ: 征服した都市にある、オスマンの国教以外の宗教 1 つにつき、徴兵できるユニットを 1 体追加（今の 1 体に足す）。国教がないときはすべての宗教を数える（Claude の既定）。Python のフックだけ
- スレイマン: 大建築家スィナンを「立法者（カーヌーニー）」に改名し、次の 3 つにする。国教以外の宗教で得をする案は、インドと被るので不採用
  1. 自国の都市が文化で反乱・寝返りを起こさない（既存の `CultureFlip` の `bNoRevoltAndNoFlip`）
  2. 他国の文化による不満がない（新しいタグ。BtS の `CvCity::getCulturePercentAnger` は、ほかの生きているチームすべての文化を数え、戦争中の相手の分を `AT_WAR_CULTURE_ANGER_MODIFIER` で増やす）
  3. 大技術者の偉人ポイント +100% は残す
  - 占領した都市の反乱期間 -50% は、基本志向の帝国主義志向にあるので使わない
- メフメド2世: 艦隊の山越え（`bInlandCanals`）を文化圏の外でも効くようにする
  - 今は BtS どおり、要塞が都市として扱われるのは自国（と属国）の領土か、どこの領土でもない場所だけ（`CvPlot::isCity`・`isFriendlyCity`）
  - 他国の領土の要塞にも、船がそのタイルに入れるとき（相互通行、または戦争中）は入れるようにする
  - 敵のユニットのいる要塞と、敵の領土の要塞に入った船への攻撃は、実装のときに確かめる

#### アラブ

- 文明の最後の預言者: 実装済み
- サラディン: 共存に「都市を占領しても人口が減らない」を足す（`Conquest/bNoPopulationLoss`。今は検証用の志向だけが使っている）

#### インカ

- 文明のアンデスの民: そのまま
- ワイナ・カパック: カパック・ニャンの今の効果（丘陵と山岳が交易網をつなぐ、自国の領土の山岳に入れる）に足す
  1. 非戦闘ユニットに `PROMOTION_GUERILLA2`（シッティング・ブルと同じ配り方。効くのは丘陵の移動 2 倍だけ）
  2. 丘陵のタイルがインカの領土になったとき（都市の建設・文化圏の拡大・征服）、道路を敷く。技術は不要（インカは車輪なしでインカ道を作った）。略奪された道路は直さない（領土になったときの 1 回だけ）。新しい汎用の DLL のタグ（地形と道路の種類。`CvPlot::setOwner`。丘陵は `TerrainTrades` と同じく `TERRAIN_HILL` で書く）

#### カルタゴ

- 文明の傭兵: そのまま
- ハンニバル: アルプス越えの昇進に足す（山岳のダメージ 20% は、バランスの段階まで今のまま）
  1. 奇襲: 山岳のタイルから攻撃すると戦闘力 +50%（新しい汎用の昇進のタグ「攻撃する側のいる地形・地形の特徴ごとの攻撃ボーナス」。戦闘力の計算に入れ、AI の勝率にも入るようにする）
  2. 現地調達: 敵の領土での回復 +10（BtS の昇進の `iEnemyHealChange`）

#### ギリシャ

- 文明のアゴラ、アレクサンドロス: そのまま
- ペリクレス: 黄金時代の期間 +50% と、黄金時代の偉人ポイント +100% はそのまま。足す:
  1. 黄金時代のあいだに偉人が生まれると、黄金時代が 2 ターン延びる（ゲームの速度で調整）。大将軍は数えない。1 回の黄金時代で延びる合計は、その黄金時代の長さまで（最大 2 倍）。`PyOnGreatPersonBorn` と `PyOnGoldenAgeStart`（数え直し）で書く
  2. 黄金時代中、文化 +25%（`ConditionalFreeTraits` の `bGoldenAge`）
  - ペルシャは黄金時代を始めやすくし、ペリクレスは長く続ける

#### ケルト

- 文明のドルイドの森: そのまま
- ブレヌス: 敗者に災いあれの昇進の、固定の金 +5（`CombatSpoils/iGold`）を替える
  1. 戦利品: 倒したユニットの基本の戦闘力 × 2 の金（ゲームの速度で調整。新しい昇進のタグ。蛮族も対象）
  2. 身代金: 勝つたびに、負けた側の国庫の 5% を奪う（既存の `CombatSpoils/iGoldStealPercent`。今は検証用の昇進だけが使っている。上限の `CombatSpoils/iGoldStealMax` は固定値で時代についてこないので使わない）
- ブーディカ: 復讐の女王 +25%（`iRevengeCombatPercent`）はそのまま。足す:
  1. 厭戦感情による不満がない（既存の `iWarWearinessModifier` -100）
  2. その相手との厭戦感情の値に比例して、その相手への戦闘力 +%（上限 +50%）。値は `CvTeam::getWarWeariness`（不満が 0 でも数え続ける。戦争中は少しずつ減り、和平で 99% 減る）。新しい志向のタグで、`iRevengeCombatPercent` と同じく戦闘力の計算に入れる。式は実装のときに決める（例: 不満にするはずだった割合 → 戦闘力の %）。相手の `iEnemyWarWearinessModifier`（ガンディーの +100%）は入れない

#### ビザンチン

- 文明の位階: そのまま
- ユスティニアヌス1世: ハギア・ソフィアの今の効果（僧院が陳腐化しない、創始で宣教師 +2）に足す
  1. 僧院を生産（購入を含む）で建てると、その都市にその僧院の宗教の宣教師が 1 体出る（`PyOnBuildingBuilt` と `createMissionaries`。征服や無料の建物では出ない）。宣教師の上限（宗教ごとに 3 体）は無視する（創始の 2 体と同じ）
  2. 大聖堂の生産 +100%（既存の `SpecialBuildingProductionModifiers`。今は検証用の志向だけが使っている）。寺院は基本志向の宗教志向と被るので入れない。僧院は宣教師が出るので入れない

#### クメール

（2026-12-24 に文明の志向を「水利都市」に替え、「大寺院」も外した。下の「クメールの水利都市」）

- 文明の密林の民: そのまま
- スーリヤヴァルマン2世: アンコール（ロシアへ移す）の代わりに、新しい志向「密林の大寺院」（名前は仮）: 都市圏のジャングル 1 つにつき、世界遺産の生産 +3%（半径 2 で最大 +60%）
  - クメールの施設の下に残るジャングル（`FeatureEffects/Maintain`）も数える
  - エチオピアの汎用のタグに「世界遺産」の分類を足して使う
  - 案B（国教を変えても無政府状態にならず、旧国教の都市に新しい国教が広まる）は不採用

#### バチカン（2026-12-05 に決定。新しい文明）

- 指導者はインノケンティウス3世。基本志向は勤労・哲学（2026-12-10 に付けた）。指導者の志向「教皇権」（2026-12-06）: 破門（自分の態度が苛立ち以下の同じ国教の文明）、使徒宮殿で常に事務総長・追加の票 20%・決議の間隔 −50%、十字軍の決議を選べる
- 十字軍（2026-12-06）: 国教なしも異教徒、10 ターン、和平不可、昇進「十字軍」（戦闘力 +10%・回復 +10）、態度 −2、背いた国を 2 回分覚える、教皇は宣戦しない、終わってから 20 ターンは同じ相手を選べない
- 文明の志向「聖座」: 1つの都市でチャレンジ（AI も）、都市圏・文化圏 +2（半径 4）、同じ資源の幸福・衛生を 2 個まで重ねる、国家遺産の上限なし、最初の都市でキリスト教を創始
- 宗教選択の自由のオプションは強制しない（イスラム教を好きな宗教にする指導者が早く取り、アラブの最後の預言者が崩れるため）。キリスト教は神学の枠で創始するので、神学では宗教が創始されず、ほかの宗教は BtS どおり
- 初期技術に瞑想は入れない（初期技術は「最初に取った」扱いにならず、仏教の枠が誰にも創始されなくなる）
- 固有世界遺産バチカン: 使徒宮殿の置き換えで前提技術なし。勝利条件は変えない（都市 1 つでは文化勝利・制覇勝利は届かない）

#### フン（2026-12-08 に決定。新しい文明）

- コンセプト: 土地を食い尽くして移る民。文明はフン、指導者はアッティラ 1 人。移動と収奪は 2 つで 1 つの循環なので、両方とも文明の志向に置く
- 文明の志向「民族大移動」:
  - 建設できる都市は 3 つまで（`iMaxCities` 3）
  - 都市を隣のタイルへ移すプロジェクト（8 方向、前提技術なし、コスト 60）
  - 水を越える移動（2026-12-15、ユーザー。群島で都市の移動が死に能力になるため）: 帆走で水 1 タイル、光学で 2、天文学で 3 を越えた先の陸へ移れる（`RelocateWaterRanges`）
  - 資源の個数による産出（2026-12-15、ユーザー。海の資源は奪うと食料が大きく減るが、奪取は残す）: 使える資源 1 個につき全都市で、食料 +0.25（穀物・家畜・鹿・魚介）、生産力 +0.5（鉱山の資源・石・大理石・石油・馬）、商業 +1（暦の資源・ワイン・毛皮・象牙・鯨）。`BonusCountYields`。端数は企業と同じ切り上げ。開始直後から全都市に企業があるのと同じになるので、値は渋くした（最初の案は食料 +0.5・生産力 +1・商業 +2）
  - 12 の施設が固有になり、主な産出 +1（食料: 農場・漁船・捕鯨船・牧草地、ハンマー: 鉱山・油井・海上油田・採石場・製材所、商業: プランテーション・キャンプ・ワイナリー）
  - 市民が 10 ターン働くと施設が変化する（`Transform`）。資源は都市が吸収し（都市を奪われると相手に移る）、草原 → 平原 → 砂漠、ツンドラ → 氷原。農場は同じ施設に戻り（淡水のない砂漠ではなくなる）、鉱山は丘陵を平地にしてなくなり、製材所は森を消してなくなる。資源にしか置けない施設は吸収と同時になくなる
  - 小屋・作業所・風車・水車・森林保護区を作れない（`BuildInfo/DisableTraits`）
- 存在しない技術（`TechInfo/DisableTraits`）は使わない
- アッティラ: カリスマ・攻撃（ほかの指導者と重なってもよい。指導者の追加の枠がなくなるため）。基本志向をなしにして固有の志向を強くする案は、遊んでみて物足りなければ検討する
- アッティラの志向「神の鞭」: 兵科ごとの昇進で、使える資源 1 つにつき戦闘力 +5%、上限 +50%（`ConditionalCombat/BonusCombatPercents`。収奪・施設・輸入のどれも数える）。騎乗は馬・象牙・鉄、白兵戦は銅・鉄、装甲・ヘリコプターは石油・アルミニウム
- 固有ユニット: フンの弓騎兵（弓騎兵）・フンの重騎兵（騎士）。能力値は本体のまま。目印の昇進「草原の略奪者」を持ち、呪文「国籍を隠す」「国籍を明かす」で昇進「国籍秘匿」（`bHiddenNationality`）を付け外しする（移動力をすべて使う。エリザベスの私掠免状と同じ）。アップグレードしても目印は残る。AI は切り替えない
- 固有建物なし
- 画像は Codex に頼む（`docs/graphics-list.md` の H）。2026-12-08 に接続した

#### ハワイ（2026-12-10 に決定。新しい文明。数値は仮）

- コンセプト: 船に乗って外洋から始まり、海を探検しながら島々に広がる。文明はハワイ王国、指導者はカメハメハ1世（2026-12-24 に 2 人目のマウイを足した。下の「マウイ」）
- 文明の志向「星の航海術」:
  - 外洋で、双胴カヌーに乗って始まる（`SeaStart`。陸から 2〜5 タイル。上級スタートと、開始位置の決まったシナリオでは陸で始まる）
  - 水のタイルを見つけると、2 枚につき研究 +1、4 枚につき金 +1・諜報 +1。都市がない間も貯まる。水のタイルが 3,000 枚の地図なら、全部で研究 1,500・金 750・諜報 750
  - ほかの文明と接触する前の諜報も貯まる（接触が遅いことへの救済。ユーザーの指定）
  - 外洋のタイルの食料 +1、外洋を交易網が通る
- カメハメハ1世: 海洋・拡張（決めたときは、海洋志向を持つ指導者はカメハメハ1世だけだった）。志向「砕けた櫂の法」: 敵は自国の領土で略奪できない（艦船による漁船の破壊も）、海外の都市の維持費 -50%・幸福 +1
- 固有ユニット「双胴カヌー」: ガレー船の代わり。外洋に入れるほかは同じ（移動 2・積載 2・コスト 50。海洋志向の航海術Ⅰで移動 3）。外洋に入れないと近海から始まる（開始位置は船が入れるタイルから選ぶ）ので、この能力は外せない
- 固有建物「養魚池」: 灯台の代わり。都市圏で開発した魚・蟹・貝の種類ごとに食料 +2
- 共通の仕様（諜報の蓄積・都市がない間の基礎研究）は変えない
- 承知しておくこと: 大陸が 1 つの地図では海外の都市がほとんどできず、「砕けた櫂の法」は略奪の禁止だけになりやすい。最初から外洋に出られるので、世界一周を取りやすい（スペインの黄金期と競合する）。家康の鎖国の領土は毎ターン未探索に戻るので、その海では繰り返し報酬を得る（ポルトガルと同じ）。探検の報酬はゲーム速度で変わらないので、迅速では相対的に強く、マラソンでは弱い（これもポルトガルと同じ）
- 画像は接続済み（2026-12-14。`docs/graphics-list.md` の J）

#### 日本の豊臣秀吉（2026-12-10 に決定。新しい指導者。数値は仮）

- カリスマ・創造。志向「天下人」:
  - **一夜城**: 白兵と火器のユニットが、労働者と同じ速さで道路と固有の施設「一夜城」を造れる（平時も）。火器にも付けるのはユーザーの指定
  - 一夜城は要塞の代わり。作業量は要塞の半分（500。標準の速度で 1 体なら 5 ターン、5 体なら 1 ターン）、前提技術は数学のまま。労働者も造れる
  - 交戦中の敵の領土にも造れて、元の施設は壊れる。上の自軍は防御 +25%・回復 +10（敵の領土なら 5 → 15）。敵の領土では都市として機能しない。タイルの持ち主（敵）は、ふつうの要塞として使える
  - **大返し**: 戦争が始まると（宣戦した側でもされた側でも、防衛協定や属国の参戦でも）、5 ターン（ゲーム速度で変わる。迅速 4・優雅 6・マラソン 10）陸上ユニットの移動力 +1。期間中に次の戦争が始まると、残りが 5 ターンに戻る（重ならない）。「講和の後」の案は、戦後に移動力が上がるのは微妙なのでやめた（ユーザー）
- 刀狩りと天下統一は入れない
- 昇進は生成のときに付き、アップグレードしても残る
- AI: 敵の都市の隣で、すぐに攻め落とせないときに築城する。平時は手の空いた 1 体のユニットが道路を敷く
- 志向の名前を「中国大返し」にしなかったのは、文明の中国と紛らわしいため
- 画像は接続済み（2026-12-14。`docs/graphics-list.md` の K）

#### インカのパチャクティ（2026-12-10 に決定。新しい指導者。数値は仮）

- 組織・防衛。志向「タワンティンスーユ」（短縮名「四州」）: 占領した都市の反乱の期間 -50%（ミトマ）、都市を建てるたびに労働者 1 人（占領した都市には付かない）・労働者の作業速度 +50%（ミタ）
- ワイナ・カパック（道・山・移動・交易網）と分けて、「征服した土地を帝国に組み込み、民を働かせる」建国者にした
- **アンデネス**（固有の施設。2026-12-11）: 丘陵で、灌漑できるタイルにだけ作れる（隣の農場からの灌漑の連鎖でも可。ユーザーが受け入れた妥協）。食料は農場と同じ（灌漑で +1、生物学で +1）で、灌漑を運ぶ。隣接する山岳 1 つにつき食料 +1。隣接する山岳のタイルにも食料 +1（インカの「アンデスの民」で山岳を働かせられる）。農場はそのまま作れる（農場は丘陵に作れないので、丘陵の食料の施設になる）。社会制度・志向の農場への効果も受ける
- **トンネル**（固有の施設。2026-12-11）: 山岳に作る入口。1 つの山脈（つながった山岳）に入口が 2 つ以上あると、陸上ユニットは山脈の中を移動力を使わずに通り抜けられる（中では止まれず、出入りは入口だけ）。山脈は交易網をつなぐ。ほかの文明も使え、戦争中の相手の領土の山岳は、敵の道路を使えるユニット（特別奇襲）だけ。前提技術は石工術、作業量 1000（鉱山と同じ）
- 人間のプレイヤーは、労働者のいるタイルの隣の山岳を選んで入口を作る（`bFromAdjacentPlot`。人間の労働者は山岳に入らない）。AI の労働者は山岳に入って作る。AI の労働者は、入口が 2 つ未満の自国の山脈に、なるべく離れた 2 か所の入口を作る（`AI_tunnelTerritory`）
- 画像は接続済み（2026-12-14。`docs/graphics-list.md` の L）

#### ヴァンダル（2026-12-12 に決定。新しい文明。数値は仮）

- コンセプト: 蛮族を味方に付けて、奪いながら戦う海の王国。文明はヴァンダル王国、指導者はガイセリック 1 人
- 文明の志向「蛮族の盟主」:
  - ゲームオプション「凶暴な蛮族」を有効にする
  - 蛮族と平和で、視界を共有し、永久同盟を結ぶ。占領した都市は、占領したときに蛮族へ引き渡せる。蛮族の都市の様子を見られる（閲覧だけ）
  - 自国の領土に入った蛮族のユニットは自国のものになる。手の空いた蛮族は 8 タイル以内なら国境へ寄ってくる
  - 蛮族の領土と都市で、自国と同じように回復する。蛮族の都市は文化で寝返らない。AI の蛮族への補正を消す
  - 軍事技術は自動で蛮族に渡る。蛮族の都市と交易でき、蛮族の土地の資源を使える。蛮族の都市 1 つにつき毎ターン金 +3
- ガイセリック: 攻撃・海洋。志向「ローマ略奪」: 都市の占領で得る金 +100%、略奪で得る金 +100%、ユニット費 -50%、ユニット補給費 -50%
- 固有ユニット「ヴァンダル船団」: ガレー船の代わり。輸送容量 +2（2 → 4）
- 固有建造物「戦士分与地」: 穀物庫の代わり。ユニット費の無料枠 +1（建てた都市の数だけ増える）
- 視界の中の蛮族の出現（`Barbarian/bSpawnInSight`）は付けない（一度付けて試したが強すぎた。2026-12-12、ユーザー）
- 承知しておくこと: 本体の蛮族は、マスケット兵・長槍兵・弩兵・騎士・カタパルトなどを作れない。軍事技術を渡しても、蛮族の軍はその分だけ弱いまま
- 画像は接続済み（2026-12-14。`docs/graphics-list.md` の N）

#### アラブのハールーン・アッ＝ラシード（2026-12-12 に決定。新しい指導者。数値は仮）

- ユーザーの案。海洋・創造（まだ誰も使っていない組み合わせ。シンドバッドの航海と、バグダードの文化）。志向「千夜一夜物語」（短縮名「千夜一夜」）: ランダムイベントの発生率 +150%、悪いイベントが起きない（`Events/bAvoidBad`）、固有建造物「千夜一夜物語」（2026-12-13 にユーザーが決定。悪いイベントは案 B）
  - `bAvoidBad` は AI の評価で悪いイベントを外すので、効果を Python で書いた蛮族の来襲（フン族・ヴァンダル・ゴート・ペリシテ・ヴェーダのアーリア人。選択肢 1 つ、`iAIValue` 1000）は外れない。本の後はシェラザードの「夢にする」で消せる。`bAvoidBad` の共通の説明文を「悪いランダムイベントが起きにくい（蛮族の来襲は防げない）」にした（2026-12-13、ユーザー。master の文言）
  - 物語の説明は千夜一夜物語のペディア（`TXT_KEY_BUILDING_THOUSAND_AND_ONE_NIGHTS_PEDIA` の歴史の後ろの段落）に書いた。志向の説明文からそこを案内する
- 固有建造物「千夜一夜物語」: 民族叙事詩の代わり。コストと効果は同じで、建てるとシェラザード志向を得る（建物の `FreeTraits`。建物がある間だけ持つ。都市を失うと失い、建て直せば戻る）。建てると固有の物語が始まる（下）
- 志向「シェラザード」:
  - ランダムイベントの発生率 +150%（2026-12-13 に +200% から変更。指導者の志向の +150% と足して、本を建てた後は +300% = 4 倍。どの時代でも同じ倍率）
  - イベントの画面に「眠り薬を一服――すべて夢だったことにする（何も起きない）」が増える。良いイベントにも出る。クエストは断ることになり、前の選択で予約された後続のイベントは消せない
  - 選ぶと、物語の一節を 4 つのうちからランダムに小さな画面で出す（眠れる者の目覚め、夜明けで話を止めるシェラザード、扉の銘「自分にかかわりのないことを口にする者は…」、お忍びのカリフとジャアファル）。文言は既訳を写さず、自分の言葉で書いた
  - AI は、いちばん良い選択肢でも評価がマイナスのイベントを無視する
- 承知しておくこと: 千夜一夜物語のある都市を取引や文化の寝返りで渡すと（占領では国家遺産は壊れる）、受け取った側がシェラザード志向を得る（固有建造物の効果がそのまま移るのと同じ）
- 画像は接続済み（2026-12-14。`docs/graphics-list.md` の O）
- 固有の連続イベント（アラジン、シンドバッド、アリ・ババ、漁師と魔神、千一夜目）（2026-12-12 に採用）。案と決定は `docs/v2-ideas.md` の「ハールーンの固有イベント」
  - 2026-12-13 の決定: 物語は千夜一夜物語を建てた後に始まる。シェラザードは 1 つずつ語る: ほかの物語の途中では始まらず、前の物語の終わりから 5 ターン（ゲームの速度で伸びる）空ける。順番は条件がそろった順（同じターンならアラジン、シンドバッド、アリ・ババ、漁師と魔神の順）。仕組みは各物語の 1 段目のトリガーの `PythonCanDo` の `canStartStory`（`CvRandomEventInterface.py` の civ-design の欄。本の有無もここで見る）。アラジンとアリ・ババの技術の条件はなくし、本のある都市で始まり、2 段目からは同じ都市で続く（つなぎを都市の効果にしてトリガーの `bPrereqEventPlot`）。本の都市を失っても、始まった物語は続く
  - 2027-01-02 の改修（ユーザー: 金ばかりで面白みが薄い、終わる選択肢がわかりにくい）: 物語ごとに違う発見にし、どの選択肢にも「物語はここで終わる」か「約 n ターン後に物語が続く」を出す（`PythonHelp` の `getHelpStory`。XML の `AdditionalEvents`・`EventTimes` から決めるので、値を変えても合う）。途中で終わる選択肢は、名前にも「（物語を終える）」と付けた。考え方は `C:\claudeCode\refs\game-mechanics-skill`（Press Your Luck、Risk and Reward、Pick One of Three）を参考にした
  - アラジンの三つの願い: 本のある都市で起きる。願いは「ご馳走」（人口 +n）・「宝石の行列」（出会った全文明の態度 +n。BtS のイベントと同じ記憶なので少しずつ薄れる）・「一夜の宮殿」（都市で建設中の建物が完成する。1 段目は普通の建物、2 段目は国家遺産も、3 段目は世界遺産も。なければ文化 50n）。n は段の番号。5 ターンごとに次の段が来て、前の段で選んだ願いは灰色。「夢にする」は出ない
  - シンドバッドの七つの航海: 船（作業船以外）を持つと起き、経験値のいちばん多い船が航海に出る（名前は「シンドバッドの船」になる）。発見は、続けても誓っても手に入る: 1 都市の近くの海にクジラ、2 宝石と鉱山（丘が先。置けるタイルがなければ都市が産出）、3 船の昇進（航海術など）と損傷 50%、4 金 100、5 香辛料の産出、6 未知の土地の地図（なければ金 150）、7 象牙の産出
    - 「また海に出る」: 船の経験値 +2、5 ターン後に次の航海。2 回目の航海を終えて出るときから、難破の確率 10・15・20・25・30%（`EVENT_SINDBAD_WRECK`。船を失い、物語が終わる）
    - 「二度と海には出ない」と誓う: 本の文化が毎ターン 1・2・3・5・7・10・14 増えて（終えた航海の数）、物語が終わる。6 回目までは続けるほうが期待値でわずかに得、6 回目のあとは誓うほうが得（0.7 × 14 < 10）。AI もたいてい 6 回目で誓う（`iAIValue` は乱数の上限なので、たまに早い。65535 まで）
  - アリ・ババと四十人の盗賊: 本のある都市で起きる。1 段目「少しだけ持ち出す」（金 50。終わり）/「三頭のロバに積めるだけ」（金 80）。5 ターン後の 2 段目「洞窟の秘密を兄に教える」/「秘密を守る」（その都市の幸福 -1。終わり）。5 ターン後の 3 段目「油壺に煮えた油」（偉大なスパイ 1 人、盗賊 = 蛮族の剣士 3 体が都市から 2 タイル以内に現れる）/「戸口すべてに同じ印」（盗賊 1 体）。3 段目はどちらも「開けゴマの洞窟」が手に入る（都市の近くの丘の商業 +4）
  - 漁師と魔神: 自国の漁船のあるタイルで起き（`bShowPlot`）、いちばん近い自分の都市で続く。1 段目「壺を開ける」/「海に戻す」（終わり）。次のターンの 2 段目「小さな壺に入っていたとは信じられないと言う」/「命乞い」（蛮族の魔神がその都市から 2 タイル以内に現れる。終わり）。次のターンの 3 段目「誓わせて出す――四色の魚の呪いを解く」（原典では四つの宗教の住民。人口 +1、創始済みでまだない宗教が 4 つまで広まる。なければ文化 60）/「誓わせて出す――しもべにする」（魔神のユニット）/「海に沈める」（何もなし）
  - 新しいユニット「魔神」（`UNIT_GENIE`）: 生産できない。剣士を元に、戦闘力 8、移動 2、山を越えられる、近接、維持費なし、アップグレードなし。3D は FfH2 の Djinn（煙の渦の効果つき。`Assets/Art/Units/Genie/`、`fScale` 0.6。公開するときは FfH2 のクレジットを入れる）、ボタンは専用の画像（`ART_DEF_UNIT_GENIE`）
  - 千一夜目（2026-12-13 に作り、画面が出ることをユーザーが確認）: 4 つの物語がすべて終わる（途中で終わる道も含む）と、次のターンに首都で起きる。「王はシェラザードを妃として迎え、国じゅうで祝宴を開く」（黄金時代）/「千一の物語を書き記させ、後の世に残す」（首都に偉大な芸術家）

#### アメリカのケネディ（2026-12-13 に決定。新しい指導者。数値は仮）

- カリスマ・海洋（カリスマの組み合わせで唯一の空き。テレビ討論、PT-109 の海軍の士官、キューバの海上封鎖）。史実のブレストと案は `docs/v2-ideas.md` の「新指導者: ケネディ」
- 志向「ニューフロンティア」（短縮名「フロンティア」。1960 年の指名受諾演説の「科学と宇宙の未知の領域」から）:
  - 出会った文明がまだ誰も持っていない技術の研究費 -15%（ライス大学の演説「易しいからではなく、難しいからだ」）。最初は誰も技術を持っていないので、序盤からほぼすべての技術に効く。追いつかれた技術には効かない。ピョートルの `KnownTechCost`（知られている技術ほど安い）の逆
  - 宇宙船の部品の生産 +50%、到着までのターン -25%、成功率 +10（アポロ計画）
- アメリカは最初の都市で本国の属国になる（文明の志向「独立宣言」）。本国が持っている技術には研究費の割引が効かないので、序盤は本国より先の技術を狙う
- 入れなかった案: 国境の都市の幸福と文化（わたしはベルリン市民だ）、平和部隊（AI の労働者が他国で働かない）、PT-109 の乗員が助かる（ヴァイキングの漂着と同じ効果）
- 画像は接続済み（2026-12-14。`docs/graphics-list.md` の P）

#### 神聖ローマのフリードリヒ2世（2026-12-13 に決定。新しい指導者。数値は仮）

- 哲学・海洋（だれも使っていない組み合わせ。哲学はナポリ大学と偉人、海洋は海の王国シチリアと海を渡った第 6 回十字軍）。案と決定は `docs/v2-ideas.md` の「新指導者: フリードリヒ2世」
- 志向「世界の驚異」（短縮名「驚異」。同時代の人々の呼び名 Stupor Mundi）: 研究の能力だけ。前提技術がなくても、今の時代の 1 つ先の時代までの技術を研究できる（「最初の近代人」）。次の時代の技術を得るとさらに先に届く
- 表示名は日本語「フリードリヒ2世」、英語「Frederick II」（ドイツのフリードリッヒ／Frederick と区別）。シュタウフェン家であることはペディアに書いた
- 入れなかった案: 禁じられた実験、フランクフルトの見本市
- 画像は接続済み（2026-12-14。`docs/graphics-list.md` の R）

#### イギリスのウィリアム3世（2026-12-24 に決定。新しい指導者。数値は仮）

- ユーザーの決定: 借金の能力（`iDebtTurns`）は、イギリスの新しい指導者ウィリアム3世に付ける。借金の仕様は `docs/v2-ideas.md` の「借金（資金がマイナスでもストライキが起きない）」
- 次の 3 つは Claude の案で、ユーザーが了承した（2026-12-24）:
  - 基本志向は組織・海洋（だれも使っていない組み合わせ。組織は議会が支えた財政、海洋は 1688 年に海峡を渡った艦隊から）。エリザベスとヴィクトリアがどちらも金融なので、金融は避けた。空きの組み合わせはほかに、海洋と、宗教・勤労・金融・防衛・帝国主義
  - 志向「イングランド銀行」（短縮名「国債」）: `iDebtTurns` 20。ターン数はゲーム速度では変わらない
  - AI の性格はヴィレム1世の複製。好きな社会制度は代議制（権利の章典。国債の利子は議会の定めた税で保証された）、フレーバーは金 5・軍事 2、`UNITAI_ASSAULT_SEA` +100（イングランドに上陸した艦隊）
- AI はわざと借金をしない（2026-12-13 の決定）ので、AI のウィリアム3世には固有の効果がほとんどない。AI のための効果（証券取引所の生産 +100% など）は足さない（2026-12-24、ユーザー）
- 2026-12-26、ユーザー: 借金の確認のあと、強さの釣り合いのために銀行の生産速度 2 倍を足す。イギリスの銀行は固有の証券取引所なので、銀行と証券取引所の両方に付けた（建造物の `ProductionTraits`）。AI のウィリアム3世にも効く
- 画像は仮のもの（指導者の絵はヴィレム1世、外交の音楽はエリザベス）。`docs/graphics-list.md` の U

#### スー族とイロコイ（2026-12-24 に決定。数値は仮）

- ユーザーの決定:
  - アメリカ先住民を 2 つに分ける。今の文明はスー族に改名し、新しい文明イロコイ（Civ5 がモチーフ）を足す
  - 文明の志向「森の民」はイロコイに移す
  - イロコイの指導者はハイアワサ。能力は「森を育む」（森が広がりやすい、非戦闘ユニットにウッドマンⅡ）で、シッティング・ブルから移した。森の民・ロングハウスと合い、大平原のスー族に森の志向が残る問題（`docs/archive/v3-civilizations.md` の 01）も片付く
  - スー族の文明の志向は「クーを数える」（2026-12-24、ユーザーが 3 案から選んだ。それまでの仮の「大平原の騎手」は平地の戦闘力 +25% で、ブラックヒルズの守りと同じ種類の効果になり、馬がないと働かず、騎兵の後は効かなかったのでやめた）。馬 1 つとヘリコプターも入れる。平地でボーナス・丘陵でペナルティの形は残す
  - シッティング・ブルの能力は「ブラックヒルズの守り」: 自国の領土で戦うユニットが強くなる。平地で攻めるスー族の志向に対して、守りの能力
- 次は Claude の案（2026-12-24 にユーザーへ報告し、このまま入れた。数値は仮）:
  - 「クーを数える」: 平原の民の戦士は、敵に触れて生きて帰ること（クー）を、倒すより高い名誉とした。強い敵に何度も当てては逃げ、兵を失わずに相手を削って育てる。撤退を軸にした文明はほかにない
    - 平地の撤退率は新しいタグ `iFlatlandWithdrawal`、撤退の経験値は `Actions` の `OnWithdraw`（+2。元の 1 と合わせて 3）、丘陵の -20% は BtS の `iHillsAttack`・`iHillsDefense`。数値は `PROMOTION_COUNTING_COUP` だけで変えられる
    - 平地での撤退率: 戦車（チャリオット）35%、騎乗弓兵 45%、騎士 25%、胸甲騎兵 40%、騎兵 55%、ガンシップ 50%。側面攻撃Ⅰ・Ⅱ（+10%・+20%）を付けても 90% が上限
    - 足した 2 の経験値は、蛮族が相手でも入り（元の 1 は、蛮族との戦いで得られる経験値の上限 10 まで）、大将軍のポイントにはならない
    - ヘリコプターにも丘陵の -20% が付く（同じ昇進のため）。米軍のヘリコプター UH-72 の名前が「ラコタ」
    - 馬 1 つは首都の交易網に入る（`FreeBonuses`）。騎乗の技術からなので、戦車には間に合わないことがある
    - 選ばなかった案: バイソンの群れ（平原を動く、スー族だけに見える資源。働くと食料 +3）、七つの炉火（都市 1 つにつき騎乗ユニットの平地の戦闘力 +5%、最大 +35%）
  - 「ブラックヒルズの守り」の数値 +20%: フリードリッヒの +20%、イギリスの海外 +15% と並ぶ値。「クーを数える」の丘陵のペナルティ（-20%）は、自国の領土の中ではほぼ打ち消される（守るべき丘では騎兵もほとんど弱くならない）。都市の中でも効くので、防衛志向と合わせて攻め落としにくい
  - スー族の都市名: BtS の一覧（カホキア・チャコ渓谷など、別の民の遺跡が中心）をやめ、スーの村・居留地・聖地の 24 にした（首都はスタンディングロック）。犬戦士・トーテムポール・初期技術（農業・漁業）はそのまま。トーテムポールは太平洋岸北西部の民のもので、スーのものではない
  - イロコイの基本志向は勤労・防衛（`docs/civ4_mod_design_handoff.md` の Civ5 の変換表の値。始皇帝と同じ組み合わせ）。勤労なら、溶鉱炉の代わりのロングハウスが 2 倍の速さで建つ
  - 固有ユニット「モホーク戦士」: 剣士の代わり。鉄が要らない。森林とジャングルで攻撃・防御 +33%（Civ5 と同じ）
  - 固有建造物「ロングハウス」: 溶鉱炉の代わり（Civ5 では作業場）。生産は +10%（溶鉱炉は +25%）で、都市が働かせている森林のタイルの生産 +1（建物の新しいタグ `FeatureYieldChanges`）。森の民は施設を作っても森が残るので、森の多い都市ほど溶鉱炉より強い
  - AI のハイアワサはリンカーンの複製で、もっと平和的にした（平和の重み 10、防衛協定に満足から応じる）。好きな社会制度は代議制（首長たちの大評議会）。フレーバーは生産 5・成長 2
- ハイアワサの能力のほかの案（不採用。2026-12-24）: 「大いなる平和の法」（五つの部族の連邦。防衛協定の相手の数で幸福や生産など）、「平和の木」（武器を松の根元に埋めた伝承。平和なときに軍事ユニットを解体すると、都市の生産や文化になる）
- シッティング・ブルの能力のほかの案（不採用。2026-12-24）: 固有の社会制度「ゴーストダンス」（かつての領土で他国の施設が森に還る。`docs/planning/brainstorm/civic/existing-leaders-unique-civics.md`）、技術で上回る相手に強い（マプチェと重なる）、数で上回ると強い（ズールーと重なる）
- 画像は仮のもの（`docs/graphics-list.md` の V）

#### ビスマルクの外交（2026-12-24 に決定）

- ユーザーの決定: ビスマルクに固有の外交を 2 つ付ける
  - 相互不可侵条約: 一定のターン数、お互いに宣戦布告できない
  - エムス電報: 指導者を 1 人選び、自分に宣戦布告させる。相手が宣戦布告できない間（相互不可侵条約、貢ぎ物や和平のあとの強制和平など）は使えない。費用と回数の制限は付けない（本物の戦争になるのが代償）
- 作り: どちらも汎用の志向のタグにした（`docs/tags/trait-diplomacy.md` の `iNonAggressionTurns`・`ProvokeWar`）。条約は取引の画面の品目、エムス電報は会話の「話題を変えよう...」の選択肢なので、プロジェクトで代用しなくて済んだ。文だけがビスマルクのもの（`TXT_KEY_USER_DIPLO_EMS_DISPATCH`・`TXT_KEY_MISC_EMS_DISPATCH`）
- 次は Claude の案（2026-12-24 にユーザーへ報告し、このまま入れた）: 条約は 20 ターン（ゲームの速度で変わる）。必要な技術はなく、出会ってすぐ結べる。志向の名前と、銃火器・装甲の生産 +25% はそのまま
- 使い方: 宣戦したのは相手なので、こちらの防衛協定の相手が参戦し、相手の防衛協定は消え、態度の悪化も相手に付く。周りの国とは相互不可侵条約を結んでおけば、狙った 1 国だけと戦える（1870 年のフランス）
- AI のビスマルクも両方を使う: 戦争中や計画中に、満足以上の相手や自分より強い相手に条約を持ちかけ、開戦するときに電報を使う（人間には使わず、ふつうに宣戦する）

#### クメールの水利都市（2026-12-24 に決定。名前は仮）

- ユーザーの決定:
  - 首都のタイルと隣の 8 タイルが、無条件で淡水になる（最初の案は首都のタイルだけ。BtS は、開始位置に淡水がなければ川か湖を足すので、それだけではほとんど見えない。`CvGame::normalizeAddRiver`・`normalizeFindLakePlot`）
  - 全都市に無償の市民を 1 人追加する。無償の専門家のようなもので、不満や不衛生の原因にならず、食料が要らない。農場か施設のないタイルにしか割り振れない
  - 「密林の民」に加えて、スーリヤヴァルマン2世の「大寺院」もブラジルへ渡す。スーリヤヴァルマン2世には新しい能力が要る（下の「神王の造営」に決まった）。ブラジルは同じ日に作った（下の「ブラジルとペドロ2世」）
- 作り: 志向の `CityEffects` に、汎用の効果を足した（`docs/tags/trait-cities.md` の `bAddsFreshWater`・`iFreeCitizen`）。条件（首都・人口・淡水のある都市など）は XML で変えられる
- 次は Claude の案（2026-12-24 にユーザーへ報告し、このまま入れた）:
  - 「施設のないタイル」には、水域と、ジャングル・森も入る。都市の廃墟は施設なので入らない
  - 名前「水利都市」: アンコールの貯水池（バライ）と水路の網を指して、研究者が使う呼び名
- 遊び方: 官吏の前から、首都の周りの平地を農場にできる。無償の市民も農場で働くので、首都が早く育つ。初期技術は狩猟と採鉱のままなので、農業は自分で研究する
- 強さ: 人口 1 の都市が 2 タイル働ける。序盤の伸びは大きく、都市の数だけ効く。強すぎるときは、`CityCondition` で「淡水のある都市だけ」（`bFreshWater`）や「人口 N 以上」（`iMinPopulation`）に絞れる
- スーリヤヴァルマン2世の新しい能力「神王の造営」（2026-12-24）:
  - ユーザーの決定: 案の中から「余剰食料による造営」を採用。BtS の社会制度にある、余った食料をユニットに回す機能（`bMilitaryFoodProduction`。BtS ではどの社会制度も使っていない）を、建造物・ユニット・プロジェクトにも使えるようにして、世界遺産をサブタグで指定できるようにする → 志向と社会制度の汎用のタグ `FoodProduction`（`docs/tags/trait-rules.md`）
  - 効果: 世界遺産を作っている間、余った食料 1 つが生産力 1 になる。食料の分に生産の % は掛からない。その間、都市は成長しない。国家遺産・ほかの建造物・ユニット・プロジェクトは対象にしない
  - 次は Claude の案: 名前「神王の造営」（クメールの王権は「神王」（デーヴァラージャ）の信仰で知られ、スーリヤヴァルマン2世はアンコール・ワットを建てた）、短縮名「造営」、対象を世界遺産だけに絞ること
  - 遊び方: 水利都市の農場で余った食料が、そのまま遺産になる。遺産を作っている都市は育たないので、育ちきった都市（幸福の上限）で建てるのが得
  - 強さの目安: 余った食料が、都市の基本の生産力の半分なら、勤労志向の世界遺産 +50% と同じ大きさ（例: 基本の生産力 12 と食料 +6。石材などの % があっても変わらない）。勤労志向と違って、成長を止める代わりがある
  - AI: 完成までのターン数が短く見えるので、遺産を選びやすくなる。人口 4 未満で育つ都市では始めない。世界遺産を好む重み（`iWonderConstructRand`）は BtS の 40 のまま
  - 採用しなかった案: 寺院の荘園（国教のある都市は、無償の市民がもう 1 人）、寺院山（`docs/civ4_mod_design_handoff.md`。世界遺産を建てた都市の周りが肥える）、乳海攪拌（`docs/planning/brainstorm/civic/existing-leaders-unique-civics.md`。戦争中の 2 つの文明の生産の一部が入る）

#### バビロニアの天文日誌と、日本の石高制（2026-12-24 に決定。数値は仮）

- バビロニア:
  - ユーザーの決定: 空中庭園の代わりに、図書館が古くなるほど研究が強くなる案を採る。世界遺産の千年ボーナス（1000 年で文化が 2 倍）のような形だが、年数ではなく、時代を越えると強くなるようにする
  - 効果: 図書館 1 つにつき、建てたあとに時代が 1 つ進むごとに研究 +2。バビロニアは図書館から他に研究の数値を得ないので、都市の % だけが掛かる。汎用のタグ `BuildingEraChanges`（`docs/tags/trait-economy.md`）
  - 次は Claude の案: 名前「天文日誌」（バビロニアの天文官は、天体の動き・天気・穀物の値段・川の水位を、数百年にわたって粘土板に記録し続けた）、短縮名「天文」、+2
  - 遊び方: 早く、多くの都市に図書館を建てるほど得。あとの時代に建てた都市は少なくしか得ない。都市を奪うと、残った図書館の年も引き継ぐ。奪われると失う
  - なくなった効果: 余剰の衛生 2 につき研究 +1、衛生の建造物を建てるたびに人口 +1（`TRAIT_HANGING_GARDENS`。データは残し、誰も持たない）。UB の庭園（衛生 +2）と世界遺産の空中庭園はそのまま
- 日本:
  - ユーザーの決定: 武士道は、白兵と火器のユニットだけに渡す。石高制を足す
  - 武士道: 弓・騎乗・攻城・偵察・装甲・ヘリコプター・海のユニットは、BtS と同じく傷つくと戦闘力が落ちる。侍（白兵）と歩兵の系統は最後まで残る。豊臣秀吉の一夜城と同じ兵科になった
  - 石高制: 軍事ユニットを作っている都市では、余った食料も生産力になる（食料 1 つが生産力 1。生産の % は掛からない）。その間、都市は成長しない。総人口の 20% の数のユニットに維持費が掛からない（人口 50 で 10 体）
  - 次は Claude の案: 軍事ユニットだけに絞ること、20%（石高が、大名の出す兵の数を決めた）
  - AI: 人口 4 未満でまだ育つ都市は、平和で、守備のユニットがいて、ほかに建てる建造物がある間だけ、軍事ユニットを後回しにする
- ザラ・ヤコブ: そのままにする（ユーザー。史実のイメージとは違うが、ほかにない能力なので残す）

#### チャーチル・チンギス・ビザンチンの見直し（2026-12-24 に決定。数値は仮）

- チャーチル:
  - 自分から宣戦した戦争でも、押されたとき（敵の軍事力の合計が自国より上）と、本土に攻め込まれたときに働くようにした。軍事力はゲーム情報の画面の値で、自国の側には属国も数える
  - +15% が 2 段で、最大 +30%。侵攻の分は、敵の戦える陸のユニットが領土のタイルにいる間だけ。沖の船に乗った部隊は数えない
  - 判定はターンの初めと、戦争・和平などの時点なので、最大 1 ターン遅れる
  - 名前（Claude の案）: 侵攻の分は「我らは海岸で戦う」（1940 年 6 月 4 日の下院演説）。志向の名前「ネバーサレンダー」も同じ演説から
  - 2 つの条件は汎用の `ConditionalFreeTraits` の条件（`docs/tags/trait-hooks.md`）
- チンギス・ハーン:
  - ユーザーの決定: 最初から蛮族と平和なのはやめる。蛮族との戦闘ボーナスと捕獲を付ける。斥候が蛮族の弓兵を撃退して仲間にするのもよい。「蛮族を 10 体倒すと即位（黄金期）」は現実的でないので入れない。ほかの文明のユニットの 15% の捕獲は、軍事の技術のあとにする
  - 次は Claude の案: +25%、50%、軍事の技術は封建制度（敵を家来にする、という主題に合わせた。ギルドなら中世の終わりになる）
  - 遊び方: 序盤は蛮族の多い土地へ出て行くほど軍が増える。ユニットの維持費は増えるので、増やしすぎると研究が遅れる。捕獲したユニットは、勝ったユニットのタイルに現れ、そのターンは動けない
  - 斥候は攻撃できないので、守って勝ったときだけ仲間にする
  - 騎乗の視界は残した。敵の蛮族を見つけに行くために使う
  - ヴァンダルとの違い: ヴァンダルは蛮族と平和で、蛮族を味方として使う（`Barbarian/bAlly`）。チンギスは戦って従える
- ビザンチン:
  - ユーザーの決定: 諜報任務「絹の密輸」だけを足し、位階は 今のまま（Civ シリーズがモチーフ）にする
  - 任務の決まり（2026-12-15 のユーザーの決定）は `docs/v2-ideas.md` の「ビザンツ固有の諜報任務: 資源の密輸」、仕組みは `docs/tags/espionage.md` の `SmuggleBonuses`
  - 数値は 75 EP（施設の破壊と同じ）、成功しやすさは都市の水への毒と同じ（`iDifficultyMod` -50）

#### ドイツのルール工業地帯（2026-12-24 に決定）

- ユーザーの決定:
  - 富や研究の生産のように、ハンマーをほかの都市へ送る。送り先の都市は画面で選ぶ
  - 名前は「ルール工業地帯」。鋼鉄で、生産力の 50% を交易網でつながった都市へ送れる。鉄道のあとは 100% になる
  - 産業化の鉄 +5%・石炭 +10%・石油 +10% は全部残す
- 作り:
  - ドイツの文明の志向の 2 つ目 `TRAIT_RUHR` が、固有の生産 `PROCESS_RUHR` を持つ。汎用のタグは `ProcessInfo/ProductionTransfer`（`docs/tags/civic.md`）
  - ユーザーの提案は、親の志向が、技術で解禁される 2 つの子の志向（50% と 100%）を持ち、100% を得たら 50% を無効にする形だった。実装は任されたので、生産を 1 つにして、技術で % だけが上がるタグ（`TechPercents`）にした。鉄道を得たときに、生産中の都市の指示も送り先もそのまま引き継がれ、生産の一覧に似た項目が 2 つ並ばない
  - 鉄道の前提に鋼鉄があるので、鉄道だけを先に得ることはない
- 遊び方: 工業地帯の都市をいくつか作り、世界遺産・プロジェクト・宇宙船の部品や、前線の都市の守りに生産力を集める。鉄・石炭・石油の生産 +% は送る都市の生産力に掛かるので、送る量も増える
- 注意: 100% なら、国中の生産力が 1 つの都市に集まる。強すぎると感じたら `TechPercents` の値を下げる
- AI のドイツは、作るもののない都市で使う。送り先は、世界遺産やプロジェクトを作っている都市が先

#### ブラジルとペドロ2世（2026-12-24 に決定。数値は仮）

- ユーザーの決定:
  - 原則としてクメールの能力（「密林の民」と「大寺院」）を引き継ぐ。指導者と能力は考え直す
  - 指導者はペドロ2世で、能力は「カーニバル」。文明の志向の名前は「密林の民」のまま
  - 固有ユニット（祖国義勇兵）と固有建造物（植物園）は、案のとおり
- 次は Claude の案（ユーザーの確認待ち）:
  - 「大寺院」からは、森がジャングルになる効果と、開始位置のバイアス（10 → 20）だけを「密林の民」に入れた。都市圏のジャングルで世界遺産が早く建つ効果は、寺院の主題なので入れていない（`TRAIT_GREAT_TEMPLE` のデータは残し、誰も持たない）
  - ペドロ2世の基本志向は勤労・海洋。ほかの指導者にない組み合わせ
  - 初期技術は漁業・農業。色は `PLAYERCOLOR_GOLD_AND_BLACK`（神聖ローマの諸侯のブルゴーニュと同じ。黄色と緑の組み合わせは BtS にない）
  - 都市名は 24。首都はリオデジャネイロ（帝国の首都）。ブラジリアは 10 番目
  - AI の性格はフリードリヒ2世の複製（自分からはあまり戦争をしない）。フレーバーは科学 5・文化 2。好きな社会制度は言論の自由（ペドロ2世は、自分をからかう新聞も取り締まらなかった）
  - ポルトガルの `DerivativeCiv` を、アメリカからブラジルに変えた。ポルトガルが植民地を独立させると、ブラジルが選ばれる（ほかのプレイヤーがブラジルを使っていないとき）
- カーニバルの条件（BtS の国王感謝祭と同じ）: 人口 8 以上、怒っている市民がいない、衛生が足りている、反乱中でない。BtS ではさらに 0.1% × 人口の確率（毎ターン。人口 10 で 1%）が要るが、ペドロ2世はそれが要らない。祭りの間、都市の維持費（距離・都市の数・植民地・企業）が 0 になる
- 遊び方: 都市を多く、大きく育てるほど、浮いた維持費で研究に回せる。ジャングルを切らなくても不衛生にならず、食料も増えるので、熱帯の都市が早く人口 8 に届く。幸福と衛生の資源と建造物が、そのまま金になる
- 強さ: 中世より前に人口 8 の都市は少ないので、伸びるのは中盤から。強すぎるときは `iWeLoveTheKingChance` を下げれば、祭りが途切れるようになる
- 祖国義勇兵: ライフル兵の代わり。森とジャングルにいる敵への攻撃 +25%。自国に残したジャングルは敵の防御にも使われる（+50%）ので、その弱点を埋める
- 植物園: 天文台の代わり。研究は +20%（天文台は +25%）で、都市が働かせているジャングルのタイルの商業 +1。研究所の条件も満たす
- 史実の根拠: 祖国義勇兵は 1865 年 1 月 7 日の勅令で作られ、ペドロ2世は「退位して義勇兵として行く」と言って前線へ向かった。植物園は 1808 年にリオデジャネイロに開かれた
- 採用しなかった案:
  - ペドロ2世「チジュカの森」（労働者がジャングルを植える。1861 年の勅令による、リオの山の植林）
  - クビチェック「五十年を五年で」（ブラジリアの建設）
  - ズンビ「パルマーレスの砦」（逃亡した奴隷の国）
  - 文明の志向の名前「アマゾニア」
- 画像は仮のもの（`docs/graphics-list.md` の W）

#### ヴェネツィアとエンリコ・ダンドロ（2026-12-24 に決定。数値は仮）

- ユーザーの決定:
  - 文明の志向は「リアルト」（中継貿易、AI の金の上限、偉人なしの企業の本社）
  - ダンドロの能力は「第四回十字軍」。都市は 1 回の契約で 1 つ。それでも強そうなので、XML で変えられるようにする
  - 固有ユニット（大ガレー船）と固有建造物（アルセナーレ）は、案のとおり
- 企業の本社の値段（ユーザーの問い「500 は妥当か。大技術者のハンマーと比べると」）:
  - 大技術者 1 人の生産力は 500 + 20 × 都市の人口（`iBaseHurry`・`iHurryMultiplier`）。人口 10 で 700、15 で 800
  - 同じころの遺産は、ウォール街 600、製鉄所 700、ウェストポイント 800、ブロードウェイ・ロックンロール 800、ハリウッド 1000
  - 500 は偉人 1 人より 3〜4 割安い。Claude の案で 600 にした（ウォール街と同じ。偉人 1 人よりは少し安く、志向の得になる）。偉人とちょうど同じにするなら 700〜800
  - 企業の本社は世界遺産の扱いなので、勤労志向などの遺産の生産の % が効く。社会制度の普通選挙（民主主義の技術）を採用すれば、資金でも買える
- 次は Claude の案（ユーザーの確認待ち）:
  - ダンドロの基本志向は金融・海洋。ほかの指導者にない組み合わせ
  - 初期技術は漁業・車輪。開始位置は海沿い（`iStartBiasCoastal` 100）。色は `PLAYERCOLOR_RED_AND_GOLD`（赤地に金の獅子の旗から。神聖ローマの諸侯のアキテーヌと同じ）
  - 都市名は 24。海の領土（カンディア・ザーラ・コルフなど）を早い順に入れた。ヴェローナはローマ、ラグーザとファマグスタはビザンチンとも共通
  - AI の性格はハンニバルの複製で、攻撃の艦船を好み、都市を破壊しない。取引で出す金の上限は 20%（マンサ・ムサと同じ）。フレーバーは金 5・軍事 2、好きな社会制度は自由市場、好きな宗教はキリスト教
  - 都市に付く守備のユニットは 2 体（BtS の植民地の独立と同じ数）
  - 雇った AI は BtS どおりの限定的な戦争をする。弱すぎると感じたら `HireWar/bTotalWar` を 1 にする
- 契約の細かい決まり（`docs/tags/trait-diplomacy.md` の `HireWar`）: 都市は次のこちらのターンの始めに渡る。2 つの文明が講和するか、どちらかが滅びると、契約は終わる。相手の文明は「戦争に引き込んだ」を根に持つが、こちらは戦争にならない
- 強さを変えるところ: `iMaxCities`（都市の数）、`CityCondition`（受け取る都市の条件）、`iPriceModifier`（宣戦布告の値段 %）、`iTurns`（契約の長さ）、`iGarrison`、`bTotalWar`、`iCost`（本社の値段）
- 遊び方: 輸入した資源を転売し、AI の金庫を大きく引き出して資金を貯める。その金で隣人を雇い、欲しい港を落とさせる。近代からは、技術さえ早ければ、企業を次々に設立できる
- 企業の競合（2026-12-28 にユーザーの指示で追加）: BtS では、資源を共有する企業は同じ都市に共存できない。ヴェネツィアの都市では共存でき、本社も 1 都市に集められる（ウォール街のある都市に集めると強い）。他国の都市に進出するときは、元のとおり競合する。維持費は 1 社ごとに掛かる
- 大ガレー船: 三段櫂船の代わり。戦闘力 3（三段櫂船は 2）、陸上ユニットを 2 体運べる。大洋に入れないのは同じ
- アルセナーレ: 乾ドックの代わり。鋼鉄ではなく羅針盤で建てられる。効果（艦船の経験 +4・生産 +50%、不衛生 1）は同じ
- 史実の根拠: 第四回十字軍の代金は 8 万 5000 マルクで、3 分の 1 以上が足りず、ザーラの攻略（1202 年 11 月）と引き換えに待った。コンスタンティノープル（1204 年 4 月）のあと、ヴェネツィアは帝国の 8 分の 3 と多くの港を得た。リアルトには 1097 年に市場が移された。アルセナーレの創設は、言い伝えで 1104 年
- 採用しなかった案:
  - ダンドロ「盲目のドージェ」（水陸両用の攻撃と、海沿いからの攻撃）
  - Civ5 のヴェネツィア（開拓者を作れない代わりに、交易路 2 倍）。都市を金で買うのは、ダレイオス1世と重なる
  - 企業の技術を早く得る
  - 前のブレストの「海の共和国」（他国の都市の商館）・「ドージェ選挙」・ユニットを操作する十字軍の請負（`docs/v2-ideas.md` の評価で見送り）
- 画像は仮のもの（`docs/graphics-list.md` の X）

#### オーストリアとマリア・テレジア（2026-12-24 に決定。数値は仮）

- ユーザーの問い: 指導者はマリア・テレジアだと思うが、政略結婚の仕組みを Civ4 に落とし込めるか、未使用の XML から逆算して作るか。→ 両方を使った。文明の志向は新しいタグ `Marriage`、指導者の能力は誰も使っていなかった `TraitGain/OnFriendly`
- ユーザーの決定:
  - 継承は「満期の 1 都市」と「断絶」の両方
  - テレジアの能力は「国母」
  - フサールとコーヒーハウスは、案のとおり
- Civ5 のオーストリアとの違い: Civ4 には都市国家がなく、都市を金で買うのはダレイオスと重なるので、「時間と友好で都市を継ぐ」形にした。都市が戦わずに手に入る能力はダレイオス・ダンドロ・エカチェリーナに続くが、「断絶」はこの文明だけのもの
- 組み合わせ: 婚姻の態度 +2 が「親密」への近道になり、国母の基本志向につながる。征服で志向を奪うクビライと対になる
- 次は Claude の案（ユーザーの確認待ち）:
  - 基本志向は組織・防衛（パチャクティと同じ組。空いている組は海洋との 3 つだけで、内陸の国に合わない）
  - 初期技術は農業・採鉱。色は `PLAYERCOLOR_DARK_INDIGO_AND_WHITE`（神聖ローマの諸侯のロンバルディアと同じ）
  - 都市名は 24。首都はウィーン。ウィーン・プラハ・ザルツブルク・インスブルック・ブリュッセル・オルミュッツ・トリエントは、神聖ローマとも共通（先に建てたほうが使う）
  - AI の性格はヴィクトリアの複製で、基本の態度 +1、取引で出す金の上限 10%、好きな社会制度は世襲制、フレーバーは文化 5・成長 2
  - 相手の都市が 3 つ以上のときだけ婚姻でき、継承した都市に守備のユニットが 1 体付く
  - 相手が人間のときは、断絶は起きない（満期の 1 都市は渡る）
  - 技術の条件は付けていない。早すぎるようなら、世襲制の技術（君主政治）などのあとに持たせる
- 婚姻の細かい決まりは `docs/tags/trait-diplomacy.md` の `Marriage`
- 強さを変えるところ: `iTurns`、`iMaxCities`、`bExtinction`、`AttitudeThreshold`、`iAttitudeChange`
- 遊び方: 早くから隣人と仲良くし、結べる相手と順に婚姻を結ぶ。強い国に狙われている弱い国は、断絶の見込みがあるので特によい相手。友好を保って親密まで上げれば、基本志向も集まる
- フサール: 騎兵隊の代わり。移動力 3（2）、撤退率 40%（30%）。戦闘力 15 は同じ
- コーヒーハウス: 雑貨商の代わり。幸福 +1、偉人の出現率 +25%。金 +25% と資源の衛生は同じ
- 史実の根拠: 1515 年のウィーンの二重の婚約と、1526 年のモハーチの戦いで子のないハンガリー王が戦死したあとの継承。「汝は結婚せよ」の詩は作者不明で、知られている記録は 17 世紀の後半。テレジアは 1740 年に相続、1741 年にプレスブルクで貴族に助けを求め、1756 年にフランスと同盟、子は 16 人、1774 年に学校令。ハディクのベルリン襲撃は 1757 年 10 月（身代金の額は資料で違うので書かない）。最古のコーヒーハウスの許可は 1685 年で、コルシツキーの話は伝説
- 採用しなかった案:
  - テレジア「啓蒙の国母」（余剰の幸福が金と研究になる。`HappyCommercePercents`）、「外交革命」（AI の恨みを帳消しにする）
  - 前のブレストの「動く宮廷」・ルドルフ2世の「錬金術の宮廷」
  - ブレストの継承（50 ターンで都市の 3 分の 1、拒むと世界中から態度 -2）。1 回で渡る都市が多すぎるので、1 つと断絶に分けた
- 画像は仮のもの（`docs/graphics-list.md` の Y）

#### エンリケ航海王子（2026-12-24 に決定。数値は仮）

- ポルトガルの 2 人目の指導者。固有のユニットと建造物（キャラック・フェイトリア）、文明の志向（大航海時代）はそのまま
- ユーザーの決定: 3 つの案から「岬の向こう」を採用。数値と、基本志向の宗教・海洋も案のとおり
- 文明の志向「大航海時代」（海外の陸地を初めて見ると金と研究）と重ならないように、陸地ではなく「首都からの距離」を数える。ジョアン2世は斥候と条約、エンリケは船
- 距離は地図の最大距離に対する %。標準の地図（最大 72 タイル）では 11・18・26・36 タイル（% は切り捨てなので、実際に届くのはこの値に切り上げたタイル）
- 段階の能力は、岬ごとの子の志向 4 つ（`TRAIT_CAPE_*`）で持たせる。指導者の画面では親の志向だけが見えるので、能力は親の `Help` に書いた。子の数値を変えたら、`Help` と `Message` も直す
- 次は Claude の案（ユーザーの確認待ち）:
  - 好きな社会制度は宗教の組織化（キリスト騎士団の総長）、フレーバーは科学 5・宗教 2
  - AI の性格はジョアン2世の複製（`UNITAI_EXPLORE_SEA` +100 で、海をよく探検する）。AI 用の特別なコードはない。AI の船は探検・交易・輸送で動くので、段階は自然に進む
  - 船は海のユニットなら何でもよい（作業船も）。輸送中のユニットは数えない
  - 首都が移っても、記録と能力は残る
- 強さを変えるところ: 4 つの `iVoyagePercent`、`iDistantTradeRouteModifier`、`iSeaMovesChange`
- 遊び方: 作業船やガレー船で沿岸をたどって 15% に届かせ、光学を早く取る。キャラベルで 25%・35% と進み、キャラックの時代に喜望峰。海の狭い地図や、大陸の奥の首都では弱い
- 史実の根拠: 1394 年生まれ、1415 年セウタ攻略、1420 年キリスト騎士団の総長、1434 年ジル・エアネスがボジャドール岬を通過、1437 年タンジェで敗北（弟フェルナンドが人質になり獄死）、1441 年ブランコ岬、1444 年ごろヴェルデ岬、1460 年サグレスで死去。喜望峰は死後の 1488 年。本人は探検の航海に出ていない。サグレスの航海学校は伝説とされるので、能力にしない
- 1444 年 8 月のラゴスでの奴隷の競売にエンリケが立ち会ったことは、ペディアの文章に書いた。奴隷貿易は能力にしない
- 採用しなかった案: 「サグレスの学校」「アルギンの商館」「ギニア貿易の独占」
- 画像は仮のもの（`docs/graphics-list.md` の Z）

#### カルロス1世／カール5世（2026-12-24 に決定。数値は仮）

- スペインの 2 人目の指導者。固有のユニットと建造物（コンキスタドール・シタデル）、文明の志向（新世界探検）はそのまま
- ユーザーの指示: 基本志向はない。代わりにスペインと神聖ローマの 2 つの文明を兼任する。人間は、カルロス1世（スペイン）として遊んだあと、カール5世（神聖ローマ）として遊び、そのあとでほかの AI が動く。2 つの文明の間で戦争はできない。金・研究・資源は、つながっていれば共通
- ユーザーの決定: 参加はスペインの最初の都市。研究のコストは、普通のチームと同じ 1.5 倍。カール5世の神聖ローマにも諸侯が付く（同君連合は指導者の能力で、文明の能力とは別なので、互いに打ち消さない）
- 3 つの文明が近くに並ぶ: スペイン、6～10 タイル先の神聖ローマ、その 5 タイル以内の諸侯（神聖ローマが最初の都市を建てたときに参加する属国）。空きの枠を 2 つ使う。1 つしかなければ諸侯は来ない
- カール5世も、神聖ローマの指導者として選べる（2026-12-26、ユーザーの指示）。選ぶと、逆にカルロス1世のスペインが参加する。カルロス1世を選んだときは、シャルルマーニュやフリードリヒ2世の神聖ローマがいても、別の神聖ローマとして参加する。相手の指導者がすでにゲームにいるとき（AI が引いたとき）は、その文明の別の指導者が参加する
- 神聖ローマが主のときは、諸侯が先に付き、そのあとスペインが参加する（諸侯が 2 つの文明の属国になるかはゲームで確かめる）
- 国庫は 2 つのまま。つながっている間は合計を使え、支払いは自分の国庫が先。研究は、つながっていなくても共同（同じチームのため）
- 次は Claude の案（ユーザーの確認待ち）:
  - ホットシートとネットワークのゲームでは、カール5世を AI が動かす（永久同盟の AI になる）。カルロス1世が AI のときも同じ
  - AI からの会話は、カルロス1世の画面に来る。カール5世の手番に、こちらから AI に話しかけることはできる
  - どちらかが滅んでも、残ったほうで続けられる
  - 好きな社会制度は 2 人とも世襲（相続で手に入れた帝国）。フレーバーは軍事 5・宗教 2。AI の性格・絵・外交の音楽はシャルルマーニュの複製
  - カール5世にもカルロス1世と同じく基本志向はなく、固有の志向の同君連合だけを持つ（2026-12-26 から。それまでは志向なし）
- 強さを変えるところ: `iRange`・`iMinRange`（開始位置の近さ）、`bShareGold`・`bShareBonuses`。弱すぎるときは、研究のコストを `FoundingVassal/bTechCostMember` のように数えない形にする案がある（DLL の追加が要る）
- 遊び方: まず 2 つの首都を道でつなぐ。片方を金、もう片方をユニットに寄せて、国庫でまとめて使う。コンキスタドールとランツクネヒトを同じ戦争に出せる。文化の境界が 2 つの文明で押し合うので、都市の間隔を空ける
- ゲームで確かめること（`docs/test-data.md` の `TRAIT_TEST_PERSONAL_UNION` と同じ）: 手番の切り替え、2 つ目の手番でのセーブと読み込み、AI からの会話、神聖ローマのポップアップ、国庫と資源の共有。もし 2 つの手番がゲームでうまく動かなければ、`bPlayBoth` を 0 にする（カール5世は AI の永久同盟になる）
- 史実の根拠: 1500 年 2 月 24 日ヘント生まれ、1516 年カスティーリャとアラゴンの王、標語「プルス・ウルトラ」（1516 年、ルイジ・マルリアーノの勧め）、1519 年の皇帝選挙でフランソワ1世に勝つ（資金はフッガー家）、1520～21 年コムネロスの反乱とビリャラールの戦い、1521 年ヴォルムスの帝国議会、1525 年パヴィア、1555 年アウクスブルクの和議、1556 年にスペインを息子フェリペ、帝国を弟フェルディナントに譲る、1558 年 9 月 21 日ユステで死去
- 「神にはスペイン語、馬にはドイツ語で話す」の言葉は、出どころが確かめられず、形も本によって違うので、使わない
- 画像は仮のもの（`docs/graphics-list.md` の AA）

#### フェリペ2世（2026-12-24 に決定。数値は仮）

- スペインの 3 人目の指導者。固有のユニットと建造物（コンキスタドール・シタデル）、文明の志向（新世界探検）はそのまま
- ユーザーの決定: 3 つの案から「世界では足りない」を採用。数値と、基本志向の帝国主義・海洋も案のとおり。開拓者を選んだときに、12 に分けた東西の区画を縞模様で見せる
- 名前は、フェリペ2世の標語 *Non sufficit orbis*（世界では足りない）から。「日の沈まぬ帝国」はイギリスの文明の志向が使っている
- 標準の地図（幅 84）では 1 つの時間帯が 7 タイル。1 つの大陸で 3～4 つ（首都 +15～20%）、海外に広げて 6～8 つ（+30～40%）、全部で +60%。文明の志向（海外の都市の人口、灯台と港）が、海を越えた都市の立ち上がりを助ける
- 縞模様: 開拓者か、開拓者を乗せた船を選んでいる間だけ。自分の都市がない時間帯は黄、ある時間帯は緑で、1 つおきに濃い。タイルの説明にも「時間帯7（まだ自分の都市がない）」と出る（この能力を持つプレイヤーだけ）
- 次は Claude の案（ユーザーの確認待ち）:
  - 陸のない時間帯（パンゲアの外の海など）は、残りすべてに都市を持てば数に入り、黄金時代に届く。首都の % には入らない
  - 征服や取引で得た都市は、そのターンの終わりまで持っていれば数える
  - 好きな社会制度は官僚制（首都の生産と商業を増やすので、能力と合う）、フレーバーは宗教 5・金 2
  - AI の性格と外交の音楽はイサベル1世の複製（`UNITAI_ATTACK_SEA` +100 で軍艦を多く作る。無敵艦隊）。都市を破壊しない（`iRazeCityProb` 0）。絵はポルトガルのジョアン2世の流用
  - AI は、自分の都市がない時間帯の候補地を少し優先する
- 強さを変えるところ: `YieldModifiers`、`iNumZones`（減らすと 1 つが広くなり、全部に届きやすい）
- 遊び方: 大陸の東西の端に早く都市を置き、縞を見ながら 1 つの時間帯に 1 つずつ。南北に並べた都市は増えない。官僚制と、首都のアカデミーや製鉄所を重ねる。首都を失うと、すべての % を新しい首都で受け直す
- 史実の根拠: 1527 年 5 月 21 日バリャドリード生まれ、1556 年 1 月 16 日スペイン王、1559 年に帰国して以後は半島を離れない、1561 年マドリードに宮廷、1563～84 年エル・エスコリアル、1571 年 6 月 24 日マニラの建設（レガスピ）と 10 月のレパントの海戦、1581 年 4 月 16 日トマールでポルトガル王、1588 年の無敵艦隊、1598 年 9 月 13 日エル・エスコリアルで死去。フィリピンの名は、王子だった 1543 年ごろにビリャロボスが付けた。国庫の支払い停止は 1557・1560・1575・1596 年とされる（本により違うので、ペディアには「何度も」とだけ書いた）。標語の入ったメダルは 1583 年とされる
- 採用しなかった案: 「宝物船団」（海外の都市から銀を積んだ船が首都まで自動で航海し、着けば金になる）、「テルシオの接舷」（船の戦闘力が、乗せている陸上ユニット 1 体につき +10%）
- 画像は仮のもの（`docs/graphics-list.md` の AB）

#### 五賢帝（2026-12-24 に決定。数値は仮）

- ローマの 3 人目の指導者。選べるのはネルウァだけで、あとの 4 人はゲームの途中で、固有プロジェクトの完成によって交代する。固有のユニットと建造物（プラエトリアン・公共広場）、文明の志向（アッピア街道）はそのまま
- ユーザーの決定（2026-12-10）: 基本志向は交代しても残って 1 つずつ増え（ネルウァは 1 つ、マルクスは 5 つ）、固有志向は入れ替わる。プロジェクトの解禁は時代。長い水道橋はハドリアヌスから後の 3 人が持つ
- ユーザーの決定（2026-12-24）: 5 人の固有志向と、ハドリアヌスの国境の壁を採用。マルクスで終わり（コンモドゥスは作らない）

| 皇帝 | 解禁 | 足す基本志向 | 固有志向 | 交代の費用 |
|---|---|---|---|---|
| ネルウァ | 開始時 | 拡張 | アリメンタ | — |
| トラヤヌス | 古典 | 攻撃 | 最大版図 | 250 |
| ハドリアヌス | 中世 | 防衛 | ハドリアヌスの長城・水道 | 450 |
| アントニヌス・ピウス | ルネサンス | 金融 | 満ちた国庫・水道 | 750 |
| マルクス・アウレリウス | 工業化 | 哲学 | 自省録・水道 | 1150 |

- 交代は損得のある選択: 前の皇帝の固有志向はなくなる。小さい都市を育て終えてからトラヤヌス、征服を済ませてからハドリアヌス、国境が落ち着いてからアントニヌス、国庫をためてから戦争の時代のマルクス
- 後の時代から始めたとき、解禁の条件は「その時代から」なので、続けて交代できる（1 人ずつ、プロジェクトの費用は払う）
- 強さ: ほかの指導者は最初から基本志向 2 つ。ネルウァは 1 つなので序盤は弱く、中世で並び、ルネサンスから追い越す
- 次は Claude の案（ユーザーの確認待ち）:
  - 足す基本志向の順番（拡張 → 攻撃 → 防衛 → 金融 → 哲学）と、プロジェクトの費用
  - 好きな社会制度: 代議制（ネルウァ。元老院が選んだ皇帝）、主従制（トラヤヌス）、官僚制（ハドリアヌス）、自由市場（アントニヌス）、表現の自由（マルクス。『自省録』の 1 巻 14 に、臣下の自由と平等な発言を重んじる王政への賛同がある）
  - AI の性格: トラヤヌスはユリウス・カエサル、ほかはアウグストゥスの複製で、戦争の好みを変えた（アントニヌスが一番平和的）。外交の音楽はローマの曲。AI は `iAIWeight` 100 で、解禁されると交代する
  - 絵は流用（ネルウァはアウグストゥス、トラヤヌスはユリウス・カエサル、ハドリアヌスはペリクレス、アントニヌスはユスティニアヌス1世、マルクスはシャルルマーニュ）。交代が見て分かるように、全員違う顔にした
- ゲームオプション「指導者と文明の自由な組み合わせ」で後の 4 人を選ぶと、ネルウァで始まる（`StartLeader`）
- 強さを変えるところ: 食料 2 と人口 5、首都の生産力 100、門の間隔 4、利子の 5% と最大 50、プロジェクトの費用
- 史実の根拠: ネルウァは 96 年 9 月に即位、97 年 10 月にトラヤヌスを養子、98 年 1 月に死去。アリメンタは、ネルウァが始めたと書くのは後の時代の要約史だけで、碑文（ウェレイアなど）はトラヤヌスの時代のもの（ペディアには「後の時代の著者は」と書いた）。ダキア戦争は 101～102 年と 105～106 年、広場は 112 年、円柱は 113 年。長城は 122 年から。アテネの水道は 140 年にアントニヌスが完成させた。アントニヌスの最期の合言葉「平静」（aequanimitas）と、マルクスの宮殿の競売は『ローマ皇帝群像』による。マルクスは養子になった時 16 歳
- ゲームで確かめること: 交代した時に、得点表・外交の画面・情報の画面の名前と顔が替わるか（`docs/test-data.md` の `LEADER_TEST_SUCCESSION_1` で先に見る）。国境の壁の見やすさ
- 画像は仮のもの（`docs/graphics-list.md` の AC）

#### ミノアとミノス（2026-12-24 に決定。数値は仮）

- 迷宮の仕組み（`raiseLabyrinth`）は 2026-12-13 に「ミノア文明の案」として作ってあった。文明の本体を足して仕上げた
- ユーザーの決定:
  - 文明の志向は「宮殿の倉」（新しいタグ `FoodSharing`）。余った食料は普段は 30%、次の市民が怒る都市からは 100%
  - ミノスの能力は、迷宮に「貢ぎ物」（新しいタグ `PeaceTribute`）を足す
  - 固有ユニットのクレタ弓兵と、固有の建造物の牛跳びの中庭は、案のとおり
- 組み合わせ: 迷宮で攻め手の軍をすり減らして優勢にし、講和で貢ぎ物を取る。貢ぎ物で増えた首都の余った食料が、倉を通って小さい都市に回る
- 倉の食料は移るだけで、増えない。都市の数が多く、大きさに差があるほど効く。1 都市だけのときと、交易網につながっていない都市には効かない
- 幸福の限界に達した都市は、もう成長しない食料の供給地になる。BtS の AI と市民の自動配置は、限界の都市で食料を作るのをやめてしまうので（ユーザーの指摘）、受け取れる都市がある間は食料を生産力と同じ価値で数えるようにした
- 迷宮は宣戦された側のときだけ。貢ぎ物は、自分から始めた戦争でも、優勢なら取れる
- 2026-12-29、ユーザーの要望: 迷宮の壁とハドリアヌスの長城は、公開する版で最初から長城の絵で描く。`Trait_Workshop_Civs.ini` を `ModularLoading = 1` にした（それまでの既定は橙の線）。枠組みの Mod は、壁を建てる志向がないので 0 のまま。仕組みは `docs/tags/trait-hooks.md` の `raiseLabyrinth`
- 次は Claude の案（ユーザーの確認待ち）:
  - 基本志向は防衛・海洋（海洋との組で最後に残っていたもの）
  - 初期技術は漁業・神秘主義。`iStartBiasCoastal` 100（海沿いで始まりやすい。ポルトガルやカルタゴと同じ）。色は `PLAYERCOLOR_CYAN_AND_GRAY`（神聖ローマの諸侯のネウストリアと同じ）
  - 都市名は 24。首都はクノッソスで、ギリシャとも共通（先に建てたほうが使う）
  - 名前は「ミノアの海の王国」（英語は Minoan Thalassocracy）、短い名前は「ミノア」
  - AI の性格はペリクレスの複製で、基本の態度 0、戦争を少し好み、講和に応じやすい（`iMakePeaceRand` 30。優勢のうちに講和して貢ぎ物を取るため）。好きな社会制度は世襲制、フレーバーは成長 5・文化 2
- クレタ弓兵: 弓兵の代わり。先制攻撃 2（1）、昇進「クレタの弓」で自国の領土の戦闘力 +25%。戦闘力 3 と費用 25 は同じ。昇進は格上げしても残る。防衛志向の教練Ⅰと都市駐留Ⅰも付く
- 牛跳びの中庭: コロシアムの代わり。幸福 +2（+1）、文化 +2（1000 年で倍になる、BtS の文化の決まり）。文化スライダーの幸福は同じ
- 強さを変えるところ: `FoodSharing` の 2 つの数値、`PeaceTribute` の 4 つの数値、`raiseLabyrinth` の 25 と 6
- 史実と伝説の根拠: 「ミノア」はエヴァンズが伝説の王から付けた名前で、本人たちの名前は分からない。最初に海軍を持った人物としてのミノスは、トゥキュディデス 1.4。アンドロゲオスの死と戦争のあと、九年ごとに若者 7 人と乙女 7 人の貢ぎ物、三度目にテセウスが来た話は、プルタルコス「テセウス伝」15〜17。
  宮殿が作物を集めて配り直したという「再分配の経済」は教科書の説明で、どこまでかは議論がある。クレタの弓兵が有名なのは、宮殿の時代よりずっと後（『イリアス』23 巻のメリオネス、クセノポン、アレクサンドロス、カエサル）。牛跳びを中庭でしたかどうかも分からない。ペディアには、どれも分からないことは分からないと書いた
- 採用しなかった案:
  - テーラの予言（噴火で滅びるまで。AI に使えない）
  - 両刃の斧（ラブリュス）の戦士。宗教の道具なので、ユニットにしない
- 画像は仮のもの（`docs/graphics-list.md` の AD）

#### マウイ（2026-12-24 に決定。数値は仮）

- ハワイの 2 人目の指導者。固有のユニットと建造物（双胴カヌー・養魚池）、文明の志向（星の航海術）はそのまま
- ユーザーの案: 遠洋に都市を建てられる。遠洋か沿岸にしか都市を建てられない。都市を建てると、海に資源が 2 つ湧く
- ユーザーの決定:
  - 遠洋の都市は「島の形」。タイルが島になってから、ふつうの沿岸の都市が建つ。水のタイルの都市にすると、海に面していない扱いになって、船も養魚池も作れない
  - 近海のタイルには建てられない。陸では、海に面したタイルだけ
  - 資源は 2 つで、そのうち 1 つには漁船が付く
  - 基本志向は創造・海洋
- 組み合わせ: 外洋の食料 +1（星の航海術）で人口が伸び、湧いた魚・蟹・貝が養魚池の食料になる。島の都市はどれも別の大陸なので、交易路の収入が増える。創造志向の文化で、離れた島の都市圏もすぐに広がる。双胴カヌーは外洋に入れるので、最初のターンから建てられる
- 弱いところ: 生産力。島のまわりは水ばかりで、丘陵は都市のタイルだけ。世界遺産と軍には、沿岸の陸の都市も要る。漁船は略奪される
- 内陸の都市は、征服・取引・寝返りで得たものなら持てる。資源は湧かない（自分で建てた都市だけ）
- 都市どうしの距離は、外洋ではどの大陸の都市からも空ける（島はどれも別の大陸なので、BtS の決まりのままでは 2 タイルおきに詰め込める）
- 資源は、その都市の都市圏の水のタイルに置く。足りる空きがなければ、置けた分だけ
- 地域（新世界・海外）はゲームの始めに決まるので、島は「海外の都市」に入らない
- AI は、自分の都市から 8 タイル以内の外洋も都市の候補地に入れて、船で開拓者を運ぶ。最初の都市は、まず陸の沿岸を探し、10 ターンたっても見つからなければ外洋に建てる
- 次は Claude の案（ユーザーの確認待ち）:
  - 名前「神の釣り針」（英語は Fishhook of the Gods）
  - AI の性格はカメハメハ1世の複製（`UNITAI_EXPLORE_SEA` +100 で海をよく探検する）で、少し平和を好み、諜報を多く使う（いたずら者なので）。好きな社会制度は自由市場（島どうしの交易）、フレーバーは成長 5・文化 2
- 強さを変えるところ: `addCityBonuses` の資源の数（2）と漁船の数（1）、`IslandTerrain`、`bIslandHills`（丘陵をやめると、都市のタイルの生産力と防御が下がる）
- 遊び方: 最初の開拓者は、海に面したよい陸か、海の資源が多い外洋へ。あとは開拓者を双胴カヌーに乗せて、島を並べていく。海の広い地図ほど強く、パンゲアでは陸の沿岸が早く埋まるので、外洋が逃げ道になる
- 伝説の根拠: 釣り針の名前マナイアカラニ、ハナで針を下ろすと陸が上がってきたこと、兄の一人が振り向いて糸が切れ、陸が島になって並んだことは、ウェスタヴェルト『マウイの伝説』（1910 年）の 2 章。太陽を縄で捕らえた話はハレアカラ国立公園の説明にもある。実在の王ではないので、ペディアには伝説だと分かるように書いた
- 以前の候補「マナの島」（`docs/planning/brainstorm/new-civs-rulebreakers.md`）は、島を作るところがこれと重なる
- 画像は仮のもの（`docs/graphics-list.md` の AE）

#### 日本の北条時宗（2026-12-24 に決定。数値は仮）

- 日本の 3 人目の指導者。文明の志向（武士道・石高制）と固有のユニット・建造物はそのまま
- ユーザーの案（2026-12-15）: 時宗と同盟した「神風」が、宣戦した相手のそばに台風を起こす。詳しくは `docs/v2-ideas.md` の「北条時宗（日本）: 神風」
- ユーザーの決定:
  - 台風は時宗のユニットで、動かすのは AI（FFH2 の昇進 `bAIControl`）。蛮族の文明を複数にする案は、プレイヤーの数を変えることになり、直す場所が多すぎるので見送り
  - 異国警固: 沿岸と近海での戦闘力 +15%。昇進で付ける（Civ6 の時宗の「神風」への敬意）
  - 台風は 1 つの戦争に 2 回まで、3 ターンで消える。毎ターン、隣の敵に平均 30 のダメージ
  - 基本志向は宗教・組織。徳川家康（防衛・攻撃）、豊臣秀吉（カリスマ・創造）と重ならない
- 採らなかった案: 海岸の防塁（元寇防塁）、敵味方の弔い（怨親平等）
- 出る条件: 宣戦「された」戦争だけ。自分から攻めた戦争では、台風は助けない。防衛協定や属国の戦争も、仕掛けられたものなら入る
- 台風: 戦闘力 100、移動力 4 の艦船。防御だけで、どの国の海にも入れる。敵の船はそのタイルを通れない。攻撃は呪文「暴風」で、海の船にも海岸の陸のユニットにも当たる。船が沈めば積み荷も沈む
- 3 ターンで 1 隻に平均 90 のダメージなので、逃げなければほぼ沈む。逃げれば上陸が遅れる
- 次は Claude の案（ユーザーの確認待ち）:
  - 敵の艦隊は、積み荷も入れて 3 ユニット以上のときだけ（1 隻の偵察の船で、2 回の台風を使い切らないように）
  - 名前: 台風（Typhoon）、呪文「暴風」（Gale）、台風の昇進「荒ぶる風」（Raging Wind）、異国警固の英語は Coastal Guard、志向の英語は Divine Wind（Kamikaze は特攻の意味が強いので）
  - AI の性格は豊臣秀吉の複製から、戦争を仕掛けにくくした（国を守る執権）。攻められると長く話し合いに応じない（12 ターン。使者を処刑した）。ユニットを多めに作り、海の守りを好む。好きな社会制度は封臣制（御家人）、好きな宗教は仏教、フレーバーは軍事 5・宗教 2
- 知っておくこと: 台風と同じタイルに自分の船を入れると、台風が代わりに防御する。命令できないので、狙ってはできない
- 強さを変えるところ: `summonAtEnemyFleet` の数（ターン数・回数・ユニット数）、`SPELL_TYPHOON` の `iDamage`、`PROMOTION_COASTAL_GUARD` の `iCoastal`
- 遊び方: 海岸の都市を固め、上陸の前に沖で敵を傷つける。台風で弱った船を、近海で +15% の自分の船が沈める。大陸の真ん中では神風が働かない（異国警固も内陸では付かない）ので、海の多い地図の指導者
- 史実: 執権は 1268 年から 1284 年。文永の役（1274）・使者の処刑（1275）・異国警固番役と石の防塁・弘安の役（1281）・円覚寺（1282、開山は無学祖元）
- 台風の 3D は FfH2 の Air Elemental（ユーザーの案。2026-12-25）。腕のある精霊なので、模型の中のテクスチャの腕の部分を透明にして、白い渦だけにした。大きさ（`fScale` 0.45、FfH2 は 0.25）はゲームで見て決める
- ほかの画像は仮のもの（`docs/graphics-list.md` の AF）

#### オランダのグロティウス（2026-12-25 に決定。数値は仮）

- オランダの 2 人目の指導者。文明の志向（東インド会社）と固有のユニット・建造物はそのまま。『海洋自由論』は、東インド会社によるポルトガル船の捕獲を弁護する仕事から生まれたので、文明の志向と史実でつながる
- もとの案は、2026-12-25 の志向のブレインストーミングの「国際法」。ユーザーが、オランダの指導者としてグロティウスを選んだ
- ユーザーの決定:
  - 可決された法は、議長を含む全員を縛り、誰も破れない。「破れるが制裁がある」「投票で背いた国は縛られない」の 2 案は採らなかった
  - 法は 9 つ。国籍を隠すことの禁止は、私掠船だけでなく、エリザベス1世の私掠船とフン族の偽装した騎兵にも効く
  - 国際会議は世界遺産「平和宮」で始まる。建てる条件は存在するすべての文明との遭遇で、前提技術はない
  - 正戦も入れる。宣戦するときと、AI に参戦を頼まれたときに、正戦かどうかが分かるようにする。戦闘ボーナスも付ける
- 正戦（最初から使える）: 大義は、防衛（相手が宣戦してきた）・回復（もと自分の都市を持っている）・懲罰（ほかの文明に宣戦し、その戦争が続いている）の 3 つ。細かい決まりは `docs/tags/trait-diplomacy.md` の `JustWar`
- 国際会議: 議長は平和宮のある都市の持ち主で、選挙はない。都市ごと奪えば議長も移り、平和宮がなくなると法はすべて失効する。法の一覧と AI の投票は `docs/tags/vote.md` の `VoteInfo/Law`。不戦条約だけ 75% の票が要る（ほかの法と廃止は 51%）
- 基本志向は哲学・海洋。フリードリヒ2世と同じ組（12 の基本志向の 66 組は、すべて誰かが使っている）
- 次は Claude の案（2026-12-25 にユーザーが了承）:
  - 名前: 志向「戦争と平和の法」（Law of War and Peace。主著の題名）、短縮名「国際法」、昇進「正戦」（Just War）
  - AI の性格はオラニエ公ヴィレム1世の複製から、平和を好み（`iBasePeaceWeight` 8）、宣戦しにくく（`iMaxWarRand` 200）、要求を断られても戦争にしない。正戦の相手は優先して狙う（`JustWar` の AI）。世界遺産を作りたがる（`iWonderConstructRand` 40）。好きな社会制度は自由市場（海洋自由論は交易の自由の本）、好きな宗教はキリスト教、フレーバーは科学 5・金 2
  - 平和宮: コスト 400（バチカン宮殿と同じ。国際連合は 1000）、3 チーム以上のゲームだけ、大科学者のポイント +2、文化 +4、緊急生産の費用は 4 倍。完成のムービーはない
- 強さを変えるところ: `PROMOTION_JUST_WAR` の `iJustWar`、`BUILDING_PEACE_PALACE` の `iCost`、`DIPLOVOTE_CONGRESS` の `iVoteInterval`（`CIV4VoteSourceInfos.xml`）、法ごとの `iPopulationThreshold`（`CIV4VoteInfo.xml`）
- 遊び方: 平和宮までは、大義のある相手を選んで戦う。ほかの文明に攻め込んだ国を討てば、戦闘力が上がり、誰にも嫌われない。会議が始まったら、自分の得意を残して相手の得意を禁じる。技術で先頭に立ってから発明の保護を通す、といった時機の判断が要る。不戦条約を通すと、自分の正戦もできなくなる
- 史実: 1583 年デルフト生まれ。『海洋自由論』（1609）、ルーフェスタイン城からの脱獄（1621）、『戦争と平和の法』（1625）、スウェーデンの駐仏大使（1635〜1645）、ロストックで死去（1645 年 8 月 28 日）。平和宮は、1913 年の同じ日にハーグで開かれた
- 画像は仮のもの（`docs/graphics-list.md` の AG）。平和宮の 3D はオックスフォード大学のモデル（中庭と塔があって、本物に近い）、ボタンは国際連合

#### ギリシャのフィリッポス2世（2026-12-25 に決定。数値は仮）

- ギリシャの 3 人目の指導者。文明の志向（アゴラ）と固有のユニット・建造物はそのまま。スペインのフェリペ2世が `LEADER_PHILIP_II` なので、Type は `LEADER_PHILIP_MACEDON`、英語名は Philip of Macedon にした
- もとの案は、2026-12-25 の志向のブレインストーミングの「黄金のロバ」（BtS の眠っている諜報任務）と「密集隊の正面」（ユニットの向き）
- ユーザーの決定:
  - どちらも採用。向きのほうは昇進にする（風来のシレンの「正面戦士」から。`master` の検証用の昇進の名前にした）
  - 2 つをフィリッポス2世にまとめる。志向が「黄金のロバ」、槍兵と長槍兵の昇進が「サリッサ」（2026-12-25 にファランクスも加えた）
- 都市買収: 費用は、標準の速度で 300 に、2 人目からの人口 1 ごとに +10%、都市を守るユニット 1 体ごとに +25%。BtS の費用の補正（距離、都市で待ったスパイの -50% など）もかかる。反乱は起きない。細かい決まりは `docs/tags/espionage.md` の `BuyCity`
- サリッサ: 正面は最後に動いた方向。戦闘のあとで攻撃した相手の方を向くので、囮で振り向かせてから背後を突ける。その場で向きを変える命令は、残りの移動力をすべて使う。細かい決まりは `docs/tags/promotion-combat.md` の `Facing`
- 基本志向は攻撃・金融。ラグナルと同じ組（12 の基本志向の 66 組は、すべて誰かが使っている）
- 次は Claude の案（2026-12-25 にユーザーが了承）:
  - 名前: 志向の英語は Golden Donkey、昇進の英語は Sarissa
  - AI の性格はアレクサンドロスの複製から、相手の弱みを待つ性格にした（`iMaxWarRand` 70、ほかの国と戦っている相手を狙う `iDogpileWarRand` 30）。諜報を重んじ（`iEspionageWeight` 150）、スパイと対抗ユニットを多めに作る。好きな社会制度は世襲制、フレーバーは金 5・軍事 2
  - サリッサは槍兵・長槍兵と、固有ユニットのファランクス（斧兵の代わり）に付ける（斧兵の枠に配るので、指導者の制限なしでほかの文明を選ぶと、その文明の斧兵の枠にも付く）
- 知っておくこと: 昇進はアップグレードしても残るので、長槍兵からライフル兵にしてもサリッサは効く
- 強さを変えるところ: `ESPIONAGEMISSION_BUY_CITY` の `iBuyCityCostFactor`・`iCostPerPopulation`・`iCostPerDefender`、`PROMOTION_SARISSA` の `iFrontPercent`・`iRearPercent`
- 遊び方: 開戦の前から諜報ポイントを貯め、スパイを都市に入れておく。軍を隣に進めたら、攻めるより安い都市を買う。守備隊は消えずに外へ出るので、そのあとの野戦は要る。槍兵は、敵の来る側を向けて止める。挟まれたら、どちらかに背を見せることになる
- 史実: 若いころテーバイの人質（前 368 年ごろから）、即位（前 359）、パンガイオンの金鉱（前 356）、オリュントスの陥落（前 348。指導者 2 人が買収されたと伝わる）、カイロネイアの戦い（前 338）、アイガイで暗殺（前 336）。黄金を積んだロバの話はプルタルコスの『王と将軍たちの名言集』にある
- 画像は仮のもの（`docs/graphics-list.md` の AH）

#### ヒッタイトとハットゥシリ3世（2026-12-25 に決定。数値は仮）

- 新しい文明。文明の志向「鉄の秘密」はユーザーの案（`docs/v2-ideas.md` の「ヒッタイト: 鉄の秘密」。2026-12-13 に仕様、2026-12-23 に `master` にタグ）
- ユーザーの決定:
  - 指導者はハットゥシリ3世。能力は「前提技術なしで防衛協定を結べる」と「ゲームオプション『永久同盟』を強制で有効にする」
  - 固有ユニット（三人乗り戦車）と固有の建造物（獅子の門）は Claude の案を了承
- カデシュ条約の最初の案は「あまりおもしろくない」ので採らなかった
- 次は Claude の案（2026-12-25 にユーザーが了承）:
  - 永久同盟を結ぶ技術（ファシズム・共産主義）は、要るままにする
  - 初期技術は採鉱・車輪、好きな社会制度は主従制、好きな宗教はなし（「千の神々」）、基本志向は宗教・カリスマ（ブレヌスと同じ組）
  - 色は黒と緑（空いた色はなく、遊べない文明のザクセンだけが使っている）。旗と声はシュメール、指導者の絵と外交の音楽はハンムラビ
  - AI の性格はハンムラビの複製から、防衛協定を申し出やすくし（`CONTACT_DEFENSIVE_PACT` の `iContactRand` 80 → 20）、態度が「不満はない」以上なら応じる（`ATTITUDE_CAUTIOUS`）。フレーバーは軍事 5・宗教 2
  - 都市名 16（首都はハットゥシャ）。小国と蛮族の都市名の一覧から、本体の `TXT_KEY_CITY_NAME_HITTITE` を外した
- 知っておくこと:
  - ヒッタイトが鉄器を研究しなければ、ほかの文明の割り増しは続く。鉄の斧兵・長槍兵は鉄器がなくても作れるので、研究を遅らせる遊び方ができる
  - 防衛協定は、どちらか片方が結べれば成立する（BtS の規則）。どちらも戦争していないことが条件なのも BtS のまま
  - 永久同盟のゲームオプションは全員に効く。「常に戦争」が有効なら何もしない。シナリオでは `PyOnGameStart` が呼ばれない
- 強さを変えるところ: `TRAIT_SECRET_OF_IRON` の `RivalTechCosts` の `iModifier`、`UNIT_HITTITE_CHARIOT` の `iCombat`・`iCost`、`BUILDING_HITTITE_LION_GATE` の `ObsoleteSafeCommerceChanges`
- 史実: 紀元前 17 世紀〜紀元前 1200 年ごろ、首都はハットゥシャ。ハットゥシリ3世は甥のウルヒ・テシュブから王位を奪い、紀元前 1259 年ごろラムセス2世と和平条約を結んだ。王妃はプドゥヘパ。鉄の独占は、今の研究では疑われている（ペディアにもそう書いた）
- 画像は仮のもの（`docs/graphics-list.md` の AI）

#### 世宗大王・ディードー・バシレイオス2世（2026-12-25 に決定。数値は仮）

- どれも、`master` に作ってあって誰も使っていなかった仕組みに、使い手を付けたもの。指導者が 1 人だけの文明の 2 人目。3 人とも Claude の案をユーザーが採用した（同じときの赤毛のエイリークは保留。`docs/v2-ideas.md` の「地図の端をつなぐ指導者」）
- 世宗大王（朝鮮）: 偉人を使い切るか、定住させて次の偉人を呼ぶか。哲学志向は、偉人率の上昇が定住の分にも掛かって膨らむので避けた。大軍事教官と大スパイも対象
- ディードー（カルタゴ）: 牛の皮 1 枚の土地をもらい、細く切って丘ごと囲んだ建国の伝説から。平時に他国の文化圏へ入るには相互通行が要る。周りのタイルは文化の強い方のもので、文化による離反も本体どおり
- バシレイオス2世（ビザンチン）: 兵士が農地を持つテマ制から、農場の隣で砦が稼ぐ形にした。商業なのは、テマが税の単位でもあったため
- 2026-12-28、ユーザーの決定: テマ制はビザンチンの文明の志向の 2 つ目にする（テマは彼の治世の約 300 年前からある制度）。バシレイオス2世の固有の能力は v4 以降で考える（出した案: 同じ相手との戦争が長いほど戦闘力が上がる「ブルガリア人殺し」、ほかの文明が国教を採用するとユニットが届くヴァリャーグ親衛隊）
- 次は、案になかったので Claude が決めた点（ユーザーの確認待ち）:
  - 砦は 1 つの都市圏に 1 つまで（`iMaxPerCity` 1）。商業が隣の農場の数だけ増えるので、並べると数学の時点で強すぎる。AI が砦だらけにするのも防ぐ。都市圏の外には何個でも造れる
  - `iAIWeight` は 200（産出 2 ぶんくらい）。AI は範囲の守りを評価しないので、これで都市ごとに 1 つ造らせる
  - 新しい都市の文化レベルは「未熟」（国境が 2 タイル先まで）
  - AI の性格: 世宗大王は王建の複製から穏やかにした（`iMaxWarRand` 200）。好きな社会制度は代議制（地税を改めるとき約 17 万人に賛否を聞いた）。ディードーはハンニバルの複製で、開拓者を多く作り（`UNITAI_SETTLE` +100）、相互通行を申し込みやすい。好きな社会制度は世襲制。バシレイオス2世はユスティニアヌス1世の複製で、近くの国への戦争を好み、好きな社会制度は官僚制
- AI: 世宗大王は偉人の定住の評価が実装済み。ディードーの AI は他国の文化圏を狙って都市を建てない（狙わせるには `master` に AI のコードが要る。後回し）
- 基本志向の組: 創造・勤労はルイ14世、金融・海洋はエンリコ・ダンドロ、攻撃・組織はハンムラビと同じ
- 強さを変えるところ: `TRAIT_HALL_OF_WORTHIES` の `iGreatPeoplePoints`、`TRAIT_HUNMINJEONGEUM` の `iCommerce`（20 = 0.2）、`TRAIT_OXHIDE` の `iNonMilitaryProductionModifier`・`NewCityCultureLevel`、`IMPROVEMENT_THEME_FORT` の `iRangeDefenseModifier`・`iHealRateChange`・`Yields`・`iMaxPerCity`・`iAIWeight`
- 画像は仮のもの（`docs/graphics-list.md` の AJ）。ディードーはハトシェプストの 3D で、音楽はハンニバル

#### イツコアトルとチナンパ（2026-12-25 に決定。数値は仮）

- ユーザーの案。ポルダーの仕組み（水の上の `bMakesPassable`）を、アステカの 2 人目の指導者に使った
- 産出（ユーザーが決めた数値）: 志向で湖の食料 +1・生産 +1、チナンパでさらに食料 +1・生産 +1。湖のタイルは合計で食料 4・生産 2・商業 2
- 漁業の「水上のタイルを使える」は、湖だけでなく海も（今あるタグが両方いっしょのため）
- 強制労働（`bForcedLabor`）はどの作業にも効くので、チナンパもすぐに完成し、残りの日数だけマセワリが動けなくなる。岸から順に、湖の真ん中まで造れる
- 次は、案になかったので Claude が決め、ユーザーが承認した点（2026-12-25）:
  - 志向の名前「湖上の都」（前の文明の志向 `TRAIT_CHINAMPA` が「チナンパ」の名前を持ち、データが残っているので分けた）
  - 開始位置のバイアスは湖 1 タイルごとに +30%（湖 3〜4 タイルで、ほかの文明の沿岸 +100% と同じくらい）
  - 作業時間は農場と同じ（500）
  - AI の性格: モンテスマの複製から穏やかにした（`iMaxWarRand` 100）。三都市同盟から、防衛協定と永久同盟を申し込みやすく、受けやすい。労働者と開拓者を多めに作る。好きな社会制度は封建制度（貢ぎ物で従わせた）
- 前の `TRAIT_CHINAMPA`（時代ごとの湖の商業 +1）は使わない。データは残す
- 基本志向の組（帝国主義・創造）は、エカチェリーナ2世と同じ
- 人間の労働者は、湖の隣のタイルからチナンパを作る（2026-12-26、ユーザーの要望。`bFromAdjacentPlot`）。湖には道路を建てられない
- 強さを変えるところ: `TRAIT_LAKE_CAPITAL` の `LakeYieldChanges`、`IMPROVEMENT_CHINAMPA` の `YieldChanges`、`BUILD_CHINAMPA` の `iTime`、アステカの `iStartBiasLake`
- 画像は仮のもの（`docs/graphics-list.md` の AK）。チナンパの見た目は漁船

#### ジウスドラとディルムンの岸（2026-12-25 に決定）

- ユーザーの案（地図の端をつなぐ、神話的な古代の指導者。持ち主だけが行き来できる）から。方法を決めた経緯は `docs/v2-ideas.md` の「地図の端をつなぐ指導者」、タグの仕様は `docs/tags/trait-territory.md`
- 国境・都市圏・交易網も端を越える（2026-12-26、ユーザーの指示。それまではユニットだけだった）
- 能力は 2 つだけ（ユーザーの決定）: 世界の果て（ユニットが端を越える）と、死の水の渡し（艦船が氷に入れる）。案にあった「新しい都市の人口 +1」と「首都からの距離による維持費 -50%」は入れない
- 端をまたぐ攻撃は許す。氷に入れるのは艦船だけで、陸のユニットは入れない（古代から歩いて極を越えられると強すぎるため）
- 2026-12-27、ユーザーの訂正: ジウスドラがいるゲームは、地図の東西南北を**全員に対して切り**、持ち主だけが越える（それまでは、普通の地図の東西は全員が越えられた）。持ち主以外の人間には、開始時に「このマップの東西南北はつながっていません」と知らせる
  - 指導者がランダムでジウスドラになった場合とシナリオは、開始の瞬間に切る（端をまたぐ大陸は分かれる）
  - ジウスドラの文明が滅んでも、切れたまま
  - 持ち主だけ、首都からの距離の維持費を端を越えて数える。大陸の区分（植民地の維持費）と交易の利益の距離は、端を越えない
- 2026-12-29、ユーザーの要望: 開始時の通知を、志向がゲームオプションを ON にしたとき（`forceGameOption`）と同じ形にした。「ジウスドラのディルムンの岸により、このマップの東西南北はつながっていません」を、緑のメッセージと「OK」のポップアップで出す（画面の上のメッセージだけでは見落とすため）
- 地図の北端と南端の海はすべて氷。ガレー船のように外洋に入れない船は、外洋の上の氷に入れないので、本格的に越えられるのは外洋に出られる船から
- AI: 船は端を越える目標も選ぶ。陸のユニットは、端の向こうを目標にしない。性格はギルガメッシュの複製から平和的にした（`iBasePeaceWeight` 8、`iMaxWarRand` 300）。海の探検の船と、開拓者を運ぶ船を多めに作り、地図を断らずに取引する。好きな社会制度は世襲制
- 基本志向の組（宗教・拡張）は、イサベルと同じ
- 根拠: シュメールの洪水物語（ニップルの粘土板）で、神官でもある王。洪水のあと、神々から永遠の命を与えられ、日の昇る地ディルムンに住んだ。「死の水」は『ギルガメシュ叙事詩』で、世界の果てに住む彼（ウトナピシュティム）のもとへ渡る海
- 画像は仮のもの（`docs/graphics-list.md` の AL）

#### インドネシアとガジャ・マダ（2026-12-25 に決定。数値は仮）

- 新しい文明。ユーザーの案（2026-12-15。Civ5 のインドネシアがモチーフ。`docs/v2-ideas.md` の「新文明: インドネシア」）
- ユーザーの決定:
  - 空輸（`iAirlift`）にマス数の制限を付け、外洋を越えられるかも判定する
  - 3 つの資源の名前はナツメグ・クローブ・シナモン
  - 資源は「離れた都市への自動の支給」と「インドネシアにしか見えない暦の資源として、熱帯付近に分布」の両方
  - ほかは Claude の案を了承
- 次は Claude の案（2026-12-25 にユーザーが了承。文明の細部は実装のときに Claude が選んだ）:
  - 空輸の距離は 10 マス、外洋を越える技術は天文学。支給は首都と別の陸地か、首都から 10 マス以上離れた沿岸の、最初の 3 都市に 2 つずつ
  - 本体の香辛料（`BONUS_SPICES`）はそのまま。3 つの資源は香辛料の複製で、緯度 25 度まで、置く順番はほかの資源の後（本体の資源の場所を取らない）。数は置けるタイル 20 につき 1 つ（2026-12-26 に 40 から変更。少なく感じるというユーザーの指摘。標準のマップでそれぞれ 6〜8 個の見込み。少なくとも 1 個）
  - 初期技術は漁業・神秘主義、好きな社会制度は主従制、好きな宗教はなし、基本志向は帝国主義・海洋（フェリペ2世と同じ組）
  - 色は暗い赤（空いた色がないので、ほかの文明と共用）。建物とユニットの絵・旗・声はクメール、指導者の絵と外交の音楽はスーリヤヴァルマン2世。開始位置は沿岸 +100%
  - AI の性格はスーリヤヴァルマン2世の複製で、開拓者を運ぶ船と上陸部隊の船を多めに作り、世界遺産はあまり作らない。フレーバーは成長 5・軍事 2
  - 都市名 18（首都はマジャパヒト）
- 知っておくこと:
  - 空輸で移したユニットは、BtS の空輸と同じく、そのターンは動けない。艦船は運べない。到着の都市に枠があれば、受け入れる数に制限はない
  - 支給の資源には技術も大規模農場も要らないが、地図の資源には暦と大規模農場が要る
  - ほかの文明は 3 つの資源を見ることも使うこともできないが、取引では受け取れる。志向を持つ文明がいないゲームでは、地図に置かれない
  - クリス剣士の昇進は、ユニットごとに 1 回。すべて持っていれば何も起きない。特別奇襲と行軍は、普通は後でしか取れない当たりの昇進
- 空輸は「海上輸送」の名前とガレオン船のボタンで表示する（2026-12-26、ユーザーの要望。`Airlift` の `Text`・`Button`）
- 強さを変えるところ: `TRAIT_NUSANTARA` の `Airlift/iRange`、`TRAIT_SPICE_ISLANDS` の `grantNextBonus` の数、3 つの資源の `iTilesPer`・`iMaxLatitude`、`UNIT_INDONESIA_KRIS` の昇進の一覧、`BUILDING_INDONESIA_CANDI` の `iGreatPeopleRateModifier`
- 史実: マジャパヒト王国は 1293 年にラデン・ウィジャヤが建て、14 世紀のハヤム・ウルク王と宰相ガジャ・マダのときが最盛期。ガジャ・マダは、ヌサンタラを従えるまで「パラパ」を口にしないと誓った（香辛料のこととする説が多いが、確かではない。ペディアにもそう書いた）。ナツメグはバンダ諸島、クローブはモルッカ諸島の北部だけの産物だった
- 画像は仮のもの（`docs/graphics-list.md` の AN）

#### 赤毛のエイリーク（2026-12-25 に決定。数値は仮）

- ヴァイキングの 2 人目。はじめは地図の端をつなぐ指導者の候補で、ユーザーの提案で、氷河と緑の島だけの指導者にした
- ユーザーの決定: ツンドラが草原に、氷土が平原になる。氷河は全ユニットが渡れる（ダメージなし）
- 基本志向は拡張・海洋（カメハメハ1世と同じ組）。氷河は、開拓者・労働者・作業船も渡れる
- 変わる地形は都市のタイルと周囲 1 マスだけ。丘・森・資源はそのまま残り、都市を失っても戻らない。占領した都市では変わらない
- 氷河の上に都市は建てられない。外洋に入れない船（ガレー船）は、外洋の上の氷河には入れない
- AI: 都市の場所を、変わった後の産出で選ぶ。性格はラグナルの複製から平和的にした（`iMaxWarRand` 200、`iRazeCityProb` 10）。海の探検の船と開拓者を運ぶ船を多めに作る。好きな社会制度は世襲制（ラグナルのまま）。フレーバーは成長 5・金 2
- BtS の偉人の名前に「赤毛のエリック」がいるが、そのまま残した
- 史実: 982 年ごろアイスランドを追放され、グリーンランドを探検して「良い名前なら人が来たがる」と名づけた。985 年か 986 年に 25 隻で移住し、14 隻が着いた。子のレイフは北アメリカに着いた
- 画像は仮のもの（`docs/graphics-list.md` の AM）

#### アッシリアとティグラト・ピレセル3世・アッシュールバニパル（2026-12-25 に決定。数値は仮）

- 新しい文明。文明の志向はユーザーの案（都市を占領すると、その文明の技術を得る。なければ、都市の人口・建造物・文化に比例した研究を得る。都市につき 1 回）
- ユーザーの決定:
  - エカル・マシャルティの効果は、建てた都市だけでなく、文明全体で加算する。今までの `iOccupationTimeModifier` は、何都市に建てても 1 回分なので、新しいタグ `iOccupationTimeModifierPerCity` を作った
  - ほかは Claude の案を了承
- 次は Claude の案（2026-12-25 にユーザーが了承。文明の細部は実装のときに Claude が選んだ）:
  - 志向は 1 つずつ: 文明に粘土板、ティグラト・ピレセル3世に占領、アッシュールバニパルに包囲
  - 技術は自分で選ぶ。小さな都市からも得られる（包囲で人口が減るので、下限を付けると相性が悪い）。蛮族の都市は研究だけ。焼き払っても得られる
  - 基本志向は、ティグラト・ピレセル3世が帝国主義・組織（カエサルと同じ組）、アッシュールバニパルが攻撃・哲学（アレクサンドロスと同じ組）
  - 初期技術は農業・狩猟（ペルシアと同じ）。好きな社会制度は、ティグラト・ピレセル3世が官僚制、アッシュールバニパルが世襲制。好きな宗教はなし
  - 色は金と黒（空いた色がないので、ブラジルと共用）。旗と声はバビロニア、絵と外交の音楽は、ティグラト・ピレセル3世がギルガメシュ、アッシュールバニパルがハンムラビ
  - AI の性格: ティグラト・ピレセル3世はギルガメシュの複製から、戦争と軍備を増やし、世界遺産を減らした。アッシュールバニパルはハンムラビの複製から、戦争と軍備を増やした。フレーバーは軍事 5・生産 2 と、科学 5・軍事 5
  - 都市名 23（首都はアッシュール）。アッシュール・ニネヴェ・ニムルド・アルベラの 4 つは、バビロニアの一覧から移した。小国と蛮族の都市名の一覧から、本体の `TXT_KEY_CITY_NAME_ASSYRIAN` を外した
- 知っておくこと:
  - 技術を選ぶ画面は、都市を残すか破壊するかを選ぶ画面とは別に出る
  - 自分が一度でも持った都市（取引や文化で手に入れた都市も）からは、何も得ない
  - 反乱の期間は、エカル・マシャルティを 10 都市に建てるとなくなる。陳腐化はしない（兵舎と同じ）
  - 攻城塔は戦闘の数値がカタパルトと同じ。副次的損害も与える
- 強さを変えるところ: `TRAIT_TABLET_SPOILS` の `Knowledge` の数値、`TRAIT_IMPERIAL_PROVINCES` の `iTurnsAfterPeace`・`iTurnsWithoutUnit`、`TRAIT_SIEGE_OF_BABYLON` の `Siege` の数値、`UNIT_ASSYRIA_SIEGE_TOWER` の `iBombardRate`、`BUILDING_ASSYRIA_EKAL_MASHARTI` の `iOccupationTimeModifierPerCity`
- 史実: ティグラト・ピレセル3世は紀元前 745〜727 年。征服した土地を州にして総督を置き、ダマスカスを 45 日間囲んで、周りの 591 の町を荒らした（年代記）。アッシュールバニパルは紀元前 669〜631 年ごろ。バビロンを包囲して紀元前 648 年に落とし（包囲は約 2 年とする資料が多い）、翌年、粘土板 1,469 枚が図書館に入った。シャマシュ・シュム・ウキンが炎の中で死んだという話は、ペディアでは「伝えられる」とした。ラキシュの斜路は、見つかっている唯一のアッシリアの攻城用の斜路
- 画像は仮のもの（`docs/graphics-list.md` の AQ）

#### メイヴ: クアルンゲの牛捕り（2026-12-25 に決定。数値は仮）

- ケルトの 3 人目の指導者（アルスター物語群のコノートの女王。神話の人物）。文明の志向（ドルイドの森）と固有のユニット・建造物はそのまま
- ユーザーの案: 追加ターンの代わりに、「回数制限のあるプロジェクトで、強制的にほかの全文明を無政府状態にして、全ユニットを移動不可にする」
- 題材: 女神マハの呪い。アルスターの戦士は、危機のたびに 5 日と 4 晩動けなくなり、それが 9 代続く。メイヴはその間に攻め込んだ。敵の戦士だけが動けないこと、何代も繰り返すことが、能力と時代ごとの回数に合う
- ユーザーの決定:
  - 回数は時代ごとに 1 回分たまる**ストック制**で、使わなかった分は持ち越す（`iStockPerEra` 1）。費用は 200 から始まり、使うたびに 50% ずつ上がる。上げ方は諸子百家と同じ（`iCostGrowthPercent` 50、複利）。最初の版（時代ごとに 1 回きり、費用 300）から同じ日に変えた
  - **属国と同じチームは止まらない。蛮族のユニットは止まる**
  - AI は戦争中だけ使う
  - 指導者はメイヴ、志向は「クアルンゲの牛捕り」、プロジェクトは「マハの呪い」、基本志向は金融・拡張（パカル2世と同じ組）、前提技術は多神教（Claude のおすすめをすべて採用）
- 見送った持ち主: マヤのハサウ・チャン・カウィール1世とワイェブ（「名もなき5日間」。一度作ったが、王と 5 日間の関連が薄いのでユーザーが取りやめた）、グレゴリウス13世の改暦（時代ごとに実行できるのが合わない）、テオティワカン「第五の太陽」。ほかの候補はペルセウス（メドゥーサの首）、ワイナミョイネン（カンテレ）、モーセ（暗闇の災い）
- 次は Claude が決めた: 短縮名「牛捕り」、AI の価値 100、好きな社会制度は主従制、欲しい資源は牛（`BonusPreferences` 200%）、フレーバーは金 5・軍事 2
- 2026-12-28 にユーザーが変えた: 止まるターンは固定の 1 ターンではなくゲーム速度で変え（普通で 2 ターン。`scaleBySpeed(2, 'Anarchy')` = 迅速 1・普通 2・優雅 3・マラソン 4）、メイヴと交戦中の文明は 2 倍。蛮族は 2 倍にしない（Claude が決めた）。太古の最初から 1 回分あるのは、もとの計算（開始の時代も数える）のとおりで、説明文に書き足した
- 止まるのは、相手の次の番から。止まった番の分だけ、メイヴだけが続けて動くことになる
- 費用は 200、300、450、675、1012、1518、2277。古代から始めると、ゲーム全体で多くても 7 回（合計 6432）。開始時代より前の分はない
- ストックは都市の数だけ同時に使える。同じターンに 2 つ完成させると 2 ターン、続くターンに 1 つずつ完成させても続けて止まる（止まるターンは足し算。Claude が決めた）
- 無政府状態は宗教志向の文明にも起きる。老子が定住した都市は、無政府状態でも働く（老子の効果のまま）
- AI: 性格はブーディカの複製から、豊かで貢ぎ物をよく要求する指導者にした（`CONTACT_DEMAND_TRIBUTE` 1000 → 100、断られたときの不意打ち `iDemandRebukedSneakProb` 60、`iMaxGoldTradePercent` 20、`iBetterRankDifferenceAttitudeChange` -1）。戦争中に作り始めて、完成する前に和平すると、平時に完成することはある
- 画像は仮のもの（`docs/graphics-list.md` の AP）

#### 織田信長: 比叡山焼き討ち（2026-12-25 に決定。数値は仮）

- 日本の 4 人目の指導者。文明の志向（武士道・石高制）と固有のユニット・建造物はそのまま。同じときに出した平清盛の案は、日本の指導者が多すぎるので、ユーザーが見送った
- ユーザーの案（`docs/v2-ideas.md` の「信長: 宗教を世界から消す」）: 信長は宗教を採用できない。聖都を侵略したら、その宗教をゲームから抹消し、関連の施設と宣教師も壊す。バチカンがその宗教なら、世界遺産のバチカンも壊す（文明は滅ぼさない）
- ユーザーの決定（Claude のおすすめをすべて採用）:
  - 征服したとき、人間はポップアップで選ぶ。AI は必ず消す
  - 固有プロジェクトは、聖都だけで作れる。その都市が聖都の宗教をすべて消す
  - 代償は、国教を消された文明の態度 -3（消えない）と 1 ターンの無政府状態。信長の都市に不満は付けない（前の案の「20 ターンの不満」は採らない）
  - ほかの文明が建てた使徒宮殿も、消した宗教のものなら壊す。ほかの世界遺産は残す
  - 破壊した宗教の建造物 1 つにつき金 +10（世界中の分。ゲーム速度による）
  - 基本志向は攻撃・金融（ラグナル・フィリッポス2世と同じ組）。楽市楽座は金融志向で表す
- 次は Claude が決めた: 名前（志向「比叡山焼き討ち」、プロジェクト「聖都焼き討ち」）、プロジェクトの費用 100・前提技術なし・何度でも、AI の重み 30
- 同じチーム・属国・自分の都市の宗教も、区別なく消える。自分の都市の寺院の幸福と文化も失う
- 国教を持てないので、組織宗教・神権政治などの国教の効果と、使徒宮殿の正会員・建設は使えない。平和主義も効かない。宗教の自由は使える
- AI: 性格は徳川家康の複製から、攻撃的で、外とは取引をする指導者にした（`iMaxWarRand` 50、相互通行に応じやすい、技術を売る、`iBaseAttitude` 0）。都市を攻めるユニットを多めに作る。好きな社会制度は自由市場、嫌いな社会制度は神権政治（-2）、フレーバーは軍事 5・金 2。聖都は、もともと AI が都市を狙うときに高く評価する
- 遊び方: 早い時代に創始された宗教ほど広まっていて、消したときの金と混乱が大きい。待つほど得だが、使徒宮殿や聖堂の収入もその間は相手のもの
- 史実: 1560 年の桶狭間、1567 年からの「天下布武」の印と楽市、1571 年の比叡山、1570〜1580 年の石山合戦、1575 年の長篠、1582 年の本能寺
- 画像は仮のもの（`docs/graphics-list.md` の AO）

#### 琉球と尚真王（2026-12-25 に決定。数値は仮）

- 新しい文明。もとはユーザーの案（史実の琉球のように、日本と中国の両方の属国になる）
- ユーザーの決定:
  - 宗主国の数は無制限
  - 宗主国どうしの戦争には参戦しない（はじめは「攻められた側で参戦」だったが、作業の途中で変えた）
  - 貢物を断ると戦争になる BtS の規則は残し、要求の回数を減らす
  - 宗主国ごとの不満はなくし、代わりに幸福と衛生を付ける（資源を持っていかれがちなので）
  - 尚真王の志向に、専門家だけでなく幸福と衛生も付ける
  - ほかは Claude の案を了承（筆記から属国になれる、中継貿易 25%、進貢船、グスク）
- 次は実装のときに Claude が選んだ:
  - 幸福と衛生は、宗主国 1 か国につき全都市に +1 ずつ。尚真王の分は、グスク 1 つにつき首都に +1 ずつ
  - `iTributeDemandTurns` は 20（アメリカは 10）。すべての宗主国を合わせた間隔
  - 初期技術は漁業・神秘主義（スペインと同じ）。好きな社会制度は官僚制、好きな宗教は仏教（円覚寺を建てた）
  - 色はオレンジと緑（空いた色がないので、ヴァンダルと共用）。旗は朝鮮（琉球王家の紋の左三つ巴に似た渦）、声は日本、絵と外交の音楽は始皇帝
  - AI の性格は王建の複製で、より平和的。`VassalRefuseAttitudeThreshold` は `ATTITUDE_ANNOYED`（用心以上の相手の属国になる）
  - 都市名 25（首都は首里）。那覇は日本の一覧から移した
- 知っておくこと:
  - 宗主国は自分の属国に宣戦できない（BtS）。すべての文明の属国になると、だれも琉球に宣戦できず、どの戦争にも加わらない。宗主国が 6 か国なら、全都市の幸福と衛生が +6 ずつ、首都の基本の商業は中盤で +70 ほどになる見込み（未確認）。その代わり、制覇勝利では琉球の土地と人口の半分が各宗主国の分に数えられ、貢物の要求が続く
  - 宗主国と戦争中の国の属国にはなれない。先に両方の属国になっておけば、あとで両国が戦争になっても続く
  - エンリケ航海王子（ポルトガル）も宗教・海洋で、ポルトガルの固有ユニットもキャラベル船の代わり。スペインの固有の建造物も城の代わり
- 強さを変えるところ: `TRAIT_BRIDGE_OF_NATIONS` の `iMaxMasters`（宗主国の数）・`iMaxBonusMasters`（商業・幸福・衛生で数える数。どちらも今は書いていないので制限なし）・`iTradeCommercePercent`・`iHappiness`・`iHealth`・`iTributeDemandTurns`、`TRAIT_AJI_OF_SHURI` の 3 つの数値、`UNIT_RYUKYU_TRIBUTE_SHIP` の `iTradeMultiplier`、`BUILDING_RYUKYU_GUSUKU` の `iCost`
- 史実: 「万国津梁」は 1458 年の首里城正殿の鐘の銘。1609 年の薩摩の侵攻のあと、中国への進貢を続けながら薩摩に従い、清の使者には薩摩の支配を隠した。尚真王は 1477〜1526 年ごろ。按司を首里に集め、神女の組織を整え、1500 年に八重山を従え、1501 年に玉陵を完成させた。刀狩りの話は近年の研究で否定されているので使わない
- 画像は仮のもの（`docs/graphics-list.md` の AS）

#### 周公旦と周の諸侯・プトレマイオス3世（2026-12-25 に決定。数値は仮）

- 作ってあって使う人のいなかった仕組みの持ち主として足した、中国とエジプトの 3 人目の指導者
- 2026-12-28、ユーザーの決定: プトレマイオス3世と船の書物は v3 に乗せない（能力は別の指導者にするかもしれない）。エジプトの指導者の一覧から外しただけで、指導者・志向・画像・テキストの定義は残してある
- ユーザーの決定:
  - 周の属国は、改名ではなく、文明をあらかじめ用意しておく。神聖ローマの諸侯と同じく、選択画面には出さない
  - プトレマイオス3世の条件は「友好的な 2 人」。最初の案（出会った 3 文明が持つ技術）は強すぎ、ピョートルとも近い。態度を条件にするのはユーザーの案
  - チャンドラグプタ・マウリヤ（断食の誓い: 聖職者が食料を食べない）は没
- Claude の案をユーザーが了承: 諸侯の君主 6 人（それぞれの国の始祖）、範囲は 4 タイル、1 ターンに 1 つまで
- 実装のときに Claude が選んだもの:
  - 周公旦は宗教・組織（アショーカ・北条時宗と同じ組）、プトレマイオス3世は哲学・海洋（グロティウス・フリードリヒ2世と同じ組）
  - 諸侯の 6 国に、固有ユニット・固有の建造物・文明の志向はない。君主は、国の特色に合わせた基本志向を 2 つずつ持つ（固有の志向はない）

| 文明 | 君主 | 基本志向 | 色 | 理由 |
|---|---|---|---|---|
| 斉 `CIVILIZATION_QI` | 太公望 | 金融・攻撃 | 青緑とレモン | 魚と塩で栄えた国と、兵法の祖 |
| 魯 `CIVILIZATION_LU` | 伯禽 | 宗教・哲学 | 赤と金 | 周の礼を守り、孔子が生まれた国 |
| 燕 `CIVILIZATION_YAN` | 召公 | 組織・防衛 | 黒と緑 | 公正な裁きの話と、長城を築いた北の国 |
| 晋 `CIVILIZATION_JIN` | 唐叔虞 | 拡張・帝国主義 | 金と黒 | 大きく広がり、覇者になった国 |
| 衛 `CIVILIZATION_WEY` | 康叔 | 組織・カリスマ | 緑と白 | 殷の民を治めた国 |
| 宋 `CIVILIZATION_SONG` | 微子啓 | 創造・宗教 | 藍と白 | 殷の祭りを受け継いだ国 |

- 知っておくこと:
  - どの国になるかは乱数。6 国を使い切ると、BtS と同じく、まだいない普通の文明から選ぶ。滅んだ国の名前は、もう使わない
  - BtS の植民地は、固有を持つ普通の文明がなるので、6 国は少し弱い
  - 独立させた都市の名前は変わらない。6 国の都市名（10 ずつ）は、その国が新しく建てる都市に使う
  - 属国 1 つにつき、自分の全都市の幸福 +1。`iMaxColonies` は書いていない（制限なし）ので、強すぎれば書く
  - AI の周公旦は、維持費の高い都市の組だけを、3 国まで手放す
  - 自発的な属国の AI は、いつも「親しみを感じている」になる。プトレマイオス3世が自発的な属国を持つと、その 1 人に数えられる。人間は数えない
  - 態度の「友好的」は、日本語版の画面では「親しみを感じている」（`ATTITUDE_FRIENDLY`。10 以上）
- 強さを変えるところ: `TRAIT_ENFEOFFMENT` の `iRange`・`iMaxColonies`、`TRAIT_BOOKS_OF_THE_SHIPS` の `iTeams`・`AttitudeThreshold`・`iMaxPerTurn`（例: `ATTITUDE_PLEASED` と 3 人）
- AI の性格: 周公旦は始皇帝の複製で、より平和的。好きな社会制度は主従制、好きな宗教は儒教。プトレマイオス3世はペリクレスの複製で、技術の取引に応じやすい。好きな社会制度は信教の自由（アレクサンドリアのセラペウムを建てた）。諸侯は絵を借りた指導者の複製
- 絵・音楽・旗・声: 周公旦は始皇帝、プトレマイオス3世の絵はアレクサンドロス（音楽はペリクレス）。6 国の旗と声は中国、君主の絵は王建（太公望・微子啓）・始皇帝（伯禽・唐叔虞）・クビライ（召公・康叔）
- 史実: 荀子（儒効篇）は、周公の代に立てられた国を 71、うち姫姓を 53 と数える。船の書物は、ガレノスの伝える「船より」と記された写本の話。アテネから悲劇の公式の写本を 15 タラントンの担保で借り、原本を返さなかった
- 画像は仮のもの（`docs/graphics-list.md` の AR）

#### 始皇帝・チンギス・ハーン・ルイ14世: 持ち主のいない仕組みを足す（2026-12-25 に決定。数値は仮）

- 新しい文明を作らず、今いる指導者の固有の志向に、使われていなかった仕組みを足した。自動テストで確認した（2026-12-29）
- 目安（ユーザーの「強すぎるか」の相談から）: 固有の能力が 1 つだけの指導者には足し、2 つ以上ある指導者では入れ替える
- 始皇帝（賦役）: `WonderReplica`。破った文明（自国の属国か、都市を奪った相手）の世界遺産だけ。コスト +50% は、勤労志向の遺産の生産 +50% と、割り増しのない人口での緊急生産が重なるため。史実: 諸侯の国を破るたびに、その宮殿を写して咸陽の北に建てた（『史記』秦始皇本紀）
- チンギス・ハーン（草原の統一）: `Submission/bBeforeWar`。ほかの文明のユニットの 15% の捕獲（封建制度のあと）を外して入れ替えた。どちらも封建制度のあとに敵を従える能力で、役割が重なる
  - `iPowerModifier` は付けない。+50 では、大勝している戦争で、自分の軍事力が相手の約 7 割でも降伏する
  - 付けないときの目安（平和なとき）: 相手の軍事力が全文明の平均の約 7 割以下で、自分の軍事力が相手の約 2.1 倍以上（陸でつながる目標でなければ約 4.2 倍）。相手の指導者の `iVassalPowerModifier` で変わる
- ルイ14世（太陽王）: `iGreatPeopleToCapitalPercent` 100。必要なポイントは 100・200・300 と増えるので、ポイントが 2 倍でも偉人は約 1.4 倍。史実: 1682 年に宮廷をヴェルサイユに移し、大貴族に宮廷で暮らすことを求めた

#### アレクサンドロス: 属国からも学び、固有を並べて使う（2026-12-25 に決定）

- ユーザーの案: 属国の固有ももらえるようにし、種類の制限を外して、オデオンとマヤの球技場を同じ都市に建てられるようにする
- 属国は、降伏・自発的・独立させた植民地のどれでも学ぶ。属国が離れても残る（征服で学んだものと同じ）
- 並べて使うのは、`bStackUniques` を持つこの志向だけ。ほかの文明の「1 つの種類に 1 つ」は変えない
- 大聖堂の寺院のような「○つ必要」では、同じ都市の同じ種類は 1 つと数える。世界遺産・国家遺産は並べない
- 仕様は `docs/tags/trait-military.md` の `bLearnFromVassals`・`bStackUniques`

#### 指導者の好き嫌い（2026-12-25 に決定。数値は仮）

- `DislikedCivics`・`BonusPreferences` の最初の使い手。AI が操作するときの性格だけで、人間が選んだときの遊び方は変わらない。史実の根拠がはっきりしている 11 人に付けた（その後、信長とメイヴにも）（相手はユーザーに見せた例をもとに Claude が選んだ）
- 嫌いな社会制度（採用している相手への態度が下がり、自分も採用しにくい。`iValuePercent` 25）:
  - 奴隷制（-3）: リンカーン（奴隷解放）。志向でもともと採用できないので、態度だけ
  - 警察国家（-2）: チャーチル・ルーズヴェルト・ド・ゴール（ナチスとの戦い）
  - 自由市場（-2）: スターリン・毛沢東
- 欲しがる資源（取引で高く評価する。`iValuePercent` 200。態度は変えない）:
  - 香料: ハトシェプスト（プント遠征）、馬: チンギス・ハーン、香辛料: ダンドロ（東方貿易）、染料: ディードー（フェニキアの紫）、絹: ユスティニアヌス1世（修道士に蚕を持ち出させた）
- 嫌いな宗教（`DislikedReligions`）は、実在の人物には付けない（実在の宗教への悪意に見えるため）
- 織田信長（2026-12-25 に追加）: 神権政治（-2）を嫌う
- クロムウェル（2027-01-02 に追加）: 世襲統治（-3）を嫌う。この 1 人だけ `iValuePercent` 0 で、自分ではほぼ採用しない
- メイヴ（2026-12-25 に追加）: 牛を欲しがる（200%）
- 徳川家康など、まだ付けていない指導者は、案があれば足す

#### v3 の指導者の基本志向の入れ替え（2027-01-01 に決定）

- 農耕志向と騎馬志向ができたので、v3 までに組が被っていた指導者のうち 13 人を替えた。13 人の組は、ほかの誰とも被らない。
- 騎馬: アッティラ（攻撃・騎馬）、フィリッポス2世（金融・騎馬。ヘタイロイ騎兵）、ラウタロ（防衛・騎馬。スペイン人から馬を学んだ）、ハットゥシリ3世（宗教・騎馬。戦車）、ティグラト・ピレセル3世（帝国主義・騎馬。常備の騎兵）、アッシュールバニパル（哲学・騎馬。獅子狩り）、バシレイオス2世（組織・騎馬。カタフラクト。3.0 から隠してあるまま）
- 農耕: イツコアトル（帝国主義・農耕。チナンパ）、ジウスドラ（宗教・農耕。灌漑）、世宗大王（創造・農耕。『農事直説』）、周公旦（組織・農耕。井田制）、ハイアワサ（防衛・農耕。三姉妹農法）、スーリヤヴァルマン2世（拡張・農耕。バライ）
- 創造・拡張は空き、フィレンツェのコジモ・デ・メディチが使う。創造・騎馬はスキタイのトミュリスが使う（2027-01-02）
- 上の各節にある「〜と同じ組」の記述は、決めた当時のもの

#### ギリシャのヘラクレス（2026-12-31 に決定、2027-01-01 に実装。数値は仮）

- ギリシャの 4 人目の指導者。文明の志向（アゴラ）と固有のユニット・建造物はそのまま
- ユーザーの案: クエストをクリアするごとに基本志向を得る指導者。得られる志向は最大 12（功業の数）
- 功業と志向: 獅子 蛮族に 3 勝 → 攻撃、ヒュドラ 弓兵で 5 勝 → 防衛、鹿 キャンプ 2 → 勤労、猪 牧草地 2 → 組織、家畜小屋 川沿いの都市の水道橋 → 拡張、鳥 銅の鉱山 → 創造、牡牛 海外の都市か船で 3 勝 → 海洋、人食い馬 騎乗ユニットに 3 勝 → 騎馬、帯 レベル 5 → カリスマ、ゲリュオン 船が最大距離の 60% → 金融、林檎 世界初の技術 3 つ → 哲学、ケルベロス 1 都市に 3 宗教 → 宗教。全部で黄金期
- ユーザーの決定: 鹿と豚は 2 か所、家畜小屋は拡張、人食い馬は騎馬（はじめは帝国主義だった）。帝国主義志向は功業では得られない
- 知っておくこと: 鉱山は、銅が見えるようになってから造ったものだけを数える。開始時の技術は「世界で最初」に数えない。AI は功業を狙って行動しない
- 強さを変えるところ: 各 `Action` の `iEveryTimes`・`iMinPlots`・`iVoyagePercent`
- 絵はアレクサンドロスの流用（`docs/graphics-list.md` の AV）

#### フィレンツェ共和国とコジモ・デ・メディチ（2026-12-31 に決定、2027-01-01 に実装。数値は仮）

- ユーザーの決定:
  - 1 つの都市で文化勝利できる文明。必要な文化は 100,000（全盛の 200%）で、全盛の上に 2 段階（「全盛 Lv2」「全盛 Lv3」）あり、文化圏がさらに広がる
  - コジモの志向はメディチ銀行。基本志向は拡張・創造（「ひとまず」）
  - 固有ユニットはコンドッティエーレ、固有建造物はボッテガ
  - 採用しなかった案: ほかの自分の都市の文化を首都に集める（首都以外の文化圏が広がらなくなるため）
- 次は Claude の案（ユーザーの確認待ち）:
  - 段階は 70,000（140%）と 85,000（170%）。メディチ銀行は 20%
  - コンドッティエーレ: 騎士の代わり。馬と鉄は不要、コスト 100（騎士は 90）、アップグレード費用 -50%、昇進「コンドッタ」で、勝つと倒した相手の戦闘力の 200% の資金（騎士なら 20）
  - ボッテガ: 溶鉱炉の代わり。芸術家の枠 +2、都市の世界遺産 1 つごとに文化 +2（大聖堂などの倍率が掛かる）。溶鉱炉の効果はそのまま
  - 初期技術は神秘主義・車輪。色は `PLAYERCOLOR_WHITE`（白地に赤い百合の旗から。イギリスと同じ）。都市名は 24（フィレンツェとピサは神聖ローマとも共通）
  - AI の性格はオラニエ公ヴィレム1世の複製から、戦争を避け、世界遺産を好む性格にした。好きな社会制度は代議制、フレーバーは文化 5・金 2
- 強さを変えるところ: `CultureVictory/iCulturePercent`、`iTradeRouteCultureToCapitalPercent`、ボッテガの `WorldWonderCommerceChanges`、コンドッティエーレの `iCost`、`PROMOTION_CONDOTTA` の `iGoldPerStrength`
- 遊び方: 首都に世界遺産と芸術家を集め、文化の高い国と国境を開いて交易路をつなぐ。大芸術家の文化爆弾も首都に落とす。国が小さいので、守りはコンドッティエーレと金に頼る
- 史実: フィオリーノ金貨（1252 年）、コジモの追放と帰還（1433〜34 年）、大聖堂の円蓋（1436 年）、フィレンツェ公会議（1439 年）、コジモの死（1464 年）、共和国の終わり（1530 年）
- 絵・旗・音楽は流用（`docs/graphics-list.md` の AW）

#### イギリスのクロムウェル（2027-01-02 に決定・実装。数値は仮）

- イギリスの 5 人目の指導者。文明の志向（日の沈まぬ帝国）と固有のユニット・建造物はそのまま
- ユーザーの案（`docs/planning/v4-ideas.md`）: 嫌いな制度は世襲制（ゲームでの名前は「世襲統治」）。嫌いな制度を採用している相手への戦闘ボーナス
- 次は Claude の案で、ユーザーが了承した:
  - 固有の志向「ニューモデル軍」（短縮名「鉄騎」）: 全戦闘ユニットに、世襲統治の文明との戦闘力 +25%。自国も世襲統治の間は効かない（ボーナスと、世襲統治の幸福のどちらかを選ぶ）
  - 基本志向は騎馬・カリスマ（鉄騎隊から。だれも使っていなかった組）
  - 嫌いな制度は指導者の `DislikedCivics`（態度 -3、`iValuePercent` 0）。戦闘ボーナスとは別のタグなので、相手の制度を変えるときは両方を直す
  - 好きな制度は神権政治（清教徒から。代議制はヴィクトリアとウィリアム3世が使っている）
  - AI の性格はナポレオンの複製で、外交の音楽はエリザベス。フレーバーは軍事 5・宗教 2
  - 終盤に効かなくなるのはそのまま（王を倒す時代の指導者）。補うなら、警察国家などを `CivicCombatPercents` に足す
- 2 つ目の固有の志向「航海法」（短縮名「航海」。2027-01-02 に追加。ユーザーの発案で、形は Claude の案を了承した）:
  - 史実の航海法（1651 年）はオランダの中継貿易を締め出し、運送の利益をイギリスの船に移した。王とは戦い、ほかの国とは交易する指導者になる
  - `IncomingTradeRoutes`: 交易できる文明の都市は、第三国に向ける交易路を、空いているイギリスの都市に向ける（`bPreferred`）。その交易路が生む商業の 25% を金銭で得る（`iTradeRoutePercent`。相手は失わない）
  - 対象は国境を開放しているすべての国。エチオピアの「中継交易」（他国どうしの交易から得る）の取り分を減らす
  - AI: ナポレオンの複製のままでは、世襲統治の文明を嫌って国境を開かず、航海法が働かなかった（AI だけの 200 ターンで 0 か国）。`OpenBordersRefuseAttitudeThreshold` を激怒（`ATTITUDE_FURIOUS`）にして、いら立っている相手とも国境を開くようにした。エリザベスなどと同じ値。測り直すと、100・150 ターン目に 3 か国と国境を開き、150 ターン目の収入は毎ターン 15（イギリスの商業 151、10 都市）。相手の損は 1 か国で商業 4（117 のうち）、残りの 2 か国は 0。188 ターン目に重商主義を採用して止まった（AI は今の金銭の 2 倍を重商主義の価値から引くが、それでも選んだ）。AI だけの 1 ゲームの値
  - 強さを変えるところ: `TRAIT_NAVIGATION_ACTS` の `iTradeRoutePercent`。1 ターンの上限 `iMaxGold` は付けていない
- 世襲統治の文明の数（AI だけの 1 ゲーム、8 文明）: 110 ターン目に 6、158 に 7、210 に 6、258 に 1〜2
- 大将軍の名前の一覧にある「クロムウェル」は残す（インカのパチャクティも、指導者と大将軍の両方にいる）
- 強さを変えるところ: `PROMOTION_NEW_MODEL_ARMY` の `iCombatPercent`
- 絵はオラニエ公ヴィレム1世の流用（`docs/graphics-list.md` の AZ）

#### スキタイとトミュリス（2027-01-02 に決定・実装。数値は仮）

- ユーザーの決定:
  - Civ6 のスキタイの「騎乗ユニットをもう 1 体作る」能力を Civ4 に入れる。汎用タグ `ExtraTrainedUnits` を作り、新しい文明スキタイ（トミュリス）に持たせる
  - 追加の費用はなし（`iCostPercent` 0）、2 体目の経験値は半分（`iExperiencePercent` 50）。Claude の初めの案は、費用 +50%・経験値なしだった
- 次は Claude の案（ユーザーの確認待ち）:
  - 文明の志向の名前は「義兄弟の杯」（短縮名「義兄弟」）。ヘロドトス 4 巻 70 節の血の誓いと、クリ・オバの黄金の飾り板（1 つの角杯から一緒に飲む 2 人）から。開始位置の補正は、馬 50 と平原 10
  - トミュリスの固有の志向「血の革袋」（短縮名「革袋」）: 戦闘に勝ったユニットが、最大の体力の 30% を回復する（Civ6 のトミュリスの能力が元）。`Actions` だけで書けた
  - 基本志向は創造・騎馬（だれも使っていなかった組）。好きな社会制度は主従制（新しいユニットの経験値と、無料のユニットの枠）
  - サカの弓騎兵: 弓騎兵の代わり。馬が不要、戦闘力 5（弓騎兵は 6）、先制攻撃 2 回、コスト 50 のまま。馬のない土地でも志向が働くようにするため、資源を外して力を下げた
  - クルガン: モニュメントの代わり。文化 +1 はそのまま、無料のユニットの枠 +2、陳腐化なし。殉死した 50 騎が塚の周りで王を守る、というヘロドトスの話から（死んだ騎手は食べない）
  - 初期技術は狩猟・車輪。色は `PLAYERCOLOR_DARK_YELLOW`（インドと同じ）。都市名は、ヘロドトスに出てくる地名と、クルガンの遺跡の 24
  - AI の性格はブーディカの複製から、自分から攻めにくく、攻められたら許さない性格にした（戦争の `Rand` は 120・120・100、`iRefuseToTalkWarThreshold` 16、負けた戦争の態度 -2）
- 蛮族と小さな文明の都市名の一覧から「スキタイ」を外した（ヒッタイトのときと同じ）
- 強さを変えるところ: 義兄弟の杯の `iCostPercent`・`iEveryTimes`・`iExperiencePercent`、血の革袋の `iHeal`、クルガンの `iBaseFreeUnits`、サカの弓騎兵の `iCombat`・`iCost`
- 強さの注意: 騎乗の生産 +100% と違い、奴隷制や資金の緊急生産でも 2 体出る。歯止めは維持費と、騎乗ユニットの時代が終わること（`UNITCOMBAT_MOUNTED` にはチャリオット兵・軍用象から騎兵隊までが入り、装甲ユニットとヘリコプターは入らない）。バランスは v4 のリリースの前に AI だけのゲームで調べる
- モンゴル・フンとの違い: モンゴルは馬の経験値と移動、フンは動く都市、スキタイは数
- 使わなかった案: 大将軍の率いるユニットを倒すと黄金期（キュロスの首から）
- 史実: アルジャンの塚（前 9〜8 世紀）、西アジアへの侵入（前 7 世紀）、ダレイオスの遠征（前 513 年ごろ）、トミュリスとキュロスの戦い（前 530 年）、アテアスの死（前 339 年）
- 絵・旗・声は流用（`docs/graphics-list.md` の BA）

#### 未決定の小さな点

実装のときに決めればよい。

- ヴィクトリア: 聖地と企業の本社も対象にするか

## 文明

| 文明 | 追加した要素 | 内容 |
|---|---|---|
| `CIVILIZATION_JAPAN`（日本） | 文明の `Traits` に `TRAIT_BUSHIDO` と `TRAIT_KOKUDAKA`（2026-12-24） | Civ5 の文明能力「武士道」と石高制。指導者は徳川家康・豊臣秀吉（2026-12-10）・北条時宗（2026-12-24） |
| `CIVILIZATION_CHINA`（中国） | 文明の `Traits` に `TRAIT_HUNDRED_SCHOOLS` | 諸子百家（2026-11-24）。指導者の志向は元のまま |

## 志向と昇進

| 項目 | 内容 |
|---|---|
| `TRAIT_BUSHIDO`（武士道、短縮名「武士道」） | `FreePromotionSets` で、白兵戦（`UNITCOMBAT_MELEE`）と銃（`UNITCOMBAT_GUN`）に `PROMOTION_BUSHIDO` を配る（2026-12-24 まで、航空以外の全戦闘ユニット） |
| `TRAIT_KOKUDAKA`（石高制、短縮名「石高」） | 日本の文明の志向の 2 つ目（2026-12-24）。`bMilitaryFoodProduction` 1、`iFreeUnitsPopulationPercent` 20。`Help` はない |
| `PROMOTION_BUSHIDO`（武士道） | `bNoDamagePenalty` 1。`UnitCombats` は空でレベルアップでは選べない。アイコンはコマンドーの流用 |
| `TRAIT_HUNDRED_SCHOOLS`（諸子百家、短縮名「百家」） | 7 人の世界ユニット（生産 60、前提技術なし、`PrereqOrTraits` でこの志向だけ）を作れる。1 人作るたびに次の 1 人のコストが 1.5 倍（`iCostGrowthPercent` 50、7 クラスを合算、2026-12-03）。張儀以外の 6 人は専用の専門家として定住し（`bExclusiveSettle` で 1 都市 1 人）、`UnsettleSpecialists` でユニットに戻せる。`StackPromotions` で孫武と同じタイルに孫子の兵法、墨子と同じタイルに墨守 |
| `UNIT_CONFUCIUS`・`SPECIALIST_CONFUCIUS`（孔子（儒家）） | 法律。幸福 +2、この都市の専門家 1 人につき金 +1・研究 +1（`ExtraSpecialistCommerces`） |
| `UNIT_HAN_FEIZI`・`SPECIALIST_HAN_FEIZI`（韓非子（法家）） | 君主政治。生産 +25%、維持費 -50%、諜報への防御 +50%、不満なし、偉人ポイント -100% |
| `UNIT_SUN_WU`・`SPECIALIST_SUN_WU`（孫武（兵家）） | 鉄器。新しいユニットに経験値 +4、大将軍の偉人ポイント +3、都市圏での戦闘の大将軍ポイント +100% |
| `UNIT_MOZI`・`SPECIALIST_MOZI`（墨子（墨家）） | 数学。都市防御 +100%、砲撃への耐性 100%、生産 +3（2026-12-03 に +50%・50% から強化）。ユニットの Help `TXT_KEY_UNIT_MOZI_HELP` で墨守を説明 |
| `UNIT_LAOZI`・`SPECIALIST_LAOZI`（老子（道家）） | 哲学。食料 +20%、都市圏の森 1 つにつき幸福 +1、無政府状態でも止まらない |
| `UNIT_ZOU_YAN`・`SPECIALIST_ZOU_YAN`（鄒衍（陰陽家）） | 天文学。天文暦法: 研究 +25%（`CommerceModifiers`）、無償の科学者 1 人（`FreeSpecialistCounts`。偉人ではない） |
| `UNIT_ZHANG_YI`（張儀（縦横家）） | 筆記。スパイの複製（見えない、諜報任務）。`bInvestigate`（都市の様子）、`iStationedAttitudeChange` 3。定住しない |
| `PROMOTION_ART_OF_WAR`（孫子の兵法） | 戦闘力 +10%、撤退率 +20%。状態の昇進 |
| `PROMOTION_MOHIST_DEFENSE`（墨守） | 都市防御 +25%。状態の昇進 |
| `TRAIT_BULL_HORNS`（牛の角の陣、短縮名「牛角」） | シャカの 3 つ目の志向。`FreePromotionSets` で、陸上の戦闘ユニット（弓兵・白兵戦・騎乗・偵察・銃・攻城・装甲・ヘリコプター。`DOMAIN_LAND` に絞る）に `PROMOTION_BULL_HORNS` |
| `PROMOTION_BULL_HORNS`（牛の角の陣） | `ConditionalCombat/Encirclement`: 横 1 体につき +1%、背後 +2%、1 タイル 10 体まで。`UnitCombats` は空でレベルアップでは選べない。アイコンは側面攻撃Ⅱの流用 |
| `TRAIT_GRANDE_ARMEE`（大陸軍、短縮名「大陸軍」） | ナポレオンの 3 つ目の志向。全戦闘ユニットに昇進 `PROMOTION_COALITION`（`AttitudeCombatPercents` 激怒 +20%・いらだち +10%・上限 60）と `StackPromotions`（大将軍と同じタイルの白兵戦・騎乗・攻城・銃兵に `PROMOTION_GRANDE_ARMEE`、`bStackUnitsToo` で大将軍自身にも） |
| `PROMOTION_GRANDE_ARMEE`（大陸軍） | 移動力 +1。`UnitCombats` は空でレベルアップでは選べない。アイコンは機動力Ⅰの流用 |
| `TRAIT_YUAN_ULUS`（大元ウルス、短縮名「大元」） | クビライの 3 つ目の志向。`iTradeRoutes` 1、`TraitGain/bOnCapitalCapture` 1、`TraitGain/bOnElimination` 1。Help は書かない（3 つともタグの説明文が出る） |
| `TRAIT_FOUR_QUARTERS`（四方世界の王、短縮名「四方」） | 大キュロスの 3 つ目の志向（`TRAIT_TOLERANCE` の置き換え。番号は同じ）。`PyOnCityAcquired`（`bConquest` で蛮族以外なら `startGoldenAge(pPlayer, 50)`）、`PyOnPlayerEliminated`（`startGoldenAge(pPlayer)`）。Help `TXT_KEY_TRAIT_FOUR_QUARTERS_HELP` |
| `TRAIT_DARIC`（ダレイコス金貨、短縮名「金貨」） | ダレイオス1世の 3 つ目の志向。`Deals`（`bBuyCities` 1、`iGoldValueModifier` 25）、`iInflationModifier` -50 |
| `PROMOTION_GOLDEN_EMPIRE`（黄金の帝国） | `ConditionalCombat/iGoldenAgeAdvantage` 20。黄金の帝国の `FreePromotionSets` で、航空以外の全戦闘ユニット（偵察・弓兵・騎乗・白兵戦・攻城・銃・装甲・ヘリコプター・海洋）に付く。`UnitCombats` は空でレベルアップでは選べない。アイコンは戦闘Ⅰの流用 |
| `SPELL_LIANHENG`（連衡） | 張儀だけ。戦争中の文明の都市で、その文明と和平し、張儀は消える |
| `TRAIT_GREAT_LEAP`（大躍進、短縮名「躍進」） | 毛沢東の 3 つ目の志向。中身はなく、`CIVIC_GREAT_LEAP` の `PrereqOrTraits` の対象（説明文は固有の社会制度の行が出る） |
| `CIVIC_GREAT_LEAP`（大躍進） | 国有化の複製（共産主義、`ReplacedCivic` 国有化）。工房の産出を食料 +1・生産 +1 に（国有化は食料 +1）。`bNoForcedCivics` 1、`FreeTraits` で人民公社 |
| `TRAIT_PEOPLES_COMMUNE`（人民公社、短縮名「公社」） | `LockedImprovements`（工房）、`PyOnImprovementChanged`（金・生産とメッセージ `TXT_KEY_PEOPLES_COMMUNE_GOLD`・`_PRODUCTION`。生産は `gainImprovementProduction` で、都市画面の内訳に「施設の転換により」の行）。Help `TXT_KEY_TRAIT_PEOPLES_COMMUNE_HELP` |
| `TRAIT_TWELVE_PALADINS`（十二聖騎士、短縮名「聖騎士」） | シャルルマーニュの 3 つ目の志向。`UniqueUnits` で大将軍を聖騎士に置き換える。`Help` に聖騎士の経験値・アップグレードを書いた |
| `UNIT_PALADIN`（聖騎士） | 大将軍の複製（合流・定住・陸軍士官学校、グラフィックとボタンも同じ）。`UniqueNames` 12 人（`TXT_KEY_PALADIN_*`）、`UnitClassUpgrades` は陸上で戦闘力と兵科を持つ 36 クラス（偵察・白兵戦・銃・弓兵・騎乗・装甲・ヘリコプター・攻城）、`FreePromotions` 大将軍・武勇、`PyOnCreated` `(gainExperience(pUnit, 30), keepExperienceOnUpgrade(pUnit))` |
| `PROMOTION_VALOR`（武勇） | `FreeXP/iPerTurn` 1、`FreeXP/iCap` 100。`UnitCombats` は空でレベルアップでは選べない。アイコンは統率の流用 |
| `TRAIT_HUMAN_SACRIFICE`（人身供犠、短縮名「供犠」） | アステカの文明の志向（`TRAIT_CHINAMPA` の置き換え。チナンパの志向は XML に残し、誰も持たない）。`FreePromotionSets` で `UNITCLASS_WORKER` に `PROMOTION_FORCED_LABOR`。`PyOnGameStart` の `addStartLakes(pPlayer, 2)`（2026-12-26）。`Help` でマセワリの生贄と湖を説明 |
| `PROMOTION_FORCED_LABOR`（強制労働） | `bForcedLabor` 1。名前のキーは `TXT_KEY_PROMOTION_FORCED_LABOR_NAME`（`TXT_KEY_PROMOTION_FORCED_LABOR` は master の説明の行）。ボタンは側面攻撃Ⅰ（検証用昇進の複製のまま） |
| `UNIT_AZTEC_MACEHUALLI`（マセワリ） | アステカの固有の労働者（検証用労働者の複製）。生産の加速 20 + 1×人口、交易任務 20 + 5×交易の利益、傑作 文化 30、`iGreatWorkOccupationTurns` 1。ペディアは労働者のもの |
| `TRAIT_DECLARATION_OF_INDEPENDENCE`（独立宣言、短縮名「独立」） | アメリカの文明の志向（`TRAIT_HOMESTEAD` の置き換え。ホームステッド法の志向は XML に残し、誰も持たない）。`FoundingOverlord`（`CIVILIZATION_MOTHER_COUNTRY`・`LEADER_KING`）、`iTributeDemandTurns` 10 |
| `CIVILIZATION_MOTHER_COUNTRY`（本国） | アメリカの宗主国のダミー文明（イギリスの複製）。`bPlayable`・`bAIPlayable` 0、指導者は国王だけ、文明の志向なし。ペディアは `TXT_KEY_CIV_MOTHER_COUNTRY_PEDIA` |
| `LEADER_KING`（国王） | 本国の指導者（ヴィクトリアの複製。帝国志向・金融志向、絵は仮にヴィクトリア） |
| `TRAIT_IMPERIAL_PRINCE`（封臣、短縮名「封臣」） | 神聖ローマの諸侯の指導者の志向。`TraitGain/RandomBasic`（`iTurns` 0・`iCount` 1）で、参加したときに基本志向を 1 つランダムに得る |
| `CIVILIZATION_NEUSTRIA`・`AQUITAINE`・`BURGUNDY`・`LOMBARDY`・`SAXONY`・`BAVARIA` | 神聖ローマの諸侯（公式シナリオ Charlemagne の文明の複製）。`bPlayable`・`bAIPlayable` 0、文明の志向なし。帝国諸侯の `CivilizationTypes` |
| `LEADER_CHILPERIC`・`WAIFAR`・`GUNDOBAD`・`ALBOIN`・`WIDUKIND`・`TASSILO` | 諸侯の指導者（シナリオの指導者の複製、志向は封臣だけ）。絵はシナリオの静止画 `ART_DEF_LEADER_*` |
| `TRAIT_LAST_PROPHET`（最後の預言者、短縮名「預言者」） | アラブの文明の志向（`TRAIT_BEDOUIN` の置き換え。ベドウィンの志向は XML に残し、誰も持たない）。`bClaimLastReligion` 1、`PyOnLastReligionClaimed` で聖地に大預言者 1 人 |
| `CIVILIZATION_VATICAN`（バチカン市国） | 新しい文明（2026-12-05。神聖ローマの複製）。初期技術は神秘主義・狩猟、色は `PLAYERCOLOR_LIGHT_YELLOW`、固有ユニットなし、都市名はバチカン・アヴィニョン・ラヴェンナ・ボローニャ・ペルージャ・アンコーナ。旗とボタンは Codex の画像（`ART_DEF_CIVILIZATION_VATICAN`） |
| `LEADER_INNOCENT`（インノケンティウス3世） | バチカンの指導者。性格はガンジーの複製、外交の音楽はシャルルマーニュ、絵は 2D の一枚絵（`ART_DEF_LEADER_INNOCENT`。国王と同じ `HisHoliness.nif` の複製）。好きな宗教はキリスト教、好きな社会制度は神権政治。志向は勤労・哲学・教皇権 `TRAIT_PLENITUDO_POTESTATIS` |
| `TRAIT_HOLY_SEE`（聖座、短縮名「聖座」） | バチカンの文明の志向。`bOneCityChallenge`、`iCityRadiusChange` 2・`iCultureRangeChange` 2、`iBonusStackLimit` 2、`iMaxNationalWondersPerCityForOCC` -1、`PyOnCityFounded` の `foundReligionInFirstCity(pPlayer, 'RELIGION_CHRISTIANITY')` で最初の都市にキリスト教を創始 |
| `TRAIT_PLENITUDO_POTESTATIS`（教皇権、短縮名「教皇権」） | インノケンティウス3世の志向。`Excommunication`（`AttitudeThreshold` 苛立ち）、`VoteSources`（使徒宮殿で常に事務総長、追加の票 20%、決議の間隔 −50%）。`VOTE_CRUSADE` の `PrereqOrTraits`。十字軍の説明は `Help` に手で書く |
| `PROMOTION_CRUSADER`（十字軍） | 十字軍の決議の参加国のユニットが期間中に持つ昇進。戦闘力 +10%、回復（敵・中立・自国の領土）+10。ボタンは Codex の画像 |
| `VOTE_CRUSADE`（十字軍を呼びかける） | `iTurns` 10、`PromotionType` `PROMOTION_CRUSADER`、`iCooldownTurns` 20、`PrereqOrTraits` `TRAIT_PLENITUDO_POTESTATIS`。ほかは master の検証用の決議 `VOTE_TEST_CRUSADE` と同じ値（2026-12-10 に分けた。それまでは master の同じ決議の値を書き換えていた） |
| `BUILDING_VATICAN`（バチカン） | バチカンの固有の使徒宮殿（使徒宮殿の複製で `PrereqTech` NONE）。3D は使徒宮殿のまま、ボタンは専用の `ART_DEF_BUILDING_VATICAN` で Codex の画像 |
| `CIVILIZATION_HUNS`（フン帝国） | 新しい文明（2026-12-08。モンゴルの複製）。初期技術は狩猟・畜産、色は `PLAYERCOLOR_GREEN_AND_WHITE`（緑と黒は旗が黒地に濃い緑で見づらかったので替えた）、固有ユニットはフンの弓騎兵・フンの重騎兵、固有建物なし、都市名はアッティラの宮廷・アクィンクム・シルミウム・ナイスス・ヴィミナキウム・マルグス（シルミウム・ナイススは本体のキー）。旗とボタンは Codex の画像（`ART_DEF_CIVILIZATION_HUNS`） |
| `LEADER_ATTILA`（アッティラ） | フンの指導者。チンギス・ハーンの複製（性格・外交の音楽）。絵は 2D の一枚絵（`ART_DEF_LEADER_ATTILA`。国王と同じ `HisHoliness.nif` の複製）。志向は攻撃・騎馬・神の鞭 |
| `TRAIT_GREAT_MIGRATION`（民族大移動、短縮名「大移動」） | フンの文明の志向。`iMaxCities` 3、`RelocateWaterRanges`、`BonusCountYields`（32 の資源）。固有の施設と移動のプロジェクトの前提、作れない施設の `DisableTraits` |
| `TRAIT_SCOURGE_OF_GOD`（神の鞭、短縮名「神の鞭」） | アッティラの志向。`FreePromotionSets` で `PROMOTION_SCOURGE_MOUNTED`（騎乗）・`_MELEE`（白兵戦）・`_ARMOR`（装甲・ヘリコプター） |
| `PROMOTION_SCOURGE_MOUNTED`・`_MELEE`・`_ARMOR`（神の鞭（騎乗）など） | `ConditionalCombat/BonusCombatPercents` で資源 1 つにつき +5%、`iBonusCombatMaxPercent` 50。騎乗は馬・象牙・鉄、白兵戦は銅・鉄、装甲は石油・アルミニウム。ボタンは Codex の画像 |
| `PROMOTION_HUN_RAIDER`（草原の略奪者）・`PROMOTION_HUN_DISGUISE`（国籍秘匿） | 固有ユニットの `FreePromotions` の目印と、`bHiddenNationality`。ボタンは Codex の画像 |
| `SPELL_HUN_DISGUISE`（国籍を隠す）・`SPELL_HUN_REVEAL`（国籍を明かす） | 国籍秘匿の付け外し（`PyResult` で `finishMoves`、AI は使わない） |
| `UNIT_HUN_HORSE_ARCHER`（フンの弓騎兵）・`UNIT_HUN_KNIGHT`（フンの重騎兵） | 弓騎兵・騎士の複製に `PROMOTION_HUN_RAIDER`。3D は、重騎兵が Warlords のモンゴル騎馬剣士（`MountedSwordsman_Mongol`。2026-12-12。騎士の西洋風のモデルから差し替え）、弓騎兵は本体のまま。ボタンは専用の `ART_DEF_UNIT_HUN_*` で Codex の画像 |
| `IMPROVEMENT_HUN_*`・`BUILD_HUN_*`（焼畑・乱獲漁船・乱獲捕鯨船・遊牧地・露天掘り・乱掘油井・乱掘海上油田・乱掘採石場・皆伐・収奪農園・巻狩り場・徴発ワイナリー） | 本体の 12 の施設と作業の複製。施設は `ReplacedImprovement`・主な産出 +1・`Transform`（`iTurns` 10、`bAbsorbBonus`）、作業は `PrereqOrTraits` と `ReplacedBuild`。作業のボタンは Codex の画像（本体のボタンに印）、施設のボタンは本体のまま |
| `PROJECT_HUN_MIGRATE_*`（移動（北）など 8 個） | `RelocateDirection`、`PrereqOrTraits` に民族大移動、前提技術なし、`iCost` 60。ボタンは Codex の画像 |
| `BUILD_COTTAGE`・`WORKSHOP`・`WINDMILL`・`WATERMILL`・`FOREST_PRESERVE`（civ-design の値） | `DisableTraits` に民族大移動 |
| `CIVILIZATION_HAWAII`（ハワイ王国） | 新しい文明（2026-12-10。フンの複製）。初期技術は漁業・帆走、色は `PLAYERCOLOR_DARK_CYAN_AND_LEMON`、都市とユニットの見た目は南アメリカ、声はアメリカ先住民、都市名 24（首都はカイルア・コナ。ホノルルは本体のキー）。旗とボタンは専用の画像（`ART_DEF_CIVILIZATION_HAWAII`・`FlagDECAL_Hawaii.dds`） |
| `LEADER_KAMEHAMEHA`（カメハメハ1世） | ハワイの指導者。ジョアン2世の複製（`UNITAI_EXPLORE_SEA` +100 で海をよく探検する）で、遺産の優先度・戦争と平和の傾向・フレーバー（成長 5・軍事 2）などを変えた。好きな社会制度は世襲制、好きな宗教はなし。外交の音楽はシッティング・ブル、絵は 2D の一枚絵（`ART_DEF_LEADER_KAMEHAMEHA`。国王と同じ `HisHoliness.nif` の複製）。志向は海洋・拡張・砕けた櫂の法 |
| `TRAIT_WAYFINDING`（星の航海術、短縮名「星読み」） | ハワイの文明の志向。`StartBias/SeaStart`（`UNITCLASS_GALLEY`）、`ExplorationRewards`（`EXPLORE_PLOT_WATER`: 研究 50・金 25・諜報 25）、`bStockEspionageBeforeContact`、`TerrainYieldChanges`（外洋の食料 +1）、`TerrainTrades`（外洋） |
| `TRAIT_SPLINTERED_PADDLE`（砕けた櫂の法、短縮名「櫂の法」） | カメハメハ1世の志向。`Borders/bNoPillage`、`Regions/iOverseasMaintenanceModifier` -50、`CityEffects`（`bOverseas`）の `iHappiness` 1 |
| `UNIT_HAWAII_DOUBLE_CANOE`（双胴カヌー） | ハワイの固有のガレー船（複製で `TerrainImpassables` なし）。`UnitAIs` に `UNITAI_EXPLORE_SEA` を足した（積載 2 の船は、書かないと AI が探検用に作らない）。3D は専用の双胴のモデル（`Assets/Art/Units/DoubleCanoe/`、`fScale` 0.16。CivGoldEmpires のアステカのカヌーが元で、`tools\make_double_canoe.py` が作る。公開するときはクレジットを入れる）、ボタンは専用の画像（`ART_DEF_UNIT_HAWAII_DOUBLE_CANOE`） |
| `BUILDING_HAWAII_FISHPOND`（養魚池） | ハワイの固有の灯台（複製に `VicinityBonusYieldChanges`: `BONUS_FISH`・`BONUS_CRAB`・`BONUS_CLAM` で食料 +2 ずつ。漁船で開発した資源だけ、種類ごとに 1 回）。3D はクメールのバライ（`ART_DEF_BUILDING_HAWAII_FISHPOND`）、ボタンは専用の画像 |
| `LEADER_HIDEYOSHI`（豊臣秀吉） | 日本の 2 人目の指導者（2026-12-10。クビライの複製）。態度 +1（人たらし）、平和の重み 2、遠くの相手への戦争の戦力比 100（朝鮮出兵）、都市を焼かない、好きな社会制度はカースト制（兵農分離）、好きな宗教は仏教（方広寺の大仏）。フレーバーは軍事 5・文化 2、`UNITAI_ATTACK_CITY` +100。外交の音楽は徳川家康、絵は 2D の一枚絵（`ART_DEF_LEADER_HIDEYOSHI`）。志向はカリスマ・創造・天下人 |
| `TRAIT_TENKABITO`（天下人、短縮名「天下人」） | 秀吉の志向。`FreePromotionSets` で白兵・火器に `PROMOTION_CASTLE_BUILDER`、`PyOnWarDeclared` で `TRAIT_GREAT_RETURN` を `scaleBySpeed(5, 'GoldenAge')` ターン。大返しの行は `Help` に手で書いてある（ターン数を変えたら直す） |
| `TRAIT_GREAT_RETURN`（大返し） | 期間つきの志向。`iLandMovesChange` 1 |
| `PROMOTION_CASTLE_BUILDER`（築城） | `Construction`: `BUILD_ROAD`・`BUILD_OVERNIGHT_CASTLE`、`iWorkRate` 100。`UnitCombats` は空。ボタンは専用の画像 |
| `IMPROVEMENT_OVERNIGHT_CASTLE`・`BUILD_OVERNIGHT_CASTLE`（一夜城） | 要塞とその建設の複製。施設は `ReplacedImprovement`・`bEnemyTerritory`・`iHealRateChange` 10、作業は `iTime` 500・`PrereqOrTraits`（天下人）・`ReplacedBuild`。3D は要塞のまま、ボタンは専用の画像（施設は `ART_DEF_IMPROVEMENT_OVERNIGHT_CASTLE`） |
| `LEADER_PACHACUTI`（パチャクティ） | インカの 2 人目の指導者（2026-12-11。ワイナ・カパックの複製）。遺産の重み 50（コリカンチャ・マチュ・ピチュ）、近くの相手への戦争の戦力比 120（征服）、都市を焼かない（帝国に組み込む）、好きな社会制度は官僚制（4 つの地方の行政）。フレーバーは生産 5・軍事 3。外交の音楽はワイナ・カパック、絵は 2D の一枚絵（`ART_DEF_LEADER_PACHACUTI`）。志向は組織・防衛・タワンティンスーユ |
| `TRAIT_TAWANTINSUYU`（タワンティンスーユ、短縮名「四州」） | パチャクティの志向。`iOccupationTimeModifier` -50、`iWorkerSpeedModifier` 50、`CityFoundedUnits`（`UNITCLASS_WORKER`） |
| `IMPROVEMENT_ANDENES`・`BUILD_ANDENES`（アンデネス） | 農場とその作業の複製（2026-12-11）。施設は `bHillsMakesValid` 1・`bFreshWaterMakesValid` 0・`bRequiresFlatlands` 0・`TerrainMakesValids` なし（丘陵だけ）、`AdjacentPeakYieldChanges` 食料 1、`ReplacedImprovement` 農場、`AdjacentPlotYieldChanges`（`TERRAIN_PEAK` 食料 1）。作業は `PrereqOrTraits`（タワンティンスーユ）・`UnitsFromBuild`（農場。`ReplacedBuild` なしなので農場も残る）、ホットキーなし。3D は農場のまま、ボタンは専用の画像（施設は `ART_DEF_IMPROVEMENT_ANDENES`） |
| `IMPROVEMENT_INCA_TUNNEL`・`BUILD_INCA_TUNNEL`（トンネル） | 検証用施設（山脈のトンネル）とその作業の複製（2026-12-11）。施設は `bTunnel`、山岳だけ（`TerrainMakesValids` の `TERRAIN_PEAK`）、産出なし。作業は前提技術が石工術、`iTime` 1000、`PrereqOrTraits`（タワンティンスーユ）・`UnitsFromBuild`（農場）・`bFromAdjacentPlot`。3D は鉱山から炉・トロッコ・線路・煙を消した専用のモデル（`Assets/Art/Structures/Improvements/IncaTunnel/`。`tools\make_inca_tunnel_art.py` が作る。全時代で同じ）、ボタンは専用の画像（施設は `ART_DEF_IMPROVEMENT_INCA_TUNNEL`） |
| `CIVILIZATION_VANDAL`（ヴァンダル王国） | 新しい文明（2026-12-12）。初期技術は漁業・狩猟、色は `PLAYERCOLOR_ORANGE_AND_GREEN`、都市の見た目はギリシャ・ローマ、ユニットの見た目はヨーロッパ、声はドイツ、都市名 24（首都はカルタゴ）。固有ユニットはヴァンダル船団、固有建造物は戦士分与地。旗とボタンは専用の画像（`ART_DEF_CIVILIZATION_VANDAL`・`FlagDECAL_Vandal.dds`） |
| `LEADER_GAISERIC`（ガイセリック） | ヴァンダルの指導者。ラグナルの複製（`UNITAI_ASSAULT_SEA` +100 で上陸部隊をよく作る）で、略奪（`UNITAI_PILLAGE` +100）を足し、都市を焼く確率 20、好きな社会制度は主従制、好きな宗教はキリスト教（アリウス派）、フレーバーは軍事 5・金 5。外交の音楽はハンニバル、絵は 2D の一枚絵（`ART_DEF_LEADER_GAISERIC`）。志向は攻撃・海洋・ローマ略奪 |
| `TRAIT_BARBARIAN_OVERLORD`（蛮族の盟主、短縮名「盟主」） | ヴァンダルの文明の志向。`Barbarian` の子タグ（`bSpawnInSight` 以外の全部。`iGatherRange` 8）、`PyOnGameStart` の `forceGameOption`（凶暴な蛮族）、`PyOnBeginTurn` の `barbarianTribute(pPlayer, 3)`。凶暴な蛮族と貢納の行は `Help` に手で書いてある（金額を変えたら直す） |
| `TRAIT_SACK_OF_ROME`（ローマ略奪、短縮名「略奪」） | ガイセリックの志向。`Conquest/iGoldModifier` 100、`iPillageGoldModifier` 100、`iUnitUpkeepModifier` -50、`iUnitSupplyModifier` -50 |
| `UNIT_VANDAL_FLEET`（ヴァンダル船団） | ヴァンダルの固有のガレー船（複製で `iCargo` 4）。3D は製品版の三段櫂船に暗い赤の帆（`Assets/Art/Units/VandalFleet/`、`fScale` 0.14）、ボタンは専用の画像（`ART_DEF_UNIT_VANDAL_FLEET`） |
| `BUILDING_VANDAL_ALLOTMENT`（戦士分与地） | ヴァンダルの固有の穀物庫（複製に `iBaseFreeUnits` 1）。3D は穀物庫、ボタンは専用の画像（`ART_DEF_BUILDING_VANDAL_ALLOTMENT`） |
| `LEADER_HARUN`（ハールーン・アッ＝ラシード） | アラブの 2 人目の指導者（2026-12-12。サラディンの複製）。遺産の重み 30（知恵の館）、平和の重み 6、好きな社会制度は世襲制（宮廷）。フレーバーは文化 5・金 3。外交の音楽はサラディン、絵は 2D の一枚絵（`ART_DEF_LEADER_HARUN`）。志向は海洋・創造・千夜一夜物語 |
| `TRAIT_THOUSAND_AND_ONE_NIGHTS`（千夜一夜物語、短縮名「千夜一夜」） | ハールーンの志向。`UniqueBuildings`（`BUILDINGCLASS_NATIONAL_EPIC` → `BUILDING_THOUSAND_AND_ONE_NIGHTS`）。シェラザード志向を得る行は `Help` に手で書いてある（シェラザードの中身を変えたら直す） |
| `TRAIT_SCHEHERAZADE`（シェラザード、短縮名「シェラザード」） | 千夜一夜物語の建物が与える志向。`Events/bIgnore` 1、`iChancePercent` 200、`IgnoreButton`（`TXT_KEY_SCHEHERAZADE_IGNORE_EVENT`）、`IgnoreMessages` 4 つ（`TXT_KEY_SCHEHERAZADE_IGNORED_1`〜`4`） |
| `BUILDING_THOUSAND_AND_ONE_NIGHTS`（千夜一夜物語） | ハールーンの固有の民族叙事詩（複製に `FreeTraits` の `TRAIT_SCHEHERAZADE`）。戦略の文は民族叙事詩のまま。3D は民族叙事詩、ボタンは専用の画像（`ART_DEF_BUILDING_THOUSAND_AND_ONE_NIGHTS`） |
| `LEADER_KENNEDY`（ジョン・F・ケネディ） | アメリカの 4 人目の指導者（2026-12-13。ルーズベルトの複製）。遺産の重み 30（アポロ計画）、好きな社会制度は普通選挙（公民権）、好きな宗教はキリスト教（初のカトリックの大統領）。フレーバーは科学 5・生産 2、`UNITAI_ATTACK_SEA` +100（海上の隔離）。ほかの性格の値はルーズベルトのまま。外交の音楽はルーズベルト、絵は 2D の一枚絵（`ART_DEF_LEADER_KENNEDY`）。志向はカリスマ・海洋・ニューフロンティア |
| `TRAIT_NEW_FRONTIER`（ニューフロンティア、短縮名「フロンティア」） | ケネディの志向。`KnownTechCost/iUnknownModifier` -15、`BuildingEffects/iGlobalSpaceProductionModifier` 50、`Spaceship/iLaunchDelayPercent` -25・`iLaunchSuccessChange` 10。Python のフックはないので `Help` はない |
| `LEADER_FREDERICK_II`（フリードリヒ2世） | 神聖ローマの 2 人目の指導者（2026-12-13。シャルルマーニュの複製）。遺産の重み 25（カステル・デル・モンテ）、平和の重み 8（戦わずにエルサレムを得た十字軍）、ほかの宗教への態度 -2 を 0（宗教を問わない宮廷）、好きな社会制度は官僚制（メルフィ憲章）、好きな宗教なし（何度も破門された）。フレーバーは科学 5・文化 2。ほかの性格の値はシャルルマーニュのまま。外交の音楽はシャルルマーニュ、絵は 2D の一枚絵（`ART_DEF_LEADER_FREDERICK_II`）。志向は哲学・海洋・世界の驚異 |
| `TRAIT_STUPOR_MUNDI`（世界の驚異、短縮名「驚異」） | フリードリヒ2世の志向。`IgnoreTechPrereqs/iEras` 1。`Help` はない |
| `CIVILIZATION_MAPUCHE`（マプチェ族） | 新しい文明（2026-12-22。Civ6 の施設とユニットを取り入れた）。初期技術は狩猟・農業、色は `PLAYERCOLOR_DARK_GREEN`、旗・都市・ユニットの見た目と声はネイティブ・アメリカン（`ART_DEF_CIVILIZATION_NATIVE_AMERICA`・`ARTSTYLE_SOUTH_AMERICA`）、都市名 14（首都はアラウコ）。固有ユニットはマロン襲撃隊、固有建造物はなし、固有の施設はチェママル |
| `LEADER_LAUTARO`（ラウタロ） | マプチェの指導者。シャカの複製（AI の性格）で、絵と外交の音楽はシッティング・ブル（`ART_DEF_LEADER_SITTING_BULL`）。好みの社会制度は地方分権。防衛志向・騎馬志向・敵に学ぶ |
| `TRAIT_ARAUCO_RESISTANCE`（アラウコの抵抗、短縮名「抵抗」） | マプチェの文明の志向。`FreePromotionSets` で陸の全兵科に `PROMOTION_ARAUCO_RESISTANCE`。`BUILD_CHEMAMULL` の前提 |
| `TRAIT_LEARN_FROM_ENEMY`（敵に学ぶ、短縮名「学」） | ラウタロの志向。`FreePromotionSets` で陸の全兵科に `PROMOTION_LAUTARO_SPOILS` |
| `PROMOTION_ARAUCO_RESISTANCE`（アラウコの抵抗） | `ConditionalCombat/TechGap`: `iPerTechCost` 1、`iMax` 30。`UnitCombats` は空。ボタンは戦闘術Ⅰ |
| `PROMOTION_LAUTARO_SPOILS`（敵に学ぶ） | `CombatSpoils/CostCommercePercents` 研究 50、`iExperiencePercent` 100、`bUpgradeToLoser` 1、`CombatPromotions/iStealCount` -1。`UnitCombats` は空。ボタンは戦闘術Ⅲ |
| `PROMOTION_MALON`（マロン） | `ConditionalCombat/iForeignTerritory` 25、`Pillage/bNoMoveCost` 1。マロン襲撃隊の `FreePromotions`。ボタンは水陸両用 |
| `UNIT_MAPUCHE_MALON`（マロン襲撃隊） | マプチェの固有の騎乗弓兵（複製に `PROMOTION_MALON`）。3D とボタンは騎乗弓兵のまま |
| `IMPROVEMENT_CHEMAMULL`・`BUILD_CHEMAMULL`（チェママル） | 新しい施設と作業（2026-12-22）。丘・森・川沿い（`bHillsMakesValid`・`FeatureMakesValids` の森・`bRiverSideMakesValid`。森は残す）、`iMaxPerCity` 1、`iCulture` 2・`iCultureRange` 1、`AdjacentFeatureYieldChanges` 森で商業 +1、`AdjacentPeakYieldChanges` 商業 +1。作業は神秘主義、`iTime` 400、`PrereqOrTraits` `TRAIT_ARAUCO_RESISTANCE`、`UnitsFromBuild` `BUILD_FARM`。見た目は森林保護区（`ART_DEF_IMPROVEMENT_FOREST_PRESERVE`）、ボタンは森林保護区の作業 |
| `LEADER_WILLIAM_III`（ウィリアム3世） | イギリスの 4 人目の指導者（2026-12-24。ヴィレム1世の複製）。好きな社会制度は代議制、フレーバーは金 5・軍事 2、`UNITAI_ASSAULT_SEA` +100。絵は `ART_DEF_LEADER_WILLEM_VAN_ORANJE`、外交の音楽はエリザベス。最初の挨拶は `AI_DIPLO_FIRST_CONTACT_LEADER_WILLIAM_III_1` |
| `TRAIT_BANK_OF_ENGLAND`（イングランド銀行、短縮名「国債」） | ウィリアム3世の志向。`iDebtTurns` 20。銀行と証券取引所の生産速度 2 倍は、建造物の `ProductionTraits` に置く。`Help` はない |
| `CIVILIZATION_NATIVE_AMERICA`（スー族） | 2026-12-24 にアメリカ先住民から改名（内部の名前はそのまま）。名前・説明・都市名 24（`TXT_KEY_CIV_SIOUX_…`。首都はスタンディングロック）と文明の志向を替えた。犬戦士とトーテムポールは、説明文の文明名だけを直した |
| `TRAIT_COUNTING_COUP`（クーを数える、短縮名「クー」） | スー族の文明の志向（2026-12-24。仮の `TRAIT_PLAINS_RIDERS` を置き換えた）。`FreePromotionSets` で `UNITCOMBAT_MOUNTED`・`UNITCOMBAT_HELICOPTER` に `PROMOTION_COUNTING_COUP`、`StartBias` は `TERRAIN_PLAINS` 10・`BONUS_HORSE` 50、`TECH_HORSEBACK_RIDING` で下の志向。`Help` はない |
| `TRAIT_COUNTING_COUP_HORSE`（クーを数える（騎乗）、短縮名「馬」） | `FreeBonuses` の馬 1 つだけ |
| `PROMOTION_COUNTING_COUP`（クーを数える） | `ConditionalCombat/iFlatlandWithdrawal` 25、`iHillsAttack`・`iHillsDefense` -20、`Actions` の `OnWithdraw` で `iExperience` 2。`UnitCombats` は空。ボタンは機動力 |
| `TRAIT_BLACK_HILLS`（ブラックヒルズの守り、短縮名「黒い丘」） | シッティング・ブルの志向（2026-12-24）。`FreePromotionSets` で陸の全兵科に `PROMOTION_BLACK_HILLS` |
| `PROMOTION_BLACK_HILLS`（ブラックヒルズの守り） | `ConditionalCombat/iInBorders` 20。`UnitCombats` は空。ボタンはゲリラⅠ |
| `TRAIT_HYDRAULIC_CITY`（水利都市、短縮名「水利」） | クメールの文明の志向（2026-12-24）。`CityEffects` の 2 項目: `bCapital` に `bAddsFreshWater`、条件なしに `iFreeCitizen` 1（`FreeCitizenPlots` は `bUnimproved` と `IMPROVEMENT_FARM`） |
| `TRAIT_GOD_KING_WORKS`（神王の造営、短縮名「造営」） | スーリヤヴァルマン2世の志向（2026-12-24）。`FoodProduction` の `bWorldWonders` だけ。`Help` はない |
| `TRAIT_ASTRONOMICAL_DIARIES`（天文日誌、短縮名「天文」） | バビロニアの文明の志向（2026-12-24）。`BuildingEraChanges` の図書館の研究 2 だけ。`Help` はない |
| `TRAIT_FINEST_HOUR_INVADED`（我らは海岸で戦う（侵攻時）、短縮名「海岸」） | チャーチルの `TRAIT_FINEST_HOUR` が `bInvaded` の間に与える（2026-12-24）。`YieldModifiers` の生産 15 だけ |
| `PROMOTION_STEPPE_UNITY`（草原の統一） | チンギスの志向が陸の全兵科に配る（2026-12-24）。`iBarbarian` 25、`iBarbarianCapturePercent` 50（ほかの文明のユニットの捕獲 15% は 2026-12-25 に外した）。`UnitCombats` は空。ボタンは大将軍の昇進 |
| `ESPIONAGEMISSION_SILK_SMUGGLERS`（絹の密輸） | ビザンチンの固有の諜報任務（2026-12-24）。`iCost` 75、`iDifficultyMod` -50、`TechPrereq` 暦、`SmuggleBonuses` は暦の資源 6 つ |
| `TRAIT_RUHR`（ルール工業地帯、短縮名「ルール」）・`PROCESS_RUHR`（ルール工業地帯） | ドイツの文明の志向の 2 つ目と、その固有の生産（2026-12-24）。志向そのものにはタグがない。生産のボタンは鉄道の作業 |
| `CIVILIZATION_IROQUOIS`（イロコイ連邦） | 新しい文明（2026-12-24。Civ5 がモチーフ）。初期技術は狩猟・農業、色は `PLAYERCOLOR_GREEN_AND_BLACK`、旗・都市・ユニットの見た目と声はネイティブ・アメリカン、都市名 24（首都はオノンドーガ。オノンドーガとオナイダは本体のキー）。文明の志向は `TRAIT_FOREST_PEOPLE` |
| `LEADER_HIAWATHA`（ハイアワサ） | イロコイの指導者。AI の性格はリンカーンの複製（遺産の重み 20、平和の重み 10、防衛協定は満足から）、絵と外交の音楽はシッティング・ブル。好きな社会制度は代議制、フレーバーは生産 5・成長 2。防衛志向・農耕志向・森を育む |
| `UNIT_IROQUOIS_MOHAWK_WARRIOR`（モホーク戦士） | イロコイの固有の剣士。`BonusType` なし、`FeatureAttacks`・`FeatureDefenses` の森林・ジャングル 33。3D とボタンは犬戦士 |
| `BUILDING_IROQUOIS_LONGHOUSE`（ロングハウス） | イロコイの固有の溶鉱炉。生産 +10%、`FeatureYieldChanges` の森林で生産 +1。3D とボタンは溶鉱炉 |
| `CIVILIZATION_BRAZIL`（ブラジル帝国） | 新しい文明（2026-12-24）。初期技術は漁業・農業、色は `PLAYERCOLOR_GOLD_AND_BLACK`、旗・都市・ユニットの見た目と声はポルトガル、都市名 24（首都はリオデジャネイロ。リオデジャネイロ・サンパウロ・ヴィトーリアは本体のキー）。文明の志向は `TRAIT_JUNGLE_PEOPLE` |
| `LEADER_PEDRO_II`（ペドロ2世） | ブラジルの指導者。AI の性格はフリードリヒ2世の複製、絵と外交の音楽はジョアン2世。好きな社会制度は言論の自由、フレーバーは科学 5・文化 2。勤労志向・海洋志向・`TRAIT_CARNIVAL` |
| `TRAIT_CARNIVAL`（カーニバル、短縮名「祝祭」） | ペドロ2世の志向。`iWeLoveTheKingChance` 100 だけ。`Help` はない |
| `UNIT_BRAZIL_FATHERLAND_VOLUNTEER`（祖国義勇兵） | ブラジルの固有のライフル兵。`FeatureAttacks` の森林・ジャングル 25。3D とボタンはライフル兵 |
| `BUILDING_BRAZIL_BOTANICAL_GARDEN`（植物園） | ブラジルの固有の天文台。研究 +20%、`FeatureYieldChanges` のジャングルで商業 +1。3D とボタンは天文台 |
| `CIVILIZATION_VENICE`（ヴェネツィア共和国） | 新しい文明（2026-12-24）。初期技術は漁業・車輪、色は `PLAYERCOLOR_RED_AND_GOLD`、旗と声はローマ、都市とユニットの見た目はポルトガル、都市名 24、海沿いから開始。文明の志向は `TRAIT_RIALTO` |
| `LEADER_DANDOLO`（エンリコ・ダンドロ） | ヴェネツィアの指導者。AI の性格はハンニバルの複製、絵と外交の音楽はシャルルマーニュ。好きな社会制度は自由市場、フレーバーは金 5・軍事 2。金融志向・海洋志向・`TRAIT_FOURTH_CRUSADE` |
| `TRAIT_RIALTO`（リアルト、短縮名「市場」） | ヴェネツィアの文明の志向。`BuildingCosts` の企業の本社 7 つが 600、`Deals` の `iGoldLimitModifier` 100 と `bReexport`、`Abilities/bGoldTrading`、`bNoCorporationCompetition`。`Help` はない |
| `TRAIT_FOURTH_CRUSADE`（第四回十字軍、短縮名「十字軍」） | ダンドロの志向。`HireWar`（`bIgnoreAttitude` 1、`iMaxCities` 1、`CityCondition` は `bCoastal`、`iGarrison` 2）。`Help` はない |
| `UNIT_VENICE_GREAT_GALLEY`（大ガレー船） | ヴェネツィアの固有の三段櫂船。戦闘力 3、積載 2（陸上）、`iPower` 4。3D とボタンは三段櫂船 |
| `BUILDING_VENICE_ARSENALE`（アルセナーレ） | ヴェネツィアの固有の乾ドック。前提の技術は羅針盤。3D とボタンは乾ドック |
| `CIVILIZATION_AUSTRIA`（オーストリア帝国） | 新しい文明（2026-12-24）。神聖ローマの複製で、旗・声・見た目は神聖ローマ。初期技術は農業・採鉱、色は `PLAYERCOLOR_DARK_INDIGO_AND_WHITE`、都市名 24。文明の志向は `TRAIT_TU_FELIX_AUSTRIA` |
| `LEADER_MARIA_THERESA`（マリア・テレジア） | オーストリアの指導者。AI の性格・絵・外交の音楽はヴィクトリアの複製。好きな社会制度は世襲制、フレーバーは文化 5・成長 2。組織志向・防衛志向・`TRAIT_MOTHER_OF_THE_REALM` |
| `TRAIT_TU_FELIX_AUSTRIA`（汝は結婚せよ、短縮名「婚姻」） | オーストリアの文明の志向。`Marriage`（`iTurns` 30、`AttitudeThreshold` `ATTITUDE_PLEASED`、`iAttitudeChange` 2、`iMinCities` 3、`iMaxCities` 1、`bExtinction` 1、`iGarrison` 1）と `iAttitudeChange` 2。`Help` に結べる条件と AI が応じる条件（2026-12-26。条件の数値を変えたら直す） |
| `TRAIT_MOTHER_OF_THE_REALM`（国母） | マリア・テレジアの志向。`TraitGain/OnFriendly`（`bAll` 0）。`Help` はない |
| `UNIT_AUSTRIA_HUSSAR`（フサール） | オーストリアの固有の騎兵隊。移動力 3、撤退率 40%、`iPower` 17。3D とボタンは騎兵隊 |
| `BUILDING_AUSTRIA_COFFEE_HOUSE`（コーヒーハウス） | オーストリアの固有の雑貨商。幸福 +1、偉人の出現率 +25%。3D とボタンは雑貨商 |
| `LEADER_HENRY_NAVIGATOR`（エンリケ航海王子） | ポルトガルの 2 人目の指導者（2026-12-24）。AI の性格・絵・外交の音楽はジョアン2世の複製。好きな社会制度は宗教の組織化、フレーバーは科学 5・宗教 2。宗教志向・海洋志向・`TRAIT_BEYOND_THE_CAPE` |
| `TRAIT_BEYOND_THE_CAPE`（岬の向こう、短縮名「岬」） | エンリケ航海王子の志向。`Actions` 4 つ（`OnFarthestVoyage`、`iVoyagePercent` 15・25・35・50、`FreeTraits`、`Message`）。`Help` に岬ごとの能力 |
| `TRAIT_CAPE_BOJADOR`（ボジャドール岬） | 岬の向こうの 1 つ目。`IgnoreTechPrereqs/Techs` 光学 |
| `TRAIT_CAPE_BLANCO`（ブランコ岬） | 2 つ目。`iSeaMovesChange` 1 |
| `TRAIT_CAPE_VERDE`（ヴェルデ岬） | 3 つ目。`Regions/iDistantTradeRouteModifier` 50 |
| `TRAIT_CAPE_GOOD_HOPE`（喜望峰） | 4 つ目。`iCoastalTradeRoutes` 1 |
| `LEADER_CHARLES_I`（カルロス1世） | スペインの 2 人目の指導者（2026-12-24）。AI の性格・絵・外交の音楽はシャルルマーニュの複製。好きな社会制度は世襲。志向は `TRAIT_PERSONAL_UNION` だけ（基本志向なし） |
| `LEADER_CHARLES_V`（カール5世） | 神聖ローマの 3 人目の指導者（カルロス1世と同じ人物。2026-12-26 から選べる）。性格・絵・音楽はカルロス1世と同じ。`TRAIT_PERSONAL_UNION_SPAIN` |
| `TRAIT_PERSONAL_UNION`（同君連合、短縮名「同君」） | カルロス1世の志向。`PersonalUnion`。名前のキーは `TXT_KEY_TRAIT_PERSONAL_UNION_NAME`（`TXT_KEY_TRAIT_PERSONAL_UNION` は説明文の行） |
| `TRAIT_PERSONAL_UNION_SPAIN`（同君連合） | カール5世の志向。`PersonalUnion` の相手が `CIVILIZATION_SPAIN`・`LEADER_CHARLES_I` で、ほかは同じ。名前のキーは共通 |
| `LEADER_PHILIP_II`（フェリペ2世） | スペインの 3 人目の指導者（2026-12-24）。AI の性格・外交の音楽はイサベル1世の複製（`iRazeCityProb` は 0）、絵はジョアン2世の流用。好きな社会制度は官僚制、フレーバーは宗教 5・金 2。帝国主義志向・海洋志向・`TRAIT_WORLD_NOT_ENOUGH` |
| `TRAIT_WORLD_NOT_ENOUGH`（世界では足りない、短縮名「世界」） | フェリペ2世の志向。`TimeZones`（`iNumZones` 12、生産 5・商業 5）、`Actions`（`OnTimeZones`、`iTimeZones` 12、`iGoldenAgePercent` 100、`Message`） |
| `LEADER_NERVA`・`LEADER_TRAJAN`・`LEADER_HADRIAN`・`LEADER_ANTONINUS_PIUS`・`LEADER_MARCUS_AURELIUS`（五賢帝） | ローマの 3 人目の指導者と、その後継者（2026-12-24）。ローマの `Leaders` にあるのはネルウァだけで、ほかの 4 人は `StartLeader` がネルウァ。トラヤヌスはユリウス・カエサル、ほかはアウグストゥスの複製。基本志向は拡張・攻撃・防衛・金融・哲学を順に 1 つずつ足す |
| `TRAIT_ALIMENTA`・`TRAIT_LARGEST_EXTENT`・`TRAIT_HADRIANS_WALL`・`TRAIT_HADRIANS_AQUEDUCT`・`TRAIT_FULL_TREASURY`・`TRAIT_MEDITATIONS` | 五賢帝の固有志向。`TRAIT_FULL_TREASURY_PEACE`（平時）と `TRAIT_MEDITATIONS_WAR`（戦時）は、条件つきの子の志向 |
| `TRAIT_ADOPTION_TRAJAN`・`_HADRIAN`・`_ANTONINUS`・`_MARCUS`（後継者〜、短縮名「後継」） | 時代が来ると、前の皇帝の固有志向から得る志向。効果はなく、次の皇帝のプロジェクトの前提になる |
| `PROJECT_ADOPT_TRAJAN`・`_HADRIAN`・`_ANTONINUS`・`_MARCUS`（〜を養子に迎える） | 固有プロジェクト。費用 250・450・750・1150、チームで 1 回だけ（作れる都市は同時に 1 つ）。完成すると指導者が替わる（`Actions` の `LeaderType`）。ボタンは次の皇帝のもの |
| `CIVILIZATION_MINOA`（ミノアの海の王国） | 新しい文明（2026-12-24）。ギリシャの複製で、旗・声・見た目はギリシャ。初期技術は漁業・神秘主義、`iStartBiasCoastal` 100、色は `PLAYERCOLOR_CYAN_AND_GRAY`、都市名 24。文明の志向は `TRAIT_PALACE_STORES` |
| `LEADER_MINOS`（ミノス） | ミノアの指導者。AI の性格・絵・外交の音楽はペリクレスの複製。好きな社会制度は世襲制、フレーバーは成長 5・文化 2。防衛志向・海洋志向・`TRAIT_LABYRINTH_AND_TRIBUTE` |
| `TRAIT_PALACE_STORES`（宮殿の倉、短縮名「倉」） | ミノアの文明の志向。`FoodSharing`（`iPercent` 30、`iFullCityPercent` 100、`iDeliveryBonus` 50）。`Help` はない |
| `TRAIT_LABYRINTH_AND_TRIBUTE`（迷宮と貢ぎ物、短縮名「迷宮」） | ミノスの志向。`PeaceTribute`（`iTurns` 9、`iPayments` 3、`iPopulation` 1、`iMinWarSuccess` 10）、`PyOnWarDeclared`（`raiseLabyrinth`）。迷宮の説明は `Help` に手で書いてある |
| `PROMOTION_CRETAN_BOW`（クレタの弓） | クレタ弓兵の昇進。`ConditionalCombat/iInBorders` 25 |
| `UNIT_MINOA_CRETAN_ARCHER`（クレタ弓兵） | ミノアの固有の弓兵。先制攻撃 2、`PROMOTION_CRETAN_BOW`。3D とボタンは弓兵 |
| `BUILDING_MINOA_BULL_COURT`（牛跳びの中庭） | ミノアの固有のコロシアム。幸福 +2、文化 +2。3D とボタンはコロシアム |
| `LEADER_MAUI`（マウイ） | ハワイの 2 人目の指導者（2026-12-24）。AI の性格・絵・外交の音楽はカメハメハ1世の複製で、`iBasePeaceWeight` 6、`iMaxWarRand` 200、`iEspionageWeight` 130 など。好きな社会制度は自由市場、フレーバーは成長 5・文化 2。創造志向・海洋志向・`TRAIT_FISHHOOK_OF_MAUI` |
| `TRAIT_FISHHOOK_OF_MAUI`（神の釣り針、短縮名「釣り針」） | マウイの志向。`SeaCities`（`bFoundInOcean`、`IslandTerrain` 平原、`bIslandHills`、`bNoInlandCities`）、`PyOnCityFounded`（`addCityBonuses`: 魚・蟹・貝から 2 つ、1 つに漁船）。資源の説明は `Help` に手で書いてある |
| `LEADER_HOJO_TOKIMUNE`（北条時宗） | 日本の 3 人目の指導者（2026-12-24）。AI の性格・絵・外交の音楽は豊臣秀吉の複製で、`iBasePeaceWeight` 5、`iMaxWarRand` 300、`iRefuseToTalkWarThreshold` 12、`iBuildUnitProb` 35、`UNITAI_RESERVE_SEA` +50 など。好きな社会制度は封臣制、フレーバーは軍事 5・宗教 2。宗教志向・組織志向・`TRAIT_DIVINE_WIND` |
| `TRAIT_DIVINE_WIND`（神風、短縮名「神風」） | 時宗の志向。`FreePromotionSets` で全戦闘ユニットに `PROMOTION_COASTAL_GUARD`、`PyOnTurnStart` で `summonAtEnemyFleet`（3 ターン、2 回、3 ユニット以上）。台風の説明は `Help` に手で書いてある（数を変えたら直す） |
| `PROMOTION_COASTAL_GUARD`（異国警固） | `ConditionalCombat/iCoastal` 15 |
| `UNITCLASS_TYPHOON`・`UNIT_TYPHOON`（台風） | 検証用の嵐（`UNIT_TEST_STORM`）の複製。戦闘力 100、移動力 4、`bOnlyDefensive`、`bRivalTerritory`、生産不可。初期昇進は `PROMOTION_RAGING_WIND`。3D は FfH2 の Air Elemental から腕を消したもの（`ART_DEF_UNIT_TYPHOON`、`Assets/Art/Units/Typhoon/`、`fScale` 0.45。作り方は `tools/copy_unit_art.py` の先頭）。ボタンは仮に FfH2 のもの |
| `PROMOTION_RAGING_WIND`（荒ぶる風） | `bAIControl`。台風だけが持つ |
| `SPELL_TYPHOON`（暴風） | 台風だけが使う（`UnitClassPrereq`）。`iDamage` 30、`iRange` 1、`bImmuneTeam`、`bAllowAI`、`EFFECT_WIND_SWIRL` |
| `LEADER_GROTIUS`（グロティウス） | オランダの 2 人目の指導者（2026-12-25）。AI の性格・絵・外交の音楽はヴィレム1世の複製で、`iBasePeaceWeight` 8、`iMaxWarRand` 200、`iWonderConstructRand` 40、`iEspionageWeight` 50 など。好きな社会制度は自由市場、フレーバーは科学 5・金 2。哲学志向・海洋志向・`TRAIT_LAW_OF_WAR_AND_PEACE` |
| `TRAIT_LAW_OF_WAR_AND_PEACE`（戦争と平和の法、短縮名「国際法」） | グロティウスの志向。`JustWar`（5 つとも 1）、`FreePromotionSets` で全戦闘ユニットに `PROMOTION_JUST_WAR`。平和宮のことは `Help` に手で書いてある |
| `PROMOTION_JUST_WAR`（正戦） | `ConditionalCombat/iJustWar` 10 |
| `BUILDINGCLASS_PEACE_PALACE`・`BUILDING_PEACE_PALACE`（平和宮） | 世界遺産。`BUILDING_VATICAN` の複製から宗教と選挙を外したもの。`PrereqOrTraits` は `TRAIT_LAW_OF_WAR_AND_PEACE`、`bPrereqMetAllCivs`、`DiploVoteType` は `DIPLOVOTE_CONGRESS`、コスト 400、`iTeamsPrereq` 3、大科学者のポイント +2、文化 +4 |
| `LEADER_PHILIP_MACEDON`（フィリッポス2世） | ギリシャの 3 人目の指導者（2026-12-25）。AI の性格・絵・外交の音楽はアレクサンドロスの複製で、`iBasePeaceWeight` 2、`iMaxWarRand` 70、`iDogpileWarRand` 30、`iEspionageWeight` 150 など。好きな社会制度は世襲制、フレーバーは金 5・軍事 2。金融志向・騎馬志向・`TRAIT_GOLDEN_DONKEY` |
| `TRAIT_GOLDEN_DONKEY`（黄金のロバ、短縮名「ロバ」） | フィリッポス2世の志向。`FreePromotionSets` で槍兵・長槍兵・斧兵（ファランクス）に `PROMOTION_SARISSA`。諜報任務のほうは、任務の `PrereqOrTraits` がこの志向を指す（説明文は自動） |
| `PROMOTION_SARISSA`（サリッサ） | `ConditionalCombat/Facing`: `iFrontPercent` 50、`iRearPercent` -50（真横は 0） |
| `LEADER_HERACLES`（ヘラクレス） | ギリシャの 4 人目の指導者（2027-01-01）。絵・外交の音楽・AI の性格はアレクサンドロスの複製で、`iBasePeaceWeight` 5、戦争の `Rand` 3 つを 100 にして穏やかにした。好きな社会制度は奴隷制（オンパレに売られた話から）、フレーバーは軍事 5・成長 2。基本志向はなく、`TRAIT_TWELVE_LABORS` だけ |
| `TRAIT_TWELVE_LABORS`（十二の功業、短縮名「功業」） | ヘラクレスの志向。`Actions` 15 個（牡牛は 3 個）。どれも `iMaxTimes` 1。功業の名前は `TXT_KEY_LABOR_*`。説明文は自動。`bActionProgressScreen` 1（進み具合の画面） |
| `CIVILIZATION_FLORENCE`（フィレンツェ共和国） | 新しい文明（2027-01-01）。旗・ボタン・声はローマ、見た目はヨーロッパ。指導者は `LEADER_COSIMO` だけ |
| `LEADER_COSIMO`（コジモ・デ・メディチ） | AI の性格・絵・外交の音楽はオラニエ公ヴィレム1世の複製（戦争の `Rand` は 200・160・100、`iBasePeaceWeight` 8、`iWonderConstructRand` 40）。拡張志向・創造志向・`TRAIT_MEDICI_BANK` |
| `TRAIT_CITY_OF_FLOWERS`（花の都、短縮名「花都」） | フィレンツェの文明の志向。`CultureVictory`（1 都市、200%）、`ExtraCultureLevels`（140・170） |
| `TRAIT_MEDICI_BANK`（メディチ銀行、短縮名「銀行」） | コジモの志向。`iTradeRouteCultureToCapitalPercent` 20 |
| `UNIT_FLORENCE_CONDOTTIERE`（コンドッティエーレ） | 騎士の複製から、資源なし・`iCost` 100・`iUpgradeDiscount` 50・`FreePromotions` に `PROMOTION_CONDOTTA`（コンドッタ。`iGoldPerStrength` 200） |
| `BUILDING_FLORENCE_BOTTEGA`（ボッテガ） | 溶鉱炉の複製に、芸術家の枠 2 と `WorldWonderCommerceChanges`（文化 2） |
| `ESPIONAGEMISSION_BUY_CITY`（都市買収） | 検証用の任務（`ESPIONAGEMISSION_TEST_BUY_CITY`）の複製で、`PrereqOrTraits` が `TRAIT_GOLDEN_DONKEY`。`iBuyCityCostFactor` 30000、`BuyCity`（`bNoCapital`、`bArmy`、`iCostPerPopulation` 10、`iCostPerDefender` 25） |
| `CIVILIZATION_HITTITE`（ヒッタイト帝国） | 新しい文明（2026-12-25）。初期技術は採鉱・車輪、色は `PLAYERCOLOR_BLACK_AND_GREEN`、旗と声はシュメール、都市名 16（首都はハットゥシャ）。文明の志向は `TRAIT_SECRET_OF_IRON` |
| `LEADER_HATTUSILI`（ハットゥシリ3世） | ヒッタイトの指導者。AI の性格はハンムラビの複製（防衛協定に積極的）、絵と外交の音楽もハンムラビ。好きな社会制度は主従制。宗教志向・騎馬志向・`TRAIT_TREATY_OF_KADESH` |
| `TRAIT_SECRET_OF_IRON`（鉄の秘密、短縮名「鉄」） | ヒッタイトの文明の志向。`IgnoreTechPrereqs/Techs` 鉄器、`RivalTechCosts` 鉄器 100、`Reveal/Bonuses` 鉄。説明文は自動 |
| `TRAIT_TREATY_OF_KADESH`（カデシュ条約、短縮名「条約」） | ハットゥシリ3世の志向。`Abilities/bDefensivePactTrading`、`PyOnGameStart` で `forceGameOption`（永久同盟）。永久同盟のことは `Help` に手で書いてある |
| `UNIT_HITTITE_CHARIOT`（三人乗り戦車） | ヒッタイトの固有のチャリオット兵。戦闘力 5（本体 4）、コスト 35（30）、先制攻撃 1。3D とボタンはチャリオット兵 |
| `BUILDING_HITTITE_LION_GATE`（獅子の門） | ヒッタイトの固有の防壁。`ObsoleteSafeCommerceChanges` で文化 +2。3D とボタンは防壁 |
| `LEADER_SEJONG`（世宗大王） | 朝鮮の 2 人目の指導者（2026-12-25）。AI の性格・絵・外交の音楽は王建の複製。好きな社会制度は代議制、宗教は儒教。フレーバーは科学 5・文化 2。創造志向・農耕志向・`TRAIT_HALL_OF_WORTHIES` |
| `TRAIT_HALL_OF_WORTHIES`（集賢殿、短縮名「集賢」） | 世宗大王の志向。定住した偉人 7 種の `SpecialistGreatPeoplePoints` 各 3、`TECH_PAPER` で `TRAIT_HUNMINJEONGEUM` |
| `TRAIT_HUNMINJEONGEUM`（訓民正音、短縮名「正音」） | 集賢殿から紙で得る志向。`CityEffects`（条件なし）の `PopulationCommercePercents` 研究 20 |
| `LEADER_DIDO`（ディードー） | カルタゴの 2 人目の指導者（2026-12-25）。AI の性格と外交の音楽はハンニバルの複製、絵はハトシェプスト。好きな社会制度は世襲制。フレーバーは成長 5・金 2。金融志向・海洋志向・`TRAIT_OXHIDE` |
| `TRAIT_OXHIDE`（牛の皮、短縮名「牛皮」） | ディードーの志向。`bFoundInForeignTerritory`、`NewCityCultureLevel` 未熟、`iNonMilitaryProductionModifier` 25。説明文は自動 |
| `LEADER_BASIL_II`（バシレイオス2世） | ビザンチンの 2 人目の指導者（2026-12-25）。AI の性格・絵・外交の音楽はユスティニアヌス1世の複製。好きな社会制度は官僚制、宗教はキリスト教。フレーバーは軍事 5・金 2。組織志向・騎馬志向。固有の志向はなし（v4 以降で考える）。**2026-12-30、ユーザーの決定で 3.0 では隠した**（`CIV4CivilizationInfos.xml` のビザンチンの `Leaders` でコメントにした。指導者・絵・テキストは残してある。戻すときはコメントを外し、マニュアルと README の数を直す） |
| `TRAIT_THEMATA`（テマ制、短縮名「テマ」） | ビザンチンの文明の志向の 2 つ目（2026-12-28 にバシレイオス2世から移した）。中身はなく、`BUILD_THEME_FORT` の `PrereqOrTraits` の対象（説明文は固有の施設の行が出る） |
| `IMPROVEMENT_THEME_FORT`・`BUILD_THEME_FORT`（テマの砦） | 要塞とその建設の複製。施設は `ReplacedImprovement`、`AdjacentImprovementYieldChanges`（農場 1 つにつき商業 +1）、`iMaxPerCity` 1、`iRange` 2、`iHealRateChange` 10、`iRangeDefenseModifier` 25、`iPlotVisibilityChange` 1、`iAIWeight` 200。作業は `ReplacedBuild` が要塞で、時間と前提技術（数学）は同じ。3D とボタンは要塞 |
| `LEADER_ITZCOATL`（イツコアトル） | アステカの 2 人目の指導者（2026-12-25）。AI の性格・絵・外交の音楽はモンテスマの複製。好きな社会制度は封建制度。フレーバーは成長 5・軍事 2。帝国主義志向・農耕志向・`TRAIT_LAKE_CAPITAL` |
| `TRAIT_LAKE_CAPITAL`（湖上の都、短縮名「湖都」） | イツコアトルの志向。`Water/LakeYieldChanges` 食料 1・生産 1、`Abilities/bWaterWork`。`BUILD_CHINAMPA` の `PrereqOrTraits` の対象。説明文は自動 |
| `IMPROVEMENT_CHINAMPA`・`BUILD_CHINAMPA`（チナンパ） | 施設は検証用施設（湖）の複製で、食料 1・生産 1、`bWater`・`bRequiresLake`・`bMakesPassable`。作業は農場の建設の複製で、前提技術は建築学（`TECH_CONSTRUCTION`）、`UnitsFromBuild` が農場の建設。3D は漁船、ボタンは農場の建設 |
| `LEADER_ZIUSUDRA`（ジウスドラ） | シュメールの 2 人目の指導者（2026-12-25）。AI の性格・絵・外交の音楽はギルガメッシュの複製。好きな社会制度は世襲制。フレーバーは成長 5・宗教 2。宗教志向・農耕志向・`TRAIT_SHORE_OF_DILMUN` |
| `TRAIT_SHORE_OF_DILMUN`（ディルムンの岸、短縮名「彼岸」） | ジウスドラの志向。`MapWrap/bNoWrapX`・`bNoWrapY`・`bOwnerWrapX`・`bOwnerWrapY`、`FreePromotionSets` で艦船に `PROMOTION_WATERS_OF_DEATH`。説明文は自動 |
| `PROMOTION_WATERS_OF_DEATH`（死の水の渡し） | 無料の昇進（レベルアップでは選べない）。`Movement/ImpassablePlotPassages` の `FEATURE_ICE`（ダメージ 0）。ボタンは航海術 II |
| `CIVILIZATION_INDONESIA`（インドネシア帝国） | 新しい文明（2026-12-25）。初期技術は漁業・神秘主義、色は `PLAYERCOLOR_DARK_RED`、旗と声と絵の様式はクメール、都市名 18（首都はマジャパヒト）。文明の志向は `TRAIT_NUSANTARA` |
| `LEADER_GAJAH_MADA`（ガジャ・マダ） | インドネシアの指導者。AI の性格・絵・外交の音楽はスーリヤヴァルマン2世の複製。好きな社会制度は主従制。帝国主義志向・海洋志向・`TRAIT_SPICE_ISLANDS` |
| `TRAIT_NUSANTARA`（ヌサンタラ、短縮名「群島」） | インドネシアの文明の志向。`BuildingEffects` の空輸のタグ。説明文は自動 |
| `TRAIT_SPICE_ISLANDS`（香料諸島、短縮名「香料」） | ガジャ・マダの志向。3 つの資源の `PrereqOrTraits` の対象。`StartBias/BonusBiases` 50 ずつ、`PyOnCityFounded` で `grantNextBonus`。支給のことは `Help` に手で書いてある |
| `BONUS_NUTMEG`・`BONUS_CLOVES`・`BONUS_CINNAMON`（ナツメグ・クローブ・シナモン） | 香辛料の複製で、`iPlacementOrder` 7、`iMaxLatitude` 25、`iTilesPer` 40。絵は `ART_DEF_BONUS_NUTMEG` など（中身は香辛料と同じ）。大規模農場（フンの大規模農場も）で使える |
| `UNIT_INDONESIA_KRIS`（クリス剣士） | インドネシアの固有の剣士。`Actions` で、最初に戦闘に勝ったときに昇進を 1 つランダムに得る。3D とボタンは剣士 |
| `BUILDING_INDONESIA_CANDI`（チャンディ） | インドネシアの固有のモニュメント。`iGreatPeopleRateModifier` 25、時代遅れにならない（本体は天文学）。3D とボタンはモニュメント |
| `LEADER_ERIK_THE_RED`（赤毛のエイリーク） | ヴァイキングの 2 人目の指導者（2026-12-25）。AI の性格・絵・外交の音楽はラグナルの複製。好きな社会制度は世襲制。フレーバーは成長 5・金 2。拡張志向・海洋志向・`TRAIT_GREEN_ISLAND` |
| `TRAIT_GREEN_ISLAND`（緑の島、短縮名「緑」） | 赤毛のエイリークの志向。`CityFoundedTerrains`（`iRange` 1。ツンドラ → 草原、氷土 → 平原）、`FreePromotionSets` で陸上・海上の全ユニットに `PROMOTION_DRIFT_ICE`。説明文は自動 |
| `PROMOTION_DRIFT_ICE`（流氷渡り） | 無料の昇進（レベルアップでは選べない）。`PROMOTION_WATERS_OF_DEATH` の複製。ボタンは航海術 II |
| `CIVILIZATION_ASSYRIA`（アッシリア帝国） | 新しい文明（2026-12-25）。初期技術は農業・狩猟、色は `PLAYERCOLOR_GOLD_AND_BLACK`、旗と声はバビロニア、都市名 23（首都はアッシュール）。文明の志向は `TRAIT_TABLET_SPOILS` |
| `LEADER_TIGLATH_PILESER`（ティグラト・ピレセル3世） | アッシリアの指導者。AI の性格・絵・外交の音楽はギルガメシュの複製で、より好戦的。好きな社会制度は官僚制。帝国主義志向・騎馬志向・`TRAIT_IMPERIAL_PROVINCES` |
| `LEADER_ASHURBANIPAL`（アッシュールバニパル） | アッシリアの 2 人目の指導者。AI の性格・絵・外交の音楽はハンムラビの複製で、より好戦的。好きな社会制度は世襲制。哲学志向・騎馬志向・`TRAIT_SIEGE_OF_BABYLON` |
| `TRAIT_TABLET_SPOILS`（粘土板の戦利品、短縮名「粘土板」） | アッシリアの文明の志向。`Conquest/Knowledge`（20・20・10）。説明文は自動 |
| `TRAIT_IMPERIAL_PROVINCES`（帝国の属州、短縮名「属州」） | ティグラト・ピレセル3世の志向。`Borders/Occupation`（`iTurnsAfterPeace` 10、`iTurnsWithoutUnit` 5）。説明文は自動 |
| `TRAIT_SIEGE_OF_BABYLON`（バビロンの包囲、短縮名「包囲」） | アッシュールバニパルの志向。`Siege`（1・5・10・90）。説明文は自動 |
| `UNIT_ASSYRIA_SIEGE_TOWER`（攻城塔） | アッシリアの固有のカタパルト。`iBombardRate` 16（本体 8）、`bIgnoreBuildingDefense` 1、`bNoDefensiveBonus` 0。3D とボタンはカタパルト |
| `BUILDING_ASSYRIA_EKAL_MASHARTI`（エカル・マシャルティ） | アッシリアの固有の兵舎。`iOccupationTimeModifierPerCity` -10。3D とボタンは兵舎 |
| `LEADER_DUKE_OF_ZHOU`（周公旦） | 中国の 3 人目の指導者（2026-12-25）。AI の性格・絵・外交の音楽は始皇帝の複製で、より平和的。好きな社会制度は主従制、好きな宗教は儒教。組織志向・農耕志向・`TRAIT_ENFEOFFMENT` |
| `LEADER_PTOLEMY_III`（プトレマイオス3世） | エジプトの 3 人目の指導者（2026-12-25）。AI の性格と外交の音楽はペリクレスの複製、絵はアレクサンドロス。好きな社会制度は信教の自由。哲学志向・海洋志向・`TRAIT_BOOKS_OF_THE_SHIPS` |
| `TRAIT_ENFEOFFMENT`（封建、短縮名「封建」） | 周公旦の志向。`SplitEmpire`（1・1・`iRange` 4・`CivilizationTypes` 6 国）と `VassalLoyalty`（`bNoIndependence`）。説明文は自動 |
| `TRAIT_BOOKS_OF_THE_SHIPS`（船の書物、短縮名「書物」） | プトレマイオス3世の志向。`TechShare`（2・`ATTITUDE_FRIENDLY`・1）。説明文は自動 |
| `CIVILIZATION_RYUKYU`（琉球王国） | 新しい文明（2026-12-25）。初期技術は漁業・神秘主義、色は `PLAYERCOLOR_ORANGE_AND_GREEN`、旗は朝鮮、声は日本、海沿いから始まる、都市名 25（首都は首里）。文明の志向は `TRAIT_BRIDGE_OF_NATIONS` |
| `LEADER_SHO_SHIN`（尚真王） | 琉球の指導者。AI の性格は王建の複製で、より平和的。絵と外交の音楽は始皇帝。好きな社会制度は官僚制、好きな宗教は仏教。宗教志向・海洋志向・`TRAIT_AJI_OF_SHURI` |
| `TRAIT_BRIDGE_OF_NATIONS`（万国津梁、短縮名「津梁」） | 琉球の文明の志向。`bHumanCanBeVassal`・`MultipleMasters`（制限なし・筆記・25%・不満なし・1・1）・`iTributeDemandTurns` 20。説明文は自動 |
| `TRAIT_AJI_OF_SHURI`（首里に集う按司、短縮名「按司」） | 尚真王の志向。`CapitalBuildingEffects`（城: 1・1・1）。説明文は自動 |
| `UNIT_RYUKYU_TRIBUTE_SHIP`（進貢船） | 琉球の固有のキャラベル船。`iTradeMultiplier` 20（大商人は 200）。3D とボタンはキャラベル船 |
| `BUILDING_RYUKYU_GUSUKU`（グスク） | 琉球の固有の城。`iCost` 80（本体 100）、`ObsoleteTech` なし。3D とボタンは城 |
| `CIVILIZATION_QI`・`LU`・`YAN`・`JIN`・`WEY`・`SONG` | 周の諸侯の国（斉・魯・燕・晋・衛・宋）。`bPlayable`・`bAIPlayable` 0、文明の志向と固有はなし。初期技術は農業・採鉱、都市名は 10 ずつ、旗と声は中国 |
| `LEADER_TAIGONG_WANG`・`BOQIN`・`DUKE_OF_SHAO`・`SHU_YU`・`KANG_SHU`・`WEIZI_QI` | 諸侯の君主（太公望・伯禽・召公・唐叔虞・康叔・微子啓）。基本志向 2 つだけ。挨拶は共通の `AI_DIPLO_FIRST_CONTACT_LEADER_ZHOU_LORD_1` |
| `LEADER_ODA_NOBUNAGA`（織田信長） | 日本の 4 人目の指導者（2026-12-25）。AI の性格・絵・外交の音楽は徳川家康の複製で、`iMaxWarRand` 50、`iLimitedWarRand` 50、`iBaseAttackOddsChange` 4、`UNITAI_ATTACK_CITY` +50 など。好きな社会制度は自由市場、嫌いな社会制度は神権政治。フレーバーは軍事 5・金 2。攻撃志向・金融志向・`TRAIT_BURNING_OF_HIEI` |
| `TRAIT_BURNING_OF_HIEI`（比叡山焼き討ち、短縮名「焼討」） | 信長の志向。`Religion/bNoStateReligion`、`PyOnCityAcquired` の `offerReligionErasure`（建造物 1 つに金 10、無政府 1 ターン、態度 -3）。焼き討ちの説明は `Help` に手で書いてある（数を変えたら、`PROJECT_BURN_HOLY_CITY` と一緒に直す） |
| `PROJECT_BURN_HOLY_CITY`（聖都焼き討ち） | 固有プロジェクト。費用 100、`bPrereqHolyCity`、回数の制限なし、`iAIWeight` 30、`PyOnBuilt` で `eraseHolyCityReligions`（数は志向と同じ）。ボタンは略奪 |
| `LEADER_MEDB`（メイヴ） | ケルトの 3 人目の指導者（2026-12-25）。AI の性格・絵・外交の音楽はブーディカの複製で、貢ぎ物の要求が多く、断られると不意打ちしやすい。好きな社会制度は主従制、欲しい資源は牛。フレーバーは金 5・軍事 2。金融志向・拡張志向・`TRAIT_CATTLE_RAID` |
| `TRAIT_CATTLE_RAID`（クアルンゲの牛捕り、短縮名「牛捕り」） | メイヴの志向。効果のタグはなく、`PROJECT_CURSE_OF_MACHA` を作る条件にだけ使う。説明は `Help` に手で書いてある |
| `PROJECT_CURSE_OF_MACHA`（マハの呪い） | 固有プロジェクト。多神教、費用 200、`iStockPerEra` 1、`iCostGrowthPercent` 50。`Actions` は 2 つ: 効果（`stopTheWorld`、`scaleBySpeed(2, 'Anarchy')` ターン、交戦中の文明は 2 倍）と、AI のための `bAtWar`・`iAIValue` 100（隠し。戦争中のメッセージも出す）。ボタンは多神教の技術 |
| `LEADER_CROMWELL`（クロムウェル） | イギリスの 5 人目の指導者（2027-01-02）。AI の性格はナポレオンの複製、絵はオラニエ公ヴィレム1世、外交の音楽はエリザベス。好きな社会制度は神権政治、嫌いな社会制度は世襲統治（-3・0%）。フレーバーは軍事 5・宗教 2。騎馬志向・カリスマ志向・`TRAIT_NEW_MODEL_ARMY`・`TRAIT_NAVIGATION_ACTS` |
| `TRAIT_NEW_MODEL_ARMY`（ニューモデル軍、短縮名「鉄騎」） | クロムウェルの志向。`FreePromotionSets` で、全兵科に `PROMOTION_NEW_MODEL_ARMY`（`CivicCombatPercents`: 世襲統治 25・`bNotOwnCivic` 1）。ボタンは戦闘術Ⅴ |
| `TRAIT_NAVIGATION_ACTS`（航海法、短縮名「航海」） | クロムウェルの 2 つ目の志向（2027-01-02）。`IncomingTradeRoutes`（`bPreferred` 1・`iTradeRoutePercent` 25） |
| `CIVILIZATION_SCYTHIA`（スキタイ） | 新しい文明（2027-01-02）。旗・ボタン・声・見た目はモンゴル。指導者は `LEADER_TOMYRIS` だけ |
| `LEADER_TOMYRIS`（トミュリス） | AI の性格・絵・外交の音楽はブーディカの複製（戦争の `Rand` は 120・120・100、`iBasePeaceWeight` 4）。好きな社会制度は主従制。創造志向・騎馬志向・`TRAIT_SKIN_OF_BLOOD` |
| `TRAIT_BLOOD_BROTHERS`（義兄弟の杯、短縮名「義兄弟」） | スキタイの文明の志向。`ExtraTrainedUnits`（騎乗ユニット、`iExperiencePercent` 50）と `StartBias`（馬 50・平原 10） |
| `TRAIT_SKIN_OF_BLOOD`（血の革袋、短縮名「革袋」） | トミュリスの志向。`Actions` の `OnCombatWon` で `iHeal` 30 |
| `UNIT_SCYTHIA_SAKA_HORSE_ARCHER`（サカの弓騎兵） | 弓騎兵の複製から、資源なし・`iCombat` 5・`iFirstStrikes` 2 |
| `BUILDING_SCYTHIA_KURGAN`（クルガン） | モニュメントの複製から、`iBaseFreeUnits` 2・`ObsoleteTech` なし |
| `PROJECT_CRYSTAL_PALACE`（水晶宮の万国博覧会） | ヴィクトリアの固有プロジェクト（2027-01-01）。蒸気機関、費用 1000、チームに 1 つ、`iTechShare` 3。`Actions` で世界の偉人 1 人につき文化 100（`iAIValue` 30）。数は志向の `Help` にも手で書いてある。ボタンは蒸気機関の技術 |

## イブラヒム（スレイマンの宰相。2027-01-02）

Civ6 の固有総督がもと。諸子百家（定住させて使い捨て、態度も固定）と違い、1 人を育てて、駐在先を選ぶ。

- `UNIT_IBRAHIM`: 官吏（`TECH_CIVIL_SERVICE`）を得ると首都に 1 回だけ現れる。ルネサンス以降に始まるゲームでは開始のとき。大スパイの複製（見えない、敵の領土に入れる、移動 2）で、特別奇襲を持つ。戦えず、諜報任務はできない。
- 兵科は専用の `UNITCOMBAT_IBRAHIM`（ユーザーの指定。スパイなどの兵科と共用すると、将来スパイに昇進を付けるときに称号まで取れてしまう）。
- 経験値: 3 ターンごとに 1（標準の速度）、37 まで（`PROMOTION_IBRAHIM_FAVORITE`「スルタンの寵臣」の `FreeXP`）。最初の称号まで 6 ターン、5 つで約 80 ターン、6 つで約 110 ターン。大将軍と部族の村の経験値は受け取らない（`bNoGrantedExperience`。ユーザーの指摘: 大将軍 1 人で一度に 4 つの称号が取れた）。

| 称号 | 駐在先 | 効果 |
|---|---|---|
| パシャ | 自国の都市 | 軍事ユニットの生産 +20% |
| 鷹匠頭 | 自国の都市 | 2 タイル以内の自軍の戦闘力 +10% |
| 総司令官 | 敵の都市 | その都市を攻撃する自軍の戦闘力 +10% |
| 門衛長 | 平和な他国の首都 | 態度が 10 ターンごとに +1（+3 まで）。去ると 10 ターンごとに 1 ずつ戻る |
| 小姓頭 | 他国・敵の首都 | 戦争計画と、態度の隠れた部分が見える |
| 大宰相 | 敵の首都 | 必ず交渉に応じる（条件を受けるかは AI の判断） |

- 未定: 強すぎるときに「立法者」のどれを外すか。

## 確認の記録

- 2026-11-07: 日本の武士道をゲーム内で確認（ユーザーの確認）
- 2026-11-23: ローマのアッピア街道に、建設した都市から首都への道路を足した（ユーザーの指定。Civ6 のローマの能力。Civ6 の交易路の射程 15 タイルは強すぎるので 6 タイルにした）
- 2026-11-29: 既定値のタグを消した文明の昇進と検証用の昇進が、エラーなく読み込まれることを確認した（ユーザーの確認）
- 2026-11-29: 志向の戦闘のタグを昇進に移したあとの文明（フランス・ペルシャ・ナポレオン・ブーディカ、兵科を並べていた 14 の組）を確認した（ユーザーの確認）
- 2026-12-10: スターリンのチェカの接触前の諜報の蓄積（説明の行）と、インノケンティウス3世の勤労・哲学を、指導者を選ぶ画面で確認した（ユーザーの確認）
- 2026-12-10: ハワイ（カメハメハ1世）をゲーム内で確認した（ユーザーの確認。人間のハワイで、外洋の開始から。AI のハワイは未確認）
- 2026-12-10: 豊臣秀吉（天下人、白兵と火器の築城、一夜城、宣戦したとき・されたときの大返し）をゲーム内で確認した（ユーザーの確認。人間の秀吉。AI の築城と道路は未確認）
- 2026-12-12: ヴァンダル（ガイセリック）をゲーム内で確認した（ユーザーの確認。戦士分与地の無料ユニット維持枠、ヴァンダル船団の輸送容量 4、視界の中に蛮族が出ないこと。AI のヴァンダルは未確認）
- 2026-12-13: ケネディ（ニューフロンティア: 指導者を選ぶ画面の説明、ペディア、誰も持っていない技術の研究費）をゲーム内で確認した（ユーザーの確認。人間のケネディ。宇宙船の効果と AI のケネディは未確認）
- 2026-12-13: フリードリヒ2世（世界の驚異: 指導者を選ぶ画面の説明、ペディア、前提技術なしの研究）をゲーム内で確認した（ユーザーの確認。人間のフリードリヒ2世。AI のフリードリヒ2世は未確認）
