# 志向のタグ（領土・地形）

この Mod が `CIV4TraitInfos.xml` の `TraitInfo` に足したタグ（Schema は `CIV4CivilizationsSchema.xml`）のうち、地形・地形の特徴・都市・国境・移動・蛮族・資源の発見に関するもの。すべて省略できる。省略すると 0・偽・空のリストになる。タグは Schema の順序で書く。志向の章に共通する規則（志向の値は合計される、`<iYield>` と `<iCommerce>` の順序）は `trait-economy.md` と同じ。

いくつかのノードは、ほかの章と共有している。`Borders`（`trait-military.md` にもある）、`Conquest`（`trait-military.md`・`trait-economy.md` にもある）、`StartBias`（`building-civ.md` にもある）、`FeatureEffects/YieldChangeList`（`trait-economy.md`）。

## 地域区分

いくつかのタグは、この Mod の**地域**を使う。地域は、陸地と、外洋でない水タイル（沿岸・湖）を、8 方向につないだまとまり。境界は外洋と、通れない水タイル（極地の氷）。初期の船（ガレー船など）は外洋に入れないので、別の地域は、外洋船がないと渡れない場所になる。浅い海でつながった島々は 1 つの地域。本体の大陸（`CvArea`。島ごとに別）とは別物。

- 陸地が `REGION_MIN_LAND_PLOTS`（`GlobalDefinesAlt.xml`、10）未満の地域は、いちばん近い大きな地域にまとめる。
- 地域はゲーム開始時に 1 回計算してセーブするので、あとで地形が変わっても動かない。
- **新世界**: ゲーム開始時に、どのプレイヤー（蛮族以外）も開始しない地域。
- **本国**: プレイヤーの首都の地域（首都がなければ開始地点の地域）。遷都すると本国も移る。**海外**は、本国以外のすべての地域。
- **遠い場所**: 首都からの距離が、マップの最大距離の `REGION_DISTANT_PERCENT`%（`GlobalDefinesAlt.xml`、30）以上のタイル。地域は使わず、外洋も含む。
- 外洋と通れない水タイルは、どの地域にも属さないので、新世界・海外にもならない。
- ペディアの概念「地域区分」に説明がある。地球儀ビューに「地域」のレイヤーがあり、タイルの説明に「新世界」「海外」「首都から遠い」が出る。
- Python: `CyPlot.getRegion()`、`isNewWorld()`、`isOverseas(ePlayer)`、`isDistant(ePlayer)`、`CyMap.getNumRegions()`、`isRegionNewWorld(i)`。

### TraitInfo/Regions

4 つのタグを持つノード。

| タグ | 値 | 意味 |
|---|---|---|
| `iNewWorldCityPopulation` | 整数 | 新世界に建てた都市の人口 +N。 |
| `iOverseasCityPopulation` | 整数 | 海外（本国以外）に建てた都市の人口 +N。 |
| `iOverseasMaintenanceModifier` | 整数（%） | 海外の都市の維持費。距離・都市数・植民地・企業の維持費すべてにかかる。 |
| `iDistantTradeRouteModifier` | 整数（%） | 遠く離れた都市との交易路の収入。交易路の 2 つの都市の距離が、マップの最大距離の `REGION_DISTANT_PERCENT`% 以上のとき。首都は関係ない。自国の都市にも外国の都市にも効く。 |

- 人口は、都市を建設したときだけ足される（`iNewCityPopulation` と合計する）。最初の都市は首都なので、海外にならない。
- 都市画面の維持費の説明に海外の維持費の行が出て、交易路の説明に遠い交易路の行が出る。遷都すると海外かどうかが変わり、維持費が計算し直される。
- 本体の植民地の維持費（首都と別の陸塊）はそのまま。

```xml
<Regions>
	<iNewWorldCityPopulation>1</iNewWorldCityPopulation>
	<iOverseasMaintenanceModifier>-25</iOverseasMaintenanceModifier>
	<iDistantTradeRouteModifier>50</iDistantTradeRouteModifier>
</Regions>
```

### TraitInfo/ExplorationRewards

- 値: `<ExplorationReward>`（`<ExplorePlotType>`、`<CommerceType>`、`<iPercent>`）のリスト。省略できる。
- 探検の報酬。ターン中にチームに初めて明らかになったタイルを種類ごとに数え、プレイヤーのターンの終わりに、枚数 × `iPercent` ÷ 100 の商業を与える。種類と商業の組ごとに、全志向の `iPercent` を合計する。1 未満の端数は次のターンに持ち越す。`iPercent` が 0 以下の行は無視する。
- 種類（`ExplorePlotType`）:

| 種類 | タイル |
|---|---|
| `EXPLORE_PLOT_WATER` | 水タイルすべて（外洋・沿岸・湖）。 |
| `EXPLORE_PLOT_HOME` | 本国の陸地。 |
| `EXPLORE_PLOT_OVERSEAS_OLD_WORLD` | 海外で新世界でない陸地。 |
| `EXPLORE_PLOT_OVERSEAS_NEW_WORLD` | 海外で新世界の陸地。 |

