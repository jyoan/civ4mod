# 建物・文明・指導者のタグ

この Mod が `CIV4BuildingInfos.xml` の `BuildingInfo`（スキーマは `CIV4BuildingsSchema.xml`）と、`CIV4CivilizationInfos.xml` の `CivilizationInfo`、`CIV4LeaderHeadInfos.xml` の `LeaderHeadInfo`（この 2 つのスキーマは `CIV4CivilizationsSchema.xml`）に追加したタグです。タグはすべて省略できます。タグはスキーマの順に書きます。志向や社会制度にも同じタグがあるものは、そのつど書いてあります。

建物の効果は、特に書かれていなければ、陳腐化していない間だけ働きます。「その建物クラスの建物」は、そのクラスのどの建物でもよく、固有建物も含みます。

関連するタグはほかの章にあります。都市の建設・占領に関する建物のタグ（`iNewCityPopulation`・`bNewCityStateReligion`・`NewCityCultureLevel`・`iOccupationTimeModifier`・`iOccupationTimeModifierPerCity`）は志向のタグと一緒に `trait-cities.md`、建物の `FreeTraits` は `improvement-civic.md`、`CityPrereqs` はユニットにも同じタグがあります（`unit.md`）。

## 建物

### BuildingInfo/iPlotRadius, PlotRadiusCultureLevel

- 値: `iPlotRadius` は int（最大 4）、`PlotRadiusCultureLevel` は `CULTURELEVEL_...`（省略可）。
- この建物がある都市は、都市圏の半径を `iPlotRadius` にします。持ち主の半径（`trait-cities.md` の `iCityRadiusChange`）のほうが広ければ、そちらを使います。建設は止めません。
- `PlotRadiusCultureLevel` を書くと、都市の文化レベルがそのレベル以上のときだけ効きます。
- 説明文は「都市圏の半径3」、文化レベルがあれば「文化レベルが未熟以上で都市圏の半径3」のように出ます。FFH2 と同じ名前です。

```xml
<iPlotRadius>3</iPlotRadius>
<PlotRadiusCultureLevel>CULTURELEVEL_DEVELOPING</PlotRadiusCultureLevel>
```

### AngryYieldChanges, AngryCommerceChanges, UnhealthyYieldChanges, UnhealthyCommerceChanges

- 値: `<iYield>` のリスト（食料・生産・商業）と `<iCommerce>` のリスト（金・研究・文化・スパイ）。`BuildingInfo`・`TraitInfo`・`CivicInfo` にあります。
- 怒っている市民 1 人につき、または不衛生 1（それで減る食料の分）につき、この産出や商業を足します。負の値は減らします。
- 建物はその都市だけに効き（建物の数と陳腐化を反映）、志向と社会制度は全都市に効きます。
- 基本値に足すので、都市の産出や商業の修正を受けます。
- 都市のターンの初め（成長と生産の前）と、人間のプレイヤーの都市の作業が変わったときに計算します。怒りや不衛生が変わるときに、ゲームが市民の配置を計算し直す場合（人口・建物・社会制度・幸福など）も、それに合わせて計算し直します。そうでない変化（地形の特徴の健康の変化など）は次のターンから反映されます。AI の都市はターンの初めだけです。
- 都市画面の建物の一覧にも出ます。産出や商業の内訳では、怒りと不衛生が別の行になります。
- 説明文は「怒っている市民1人につき」「不衛生1につき」のように出ます。
- Python: `CyCity.getMiseryYieldByBuilding(eBuilding, eYield)`・`getMiseryCommerceByBuilding(eBuilding, eCommerce)`。

```xml
<AngryYieldChanges>
	<iYield>0</iYield>
	<iYield>1</iYield>
</AngryYieldChanges>
<UnhealthyCommerceChanges>
	<iCommerce>0</iCommerce>
	<iCommerce>1</iCommerce>
</UnhealthyCommerceChanges>
```

### BuildingInfo/WorldWonderYieldChanges, WorldWonderCommerceChanges, GlobalWorldWonderYieldChanges, GlobalWorldWonderCommerceChanges

- 値: `<iYield>` と `<iCommerce>` のリスト。志向にも同じタグがあります（`trait-economy.md`）。
- 世界遺産の数に比例する効果です。`WorldWonder…` はその都市にある世界遺産 1 つにつき、`GlobalWorldWonder…` は持ち主の全都市の世界遺産 1 つにつき効きます。`…YieldChanges` は都市の産出に、`…CommerceChanges` は建物の商業に足します。
- 陳腐化した世界遺産も数えます（元のゲームの 1 都市の世界遺産の上限と同じ数え方）。効果を持つ建物は、陳腐化していない間だけ効きます。
- 既存のセーブで建物にこのタグを足したときは、産出の分は、次に世界遺産か効果を持つ建物が増減したときに付きます。
- 説明文は「この都市の世界遺産1つにつき: +4[商業]」「所有する世界遺産1つにつき: +1[文化]」のように出ます。
- Python: `CyPlayer.getNumWorldWonders()`。

