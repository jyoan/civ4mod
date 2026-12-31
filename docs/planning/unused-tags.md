# 実在の文明が使っていないタグ

この Mod で足したタグのうち、実在の文明・指導者・ユニットなどがまだ使っていないものの一覧。文明や志向を考えるときの材料にする。仕様は `docs/tags/` をタグ名で Grep する。

- 調べた日: 2026-12-31（`civ-design` の XML）
- 数え方: Mod の Schema にあって BtS の Schema にないタグを、名前に `TEST` の付かない項目が使っているかで判定した。志向は、実在の文明・指導者・社会制度などから得られるものだけを数えた（データだけ残した志向は「使っていない」）
- 値が `0`・`NONE`・空のものは「使っていない」に数えた
- 除いたもの: 3.0 のあとで名前を変えたタグの旧名、`CityCondition` のように複数のタグで共有する条件の子タグ
- BtS の社会制度・建物と同じ名前の志向のタグも、志向としては Mod で足したものなので入れた

## 志向（`TraitInfo`）

### 都市と人口

| タグ | 効果 |
|---|---|
| `iLargestCityHappiness` | 人口の多い都市（マップの目標都市数まで）の幸福 |
| `iHappyPerMilitaryUnit` | 都市にいる軍事ユニット 1 つごとの幸福 |
| `bNoUnhealthyPopulation`、`bBuildingOnlyHealthy` | 人口による不衛生、建物による不衛生がなくなる |
| `iFoodKept` | 成長のあとに食料を % 残す |
| `iNewCityPopulation` | 建設した都市の人口 |
| `iMaxCitiesPercent` | 建設できる都市の数の上限（マップの目標都市数の %） |
| `BuildingHealthChanges` | 決まった建物の衛生 |
| `BonusHappinessChanges`、`BonusHealthChanges` | 決まった資源による幸福・衛生 |
| `CommerceHappinesses`、`CommerceHealths` | 商業の配分による幸福・衛生 |
| `iAllCityDefense`、`iBombardDefense` | 都市の防御、砲撃への耐性 |
| `iEspionageDefense` | 諜報への防御 |
| `iMaxNationalWondersPerCity` | 1 都市に建てられる国家遺産の数 |

### 産出と商業

| タグ | 効果 |
|---|---|
| `YieldChanges` | 全都市の産出 |
| `BonusYieldChanges`、`ImprovedBonusYieldChanges` | 資源のあるタイルの産出 |
| `RiverPlotYieldChanges` | 川沿いのタイルの産出 |
| `BonusProductionModifiers` | 決まった資源があるときの生産 % |
| `HappyYieldPercents`、`HappyCommercePercents`、`HealthyYieldPercents` | 余剰の幸福・衛生が産出や商業になる |
| `AngryYieldChanges`、`AngryCommerceChanges` | 不満な市民からの産出・商業 |
| `UnhealthyYieldChanges`、`UnhealthyCommerceChanges` | 不衛生からの産出・商業 |
| `SpecialistExtraYields`、`SpecialistExtraCommerces` | すべての専門家の産出・商業 |
| `ImprovementSpecialistThresholds` | 決まった施設 N か所ごとに無償の専門家 |
| `WorldWonderYieldChanges`、`GlobalWorldWonderYieldChanges` | 世界遺産の数による産出 |
| `iImprovementUpgradeRateModifier`、`bImprovementUpgradeUnworked` | 小屋などの成長の速さ、市民なしの成長 |
| `iTradeRouteModifier` | 交易路の収入 % |
| `iTradeRouteCulturePercent` | 交易路の相手の外国都市に、自分の文化も入る（2026-12-31 に追加） |
| `bKeepTradeRoutesDuringWar` | 戦争で外国との交易路が切れない（2026-12-31 に追加） |
| `Religion/NaturalSpread` | すでに宗教がある都市にも、宗教が自然に広まる（2026-12-31 に追加） |
| `bUnsettleGreatPeople` | 定住した偉人をユニットに戻す |

