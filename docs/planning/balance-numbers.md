# 志向の数値の一覧

2027-01-01 に XML から機械的に抜き出したもの（選べる文明だけ。開始位置の補正は省く）。産出は [食料,生産,商業]、商業は [金,研究,文化,諜報] の順。`PopulationCommercePercents`・`HealthyCommercePercents`・`RiverEdgeYieldPercents` などは 1/100 単位。

条件で得る志向（`→`）も並べてある。

| 文明・指導者 | 志向 | 数値 |
|---|---|---|
| **AMERICA** | 独立宣言 `DECLARATION_OF_INDEPENDENCE` | FoundingOverlord CIVILIZATION_MOTHER_COUNTRY LEADER_KING<br>iTributeDemandTurns 10 |
| WASHINGTON | ミニットマン `MINUTEMEN` | FreePromotionSets {{{PROMOTION_DELAWARE bFreePromotion=1}} bFreePromotionAllUnitCombats=1 {DOMAIN_LAND}} {{{PROMOTION_SONS_OF_LIBERTY bFreePromotion=1}} bFreePromotionAllUnitCombats=1}<br>昇進 DELAWARE: bRiver 1<br>昇進 SONS_OF_LIBERTY: ConditionalCombat iFormerMaster=25 |
| WASHINGTON | →ミニットマン（戦時） `MINUTEMEN_WAR` | PyOnGained createCityConscripts(pPlayer, 3) |
| FRANKLIN_ROOSEVELT | 民主主義の兵器廠 `ARSENAL_OF_DEMOCRACY` | LendLease bLendLease=1 iResearchPercent=50 iGoldPercent=25 iAttitudeChange=1 bOpenBordersOnly=1 bMilitaryOnly=1 |
| LINCOLN | 奴隷解放 `EMANCIPATION` | NoTechCivics CIVIC_EMANCIPATION<br>NoAnarchyCivics CIVIC_EMANCIPATION |
| LINCOLN | →奴隷解放宣言 `EMANCIPATION_ACT` | iFreeSpecialist 1 |
| KENNEDY | ニューフロンティア `NEW_FRONTIER` | KnownTechCost iUnknownModifier=-15<br>BuildingEffects iGlobalSpaceProductionModifier=50<br>Spaceship iLaunchDelayPercent=-25 iLaunchSuccessChange=10 |
| **ARABIA** | 最後の預言者 `LAST_PROPHET` | bClaimLastReligion 1<br>PyOnLastReligionClaimed createUnits(pPlayer, 'UNITCLASS_PROPHET', 1, pCity.plot()) |
| SALADIN | 共存 `COEXISTENCE` | Conquest iBuildingSurviveModifier=50 bNoPopulationLoss=1 bStateReligion=1 {SPECIALBUILDING_TEMPLE} |
| HARUN | 千夜一夜物語 `THOUSAND_AND_ONE_NIGHTS` | UniqueBuildings {BUILDINGCLASS_NATIONAL_EPIC BUILDING_THOUSAND_AND_ONE_NIGHTS}<br>Events bAvoidBad=1 iChancePercent=150 |
| **AZTEC** | 人身供犠 `HUMAN_SACRIFICE` | FreePromotionSets {{{PROMOTION_FORCED_LABOR bFreePromotion=1}} {UNITCLASS_WORKER}}<br>PyOnGameStart addStartLakes(pPlayer, 2)<br>昇進 FORCED_LABOR: bForcedLabor 1 |
| MONTEZUMA | 花の戦争 `FLOWER_WAR` | FreePromotionSets {{{PROMOTION_FLOWER_WAR bFreePromotion=1}} bFreePromotionAllUnitCombats=1 {DOMAIN_LAND}}<br>昇進 FLOWER_WAR: Enslavement iChance=25 EnslavedUnitClass=UNITCLASS_WORKER |
| ITZCOATL | 湖上の都 `LAKE_CAPITAL` | Water LakeYieldChanges=[1,1,0]<br>Abilities bWaterWork=1 |
| **BABYLON** | 天文日誌 `ASTRONOMICAL_DIARIES` | BuildingEraChanges {BUILDINGCLASS_LIBRARY CommerceChanges=[0,2]} |
| HAMMURABI | 法典 `LAW_CODE` | CivicOptionExtraSlots {CIVICOPTION_LEGAL iExtraSlots=1} |
| **BYZANTIUM** | 位階 `RANKS` | FreePromotionSets {{{PROMOTION_RANKS bFreePromotion=1}} bFreePromotionAllUnitCombats=1 {DOMAIN_LAND DOMAIN_SEA}}<br>昇進 RANKS: ConditionalCombat {{SPECIALBUILDING_MONASTERY iCombatPercent=2 bStateReligion=1} {SPECIALBUILDING_TEMPLE iCombatPercent=3 bStateReligion=1} {SPECIALBUILDING_CATHEDRAL iCombatPercent=5 bStateReligion=1} {BUILDINGCLASS_JEWISH_SHRINE iCombatPercent=10 bStateReligion=1} {BUILDINGCLASS_CHRISTIAN_SHRINE iCombatPercent=10 bStateReligion=1} {BUILDINGCLASS_ISLAMIC_SHRINE iCombatPercent=10 bStateReligion=1} {BUILDINGCLASS_HINDU_SHRINE iCombatPercent=10 bStateReligion=1} {BUILDINGCLASS_BUDDHIST_SHRINE iCombatPercent=10 bStateReligion=1} {BUILDINGCLASS_CONFUCIAN_SHRINE iCombatPercent=10 bStateReligion=1} {BUILDINGCLASS_TAOIST_SHRINE iCombatPercent=10 bStateReligion=1}} iBuildingCombatMaxPercent=50 |
| **BYZANTIUM** | テマ制 `THEMATA` | UniqueUnits {UNITCLASS_WORKER UNIT_BYZANTINE_STRATIOTES} |
| JUSTINIAN | ハギア・ソフィア `HAGIA_SOPHIA` | SpecialBuildingProductionModifiers {SPECIALBUILDING_CATHEDRAL iProductionModifier=100}<br>NoObsolescence {SPECIALBUILDING_MONASTERY}<br>PyOnBuildingBuilt isSpecialBuildingIn(eBuilding, ['SPECIALBUILDING_MONASTERY']) and createMissionaries(pPlayer, gc.getBuildingInfo(eBuilding).getReligionType(), 1, pCity)<br>PyOnReligionFounded createMissionaries(pPlayer, eReligion, 2, pCity) |
| **CARTHAGE** | 傭兵 `MERCENARIES` | Hurrys {HURRY_GOLD bUnitsOnly=1 iExperience=2} |
| HANNIBAL | アルプス越え `ALPS` | FreePromotionSets {{{PROMOTION_ALPS bFreePromotion=1}} bFreePromotionAllUnitCombats=1 {DOMAIN_LAND} bFreePromotionNoUnitCombat=1 {DOMAIN_LAND}}<br>昇進 ALPS: Movement {{TERRAIN_PEAK iDamagePercent=20}} ConditionalCombat {{TERRAIN_PEAK iAttackFromTerrain=50}} iEnemyHealChange 10 |
| HANNIBAL | イタリア遠征 `ITALIAN_CAMPAIGN` | iExpOutsideBordersChange 1<br>iMaxExperienceAfterUpgrade -1<br>bUpgradeKeepMoves 1<br>bUpgradeWithoutMoves 1<br>UnitCombatUpgradeDiscounts {UNITCOMBAT_ARCHER iUpgradeDiscount=25} {UNITCOMBAT_MOUNTED iUpgradeDiscount=25} {UNITCOMBAT_MELEE iUpgradeDiscount=25}<br>UpgradeAnywhereUnitCombats {UNITCOMBAT_ARCHER bUpgradeAnywhere=1} {UNITCOMBAT_MOUNTED bUpgradeAnywhere=1} {UNITCOMBAT_MELEE bUpgradeAnywhere=1} |
| DIDO | 牛の皮 `OXHIDE` | NewCityCultureLevel CULTURELEVEL_FLEDGLING<br>bFoundInForeignTerritory 1<br>iNonMilitaryProductionModifier 25 |
| **CELT** | ドルイドの森 `DRUID_FOREST` | FeatureHappinessChanges {FEATURE_FOREST iHappinessChange=1}<br>FeatureEffects {{FEATURE_FOREST iHealChange=20}}<br>FreePromotionSets {{{PROMOTION_DRUID_FOREST bFreePromotion=1}} bFreePromotionAllUnitCombats=1 {DOMAIN_LAND}}<br>昇進 DRUID_FOREST: FeatureDoubleMoves {FEATURE_FOREST bFeatureDoubleMove=1} FeatureDefenses {FEATURE_FOREST iFeatureDefense=25} |
| BRENNUS | 敗者に災いあれ `VAE_VICTIS` | FreePromotionSets {{{PROMOTION_VAE_VICTIS bFreePromotion=1}} bFreePromotionAllUnitCombats=1 {DOMAIN_LAND DOMAIN_SEA}}<br>昇進 VAE_VICTIS: CombatSpoils iGoldStealPercent=5 iGoldPerStrength=200 |
| BOUDICA | 復讐の女王 `REVENGE_QUEEN` | FreePromotionSets {{{PROMOTION_REVENGE_QUEEN bFreePromotion=1}} bFreePromotionAllUnitCombats=1}<br>iWarWearinessModifier -100<br>昇進 REVENGE_QUEEN: ConditionalCombat iRevenge=25 iWarWeariness=100 iWarWearinessMax=50 |
| MEDB | クアルンゲの牛捕り `CATTLE_RAID` | （数値のタグなし） |
| **CHINA** | 諸子百家 `HUNDRED_SCHOOLS` | UnsettleSpecialists SPECIALIST_CONFUCIUS SPECIALIST_HAN_FEIZI SPECIALIST_SUN_WU SPECIALIST_MOZI SPECIALIST_LAOZI SPECIALIST_ZOU_YAN<br>StackPromotions {{UNITCLASS_SUN_WU} {PROMOTION_ART_OF_WAR}} {{UNITCLASS_MOZI} {PROMOTION_MOHIST_DEFENSE}}<br>昇進 ART_OF_WAR: iWithdrawalChange 20 iCombatPercent 10<br>昇進 MOHIST_DEFENSE: iCityDefense 25 |
| QIN_SHI_HUANG | 賦役 `CORVEE` | WonderReplica iCostModifier=50 bDefeatedOnly=1<br>Hurrys {HURRY_POPULATION bWondersOnly=1 bIgnoreCostModifier=1} |
| CHINESE_LEADER | 大躍進 `GREAT_LEAP` | （数値のタグなし） |
| DUKE_OF_ZHOU | 封建 `ENFEOFFMENT` | SplitEmpire bSameArea=1 bColonyArea=1 iRange=4 {CIVILIZATION_QI CIVILIZATION_LU CIVILIZATION_YAN CIVILIZATION_JIN CIVILIZATION_WEY CIVILIZATION_SONG}<br>VassalLoyalty bNoIndependence=1 |
| **EGYPT** | ナイルの賜物 `NILE` | FeatureEffects {{FEATURE_FLOOD_PLAINS Yields=[0,1,0]}} {{FEATURE_FLOOD_PLAINS iHealthPercent=40}} |
| HATSHEPSUT | プント遠征 `PUNT` | iForeignTradeRouteModifier 50<br>TradeYieldModifiers [25,25,0] |
| RAMESSES | 我が名はオジマンディアス `ETERNAL_MONUMENTS` | NoObsolescence （世界遺産13種など） |
| **ENGLAND** | 日の沈まぬ帝国 `SUN_NEVER_SETS` | UnitCombatProductionModifiers {UNITCOMBAT_NAVAL iProductionModifier=25}<br>FreePromotionSets {{{PROMOTION_SUN_NEVER_SETS bFreePromotion=1}} bFreePromotionAllUnitCombats=1 {DOMAIN_LAND DOMAIN_SEA}} {{{PROMOTION_ROYAL_NAVY bFreePromotion=1} {PROMOTION_COMBAT1 bFreePromotion=1}} {{UNITCOMBAT_NAVAL bFreePromotionUnitCombat=1}}}<br>昇進 SUN_NEVER_SETS: ConditionalCombat iOverseas=15<br>昇進 ROYAL_NAVY: iMovesChange 1 |
| ELIZABETH | 私掠免状 `LETTERS_OF_MARQUE` | FreePromotionSets {{{PROMOTION_BLUE_WATER bFreePromotion=1}} {UNITCLASS_CARAVEL UNITCLASS_GALLEON UNITCLASS_FRIGATE UNITCLASS_SHIP_OF_THE_LINE UNITCLASS_TRANSPORT UNITCLASS_DESTROYER UNITCLASS_BATTLESHIP UNITCLASS_MISSILE_CRUISER UNITCLASS_STEALTH_DESTROYER UNITCLASS_SUBMARINE UNITCLASS_ATTACK_SUBMARINE UNITCLASS_CARRIER}} |
| VICTORIA | 万国博覧会 `GREAT_EXHIBITION` | iWonderGreatPeopleTurns 10 |
| CHURCHILL | ネバーサレンダー `FINEST_HOUR` | FreePromotionSets {{{PROMOTION_INTERCEPTION1 bFreePromotion=1}} {{UNITCOMBAT_AIR bFreePromotionUnitCombat=1}}} |
| CHURCHILL | →最も輝ける時（戦時） `FINEST_HOUR_WAR` | YieldModifiers [0,15,0] |
| CHURCHILL | →我らは海岸で戦う（侵攻時） `FINEST_HOUR_INVADED` | YieldModifiers [0,15,0] |
| WILLIAM_III | イングランド銀行 `BANK_OF_ENGLAND` | iDebtTurns 20 |
| CROMWELL | ニューモデル軍 `NEW_MODEL_ARMY` | FreePromotionSets {{{PROMOTION_NEW_MODEL_ARMY bFreePromotion=1}} bFreePromotionAllUnitCombats=1}<br>昇進 NEW_MODEL_ARMY: CivicCombatPercents {CIVIC_HEREDITARY_RULE iCombatPercent=25 bNotOwnCivic=1}（2027-01-02 に追加） |
| CROMWELL | 航海法 `NAVIGATION_ACTS` | IncomingTradeRoutes {bPreferred=1 iTradeRoutePercent=25}（2027-01-02 に追加） |
| **ETHIOPIA** | 高地の王国 `HIGHLAND_KINGDOM` | PyOnCityFounded makeCityPlotHills(pCity, 'TERRAIN_PLAINS') |
| **ETHIOPIA** | エリュトゥラー海案内記 `PERIPLUS` | TransitTrade iTradeRoutePercent=10 bSupplyBonuses=1 iMaxBonuses=1 |
| ZARA_YAQOB | 信仰の王 `KING_OF_FAITH` | bNewCityStateReligion 1<br>bOtherReligionsToCapital 1 |
| **FRANCE** | 革命 `REVOLUTION` | GoldenAge iAnarchyPercent=200<br>FreePromotionSets {{{PROMOTION_REVOLUTIONARY_FERVOR bFreePromotion=1}} bFreePromotionAllUnitCombats=1}<br>昇進 REVOLUTIONARY_FERVOR: ConditionalCombat iAnarchy=25 |
| LOUIS_XIV | 太陽王 `SUN_KING` | iGreatPeopleToCapitalPercent 100<br>iWonderProductionCulturePercent 50<br>WorldWonderCommerceChanges [0,0,3,0] |
| NAPOLEON | 大陸軍 `GRANDE_ARMEE` | FreePromotionSets {{{PROMOTION_COALITION bFreePromotion=1}} bFreePromotionAllUnitCombats=1}<br>StackPromotions {{UNITCLASS_GREAT_GENERAL} {PROMOTION_GRANDE_ARMEE} {UNITCOMBAT_MELEE UNITCOMBAT_MOUNTED UNITCOMBAT_SIEGE UNITCOMBAT_GUN} bStackUnitsToo=1}<br>昇進 COALITION: ConditionalCombat {{ATTITUDE_FURIOUS iCombatPercent=20} {ATTITUDE_ANNOYED iCombatPercent=10} iMaxPercent=60}<br>昇進 GRANDE_ARMEE: iMovesChange 1 |
| DE_GAULLE | レジスタンス `RESISTANCE` | FreePromotionSets {{{PROMOTION_LIBERATOR bFreePromotion=1}} bFreePromotionAllUnitCombats=1}<br>Liberation iGreatGenerals=1 iAttitudeChange=2<br>PyOnCityLost bConquest and createPartisans(pPlayer, pCity, 2 + iPopulation, iCultureLevel)<br>昇進 LIBERATOR: ConditionalCombat iConqueredCityAttack=25 |
| **GERMANY** | 産業化 `INDUSTRIALIZATION` | （数値のタグなし） |
| **GERMANY** | →産業化（鉄） `INDUSTRY_IRON` | YieldModifiers [0,5,0] |
| **GERMANY** | →産業化（石炭） `INDUSTRY_COAL` | YieldModifiers [0,10,0] |
| **GERMANY** | →産業化（石油） `INDUSTRY_OIL` | YieldModifiers [0,10,0] |
| **GERMANY** | ルール工業地帯 `RUHR` | （数値のタグなし） |
| FREDERICK | ブランデンブルクの奇跡 `BRANDENBURG_MIRACLE` | FreePromotionSets {{{PROMOTION_BRANDENBURG_MIRACLE bFreePromotion=1}} bFreePromotionAllUnitCombats=1}<br>昇進 BRANDENBURG_MIRACLE: ConditionalCombat iStrongerEnemy=20 |
| BISMARCK | 鉄と血 `BLOOD_AND_IRON` | UnitCombatProductionModifiers {UNITCOMBAT_GUN iProductionModifier=25} {UNITCOMBAT_ARMOR iProductionModifier=25}<br>iNonAggressionTurns 20<br>ProvokeWar OptionText=TXT_KEY_USER_DIPLO_EMS_DISPATCH MessageText=TXT_KEY_MISC_EMS_DISPATCH |
| **GREECE** | アゴラ `AGORA` | SpecialistYieldChanges {SPECIALIST_ENGINEER YieldChanges=[0,1,0]} {SPECIALIST_PRIEST YieldChanges=[0,0,1]} {SPECIALIST_GREAT_ENGINEER YieldChanges=[0,2,0]} {SPECIALIST_GREAT_PRIEST YieldChanges=[0,0,2]}<br>SpecialistCommerceChanges {SPECIALIST_SCIENTIST CommerceChanges=[0,1,0,0]} {SPECIALIST_MERCHANT CommerceChanges=[1,0,0,0]} {SPECIALIST_ARTIST CommerceChanges=[0,0,1,0]} {SPECIALIST_SPY CommerceChanges=[0,0,0,1]} {SPECIALIST_GREAT_SCIENTIST CommerceChanges=[0,2,0,0]} {SPECIALIST_GREAT_MERCHANT CommerceChanges=[2,0,0,0]} {SPECIALIST_GREAT_ARTIST CommerceChanges=[0,0,2,0]} {SPECIALIST_GREAT_SPY CommerceChanges=[0,0,0,2]} |
| ALEXANDER | コスモポリタニズム `ORIENTALISM` | Conquest bLearnUniqueUnits=1 bLearnUniqueBuildings=1 bLearnFromVassals=1 bStackUniques=1 |
| PERICLES | ペリクレス時代 `AGE_OF_PERICLES` | iGoldenAgeModifier 50<br>GoldenAge iGreatPeopleRateModifier=100<br>PyOnGreatPersonBorn not isUnitClassIn(pUnit, ['UNITCLASS_GREAT_GENERAL']) and extendGoldenAge(pPlayer, eTrait, scaleBySpeed(2, 'GoldenAge'))<br>PyOnGoldenAgeStart pPlayer.setTraitCounter(eTrait, 0) |
| PERICLES | →ペリクレス時代（黄金時代） `AGE_OF_PERICLES_GOLDEN` | CommerceModifiers [0,0,25] |
| PHILIP_MACEDON | 黄金のロバ `GOLDEN_DONKEY` | FreePromotionSets {{{PROMOTION_SARISSA bFreePromotion=1}} {UNITCLASS_SPEARMAN UNITCLASS_PIKEMAN UNITCLASS_AXEMAN}}<br>昇進 SARISSA: ConditionalCombat {iFrontPercent=50 iRearPercent=-50} |
| HERACLES | 十二の功業 `TWELVE_LABORS` | bActionProgressScreen 1<br>Actions （功業12種で基本志向を1つずつ） |
| **HOLY_ROMAN** | 帝国諸侯 `IMPERIAL_ESTATES` | FoundingVassal HANDICAP_NOBLE iRange=5 {CIVILIZATION_NEUSTRIA CIVILIZATION_AQUITAINE CIVILIZATION_BURGUNDY CIVILIZATION_LOMBARDY CIVILIZATION_SAXONY CIVILIZATION_BAVARIA} bVassalState=1 |
| CHARLEMAGNE | 十二聖騎士 `TWELVE_PALADINS` | UniqueUnits {UNITCLASS_GREAT_GENERAL UNIT_PALADIN} |
| FREDERICK_II | 世界の驚異 `STUPOR_MUNDI` | IgnoreTechPrereqs iEras=1 |
| CHARLES_V | 同君連合 `PERSONAL_UNION_SPAIN` | PersonalUnion CIVILIZATION_SPAIN LEADER_CHARLES_I iRange=10 iMinRange=6 bPlayBoth=1 bShareGold=1 bShareBonuses=1 |
| **INCA** | アンデスの民 `ANDES` | TerrainYieldChanges {TERRAIN_HILL Yields=[1,0,0]} {TERRAIN_PEAK Yields=[2,1,0]}<br>TerrainYieldChangesPerEra {TERRAIN_PEAK Yields=[0,0,1]} |
| HUAYNA_CAPAC | カパック・ニャン `QHAPAQ_NAN` | TerrainTrades {TERRAIN_HILL bTerrainTrade=1} {TERRAIN_PEAK bTerrainTrade=1}<br>TerritoryRoutes {TERRAIN_HILL ROUTE_ROAD}<br>FreePromotionSets {{{PROMOTION_GUERILLA2 bFreePromotion=1}} bFreePromotionNoUnitCombat=1 {DOMAIN_LAND}}<br>Borders {TERRAIN_PEAK} |
| PACHACUTI | タワンティンスーユ `TAWANTINSUYU` | iWorkerSpeedModifier 50<br>iOccupationTimeModifier -50<br>CityFoundedUnits {UNITCLASS_WORKER} |
| **INDIA** | 多宗教の受容 `MULTI_RELIGION` | SpecialBuildingNotRequireds {SPECIALBUILDING_MONASTERY bNotRequired=1}<br>Religion iHappiness=1 Commerces=[0,0,1,0] CommercePercents=[0,5] |
| ASOKA | ダルマの勅令 `DHAMMA` | Religion iExperience=1 |
| ASOKA | →ダルマの勅令（戦時） `PAX_TOKUGAWA_WAR` | PyOnLost gainTraitForTurns(pPlayer, 'TRAIT_PAX_TOKUGAWA_PEACE', scaleBySpeed(20, 'GoldenAge')) |
| GANDHI | 非暴力不服従 `SATYAGRAHA` | Religion iGreatPeopleRate=10<br>iEnemyWarWearinessModifier 100<br>iDenounceAttitudeChange -2 |
| **JAPAN** | 武士道 `BUSHIDO` | FreePromotionSets {{{PROMOTION_BUSHIDO bFreePromotion=1}} {{UNITCOMBAT_MELEE bFreePromotionUnitCombat=1} {UNITCOMBAT_GUN bFreePromotionUnitCombat=1}}}<br>昇進 BUSHIDO: bNoDamagePenalty 1 |
| **JAPAN** | 石高制 `KOKUDAKA` | iFreeUnitsPopulationPercent 20<br>bMilitaryFoodProduction 1 |
| TOKUGAWA | 鎖国 `SAKOKU` | （数値のタグなし） |
| HIDEYOSHI | 天下人 `TENKABITO` | FreePromotionSets {{{PROMOTION_CASTLE_BUILDER bFreePromotion=1}} {{UNITCOMBAT_MELEE bFreePromotionUnitCombat=1} {UNITCOMBAT_GUN bFreePromotionUnitCombat=1}}}<br>PyOnWarDeclared gainTraitForTurns(pPlayer, 'TRAIT_GREAT_RETURN', scaleBySpeed(5, 'GoldenAge'))<br>昇進 CASTLE_BUILDER: Construction {BUILD_ROAD BUILD_OVERNIGHT_CASTLE} iWorkRate=100 |
| HOJO_TOKIMUNE | 神風 `DIVINE_WIND` | FreePromotionSets {{{PROMOTION_COASTAL_GUARD bFreePromotion=1}} bFreePromotionAllUnitCombats=1}<br>PyOnTurnStart summonAtEnemyFleet(pPlayer, eTrait, 'UNITCLASS_TYPHOON', 3, 2, 3)<br>昇進 COASTAL_GUARD: ConditionalCombat iCoastal=15 |
| ODA_NOBUNAGA | 比叡山焼き討ち `BURNING_OF_HIEI` | Religion bNoStateReligion=1<br>PyOnCityAcquired bConquest and offerReligionErasure(pPlayer, pCity, 10, 1, -3) |
| **KHMER** | 水利都市 `HYDRAULIC_CITY` | CityEffects {{bCapital=1} bAddsFreshWater=1} {iFreeCitizen=1 {bUnimproved=1 {IMPROVEMENT_FARM}}} |
| SURYAVARMAN | 神王の造営 `GOD_KING_WORKS` | FoodProduction bWorldWonders=1 |
| **KOREA** | 両班 `YANGBAN` | SpecialistSlotChanges {SPECIALIST_PRIEST iSlots=1} {SPECIALIST_ARTIST iSlots=1} {SPECIALIST_SCIENTIST iSlots=1} {SPECIALIST_MERCHANT iSlots=1} {SPECIALIST_ENGINEER iSlots=1} {SPECIALIST_SPY iSlots=1} |
| **KOREA** | →文班 `MUNBAN` | SpecialistSlotChanges {SPECIALIST_PRIEST iSlots=-1} {SPECIALIST_ARTIST iSlots=-1} {SPECIALIST_SCIENTIST iSlots=-1} {SPECIALIST_MERCHANT iSlots=-1} {SPECIALIST_ENGINEER iSlots=-1} {SPECIALIST_SPY iSlots=-1} |
| WANGKON | 後三国統一 `LATER_THREE_KINGDOMS` | NationalWonderMaxChanges {BUILDINGCLASS_GREAT_PALACE iMaxChange=2}<br>CityEffects {{bFormerCapital=1} {{BUILDINGCLASS_GREAT_PALACE iProductionModifier=100}}}<br>Conquest iCulturePercent=50 |
| SEJONG | 集賢殿 `HALL_OF_WORTHIES` | SpecialistGreatPeoplePoints {SPECIALIST_GREAT_PRIEST UNITCLASS_PROPHET iGreatPeoplePoints=3} {SPECIALIST_GREAT_ARTIST UNITCLASS_ARTIST iGreatPeoplePoints=3} {SPECIALIST_GREAT_SCIENTIST UNITCLASS_SCIENTIST iGreatPeoplePoints=3} {SPECIALIST_GREAT_MERCHANT UNITCLASS_MERCHANT iGreatPeoplePoints=3} {SPECIALIST_GREAT_ENGINEER UNITCLASS_ENGINEER iGreatPeoplePoints=3} {SPECIALIST_GREAT_GENERAL UNITCLASS_GREAT_GENERAL iGreatPeoplePoints=3} {SPECIALIST_GREAT_SPY UNITCLASS_GREAT_SPY iGreatPeoplePoints=3} |
| SEJONG | →訓民正音 `HUNMINJEONGEUM` | CityEffects {PopulationCommercePercents=[0,20]} |
| **MALI** | サハラ交易 `TRANS_SAHARAN` | TerrainTrades {TERRAIN_DESERT bTerrainTrade=1}<br>CityEffects {{{TERRAIN_DESERT Yields=[50,0,100]}}} |
| MANSA_MUSA | 黄金の巡礼 `GOLDEN_PILGRIMAGE` | Hurrys {HURRY_GOLD bBuildingsOnly=1}<br>UniqueUnits {UNITCLASS_MERCHANT UNIT_WANGARA_TRADER} |
| **MAYA** | 長期暦 `LONG_COUNT` | PyOnBeginTurn chooseGreatPeopleByCalendar(pPlayer, eTrait, 'TECH_THEOLOGY', 394, 2012, 'TRAIT_LONG_COUNT_CALENDAR') |
| PACAL | 密集する都市国家 `CITY_STATES` | HealthyCommercePercents iCommerce=50<br>iMinCityRangeChange -1<br>NearbyCityCommerce iRange=3 CommerceChanges=[0,1,1]<br>CityEffects {{bCapital=1} {iRange=3 CommerceChanges=[0,1,1]}} |
| **MONGOL** | 騎馬の民 `HORSE_PEOPLE` | ImprovementYieldChanges {IMPROVEMENT_PASTURE ImprovementYields=[1,0,0]}<br>UnitCombatFreeExperiences {UNITCOMBAT_MOUNTED iExperience=2}<br>FreePromotionSets {{{PROMOTION_FINE_HORSES bFreePromotion=1}} {{UNITCOMBAT_MOUNTED bFreePromotionUnitCombat=1}}}<br>Reveal {BONUS_HORSE BONUS_FAMOUS_HORSE}<br>昇進 FINE_HORSES: ConditionalCombat {{BONUS_HORSE iCombatPercent=10}} iBonusCombatMaxPercent=50 |
| GENGHIS_KHAN | 草原の統一 `STEPPE_UNITY` | FreePromotionSets {{{PROMOTION_STEPPE_UNITY bFreePromotion=1}} bFreePromotionAllUnitCombats=1 {DOMAIN_LAND}}<br>Submission bBeforeWar=1<br>昇進 STEPPE_UNITY: ConditionalCombat iBarbarian=25 CombatSpoils iBarbarianCapturePercent=50 |
| GENGHIS_KHAN | →草原の統一（騎乗） `STEPPE_UNITY_VISION` | Barbarian bVision=1 |
| KUBLAI_KHAN | 大元ウルス `YUAN_ULUS` | iTradeRoutes 1<br>TraitGain bOnCapitalCapture=1 bOnElimination=1 |
| **NATIVE_AMERICA** | クーを数える `COUNTING_COUP` | FreePromotionSets {{{PROMOTION_COUNTING_COUP bFreePromotion=1}} {{UNITCOMBAT_MOUNTED bFreePromotionUnitCombat=1} {UNITCOMBAT_HELICOPTER bFreePromotionUnitCombat=1}}}<br>昇進 COUNTING_COUP: iHillsAttack -20 iHillsDefense -20 ConditionalCombat iFlatlandWithdrawal=25 Actions {When=OnWithdraw {iExperience=2}} |
| **NATIVE_AMERICA** | →クーを数える（騎乗） `COUNTING_COUP_HORSE` | FreeBonuses {BONUS_HORSE iNumBonuses=1} |
| SITTING_BULL | ブラックヒルズの守り `BLACK_HILLS` | FreePromotionSets {{{PROMOTION_BLACK_HILLS bFreePromotion=1}} bFreePromotionAllUnitCombats=1 {DOMAIN_LAND}}<br>昇進 BLACK_HILLS: ConditionalCombat iInBorders=20 |
| **NETHERLANDS** | 東インド会社 `VOC` | iCorporationSpreadChange 50<br>FreePromotionSets {{{PROMOTION_VOC bFreePromotion=1}} {UNITCLASS_EXECUTIVE_1 UNITCLASS_EXECUTIVE_2 UNITCLASS_EXECUTIVE_3 UNITCLASS_EXECUTIVE_4 UNITCLASS_EXECUTIVE_5 UNITCLASS_EXECUTIVE_6 UNITCLASS_EXECUTIVE_7 UNITCLASS_EXECUTIVE_VOC}}<br>PyOnCorporationFounded createExecutives(pPlayer, eCorporation, 3, pCity)<br>昇進 VOC: bRivalTerritory 1 |
| WILLEM_VAN_ORANJE | 洪水線 `RELIEF_OF_LEIDEN` | Borders iEnemyMoveCost=1 {iPercent=10 iLimit=50} |
| GROTIUS | 戦争と平和の法 `LAW_OF_WAR_AND_PEACE` | FreePromotionSets {{{PROMOTION_JUST_WAR bFreePromotion=1}} bFreePromotionAllUnitCombats=1}<br>JustWar bDefense=1 bRecovery=1 bPunishment=1 bNoWarWeariness=1 bNoAttitudePenalty=1<br>昇進 JUST_WAR: ConditionalCombat iJustWar=10 |
| **OTTOMAN** | デヴシルメ `DEVSHIRME` | PyOnCityAcquired bConquest and createConscripts(pPlayer, pCity, 1 + countCityReligions(pCity, pPlayer.getStateReligion())) |
| MEHMED | コンスタンティノープル攻城戦 `OVERLAND_FLEET` | bInlandCanals 1<br>FreePromotionSets {{{PROMOTION_CITY_RAIDER1 bFreePromotion=1}} {{UNITCOMBAT_SIEGE bFreePromotionUnitCombat=1}}} |
| SULEIMAN | 立法者 `SINAN` | GreatPeopleClassRateModifiers {UNITCLASS_ENGINEER iGreatPeopleRateModifier=100}<br>CultureFlip bNoRevoltAndNoFlip=1<br>bNoForeignCultureAnger 1<br>OnTechAcquired TECH_CIVIL_SERVICE: UNIT_IBRAHIM 1（称号は civ-design.md の「イブラヒム」） |
| **PERSIA** | 黄金の帝国 `GOLDEN_EMPIRE` | GoldenAge iLandMovesChange=1 iUnitsChange=-1 {UNITCLASS_GREAT_GENERAL}<br>FreePromotionSets {{{PROMOTION_GOLDEN_EMPIRE bFreePromotion=1}} bFreePromotionAllUnitCombats=1 {DOMAIN_LAND DOMAIN_SEA}}<br>昇進 GOLDEN_EMPIRE: ConditionalCombat iGoldenAgeAdvantage=20 iGoldenAge=10 |
| CYRUS | 四方世界の王 `FOUR_QUARTERS` | PyOnCityAcquired bConquest and not gc.getPlayer(iOldOwner).isBarbarian() and startGoldenAge(pPlayer, 50)<br>PyOnPlayerEliminated startGoldenAge(pPlayer) |
| DARIUS | ダレイコス金貨 `DARIC` | iInflationModifier -50<br>Deals bBuyCities=1 iGoldValueModifier=25 |
| **PORTUGAL** | 大航海時代 `AGE_OF_DISCOVERY` | FreePromotionSets {{{PROMOTION_SENTRY bFreePromotion=1}} {{UNITCOMBAT_NAVAL bFreePromotionUnitCombat=1}} bFreePromotionNoUnitCombat=1 {DOMAIN_SEA}}<br>ExplorationRewards {EXPLORE_PLOT_OVERSEAS_OLD_WORLD COMMERCE_GOLD iPercent=100} {EXPLORE_PLOT_OVERSEAS_OLD_WORLD COMMERCE_RESEARCH iPercent=100} {EXPLORE_PLOT_OVERSEAS_NEW_WORLD COMMERCE_GOLD iPercent=200} {EXPLORE_PLOT_OVERSEAS_NEW_WORLD COMMERCE_RESEARCH iPercent=200}<br>bOverseasByLandmass 1 |
| JOAO | 探検王 `EXPLORER_KING` | FreePromotionSets {{{PROMOTION_EXPLORER_KING bFreePromotion=1}} {{UNITCOMBAT_RECON bFreePromotionUnitCombat=1}}} {{{PROMOTION_SENTRY bFreePromotion=1}} {{UNITCOMBAT_RECON bFreePromotionUnitCombat=1}}}<br>PyOnBeginTurn treatyZoneTurn(pPlayer, eTrait, 1, 'PROJECT_TORDESILLAS')<br>PyOnCityFounded pCity.isCapital() and createUnits(pPlayer, 'UNITCLASS_SCOUT', 1, pCity.plot())<br>PyOnProjectBuilt eProject == gc.getInfoTypeForString('PROJECT_TORDESILLAS') and chooseTreatyZone(pPlayer, eTrait)<br>PyOnOtherCityFounded offerTreatyTerms(pPlayer, eTrait, pCity, treatyTermsGold(pCity, 25), 'BUILDINGCLASS_TORDESILLAS_VIOLATION')<br>昇進 EXPLORER_KING: bChooseGoody 1 |
| HENRY_NAVIGATOR | 岬の向こう `BEYOND_THE_CAPE` | Actions {When=OnFarthestVoyage {iVoyagePercent=15} {{TRAIT_CAPE_BOJADOR} Message=TXT_KEY_TRAIT_CAPE_BOJADOR_MESSAGE}} {When=OnFarthestVoyage {iVoyagePercent=25} {{TRAIT_CAPE_BLANCO} Message=TXT_KEY_TRAIT_CAPE_BLANCO_MESSAGE}} {When=OnFarthestVoyage {iVoyagePercent=35} {{TRAIT_CAPE_VERDE} Message=TXT_KEY_TRAIT_CAPE_VERDE_MESSAGE}} {When=OnFarthestVoyage {iVoyagePercent=50} {{TRAIT_CAPE_GOOD_HOPE} Message=TXT_KEY_TRAIT_CAPE_GOOD_HOPE_MESSAGE}} |
| HENRY_NAVIGATOR | →ボジャドール岬 `CAPE_BOJADOR` | IgnoreTechPrereqs {TECH_OPTICS} |
| HENRY_NAVIGATOR | →ブランコ岬 `CAPE_BLANCO` | iSeaMovesChange 1 |
| HENRY_NAVIGATOR | →ヴェルデ岬 `CAPE_VERDE` | Regions iDistantTradeRouteModifier=50 |
| HENRY_NAVIGATOR | →喜望峰 `CAPE_GOOD_HOPE` | iCoastalTradeRoutes 1 |
| **ROME** | アッピア街道 `APPIAN_WAY` | Borders iRouteMovementModifier=-50<br>PyOnCityFounded buildRouteToCapital(pCity, 'ROUTE_ROAD', 6) |
| JULIUS_CAESAR | 来た、見た、勝った `VENI_VIDI_VICI` | Conquest bHeal=1 |
| AUGUSTUS | ローマの栄光 `PAX_ROMANA` | iCapitalBuildingProductionModifier 50 |
| NERVA | アリメンタ `ALIMENTA` | CityEffects {{iMaxPopulation=5} YieldChanges=[1,0,0]} |
| NERVA | →後継者トラヤヌス `ADOPTION_TRAJAN` | （数値のタグなし） |
| **RUSSIA** | 広大な大地 `VAST_LAND` | TerrainYieldChanges {TERRAIN_TUNDRA Yields=[1,0,0]} {TERRAIN_SNOW Yields=[1,0,0]}<br>iCityRadiusChange 1<br>CityRadiusCultureLevel CULTURELEVEL_REFINED |
| PETER | 大使節団 `GRAND_EMBASSY` | KnownTechCost iModifier=-5 iLimit=-40 |
| CATHERINE | 啓蒙専制 `ENLIGHTENED_ABSOLUTISM` | GreatPeopleHurry iGoldPerPoint=3 UNITCLASS_ARTIST<br>CultureFlip bInstantFlip=1 iRevoltChance=100 |
| STALIN | NKVD `CHEKA` | CommerceModifiers [0,0,0,25]<br>UniqueUnits {UNITCLASS_SPY UNIT_CHEKIST}<br>bStockEspionageBeforeContact 1 |
| **SPAIN** | 新世界探検 `NEW_WORLD_EXPLORATION` | Regions iNewWorldCityPopulation=1 iOverseasCityPopulation=1<br>PyOnCityFounded addColonyBuildings(pCity, ['BUILDINGCLASS_LIGHTHOUSE'], ['BUILDINGCLASS_HARBOR'], True)<br>PyOnCircumnavigated iOrder == 1 and startGoldenAge(pPlayer) |
| ISABELLA | レコンキスタ `RECONQUISTA` | FreePromotionSets {{{PROMOTION_RECONQUISTA bFreePromotion=1}} bFreePromotionAllUnitCombats=1 {DOMAIN_LAND DOMAIN_SEA}}<br>昇進 RECONQUISTA: ConditionalCombat iOtherReligion=25 iStateReligionCityAttack=25 |
| CHARLES_I | 同君連合 `PERSONAL_UNION` | PersonalUnion CIVILIZATION_HOLY_ROMAN LEADER_CHARLES_V iRange=10 iMinRange=6 bPlayBoth=1 bShareGold=1 bShareBonuses=1 |
| PHILIP_II | 世界では足りない `WORLD_NOT_ENOUGH` | TimeZones iNumZones=12 iMinLandPlots=10 YieldModifiers=[0,5,5]<br>Actions {When=OnTimeZones {iTimeZones=12} {iGoldenAgePercent=100 Message=TXT_KEY_TRAIT_WORLD_NOT_ENOUGH_MESSAGE}} |
| **SUMERIA** | 両河の間 `MESOPOTAMIA` | Water RiverEdgeYieldPercents=[34,0,100] |
| GILGAMESH | ウルクの城壁 `WALLS_OF_URUK` | BuildingHappinessChanges {BUILDINGCLASS_WALLS iHappinessChange=1} {BUILDINGCLASS_CASTLE iHappinessChange=1}<br>NoObsolescence {BUILDINGCLASS_WALLS BUILDINGCLASS_CASTLE}<br>bStackCityDefense 1 |
| ZIUSUDRA | ディルムンの岸 `SHORE_OF_DILMUN` | FreePromotionSets {{{PROMOTION_WATERS_OF_DEATH bFreePromotion=1}} {{UNITCOMBAT_NAVAL bFreePromotionUnitCombat=1}}}<br>MapWrap bOwnerWrapX=1 bOwnerWrapY=1 bNoWrapX=1 bNoWrapY=1<br>昇進 WATERS_OF_DEATH: Movement {{FEATURE_ICE}} |
| **VIKING** | ロングシップ `LONGSHIP` | FreePromotionSets {{{PROMOTION_LONGSHIP bFreePromotion=1}} {UNITCLASS_WORKBOAT UNITCLASS_GALLEY UNITCLASS_TRIREME UNITCLASS_CARAVEL UNITCLASS_GALLEON UNITCLASS_PRIVATEER}} {{{PROMOTION_SEA_RAIDER bFreePromotion=1}} bFreePromotionAllUnitCombats=1 bFreePromotionNoUnitCombat=1 {DOMAIN_LAND}} {{{PROMOTION_SHIPWRECK_LORE bFreePromotion=1}} bFreePromotionAllUnitCombats=1 bFreePromotionNoUnitCombat=1 {DOMAIN_SEA}}<br>昇進 LONGSHIP: Movement bRiverNavigation=1 bRiverAttack=1<br>昇進 SEA_RAIDER: Movement bFreeEmbark=1<br>昇進 SHIPWRECK_LORE: Shipwreck iRange=3 {TERRAIN_OCEAN} |
| RAGNAR | 略奪行 `RAIDING` | FreePromotionSets {{{PROMOTION_RAIDING bFreePromotion=1}} bFreePromotionAllUnitCombats=1 {DOMAIN_LAND}}<br>昇進 RAIDING: Pillage bNoMoveCost=1 iHealPercent=25 iExperience=1 |
| ERIK_THE_RED | 緑の島 `GREEN_ISLAND` | CityFoundedTerrains iRange=1 {TERRAIN_TUNDRA TERRAIN_GRASS} {TERRAIN_SNOW TERRAIN_PLAINS}<br>FreePromotionSets {{{PROMOTION_DRIFT_ICE bFreePromotion=1}} bFreePromotionAllUnitCombats=1 bFreePromotionNoUnitCombat=1 {DOMAIN_LAND DOMAIN_SEA}}<br>昇進 DRIFT_ICE: Movement {{FEATURE_ICE}} |
| **ZULU** | アマブト `AMABUTHO` | Conscription iMaxConscript=2 iPopulationModifier=-50 iMinCityPopulationChange=-2 iMinCulturePercentChange=-10 iPopAngerChange=-1 iAngerLengthPercent=-25 bNoExperiencePenalty=1 |
| SHAKA | 牛の角の陣 `BULL_HORNS` | FreePromotionSets {{{PROMOTION_BULL_HORNS bFreePromotion=1}} bFreePromotionAllUnitCombats=1 {DOMAIN_LAND} {DOMAIN_LAND}}<br>昇進 BULL_HORNS: ConditionalCombat {iSidePercent=1 iRearPercent=2 iMaxUnitsPerPlot=10} |
| **VATICAN** | 聖座 `HOLY_SEE` | iBonusStackLimit 2<br>iMaxNationalWondersPerCityForOCC -1<br>iCityRadiusChange 2<br>bOneCityChallenge 1<br>iCultureRangeChange 2<br>PyOnCityFounded foundReligionInFirstCity(pPlayer, 'RELIGION_CHRISTIANITY') |
| INNOCENT | 教皇権 `PLENITUDO_POTESTATIS` | Excommunication AttitudeThreshold=ATTITUDE_ANNOYED<br>VoteSources {DIPLOVOTE_POPE} {{DIPLOVOTE_POPE iPercent=20}} {{DIPLOVOTE_POPE iPercent=-50}} |
| **HUNS** | 民族大移動 `GREAT_MIGRATION` | BonusCountYields 食料資源 食料+0.25、金属・燃料など 生産+0.5、高級資源 商業+1（資源1個につき、各都市）<br>iMaxCities 3<br>RelocateWaterRanges {TECH_SAILING iWaterPlots=1} {TECH_OPTICS iWaterPlots=2} {TECH_ASTRONOMY iWaterPlots=3} |
| ATTILA | 神の鞭 `SCOURGE_OF_GOD` | FreePromotionSets {{{PROMOTION_SCOURGE_MOUNTED bFreePromotion=1}} {{UNITCOMBAT_MOUNTED bFreePromotionUnitCombat=1}}} {{{PROMOTION_SCOURGE_MELEE bFreePromotion=1}} {{UNITCOMBAT_MELEE bFreePromotionUnitCombat=1}}} {{{PROMOTION_SCOURGE_ARMOR bFreePromotion=1}} {{UNITCOMBAT_ARMOR bFreePromotionUnitCombat=1} {UNITCOMBAT_HELICOPTER bFreePromotionUnitCombat=1}}}<br>昇進 SCOURGE_MOUNTED: ConditionalCombat {{BONUS_HORSE iCombatPercent=5} {BONUS_IVORY iCombatPercent=5} {BONUS_IRON iCombatPercent=5}} iBonusCombatMaxPercent=50<br>昇進 SCOURGE_MELEE: ConditionalCombat {{BONUS_COPPER iCombatPercent=5} {BONUS_IRON iCombatPercent=5}} iBonusCombatMaxPercent=50<br>昇進 SCOURGE_ARMOR: ConditionalCombat {{BONUS_OIL iCombatPercent=5} {BONUS_ALUMINUM iCombatPercent=5}} iBonusCombatMaxPercent=50 |
| **HAWAII** | 星の航海術 `WAYFINDING` | TerrainYieldChanges {TERRAIN_OCEAN {iYield=1}}<br>TerrainTrades {TERRAIN_OCEAN bTerrainTrade=1}<br>bStockEspionageBeforeContact 1<br>ExplorationRewards {EXPLORE_PLOT_WATER COMMERCE_RESEARCH iPercent=50} {EXPLORE_PLOT_WATER COMMERCE_GOLD iPercent=25} {EXPLORE_PLOT_WATER COMMERCE_ESPIONAGE iPercent=25} |
| KAMEHAMEHA | 砕けた櫂の法 `SPLINTERED_PADDLE` | CityEffects {{bOverseas=1} iHappiness=1}<br>Regions iOverseasMaintenanceModifier=-50<br>Borders bNoPillage=1 |
| MAUI | 神の釣り針 `FISHHOOK_OF_MAUI` | SeaCities bFoundInOcean=1 IslandTerrain=TERRAIN_PLAINS bIslandHills=1 bNoInlandCities=1<br>PyOnCityFounded addCityBonuses(pCity, ['BONUS_FISH', 'BONUS_CRAB', 'BONUS_CLAM'], 2, 'IMPROVEMENT_FISHING_BOATS', 1) |
| **VANDAL** | 蛮族の盟主 `BARBARIAN_OVERLORD` | Barbarian bAlly=1 bVision=1 bPermanentAlliance=1 bNoAIBonus=1 bNoCityFlip=1 bHeal=1 bHandOverCities=1 bCityView=1 bUnitsJoin=1 iGatherRange=8 bShareMilitaryTech=1 bTrade=1 bUseBonuses=1<br>PyOnGameStart forceGameOption(pPlayer, eTrait, 'GAMEOPTION_RAGING_BARBARIANS')<br>PyOnBeginTurn barbarianTribute(pPlayer, 3) |
| GAISERIC | ローマ略奪 `SACK_OF_ROME` | iPillageGoldModifier 100<br>iUnitUpkeepModifier -50<br>iUnitSupplyModifier -50<br>Conquest iGoldModifier=100 |
| **MAPUCHE** | アラウコの抵抗 `ARAUCO_RESISTANCE` | FreePromotionSets {{{PROMOTION_ARAUCO_RESISTANCE bFreePromotion=1}} bFreePromotionAllUnitCombats=1 {DOMAIN_LAND}}<br>昇進 ARAUCO_RESISTANCE: ConditionalCombat {iPerTechCost=1 iMax=30} |
| LAUTARO | 敵に学ぶ `LEARN_FROM_ENEMY` | FreePromotionSets {{{PROMOTION_LAUTARO_SPOILS bFreePromotion=1}} bFreePromotionAllUnitCombats=1 {DOMAIN_LAND}}<br>昇進 LAUTARO_SPOILS: CombatPromotions iStealCount=-1 CombatSpoils CostCommercePercents=[0,50] iExperiencePercent=100 bUpgradeToLoser=1 |
| **IROQUOIS** | 森の民 `FOREST_PEOPLE` | FeatureEffects {{FEATURE_FOREST bMaintain=1}} {{FEATURE_FOREST ROUTE_ROAD}} |
| HIAWATHA | 森を育む `FOREST_KEEPER` | FeatureEffects {{FEATURE_FOREST iGrowthChange=40}}<br>FreePromotionSets {{{PROMOTION_WOODSMAN2 bFreePromotion=1}} bFreePromotionNoUnitCombat=1 {DOMAIN_LAND}} |
| **BRAZIL** | 密林の民 `JUNGLE_PEOPLE` | FeatureEffects {{FEATURE_FOREST FEATURE_JUNGLE iConversionChance=100}} {{FEATURE_JUNGLE Yields=[2,0,0]}} {{FEATURE_JUNGLE iHealthPercent=75}} {{FEATURE_JUNGLE bMaintain=1}} {{FEATURE_JUNGLE ROUTE_ROAD}} |
| PEDRO_II | カーニバル `CARNIVAL` | iWeLoveTheKingChance 100 |
| **VENICE** | リアルト `RIALTO` | BuildingCosts {BUILDING_CORPORATION_1 iCost=600} {BUILDING_CORPORATION_2 iCost=600} {BUILDING_CORPORATION_3 iCost=600} {BUILDING_CORPORATION_4 iCost=600} {BUILDING_CORPORATION_5 iCost=600} {BUILDING_CORPORATION_6 iCost=600} {BUILDING_CORPORATION_7 iCost=600}<br>bNoCorporationCompetition 1<br>Abilities bGoldTrading=1<br>Deals iGoldLimitModifier=100 bReexport=1 |
| DANDOLO | 第四回十字軍 `FOURTH_CRUSADE` | HireWar bIgnoreAttitude=1 iMaxCities=1 {bCoastal=1} iGarrison=2 |
| **AUSTRIA** | 汝は結婚せよ `TU_FELIX_AUSTRIA` | iAttitudeChange 2<br>Marriage iTurns=30 AttitudeThreshold=ATTITUDE_PLEASED iAttitudeChange=2 iMinCities=3 iMaxCities=1 bExtinction=1 iGarrison=1 |
| MARIA_THERESA | 国母 `MOTHER_OF_THE_REALM` | （数値のタグなし） |
| **MINOA** | 宮殿の倉 `PALACE_STORES` | FoodSharing iPercent=30 iFullCityPercent=100 iDeliveryBonus=50 |
| MINOS | 迷宮と貢ぎ物 `LABYRINTH_AND_TRIBUTE` | PeaceTribute iTurns=9 iPayments=3 iPopulation=1 iMinWarSuccess=10<br>PyOnWarDeclared raiseLabyrinth(pPlayer, bAggressor, 25, 6) |
| **HITTITE** | 鉄の秘密 `SECRET_OF_IRON` | IgnoreTechPrereqs {TECH_IRON_WORKING}<br>RivalTechCosts {TECH_IRON_WORKING iModifier=100}<br>Reveal {BONUS_IRON} |
| HATTUSILI | カデシュ条約 `TREATY_OF_KADESH` | Abilities bDefensivePactTrading=1<br>PyOnGameStart forceGameOption(pPlayer, eTrait, 'GAMEOPTION_PERMANENT_ALLIANCES') |
| **INDONESIA** | ヌサンタラ `NUSANTARA` | BuildingEffects iAirlift=1 {iRange=10 {bCoastal=1} bNoOcean=1 OceanTech=TECH_ASTRONOMY Text=TXT_KEY_AIRLIFT_NUSANTARA Help=TXT_KEY_AIRLIFT_NUSANTARA_HELP Button=,Art/Interface/Buttons/Units/Galleon.dds,Art/Interface/Buttons/Unit_Resource_Atlas.dds,5,9} |
| GAJAH_MADA | 香料諸島 `SPICE_ISLANDS` | iDistantCityPlotHelp 10<br>PyOnCityFounded grantNextBonus(pPlayer, eTrait, pCity, ['BONUS_NUTMEG', 'BONUS_CLOVES', 'BONUS_CINNAMON'], 2, 10) |
| **ASSYRIA** | 粘土板の戦利品 `TABLET_SPOILS` | Conquest {bTech=1 iResearchPerPopulation=20 iResearchBuildingCostPercent=20 iResearchCulturePercent=10} |
| TIGLATH_PILESER | 帝国の属州 `IMPERIAL_PROVINCES` | Borders {iTurnsAfterPeace=10 iTurnsWithoutUnit=5} |
| ASHURBANIPAL | バビロンの包囲 `SIEGE_OF_BABYLON` | Siege iMaxOpenPlots=1 iSurrenderTurns=5 iGarrisonDamage=10 iGarrisonDamageLimit=90 |
| **RYUKYU** | 万国津梁 `BRIDGE_OF_NATIONS` | bHumanCanBeVassal 1<br>MultipleMasters TECH_WRITING iTradeCommercePercent=25 bNoUnhappiness=1 iHappiness=1 iHealth=1<br>iTributeDemandTurns 20 |
| SHO_SHIN | 首里に集う按司 `AJI_OF_SHURI` | CapitalBuildingEffects {BUILDINGCLASS_CASTLE iFreeSpecialist=1 iHappiness=1 iHealth=1} |
| **FLORENCE** | 花の都 `CITY_OF_FLOWERS` | CultureVictory iNumCities=1 iCulturePercent=200<br>ExtraCultureLevels {iCulturePercent=140} {iCulturePercent=170} |
| COSIMO | メディチ銀行 `MEDICI_BANK` | iTradeRouteCultureToCapitalPercent 20 |
| **SCYTHIA** | 義兄弟の杯 `BLOOD_BROTHERS` | ExtraTrainedUnits {{UNITCOMBAT_MOUNTED} iExperiencePercent=50}（1 体・毎回・追加の費用なし。2027-01-02 に追加） |
| TOMYRIS | 血の革袋 `SKIN_OF_BLOOD` | Actions OnCombatWon iHeal=30（2027-01-02 に追加） |