```xml
<WorldWonderCommerceChanges>
	<iCommerce>0</iCommerce>
	<iCommerce>0</iCommerce>
	<iCommerce>4</iCommerce>
</WorldWonderCommerceChanges>
```

### BuildingInfo/iHappinessPercentPerPopulation, iHealthPercentPerPopulation

- 値: int（%。負の値も可）。
- 都市の人口に比例する幸福・衛生です。建物 1 つにつき、人口 × N ÷ 100 を（0 に向けて切り捨てて）足します。50 なら人口 2 につき +1、-25 なら人口 4 につき不幸（不衛生）+1 です。
- 人口が変わったとき、建物を建てた・壊した・陳腐化したときに、計算し直します。
- 説明文は「人口2につき: +1[幸福]」のように出ます。100 を割り切れない値は「人口100につき: +30[幸福]」と出ます。

### BuildingInfo/GlobalBuildingExtraCommerces

- 値: `<GlobalBuildingExtraCommerce>` のリスト。それぞれに `<BuildingClassType>` と `<CommerceChanges>`（整数。金・研究・文化・スパイの順）。
- この建物を持つ間、持ち主の**全都市**の、指定した建物クラスの建物が、1 つにつき +N の商業を出します。この建物を複数持てば足し算です。効果を受ける建物も、陳腐化していない間だけ効きます。
- 都市画面の建物の一覧にも出ます。
- 説明文は「全都市の図書館: +1[研究]」のように出ます（その文明に建物がないクラスは出しません）。
- Python: `CyPlayer.getBuildingClassExtraCommerce(eBuildingClass, eCommerce)`、`CvBuildingInfo.getNumGlobalBuildingExtraCommerces()`・`getGlobalBuildingExtraCommerceClass(i)`・`getGlobalBuildingExtraCommerceType(i)`・`getGlobalBuildingExtraCommerceValue(i)`。

```xml
<GlobalBuildingExtraCommerces>
	<GlobalBuildingExtraCommerce>
		<BuildingClassType>BUILDINGCLASS_LIBRARY</BuildingClassType>
		<CommerceChanges>
			<iCommerce>0</iCommerce>
			<iCommerce>1</iCommerce>
		</CommerceChanges>
	</GlobalBuildingExtraCommerce>
</GlobalBuildingExtraCommerces>
```

### BuildingInfo/FeatureYieldChanges（v3）

- 値: `<FeatureYieldChange>` のリスト。それぞれに `<FeatureType>` と `<YieldChanges>`（食料・生産力・商業の順。負の値も可）。
- この建物のある都市の都市圏で、その地形の特徴（森林など）のタイルの産出が変わります。元のゲームの `RiverPlotYieldChanges`（川沿いのタイル）と同じ働きで、市民が働いているタイルの分が都市の産出になります。通行できないタイルには効きません。建物が陳腐化すると効かなくなります。
- タイルが 2 つの都市の都市圏に入るときは、そのタイルを受け持つ都市の建物だけが効きます。志向の `FeatureEffects/YieldChangeList` とは足し算です。
- AI は、都市圏のその特徴のタイルの数で建物の価値を上げます。AI の労働者が森を伐採するかどうかは変わりません。
- 説明文は「森林のタイル: +1[生産力]」のように出ます。
- Python: `CvBuildingInfo.isFeatureYieldChange()`・`getFeatureYieldChange(iFeature, iYield)`、`CyCity.getFeaturePlotYield(eFeature, eYield)`。

```xml
<FeatureYieldChanges>
	<FeatureYieldChange>
		<FeatureType>FEATURE_FOREST</FeatureType>
		<YieldChanges>
			<iYield>0</iYield>
			<iYield>1</iYield>
		</YieldChanges>
	</FeatureYieldChange>
</FeatureYieldChanges>
```

### 成長する建物の効果

何かが起きると建物が強くなるタグです。技術を覚えたとき、資源が使えるときに効果が増えます。効果は建物（陳腐化していないもの）1 つにつきで、それぞれ項目のリストを持ちます。ここでの商業は、元のゲームと同じ整数です（1 で商業 +1）。

#### BuildingInfo/TechChanges

- 値: 5 つのリストを持つノード。各項目は 1 つの技術に対応し、チームがその技術を持つ間、効果が増えます。

