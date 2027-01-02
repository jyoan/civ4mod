# この Mod で追加した XML タグ（索引）

タグの仕様は `docs/tags/` に分野ごとに分けてある。**丸ごと読まず、タグ名で Grep してから該当の項目だけ読む**（例: `Grep "iCityRadiusChange" docs/tags`）。1 つの見出し（`##` か `###`）が 1 つのタグ（または関連するタグの組）の仕様で、次の見出しまでがその項目。

| ファイル | 内容 |
|---|---|
| `docs/tags/trait-economy.md` | 志向: 産出・商業・幸福・健康・偉人・黄金時代・交易路（交易路から入る文化 `iTradeRouteCulturePercent`、相手の都市の文化が首都に入る `iTradeRouteCultureToCapitalPercent`、戦争で切れない `bKeepTradeRoutesDuringWar`、他の 2 国の交易から利益を得る `TransitTrade`、外国の都市が先に自分の都市と交易し、その一部を得る `IncomingTradeRoutes`）、離れた水源まで届く水道橋 `Water/LongAqueduct`、資源の個数による産出 `BonusCountYields`、軍事ユニット以外のユニットの生産 `iNonMilitaryProductionModifier`、施設の数による無償の専門家 `ImprovementSpecialistThresholds`、専門家ごとの偉人ポイント `SpecialistGreatPeoplePoints`、偉人ポイントを首都に集める `iGreatPeopleToCapitalPercent`、建てたあとに時代が進むごとの建物の産出と商業 `BuildingEraChanges`、ほかの都市の建物が首都に与える専門家・幸福・衛生・産出・商業 `CapitalBuildingEffects`、借金 `iDebtTurns` |
| `docs/tags/trait-military.md` | 志向: ユニット・戦闘・征服・昇進・経験値・維持費・生産コスト（建物ごとの値段 `BuildingCosts` も）・都市の包囲と開城 `Siege`・征服した都市の技術と研究 `Conquest/Knowledge`・指揮官と戦術の普及 `Commander`・戦闘レベルで全ユニットの戦闘力 `CombatLevel`・生産したユニットに付いてくる同じユニット `ExtraTrainedUnits`（建物にも） |
| `docs/tags/trait-territory.md` | 志向: 地形・地形の特徴・国境・移動・運河・道・蛮族・資源の発見・地図の端のつながり `MapWrap`・国境の壁 `Borders/Wall`・敵の土地の占領 `Borders/Occupation`・国境の伸び `Borders/ExtendAlong` |
| `docs/tags/trait-religion.md` | 志向: 宗教の数による効果、宣教師、宗教の伝播（`PyOnOtherReligionFounded`、宗教がある都市への自然な伝播 `Religion/NaturalSpread` も）、文化による不満 |
| `docs/tags/trait-cities.md` | 志向: 都市・都市圏・都市の数・文化圏・文化勝利の条件 `CultureVictory`・制覇勝利の陸地 `iVictoryLandPercentChange`・全盛の上の段階 `ExtraCultureLevels`・新しい都市・都市の移動が水を越える `RelocateWaterRanges`・文化による反乱・都市圏の地形による建物の生産・世界遺産の完成時・国家遺産の数・世界遺産の複製 `WonderReplica`・都市の条件ごとの効果 `CityEffects`（首都・海沿い・淡水・川沿い・他国の旧首都・丘陵・海外・占領した都市・国教のある都市・人口の下限と上限。都市の淡水 `bFreshWater`、無償の市民 `iFreeCitizen` も）、都市のある時間帯の数による首都の産出 `TimeZones`（開拓者を選ぶと縞模様が出る）、都市どうしの食料の分配 `FoodSharing`、外洋に島を浮かべて建てる都市と内陸の禁止 `SeaCities` |
| `docs/tags/trait-rules.md` | 志向: 社会制度・技術・前提技術なしの研究 `IgnoreTechPrereqs`・ほかの文明の研究費の割り増し `RivalTechCosts`・技術の自動共有 `TechShare`（友好的な相手だけ・1 ターンの上限も）・陳腐化・固有ユニット・緊急生産・余った食料による生産 `FoodProduction`（社会制度にも）・ランダムイベント・施設の固定、技術の能力 `Abilities`（取引の許可・橋・灌漑・水上の作業・追加の移動力など）、社会制度の規則 `CivicRules`（外国交易路なし・企業なし・国教など）、企業の競合をなくす `bNoCorporationCompetition`、`GlobalDefines.xml` の定数を持ち主だけ変える `RuleChanges`（回復・食料の消費・渡河・海上封鎖など 30 個）、建物の効果 `BuildingEffects`（無政府期間・空輸・核・海タイルの産出・宇宙船の部品の生産など）、宇宙船の打ち上げ `Spaceship`（到着までのターン数・成功率）、ペディアから隠す `bGraphicalOnly` |
| `docs/tags/trait-diplomacy.md` | 志向: 外交（属国 `bHumanCanBeVassal`・`FoundingVassal`、AI を雇って攻めさせる `HireWar`、都市を継ぐ婚姻 `Marriage`、大義のある戦争 `JustWar`、優勢の講和で市民を納めさせる貢ぎ物 `PeaceTribute`、2 つの文明を 1 人で動かす同君連合 `PersonalUnion`、国を分けて植民地にする `SplitEmpire`（植民地がなる文明の一覧も）、離れない属国 `VassalLoyalty`、複数の国の属国 `MultipleMasters`、開戦前の降伏の勧告 `Submission`、情報の公開 `bReveal...`、接触前の諜報の蓄積 `bStockEspionageBeforeContact`、取引 `Deals`、レンドリース `LendLease`（相互通行条約・軍事ユニットだけの条件も）、宣戦した側の記録と非難 `iDenounceAttitudeChange`、解放の見返り `Liberation`、破門の条件 `Excommunication`、決議の機関 `VoteSources`（常に事務総長・追加の票・決議の間隔）、破門の決議 `VoteInfo/Excommunication`、十字軍の決議 `VoteInfo/Crusade`（参加国と異教徒の志向 `CrusaderTraits`・`TargetTraits`、改宗で終わる `bEndOnConversion`）・`VoteInfo/PrereqOrTraits`、宗主国と独立戦争 `FoundingOverlord`・`iTributeDemandTurns`、相互不可侵条約 `iNonAggressionTurns`、挑発して宣戦させる `ProvokeWar`） |
| `docs/tags/vote.md` | 決議（`VoteInfo`）: 破門 `Excommunication`・十字軍 `Crusade`・提案できる志向 `PrereqOrTraits`・すべての文明に効き続ける法 `Law` と国際会議 `DIPLOVOTE_CONGRESS` |
| `docs/tags/actions.md` | 志向・ユニット・昇進・建造物・技術・社会制度: 出来事の効果を Python なしで書く `Actions`（`When`・`If`・`Do`）。ユニットと昇進の 11 個の Python フック（`PyOnCreated`・`PyOnMove` など）、建造物・技術・社会制度・宗教・企業・プロジェクト・施設の出来事（`PyOnCityAcquired`・社会制度の `PyOnBeginTurn`・施設の `PyOnPillage` など）、AI がその Info を選ぶときの価値 `iAIValue`、指導者の交代 `LeaderType`、目標の一覧の画面 `bActionProgressScreen` も |
| `docs/tags/trait-hooks.md` | 志向: Python フック（`Py...`）と `CvHookUtils.py` の共通関数（暦の偉人・優先地域）、`ConditionalFreeTraits`、`bLongCountCalendar`、ユニット・戦闘・都市・外交のフック（`PyOnUnitBuilt`・`PyOnCombatWon`・`PyOnCityGrowth`・`PyOnAnarchyStart` など 22 個）、Python から仕組みを動かす関数（`excommunicate`・`joinPlayer`・`setLabyrinthWall`・`startCrusade`・`setExtraWrap` など 21 個） |
| `docs/tags/espionage.md` | 諜報任務: 志向による使用の制限（`PrereqOrTraits`・`DisableTraits`）、この Mod で足した任務（要人の殺害・誘拐、任意の社会制度を押し付ける体制転覆 `bSwitchAnyCivic`、任意の宗教か国教なしを押し付ける国教転覆 `bSwitchAnyReligion`・`bSwitchNoReligion`）、資源の密輸 `SmuggleBonuses`、都市の買収 `BuyCity`、相手の情報が見えるパッシブの任務 `bSeeWonderProduction`・`bSeeWarPlans`・`bSeeHiddenAttitude` |
| `docs/tags/promotion.md` | 昇進（戦闘の結果・移動・そのほか、蛮族の捕獲 `CombatSpoils/iBarbarianCapturePercent`、蛮族・動物からの経験値の上限と大将軍ポイント `BarbarianExperience`、沈んだ船の積み荷の漂着 `Shipwreck`、AI が動かすユニット `bAIControl`、都市に駐在している間の効果 `Presences`、数ターンごとの経験値 `FreeXP/iTurns`）、昇進・施設・プロジェクト・宗教・企業の AI の重み `iAIWeight` |
| `docs/tags/promotion-combat.md` | 昇進: 戦闘力（相手・場所・状態による %。かつての宗主国の記録も）、海に面した陸と近海 `iCoastal`、平地での撤退率 `iFlatlandWithdrawal`、正戦 `iJustWar`、相手の社会制度 `CivicCombatPercents`、正面と背後 `Facing`（向きを変える `COMMAND_TURN`） |
| `docs/tags/spell.md` | 呪文 |
| `docs/tags/building-civ.md` | 建物・文明・指導者（AI の好き嫌い `DislikedCivics`・`DislikedReligions`・`BonusPreferences`、途中で就く指導者の最初の指導者 `StartLeader`）、すべての文明との遭遇が条件の建物 `bPrereqMetAllCivs`、相手の行い（都市の解放・占領）への態度 `Agendas` と AI の解放 `LiberateAttitudeThreshold` |
| `docs/tags/improvement.md` | 施設・作業（川を掘る作業 `RiverEdge`、作業の禁止 `DisableTraits`、施設の変化 `Transform`、建てたタイルを領土にする `bClaimsPlot`・場所を都市との距離で絞る `Outpost`・市民なしで育つ `bUpgradeUnworked` も） |
| `docs/tags/civic.md` | 専門家・社会制度（社会制度と技術の禁止 `DisableTraits` も）・資源（移動する資源 `Wander` も）・イベント（連続イベントの `bNoIgnore`・`canDoUnchosen` も）・生産の種類・プロジェクト（都市を動かす `RelocateDirection`、ユニットの Python フック `PyOnCreated`・`PyOnDeath` も）。2026-12-07 に `improvement-civic.md` を 2 つに分けた |
| `docs/tags/unit.md` | ユニット（前提・駐留・アップグレードの割引・傑作の反乱の期間・大将軍の経験値を受け取らない `bNoGrantedExperience`） |
| `docs/tags/corporation.md` | 企業（`PrereqOrTraits`）、宗教・企業のフォントの記号（`FontSymbolOf`） |
| `docs/tags/misc.md` | ゲームオプション、タグのない機能（地域区分など）、志向の付け外しの仕組み、ゲームルール（`GlobalDefinesAlt.xml`）、BtS 本体の修正（Unofficial Patch を含む）、画面の表示の追加、この Mod で追加した志向 |

