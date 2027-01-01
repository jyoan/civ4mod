# 施設・社会制度・資源・イベントなどのタグ

この Mod が、施設と作業（`CIV4ImprovementInfos.xml`・`CIV4BuildInfos.xml`）、専門家（`CIV4SpecialistInfos.xml`）、社会制度（`CIV4CivicInfos.xml`）、資源（`CIV4BonusInfos.xml`）、イベントのトリガー、生産の種類、プロジェクト、技術、ユニットの Info に追加したタグです。タグはすべて省略できます。タグは各スキーマの順に書きます（施設と資源は `CIV4TerrainSchema.xml`、作業とユニットは `CIV4UnitSchema.xml`、専門家・社会制度・生産の種類・プロジェクトは `CIV4GameInfoSchema.xml`、技術は `CIV4TechnologiesSchema.xml`）。

この Mod は、いくつかの Info で `PrereqOrTraits` を使います。`<TraitType>` のリストで、プレイヤーがそのうちどれか 1 つの志向を持っている必要があります（リストを省略すると誰でも）。使う場所は各項目に書いてあります。

## 施設

### ImprovementInfo/AdjacentPeakYieldChanges

- 値: `<iYield>` のリスト（食料・生産・商業）。
- 隣接する山岳のタイル（8 方向）1 つにつき、施設の産出に加算します（Civ5 のインカの棚田のようなもの）。
- 作業の説明の予測にも含まれます。
- 山岳はゲーム中ふつう変わらないので、隣のタイルが山岳に変わっても（ワールドビルダーなど）、そのタイルの産出が計算し直されるまで反映されません。
- 施設の説明文に「+1[食料] (隣接する山岳1つにつき)」と出ます。

```xml
<AdjacentPeakYieldChanges>
	<iYield>1</iYield>
	<iYield>0</iYield>
	<iYield>0</iYield>
</AdjacentPeakYieldChanges>
```

### ImprovementInfo/AdjacentImprovementYieldChanges, AdjacentFeatureYieldChanges

- 値: `<AdjacentImprovementYieldChange>`（`<ImprovementType>`・`<Yields>`）と `<AdjacentFeatureYieldChange>`（`<FeatureType>`・`<Yields>`。`<Yields>` は `<iYield>` の値）のリスト。（Civ6 の隣接ボーナスのようなもの。）
- 隣接するタイル（8 方向）で、その施設や地形の特徴があるもの 1 つにつき、施設の産出に加算します。タイルの持ち主は問いません。
- 施設は、書いた施設とその上位の施設（コテージなら集落・村・町）を数えるので、同じ系統は一番下の施設だけを書きます（両方書くと両方足されます）。
- 自分と同じ施設も書けます（並べるほど強くなります）。
- 作業の説明の予測にも含まれます。施設か地形の特徴が変わると、周りの施設の産出を計算し直します。
- 施設の説明文とペディアに「(隣接する○○ 1つにつき)」と出ます。

```xml
<AdjacentFeatureYieldChanges>
	<AdjacentFeatureYieldChange>
		<FeatureType>FEATURE_FOREST</FeatureType>
		<Yields>
			<iYield>0</iYield>
			<iYield>1</iYield>
			<iYield>0</iYield>
		</Yields>
	</AdjacentFeatureYieldChange>
</AdjacentFeatureYieldChanges>
```

### ImprovementInfo/iUniqueRange, iMaxPerCity, iMaxPerPlayer

- 値: int。0 は制限なし。（`iUniqueRange` は Caveman2Cosmos と同じ名前です。）
- 施設の数の制限です。どれも同じ系統（最終的な上位の施設が同じ。コテージと集落など）を数え、作業を始めるときと、作業中の毎ターンに確かめます。作業のボタンは表示されたまま押せなくなり、ボタンの説明に理由が赤字で出ます。施設の上位への成長は制限しません。
- `iUniqueRange`: 同じ系統の施設からこの距離以内には作れません（1 なら隣接 8 タイル）。
- `iMaxPerCity`: そのタイルを働かせられる自分の各都市の都市圏に、同じ系統の施設がこの数あると作れません（重なった都市圏では、どの都市にも空きが要ります）。
- `iMaxPerPlayer`: 自国の領土に同じ系統の施設がこの数あると作れません（領土の外の施設は数えません）。

```xml
<iUniqueRange>2</iUniqueRange>
<iMaxPerCity>2</iMaxPerCity>
<iMaxPerPlayer>10</iMaxPerPlayer>
```

### ImprovementInfo/iRange, iHealRateChange, iRangeDefenseModifier

- 値: int。（名前は FFH2 と同じです。FFH2 の `iHealRateChange` は施設の上のユニットだけですが、この Mod は `iRange` の範囲に広げました。）
- 施設から `iRange` タイル以内（0 なら施設のタイルだけ）にいる、**施設のタイルを持つチーム**のユニットへの効果です。回復（% / ターン）と防御（%。タイルの防御に足すので、戦闘のオッズとタイルの説明では地形の防御に含まれ、防御ボーナスを受けないユニットには効きません）。
- 施設の上に敵のユニットがいる間は効きません。複数の施設の効果は重ならず、いちばん大きい値だけを使います（正の値だけ）。領土の外の施設（持ち主がいない）は効きません。

```xml
<iRange>1</iRange>
<iHealRateChange>10</iHealRateChange>
<iRangeDefenseModifier>25</iRangeDefenseModifier>
```

### ImprovementInfo/iPlotVisibilityChange

- 値: int。
- 施設のタイルの持ち主は、そのタイルから `PLOT_VISIBILITY_RANGE`（1）+ この値のタイルまで見えます（見張り台・烽燧台）。ユニットは要りません。
- FFH2・Caveman2Cosmos の `iVisibilityChange`（施設の上にいるユニットの視界）とは別物です。
- **ゲームの途中でこの値を変えると、すでにある施設の視界の数がずれます**（新しいゲームで確かめてください）。

### ImprovementInfo/iCulture, iCultureRange

- 値: int。（名前は Caveman2Cosmos と同じですが、作りは別物です。）
- 施設のタイルの持ち主は、毎ターン、そこから `iCultureRange` タイル以内（0 なら施設のタイルだけ）の各タイルに `iCulture` の文化を得ます。他国のタイルにも入るので、他国の国境を押し返します。
- 元のゲームはタイルの持ち主を「文化が一番多く、そのタイルを都市の文化圏に含む文明」で決めるので、その範囲を持ち主の文化圏の範囲内として扱います。これで、都市の文化圏の外にも国境が広がります。
- **自国の領土の施設だけ**が働きます（持ち主のいないタイルの施設は何もしません）。施設のタイルの持ち主が変わると、範囲も新しい持ち主のものになります（周りのタイルは次のターンの文化で決め直されます）。施設がなくなると、その範囲のタイルの持ち主をすぐ決め直します。
- `iCulture` が 0 なら `iCultureRange` も働きません。

```xml
<iCulture>2</iCulture>
<iCultureRange>2</iCultureRange>
```

### ImprovementInfo/bClaimsPlot, Outpost, bUpgradeUnworked（v4）

- `bClaimsPlot`（boolean）: 1 なら、施設を建てたタイルが、都市が近くになくても自国の領土になります。中立地に建てるなら `bOutsideBorders` も 1 にします。
- `Outpost`: 建てられる場所を都市との距離で絞り、失ったときの補償金を決めるノードです。子はどれも省略でき、書いたものだけが効きます。`bClaimsPlot` のない施設にも書けます。
- `bUpgradeUnworked`（boolean）: 1 なら、市民が働かなくても `ImprovementUpgrade` の施設に育ちます。