| リスト | 項目 | 効果 |
|---|---|---|
| `Commerces` | `<TechCommerceChange>`: `<TechType>`・`<CommerceChanges>` | 建物の商業。 |
| `Yields` | `<TechYieldChange>`: `<TechType>`・`<YieldChanges>` | 都市の産出。 |
| `Happiness` | `<TechHappinessChange>`: `<TechType>`・`<iHappiness>` | 幸福（負の値も可）。 |
| `Health` | `<TechHealthChange>`: `<TechType>`・`<iHealth>` | 衛生（負の値も可）。 |
| `Specialists` | `<TechSpecialistChange>`: `<TechType>`・`<SpecialistType>`・`<iSpecialistCount>` | 専門家の枠。 |

- 建物の増減・陳腐化のとき、チームの技術が変わったときに計算し直します。
- 産出は、都市画面の産出の内訳の「建造物」の小計に含まれます。
- 説明文は、すべての項目を常に出します（「陶器: +2[金] +1[研究]」「筆記: 科学者の枠+1」のように）。
- Python: `CvBuildingInfo.getNumBuildingChanges()`、項目 `i` について `getBuildingChangeSourceType(i)`・`getBuildingChangeSource(i)`・`getBuildingChangeEffect(i)`・`getBuildingChangeIndex(i)`・`getBuildingChangeValue(i)`。

```xml
<TechChanges>
	<Commerces>
		<TechCommerceChange>
			<TechType>TECH_POTTERY</TechType>
			<CommerceChanges>
				<iCommerce>2</iCommerce>
				<iCommerce>1</iCommerce>
			</CommerceChanges>
		</TechCommerceChange>
	</Commerces>
	<Specialists>
		<TechSpecialistChange>
			<TechType>TECH_WRITING</TechType>
			<SpecialistType>SPECIALIST_SCIENTIST</SpecialistType>
			<iSpecialistCount>1</iSpecialistCount>
		</TechSpecialistChange>
	</Specialists>
</TechChanges>
```

#### BuildingInfo/BonusCommerceChanges, BonusYieldChanges, VicinityBonusYieldChanges

- 値: `<BonusCommerceChange>`（`<BonusType>`・`<CommerceChanges>`）、`<BonusYieldChange>`・`<VicinityBonusYieldChange>`（`<BonusType>`・`<YieldChanges>`）のリスト。
- `BonusCommerceChanges` と `BonusYieldChanges` は、都市がその資源を使えるとき（交易網につながっているとき）に効きます。`VicinityBonusYieldChanges` は、都市圏にその資源が開発済みであるときに効きます（`CityPrereqs/VicinityBonuses` と同じ判定で、交易網への接続は問いません）。
- 陳腐化していない建物 1 つにつき増えます。
- 資源が増減したとき、建物が増減したときに計算し直します。都市圏の資源はターンの初めにも計算し直すので、施設を作ったりタイルを失ったりした分は**次のターンに**反映されます。ただし、その変化で都市が資源を使えるようになった・使えなくなったときは、同じ建物が `BonusCommerceChanges` / `BonusYieldChanges` でその資源に依存していれば、すべてをその場で計算し直すので、都市圏の分もその時点で変わります。
- 説明文は「銅: +2[金]」「鉄が都市圏で開発済み: +2[食料]」のように出ます。

```xml
<BonusYieldChanges>
	<BonusYieldChange>
		<BonusType>BONUS_COPPER</BonusType>
		<YieldChanges>
			<iYield>0</iYield>
			<iYield>1</iYield>
		</YieldChanges>
	</BonusYieldChange>
</BonusYieldChanges>
<VicinityBonusYieldChanges>
	<VicinityBonusYieldChange>
		<BonusType>BONUS_IRON</BonusType>
		<YieldChanges>
			<iYield>2</iYield>
		</YieldChanges>
	</VicinityBonusYieldChange>
</VicinityBonusYieldChanges>
```

### 建てる条件

以下の条件は、建てる都市について調べます。ほかのタグの条件と合わせて、すべて満たす必要があります。リストの中は、書いてあるものは「どれか 1 つ」です。生産の一覧では、条件を満たさない建物は灰色で出ます（書いてあるものを除く）。ペディアでは条件を常に表示し、ゲーム中は満たしていない条件だけを表示します。そのつど判定するので、既存のセーブでも効きます。無料で配られる建物には効かず、すでに建っている建物が条件を失って消えることもありません。

生産中に調べる条件は、建築中に満たさなくなると、生産の列から外れます（生産力は建物に残ります）。

#### BuildingInfo/PrereqAndSettledSpecialists, PrereqOrSettledSpecialists