- 項目の形: 見出しはタグ（`` `TraitInfo/iFoo` ``。組なら `、` で並べる）、1 行目は `- ファイル: ` とタグを書く XML ファイル、続けて 1 文ずつ `- ` の箇条書き。列挙が長くなる文は `- 〜:` の下に `  - ` で並べる。**1 行を長くしない**（Grep が長い行を省略して表示しない）
- 複数のファイルに同じタグがあるものは、最初のファイルの分野に書く（例: 志向と社会制度にある `UnitCombatUpgradeDiscounts` は志向のファイル）
- 新しいタグの項目は、該当する分野のファイルの末尾（そのファイルが分野ごとに `##` で分かれていれば、その分野の末尾）に足す。どの分野にも合わない志向のタグは `trait-rules.md` に足す
- 1 ファイルが 40KB を超えたら、さらに分ける（この索引も直す）

## 志向のタグのノードと旧名（2026-11-29）

- 志向の Schema（`CIV4CivilizationsSchema.xml` の `TraitInfo`）は、分野ごとに見出しのコメント（`<!-- Golden ages -->` など）を入れて並べてある。
- その前の `ElementType` の宣言も同じ見出し（`<!-- Trait tags: Golden ages -->`）で分けてある（2026-12-03）。先頭の `Child elements shared by ...` には、複数の見出しや文明・指導者の Info から使われる子要素（`iYield`・`BuildingClassType` など）を置く。新しいタグの宣言は該当する見出しの下に、子要素を親より先に書く。
- 検証用の `TRAIT_TEST`（`CIV4TraitInfos.xml`）にも同じ見出しのコメントを入れてある。値を足すときは該当する見出しの下に置く（`TraitInfo` の直下のコメントは、DLL がタグ名で子要素を探すので読み込みに影響しない）。
- この Mod 独自の関連するタグはノードにまとめた（`CvTraitInfo::readNodes`・`readNodes2`。getter と Python の名前は旧名のまま）。
- 社会制度・建物などと同じ名前のタグはノードに入れず、同じ見出しの下でノードの隣に置く。
- 旧名（`docs/archive/test-log-2026.md` や古いコメントに残る）と新しい書き方:
  - `iHappinessPerReligion` → `Religion/iHappiness`
  - `iHealthPerReligion` → `Religion/iHealth`
  - `CommercePerReligion` → `Religion/Commerces`
  - `CommercePercentPerReligion` → `Religion/CommercePercents`
  - `YieldPerReligion` → `Religion/Yields`
  - `iExperiencePerReligion` → `Religion/iExperience`
  - `iGreatPeopleRatePerReligion` → `Religion/iGreatPeopleRate`
  - `iGoldenAgeGreatPeopleRateModifier` → `GoldenAge/iGreatPeopleRateModifier`
  - `iGoldenAgeLandMovesChange` → `GoldenAge/iLandMovesChange`
  - `iGoldenAgeSeaMovesChange` → `GoldenAge/iSeaMovesChange`
  - `iGoldenAgeUnitsChange` → `GoldenAge/iUnitsChange`
  - `GoldenAgeUnitClasses` → `GoldenAge/UnitClasses`
  - `iAnarchyGoldenAgePercent` → `GoldenAge/iAnarchyPercent`
  - `bRevealWonderProduction` → `Reveal/bWonderProduction`
  - `bRevealWarPlans` → `Reveal/bWarPlans`
  - `bRevealHiddenAttitude` → `Reveal/bHiddenAttitude`
  - `RevealBonuses` → `Reveal/Bonuses`
  - `bGainTraitOnCapitalCapture` → `TraitGain/bOnCapitalCapture`
  - `bGainTraitsOnElimination` → `TraitGain/bOnElimination`
  - `RandomBasicTraits` → `TraitGain/RandomBasic`
  - `GainTraitsOnFriendly` → `TraitGain/OnFriendly`
  - `bIgnoreEvents` → `Events/bIgnore`
  - `iEventChanceChange` → `Events/iChanceChange`
  - `bNoFirstEventDelay` → `Events/bNoFirstDelay`
  - `iNewWorldCityPopulation` → `Regions/iNewWorldCityPopulation`
  - `iOverseasCityPopulation` → `Regions/iOverseasCityPopulation`
  - `iOverseasMaintenanceModifier` → `Regions/iOverseasMaintenanceModifier`
  - `iDistantTradeRouteModifier` → `Regions/iDistantTradeRouteModifier`
  - `iEnemyMoveCostInBorders` → `Borders/iEnemyMoveCost`
  - `iRouteMovementModifierInBorders` → `Borders/iRouteMovementModifier`
  - `bNoPillageInBorders` → `Borders/bNoPillage`
  - `bNoGlobalWarmingInBorders` → `Borders/bNoGlobalWarming`
  - `PassableTerrainsInBorders` → `Borders/PassableTerrains`
  - `PassableFeaturesInBorders` → `Borders/PassableFeatures`
  - `EnemyAttrition` → `Borders/EnemyAttrition`
  - `bBarbarianAlly` → `Barbarian/bAlly`
  - `bBarbarianVision` → `Barbarian/bVision`
  - `FeatureConversions` → `FeatureEffects/Conversions`
  - `FeatureYieldChanges` → `FeatureEffects/YieldChangeList`
  - `FeatureProductionChanges` → `FeatureEffects/ProductionChanges`
  - `FeatureGrowthChanges` → `FeatureEffects/GrowthChanges`
  - `FeatureHealthChanges` → `FeatureEffects/HealthChanges`
  - `FeatureHealChanges` → `FeatureEffects/HealChanges`
  - `MaintainFeatures` → `FeatureEffects/Maintain`
  - `FeatureRoutes` → `FeatureEffects/Routes`
  - `RiverEdgeYieldPercents` → `Water/RiverEdgeYieldPercents`
  - `LakePlotYieldChanges` → `Water/LakeYieldChanges`
  - `LakePlotYieldChangesPerEra` → `Water/LakeYieldChangesPerEra`