- 本国が優先するので、首都が新世界にあればその地域は本国になる（海で開始する文明で起こりやすい）。種類はタイルが明らかになった時点で決める。
- 報酬: 金は国庫に入る。研究は研究中の技術に入る（なければ溢れた研究に入る。使うときに研究の補正がかかるので、補正を割って入れる）。文化は首都に入る。諜報は、ほかのプレイヤーへ、いつもの比重で分ける（諜報なしのオプションでは文化になる）。
- 最初の都市を建てる前の報酬も失われない。研究は貯まり、最初の都市を建てると使われる。文化は、首都ができるまで持ち越す（v1.0 では、首都のない間の文化は失われた）。
- ほかの文明と接触する前の諜報は、元のゲームの諜報と同じく失われ、メッセージにも出ない。志向の `bStockEspionageBeforeContact` があれば、最初の接触まで貯まる（[trait-diplomacy.md](trait-diplomacy.md)）。
- 人間には、「探検の報酬: +3 金」のメッセージが 1 行出る。最初の都市を建てる前は、研究の蓄えの合計も出る。
- **数えないもの**: ゲーム開始前（開始時の視界）、ほかのチームから得たタイル（地図の取引・永久同盟の合流・植民地の独立）、地形だけ（技術の `bMapVisible`、Advanced Start で買う視界）、Advanced Start 中のプレイヤー。
- 部族集落の地図と国境の拡大は数える（国境の拡大はターンの切り替え中に起きるので、次のターンの分）。
- カウンタは志向に関係なく全プレイヤーが持ち、セーブされる。
- 説明文は報酬ごとに 1 行（たとえば「ターン中に明らかにした水タイル（海・湖）10 枚ごとに +1 金」。`iPercent` が 100 の約数なら「N 枚ごとに +1」、それ以外は「1 枚ごとに +2.5」）。最後に、数えないもの・持ち越し・概念「地域区分」へのリンクの注釈が 1 行出る。
- Python: `CvTraitInfo.getNumExplorationRewards()`、`getExplorationRewardPlotType(i)`、`getExplorationRewardCommerceType(i)`、`getExplorationRewardPercent(i)`、`getExplorationRewardPercentFor(ePlotType, eCommerce)`、`CyPlayer.getExploredPlotCount(ePlotType)`。

志向の `bOverseasByLandmass`（真偽。`TraitInfo` の直下で `ExplorationRewards` の後。v3）を 1 にすると、探検の報酬では、首都と陸続きでない陸地も海外（旧世界）に数えます。群島のように、浅い海で島がつながる地図向けです。Python は `CvTraitInfo.isOverseasByLandmass()`。

```xml
<ExplorationRewards>
	<ExplorationReward>
		<ExplorePlotType>EXPLORE_PLOT_WATER</ExplorePlotType>
		<CommerceType>COMMERCE_GOLD</CommerceType>
		<iPercent>10</iPercent>
	</ExplorationReward>
</ExplorationRewards>
```

## 地形の特徴

### TraitInfo/FeatureEffects

地形の特徴の効果を持つノード。`YieldChangeList` は `trait-economy.md`。下のリストはどれも、`<FeatureType>` と数値を持つ項目の並び。すべての志向の値は合計される。

| タグ | 項目 | 意味 |
|---|---|---|
| `ProductionChanges` | `<FeatureProductionChange>`: `<iProductionChange>` | その特徴を労働者が取り除いたとき（伐採）に得る生産力。都市からの距離による減少の後、`iFeatureProductionModifier`・ゲーム速度・都市の人口の補正の前に足す。生産力を受け取る都市の持ち主の志向で判定する。ジャングルの伐採でも生産力が出る（本体は出ない）。 |
| `GrowthChanges` | `<FeatureGrowthChange>`: `<iGrowthChange>` | 地形の特徴が広がる確率（本体の `iGrowth` と同じ 1/10000 単位。隣接する同じ特徴のタイル 1 つにつき足す。本体は、森が 8、ジャングルが 16）。タイルの持ち主の志向で判定するので、**領土内だけ**。本体で広がらない特徴（氾濫原など）も広がるようになるが、置ける場所だけ。ゲーム速度の補正もかかる。 |
| `HealthChanges` | `<FeatureHealthChange>`: `<iHealthPercent>` | 都市圏のその特徴の健康。本体の `iHealthPercent`（1/100 単位。森 +50、ジャングル -25、氾濫原 -40、死の灰 -50）に足す。足した結果が正なら健康、負なら不衛生として数える（ジャングルに +25 で 0、+50 で森と同じ +0.25）。都市の持ち主の志向で判定する。 |
| `HealChanges` | `<FeatureHealChange>`: `<iHealChange>` | その特徴のあるタイルにいるユニットの回復（%）。どの領土でも効く。 |
| `Maintain` | `<MaintainFeature>`: `<bMaintain>` | 下を参照。 |
| `Routes` | `<FeatureRoute>`: `<RouteType>` | 下を参照。 |
| `Conversions` | `<FeatureConversion>`: `<ConvertFeatureType>`、`<iConversionChance>` | 下を参照。 |