### 維持費と生産コスト

| タグ | 効果 |
|---|---|
| `iMaintenanceModifier`、`iDistanceMaintenanceModifier`、`iCorporationMaintenanceModifier` | 都市・距離・企業の維持費 % |
| `iBaseFreeUnits`、`iBaseFreeMilitaryUnits`、`iFreeMilitaryUnitsPopulationPercent` | 無料で維持できるユニットの数 |
| `iGoldPerUnit`、`iGoldPerMilitaryUnit` | ユニット 1 体ごとの維持費 |
| `iUnitCostModifier`、`iBuildingCostModifier` | ユニット・建物の生産コスト % |

### 宗教

| タグ | 効果 |
|---|---|
| `iStateReligionHappiness`、`iStateReligionHealth`、`iNonStateReligionHappiness` | 国教・国教以外の宗教による幸福と衛生 |
| `iStateReligionGreatPeopleRateModifier`、`iStateReligionUnitProductionModifier`、`iStateReligionBuildingProductionModifier`、`iStateReligionFreeExperience` | 国教のある都市の偉人・生産・経験値 |
| `iReligionSpreadChange` | 宣教師の布教の成功率 |

### 軍事

| タグ | 効果 |
|---|---|
| `iMilitaryProductionModifier`、`DomainProductionModifiers` | 軍事ユニット、陸・海・空ごとの生産 % |
| `iFreeExperience`、`DomainFreeExperiences` | 新しいユニットの経験値 |
| `iExpInBorderModifier` | 国境内の戦闘の経験値 % |
| `iHealRateChange` | 都市での回復 |
| `Commander` | 指揮官が習得した戦術を全軍に広める（徴姉妹の試作） |
| `CombatLevel` | 文明の戦闘レベルで全軍が強くなる |
| `iSummonDuration` | 呪文で召喚したユニットの寿命 |

### 規則と技術

| タグ | 効果 |
|---|---|
| `RuleChanges` | BtS の定数を持ち主だけ変える（回復、川越しの攻撃、成長に要る食料、偉人の必要値など） |
| `CivicRules` | 社会制度の規則（外国との交易なし、企業なしなど）を志向から与える |
| `PeaceAnger` | 平和が続くと不満が出る |
| `iTechCostModifier` | 研究コスト % |
| `FreeTechs` | 開始時の技術 |
| `NoTechProcesses` | 技術なしで富・研究・文化の生産 |

### ノードの中で使っていないタグ

◎ はノードごと未使用。