## 3.0 のあとで変えた名前（2026-12-31）

- 3.0 で公開したタグのうち、働きが名前からわからないものを変えた。**旧名も読み続ける**（`CvTraitInfo.cpp` の `readRenamedValue`。両方あれば新しい名前）。C++・Python の getter の名前は旧名のまま。
- 旧名の一覧は `tools\check_names.py` の `OLD_NAMES` にもあり、この Mod の XML が旧名を使うと check_refs が警告する（旧名の確認用の `TRAIT_TEST_OLD_NAMES` を除く）。利用者向けの表は `docs/manual/ja/README.md`・`en/README.md`。
- 旧名と新しい名前:
  - `MapWrap/bUnitsWrapX`・`bUnitsWrapY` → `bOwnerWrapX`・`bOwnerWrapY`（つながって見えるのは、志向を持つプレイヤー。ユニットだけではない）
  - `Siege/iMaxGap` → `iMaxOpenPlots`
  - `FoodSharing/iCappedPercent` → `iFullCityPercent`
  - `TimeZones/iSeaZoneLand` → `iMinLandPlots`
  - `Borders/Occupation/iKeepTurns` → `iTurnsAfterPeace`、`iUnheldTurns` → `iTurnsWithoutUnit`
  - `iGreatPeoplePoolPercent` → `iGreatPeopleToCapitalPercent`
  - `ProvokeWar/bProvokeWar` → 不要（ノードがあれば有効。0 なら無効のまま）