- 説明文は行ごとに出る（たとえば「ジャングルの伐採で得る生産力 +30」）。確率と健康は小数で出る。
- Python: `CvTraitInfo` と `CyPlayer` の `getFeatureProductionChange(eFeature)`、`getFeatureGrowthChange(eFeature)`、`getFeatureHealthChange(eFeature)`。`CvTraitInfo.getFeatureHealChange(eFeature)`。

```xml
<FeatureEffects>
	<ProductionChanges>
		<FeatureProductionChange>
			<FeatureType>FEATURE_JUNGLE</FeatureType>
			<iProductionChange>30</iProductionChange>
		</FeatureProductionChange>
	</ProductionChanges>
	<HealthChanges>
		<FeatureHealthChange>
			<FeatureType>FEATURE_JUNGLE</FeatureType>
			<iHealthPercent>25</iHealthPercent>
		</FeatureHealthChange>
	</HealthChanges>
</FeatureEffects>
```

### FeatureEffects/Maintain

- 自国の領土では、施設を作る作業をしても、その地形の特徴（森・ジャングルなど）が消えず、施設の下に残る。誰の志向かは、タイルの持ち主で決まる（FFH2 と同じ）。FFH2 の文明の同名タグと同じ書式。
- 誰の領土でもないタイルと、施設のない作業（伐採だけ）では、今までどおり消える。
- 残すときは、特徴を取り除く時間を足さず（FFH2 は足す）、伐採の生産は入らず、取り除くための技術（青銅器など）も要らない（FFH2 と同じ）。
- 産出は特徴の分も足され、健康（森 +0.5・ジャングル -0.25）も残る。
- 作業ボタンの説明は「森は残ります」になり、産出の予測も特徴を残した値になる。
- アドバンスドスタートで施設を置いても、特徴は消えない。
- AI の作業の判断は変えていない。
- 説明文は「施設を作っても残る: 森、ジャングル」。

```xml
<Maintain>
	<MaintainFeature>
		<FeatureType>FEATURE_FOREST</FeatureType>
		<bMaintain>1</bMaintain>
	</MaintainFeature>
</Maintain>
```

### FeatureEffects/Routes

- 自国の領土では、その地形の特徴のタイルを、道路がなくても `RouteType` の道として扱う（たとえば、領土の森・ジャングルを道路として扱う）。
- **移動**: 同じチームのユニット（労働者・開拓者を含む）だけが、道のコストで移動できる。本物の道路もあれば、良い方を使う。川を渡るときは、本物の道路と同じく橋梁建設が必要。本物の道路と違い、ほかのチームのユニットは使えない。
- **交易網**: 同じチームの都市のつながりと、資源のつながりに使える（森の中の資源も、道路なしで交易網に入る）。
- タイルの地形の特徴が変わると、交易網を計算し直す。
- 地図に道路は描かれず、道路で増える産出（鉄道 + 鉱山など）は本物の道路だけ。
- AI の作業の判断は変えていない。
- 説明文は「自国の領土で道路として扱う（移動と交易網）: 森、ジャングル」。

```xml
<Routes>
	<FeatureRoute>
		<FeatureType>FEATURE_FOREST</FeatureType>
		<RouteType>ROUTE_ROAD</RouteType>
	</FeatureRoute>
</Routes>
```

### FeatureEffects/Conversions

- 自国の領土で、毎ターン、その地形の特徴のタイルが `iConversionChance`（1/10000）の確率で別の特徴になる。
- 変わらないタイル: 変わる先の特徴を置けない地形（`isTerrain`・`bNoCoast`・`bNoRiver`）、山岳、都市、元の特徴を条件にする施設（森の製材所など）があるタイル。
- 説明文は、たとえば「毎ターン、自国の領土の森が 1% の確率でジャングルになる」。
- Python: `CvTraitInfo.getNumFeatureConversions()`、`getFeatureConversionFrom(i)`、`getFeatureConversionTo(i)`、`getFeatureConversionChance(i)`。

```xml
<Conversions>
	<FeatureConversion>
		<FeatureType>FEATURE_FOREST</FeatureType>
		<ConvertFeatureType>FEATURE_JUNGLE</ConvertFeatureType>
		<iConversionChance>100</iConversionChance>
	</FeatureConversion>
</Conversions>
```

## 国境と移動

### TraitInfo/Borders

自国の領土に関するタグを持つノード。`iEnemyMoveCost` と `EnemyAttrition` は `trait-military.md`。

