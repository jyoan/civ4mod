# Actions（Python なしで書く、出来事の効果）

`Actions` を使うと、ゲーム中に何かが起きたときに志向・ユニット・昇進・建造物・技術・社会制度・宗教・企業・プロジェクト・施設の効果を起こせます。都市を建設したらユニットを得る、宣戦されたら数ターンだけ別の志向を得る、戦闘に勝ったら回復する、施設を作ったら資金を得る、といったものです。書くのは XML だけで、説明文は自動で出ます。v3 で加わった機能です。

はじめて使うときは、[first-trait.md](first-trait.md)（最初の志向を作る）と [samples.md](samples.md)（コピーして使える見本 10 個）から始めてください。この章は、書けるものすべての一覧です。

| 書く場所 | ファイル | スキーマ | 使える出来事 |
|---|---|---|---|
| `TraitInfo/Actions` | `CIV4TraitInfos.xml` | `CIV4CivilizationsSchema.xml` | [志向の出来事](#志向の出来事)（52 個） |
| `UnitInfo/Actions` | `CIV4UnitInfos.xml` | `CIV4UnitSchema.xml` | [ユニットと昇進の出来事](#ユニットと昇進の出来事)（11 個） |
| `PromotionInfo/Actions` | `CIV4PromotionInfos.xml` | `CIV4UnitSchema.xml` | 同じ 11 個 |
| `BuildingInfo/Actions` | `CIV4BuildingInfos.xml` | `CIV4BuildingsSchema.xml` | [建造物・技術・社会制度の出来事](#建造物技術社会制度の出来事)（4 個） |
| `TechInfo/Actions` | `CIV4TechInfos.xml` | `CIV4TechnologiesSchema.xml` | 同じ項（1 個） |
| `CivicInfo/Actions` | `CIV4CivicInfos.xml` | `CIV4GameInfoSchema.xml` | 同じ項（3 個） |
| `ReligionInfo/Actions` | `CIV4ReligionInfo.xml` | `CIV4GameInfoSchema.xml` | [宗教・企業・プロジェクト・施設の出来事](#宗教企業プロジェクト施設の出来事)（2 個） |
| `CorporationInfo/Actions` | `CIV4CorporationInfo.xml` | `CIV4GameInfoSchema.xml` | 同じ項（2 個） |
| `ProjectInfo/Actions` | `CIV4ProjectInfo.xml` | `CIV4GameInfoSchema.xml` | 同じ項（1 個） |
| `ImprovementInfo/Actions` | `CIV4ImprovementInfos.xml` | `CIV4TerrainSchema.xml` | 同じ項（3 個） |

Action で足りないときは、Python のフック（志向は [trait-hooks.md](trait-hooks.md)、ユニットと昇進は下の表）を使うか、効果だけを Python で書きます（下の `Python`）。ゲーム中ずっと効く数値（産出・戦闘力・維持費など）は Action ではなく、ほかの章のタグです。

## TraitInfo/Actions、UnitInfo/Actions、PromotionInfo/Actions

```xml
<Actions>
	<Action>
		<When>OnBuildingBuilt</When>
		<If>
			<BuildingClasses>
				<BuildingClassType>BUILDINGCLASS_GRANARY</BuildingClassType>
				<BuildingClassType>BUILDINGCLASS_AQUEDUCT</BuildingClassType>
			</BuildingClasses>
		</If>
		<Do>
			<iPopulation>1</iPopulation>
		</Do>
	</Action>
</Actions>
```

説明文には「穀物庫・水道橋を建てたとき: 人口+1」と出ます。

- 値: `<Action>` の一覧。いくつでも書けます。1 つの Action は `When`（出来事。1 つ）、`If`（条件。省略できます）、`Do`（効果）からなります。
- `If` に書いた条件は**すべて**成り立つ必要があります。一覧（`BuildingClasses` など）は、その中のどれか 1 つが出来事のものなら成り立ちます。
- `Do` に書いた効果は**すべて**起きます。`If` と `Do` の中のタグの順番は自由です。
- 「A または B のとき」は Action を 2 つ書きます。
- 同じ出来事の Action は XML の順に動き、そのあとに同じ出来事の Python フックが動きます。
- AI も同じ効果を得ますが、それを狙って行動することはありません。建物や昇進を AI が選ぶときの価値は、`iAIValue` で書けます（下の「AI の価値」）。
- 動いている最中の Action は、もう一度始まりません。たとえば、`OnCultureExpansion` で文化を得る Action が終わらなくなることはありません。

## When: 出来事

`When` は、Python フックの名前から `Py` を取ったものです。`OnCityFounded` は `PyOnCityFounded` の出来事です。

### 志向の出来事

それぞれがいつ起きるかは[フックの一覧](trait-hooks.md#フックの一覧)にあります。52 個すべてを使えます。

| 分野 | 出来事 |
|---|---|
| 時間とプレイヤー | `OnGameStart`、`OnTurnStart`（v3）、`OnBeginTurn`、`OnEndTurn`、`OnGained`、`OnLost` |
| 都市と建物 | `OnCityFounded`、`OnCityAcquired`、`OnCityLost`、`OnCityRazed`、`OnCityLiberated`、`OnOtherCityFounded`、`OnCityGrowth`、`OnCultureExpansion`、`OnCityHurry`、`OnBuildingBuilt`、`OnProjectBuilt`、`OnOtherWonderBuilt`、`OnImprovementChanged`、`OnTimeZones`（v3） |
| ユニットと戦闘 | `OnUnitBuilt`、`OnUnitPromoted`、`OnGreatPersonBorn`、`OnCombatWon`、`OnCombatLost`、`OnUnitKilled`、`OnUnitLost`、`OnPillage`、`OnPillaged`、`OnGoodyReceived`、`OnCircumnavigated`、`OnFarthestVoyage`（v3） |
| 宗教と企業 | `OnReligionFounded`、`OnLastReligionClaimed`、`OnOtherReligionFounded`、`OnReligionSpread`、`OnStateReligionChanged`、`OnCorporationFounded`、`OnCorporationSpread` |
| 技術・時代・社会制度 | `OnTechAcquired`、`OnEraChanged`、`OnCivicChanged`、`OnAnarchyStart`、`OnAnarchyEnd`、`OnGoldenAgeStart`、`OnGoldenAgeEnd` |
| 外交と戦争 | `OnFirstContact`、`OnWarDeclared`、`OnPeaceMade`、`OnVassalGained`、`OnVassalLost`、`OnBecameVassal`、`OnFreedFromMaster`、`OnPlayerEliminated` |

### ユニットと昇進の出来事

`UnitInfo` に書くとその種類のユニットに、`PromotionInfo` に書くとその昇進を持つユニットに起きた出来事です。右の列は、同じ出来事の Python フック（`PyOnCreated` など。`UnitInfo` と `PromotionInfo` に直接書くタグ）で、`pUnit`・`pPlayer`（持ち主）・`ePromotion`（昇進だけ）のほかに使える名前です。

| 出来事 | いつ起きるか | 名前 |
|---|---|---|
| `OnCreated` | ユニットが生まれた（生産、Python、偉人など）。昇進では、そのときに持っていたもの。 | |
| `OnDeath` | ユニットが死んだ（倒された、解散した、使い切ったなど）。まだタイルにいます。滅びた文明のユニットでは起きません。 | `iKiller`（倒したプレイヤー。なければ -1） |
| `OnCombatWin` | 通常の戦闘に勝った（空爆・砲撃・迎撃は含みません）。 | `pOpponent`、`bAttacker`（攻撃した側なら 1） |
| `OnCombatLoss` | 通常の戦闘に負けた（消える直前）。 | `pOpponent`、`bAttacker` |
| `OnWithdraw` | 攻撃したあと、どちらも生き残った（撤退）。 | `pOpponent` |
| `OnBeginTurn` | 持ち主のターンごとに 1 回。回復したあと。 | |
| `OnMove` | 陸か海を 1 タイル進んだ。**1 歩ごとに**起きます。航空ユニット、船の積み荷、瞬間移動では起きません。 | `pPlot`、`pOldPlot` |
| `OnImprovementBuilt` | 施設か道を作り終えた。森の伐採だけのときは起きません。 | `pPlot`、`eImprovement`、`eRoute`（作らなかったほうは -1） |
| `OnPillage` | 施設か道を略奪した。 | `pPlot`、`eImprovement`、`eRoute`、`iPlotOwner`（なければ -1） |
| `OnCityCaptured` | 敵の都市に入って占領した（その場で壊したときは起きません）。 | `pCity`、`iOldOwner` |
| `OnPromoted` | 生まれたあとに昇進を得た。`PromotionInfo` では、その昇進を得たときだけです。 | `ePromotion` |
| `OnSpreadReligion` | 宣教師などが、いる都市に宗教を広めた（失敗したときは起きません）。都市にはもうその宗教があります。そのあと、ユニットは使い切られます。広まった都市の持ち主に起きる、宗教の `OnSpread` とは別です（持ち主が別の文明でも、広めた側に起きます）。 | `pCity`、`eReligion` |
| `OnSpreadCorporation` | 経営者などが、いる都市に企業を広めた（失敗したときは起きません）。ほかは `OnSpreadReligion` と同じです。 | `pCity`、`eCorporation` |

- ユニットの種類の Action とフックが先、昇進のものが後です。途中でユニットが死ぬことになったら、残りは動きません。
- 戦闘では、戦闘中に持っていた昇進で判定します。戦闘で外れる昇進の Action も動きます。
- アップグレード・贈与・呪文の `ConvertUnit` では、`OnCreated`・`OnDeath`・`OnPromoted` は起きません（同じユニットが続くとみなします）。ワールドビルダーでも起きません。`StackPromotions` で付いたり外れたりする昇進では、`OnPromoted` は起きません。
- ユニットの持ち主は蛮族のこともあります。蛮族には資金や都市の効果は起きず、ユニットとタイルへの効果と、その場に出る新しいユニットだけが起きます。
- `OnCombatWin`・`OnCombatLoss` と、志向の `OnCombatWon`・`OnCombatLost` は、どちらの綴りで書いてもかまいません。

### 建造物・技術・社会制度の出来事

`BuildingInfo`・`TechInfo`・`CivicInfo` に書きます。出来事は、その建造物・技術・社会制度自身についてだけ起きます。そのため、どの建造物・技術・社会制度かを指す条件（`BuildingClasses`・`Techs`・`Civics`）は使えません（「この出来事には使えない」と出ます）。`BuildingInfo` の Action では、`If` の `PrereqBuildingClass` も使えません（建造物のスキーマが、建造物の前提条件に同じ名前を使っているためです）。

右の列は同じ出来事の Python フック（`PyOnBuilt` など。それぞれの Info に直接書くタグ）で、`pPlayer` と、その Info 自身（`eBuilding`・`eTech`・`eCivic`）のほかに使える名前です。

| Info | 出来事 | いつ起きるか | 名前 |
|---|---|---|---|
| 建造物 | `OnBuilt` | 都市が生産で完成した。無料の建物・イベント・Python で建った場合は起きません。 | `pCity` |
| 建造物 | `OnBeginTurn` | 持ち主のターンごとに、その建造物がある（陳腐化していない）都市ごとに 1 回。成長と生産の前。 | `pCity` |
| 建造物 | `OnCityAcquired` | その建造物がある都市を手に入れた（占領・交換・文化の寝返り）。残った建造物だけです。 | `pCity`、`iOldOwner`、`bConquest`、`bTrade` |
| 建造物 | `OnCityLost` | その建造物があった都市を失った（その場で壊された都市も）。壊される前に起きます。 | `pCity`（新しい持ち主の都市）、`iNewOwner`、`bConquest`、`bTrade` |
| 技術 | `OnDiscovered` | チームが技術を得た（研究・交換・小屋・Python など）。チームの各プレイヤーに 1 回ずつ、技術の効果のあと。 | `bFirst`（最初に得たチームなら 1） |
| 社会制度 | `OnAdopt` | 採用した。 | |
| 社会制度 | `OnRevoke` | やめた（同じ変更で採用するものより先）。 | |
| 社会制度 | `OnBeginTurn` | 採用している間、持ち主のターンごとに 1 回。 | |

- ゲーム開始時の技術と社会制度、ワールドビルダーでは起きません。
- 回数（`iEveryTimes`・`iMaxTimes`・`bOncePerTurn`）は、建造物の `OnBuilt` と `OnBeginTurn` では**都市ごと**に数えます（都市が持ち主を変えると、新しい都市として数え直します）。`OnCityAcquired`・`OnCityLost`、技術、社会制度はプレイヤーごとです。
- 都市の条件（`CityCondition`）は、出来事の都市に対して調べます（技術と社会制度は首都）。新しいユニットは、出来事の都市に出ます（技術と社会制度は首都）。
- 効果は AI も受けます。AI が選ぶときの価値は `iAIValue` で書けます（下の「AI の価値」）。

### 宗教・企業・プロジェクト・施設の出来事

`ReligionInfo`・`CorporationInfo`・`ProjectInfo`・`ImprovementInfo` に書きます。建造物などと同じく、その `Info` 自身についての出来事だけで、どの宗教・企業・プロジェクト・施設かを指す条件（`Religions`・`Corporations`・`Projects`・`Improvements`）は使えません。4 つのファイルは、どれも Mod に入っています。

右の列は同じ出来事の Python フック（`PyOnFounded`・`PyOnSpread`・`PyOnBuilt`・`PyOnPillage`・`PyOnPillaged`。それぞれの Info に直接書くタグ）で、`pPlayer` と、その Info 自身（`eReligion`・`eCorporation`・`eProject`・`eImprovement`）のほかに使える名前です。

| Info | 出来事 | いつ起きるか | 名前 |
|---|---|---|---|
| 宗教 | `OnFounded` | その宗教を創始した。創始したプレイヤーが主役で、都市は聖都。自由ユニットのあと。 | `pCity` |
| 宗教 | `OnSpread` | その宗教が都市に広まった（広まったと知らされるときだけ。都市が持ち主を変えても持ち続ける宗教は含みません）。創始のときの聖都にも起きます。主役は都市の持ち主。 | `pCity` |
| 企業 | `OnFounded` | その企業を設立した。主役は設立したプレイヤーで、都市は本社。 | `pCity` |
| 企業 | `OnSpread` | その企業が都市に広まった。主役は都市の持ち主。 | `pCity` |
| プロジェクト | `OnBuilt` | 都市がプロジェクトを完成させた。 | `pCity` |
| 施設 | `OnBuilt` | ユニット（労働者など）が施設を作り終えた（道だけの作業は含みません）。主役は作ったユニットの持ち主。 | `pUnit`、`pPlot` |
| 施設 | `OnPillage` | ユニットがその施設を略奪した。主役は略奪したプレイヤー。 | `pUnit`、`pPlot`、`iPlotOwner` |
| 施設 | `OnPillaged` | 他のプレイヤーのユニットが、自分の領土のその施設を略奪した。主役はタイルの持ち主。 | `pPlot`、`iPillager` |

- 施設の `OnBuilt`・`OnPillage` では、ユニットの条件（`UnitCondition`）と、ユニットへの効果（`iExperience`・`iHeal` など）が使えます。`OnPillaged` にはユニットがありません（持ち主ではない別のプレイヤーのユニットです）。
- 施設の `OnBuilt` は、ユニット自身の `OnImprovementBuilt` のあとに起きます。`OnPillage` は、ユニットの `OnPillage` のまえです。
- ゲーム開始前とワールドビルダーでは起きません。回数は全部プレイヤーごとに数えます。
- 都市の条件（`CityCondition`）と新しいユニットの出る場所は、出来事の都市（施設は首都）です。
- 志向の `OnReligionFounded`・`OnReligionSpread`・`OnCorporationFounded`・`OnCorporationSpread`・`OnProjectBuilt` と同じ所で起き、志向のほうが先です。
- 効果は AI も受けます。AI が選ぶときの価値は `iAIValue` で書けます（下の「AI の価値」）。

## If: 条件

### 出来事の中身

その中身を持つ出来事でだけ使えます。ほかの出来事に書くとエラーの表示が出て、その Action は動きません。

| タグ | 意味 | 使える出来事 |
|---|---|---|
| `BuildingClasses` | 建物がこの種類のどれか（固有の建物は、その種類として数えます）。 | `OnBuildingBuilt`、`OnOtherWonderBuilt` |
| `UnitClasses` | ユニットがこの種類のどれか。戦闘の出来事では自分のユニット、`OnUnitKilled` では倒したユニットです。 | `OnUnitBuilt`、`OnUnitPromoted`、`OnUnitKilled`、`OnUnitLost`、`OnCombatWon`、`OnCombatLost`、`OnPillage`、`OnGreatPersonBorn`、ユニットと昇進の出来事すべて |
| `Techs` | 技術。 | `OnTechAcquired` |
| `Religions` | 宗教。 | `OnReligionFounded`、`OnLastReligionClaimed`、`OnOtherReligionFounded`、`OnReligionSpread`、`OnStateReligionChanged`（新しい国教） |
| `Corporations` | 企業。 | `OnCorporationFounded`、`OnCorporationSpread` |
| `Projects` | プロジェクト。 | `OnProjectBuilt` |
| `Civics` | 採用した社会制度。 | `OnCivicChanged` |
| `Improvements` | 施設。 | `OnImprovementChanged`（新しい施設）、`OnPillage`、`OnPillaged`、`OnImprovementBuilt` |
| `Routes` | 道（`ROUTE_ROAD` など）。 | `OnPillage`、`OnPillaged`、`OnImprovementBuilt` |
| `Promotions` | 得た昇進。 | `OnUnitPromoted`、`OnPromoted` |
| `bConquest` | 征服による。 | `OnCityAcquired`、`OnCityLost`、`OnCityLiberated` |
| `bTrade` | 取引による。 | `OnCityAcquired`、`OnCityLost` |
| `bFirst` | 世界で最初。 | `OnTechAcquired`、`OnCircumnavigated` |
| `bAggressor` | 自分の側が宣戦した。 | `OnWarDeclared` |
| `bDefensivePact` | 防衛協定による参戦（と、それに続く宣戦）。自分の側と相手の側のどちらでも。 | `OnWarDeclared` |
| `bAttacker` | 自分のユニットが攻撃した側。 | `OnCombatWon`、`OnCombatLost`、`OnCombatWin`、`OnCombatLoss` |
| `bCapitulated` | 降伏による（平和な合意ではない）。 | `OnVassalGained`、`OnBecameVassal` |
| `bBarbarian` | 相手が蛮族。 | 相手のプレイヤーがいる出来事すべて |
| `iVoyagePercent`（v3） | 自分の船が初めて、首都から地図の最大距離のこの %（1〜100）離れた所に届いた。書かなければ、記録が伸びるたびに起きます。 | `OnFarthestVoyage` |
| `iTimeZones`（v3） | 自分の都市がある時間帯（[TimeZones](trait-cities.md#traitinfotimezonesv3)）が、初めてこの数になった。書かなければ、過去最多になるたびに起きます。 | `OnTimeZones` |

はい・いいえの 7 つのタグには 3 つの状態があります。`1` = そうでなければならない、`0` = そうであっては**ならない**、タグなし = どちらでもよい、です。たとえば `<bBarbarian>0</bBarbarian>` は「相手が蛮族以外」です。

### プレイヤー

[ConditionalFreeTraits](trait-hooks.md#traitinfoconditionalfreetraits) の条件は、すべて `If` の中に直接書けます: `bAtWar`、`bAtPeace`、`bDefensiveWar`、`bOutmatched`、`bInvaded`、`StateReligion`、`bNoStateReligion`、`EraMin`、`EraMax`、`PrereqCivic`、`bFavoriteCivic`、`iMinUnitsKilled`、`iMinCitiesConquered`、`PrereqTech`、`bGoldenAge`、`bNoGoldenAge`、`bAnarchy`、`bNoAnarchy`、`iMinCities`、`iMaxCities`、`PrereqBonus`、`PrereqBuildingClass`、`bVassal`、`bHasVassal`、`iMinScoreRank`、`PrereqAndTraits`（v4）、`PyCondition`、`PyConditionText`。`PyCondition` では、その出来事のフックと同じ名前（`pPlayer`・`pCity`・`pUnit` など）を使えます。ほかの条件がすべて成り立ったときに、最後に調べます。

### 都市

`CityCondition`: 出来事の都市が、書いた条件をすべて満たす必要があります。都市のない出来事では首都を見ます。条件は [CityEffects](trait-cities.md#traitinfocityeffects) と同じです（`bCapital`、`bCoastal`、`bConquered`、`iMinPopulation` など）。

### ユニット

`UnitCondition` は出来事の自分のユニット、`OpponentCondition` は出来事の相手のユニットが満たす条件です。中に書いたタグをすべて満たす必要があり、一覧はその中のどれか 1 つを満たせば成り立ちます。

| タグ | 意味 |
|---|---|
| `UnitClasses` | この種類のどれか（`UnitClassType` の一覧）。 |
| `UnitCombats` | この兵科のどれか（`UnitCombatType`。`UNITCOMBAT_MELEE` など）。 |
| `Domains` | この領域のどれか（`DomainType`。`DOMAIN_LAND`、`DOMAIN_SEA`、`DOMAIN_AIR`）。 |
| `Promotions` | この昇進のどれかを持っている（`PromotionType`）。 |
| `iMinLevel` | レベルがこれ以上。 |
| `bWounded` | `1` = 負傷している、`0` = 負傷していない。 |

| 条件 | 志向の出来事 | ユニットと昇進の出来事 |
|---|---|---|
| `UnitCondition` | `OnUnitBuilt`、`OnUnitPromoted`、`OnGreatPersonBorn`、`OnUnitLost`、`OnCombatWon`、`OnCombatLost`、`OnPillage` | すべて |
| `OpponentCondition` | `OnCombatWon`、`OnCombatLost`、`OnUnitKilled` | `OnCombatWin`、`OnCombatLoss`、`OnWithdraw` |

`If` のすぐ下に書く `Promotions` は「得た昇進」、`UnitCondition` の中の `Promotions` は「持っている昇進」です。`Improvements` も同じで、`If` のすぐ下なら「作った・略奪した施設」、`PlotCondition` の中なら「タイルにある施設」です。

### タイル

`PlotCondition` は、出来事のタイルが満たす条件です。ユニットのいる出来事（上の表）と、`OnImprovementChanged`、`OnPillaged`、`OnGoodyReceived` で使えます。`OnMove` では進んだ先のタイルです。

| タグ | 意味 |
|---|---|
| `Terrains` | 地形（`TerrainType`。`TERRAIN_DESERT` など）。丘かどうかは `bHills` で調べます。 |
| `Features` | 地形の特徴（`FeatureType`。`FEATURE_FOREST` など）。 |
| `Improvements` | 今ある施設（`ImprovementType`）。 |
| `Routes` | 今ある道（`RouteType`）。 |
| `Bonuses`（v4） | 資源（`BonusType`）。まだ見えない資源は当てはまりません。 |
| `iMinPlots`（v4） | 出来事のタイルのほかも数えて、条件を満たすタイルが自分の領土に N か所以上。`iEveryTimes` と違い、同じタイルで建て直しても増えません。 |
| `bHills` | 丘。 |
| `bRiver` | 川沿い。 |
| `bCoastal` | 海沿いの陸。 |
| `bInCity` | 都市の中。 |
| `bOwnTerritory` | 自分の領土（チームの領土を含む）。 |
| `bRivalTerritory` | ほかの文明の領土（持ち主のないタイルは含みません）。 |

6 つの `b〜` は、上と同じ 3 つの状態です（`1`、`0`、タグなし）。

### 回数

| タグ | 意味 |
|---|---|
| `iChance` | この % の確率で起きます。 |
| `iEveryTurns` | ターンの番号が N で割り切れるターンだけ（主に `OnBeginTurn` と `OnEndTurn` 用）。 |
| `iEveryTimes` | N 回に 1 回。ほかの条件が成り立った N 回目、2N 回目、3N 回目…だけ起きます。 |
| `iMaxTimes` | 1 ゲームに N 回まで。 |
| `bOncePerTurn` | 1 ターンに 1 回まで。`OnMove` では、付けないと 1 歩ごとに起きます。 |

回数はセーブされます。志向の Action はプレイヤーごとに数え、志向を失ってもう一度得ても続きから数えます。ユニットと昇進の Action は**ユニット 1 体ごと**に数え、アップグレードしても続きます。建造物・技術・社会制度の数え方は[その項](#建造物技術社会制度の出来事)を見てください。

## Do: 効果

### だれが得るか

| `Target` | 得るもの |
|---|---|
| （タグなし） | 本人。都市の効果は出来事の都市に起きます。出来事に都市がないか、その都市がほかの文明のものなら首都に起きます。 |
| `CAPITAL` | 本人。都市の効果は首都に起きます。 |
| `ALL_CITIES` | 本人。都市の効果はすべての都市に起きます。`Do` の中に `<CityCondition>` を書くと、条件を満たす都市だけです。 |
| `OPPONENT` | 出来事の相手（都市を失った文明、戦争の相手など）。都市の効果は、出来事の都市が相手のものならその都市、そうでなければ相手の首都に起きます。相手がチームなら、そのチームの代表のプレイヤーです。ユニットの効果は相手のユニットに起きます。蛮族と滅んだ文明に起きるのは、ユニットとタイルの効果だけです。 |

### プレイヤーの効果

| タグ | 効果 |
|---|---|
| `iGold` | 資金。 |
| `iResearch` | 今研究している技術のビーカー。 |
| `iGoldenAgePercent` | 通常の長さのこの % の黄金時代（100 = 通常）。黄金時代のあいだなら、その分だけ延びます。 |
| `iGreatGeneralPoints` | 大将軍の経験ポイント。 |
| `iCombatLevel`（v4） | 文明の戦闘レベル。志向の [CombatLevel](trait-military.md) があるときに、全ユニットの戦闘力が変わります。負なら下がり、合計が 0 より下にはなりません。 |
| `FreeTraits` | この志向を得ます（`TraitType` の一覧）。永続です。`iTraitTurns` を付けると期間つきになります。 |
| `iTraitTurns` | `FreeTraits` の志向を持つターン数。すでに期間つきで持っている志向は、長い方になります。 |
| `LeaderType`（v3） | 指導者がこの指導者（`LEADER_...`）に替わります。下を参照してください。 |

`LeaderType` について:

- 前の指導者だけが持つ志向を失い、新しい指導者だけが持つ志向を得ます。両方が持つ志向、文明の志向、ゲーム中に得た志向はそのままです。
- 名前・顔・AI の性格・好きな社会制度が、新しい指導者のものになります。プレイヤーが自分で入力した名前は残ります。文明の色と都市の名前は変わりません。
- その文明を知っている全員にメッセージが出ます。Action の標準のメッセージがいらなければ `<Message>NONE</Message>` を書きます。
- 替わる先の指導者は、文明の `Leaders` に書く必要はありません。書かなければ、ゲームの始まりには選べません。[StartLeader](building-civ.md#leaderheadinfostartleaderv3) も書いてください。

例: 完成すると指導者が替わるプロジェクト（`ProjectInfo` の中）。

```xml
<Actions>
	<Action>
		<When>OnBuilt</When>
		<Do>
			<LeaderType>LEADER_MY_SECOND_KING</LeaderType>
			<Message>NONE</Message>
		</Do>
	</Action>
</Actions>
```

### 都市の効果

| タグ | 効果 |
|---|---|
| `iPopulation` | 人口。減っても 1 は残ります。 |
| `iProduction` | 生産中のもののハンマー。 |
| `iFood` | 蓄えた食料。 |
| `iCulture` | 文化。 |
| `iGreatPeoplePoints` | 偉人ポイント。`GreatPersonClassType`（`UNITCLASS_PROPHET` など）を付けると、その偉人の確率が上がります。 |
| `iHappyTurns` | このターン数だけ幸福が増えます（量は、本体のイベントと同じ `GlobalDefines.xml` の `TEMP_HAPPY`）。 |
| `iAngerTurns` | このターン数だけ、緊急生産のあとと同じ不満が出ます。 |
| `BuildingClasses` | この建物が無料で建ちます。その文明に固有の建物があれば、それになります。そこに建てられない建物（海沿いでない都市の灯台など）は飛ばします。 |

### 新しいユニット

| タグ | 効果 |
|---|---|
| `UnitClasses` | この種類のユニットを 1 体ずつ得ます。その文明に固有のユニットがあれば、それになります。船は海沿いの都市か、海のタイルにだけ出ます。 |
| `iNumUnits` | `UnitClasses` のそれぞれの数。 |
| `iMissionaries` | 出来事の宗教の宣教師の数。出来事に宗教がなければ国教の宣教師です。 |
| `iExecutives` | 出来事の企業の重役の数（`OnCorporationFounded` と `OnCorporationSpread` だけ）。 |

出る場所は次の順に決まります。`Target` を書いたときは、その都市です。

1. 出来事に都市があれば、その都市（`OnUnitBuilt`、`OnCityCaptured` など）。
2. 都市がなく、自分のユニットがいる出来事なら、そのユニットのタイル（`OnCombatWin`、`OnDeath`、志向の `OnCombatWon` など）。
3. どちらもなければ首都。都市のないプレイヤーは、開始地点のタイルです。

### 出来事のユニットへの効果

ユニットのいる出来事でだけ使えます。死んでしまうユニットには使えません（`OnDeath`、`OnUnitLost`、負けた自分のユニット、倒した相手）。相手のユニットに起こすには `Target` に `OPPONENT` を書きます。使えるのは、`OnWithdraw`、`OnCombatLoss`、志向の `OnCombatLost` です。

| タグ | 効果 |
|---|---|
| `iExperience` | 経験値。書いた数がそのまま入り、大将軍のポイントにはなりません。 |
| `iHeal` | 最大の体力のこの % だけ回復します。負ならダメージで、体力は 1 残ります。 |
| `iMoves` | このターンの残りの移動力。元の移動力より多くはなりません。負なら減ります。 |
| `GainPromotions` | この昇進を得ます（`PromotionType` の一覧）。兵科や前提の昇進は調べません。 |
| `LosePromotions` | この昇進を失います。`GainPromotions` より先です。 |
| `bFinishMoves` | そのターンの行動が終わります。`OnMove` に書いたものは、移動経路の表示にも反映されます（下の「移動の経路」）。 |
| `bKillUnit` | ユニットを使い切ります。消えるのは、出来事の処理が終わったあとです。 |

### 移動の経路

`OnMove` の `bFinishMoves` は、右クリックで出る移動の経路にも反映されます。たとえば「丘に入ったら行動終了」の Action があると、丘のタイルで止まる経路になり、丘の先は次のターンの分として表示されます。ユニットの種類の Action も、持っている昇進の Action も同じです。

- 反映されるのは、動くかどうかが事前にわかる Action だけです。`iChance`・`iEveryTimes`・`iMaxTimes`・`bOncePerTurn`・`iEveryTurns`・`PyCondition` のどれかを書いた Action は、経路には入りません（実際には、止まったり止まらなかったりします）。
- 条件は、経路を調べた時点のユニット（負傷・昇進・持ち主の状態）で判定します。
- `iMoves` で移動力を増やす・減らす Action（森で +1 など）は、経路に入りません。経路の予定より、先まで行けたり、手前で止まったりすることがあります。
- 航空ユニットは `OnMove` が起きないので、対象外です。

### タイルへの効果

タイルのある出来事でだけ使えます（`PlotCondition` と同じ）。先に取り除き、そのあとに置きます。都市のタイルでは何も起きません。

| タグ | 効果 |
|---|---|
| `bRemoveImprovement`、`bRemoveRoute`、`bRemoveFeature` | 施設・道・地形の特徴（森など）を取り除きます。 |
| `FeatureType` | 地形の特徴を置きます。その地形に置けて、施設がないときだけです。 |
| `RouteType` | 道を敷きます。今の道のほうがよいか同じなら、そのままです。水上と通れないタイルには敷きません。 |
| `ImprovementType` | 施設を置きます。普通に建てられるタイルのときだけです。今ある施設は置き換わります。 |

### そのほか

| タグ | 効果 |
|---|---|
| `SpeedScale` | 数値をゲーム速度で変えます。値は、`CIV4GameSpeedInfo.xml` の % の名前から `i` と `Percent` を取ったものです: `Train`、`Construct`、`Create`、`Research`、`Growth`、`Build`、`Improvement`、`GreatPeople`、`Anarchy`、`GoldenAge`、`Hurry`、`UnitTrade`、`UnitGreatWork`。`iPopulation`、ユニットの数、`iExperience`、`iHeal`、`iMoves`、`iGoldenAgePercent`（黄金時代の長さはもともとゲーム速度で変わります）は変わりません。省略すると、書いた数のままです。 |
| `Python` | Python の式。その出来事のフックと同じ名前を使えます。効果だけに Python が要るときに使います。条件は `If` に書いたままにできます。 |
| `PythonText` | `Python` が何をするかのテキストキー。説明文とメッセージに出ます。 |
| `Message` | メッセージのテキストキー。`%s1` は志向の名前（ユニットの Action ではユニット、昇進の Action では昇進の名前）、`%s2` は効果、`%s3` は都市です。`NONE` ならメッセージを出しません。タグがなければ標準のメッセージが出ます。ただし、`OnTurnStart`・`OnBeginTurn`・`OnEndTurn`・`OnMove` の Action で、毎回動くもの（確率も回数の条件もないもの）では、標準のメッセージは出ません。 |

- どの数値も負にできます（ユニットの数と `iGoldenAgePercent` は正だけ）。減る量は、今ある量までです。
- `<Action>` の最初（`When` の前）に `<Description>`（テキストキー。v4）を書くと、その Action の名前になります。説明文の行の頭と、メッセージの志向の名前の代わりに出ます。
- 志向の `Actions` では、その志向を持つプレイヤーが説明文を読むと、`iEveryTimes`・`iMinPlots`・`PrereqAndTraits` の進み具合（「現在1/3」）が出ます。`iMaxTimes` に達した Action には「達成済み」と出ます（v4）。
- `TraitInfo` の `bActionProgressScreen` を 1 にすると（`Actions` の前に書く。v4）、持ち主の画面の右上に「志向の短い名前 4/12」のボタンが出て、目標の一覧の画面が開けます。名前（`Description`）のある Action が目標になり、同じ名前の Action は 1 つにまとまります（どれか 1 つで達成）。`PrereqAndTraits` のある目標は仕上げとして扱い、数に入れません。`iMaxTimes` のない Action は達成になりません。
- `<Action>` の中（`Do` の隣）に `<bHidden>1</bHidden>` を書くと、説明文に出ません。
- ユニットの `Actions` と、そのユニットが持っている昇進の `Actions` は、ゲーム中にユニットを指したときの説明にも出ます。もう終わっている `OnCreated` と、昇進の `OnPromoted` は出ません（ペディアには出ます）。

## AI の価値（iAIValue）

AI は、`Actions` の効果を計算に入れずに建物や昇進を選びます。`<Action>` の最後（`Do`・`bHidden` の後）に `iAIValue`（整数）を書くと、AI がその Info を選ぶときの評価値に足します。負なら減ります。

```xml
<Action>
	<When>OnBeginTurn</When>
	<If>
		<StateReligion>RELIGION_BUDDHISM</StateReligion>
	</If>
	<Do>
		<iCulture>5</iCulture>
	</Do>
	<iAIValue>40</iAIValue>
</Action>
```

建物に書くと、国教が仏教の AI だけが、この建物の価値を 40 高く見積もります。

- 数の大きさは、その Info の `iAIWeight` と同じです（社会制度は都市の数が掛かります）。目安は [misc.md](misc.md) の「AI の重み」にあります。条件が要らないなら、`iAIWeight` に書いても同じです。
- `If` の条件のうち、出来事の前にわかるものだけを、AI が選ぶ時点で調べます。満たしていない Action の価値は足しません。
  - プレイヤーの条件（戦争中、国教、時代、社会制度、技術、都市の数など）。
  - `CityCondition`: 建物・プロジェクト・企業では、その都市。都市のない出来事では首都。
  - `UnitCondition`: 昇進で、そのユニット。`iMinLevel` と `bWounded` は調べません。
  - `PlotCondition`: 施設では、作るタイル。建物では、都市のタイル。`Improvements` は調べません。
  - `iMaxTimes`: もう使い切った Action の価値は足しません。
- `iChance`・`PyCondition`・`OpponentCondition`・`bConquest` などは調べません。確率 20% の効果なら、その分だけ小さい数を書いてください。
- 社会制度の `OnAdopt` のように 1 回だけの効果は、採用中も価値に数えます（数えないと、AI が社会制度の切り替えを繰り返します）。1 ゲームに 1 回だけの効果なら `iMaxTimes` を付けてください。
- 志向の `Actions` では働きません。AI は志向を選ばないからです。
- 説明文には出ません。

## 例

首都を建設したら斥候 2 体:

```xml
<Action>
	<When>OnCityFounded</When>
	<If>
		<CityCondition>
			<bCapital>1</bCapital>
		</CityCondition>
	</If>
	<Do>
		<UnitClasses>
			<UnitClassType>UNITCLASS_SCOUT</UnitClassType>
		</UnitClasses>
		<iNumUnits>2</iNumUnits>
	</Do>
</Action>
```

蛮族以外の都市を征服したら半分の長さの黄金時代。1 ゲームに 3 回まで:

```xml
<Action>
	<When>OnCityAcquired</When>
	<If>
		<bConquest>1</bConquest>
		<bBarbarian>0</bBarbarian>
		<iMaxTimes>3</iMaxTimes>
	</If>
	<Do>
		<iGoldenAgePercent>50</iGoldenAgePercent>
	</Do>
</Action>
```

宣戦されたら 5 ターン（通常の速度で）だけ別の志向を得る:

```xml
<Action>
	<When>OnWarDeclared</When>
	<If>
		<bAggressor>0</bAggressor>
	</If>
	<Do>
		<SpeedScale>GoldenAge</SpeedScale>
		<FreeTraits>
			<TraitType>TRAIT_PROTECTIVE</TraitType>
		</FreeTraits>
		<iTraitTurns>5</iTraitTurns>
	</Do>
</Action>
```

`UnitInfo`: 攻撃で勝ったら最大の体力の 30% 回復し、もう 1 歩動ける:

```xml
<Action>
	<When>OnCombatWin</When>
	<If>
		<bAttacker>1</bAttacker>
	</If>
	<Do>
		<iHeal>30</iHeal>
		<iMoves>1</iMoves>
	</Do>
</Action>
```

`PromotionInfo`: 森か密林に入ると、1 ターンに 1 回だけ移動力が 1 戻る:

```xml
<Action>
	<When>OnMove</When>
	<If>
		<PlotCondition>
			<Features>
				<FeatureType>FEATURE_FOREST</FeatureType>
				<FeatureType>FEATURE_JUNGLE</FeatureType>
			</Features>
		</PlotCondition>
		<bOncePerTurn>1</bOncePerTurn>
	</If>
	<Do>
		<iMoves>1</iMoves>
	</Do>
</Action>
```

`UnitInfo`: 小屋を建てると使い切る労働者:

```xml
<Action>
	<When>OnImprovementBuilt</When>
	<If>
		<Improvements>
			<ImprovementType>IMPROVEMENT_COTTAGE</ImprovementType>
		</Improvements>
	</If>
	<Do>
		<bKillUnit>1</bKillUnit>
	</Do>
</Action>
```

条件は XML、効果だけ Python:

```xml
<Action>
	<When>OnCityAcquired</When>
	<If>
		<bConquest>1</bConquest>
	</If>
	<Do>
		<Python>createConscripts(pPlayer, pCity, 1 + countCityReligions(pCity))</Python>
		<PythonText>TXT_KEY_MY_CONSCRIPTS</PythonText>
	</Do>
</Action>
```

## Action を間違えたとき

- ゲームが XML を読むときに、メッセージボックスと `xml.log` に間違いが出ます。たとえば `Actions of TRAIT_X, OnCityFounded: If/UnitClasses does not fit this event`（この出来事には使えない条件）です。その Action だけが動かず、ほかは動きます。
- ソースのリポジトリの `tools\check_hooks.py` は、ゲームを起動せずに同じ間違いを見つけます。存在しない `When` には、いちばん近い名前も出します。
- `Python` と `PyCondition` の間違いは、フックの間違いと同じように出ます（[式を間違えたとき](trait-hooks.md#式を間違えたとき)）。場所は `TRAIT_X, Actions/OnCityFounded` のように出ます。

## Python から

10 種類の Info（`CvTraitInfo`・`CvUnitInfo`・`CvPromotionInfo`・`CvBuildingInfo`・`CvTechInfo`・`CvCivicInfo`・`CvReligionInfo`・`CvCorporationInfo`・`CvProjectInfo`・`CvImprovementInfo`）の `getNumActions()`、`getActionWhen(i)`（間違いのある Action では空）、`getActionPython(i)`、`getActionPyCondition(i)`。フックの式は、同じ Info の `getPythonHookByTag('PyOnMove')` で読めます（旧 `getPyOnBuilt()` などは、これに替わって無くなりました）。

## DLL に足すには

すべて `CvActions.cpp` にあり、何を足すかは先頭のコメントにあります。出来事の中身の条件は `g_aActionLists` か `g_aActionFlags` に 1 行足します。数値の効果は `ACTION_EFFECT_LIST` に 1 行と、`doPlayerEffects`・`doCityEffects`・`doUnitEffects` のどれかに `case` を足します。はい・いいえの効果は `ACTION_SWITCH_LIST` です。ユニットと昇進の出来事は、`CvUnitEvents.h` の `UNIT_EVENT_LIST`、`g_aUnitActionEvents`、`CvHookInterface.py` の `UNIT_HOOK_ARGUMENTS` に 1 行ずつ足し、ゲームのその場所で `doUnitEvent` を呼びます。建造物・技術・社会制度の出来事は、`CvInfoEvents.cpp` の `g_asz〜EventTags`、`CvActions.cpp` の `g_aBuildingActionEvents` などの表、`CvHookInterface.py` の `INFO_HOOK_ARGUMENTS` に 1 行ずつ足し、ゲームのその場所で `CvInfoEvents::doEvent` を呼びます。そのあと、スキーマに要素を（ユニットと昇進は `CIV4UnitSchema.xml`、志向は `CIV4CivilizationsSchema.xml`、そのほかの Info は各スキーマの `PyOn〜` の宣言と要素）、`CIV4GameText_TraitWorkshop_Actions.xml` に文章を足します。`If`・`Do` などの要素は `tools\actions_schema.xml` に 1 か所だけあり、`python -I tools\make_actions_schema.py` が各スキーマに書き込みます（志向のスキーマだけは自分の要素を持ち、`check_hooks.py` が同じかどうかを調べます）。`check_hooks.py` が表を読むので、1 行に 1 項目で書いてください。