- 値: `<PrereqAndSettledSpecialist>` / `<PrereqOrSettledSpecialist>` のリスト。それぞれに `<SpecialistType>` と `<iNumSettled>`（省略時 1）。
- `PrereqAndSettledSpecialists` は、書いた**すべて**の種類の偉人が、`PrereqOrSettledSpecialists` は、**どれか 1 つ**の種類の偉人が、その都市に N 人以上定住している必要があります（両方を書くと両方が必要）。
- 数えるのは定住した偉人だけです（建物が与える無償の専門家は含めません）。
- 都市の定住した偉人は占領でも引き継がれて減らないので、実際に生産の列から外れるのは、Python やイベントで減らしたときだけです。
- 説明文は「必要条件: 定住した偉大な商人1人 と 定住した偉大な芸術家1人」「必要条件: 定住した偉大な科学者1人 または 定住した偉大な技術者2人」のように出ます。

```xml
<PrereqAndSettledSpecialists>
	<PrereqAndSettledSpecialist>
		<SpecialistType>SPECIALIST_GREAT_MERCHANT</SpecialistType>
	</PrereqAndSettledSpecialist>
</PrereqAndSettledSpecialists>
<PrereqOrSettledSpecialists>
	<PrereqOrSettledSpecialist>
		<SpecialistType>SPECIALIST_GREAT_SCIENTIST</SpecialistType>
	</PrereqOrSettledSpecialist>
	<PrereqOrSettledSpecialist>
		<SpecialistType>SPECIALIST_GREAT_ENGINEER</SpecialistType>
		<iNumSettled>2</iNumSettled>
	</PrereqOrSettledSpecialist>
</PrereqOrSettledSpecialists>
```

#### BuildingInfo/PrereqOrBuildingClasses, PrereqNotInCityBuildingClasses

- 値: `<BuildingClassType>` のリスト。
- `PrereqOrBuildingClasses` は、その都市に**どれか**の建物があること。`PrereqNotInCityBuildingClasses` は、その都市に書いた建物が**1 つもない**こと。
- 片方向なので、お互いを排他にするには両方の建物に書きます。
- 元のゲームの `BuildingClassNeededs` と同じく建物クラスで書くので、固有建物でも通り、陳腐化した建物も「ある」と数え、その文明に建物がないクラスは無視します（`PrereqOrBuildingClasses` で使えるクラスが 1 つもなければ条件なし）。
- 排他の 2 つの建物を両方とも列に入れた場合は、先に完成した時点でもう片方が外れます。
- 説明文は「必要条件: 兵舎 または 穀物庫」「同じ都市に建てられない: 兵舎, 城」のように出ます。
- （Caveman2Cosmos の `PrereqInCityBuildings` は、元のゲームの `BuildingClassNeededs` と同じ働きなので、この Mod にはありません。）

```xml
<PrereqOrBuildingClasses>
	<BuildingClassType>BUILDINGCLASS_BARRACKS</BuildingClassType>
	<BuildingClassType>BUILDINGCLASS_GRANARY</BuildingClassType>
</PrereqOrBuildingClasses>
<PrereqNotInCityBuildingClasses>
	<BuildingClassType>BUILDINGCLASS_CASTLE</BuildingClassType>
</PrereqNotInCityBuildingClasses>
```

#### BuildingInfo/CityPrereqs

- 建物を建てる都市への条件です。ノードもタグも `UnitInfo/CityPrereqs` と同じで、同じように働きます。タグ（`iPopulation`・`CultureLevel`・`OrTerrains`・`OrFeatures`・`RawVicinityBonuses`・`VicinityBonuses`・`OrImprovements`）は `unit.md` を見てください。
- 建物に特有の点:
  - `iPopulation` は、建物を生産の列に入れるときだけ確かめます（奴隷制や飢餓で人口が減っても外れません）。そのほかは生産中にも確かめます。
  - 地形・地形の特徴・未開発の資源の条件を満たさない建物は、一覧に出ません（都市では変えにくい条件のため）。開発済みの資源・施設・文化レベル・人口は灰色で出ます。
  - この条件は、建物が都市に残れるかの判定には入れていないので、占領した都市の建物は残ります。
  - 説明文は「必要条件: 人口3以上」「必要条件: 文化レベル未熟以上」「必要条件: 都市圏に 森 または ジャングル」「必要条件: 都市圏に開発済みの 鉄 または 銅」のように出ます。

#### BuildingInfo/PrereqAndCivics, PrereqOrCivics