| タグ | 値 | 意味 |
|---|---|---|
| `bNoPillage` | 真偽 | 自国の領土では、ほかのチームのユニット（蛮族を含む）が略奪できない。施設も道路も対象。誰の志向かはタイルの持ち主で決まる。自国のユニットは今までどおり。AI も同じ。 |
| `bNoGlobalWarming` | 真偽 | 自国の領土のタイルでは、地球温暖化が何も起こさない（地形の特徴の消失、砂漠への変化、施設の破壊のどれも）。温暖化はランダムに選んだ陸のタイルに起こる仕組みで、選ばれたのが領土のタイルならその回は何も起きず、ほかのタイルにも回らない（他国の被害は増えない）。乱数の消費は本体と同じ。核の放射性降下物は対象外。 |
| `iRouteMovementModifier` | 整数（%） | 自国のチームの領土の 2 タイルの間の、道路・鉄道の移動コスト（%）。-50 で 2 倍の速さ（本体の道路は移動力 1 で 2 タイル、-50 なら 4 タイル）。鉄道の 0 コストの移動はそのまま。経路探索も同じ。 |
| `PassableTerrains` | `<TerrainType>` のリスト | チームの領土の、これらの通行不能なタイルにユニットが入れる。`TERRAIN_PEAK` は山岳のタイル。 |
| `PassableFeatures` | `<FeatureType>` のリスト | 同じく、地形の特徴。 |
| `Wall`（v3） | ノード | 陸の国境に壁が立つ（下を参照）。中に `iGateEdges`（整数。辺が何本に 1 本、門として開くか。省略時は 4、0 で門なし）を書く。 |
| `Occupation`（v3） | ノード | 戦争中に、敵の土地を占領して自国の領土にする（下を参照）。中に `iTurnsAfterPeace`（整数。講和してから返すまでのターン数）を書く。省略時は平和条約と同じ 10（`GlobalDefines.xml` の `PEACE_TREATY_LENGTH`）。0 ですぐ返し、-1 で返さない。`iTurnsWithoutUnit`（整数）は、自分のユニットがいないままこの回数ターンが終わると返す（省略時と 0 は返さない）。`bRetakeOnEnter`（真偽）を 1 にすると、敵のユニットが入った瞬間に取り返される。 |
| `ExtendAlong`（v4） | ノード | 都市の国境が、森や道に沿って文化圏の外へ伸びる（下を参照）。中に `Features`（`<FeatureType>` のリスト）、`Routes`（`<RouteType>` のリスト）、`iRange`（整数。文化圏の外へ何タイルまで伸びるか。省略時と 0 は、その都市の文化圏の広がりと同じ）を書く。 |

- `PassableTerrains`・`PassableFeatures`: 判定は本体と同じ順（山岳 → 地形の特徴 → 地形）。そのチームの領土のタイルだけで、**ダメージも追加の移動コストもない**（昇進の `Movement/ImpassablePlotPassages` の `iDamagePercent` 0 と同じ扱い）。陸上ユニットすべてに効く（兵科のない労働者なども）。昇進の `Movement/ImpassablePlotPassages` は領土の外でも入れるが、ダメージを受ける。
- `Wall`: 自国の陸のタイルと、他国や無主の陸のタイルの間の辺に壁が立つ。水・山岳との辺には立たない。持ち主と交戦中のユニット（蛮族も）は壁を越えて移動も攻撃もできず、門から入るしかない。航空ユニットは越える。それ以外のユニットは自由に通れる。陸でつながった領土ごとに、門は最低 1 つある。
  - 壁は毎ターン、その時の国境に建て直される。門の場所は座標で決まるので、国境がほかの所で動いても変わらない。
  - 壁は、万里の長城の絵か、辺の線で表示する（[labyrinth-walls.md](labyrinth-walls.md)）。
  - 志向を失うと、その時の壁が残り、もう動かない。タイルの持ち主が変わると、そのタイルの壁は消える。
  - 複数の志向が持つときは、`iGateEdges` の一番小さい数を使う。
- `Occupation`: 戦争中の相手の領土で、陸の戦闘ユニットがターンを終えると、そのタイルを占領する。占領したタイルは、文化に関係なく自国の領土になる。ユニットが離れても、そのまま残る（`iTurnsWithoutUnit` があれば、その回数で返る）。
  - 自国の領土と同じに使える: 自国の都市が働く、資源と道が自国の交易網に入る、ユニットが自国の領土として回復する、制覇勝利の土地に数える。相手の都市は、そのタイルを使えない。
  - 占領できないタイル: 都市、水、だれのものでもない土地、迷宮の壁があるタイル（`trait-hooks.md` の `raiseLabyrinth`）。
  - 占領者の敵の戦闘ユニットだけがそのタイルでターンを終えると、元の持ち主に戻る。取り返す側に志向はいらない。
  - 講和すると、`iTurnsAfterPeace` ターン後に元の持ち主に戻る。その前にまた戦争になれば、数え直す。相手が降伏して属国になったときも、講和と同じ。
  - 占領地に建てた都市は返さない。志向を失うと、占領地はすべて戻る。
  - 複数の志向が持つときは、一番長い `iTurnsAfterPeace` を使う。
  - **AI:** 志向を持つ AI は、敵の土地に部隊を広げる。志向のない AI も、取られた土地を取り返しに行く。
- `ExtendAlong`: 都市からそのタイルが 8 方向につながっている間、国境がその上を伸びる。特徴と道は混ぜてたどれる（道 → 森 → 道）。鉄道も使うなら `ROUTE_ROAD` と `ROUTE_RAILROAD` の両方を書く。
  - 持ち主は、ふつうの国境と同じく文化で決まる。ほかの文明の土地へは、文化が上回るまで入らない。伸びるのは次のターンから。
  - 森を切る、道を壊す、都市がなくなる、志向を失うと、その先の土地はすぐに失う。反乱中や建てた直後の都市は伸びない。
  - 複数の志向が持つときは、特徴と道は合わせたもの、`iRange` は一番長いものを使う。