- 3.0 より後に作ったタグ（公開していない）も同じ日に直した。旧名は読まない: `Borders/Follow`（`FollowedFeatures`・`FollowedRoutes`）→ `Borders/ExtendAlong`（`Features`・`Routes`）、`GreatGeneralLevel` → `CombatLevel`、`Commander/CommanderUnitClass` → `UnitClassType`、`CommanderTactics` → `TacticTraits`、`Outpost` の `iCityDistance`・`iForeignCityDistance`・`iLostGold` → `iMaxCityDistance`・`iForeignCityExclusionRange`・`iCompensationGold`、`LiberationAgenda` → `Agendas`、Python の `goldRush` → `attractImmigrants`、開始バイアスの `iStartBiasSouth`・`StartBias/iSouth` → 緯度の範囲 `StartBiasLatitudes`・`StartBias/Latitudes`。

## 都市の条件ごとの効果 `CityEffects` と v1.0 の旧タグ（v2、2026-12-09）

- 都市系の効果は、志向の `CityEffects/CityEffect` に「条件 `CityCondition` + 効果のタグ」で書く（`docs/tags/trait-cities.md`）。条件は `bCapital`・`bCoastal`・`bFreshWater`・`bRiver`・`bFormerCapital`・`bHills`・`bOverseas`・`bConquered`・`bStateReligion`・`iMinPopulation`・`iMaxPopulation`（書いたものをすべて満たす都市。なしは全都市）。効果は `iHappiness`・`iHealth`・`iFreeSpecialist`・`iTradeRoutes`・`bFreshWater`・`bAddsFreshWater`・`iFreeCitizen`（`FreeCitizenPlots`）・`YieldChanges`・`CommerceChanges`・`PopulationYieldPercents`・`PopulationCommercePercents`・`YieldModifiers`・`CommerceModifiers`・`TerrainYieldPercents`・`BuildingProductionModifiers`・`NearbyCityCommerce`。
- 都市の条件を持つ新しいタグは、`bCoastalOnly` のような専用の真偽を作らず `CityCondition` を使う（読み込みは `CityCondition::read`、判定は `CvCity::isCityConditionMet`、説明文は `getCityConditionText` か、名前だけの `getCityConditionNames`）。`CityFoundedUnits`・`HireWar`・`BuildingEffects/Airlift` がその例。
- 都市や首都に産出か商業を足すタグは、`YieldChanges` と `CommerceChanges`（% なら `YieldModifiers` と `CommerceModifiers`）の両方を持たせる。
- `CityEffect` の中の効果のタグは BtS の名前（`YieldModifiers`・`CommerceModifiers` など）を使う。「社会制度・建物と同じ名前のタグはノードに入れない」規則の例外で、`CityEffect` の中だけ。
- 首都や沿岸に固定だった v1.0 のタグは、v2 では非推奨として読み替え、v3 で削除した（2026-12-17。書き換え先）:
  - `CapitalYieldModifiers` → `CityEffect` の `CityCondition/bCapital` + `YieldModifiers`
  - `CapitalCommerceModifiers` → `CityCondition/bCapital` + `CommerceModifiers`
  - `CapitalTerrainYieldPercents` → `CityCondition/bCapital` + `TerrainYieldPercents`
  - `FormerCapitalBuildingProductionModifiers` → `CityCondition/bFormerCapital` + `BuildingProductionModifiers`
  - `NearbyCityCommerce/bDoubleInCapital` → `CityCondition/bCapital` + 同じ `NearbyCityCommerce` の項目をもう 1 つ
  - `CityFoundedUnits/CityFoundedUnit/bCoastalOnly` → 同じ `CityFoundedUnit` の `CityCondition/bCoastal`