- 値: `<CivicType>` のリスト。
- `PrereqAndCivics` は書いた社会制度を**すべて**、`PrereqOrCivics` は**どれか 1 つ**を、採用していないと建てられません。
- すでに建っている建物の効果は、社会制度を変えても残ります（Caveman2Cosmos の `bRequiresActiveCivics` に当たるタグはありません）。
- 名前の誤りは、ログの XML Error で知らせます。
- 説明文は「必要条件: 原始部族社会 と 精霊崇拝」「必要条件: 世襲統治 または 代議制」のように出ます。

```xml
<PrereqOrCivics>
	<CivicType>CIVIC_HEREDITARY_RULE</CivicType>
	<CivicType>CIVIC_REPRESENTATION</CivicType>
</PrereqOrCivics>
```

#### BuildingInfo/bPrereqMetAllCivs（v3）

- 値: boolean。生き残っているすべての文明に出会っていないと、建て始められません。
- 蛮族と滅びた文明は数えません。属国は数えます。
- 確かめるのは、生産の列に入れるときだけです。建て始めたあとに新しい文明（独立した植民地など）が現れても、列から外れません。
- 満たしていない間は、説明文に「まだ出会っていない文明がある」と出ます。まだ知らない文明の数や名前は出ません。
- Python: `CvBuildingInfo.isPrereqMetAllCivs()`、`CyTeam.hasMetAllCivs()`。

```xml
<bPrereqMetAllCivs>1</bPrereqMetAllCivs>
```

### BuildingInfo/ExtraTrainedUnits（v4）

この建物がある都市がユニットを生産すると、同じユニットがさらに付いてきます。書き方は志向の同名のタグと同じです（[trait-military.md](trait-military.md)）。`iEveryTimes` は都市ごとに数えます。

### BuildingInfo/PyOnBuilt, PyOnBeginTurn, PyOnCityAcquired, PyOnCityLost（v3）