- 説明文は行ごとに出る（たとえば「自国の領土では他国のユニットが略奪できない」）。
- Python: `CyPlayer.isNoGlobalWarmingInBorders()`、`CvTraitInfo.isNoGlobalWarmingInBorders()`、`CvTraitInfo.isPassableTerrainInBorders(i)`、`isPassableFeatureInBorders(i)`、`CvTraitInfo.isBorderWall()`、`getBorderWallGateEdges()`、`CyPlayer.getBorderWallGateEdges()`（壁の志向がなければ -1）、`CyPlayer.hasBorderWalls()`、`CvTraitInfo.isOccupation()`、`getOccupationKeepTurns()`、`getOccupationUnheldTurns()`、`isOccupationRetakeOnEnter()`、`CyPlot.getOccupier()`（占領しているプレイヤー。なければ -1）、`CyPlot.getOccupationTurns()`。

```xml
<Borders>
	<bNoPillage>1</bNoPillage>
	<iRouteMovementModifier>-50</iRouteMovementModifier>
	<PassableTerrains>
		<TerrainType>TERRAIN_PEAK</TerrainType>
	</PassableTerrains>
</Borders>
```

### TraitInfo/bInlandCanals

- 値: 真偽。既定は偽。
- そのプレイヤーの艦船が、水に接していない要塞（`bActsAsCity`）や都市にも入れる。
- 本体では、船が陸のタイルに入れるのは、友好的な都市として扱われ（要塞は、自分のチームか、相互通行・属国の相手の領土にあり、敵のユニットがいない）、周囲 8 マスに水があるタイルだけ。陸の幅が 3 マス以上だと、要塞で運河を作れない。このタグは、後半の条件だけを外す。
- 自分のチームの領土の**外**の要塞にも入れる（その領土に入れる場合。相互通行か戦争中）。どこの領土でもない要塞、他国の領土の要塞。どちらも都市でなく、敵のユニットがいないとき。船は攻撃しない。
- 前半の条件と、船を作れる都市（水に接した都市）は本体のまま。
- 船の持ち主の志向で判定する。
- AI の船も、入れる内陸の要塞・都市を行き先の候補にする。AI の労働者が要塞を並べて内陸の運河を作ることはしない。
- Python: `CyPlayer.isInlandCanals()`。

### TraitInfo/iWorkerSpeedModifier

- 値: 整数（%）。労働者の作業速度（文明全体に 1 回だけ適用）。既存のセーブ: 開始時。

### TraitInfo/bImprovementUpgradeUnworked

- 値: 真偽。既定は偽。
- 自国の文化圏（タイルの所有者がそのプレイヤー）の施設は、市民を配置していなくても毎ターン成長する（小屋 → 集落 → 村 → 町など、`ImprovementUpgrade` のある施設）。都市圏の外のタイルも含む。
- 速度は本体と同じ（`iImprovementUpgradeRateModifier` も効く）。配置されていないタイルは、そのタイルのターンの処理で進め、配置されているタイルは、本体どおり都市が進める（その都市が暴動中なら進まない）。
- Python: `CyPlayer.isImprovementUpgradeUnworked()`。

### TraitInfo/TerrainTrades

- 値: `<TerrainTrade>`（`<TerrainType>` と `<bTerrainTrade>`）のリスト。技術の同名のタグと同じ書式。
- その地形が、チームの交易網をつなぐ（川・海と同じく、道路がなくても資源と交易路がつながる）。
- `TERRAIN_HILL` と `TERRAIN_PEAK` は丘陵・山岳のタイルを指す（`TerrainYieldChanges` と同じ）。`TERRAIN_PEAK` があると、山岳は通行不能でも交易網を止めない。
- 技術と同じチームの数に足すので、交易網はその場で計算し直される。既存のセーブ: 開始時。永久同盟でチームが合わさるときは、合わさった側の志向の分は数え直さない。
- 説明文は「交易網をつなぐ地形: 砂漠」。

### TraitInfo/TerritoryRoutes

- 値: `<TerritoryRoute>`（`<TerrainType>` と `<RouteType>`）のリスト。
- その地形のタイルが自国の領土になったとき（都市の建設・文化圏の拡大・征服・取引）、1 回だけその道を敷く。技術は要らない。よりよい道がすでにあればそのまま。略奪された道は直さない。
- 丘陵は `TERRAIN_HILL` と下の地形の両方、山岳は `TERRAIN_PEAK` として数える。
- 説明文は「領土になったタイルに道路を敷く: 丘陵」。
- Python: `CvTraitInfo.getTerritoryRouteType(eTerrain)`。

```xml
<TerritoryRoutes>
	<TerritoryRoute>
		<TerrainType>TERRAIN_HILL</TerrainType>
		<RouteType>ROUTE_ROAD</RouteType>
	</TerritoryRoute>
</TerritoryRoutes>
```