- `iCapitalBuildingProductionModifier`（首都にある建物の生産）は都市の条件ではないので、そのまま残す。
- 都市の条件ではないが、同じ扱いの v1.0 のタグ（v3 で削除）:
  - 志向の `ForbiddenCivics` → 社会制度の `DisableTraits`（禁止される社会制度の側に志向を書く。`docs/tags/civic.md`）

## 昇進・建物・ユニットのノードと旧名（2026-11-29）

- 昇進の Schema（`CIV4UnitSchema.xml` の `PromotionInfo`）も見出しのコメントで並べてある。建物・ユニットはノードだけ（見出しなし）。
- `CityPrereqs` は建物とユニットで同じノード。
- 昇進:
  - `iExpireChance` → `Expire/iChance`
  - `bRemovedByCombat` → `Expire/bByCombat`
  - `bRemovedWhenHealed` → `Expire/bWhenHealed`
  - `PromotionVictory` → `CombatPromotions/Victory`
  - `iPromotionVictoryChance` → `CombatPromotions/iVictoryChance`
  - `PromotionCombatApply` → `CombatPromotions/Apply`
  - `iPromotionCombatApplyChance` → `CombatPromotions/iApplyChance`
  - `iCombatPromotionStealChance` → `CombatPromotions/iStealChance`
  - `iCombatPromotionStealCount` → `CombatPromotions/iStealCount`
  - `iFreeXPPerTurn` → `FreeXP/iPerTurn`
  - `iFreeXPCap` → `FreeXP/iCap`
  - `iGoldFromCombat` → `CombatSpoils/iGold`
  - `iCombatGoldStealPercent` → `CombatSpoils/iGoldStealPercent`
  - `iCombatGoldStealMax` → `CombatSpoils/iGoldStealMax`
  - `iCombatGoldPerStrength` → `CombatSpoils/iGoldPerStrength`
  - `iCombatCapturePercent` → `CombatSpoils/iCapturePercent`
  - `iCombatHealPercent` → `CombatSpoils/iHealPercent`
  - `aiCombatCostCommercePercent` → `CombatSpoils/CostCommercePercents`
  - `iCombatExperiencePercent` → `CombatSpoils/iExperiencePercent`
  - `bUpgradeToLoser` → `CombatSpoils/bUpgradeToLoser`
  - `iEnslavementChance` → `Enslavement/iChance`
  - `EnslavedUnitClass` → `Enslavement/EnslavedUnitClass`
  - `EnslavementUnitClasses` → `Enslavement/UnitClasses`
  - `iCombatPercentInBorders` → `ConditionalCombat/iInBorders`
  - `iCombatPercentOverseas` → `ConditionalCombat/iOverseas`
  - `iCombatPercentForeignTerritory` → `ConditionalCombat/iForeignTerritory`
  - `iOtherReligionCombatPercent` → `ConditionalCombat/iOtherReligion`
  - `iGoldenAgeAdvantageCombatPercent` → `ConditionalCombat/iGoldenAgeAdvantage`
  - `iStateReligionCityAttack` → `ConditionalCombat/iStateReligionCityAttack`
  - `iStrongerEnemyCombatPercent` → `ConditionalCombat/iStrongerEnemy`
  - `iFormerMasterCombatPercent` → `ConditionalCombat/iFormerMaster`
  - `Encirclement` → `ConditionalCombat/Encirclement`
  - `AttackFromTerrains` → `ConditionalCombat/AttackFromTerrains`
  - `AttackFromFeatures` → `ConditionalCombat/AttackFromFeatures`
  - `BuildingCombatPercents` → `ConditionalCombat/BuildingCombatPercents`
  - `iBuildingCombatMaxPercent` → `ConditionalCombat/iBuildingCombatMaxPercent`
  - `BonusCombatPercents` → `ConditionalCombat/BonusCombatPercents`
  - `iBonusCombatMaxPercent` → `ConditionalCombat/iBonusCombatMaxPercent`
  - `iWarWearinessCombatPercent` → `ConditionalCombat/iWarWeariness`
  - `iWarWearinessCombatMaxPercent` → `ConditionalCombat/iWarWearinessMax`
  - `bRiverNavigation` → `Movement/bRiverNavigation`
  - `bFreeEmbark` → `Movement/bFreeEmbark`
  - `ImpassablePlotPassages` → `Movement/ImpassablePlotPassages`
  - `iRiverCrossingDamagePercent` → `Movement/iRiverCrossingDamagePercent`
  - `bRiverAttack` → `Movement/bRiverAttack`
  - `bPillageNoMoveCost` → `Pillage/bNoMoveCost`
  - `iPillageHealPercent` → `Pillage/iHealPercent`
  - `iPillageExperience` → `Pillage/iExperience`