| ノード | 使っていないタグ |
|---|---|
| `Reveal` | `bWonderProduction`（建造中の遺産）、`bWarPlans`（戦争計画）、`bHiddenAttitude`（隠れた態度補正） |
| `Borders/ExtendAlong` ◎ | 森・道をたどって国境が伸びる（v4 の試作） |
| `Borders` | `PassableFeatures`、`bNoGlobalWarming` |
| `Borders/Occupation` | `bRetakeOnEnter` |
| `Religion` | `iHealth`、`Yields`、`YieldPercents` |
| `CityEffects` | `iHealth`、`iFreeSpecialist`、`iTradeRoutes`、`bFreshWater`、`CommerceChanges`、`PopulationYieldPercents`、`YieldModifiers`、`CommerceModifiers` |
| `BuildingEffects` | `iAnarchyModifier`、`iHurryAngerModifier`、`iAirUnitCapacity`、`bAllowsNukes`、`bNukeImmuneBuildings`、`GlobalSeaPlotYieldChanges` |
| `Abilities` | `bOpenBordersTrading`、`bPermanentAllianceTrading`、`bVassalStateTrading`、`bMapTrading`、`bTechTrading`、`bBridgeBuilding`、`bIrrigation`、`bIgnoreIrrigation`、`bExtraWaterSeeFrom`、`bRiverTrade`、`iFeatureProductionModifier`、`DomainExtraMoves`、`CommerceFlexible` |
| `ConditionalFreeTraits` | `StateReligion`、`bNoStateReligion`、`EraMax`、`PrereqCivic`、`bFavoriteCivic`、`iMinUnitsKilled`、`iMinCitiesConquered`、`bNoGoldenAge`、`bAnarchy`、`bNoAnarchy`、`iMinCities`、`iMaxCities`、`PrereqBuildingClass`、`bVassal`、`bHasVassal`、`iMinScoreRank`、`PyCondition`、`PyConditionText` |
| `CapitalBuildingEffects` | `YieldChanges`、`CommerceChanges` |
| `BuildingEraChanges` | `YieldChanges` |
| `CityPlotBuildingProductionModifiers` | `FeatureType`、`BuildingClassType`、`SpecialBuildingType`、`bWorldWonders` |
| `CityFoundedUnits` | `iNumUnits`、`CityCondition` |
| `FoodProduction` | `bUnits`、`bBuildings`、`bNationalWonders`、`bProjects` |
| `Hurrys` | `bWorldWondersOnly`、`bNationalWondersOnly`、`iCostModifier` |
| `NoObsolescence` | `bAllBuildings`、`bAllBonuses`、`Bonuses` |
| `TimeZones` | `CommerceModifiers` |
| `GoldenAge` | `iSeaMovesChange` |
| `Water` | `LakeYieldChangesPerEra` |
| `FeatureEffects` | `ProductionChanges` |
| `CultureFlip` | `bNoFlip` |
| `Conquest` | `bNoAutoRaze`、`Knowledge/bTechFromBarbarians` |
| `Siege` | `iFoodPercent` |
| `FreePromotionSets` | `bFreePromotionExistingUnits` |
| `StackPromotions` | `bStackHeldOnly` |
| `UpgradeAnywhereUnitCombats` | `bExcludeEnemyTerritory` |
| `Deals` | `iCityValueModifier` |
| `LendLease` | `iAttitudeLimit` |
| `HireWar` | `iPriceModifier`、`iTurns`、`bTotalWar` |
| `Submission` | `iPowerModifier` |
| `VassalLoyalty` | `bAllVassals`、`iAttitude` |
| `MultipleMasters` | `iMaxMasters`、`iMaxBonusMasters` |
| `SplitEmpire` | `iMinCities`、`iMaxColonies` |
| `FoundingVassal` | `CivilizationType`、`LeaderType`、`bTechCostMember` |
| `FoundingOverlord` | `HandicapType`、`CivilizationTypes`、`iMinAreaPlots`、`iPeaceGoldenAgePercent`、`iCityGoldenAgePercent`、`iEliminateGoldenAgePercent` |
| `TraitGain` | `RandomBasic/iTurns`、`OnFriendly/bAll` |
| `Barbarian` | `bSpawnInSight` |
| `Events` | `iChanceChange`、`bNoFirstDelay` |
| `StartBias` | `iCoastal`、`iLake`、`Latitudes`、`SeaStart/iMinLandDistance`、`SeaStart/iMaxLandDistance` |
| `MapWrap` | `bWrapX`、`bWrapY`、`bMeltIce` |

### Python のフック

同じ出来事は `Actions` でも書ける（`PyOn...` → `On...`）。実在の志向が `Actions` で使っている出来事は `OnCityAcquired`・`OnFarthestVoyage`・`OnTimeZones` の 3 つだけで、下の表はどちらでも使っていないもの。