### TraitInfo/MapWrap

- 値: 7 つのフラグを持つノード。どれも省略できる。
- 地図の端。普通の地図（円筒）は、東西の端が始めから全員につながっていて、南北の端はつながっていない。平らな地図は、どちらもつながっていない。
- `bWrapX`・`bWrapY`: 東西の端・南北の端を、**ゲームの全員に**つなぐ。新しい地図を作るときに、参加する指導者と文明の志向を調べて決める。ゲームの途中で得た志向は、持つプレイヤーが生きている間つなぐ。移動・視界・都市圏・国境・交易路・距離のすべてが端を越える。
- `bMeltIce`: ゲームの途中で `bWrapX`・`bWrapY` が端をつないでいる間、地図の氷をすべて解かす。つながりがなくなると氷は戻り、閉じ込められた船は外の海へ移る。
- `bOwnerWrapX`・`bOwnerWrapY`: 東西の端・南北の端を、**このプレイヤーだけ**が越える。名前は Units だが、ユニットに限らず、国境・都市圏・交易網も越える。
  - 越えるもの: ユニットの移動、端をまたぐ攻撃と上陸、ユニットの視界。このプレイヤーの都市の都市圏と文化圏（国境）。このプレイヤーの交易網（道路・鉄道・沿岸と海）。このプレイヤーの画面では、端がつながって見える。
  - 首都からの距離の維持費は、端を越えて近い方で数える。
  - 越えないもの: 川による交易のつながり、都市の視界、交易の利益の距離、大陸の区分（植民地の維持費）、航空ユニットの航続距離。
  - ほかのプレイヤーのユニット・都市圏・国境・交易網は越えられない。端の向こうから攻撃し返すこともできない。
  - 普通の地図の北端と南端の海は、すべて氷。船で越えさせるには、氷に入れる昇進（`ImpassablePlotPassages`。[promotion.md](promotion.md)）を `FreePromotionSets`（[trait-military.md](trait-military.md)）で配る。
  - AI は、船では端を越える。陸のユニットは、自分の都市圏（労働者の改善）のほかは、端の向こうを目標にしないことが多い。
- `bNoWrapX`・`bNoWrapY`: 東西の端・南北の端を、**ゲームの全員に対して切る**。`bOwnerWrapX`・`bOwnerWrapY` と合わせると、持ち主だけが端を越えられる世界になる。
  - 新しい地図を作るときに、志向を持つ指導者がいれば、初めからつながっていない地図を作る。指導者がランダムの枠とシナリオは、ゲームの開始時に切る（端をまたぐ大陸は分かれる）。一度切れた端は、持ち主が滅んでも戻らない。
  - 最初のターンに、端を越えられない人間のプレイヤーへ「〈指導者〉の〈志向〉により、このマップの東西南北はつながっていません」と知らせる（イベントログのメッセージと「OK」のポップアップ）。
  - 同じゲームに `bWrapX`・`bWrapY` の志向があると、そちらがつなぐ。
  - 東西も南北もつながっていない地図では、世界一周のボーナスは出ない（すべてのタイルを明らかにしても出ず、`bOwnerWrapX`・`bOwnerWrapY` の持ち主にも出ない）。片方の向きがつながっていれば、その向きで判定する。
- `bWrapX`・`bWrapY` を Python から変えるには、`CyMap.setExtraWrap`（[python-api.md](python-api.md)）。

```xml
<MapWrap>
	<bOwnerWrapX>1</bOwnerWrapX>
	<bOwnerWrapY>1</bOwnerWrapY>
	<bNoWrapX>1</bNoWrapX>
	<bNoWrapY>1</bNoWrapY>
</MapWrap>
```

## 蛮族

### TraitInfo/Barbarian

14 個のタグを持つノード。`bNoAIBonus`・`bNoCityFlip` は、生きているプレイヤーの誰かが志向を持てば世界全体に効く。ほかは、チームの誰かが持てばチーム全体に効く。