- 建物:
  - `iPrereqPopulation` → `CityPrereqs/iPopulation`
  - `PrereqCultureLevel` → `CityPrereqs/CultureLevel`
  - `PrereqOrTerrains` → `CityPrereqs/OrTerrains`
  - `PrereqOrFeatures` → `CityPrereqs/OrFeatures`
  - `PrereqRawVicinityBonuses` → `CityPrereqs/RawVicinityBonuses`
  - `PrereqVicinityBonuses` → `CityPrereqs/VicinityBonuses`
  - `PrereqOrImprovements` → `CityPrereqs/OrImprovements`
  - `TechCommerceChanges` → `TechChanges/Commerces`
  - `TechYieldChanges` → `TechChanges/Yields`
  - `TechHappinessChanges` → `TechChanges/Happiness`
  - `TechHealthChanges` → `TechChanges/Health`
  - `TechSpecialistChanges` → `TechChanges/Specialists`
- ユニット: 建物の `CityPrereqs` と同じ（`PrereqOrImprovements` までの 7 つ）

## 志向から昇進に移したタグ（2026-11-29〜）

志向の戦闘のタグは昇進のタグにし、志向が `FreePromotionSets` で配る（兵科・領域で絞れ、ほかの Info からも配れる）。志向の側のタグは削除した。

- `TraitInfo/iRevengeCombatPercent` → `PromotionInfo/ConditionalCombat/iRevenge`
- `TraitInfo/iDefenseCombatPercent` → `PromotionInfo/ConditionalCombat/iDefense`
- `TraitInfo/AttitudeCombatPercents` → `PromotionInfo/ConditionalCombat/AttitudeCombatPercents`（態度ごとの文明の数は全プレイヤーで数える）
- `TraitInfo/iCombatPercent` → 削除。条件付きの志向で付け外ししていた使い方は、昇進の `ConditionalCombat/iAnarchy`・`iGoldenAge` にした。常に効く戦闘力は BtS の昇進の `iCombatPercent` を配る