- 値: Python の式（フック）。同じ出来事を、Python なしの `Actions` でも書けます（[actions.md](actions.md#建造物技術社会制度の出来事)）。
- `PyOnCityAcquired` / `PyOnCityLost`: その建物がある都市を手に入れた / 失ったとき（占領・交換・文化の寝返り）。名前は `pCity`（新しい持ち主の都市）・`pPlayer`・`eBuilding` のほかに、`iOldOwner`（失ったほうは `iNewOwner`）・`bConquest`・`bTrade`。
- `PyOnBuilt`: 都市が生産で建物を完成したとき（無料の建物・イベント・Python で置いた建物では呼ばない）。
- `PyOnBeginTurn`: その建物を持つ都市（陳腐化していないもの）の毎ターン、成長と生産の前。建物 1 種類につき 1 回。
- 使える名前は `pCity`・`pPlayer`（持ち主）・`eBuilding` です。フックで都市を消さないでください。ワールドビルダーでは呼びません。
- `CvHookUtils.py` の共通関数が呼べます（`gainGold`・`createUnits`・`addPromotion`・`healUnit`・`addCulture`・`isOnFeature` など。志向のフックと同じ関数で、`trait-hooks.md` を参照）。`EntryPoints\CvHookInterface.py` の先頭に、すべての種類のフックについて、呼ばれる時点・使える名前・サンプルがまとめてあります。
- 説明文にはフックの効果が出ないので、建物の `Help` に書きます。

```xml
<PyOnBuilt>gainGold(pPlayer, 30)</PyOnBuilt>
<PyOnBeginTurn>isEveryTurns(5) and addCulture(pCity, 10)</PyOnBeginTurn>
```

## 文明

### CivilizationInfo/Traits

- 値: `<TraitType>` のリスト。書式は指導者の `<Traits>` と同じ。
- 文明が持つ志向です。プレイヤーは、指導者**または**文明が持っていれば、その志向を持ちます。両方が同じ志向を持っても、効果は 1 回分です。
- カスタムゲームの指導者の一覧の志向の略称には、指導者の志向だけでなく文明の志向も出ます。指導者が複数の文明に属するときは、すべての文明に共通する志向だけです。「どの指導者でも全文明を指導できる」で別の文明と組み合わせても、略称は元の文明のままです。

```xml
<Traits>
	<Trait>
		<TraitType>TRAIT_EXAMPLE</TraitType>
		<bTrait>1</bTrait>
	</Trait>
</Traits>
```

### CivilizationInfo/UniqueBuilds

- 値: `<UniqueBuild>` のリスト。それぞれに `<BuildType>` と `<bUniqueBuild>`。
- 文明に固有の作業（施設）を設定します。書いた作業は、その文明のプレイヤーが実行できます。
- `BuildInfo` の `PrereqOrTraits` と併用すると、どちらかを満たせばよくなります。
- どの文明にも書かれず `PrereqOrTraits` もない作業は、従来どおり全員ができます。**どこかの文明に書かれた作業は、その文明（と `PrereqOrTraits` の志向）だけ**になります。
- 作業に `ReplacedBuild` を書けば、その文明では元の作業の代わりに出ます。`UnitsFromBuild`・`ReplacedImprovement` などはこれまでと同じです（`improvement-civic.md`）。
- 作業は文明より先に読み込まれるので、名前を直接書けます。
- 文明の説明文に固有の施設が出ます（施設がある文明だけ。文明の志向で得る施設も含み、指導者の志向は含みません）。施設の説明文には、その文明が出ます。ペディアの文明のページに「固有の施設」の段が出ます（施設がない文明は従来と同じ配置）。
- 道路などの施設でない作業も設定できますが、説明文とペディアには出ません。
- Python: `CvCivilizationInfo.isUniqueBuild(i)`・`isBuildOfCivilization(i)`。

```xml
<UniqueBuilds>
	<UniqueBuild>
		<BuildType>BUILD_EXAMPLE_TERRACE</BuildType>
		<bUniqueBuild>1</bUniqueBuild>
	</UniqueBuild>
</UniqueBuilds>
```

### 開始位置のバイアス

各プレイヤーの開始位置は、都市を建てる価値（found value）が一番高いタイルです。このタグは、文明や志向が好むタイルの価値に % を足します（合計が -100% 未満なら 0）。文明は `StartBias…` と書き、志向は同じものを、接頭辞なしで `StartBias` ノードの中に書きます。

| `CivilizationInfo` | `TraitInfo/StartBias` | 意味 |
|---|---|---|
| `iStartBiasCoastal` | `iCoastal` | 開始タイルが海（湖でない。`MIN_WATER_SIZE_FOR_OCEAN`）に面していれば。 |
| `iStartBiasRiver` | `iRiver` | 開始タイルが川沿いなら。 |
| `StartBiasLatitudes`（v4）: `<StartBiasLatitude>`（`<iMinLatitude>`・`<iMaxLatitude>`・`<iStartBias>`） | `Latitudes`: `<StartBiasLatitude>` | 開始タイルの緯度がこの範囲（両端を含む）なら。緯度は南が負、北が正（-90〜90）です。`iMinLatitude` は省略すると -90、`iMaxLatitude` は 90。南半球全体なら `iMaxLatitude` を -1 だけ書きます。複数の範囲に入れば、値を足します。プラスは 21 タイル以上の陸地だけに掛かり、大陸を先に選ぶ地図（Continents など）では、大陸のタイルの平均が大陸選びにも効きます。その緯度のない地図では効きません。 |
| `iStartBiasLake` | `iLake` | 都市圏（既定の半径の 21 タイル）の湖のタイル 1 つごとに。湖と海の沿岸は同じ地形（`TERRAIN_COAST`）なので、`StartBiasTerrains` では分けられません。 |
| `StartBiasTerrains`: `<StartBiasTerrain>`（`<TerrainType>`・`<iStartBias>`） | `Terrains`: `<StartBiasTerrain>` | 都市圏（既定の半径の 21 タイル）の、その地形のタイル 1 つごとに。 |
| `StartBiasFeatures`: `<StartBiasFeature>`（`<FeatureType>`・`<iStartBias>`） | `Features`: `<StartBiasFeature>` | 地形の特徴について同じ。 |
| `StartBiasBonuses`: `<StartBiasBonus>`（`<BonusType>`・`<iStartBias>`） | `BonusBiases`: `<StartBiasBonus>` | 資源について同じ。（志向で `BonusBiases` なのは、`Bonuses` が `NoObsolescence` の要素名とすでに重なるため。） |

- 丘陵は `TERRAIN_HILL` と下の地形の両方、山岳は `TERRAIN_PEAK` として数えます。
- 文明と、そのプレイヤーの志向（指導者・文明・開始時の志向）の値を合計します。マイナスで避けます。大きな値ならほぼ必ずそこになります。
- 志向の `StartBias` ノードには `SeaStart` も書けます（`trait-territory.md`）。
- **開始位置を決めたあとの調整:** 元のゲームは、開始地域を調整します。`normalizeRemoveBadFeatures` は、食料も生産も上がらない特徴（ジャングルなど）を都市圏からすべて、その外側 2 タイルからは半分ほど消し、`normalizeRemoveBadTerrain` は食料の少ない地形（砂漠など）を変え、`normalizeRemovePeaks` は 3 タイル以内の山岳を丘陵にします。このため元のゲームでは、ジャングルや砂漠や山岳のバイアスがほとんど効きませんでした。この Mod では、そのプレイヤーのバイアスが正の特徴・地形・山岳は、消さず、変えません。
- **地図:** Python で開始位置を決める地図スクリプトの多く（Pangaea・Terra・Earth2・Tectonics・Archipelago・Highlands など）は、共通の `CvMapGeneratorUtil.findStartingPlot` を呼ぶので、そこでも同じバイアスを掛けます（`CyPlayer.hasStartBias()`・`getStartBiasValue(pPlot, iFoundValue)`。`CvMapGeneratorUtil.py` は Warlords(J) のコピー）。独自の方法で開始位置を決める地図スクリプト（Inland Sea、`assignStartingPlots` を上書きするものの一部）や、上の調整を Python で置き換えるものでは効きません。DLL の開始位置（Continents・Fractal など）は、先に `findStartingArea` で大陸を選び、その中でだけバイアスを掛けます（選ばれた大陸に好む地形がなければ効きません）。チームの仲間を近づける開始位置の入れ替えで崩れることがあります。
- 志向の説明文に「開始位置の好み: …」の行が、文明の説明文に見出し「開始位置の好み」の下に同じものが出ます（開始時の画面では出ません）。

```xml
<iStartBiasCoastal>500</iStartBiasCoastal>
<StartBiasTerrains>
	<StartBiasTerrain>
		<TerrainType>TERRAIN_GRASS</TerrainType>
		<iStartBias>10</iStartBias>
	</StartBiasTerrain>
</StartBiasTerrains>
```

```xml
<StartBiasLatitudes>
	<StartBiasLatitude>	<!-- 南緯 10〜45 度 -->
		<iMinLatitude>-45</iMinLatitude>
		<iMaxLatitude>-10</iMaxLatitude>
		<iStartBias>200</iStartBias>
	</StartBiasLatitude>
</StartBiasLatitudes>
```

志向では次のように書きます。

```xml
<StartBias>
	<iCoastal>500</iCoastal>
	<Terrains>
		<StartBiasTerrain>
			<TerrainType>TERRAIN_GRASS</TerrainType>
			<iStartBias>10</iStartBias>
		</StartBiasTerrain>
	</Terrains>
</StartBias>
```

## 指導者

### LeaderHeadInfo/DislikedCivics, DislikedReligions, BonusPreferences

AI が操作する指導者の好き嫌いです（v3）。嫌いな社会制度、嫌いな宗教、好きな資源と嫌いな資源を書けます。`FavoriteReligion` の次に、この順で書きます。人間が操作する指導者には効きません。

3 つの一覧の項目は `<DislikedCivic>`・`<DislikedReligion>`・`<BonusPreference>` で、同じ形です。

| タグ | 型 | 初期値 | 内容 |
|---|---|---|---|
| `CivicType`・`ReligionType`・`BonusType` | 名前 | （必須） | 社会制度・宗教・資源。 |
| `iAttitude` | int | 0 | それを採用している（国教にしている、持っている）相手への、この指導者の態度に足す値。嫌いなら負の値。 |
| `iValuePercent` | int（%） | 100 | この指導者にとっての価値。50 なら半分、200 なら 2 倍、0 なら価値なし（負の値は 0 とみなします）。 |

態度に足すとき:

- 社会制度: 相手が採用していて、この指導者自身は採用していない間。固有の社会制度（`ReplacedCivic`）は、置き換えた元の社会制度と同じに数えます。
- 宗教: 相手の国教で、この指導者の国教ではない間。
- 資源: 相手の都市が使える間（取引で得た資源も含みます）。この指導者が持っているかどうかは関係ありません。
- 態度の内訳に「-2: 嫌いな社会制度（奴隷制）を採用している」のように、1 項目ずつ出ます。
- 態度の合計が 3 以上で「不満はない」、10 以上で「親しみを感じている」、-3 以下で「いらだっている」、-10 以下で「怒っている」です。1 項目は -1〜-4 くらいが目安です。

価値が変わるもの:

- 社会制度: AI が社会制度を選ぶときの評価値。
- 宗教: 国教を選ぶときの評価値。創始する宗教を選ぶときも避けます（ほかに残っていなければ創始します）。
- 資源: 取引の値段、都市の場所選び、労働者がつなぐ順番など。嫌いな資源でも、避けるのではなく、価値が下がるだけです。

ペディアの指導者のページの、志向の下に一覧が出ます。ゲームオプション「ランダムなキャラクター」では、性格のもとになった指導者の好き嫌いになります。

Python: `CvLeaderHeadInfo.getNumPreferences(iList)`・`getPreferenceType(iList, i)`・`getPreferenceAttitude(iList, i)`・`getPreferenceValuePercent(iList, iType)`。`iList` は 0 が嫌いな社会制度、1 が嫌いな宗教、2 が資源です。

```xml
<FavoriteCivic>CIVIC_THEOCRACY</FavoriteCivic>
<FavoriteReligion>RELIGION_ISLAM</FavoriteReligion>
<DislikedCivics>
	<DislikedCivic>
		<CivicType>CIVIC_FREE_RELIGION</CivicType>
		<iAttitude>-2</iAttitude>
		<iValuePercent>50</iValuePercent>
	</DislikedCivic>
</DislikedCivics>
<BonusPreferences>
	<BonusPreference>
		<BonusType>BONUS_PIG</BonusType>
		<iAttitude>-1</iAttitude>
		<iValuePercent>50</iValuePercent>
	</BonusPreference>
</BonusPreferences>
```

### LeaderHeadInfo/Agendas, LiberateAttitudeThreshold（v4）

AI が操作する指導者が、相手のどんな行いを好み、嫌うかです。`BonusPreferences` の後ろ、`Traits` の前に、この順で書きます。`Agendas` は `Agenda` のリストで、同じ種類は 1 つだけ書けます。

| `Agenda` の要素 | 型 | 初期値 | 内容 |
|---|---|---|---|
| `AgendaType` | 名前 | 必須 | 何を数えるか。下の表から選びます。 |
| `iAttitudeChange` | int | 必須 | 1 つごとに、相手への態度に足す値。嫌うなら負の値。 |
| `iMaxAttitudeChange` | int | -1 | 合計の上限を、正の数で書く（`4` なら +4 より上がらず、-4 より下がらない）。省略か -1 なら上限なし。 |
| `AttitudeText` | テキストキー | なし | 態度の内訳の文を指導者ごとに変えるとき。`%D1` が態度の値、`%s2` が都市の名前。 |
| `PediaText` | テキストキー | なし | ペディアの行を変えるとき。`%D1` が 1 つあたりの値、`%D2` が上限（なければ 0）。 |

| `AgendaType` | 数えるもの |
|---|---|
| `AGENDA_LIBERATED_CITIES` | 相手が、征服したあとで解放した都市。 |
| `AGENDA_OCCUPIED_CITIES` | 相手が、交戦中の敵から征服して持っている都市。講和すれば数えません。 |

`LiberateAttitudeThreshold`（態度の名前）を書くと、AI がこの態度以上の相手に、征服した都市を解放します。

- 態度の内訳には「+3: 都市を解放した（デリー、トンブクトゥ）ことを評価している」「-3: 他国の都市（ガオ）を占領している（講和まで）」のように、理由の都市の名前が出ます。
- ペディアの指導者のページの「好き嫌い」に、「都市の解放を好む（1都市につき+2、最大+3）」のように出ます。
- AI が解放するのは、人間が解放を選べる相手だけです（同じチーム・属国・通行条約の相手）。通行条約の相手には、`LiberateAttitudeThreshold` 以上の態度が要ります。解放に反応する志向（`OnCityLiberated` など）を持つ AI は、`LiberateAttitudeThreshold` がなくても、「普通」以上の相手に解放します。

```xml
<Agendas>
	<Agenda>
		<AgendaType>AGENDA_LIBERATED_CITIES</AgendaType>
		<iAttitudeChange>1</iAttitudeChange>
		<iMaxAttitudeChange>3</iMaxAttitudeChange>
	</Agenda>
	<Agenda>
		<AgendaType>AGENDA_OCCUPIED_CITIES</AgendaType>
		<iAttitudeChange>-1</iAttitudeChange>
		<iMaxAttitudeChange>4</iMaxAttitudeChange>
	</Agenda>
</Agendas>
<LiberateAttitudeThreshold>ATTITUDE_CAUTIOUS</LiberateAttitudeThreshold>
```

### LeaderHeadInfo/StartLeader（v3）

- 値: 指導者の名前（`LEADER_...`）。`FavoriteReligion` の次、`DislikedCivics` の前に書きます。
- ゲームの途中で [Actions の LeaderType](actions.md#プレイヤーの効果) によって就く指導者のためのタグです。最初の指導者を書きます。
- 途中で就く指導者は、文明の `Leaders` に書かなければ、ゲームの始まりには選べません。ただし、ゲームオプション「指導者と文明の自由な組み合わせ」ではすべての指導者を選べます。そのとき選ばれると、`StartLeader` の指導者で始まります。
- ペディアでは、`StartLeader` の指導者がいる文明の指導者として、一覧と文明のページに出ます。
- Python: `CvLeaderHeadInfo.getStartLeader()`（なければ空の文字列）。

```xml
<Type>LEADER_MY_SECOND_KING</Type>
...
<FavoriteReligion>NONE</FavoriteReligion>
<StartLeader>LEADER_MY_FIRST_KING</StartLeader>
```