| タグ | 値 | 意味 |
|---|---|---|
| `bAlly` | 真偽 | 蛮族と平和（FFH2 と同じ名前）。ゲーム開始時は蛮族が宣戦しない。ゲームの途中で志向を得ると蛮族と和平し、失うと蛮族が宣戦する。チームと蛮族は、お互いの領土に入れる。動物も蛮族なので攻撃してこない（動物は本体どおり持ち主のある土地に入らない）。平和なので、蛮族の都市やユニットを攻撃できない。ゲームの途中で生まれた植民地などの新しいプレイヤーは、本体の扱いのまま。 |
| `bVision` | 真偽 | 蛮族の視界を共有する。蛮族のユニット（動物も）と都市が見ているタイルが見える（見えないユニットは見えない）。本体の「視界を盗む」仕組み（拡張版のスパイの「計画を盗む」の効果）を使う。志向を得たときにすぐ反映され、維持され、失うと止まる（スパイが蛮族の都市から計画を盗んだ分の視界も消える）。プレイヤーが死んで志向がなくなった場合などは、2 ターン以内に切れる。 |
| `bPermanentAlliance` | 真偽 | `bAlly` と一緒に使う。どちらからも宣戦できない（属国・防衛協定・イベント・Python からの戦争も起きない）。 |
| `bNoAIBonus` | 真偽 | 蛮族と戦う AI の戦闘ボーナス（全難易度で +25%）をなくす。動物に対する補正は本体のまま。必勝の回数は変わらない。 |
| `bNoCityFlip` | 真偽 | 蛮族の都市が文化で反乱・寝返りをしない（持ち主自身の文化でも取り込めない）。 |
| `bHeal` | 真偽 | 蛮族と平和な間、蛮族の領土と都市で、自国と同じように回復する。 |
| `bHandOverCities` | 真偽 | `bAlly` と一緒に使う。占領した時に、都市を蛮族に引き渡せる（守備の蛮族が置かれる）。AI は、破壊を選ぶはずの都市と、人口 4 以下か首都から 8 タイルより遠い占領地を引き渡す（聖都、世界遺産の都市、自分が建てた都市、唯一の都市は残す）。 |
| `bCityView` | 真偽 | 発見した蛮族の都市の画面を開ける（閲覧のみ）。 |
| `bUnitsJoin` | 真偽 | `bAlly` と一緒に使う。自分の領土にいる蛮族のユニット（動物を除く）が、ターンの始めに配下になる。 |
| `iGatherRange` | 整数 | `bAlly` と一緒に使う。襲う相手が近くにいない蛮族が、この距離以内の都市に寄ってくる。 |
| `bShareMilitaryTech` | 真偽 | `bAlly` と一緒に使う。自分の軍事技術（戦闘ユニットの前提の技術と、その資源を使うための技術）を、ターンの始めに蛮族が覚える。 |
| `bTrade` | 真偽 | `bAlly` と一緒に使う。道・川・海岸でつながる蛮族の都市と交易路を組める（外国交易路なしでは組めない）。 |
| `bUseBonuses` | 真偽 | `bAlly` と一緒に使う。首都につながる蛮族の都市の、蛮族の領土にある働けるタイルの資源を使える（改善は要らない）。 |
| `bSpawnInSight` | 真偽 | `bAlly` と一緒に使う。自分の視界（領土を含む）とユニットの近くにも、蛮族のユニットが現れる。 |

- Python: `CyTeam.isBarbarianAlly()`、`CvTraitInfo.isBarbarianVision()`、`CyTeam.isBarbarianVision()`、`CvTraitInfo.isBarbarianPermanentAlliance()`・`isBarbarianNoAIBonus()`・`isBarbarianNoCityFlip()`・`isBarbarianHeal()`・`isBarbarianHandOverCities()`・`isBarbarianCityView()`・`isBarbarianUnitsJoin()`・`getBarbarianGatherRange()`・`isBarbarianShareMilitaryTech()`・`isBarbarianTrade()`・`isBarbarianUseBonuses()`・`isBarbarianSpawnInSight()`、`CyCity.getRevoltTestProbability(ePlayer)`。

```xml
<Barbarian>
	<bAlly>1</bAlly>
	<bVision>1</bVision>
	<bPermanentAlliance>1</bPermanentAlliance>
	<bNoAIBonus>1</bNoAIBonus>
	<bNoCityFlip>1</bNoCityFlip>
	<bHeal>1</bHeal>
	<bHandOverCities>1</bHandOverCities>
	<bCityView>1</bCityView>
	<bUnitsJoin>1</bUnitsJoin>
	<iGatherRange>8</iGatherRange>
	<bShareMilitaryTech>1</bShareMilitaryTech>
	<bTrade>1</bTrade>
	<bUseBonuses>1</bUseBonuses>
	<bSpawnInSight>1</bSpawnInSight>
</Barbarian>
```

## 資源

### TraitInfo/Reveal/Bonuses

- 値: `<BonusType>` のリスト。`Reveal` ノードの中に書く。`Reveal` のほかのタグは `trait-diplomacy.md`。
- その志向を持つプレイヤーのチームは、資源の `TechReveal` の技術なしで、その資源が見える（ランダムイベントの資源の発見と同じ扱い）。
- タイルの産出（資源の産出、施設の資源の産出）を得られ、鉱山などの施設が資源を発見することもある。
- 資源を使う（交易網につなぐ）には、これまでどおり `TechCityTrade` の技術が要る。
- 志向を持つ間だけ効く（イベントの発見と違い、チームには記録しない）。あとで `TechReveal` の技術を得ても、「資源を発見」のメッセージは出さない。
- 説明文は「技術なしで見える資源: 石油、ウラン」（リンク）。
- Python: `CyPlayer.isTraitRevealBonus(eBonus)`、`CvTraitInfo.isRevealBonus(eBonus)`。

```xml
<Reveal>
	<Bonuses>
		<BonusType>BONUS_OIL</BonusType>
	</Bonuses>
</Reveal>
```

## 征服と社会制度

### TraitInfo/Conquest/bStateReligion、ReligionBuildings