| 分野 | フック |
|---|---|
| 時間と技術 | `PyOnEndTurn`、`PyOnEraChanged`、`PyOnTechAcquired`、`PyOnGoldenAgeEnd` |
| 都市 | `PyOnCityGrowth`、`PyOnCityHurry`、`PyOnCityRazed`、`PyOnCityLiberated`、`PyOnCultureExpansion`、`PyOnOtherWonderBuilt` |
| 戦闘とユニット | `PyOnUnitBuilt`、`PyOnUnitPromoted`、`PyOnUnitKilled`、`PyOnUnitLost`、`PyOnCombatWon`、`PyOnCombatLost`、`PyOnPillage`、`PyOnPillaged` |
| 宗教と企業 | `PyOnReligionSpread`、`PyOnOtherReligionFounded`、`PyOnStateReligionChanged`、`PyOnCorporationSpread` |
| 社会制度 | `PyOnCivicChanged`、`PyOnAnarchyStart`、`PyOnAnarchyEnd` |
| 外交 | `PyOnFirstContact`、`PyOnPeaceMade`、`PyOnVassalGained`、`PyOnVassalLost`、`PyOnBecameVassal`、`PyOnFreedFromMaster` |
| 探検 | `PyOnGoodyReceived` |

## 建物（`BuildingInfo`）

| 分野 | タグ |
|---|---|
| 建てる条件 | `PrereqAndSettledSpecialists`、`PrereqOrSettledSpecialists`（定住した偉人）、`PrereqOrBuildingClasses`、`PrereqNotInCityBuildingClasses`、`CityPrereqs`、`PrereqAndCivics`、`PrereqOrCivics` |
| 育つ建物 | `TechChanges`（技術で効果が増える）、`iHappinessPercentPerPopulation`、`iHealthPercentPerPopulation`（人口で増える）、`GlobalBuildingExtraCommerces`（ほかの建物の商業が増える） |
| 産出 | `BonusCommerceChanges`、`BonusYieldChanges`、`WorldWonderYieldChanges`、`WorldWonderCommerceChanges`、`GlobalWorldWonderYieldChanges`、`GlobalWorldWonderCommerceChanges`、`AngryYieldChanges`、`AngryCommerceChanges`、`UnhealthyYieldChanges`、`UnhealthyCommerceChanges` |
| 都市 | `iPlotRadius`、`PlotRadiusCultureLevel`（都市圏の半径）、`iNewCityPopulation`、`bNewCityStateReligion`、`NewCityCultureLevel`、`iOccupationTimeModifier` |
| そのほか | `UpgradeAnywhereUnitCombats`、`Actions`、`PyOnBuilt`、`PyOnBeginTurn`、`PyOnCityAcquired`、`PyOnCityLost` |

## 社会制度（`CivicInfo`）

`UnitCombatFreeExperiences`、`UnitCombatProductionModifiers`、`UnitCombatUpgradeDiscounts`、`UpgradeAnywhereUnitCombats`、`FoodProduction`、`AngryYieldChanges`、`AngryCommerceChanges`、`UnhealthyYieldChanges`、`UnhealthyCommerceChanges`、`Actions`、`PyOnAdopt`、`PyOnRevoke`、`PyOnBeginTurn`

## 昇進（`PromotionInfo`）

| 分野 | タグ |
|---|---|
| 状態の昇進 | `Expire`（時間や戦闘で消える）、`CombatPromotions` の `Victory`・`iVictoryChance`・`Apply`・`iApplyChance`・`iStealChance` |
| 戦利品 | `CombatSpoils` の `iGold`・`iGoldStealMax`・`iCapturePercent`・`CapturePrereqTech`・`iHealPercent`、`Enslavement/UnitClasses` |
| 戦闘力 | `BonusAffinities`（資源の数）、`ConditionalCombat` の `iFlatland`・`iDefense`・`TechGap/iPerTech`・`Facing/iSidePercent`・`AttackFromFeatures` |
| 移動 | `Movement/iRiverCrossingDamagePercent`、`ImpassablePlotPassage` の `iExtraMoveCost`・`bRemoveFeature` |
| そのほか | `BarbarianExperience`、`FeatureSpreads`（歩いた所に森などをまく）、`Shipwreck/iHealthPercent`、`iAIWeight`、`PyOn...`（13 個すべて） |