| `Outpost` の要素 | 型 | 初期値 | 内容 |
|---|---|---|---|
| `bOutsideCityRadius` | boolean | 0 | 1 なら、自国の都市圏の外にだけ作れます。 |
| `iMaxCityDistance` | int | -1 | どれかの自国の都市から、このタイル数以内にだけ作れます。省略か -1 なら制限なし。 |
| `iForeignCityExclusionRange` | int | 0 | 他の文明（蛮族を除く）の都市から、このタイル数以内には作れません。あとから都市ができると、`bClaimsPlot` の施設は失われます。0 なら制限なし。 |
| `iCompensationGold` | int | 0 | `bClaimsPlot` の施設を、他の文明の都市か文化に奪われたときに得る金銭。ゲーム速度で増減します。 |

- 他の文明の文化がタイルを取ると、`bClaimsPlot` の施設は失われます。略奪された場合は金銭がありません。
- 資源の上だけにするには、`TerrainMakesValids` などを書かず、`BonusTypeStructs` に資源を並べます（`bBonusMakesValid` と `bBonusTrade` を 1）。資源は、ふつうの資源と同じく道路などで首都につながると使えます。
- 育ったあとの施設にも `bClaimsPlot` を書いてください。書かないと、育ったときに領土ではなくなります。国境の広がりは施設ごとの `iCulture`・`iCultureRange` です。
- 完成して領土になると、建てた文明の志向の `OnImprovementChanged`（`PyOnImprovementChanged`）が起きます。
- AI の労働者は、都市圏の外の資源の上に `bClaimsPlot` の施設を作ります。

```xml
<iCulture>20</iCulture>
<iCultureRange>0</iCultureRange>
<bClaimsPlot>1</bClaimsPlot>
<Outpost>
	<bOutsideCityRadius>1</bOutsideCityRadius>
	<iMaxCityDistance>6</iMaxCityDistance>
	<iForeignCityExclusionRange>2</iForeignCityExclusionRange>
	<iCompensationGold>50</iCompensationGold>
</Outpost>
<bUpgradeUnworked>1</bUpgradeUnworked>
```

### ImprovementInfo/bMakesPassable, iPassageMoveCost