- どちらも `Conquest` ノードの中に書き、都市を征服したときだけ働く。
- `bStateReligion`（真偽）: 占領した都市に、自分の国教が広まる。
- `ReligionBuildings`: `<SpecialBuildingType>`（`SPECIALBUILDING_TEMPLE`・`_MONASTERY`・`_CATHEDRAL`）のリスト。占領した都市に、国教でその特別な建物の種類の建物（文明の固有建物があればその版）を建てる。**建設の条件を満たすときだけ**建てる（技術、都市の宗教、大聖堂に要る寺院の数など、費用以外のすべての条件）。ここで建てた寺院も数えるように、2 回まわす。

```xml
<Conquest>
	<bStateReligion>1</bStateReligion>
	<ReligionBuildings>
		<SpecialBuildingType>SPECIALBUILDING_TEMPLE</SpecialBuildingType>
		<SpecialBuildingType>SPECIALBUILDING_MONASTERY</SpecialBuildingType>
	</ReligionBuildings>
</Conquest>
```

### TraitInfo/NoTechCivics

- 値: `<CivicType>` のリスト。省略できる。
- **技術なしで**採用できる社会制度。社会制度の説明にも、志向の名前が出る。

## ゲームの開始

### TraitInfo/StartBias/SeaStart

- 値: `ShipUnitClass`（必須。`NONE` で船なし）と、開始位置の陸からの距離 `iMinLandDistance`・`iMaxLandDistance`（タイル。省略時 2 と 5。v3）を持つノード。書けば有効。`StartBias` ノードの中に書く。`StartBias` のほかの開始位置のタグは `building-civ.md`。
- プレイヤーが**海で開始**し、初期ユニット（難易度による AI の追加ユニットを含む）が `ShipUnitClass` の船に乗っている。船は文明のユニット（固有ユニットに置き換わる）。艦船でないユニットや、文明に無いクラスは、船なしと同じ。
- **開始位置**: 陸の開始位置を本体どおりに割り当てて調整した後、海のタイルに移す。候補は、湖でない・通行可能（氷なし）・船が入れる・ユニットのいない・他の開始位置でないタイル。まず外洋、なければ近海から、ランダムに選ぶ。条件は、陸から `iMinLandDistance`〜`iMaxLandDistance` タイル（近海は 1 から）で、ほかの開始位置から `startingPlotRange()` 以上、次に 1〜`iMaxLandDistance` + 3 タイルでその半分以上、最後にどこでも、の順に緩める。外洋も近海も選べなければ、陸で普通に開始する。
- 最初に割り当てた陸の開始位置は空き地になり、地域の区分では、誰も開始していない新世界になりうる。海の開始位置は地域に属さない。開始時のカメラは海の開始位置を映す。
- **開始位置のバイアス**: このプレイヤーは、文明・志向のバイアスを使わない。ただし、地図に海（湖でない水域）がなければ陸で開始するので、バイアスも効く。
- **船**: 陸上ユニットをすべて開始タイルに置き、乗れるユニット（`iCargo`・`SpecialCargo`・`DomainCargo`）が乗り切るだけ船を作って乗せる。乗れないユニット（キャラベル船に開拓者など）は、船に乗らずに海上に残る（ワールドビルダーで置いたのと同じ。陸に隣接していれば上陸できる。宣戦や国境の変化などでそのタイルを調べると、最寄りの陸に移される）。乗れるユニットが 1 体もないときも、船は 1 隻作る。陸上ユニットを積める船の UnitAI は `UNITAI_SETTLER_SEA`。
- **AI**: 都市が 1 つもない間、開拓者を乗せた船は、すぐに都市の候補地へ運ぶ（本体は満載になるまで待つので、都市を建てなかった）。候補地を知らなければ、未探索のタイルと、見えている陸に近い水のタイルへ 1 ターン分だけ進み、毎ターン候補地を探し直す。候補地は、都市を建てる価値が `AI_getMinFoundValue` を超える見えているタイル（都市のない大陸では沿岸だけ）。
- **制覇勝利**: まだ最初の都市を建てていない海で開始したプレイヤーは、都市を持つチームと同じく、制覇勝利を妨げる（本体は、都市を持つチームがほかにいなければ成立するので、AI が上陸する前に人間が都市を建てると勝利になった）。
- 乗ったユニットは移動力が残るので、1 ターン目に降ろせる。
- **効かない場合**: 上級スタート（`GAMEOPTION_ADVANCED_START`）、開始位置を決めてあるシナリオ（ワールドビルダーのマップでプレイヤーを含むもの）。指導者・文明の志向だけが対象（`TraitGain/RandomBasic`・`ConditionalFreeTraits` で得る志向は初期ユニットの後に付くので効かない）。複数の志向が持つときは、番号の小さい志向の船。
- Python: `CvTraitInfo.isSeaStart()`、`getSeaStartUnitClass()`、`getSeaStartMinLandDistance()`、`getSeaStartMaxLandDistance()`。

```xml
<StartBias>
	<SeaStart>
		<ShipUnitClass>UNITCLASS_GALLEY</ShipUnitClass>
	</SeaStart>
</StartBias>
```