## ユニット（`UnitInfo`）

`CityPrereqs`、`BonusAffinities`、`iUpgradeDiscount`、`PyOn...`（`PyOnCreated` を除く 12 個）

## 呪文（`SpellInfo`）

実在の文明の呪文は 6 つだけで、ほとんどのタグが空いている。主なもの:

| 分野 | タグ |
|---|---|
| 1 回だけの大技 | `bGlobal`（1 ゲームに 1 回）、`bIgnoreHasCasted`、`bRemoveHasCasted` |
| 使う条件 | `iCasterMinLevel`、`UnitCombatPrereq`、`UnitInStackPrereq`、`BuildingPrereq`、`BuildingClassOwnedPrereq`、`StateReligionPrereq`、`CivilizationPrereq`、`CorporationPrereq`、`TechPrereq`、`FeatureOrPrereq1`・`2`、`ImprovementPrereq`、`PromotionPrereq2`、`PromotionInStackPrereq`、`bInBordersOnly`、`bInCityOnly`、`bAdjacentToWaterOnly` |
| 代償 | `bSacrificeCaster`、`iCost`、`iDelay`、`iMiscastChance`、`PyMiscast`、`iChangePopulation` |
| 効果 | `CreateUnitType`（と関連の 5 個）、`ConvertUnitType`、`CreateBuildingType`、`CreateFeatureType`、`CreateImprovementType`、`SpreadReligion`、`iImmobileTurns`、`iDamageLimit`、`AddPromotionType2`・`3`、`RemovePromotionType2`・`3` |

## そのほか

| Info | タグ |
|---|---|
| 施設（`ImprovementInfo`） | `iUniqueChance`・`bImpassable`（世界に 1 つの名所）、`PrereqOrTraits`、`iUniqueRange`、`iMaxPerPlayer`、`iPassageMoveCost`、`bClaimsPlot`・`Outpost`・`bUpgradeUnworked`（オーストラリア用に作成）、`Actions`、`PyOnBuilt`、`PyOnPillage`、`PyOnPillaged` |
| 資源（`BonusInfo`） | `YieldModifiers`、`CommerceModifiers`、`iGreatPeopleRateModifier`、`iMaintenanceModifier`、`FreePromotion`、`iHealChange`、`iHealChangeEnemy`、`iDiscoverRandModifier`、`bModifierPerBonus`、`bGraphicalOnly`、`Wander/bStopImprovement` |
| 指導者（`LeaderHeadInfo`） | `Agendas`、`LiberateAttitudeThreshold`、`DislikedReligions`、`BonusPreferences/iAttitude` |
| 文明（`CivilizationInfo`） | `UniqueBuilds`、`StartBiasLatitudes`、`StartBiasTerrains`、`StartBiasFeatures`、`StartBiasBonuses`（開始位置の好みは志向の `StartBias` で書いている） |
| 宗教・企業 | `Actions`、`PyOnFounded`、`PyOnSpread`、`iAIWeight`、`FontSymbolOf` |
| 技術（`TechInfo`） | `FreeTraits`、`DisableTraits`、`Actions`、`PyOnDiscovered` |
| 専門家（`SpecialistInfo`） | `iHealth` |
| 決議（`VoteInfo/Crusade`） | `CrusaderTraits`、`TargetTraits`、`bEndOnConversion` |

作業・諜報任務・イベント・生産の種類・プロジェクトのタグは、どれも使われている。

## データはあるが、だれも持たない志向

`TRAIT_ANGKOR`、`TRAIT_ARMY_STATE`、`TRAIT_BEDOUIN`、`TRAIT_CHINAMPA`、`TRAIT_GREAT_TEMPLE`、`TRAIT_HANGING_GARDENS`、`TRAIT_HOMESTEAD`、`TRAIT_INDUSTRIAL_POWER`、`TRAIT_PAX_TOKUGAWA`