- 値: `bMakesPassable` は boolean、`iPassageMoveCost` は int。
- 山岳など通れないタイルに作れて、陸上ユニットがその上を通れるようになる施設です（山を歩いて越える道。山脈を抜けるトンネルは [bTunnel](#improvementinfobtunnel)）。作れる地形は `TerrainMakesValids` で書きます（山岳は `TERRAIN_PEAK`）。
- 通れる相手は国境のふつうのルールのとおりです。`iPassageMoveCost` は追加の移動コストです（ユニットの移動力まで）。
- 道路を引けて、交易路や資源もつながります。ほかの判定ではタイルは通れないままなので、都市は建てられず、タイルの産出も 0 のままです。
- 作る前の山岳には、その施設を作れる労働者だけが入れます。そのため、作れる範囲の山岳は労働者の経路にも使われます。
- 略奪されると通れなくなります（上にいるユニットは出られます）。完成した施設の上では、昇進の `Movement/ImpassablePlotPassages` のダメージを受けず、移動コストも `iPassageMoveCost` だけになります。
- **水上の施設（`bWater` 1）にも使えます**（Civ6 のオランダのポルダーのようなもの）。湖と沿岸は `TERRAIN_COAST` です。陸上ユニットがそのタイルを歩け、上陸のペナルティもありません。市民は `isWaterWork` なしで働け、封鎖の影響も受けません。作る前の水上タイルには、作れる労働者が**陸から**か、完成したこの種類の施設の上からだけ入れます（海を歩けないように）。湖の中ほどのタイルには、岸から順に作っていきます。AI の労働者も作ります。略奪されると、上の陸上ユニットは近くの陸へ移ります。タイルは水のままなので、船も通れます。
- 説明文に、これらの行が出ます。

```xml
<bMakesPassable>1</bMakesPassable>
<iPassageMoveCost>2</iPassageMoveCost>
<TerrainMakesValids>
	<TerrainMakesValid>
		<TerrainType>TERRAIN_PEAK</TerrainType>
		<bMakesValid>1</bMakesValid>
	</TerrainMakesValid>
</TerrainMakesValids>
```

### ImprovementInfo/bRequiresLake（v3）

- 値: boolean。
- 湖のタイルだけに作れる施設です。湖と海の沿岸は同じ地形（`TERRAIN_COAST`）なので、`TerrainMakesValids` では分けられません。
- `bWater` 1 と、`TerrainMakesValids` の `TERRAIN_COAST` もいっしょに書きます。陸上ユニットが上を歩けるようにするなら、`bMakesPassable` も書きます。
- 説明文に「湖にだけ作れる」の行が出ます。

```xml
<bWater>1</bWater>
<TerrainMakesValids>
	<TerrainMakesValid>
		<TerrainType>TERRAIN_COAST</TerrainType>
		<bMakesValid>1</bMakesValid>
	</TerrainMakesValid>
</TerrainMakesValids>
<bMakesPassable>1</bMakesPassable>
<bRequiresLake>1</bRequiresLake>
```

### ImprovementInfo/iUniqueChance, PrereqOrTraits, bImpassable

- 値: `iUniqueChance` は int（%）、`PrereqOrTraits` は `<TraitType>` のリスト、`bImpassable` は boolean。
- 世界に 1 つだけの名所です（FFH2 の旧所名跡、Civ5 の自然遺産のようなもの）。
- `iUniqueChance` は、地図の生成時に 1 つ置かれる確率（%）です（100 なら必ず）。（FFH2 の `bUnique` は全施設で共通の確率ですが、この Mod は施設ごとに書けます。）
- `PrereqOrTraits`: どれかの志向を持つ文明・指導者がゲームにいるときだけ置きます（資源と同じ判定。地図は文明より先に作られるので、プレイヤーの枠の文明と指導者で調べます。ランダムの枠は「いる」とみなします）。特定の文明のための名所が、その文明のいないゲームに出ないようにするためのものです。
- 配置は、小屋を置いた直後に行うので、地図を再生成したときにも効きます。シナリオの地図には効きません。候補は、資源も施設もなく、隣接タイルにも施設がなく、その施設を作れるタイルで、そこからランダムに選びます。置くと地形の特徴を消します。地図には名前の看板を立てます（`addLandmark` は日本語が化けるので使いません）。
- 山岳に置くなら `TerrainMakesValids` に `TERRAIN_PEAK` を書きます。略奪や上書きを防ぐには、元のゲームの `bPermanent` も書きます。都市は建てられません。
- `bImpassable` は、そのタイルを通れなくします（都市圏にあれば働けます）。タイルの産出は `YieldChanges` に書きます。
- 説明文に、これらの行が出ます。

```xml
<iUniqueChance>100</iUniqueChance>
<PrereqOrTraits>
	<TraitType>TRAIT_EXAMPLE</TraitType>
</PrereqOrTraits>
<bImpassable>1</bImpassable>
```

### ImprovementInfo/AdjacentPlotYieldChanges

- 値: `<AdjacentPlotYieldChange>`（`<TerrainType>` と `<Yields>`）のリスト。
- 施設のあるタイルではなく、**隣の 8 タイル**のうち、書いた地形のタイルが産出を得ます。`TERRAIN_HILL`・`TERRAIN_PEAK` は丘陵・山岳のタイルです。
- 隣のタイルの施設や地形の特徴は問いません。複数の施設が隣にあれば、それぞれ足します。施設のタイルと受け取るタイルの持ち主が同じときだけです。
- 受け取るタイルを市民が働けないと意味がありません（山岳は、志向で産出を与えたときだけです）。
- 説明文は「+1[食料] (隣接する山岳のタイルに)」のように出ます。労働者の作業の予測には含まれません。
- Python: `CvImprovementInfo.getAdjacentPlotYieldChange(eTerrain, eYield)`。

```xml
<AdjacentPlotYieldChanges>
	<AdjacentPlotYieldChange>
		<TerrainType>TERRAIN_PEAK</TerrainType>
		<Yields>
			<iYield>1</iYield>
		</Yields>
	</AdjacentPlotYieldChange>
</AdjacentPlotYieldChanges>
```

### ImprovementInfo/bEnemyTerritory

- 値: boolean。元のゲームの `bOutsideBorders` 1 と一緒に書きます。
- 交戦中の敵の領土にも造れる施設です（一夜城のような拠点）。敵の領土にある間も、施設のタイルにいる、持ち主と交戦中のチームのユニットに、`iDefenseModifier`・`iHealRateChange`・`iRangeDefenseModifier` が効きます（範囲は広がらず、施設のタイルだけ）。中立の土地でも、上のユニットに効きます。
- 元の施設は壊れます（`bPermanent` の施設と、志向の `LockedImprovements` の施設は置き換えられません）。
- 敵の領土では都市として機能せず、都市用の回復・昇進・駐留の効果は付きません。AI は、自分が使える施設を略奪しません。
- 兵科のあるユニットに造らせるには、昇進の `Construction`（`promotion.md`）を使います。
- Python: `CvImprovementInfo.isEnemyTerritory()`。

### ImprovementInfo/bTunnel

- 値: boolean。
- 山脈を抜けるトンネルの入口です。`TerrainMakesValids` に `TERRAIN_PEAK` を書いて、山岳に作ります。作る前の山岳には、その施設を作れる労働者だけが入れます。
- 8 方向につながった山岳が 1 つの山脈です。1 つの山脈に入口が 2 つ以上あると、次のようになります。
  - 陸上ユニットが山岳を通れます（戦争中の相手の領土の山岳は、敵の道路を使えるユニットだけ）。ほかの文明も使えます。
  - 山脈の中の移動は最小のコスト（1/60）です。入口に入るときと、山脈から出るときは、通常のコストです。
  - 中では止まれません。出入りは入口だけです。
  - 交易網では道路として扱い、外のタイルとは入口でつながります。
- トンネルがなくても山岳に入れるユニット（`bCanMoveImpassable`、志向の `PassableTerrains` など）は、これまでどおりです。
- AI の労働者は、入口が 2 つ未満の山脈に入口を作ります。
- 説明文が出ます。山岳のタイルの説明には、その山脈の入口の数が出ます。
- Python: `CvImprovementInfo.isTunnel()`。

### ImprovementInfo/Transform

- 値: ノード。`iTurns` と `NewImprovementType` は必ず書きます。
- 市民がそのタイルで働いたターン数の合計が `iTurns` に達すると、施設が変化します（焼畑の荒廃にも、土地を良くする施設にも使えます）。数えるのは働いたターンだけで、施設が変わると 0 に戻ります。`iTurns` は、小屋の成長と同じくゲーム速度で伸び縮みします。

| タグ | 値 | 意味 |
|---|---|---|
| `iTurns` | int | 変化するまでの、働いたターン数。 |
| `NewImprovementType` | 施設か `NONE` | 変化後の施設。`NONE` ならなくなる。同じ施設なら、残って 0 から数え直す。 |
| `bAbsorbBonus` | boolean | 施設が交易網に出している資源が地図から消え、働いていた都市が吸収して、都市の無償の資源になる。 |
| `PlotChanges` | `<PlotChange>`（`PlotType` → `NewPlotType`）のリスト | 平地と丘陵が変わる。`PLOT_LAND`・`PLOT_HILLS`・`PLOT_PEAK`（山岳は変化前にだけ書ける）。 |
| `TerrainChanges` | `<TerrainChange>`（`TerrainType` → `NewTerrainType`）のリスト | 陸の地形が変わる。 |
| `FeatureChanges` | `<FeatureChange>`（`FeatureType` → `NewFeatureType`）のリスト | 地形の特徴が変わる。`NewFeatureType` が `NONE` ならなくなり、`FeatureType` が `NONE` なら特徴のない土地に置く。 |

- 起きる順は、資源の吸収、平地と丘陵、地形、置けなくなった特徴の除去、地形の特徴、施設です。3 つのリストは、それぞれ最初に合った 1 組だけを使います（1 回の変化で 1 段階）。
- 変化した土地に作れない施設はなくなります。作業の前提の志向や技術は見ません。
- 施設の性質なので、どの文明がそのタイルで働いても起きます。持ち主にメッセージが出ます。タイルの説明には残りターン数、施設の説明には起きることが出ます。
- AI は、変化を考えずに働き、施設を建て直します。
- Python: `CvImprovementInfo.getTransformTurns()`・`getTransformImprovement()`・`isTransformAbsorbBonus()`・`getNumTransformPlotChanges()`・`getTransformPlotChangeFrom(i)`・`getTransformPlotChangeTo(i)`（`Terrain`・`Feature` も同じ形）、`CyGame.getImprovementTransformTurns(eImprovement)`、`CyPlot.getTransformProgress()`・`getTransformTurnsLeft()`、`CyCity.getAbsorbedBonus(eBonus)`。

```xml
<Transform>
	<iTurns>10</iTurns>
	<NewImprovementType>NONE</NewImprovementType>
	<bAbsorbBonus>1</bAbsorbBonus>
	<TerrainChanges>
		<TerrainChange>
			<TerrainType>TERRAIN_GRASS</TerrainType>
			<NewTerrainType>TERRAIN_PLAINS</NewTerrainType>
		</TerrainChange>
	</TerrainChanges>
</Transform>
```

## 作業

### BuildInfo/PrereqOrTraits, ReplacedBuild, UnitsFromBuild, ImprovementInfo/ReplacedImprovement

- 値: `PrereqOrTraits` は `<TraitType>` のリスト。`ReplacedBuild`・`UnitsFromBuild`・`ReplacedImprovement` は名前（作業・ユニット・施設）。
- 固有の施設を作る方法です（道路などの作業も同じです）。
- **新規:** 施設と作業を足し、作業に `PrereqOrTraits` を書きます。どれか 1 つの志向を持つプレイヤーだけが作業できます。（文明に与えるには、`building-civ.md` の `UniqueBuilds` を使います。）
- **置換:** さらに作業に `ReplacedBuild`（例: `BUILD_FARM`）を書くと、その志向を持つプレイヤーには、元の作業が出なくなります。志向のない `ReplacedBuild` は、全員の作業を置き換えます。置き換える作業の前提技術が元より遅くても、元の作業は志向を持つ時点で消えます（固有ユニットと同じ考え方）。`ReplacedBuild` と `UnitsFromBuild` には、**そのファイルで先に書かれた作業**だけを書けます。
- `UnitsFromBuild`（例: `BUILD_FARM`）: その作業ができるユニットは、この作業もできます（労働者などの `Builds` を書き換えなくて済みます）。`ReplacedBuild` も同じです。
- `ReplacedImprovement`（施設の側）: 元の施設を対象にした、社会制度と志向の `ImprovementYieldChanges`、建物の `ImprovementFreeSpecialists` を、この施設も受けます。イベントの `ImprovementsRequired` と建物の `CityPrereqs/OrImprovements` では、元の施設として数えます。施設自身の数値（`TechYieldChanges` も）は引き継がないので、元の施設の項目を複製して書きます。1 段だけで、連鎖はしません。
- **作業の置換と施設の置換は別のタグです。** 作業の置換だけを書いても、元の施設の社会制度の効果は受けません。
- すでにあるタイルはそのままです。元の施設は残り（作業で上書きできる）、固有の施設を占領した相手も使えます（作り直しはできません）。志向を得た・失ったときも同じです。
- AI は、作業できるものから選びます。
- 志向の説明文に、固有の施設と、置き換えるものの行が出ます。施設の説明文には、置き換えるものと前提の志向が出ます。ゲーム中のユニット・技術・タイルの資源の説明文と技術ツリーは、操作中のプレイヤーの作業だけを出します。技術ツリーは、志向の組み合わせが変わると、開いたときに作り直します。
- Python: `CyPlayer.canBuildByTraits(iBuild)`、`CvBuildInfo.getNumPrereqOrTraits()`・`getPrereqOrTraits(i)`・`getReplacedBuild()`・`getUnitsFromBuild()`、`CvImprovementInfo.getReplacedImprovement()`。

```xml
<BuildInfo>
	<Type>BUILD_EXAMPLE_TERRACE</Type>
	<PrereqOrTraits>
		<TraitType>TRAIT_EXAMPLE</TraitType>
	</PrereqOrTraits>
	<ReplacedBuild>BUILD_FARM</ReplacedBuild>
	<UnitsFromBuild>BUILD_FARM</UnitsFromBuild>
</BuildInfo>
<ImprovementInfo>
	<Type>IMPROVEMENT_EXAMPLE_TERRACE</Type>
	<ReplacedImprovement>IMPROVEMENT_FARM</ReplacedImprovement>
</ImprovementInfo>
```

（ここに関係するタグだけを示しています。実際の Info には、元のゲームのほかのタグもすべて必要です。）

### BuildInfo/RiverEdge, RiverFeature, iMaxPlotRiverEdges

- 値: `RiverEdge` は方向（`DIRECTION_NORTH`・`DIRECTION_EAST`・`DIRECTION_SOUTH`・`DIRECTION_WEST`）、`RiverFeature` は地形の特徴（省略可）、`iMaxPlotRiverEdges` は int（0 は制限なし）。
- 川（運河）を掘る作業です。完成すると、労働者のいるタイルの `RiverEdge` の辺に川ができます。施設ではないので、農地などと両立します。
- **作業できる条件**（満たさない作業はボタンを出しません。前提技術がまだなら、ほかの作業と同じく灰色で出ます）:
  - 辺の両側が陸のタイルで、まだ川がない。
  - 両側とも作業するプレイヤーのチームの領土。
  - 辺の両端（角）のどちらかが、既存の川の辺か湖に接している（海は数えない）。
  - `iMaxPlotRiverEdges`: 掘ったあとに、両側のどちらのタイルも川の辺がこの数を超えない（自然の川も数える）。3 にすると、どのタイルも 1 辺は渡河なしで攻められます（都市を堀で囲めません。空き地を囲んでから都市を建てることもできません）。もともと自然の川で囲まれたタイルはそのままです。
- **流れの向き:** 湖のある角、なければ川が流れ出る（か海に達する）角、なければ川のある角に向かいます。両端とも同じなら、北か西の角です。
- `RiverFeature`（例: `FEATURE_FLOOD_PLAINS`）: 辺の両側のタイルのうち、そのチームの領土で、地形の特徴がなく、その特徴を置けるタイル（氾濫原なら平地の砂漠）に置きます。施設が両立しなくなるタイルには置きません。
- **掘ったあと:** 灌漑、近くの都市の真水の健康、交易網を更新します。渡河の攻撃の不利、川の商業、川を上る船（`Movement/bRiverNavigation`）も、自然の川と同じです。
- 4 方向は 4 つの作業として書きます。労働者に持たせるには `UnitsFromBuild`（例: `BUILD_ROAD`）、使える文明を絞るには `PrereqOrTraits` を使います。
- ボタンの説明に「この辺に川を掘る」と `RiverFeature` の行が出ます。志向の説明文は、4 方向をまとめて「（技術）で、労働者が自国の領土で川を掘れる（川か湖から）」の 1 行です。
- 作業の進み具合は辺ごとに 1 つです。南・東の辺の作業は、隣のタイルの北・西の作業として保存します（`RiverEdge` が反対向きで、`RiverFeature`・`iMaxPlotRiverEdges`・`iTime`・`PrereqTech` が同じ作業）。両側の労働者の作業が合算され、残りターン数にも両側の労働者が入ります。強制労働もそのまま効きます。既存のセーブで南・東の作業が途中だった分は 0 に戻ります。
- AI の労働者は、都市の改善のあと、道より前に掘ります。価値は辺の両側の都市圏のタイルで決まります。`RiverFeature` が置かれる場所、真水で農場を作れるようになる平地、真水を得る都市、川の産出（重みは食料 3・生産 2・商業 1、働いているタイルは 2 倍）です。川の商業だけの辺は掘りません。掘ると新しく掘れるようになる辺の価値の半分も足します（湖から伸ばすため）。
- Python: `CvBuildInfo.getRiverEdge()`・`getRiverFeature()`・`getMaxPlotRiverEdges()`、`CyPlot.isRiverEdge(iDirection)`。

```xml
<BuildInfo>
	<Type>BUILD_DIG_RIVER_NORTH</Type>
	<RiverEdge>DIRECTION_NORTH</RiverEdge>
	<RiverFeature>FEATURE_FLOOD_PLAINS</RiverFeature>
	<iMaxPlotRiverEdges>3</iMaxPlotRiverEdges>
	<UnitsFromBuild>BUILD_ROAD</UnitsFromBuild>
</BuildInfo>
```

### BuildInfo/bFromAdjacentPlot

- 値: boolean。
- 人間のプレイヤーは、作るタイル（ユニットのいるタイルか、隣の 8 タイル）を選んでから作業します。作業のボタンを押すと作れるタイルが緑になり、クリックすると始まります。右クリックなどで取りやめます。
- 選んだタイルは命令として同期し、セーブされます。AI（自動化した労働者も）は、これまでどおり自分のいるタイルで作業します。
- 通れないタイルに作る施設（`bMakesPassable`・`bTunnel`）向けです。人間の労働者は、この作業のためには通れないタイルに入らなくなります。
- ボタンの説明に 1 行出ます。

### BuildInfo/DisableTraits

- 値: `<TraitType>` のリスト。
- どれかの志向を持つプレイヤーは、その作業ができません（`PrereqOrTraits` のあとに判定します）。すでにあるタイルの施設は残り、使えます。AI も作りません。
- 志向の説明文に「作れない施設: …」、施設の説明文に「次の志向を持つと作れない: …」と出ます。
- Python: `CvBuildInfo.getNumDisableTraits()`・`getDisableTraits(i)`。

## 専門家

`SpecialistInfo` のいくつかのタグは、専門家 1 人につき、その専門家がいる都市に、建物の同名のタグと同じ効果を与えます。働かせている専門家と、無償の専門家（定住した偉人、建物の無償の専門家）の両方を数えます。聞かれたときに数えるので、セーブする値はなく、既存のセーブでも効きます。（定住した偉人を「都市に駐留する人物」として使うために作りました。）

### SpecialistInfo/iHappiness, iHealth

- 値: int（負なら不満・不衛生）。
- 専門家 1 人につき、その都市の幸福・衛生。
- 都市の幸福・不満・衛生・不衛生の内訳に「専門家により」の行、専門家の説明とペディアに行が出ます。

### SpecialistInfo/YieldModifiers, iMaintenanceModifier, iEspionageDefense, bNoUnhappiness, iGreatPeopleRateModifier, iDefense, iBombardDefense

- 値: `YieldModifiers` は `<iYield>` のリスト、`bNoUnhappiness` は boolean、そのほかは int（%）。
- 専門家 1 人につき、その都市に、建物の同名のタグと同じ効果を与えます。産出 %・維持費 %・諜報への防御 %・不満なし・偉人ポイント %・都市防御 %・砲撃への耐性 %。
- `iGreatPeopleRateModifier` は、ほかの補正と足し合わせます（-100 でも、ほかに +50 があれば -50%）。合計が -100% 未満なら 0 です。
- 専門家の説明文には、建物と同じ文が出ます。
- Python: `CvSpecialistInfo.getYieldModifier(i)`・`getMaintenanceModifier()`・`getEspionageDefense()`・`isNoUnhappiness()`・`getGreatPeopleRateModifier()`・`getDefense()`・`getBombardDefense()`。

### SpecialistInfo/FeatureHappinessChanges, ExtraSpecialistCommerces, bNoAnarchyDisorder

- `FeatureHappinessChanges`: 社会制度と同じ書式（`<FeatureType>`・`<iHappinessChange>`）。専門家 1 人につき、都市圏にあるその地形の特徴 1 つごとに幸福を与えます（地形の特徴の幸福の内訳に入ります）。
- `ExtraSpecialistCommerces`: `<iCommerce>` のリスト（金・研究・文化）。この都市の専門家（働かせている・無償の両方、自分を含む）1 人につき商業を与えます。都市の商業の内訳では、専門家の行に入ります。
- `bNoAnarchyDisorder`: boolean。持ち主が無政府状態でも、その都市は止まりません（食料・生産・商業・偉人ポイント）。占領による停止はそのままです。
- 説明文に、これらの行が出ます。
- Python: `CvSpecialistInfo.getFeatureHappinessChange(i)`・`getExtraSpecialistCommerce(i)`・`isNoAnarchyDisorder()`、`CyCity.isNoAnarchyDisorder()`。

### SpecialistInfo/CommerceModifiers, FreeSpecialistCounts

- 建物の同名のタグと同じ書式・効果（商業 %、無償の専門家）を、専門家 1 人につきその都市に与えます。
- `CommerceModifiers`: `<iCommerce>` のリスト（%）。都市の商業の内訳に「専門家により」の行が出ます。
- `FreeSpecialistCounts`: `<FreeSpecialistCount>`（`<SpecialistType>`・`<iFreeSpecialistCount>`）のリスト。建物の無償の専門家と同じものです。偉人ではないので、ユニットに戻せず、要人の殺害・誘拐の対象にもなりません。自分自身は指定できません。後に読み込まれる専門家は指定できます。
- Python: `CvSpecialistInfo.getCommerceModifier(i)`・`getFreeSpecialistCount(i)`。

### SpecialistInfo/bExclusiveSettle

- 値: boolean。
- このフラグを持つ専門家は、1 つの都市に 1 人までしか定住できません（同じ種類でも別の種類でも、フラグを持つ専門家がいる都市には加われません）。0 にすれば重ねて定住できます（XML で切り替えます）。
- 説明文に行が出ます。
- Python: `CvSpecialistInfo.isExclusiveSettle()`。

### SpecialistInfo/iDomesticGreatGeneralRateModifier

- 値: int（%）。
- 万里の長城（建物の同名のタグは自国の領土）の、1 都市圏版です。専門家 1 人につき、その都市の都市圏のタイルでの戦闘で得る大将軍ポイントが、この % だけ増えます。
- 判定するのは、戦闘したユニットのいるタイルです。領土かどうかは問いません。複数の都市圏に入るタイルでは、足し合わせます。
- Python: `CvSpecialistInfo.getDomesticGreatGeneralRateModifier()`。

```xml
<iHappiness>1</iHappiness>
<YieldModifiers>
	<iYield>0</iYield>
	<iYield>5</iYield>
	<iYield>0</iYield>
</YieldModifiers>
<bExclusiveSettle>1</bExclusiveSettle>
```

## 社会制度

### CivicInfo/ReplacedCivic

- 値: 社会制度の名前。
- 固有の社会制度の置換です。`PrereqOrTraits` と組み合わせて、志向を持つプレイヤーには、元の社会制度の代わりにこの社会制度を出します。元は、同じ区分で、**ファイル内で先に書かれた**社会制度です。
- **置換先を採用できるときだけ**元が消えます。置換先の技術がまだなら、元を採用できます。元を採用中に置換先が採用できるようになると、次のターンに無政府状態なしで切り替わります。初期の社会制度は、技術のいらない置換先があればそれから始まります。
- 建物の前提（`PrereqAndCivics`・`PrereqOrCivics`）、志向の条件、イベント、投票の前提では、置換先を元として数えます。
- 効果は引き継がないので、置換先に複製して書きます。
- AI の好みの社会制度と、国連で強制される社会制度は元のままです。
- 画面・技術ツリー・技術の説明は、プレイヤーが使える社会制度だけを出します。技術ツリーは、志向の組み合わせが変わると、開いたときに作り直します。これは固有ユニット・固有建造物・固有の施設のアイコンにも効きます。
- 志向の説明文に「固有の社会制度: X（Y の代わり）」、社会制度の説明文に置き換えるものが出ます。

```xml
<CivicInfo>
	<Type>CIVIC_EXAMPLE_LAW</Type>
	<PrereqOrTraits>
		<TraitType>TRAIT_EXAMPLE</TraitType>
	</PrereqOrTraits>
	<ReplacedCivic>CIVIC_DECENTRALIZATION</ReplacedCivic>
</CivicInfo>
```

### CivicInfo/DisableTraits

- 値: `<TraitType>` のリスト（`PrereqOrTraits` と同じ書式）。v2 で追加しました。
- どれかの志向を持つプレイヤーは、この社会制度を採用できません。`PrereqOrTraits`（持っていると採用できる）と対になります。社会制度の区分を 1 つに固定したいときは、その区分の残りの社会制度すべてに、その志向を書きます。
- 社会制度の画面では、採用できない社会制度として出ます。ただし、ほかの社会制度を置き換えるもの（`ReplacedCivic`）は画面に出ず、元の社会制度が出ます。技術を得たときの「○○を採用しますか？」のポップアップは、その社会制度には出ません。
- ゲーム中に志向を得たときは、次のターンの初めに、その区分で採用できる最初の社会制度に、無政府状態なしで変わります（採用できるものがなければそのまま）。ゲーム開始時の社会制度は止められません。
- 社会制度の説明文に「次の志向を持つと採用できない: …」（ペディアはすべての志向、ゲーム中は自分の志向だけ）、志向の説明文に「採用できない社会制度: 奴隷制」と出ます。
- v1.0 の、志向の側に書く `ForbiddenCivics` は v3 で削除しました。代わりにここに志向を書きます。
- Python: `CvCivicInfo.getNumDisableTraits()`、`getDisableTraits(i)`。

```xml
<!-- CIVIC_SLAVERY -->
<DisableTraits>
	<TraitType>TRAIT_EXAMPLE</TraitType>
</DisableTraits>
```

### CivicInfo/bNoForcedCivics

- 値: boolean。
- その社会制度を採用しているプレイヤーは、どの区分でも、社会制度の強制を受けません。
- 国連の決議で強制される区分でも、決議中の社会制度に切り替わらず、自由に変更できます。この社会制度自体は、その区分が強制されていても採用できます。革命の判定は新しい社会制度の組で見るので、この社会制度をやめる革命では、強制されている区分を同時に強制の社会制度にする必要があります。スパイの体制変革（任意の社会制度を強制する任務）は、対象にできません。スパイの任務の一覧に理由の行が出ます（社会制度を強制する任務が志向の条件で使える場合だけ）。国教の強制は対象外です。
- 説明文に行が出ます。
- Python: `CvCivicInfo.isNoForcedCivics()`、`CyPlayer.isNoForcedCivics()`・`isForcedCivicOption(eCivicOption)`、`CyGame.changeForceCivicCount(eCivic, iChange)`（決議と同じように強制します。検証用・シナリオ用）。

### CivicInfo/bClosedBorders, bHiddenTerritory

- 値: boolean。
- `bClosedBorders`: その社会制度を採用しているプレイヤーがいるチームの領土に、他のチームのユニットは、相互通行（国境開放）があっても入れません。入れるのは、戦争中の相手、常に不可視のユニット（スパイ・大スパイ）、国籍を隠したユニット（私掠船・昇進の `bHiddenNationality`）、蛮族、同じチーム・属国と宗主国です。昇進の `bRivalTerritory`（オランダの東インド会社の船など）や、ユニットの `bRivalTerritory` だけで不可視でないユニットは入れません。大商人・宣教師・重役も入れません。採用した時点で中にいる他国のユニットは、外に押し出します。自国のユニットが他国に入るのは変わりません。
- `bHiddenTerritory`: そのプレイヤーの毎ターンの処理で、そのプレイヤーのタイルのうち、他のチームに今見えていないものを、そのチームの未探索に戻します（持ち主・施設・道路・都市の表示も消えます）。対象外のチーム: 自分のチーム、属国と宗主国、蛮族、`bMapVisible` の技術（人工衛星）を持つチーム。交易網は明らかなタイルしか通らないので、他国との交易網・資源の取引が切れやすくなります。AI が狙う都市は探索済みの都市から選ぶので、攻められにくくなります。探検の報酬（`ExplorationRewards`）は、明らかになり直したタイルも数えます。
- 説明文に、それぞれ行が出ます。
- Python: `CvCivicInfo.isClosedBorders()`・`isHiddenTerritory()`。

```xml
<bClosedBorders>1</bClosedBorders>
<bHiddenTerritory>1</bHiddenTerritory>
```

### CivicInfo/FoodProduction（v3）

- 採用している間、余った食料も、ユニット・建物・世界遺産・国家遺産・プロジェクトのうち書いたものの生産に加わります。志向の同名タグと同じ書き方です（[trait-rules.md](trait-rules.md)）。

## 資源

### BonusInfo/PrereqOrTraits

- 値: `<TraitType>` のリスト。
- 固有資源です（FFH2 の特別な文明の真珠に近いもの）。その志向を持つプレイヤーのいないチームには、資源が見えず、産出もなく、資源としても得られません。（FFH2 は研究できない技術を `TechReveal` にしますが、開始時代より前の技術は全員に与えられるので、この Mod は公開の判定に志向を足しました。）
- **取引はできる**ので、持つ文明の輸出品になります。
- **地図に置くとき:** ゲームに登場する文明・指導者の志向の資源だけを置きます（資源を置くときに判定するので、再生成にも効きます。ランダムの枠があれば置きます）。ゲームが始まった時点で、志向を持つプレイヤーが生きていない資源は地図から取り除きます（ランダムの枠で置かれ、別の文明に決まった場合。シナリオの地図を除く）。あとから志向を持つプレイヤーが現れたとき（帝国の分裂、`FreeTraits`）は、地図にまだなければターンの終わりに置きます（シナリオの地図を除く）。
- 他の資源の枠を奪わないよう、`iPlacementOrder` を元のゲームの最大の 6 より大きくしてください。
- マップスクリプトが `addBonuses` を丸ごと置き換える場合は、この判定を通りません。
- 説明文に志向の行が出ます。

```xml
<PrereqOrTraits>
	<TraitType>TRAIT_EXAMPLE</TraitType>
</PrereqOrTraits>
```

### BonusInfo: bModifierPerBonus, YieldModifiers, CommerceModifiers, iGreatPeopleRateModifier, iMaintenanceModifier, FreePromotion, iHealChange, iHealChangeEnemy, iDiscoverRandModifier

- FFH2 のマナ資源の効果です（FFH2 と同じ名前。FFH2 の `iResearchModifier` は、建物と同じ名前の `YieldModifiers` / `CommerceModifiers` に一般化しました。FFH2 の `iBadAttitude`・`DamageType`・`iMutateChance` は入れていません）。
- **都市への効果**（その資源を持つ都市ごと）:

| タグ | 値 | 意味 |
|---|---|---|
| `YieldModifiers` | `<iYield>` のリスト（%） | 都市の産出。 |
| `CommerceModifiers` | `<iCommerce>` のリスト（%） | 都市の商業。 |
| `iGreatPeopleRateModifier` | int（%） | 都市の偉人ポイント。 |
| `iMaintenanceModifier` | int（%） | 都市の維持費。 |
| `FreePromotion` | 昇進 | その都市で作ったユニットが昇進を得る（建物の `FreePromotion` と同じ。持つ数によらず 1 回）。 |

  都市画面の産出の内訳には資源の補正が「資源により」の行で出ます。商業と偉人ポイントにも「資源により」の行があります。維持費は、維持費のマウスオーバーの合計の % に入ります。
- **プレイヤーへの効果**（FFH2 と同じく、首都が持つ資源で判定します。首都がなければ 0）:

| タグ | 値 | 意味 |
|---|---|---|
| `iHealChange` | int | 自国の領土でのユニットの回復（% / ターン）。 |
| `iHealChangeEnemy` | int | 自国の領土にいる敵のユニットの回復（マイナスで遅くする）。 |
| `iDiscoverRandModifier` | int（%） | 施設で資源が見つかる確率。+100 で確率 2 倍。 |

- `bModifierPerBonus`（**累積**）: その資源の効果を、都市が使える数（交易網の中の数。輸入・企業が生む分も含む）の回数だけ数えます。対象は、幸福・衛生、上の都市・プレイヤーの効果、建物の `BonusHappinessChanges` / `BonusHealthChanges` / `BonusYieldModifiers`・電力です（`FreePromotion` は 1 回のまま）。`building-civ.md` の建物の成長のタグ（`BonusCommerceChanges` など）は累積しません。
- **既存のセーブで資源に `bModifierPerBonus` を付けると、数がずれます**（新しいゲームで確かめてください）。
- 資源の説明文（ペディアとマウスオーバー）に効果が出ます。
- Python: `CvBonusInfo` の同名の関数、`CyPlayer.getBonusHealChange()`・`getBonusHealChangeEnemy()`・`getBonusDiscoverRandModifier()`。

```xml
<bModifierPerBonus>1</bModifierPerBonus>
<YieldModifiers>
	<iYield>0</iYield>
	<iYield>5</iYield>
	<iYield>0</iYield>
</YieldModifiers>
<iHealChange>5</iHealChange>
```

### BonusInfo/Wander

- 値: `iTurns`・`iRange`・`SettleBonus`・`bStopTerritory`・`bStopUnit`・`bStopImprovement` を持つノード（すべて省略可）。移動する資源です（モンゴルの名馬のようなもの）。
- 毎ターンの終わりに、まず止まる条件を見て、満たしていなければ移動します。移動するのは、ゲームのターン数が `iTurns` で割り切れるターンです（資源はすべて同じターンに動きます）。
- **移動先:** 同じ地域の `iRange` タイル以内で、その資源を置けるタイル（地形・平地・丘陵・緯度・`iMinAreaSize` は配置と同じ判定）から、全員のコンピューターで同期した乱数で 1 つ選びます。候補がなければ動きません。陸か海かのフラグはありません（同じ地域で決まります）。移動した直後にも、止まる条件を見ます。
- **止まる条件**（どれかを満たせば止まる）:
  - `bStopTerritory`: その資源が見える文明の文化圏の中にある。
  - `bStopUnit`: その資源が見える文明のユニットが、ターンの終わりに同じタイルにいる（通り抜けは数えない）。
  - `bStopImprovement`: その資源を有効にする施設がタイルにある。
- 「見える」は、ふつうの判定と同じです（`PrereqOrTraits` の志向と `TechReveal`。志向の `Reveal/Bonuses` も効きます）。
- 止まった資源は `SettleBonus` に変わり、それまでその資源が見えていたプレイヤーにメッセージが出ます。変わった先は普通の資源なので、文化圏の外で変わればほかの文明も国境で覆って取れます。`SettleBonus` が `NONE` なら変わらず、条件を満たしている間だけ動きません。
- `SettleBonus` を持つ資源は使い切りで、置き直しません（ゲームの途中で志向を持つプレイヤーが現れても置かれません）。`SettleBonus` には、ファイルの中でこの資源より**前**にある資源を書きます。
- 資源の説明文（ペディアとマウスオーバー）に、移動・変化・条件の行が出ます。
- AI のコードはありません（国境が広がれば止まります）。
- Python: `CvBonusInfo` の、頭に `Wander` が付く関数（`getWanderTurns()`・`getWanderRange()`・`getWanderSettleBonus()`・`isWanderStop...()`）。

```xml
<Wander>
	<iTurns>5</iTurns>
	<iRange>3</iRange>
	<SettleBonus>BONUS_HORSE</SettleBonus>
	<bStopTerritory>1</bStopTerritory>
	<bStopUnit>1</bStopUnit>
</Wander>
```

## 技術

### TechInfo/DisableTraits

- 値: `<TraitType>` のリスト。
- どれかの志向を持つプレイヤーのチームでは、その技術は存在しないものとして扱います。研究・交換・窃盗・小屋などで得られず、後の技術の前提にもなりません（`AndPreReqs` からは外し、`OrPreReqs` では無いものとします）。その技術を前提とするユニットや建物などは、作れないままです。
- すでに持っていた技術は失いません。チーム単位なので、同じチームのほかのプレイヤーも研究できません。
- 技術の説明文と志向の説明文の両方に出ます。
- Python: `CvTechInfo.getNumDisableTraits()`・`getDisableTraits(i)`。

## 社会制度・建物・技術が与える志向

### CivicInfo/FreeTraits（`BuildingInfo`・`TechInfo` にも同名タグ）

- 値: `<TraitType>` のリスト（`PrereqOrTraits` と同じ書式）。
- その志向を、社会制度は採用している間、建物は陳腐化していないものをどこかの都市に持つ間（建物 1 つにつき 1 回分）、技術はチームが持つ間、持ちます。
- 志向の効果はすべて使えます。たとえば、不思議の `FreeTraits` に陳腐化を無視する志向を書けば、その不思議がある間だけ城が陳腐化しません。建物が与えた志向で別の建物が陳腐化しなくなり、その建物がまた志向を与える、という連鎖も処理します（変化がなくなるまで繰り返します）。建物の志向は、陳腐化したとき・都市が奪われたときも外れます。
- 技術は、チームの全プレイヤーに志向を与えます（元のゲームの技術の労働者速度などと同じ）。
- 説明文に「次の志向を得る: 金融志向」と出ます（志向名はリンク）。3 つで共通です。
- 既存のセーブに、すでに持っている社会制度・建物・技術へ `FreeTraits` を足しても反映されません（得たときに数えるため）。
- ゲーム中に表示する「今の志向」（国旗の説明、勝利条件の画面の設定、他の指導者の説明）は、こうして得た志向も含みます。文明の夜明けの画面とペディアは、指導者・文明の志向のままです。
- Python: `CyGameTextMgr().parsePlayerLeaderTraits(iPlayer, bDawnOfMan)` が、今の志向の説明文を返します。

```xml
<FreeTraits>
	<TraitType>TRAIT_FINANCIAL</TraitType>
</FreeTraits>
```

## イベントのトリガー・生産の種類・プロジェクト

### EventTriggerInfo/PrereqOrTraits

- 値: `<TraitType>` のリスト。
- どれか 1 つの志向を持つプレイヤーにだけ起きるイベントです。新しいトリガーとイベントを足す方式で、既存のイベントの置き換えはありません。
- 説明文には出ません。
- Python: `CvEventTriggerInfo.getNumPrereqOrTraits()`・`getPrereqOrTraits(i)`。

### EventTriggerInfo/bNoIgnore

- 値: boolean。
- このトリガーには、志向の `Events/bIgnore` の選択肢が出ません。`bIgnore` を持つ AI も無視せず、`Events/bAvoidBad` でも外されません。連続イベント（物語）が途中で止まらないようにするためのタグです。
- このトリガーで選んだ選択肢（と、それが `EventTimes` で予約したつなぎ）は、選んだ記録がずっと残ります。BtS では、クエストでない選択肢の記録は 2 ターンを過ぎると消えるので、`bNoIgnore` のない段では数ターン後の続きを条件にできません。
- 説明文には出ません。Python には出していません。
- **連続イベントの作り方**（BtS のタグで作れます）:
  - 2 段目からのトリガーに、`PrereqEvents`（書いた選択肢を全部選んでいると起きる）と `iWeight` -1（条件がそろうとすぐ起きる）を書きます。
  - 前の段のどの選択肢にも、効果のない「つなぎ」の選択肢を `EventTimes` で付けます。数ターン後（ゲームの速度で伸びる）にウィンドウなしで適用され、次の段の条件になります。どれを選んでも次の段へ進めます。次の段のウィンドウは、つなぎの 1 ターン後に出ます。
  - 選択肢の `PythonCanDo` に `canDoUnchosen` を書くと、ほかの段で同じ物を選んでいたら選べません（灰色で残ります）。同じ物は、種類の名前から末尾の番号を除いたものです（`EVENT_X_WISH_GOLD_1`・`_2`・`_3` は 3 段にある 1 つの願い）。
  - イベントの Python の関数は `EntryPoints\CvRandomEventInterface.py` に書きます（ほかのファイルからは引けません）。

### ProcessInfo/PrereqOrTraits

- 値: `<TraitType>` のリスト。
- 生産の種類（富・研究など）の固有版です。どれかの志向を持つプレイヤーだけが、都市で選べます（省略で誰でも）。選べない文明でのゲーム中は、技術の説明と技術ツリーに出ません（v3）。
- `CIV4ProcessInfo.xml` は Warlords(J) のものです（BtS(J) にはありません）。
- `TechPrereq` を `NONE` にすると、技術なしで選べます（元のゲームは `NONE` を考えていません）。
- 元のゲームには諜報ポイントの生産がありませんが、`ProductionToCommerceModifiers` の 4 つ目（諜報）に値を書いた生産の種類を足せば、ハンマーを諜報ポイントに変えられます。
- 志向の説明文に「固有の生産: 諜報（[生産]の100%を[諜報]に変換）」と出ます。

```xml
<ProcessInfo>
	<Type>PROCESS_EXAMPLE_ESPIONAGE</Type>
	<TechPrereq>NONE</TechPrereq>
	<PrereqOrTraits>
		<TraitType>TRAIT_EXAMPLE</TraitType>
	</PrereqOrTraits>
	<ProductionToCommerceModifiers>
		<iProductionToCommerceModifier>0</iProductionToCommerceModifier>
		<iProductionToCommerceModifier>0</iProductionToCommerceModifier>
		<iProductionToCommerceModifier>0</iProductionToCommerceModifier>
		<iProductionToCommerceModifier>100</iProductionToCommerceModifier>
	</ProductionToCommerceModifiers>
</ProcessInfo>
```

### ProcessInfo/ProductionTransfer（v3）

- 値: `<iPercent>`（整数）、`<TechPercents>`（`<TechPercent>` のリスト。それぞれに `TechType` と `iPercent`）、`<bTradeNetwork>`（boolean）。省略可。
- 「富」や「研究」のように都市で選ぶ生産で、都市の生産力を**自分のほかの都市へ送ります**。`iPercent` は、送る都市の生産力のうち届く % です。`TechPercents` の技術を得ると、その % に変わります（足し算ではなく、持っている技術の中でいちばん高い値）。続けている都市の生産と送り先は、そのまま引き継がれます。`bTradeNetwork` を 1 にすると、同じ交易網でつながった都市へだけ送れます。
- 届いた生産力は、受け取る都市の生産の補正（鍛冶場の +25% など）の後に足すので、補正が二重に掛かりません。ユニット・建造物・プロジェクトのどれにも使えます。
- 富・研究などを作っている都市（この生産をしている都市も）は受け取れません。受け取れる都市が 1 つもなければ、この生産は選べません。
- **送り先:** プレイヤーがこの生産を選ぶと、送り先の都市を選ぶポップアップが出ます（都市ごとに、作っている物、残りのターン数、受け取り中の量が並びます）。もう一度クリックすると選び直せます。選ばないときや、送り先が受け取れなくなったときは、世界遺産やプロジェクトを作っている都市などへ自動で送ります。AI は毎ターン選び直します。
- 生産の説明、`TechPercents` の技術の説明、都市の表示の生産の名前（「ルール工業地帯（ベルリンへ）」）、受け取る都市の生産の内訳、固有の生産を持つ志向の説明文に出ます。
- Python: `CyCity.getProductionTargetID()`・`getReceivedProduction()`、`CyPlayer.getProductionTransferPercent(iProcess)`、`CvProcessInfo.getProductionTransferPercent()`・`getProductionTransferTechPercent(iTech)`・`isProductionTransferTradeNetwork()`。

```xml
<ProcessInfo>
	<Type>PROCESS_EXAMPLE_FREIGHT</Type>
	<TechPrereq>TECH_STEEL</TechPrereq>
	<ProductionToCommerceModifiers>
		<iProductionToCommerceModifier>0</iProductionToCommerceModifier>
		<iProductionToCommerceModifier>0</iProductionToCommerceModifier>
		<iProductionToCommerceModifier>0</iProductionToCommerceModifier>
	</ProductionToCommerceModifiers>
	<ProductionTransfer>
		<iPercent>50</iPercent>
		<TechPercents>
			<TechPercent>
				<TechType>TECH_RAILROAD</TechType>
				<iPercent>100</iPercent>
			</TechPercent>
		</TechPercents>
		<bTradeNetwork>1</bTradeNetwork>
	</ProductionTransfer>
</ProcessInfo>
```

### ProjectInfo/PrereqOrTechs, PrereqOrTraits

- 値: `<TechType>` と `<TraitType>` のリスト。
- `PrereqOrTechs`: チームが**どれか 1 つ**の技術を持てば作れます（`TechPrereq` もあれば、それも必要。`NONE` にすれば OR だけ）。
- `PrereqOrTraits`: どれかの志向を持つプレイヤーだけが作れます（省略で誰でも）。
- 技術の説明文の「プロジェクトを作れる」と技術ツリーは、OR の技術でも出ます。プロジェクトの説明文には、満たしていないとき「必要: 光学 または 紙」「必要: 〜志向」と出ます。志向の説明文に「固有プロジェクト: X」と出ます。
- Python: `CvProjectInfo.getNumPrereqOrTechs()`・`getPrereqOrTechs(i)`・`getNumPrereqOrTraits()`・`getPrereqOrTraits(i)`。

```xml
<PrereqOrTechs>
	<TechType>TECH_OPTICS</TechType>
	<TechType>TECH_PAPER</TechType>
</PrereqOrTechs>
<PrereqOrTraits>
	<TraitType>TRAIT_EXAMPLE</TraitType>
</PrereqOrTraits>
```

### ProjectInfo/bPrereqHolyCity

- 値: 真偽（v3）。
- どれかの宗教の聖都だけが作れます。ほかの都市の生産の一覧には出ません。
- 説明文に「宗教の聖都が必要」と出ます。
- Python: `CvProjectInfo.isPrereqHolyCity()`。

### ProjectInfo/iStockPerEra

- 値: 整数（v3）。省略すると 0 で、制限はありません。
- 各プレイヤーが作れる回数が、時代ごとにこの数だけたまります。使わなかった分は次の時代に持ち越します。開始時代の分もあるので、1 なら、古代から始めて古典時代に入ったときに 2 回分です。
- 残りがなくなると生産の一覧から消え、次の時代に入るとまた出ます。残りが 2 以上なら、複数の都市で同時に作れます。
- `iMaxTeamInstances` と `iMaxGlobalInstances` は -1 にし、使える文明は `PrereqOrTraits` で絞ります。
- 説明文に「1つの時代につき1回分たまり、使わなかった分は持ち越す」と出ます。都市の生産の一覧では、残りの回数も出ます。
- Python: `CvProjectInfo.getStockPerEra()`、`CyPlayer.getProjectStock(eProject)`・`getProjectsCreated(eProject)`（作った数）。

### ProjectInfo/iCostGrowthPercent

- 値: 整数（%。v3）。
- そのプレイヤーが 1 回作るたびに、次のコストがこの割合だけ増えます（複利）。50 で `iCost` が 200 なら、200・300・450・675…となります。ユニットの同じ名前のタグと同じ計算です。
- 説明文に「作るたびに生産コストが 50% ずつ増える（複利）」と出ます。
- Python: `CvProjectInfo.getCostGrowthPercent()`。

### ProjectInfo/RelocateDirection

- 値: `DIRECTION_NORTH`〜`DIRECTION_NORTHWEST`。省略すると普通のプロジェクトです。
- 完成すると、作った都市がその方向へ 1 タイル移ります（志向の `RelocateWaterRanges` があれば、水を越えた先の陸へ）。同じ都市のまま座標が変わるので、人口・食料・文化・建造物・定住した偉人などは、すべて残ります。
- **移れる条件:** 陸のタイルで、見えている敵がいなくて、都市を建てられること（都市間の距離は、志向の `iMinCityRangeChange` も含みます）。満たさない方向は、生産の一覧に出ません。
- 都市にいた自分のチームのユニットは、一緒に移ります。船は、移転先が海に面していなければ、近くの海へ出ます。元の場所は廃墟になりません。
- 移動を生産している都市を選ぶと、移転先と移転先の都市圏が緑で表示されます。
- 何度も作れるようにするには `iMaxTeamInstances` と `iMaxGlobalInstances` を -1 にし、使える文明は `PrereqOrTraits` で絞ります。
- プロジェクトのふつうの処理（完成の通知、チームのプロジェクト数）はありません。志向のフック `PyOnProjectBuilt` は呼びます。
- AI も、今の位置より明らかに良い方向があれば使います。人間の都市の自動生産は選びません。
- Python: `CvProjectInfo.getRelocateDirection()`、`CyCity.canRelocate(eDirection)`・`relocate(eDirection)`（全員のコンピューターで呼んでください）。

```xml
<ProjectInfo>
	<Type>PROJECT_EXAMPLE_MOVE_NORTH</Type>
	<PrereqOrTraits>
		<TraitType>TRAIT_EXAMPLE</TraitType>
	</PrereqOrTraits>
	<iMaxGlobalInstances>-1</iMaxGlobalInstances>
	<iMaxTeamInstances>-1</iMaxTeamInstances>
	<RelocateDirection>DIRECTION_NORTH</RelocateDirection>
</ProjectInfo>
```

## 技術・社会制度・ユニットのフック

志向のフックと同じ Python の式です（`trait-hooks.md` を参照）。`EntryPoints\CvHookInterface.py` が評価します。そのファイルの先頭に、フックごとの呼ばれる時点・使える名前・サンプルがまとめてあります。`CvHookUtils.py` の共通関数が呼べます。ワールドビルダーでは呼ばれません。説明文にはフックの効果が出ないので、`Help` に書きます。

| フック | 呼ばれるとき | 名前 |
|---|---|---|
| `TechInfo/PyOnDiscovered` | チームが技術を得たとき（研究・交換・小屋など）、チームの各プレイヤーに 1 回、技術の効果の後。ゲーム開始時の技術では呼ばない。 | `pPlayer`, `eTech`, `bFirst`（そのチームが最初に持ったなら 1。元のゲームの `bFirst` かつ持つチームが 1 つだけ。交換では 0） |
| `CivicInfo/PyOnAdopt`, `PyOnRevoke` | 社会制度を採用した / やめたとき（やめるほうが先）。ゲーム開始時の社会制度では呼ばない。 | `pPlayer`, `eCivic` |
| `CivicInfo/PyOnBeginTurn` | 採用している間、持ち主のターンごと。 | `pPlayer`, `eCivic` |
| `UnitInfo` の `PyOnCreated`・`PyOnDeath`・`PyOnMove` など 13 個 | その種類のユニットに出来事が起きたとき。 | [actions.md の表](actions.md#ユニットと昇進の出来事)を参照 |

```xml
<PyOnDiscovered>gainGold(pPlayer, 50)</PyOnDiscovered>
<PyOnAdopt>gainTraitForTurns(pPlayer, 'TRAIT_EXAMPLE', 10)</PyOnAdopt>
<PyOnCreated>addPromotion(pUnit, 'PROMOTION_COMBAT1')</PyOnCreated>
```
