# 志向のタグ（経済）

この Mod が `CIV4TraitInfos.xml` の `TraitInfo` に足したタグ（Schema は `CIV4CivilizationsSchema.xml`）のうち、産出・商業・幸福・健康・専門家・偉人・黄金期・交易路に関するもの。すべて省略できる。省略すると 0・偽・空のリストになる。タグは Schema の順序で書く。Schema には見出しのコメント（「Happiness and health」「Yields and commerce」など）があり、新しいタグを置く場所の目安になる。

共通の規則:

- 志向は指導者のものでも文明のものでもよく、プレイヤーが持つ志向の値は合計される。
- `<iYield>` のリストの順序は食料・生産・商業。`<iCommerce>` のリストの順序は金・研究・文化・諜報。リストは項目の数より短くてよい。残りは 0。
- 多くのタグは、社会制度・建物のタグの志向版で、同じ名前・同じ効果。説明文は社会制度・建物の文を流用している。
- **既存のセーブ:** ゲーム開始時（や志向を得たとき）にプレイヤーへ足す値（下の表で「開始時」としたもの）は、その志向なしで始めたセーブには入らないので、新しいゲームで確かめる。ゲーム中に得た志向は、これらの値を正しく足し引きする。それ以外の値はそのつど計算するので、既存のセーブにも効く（ただしタイルの産出はセーブに保存されているので、そのタイルが計算し直されるときに変わる）。

## 社会制度・建物のタグと同じ働きのタグ

効果は、`CivicInfo` / `BuildingInfo` の同名のタグと同じ。文明全体に効く。

| タグ | 値 | 意味 | 既存のセーブ |
|---|---|---|---|
| `iFreeExperience` | 整数 | 新しいユニットの経験値。都市で生産したユニットだけで、ゲーム開始時に配られるユニットには付かない。 | 開始時 |
| `iMilitaryProductionModifier` | 整数（%） | 軍事ユニットの生産。それ以外のユニットは、下の `iNonMilitaryProductionModifier`。 | 開始時 |
| `iImprovementUpgradeRateModifier` | 整数（%） | 小屋などの施設の成長速度。 | 開始時 |
| `iDistanceMaintenanceModifier` | 整数（%） | 首都からの距離による維持費。 | 開始時 |
| `iNumCitiesMaintenanceModifier` | 整数（%） | 都市の数による維持費。 | 開始時 |
| `iWarWearinessModifier` | 整数（%） | 厭戦感情。 | 開始時 |
| `iFreeSpecialist` | 整数 | 全都市の無償の専門家。 | 開始時 |
| `iTradeRoutes` | 整数 | 全都市の交易路。 | 開始時 |
| `iExpInBorderModifier` | 整数（%） | 国境内の戦闘の経験値。 | 開始時 |
| `YieldModifiers` | `<iYield>` のリスト | 全都市の産出の補正（%）。 | 開始時 |
| `SpecialistExtraCommerces` | `<iCommerce>` のリスト | 専門家（どの種類でも）1 人あたりの商業。 | 開始時 |
| `SpecialistExtraYields` | `<iYield>` のリスト | 専門家（どの種類でも）1 人あたりの産出。 | 開始時 |
| `YieldChanges` | `<iYield>` のリスト | 全都市の産出（固定値）。 | そのつど |
| `iGoldenAgeModifier` | 整数（%） | 黄金期の期間。 | 開始時 |
| `iStateReligionHappiness` | 整数 | 国教が広まった都市の幸福。 | 開始時 |
| `iStateReligionHealth` | 整数 | 国教が広まった都市の健康（マイナスなら不衛生）。 | そのつど |
| `iStateReligionGreatPeopleRateModifier` | 整数（%） | 国教が広まった都市の偉人率。 | 開始時 |
| `iStateReligionUnitProductionModifier` | 整数（%） | その都市のユニットの生産。 | 開始時 |
| `iStateReligionBuildingProductionModifier` | 整数（%） | その都市の建物の生産。 | 開始時 |
| `iStateReligionFreeExperience` | 整数 | その都市で作ったユニットの経験値。 | 開始時 |
| `iNonStateReligionHappiness` | 整数 | 国教でない宗教 1 つにつき、都市の幸福。 | そのつど |
| `FeatureHappinessChanges` | `<FeatureHappinessChange>`（`<FeatureType>`、`<iHappinessChange>`）のリスト | 都市圏のその地形の特徴 1 つにつき幸福。 | そのつど |
| `iCoastalTradeRoutes` | 整数 | 沿岸の全都市の交易路。 | 開始時 |
| `iTradeRouteModifier` | 整数（%） | 交易路の収入。 | そのつど |
| `iForeignTradeRouteModifier` | 整数（%） | 外国との交易路の収入。 | そのつど |
| `iAllCityDefense` | 整数（%） | 全都市の防御。 | 開始時 |
| `iBombardDefense` | 整数（%） | 砲撃によって都市の防御が下がる量を減らす（建物のタグと同じ。本体どおり火薬ユニットの砲撃には効かない）。 | そのつど |
| `iEspionageDefense` | 整数（%） | 諜報への防御。 | そのつど |
| `iLargestCityHappiness` | 整数 | 人口の多い都市（マップが許す数まで）の幸福。 | 開始時 |
| `iHappyPerMilitaryUnit` | 整数 | 都市にいる軍事ユニット 1 つにつき幸福。 | 開始時 |
| `bNoUnhealthyPopulation` | 真偽 | 人口による不衛生なし。 | 開始時 |
| `bBuildingOnlyHealthy` | 真偽 | 建物による不衛生なし。 | 開始時 |
| `iFoodKept` | 整数（%） | 成長後に残す食料。全都市。建物の分と合わせて 100 まで。 | そのつど |

- `iStateReligionHealth` は、衛生の内訳に「国教（志向）により」の行で出る。
- `iTradeRouteModifier` は、交易路の説明に「志向により」の行で出る。
- 説明文は、社会制度・建物のタグの文。

```xml
<YieldModifiers>
	<iYield>0</iYield>
	<iYield>10</iYield>
</YieldModifiers>
<iFreeExperience>2</iFreeExperience>
```

## タイルの産出

次のタグは、プレイヤーの領土のタイルの産出に足す。施設・道路の産出と同じ段階で計算するので、金融志向の閾値や黄金期の判定にも効く。タイルの産出はセーブに保存されているので、既存のセーブでは、そのタイルが計算し直されるときに変わる。

`<Yields>` と `<ImprovementYields>` のリストはどれも、食料・生産・商業の順。

### TraitInfo/TerrainYieldChanges、FeatureEffects/YieldChangeList

- `TerrainYieldChanges`: `<TerrainYieldChange>`（`<TerrainType>` と `<Yields>`）のリスト。
- `FeatureEffects/YieldChangeList`: `<FeatureYieldChange>`（`<FeatureType>` と `<Yields>`）のリスト。地形の特徴のほかの効果を持つ `FeatureEffects` ノードの中に書く。
- `TERRAIN_HILL` と `TERRAIN_PEAK` は**丘陵・山岳のタイル**を指す（本体ではタイルの地形として使われない）。丘陵のタイルは、元の地形の分と丘陵の分の両方を受ける。
- 通行できないタイル（山岳・氷河）は本体では産出が 0 なので、山岳の分と、通行できなくしている地形の特徴（氷河）の分だけが効き、下の地形の分は効かない。産出があれば都市で働かせられるので、**山岳・氷河も都市で働かせられる**。
- タイルの地形と地形の特徴は、両方足される。
- 説明文は社会制度の文を使い、たとえば「次のものより生産 +1: 雪原、ツンドラ」と出る。

```xml
<TerrainYieldChanges>
	<TerrainYieldChange>
		<TerrainType>TERRAIN_PEAK</TerrainType>
		<Yields>
			<iYield>0</iYield>
			<iYield>1</iYield>
		</Yields>
	</TerrainYieldChange>
</TerrainYieldChanges>
<FeatureEffects>
	<YieldChangeList>
		<FeatureYieldChange>
			<FeatureType>FEATURE_FOREST</FeatureType>
			<Yields>
				<iYield>0</iYield>
				<iYield>0</iYield>
				<iYield>1</iYield>
			</Yields>
		</FeatureYieldChange>
	</YieldChangeList>
</FeatureEffects>
```

### TraitInfo/TerrainYieldChangesPerEra

- 値: `<TerrainYieldChangePerEra>`（`<TerrainType>` と `<Yields>`）のリスト。
- `TerrainYieldChanges` と同じだが、値にプレイヤーの今の時代（古代 0、古典 1 …）をかけて、同じタイルに足す。時代が変わると、産出を計算し直す。
- 説明文は別の行で、「時代が 1 つ進むごとに、次のものより商業 +1: 山岳」と出る。
- Python: `CvTraitInfo.getTerrainYieldChangePerEra(eTerrain, eYield)`。

### TraitInfo/ImprovementYieldChanges、RiverPlotYieldChanges

- `ImprovementYieldChanges`: 社会制度のタグと同じ。`<ImprovementYieldChange>`（`<ImprovementType>` と `<ImprovementYields>`）のリスト。施設の持ち主の施設の産出に足される（労働者の作業の説明「この施設で +N」にも出る）。
- `RiverPlotYieldChanges`: 建物のタグと同じ。`<iYield>` のリスト。建物と同じく、川沿いの通行できるタイルに足される。
- 説明文は、施設を地形・地形の特徴と同じ行にまとめる。川は「河川スクエア: +1 食料」と出る。

### TraitInfo/Water

水に関する 4 つのタグを持つノード。

| タグ | 値 | 意味 |
|---|---|---|
| `RiverEdgeYieldPercents` | `<iYield>` のリスト | タイルの辺のうち川が流れている本数（0〜4。陸のタイルどうしの辺だけ）に応じた産出。値は川の辺 1 本につき産出の何 % か。本数をかけて 100 で割り、切り捨てる（100 なら 1 本につき +1、34 なら 3 本で +1、50 なら 2 本で +1）。プレイヤーの領土の、川沿いの通行できるタイルに足す。 |
| `LakeYieldChanges` | `<iYield>` のリスト | プレイヤーの領土の湖のタイルの産出。湖は小さな水域（`LAKE_MAX_AREA_SIZE` 以下）。 |
| `LakeYieldChangesPerEra` | `<iYield>` のリスト | `LakeYieldChanges` と同じだが、今の時代をかける。 |
| `LongAqueduct` | ノード | 水道橋が離れた水源まで届く（下の節）。 |

- `RiverEdgeYieldPercents` の説明文は、本数ごとの値で出る（たとえば「川の流れる辺が 1・2・3・4 本のタイル: 0・0・+1・+1 食料」）。
- Python: `CyPlot.getRiverEdgeCount()`、`CvTraitInfo.getRiverEdgeYieldPercent(i)`、`CyPlayer.getTraitRiverEdgeYieldPercent(eYield)`、`CvTraitInfo.getLakePlotYieldChangePerEra(eYield)`。

```xml
<Water>
	<RiverEdgeYieldPercents>
		<iYield>34</iYield>
	</RiverEdgeYieldPercents>
	<LakeYieldChanges>
		<iYield>0</iYield>
		<iYield>1</iYield>
	</LakeYieldChanges>
</Water>
```

#### TraitInfo/Water/LongAqueduct

都市の水道橋が、離れた水源まで届くようになります（v2）。

| タグ | 値 | 意味 |
|---|---|---|
| `BuildingClassType` | 建物クラス | この建物が都市にある間だけ効く（陳腐化していれば効かない）。水道橋の絵が出るのは、元のゲームの水道橋だけ。 |
| `iRange` | int（最大 4） | 水源を探す距離。 |
| `bFreshWater` | boolean | 水道のタイルと、その隣のタイルが淡水になる。灌漑や都市の淡水の衛生にも効く。 |
| `iHealthPerPlot` | int | 水源までの距離 1 タイルにつき、都市の衛生（長さは 1〜4）。 |
| `PlotYieldChanges` | `<iYield>` のリスト | 水道が通る自国のタイルと、終点の水源のタイルの産出。水道が何本通っても 1 回。山岳のような通行できないタイルには付かない。 |

- **水源**は、範囲の中でいちばん遠い山岳・湖・オアシス（淡水を与える地形の特徴）です。間に海があるものは選びません。範囲になければ、隣の丘陵を長さ 1 の水源にします。
- **水道**は、都市と水源を結ぶ直線のタイル（両端を除く）です。
- 複数の志向にあるときは、`iRange` は最大、衛生と産出は合計、`bFreshWater` はどれか 1 つが持てば有効です。
- 開拓者や自分の都市を選ぶと、レンズに水道と水源が出ます。AI は、都市の場所の評価と水道橋の評価に入れます。
- 水道橋の絵を伸ばすために `CIV4DetailManager.xml` を変えています。`AQUEDUCT_PLOT_SEARCH_DIST` は、DLL の最大の距離と同じ 4 のままにしてください。
- Python: `CvTraitInfo.getLongAqueductRange()`・`getLongAqueductBuildingClass()`・`isLongAqueductFreshWater()`・`getLongAqueductHealthPerPlot()`・`getLongAqueductPlotYieldChange(eYield)`、`CyCity.getAqueductLength()`、`CyPlot.isAqueduct()`。

```xml
<Water>
	<LongAqueduct>
		<BuildingClassType>BUILDINGCLASS_AQUEDUCT</BuildingClassType>
		<iRange>4</iRange>
		<bFreshWater>1</bFreshWater>
		<iHealthPerPlot>1</iHealthPerPlot>
		<PlotYieldChanges>
			<iYield>0</iYield>
			<iYield>0</iYield>
			<iYield>1</iYield>
		</PlotYieldChanges>
	</LongAqueduct>
</Water>
```

### TraitInfo/BonusCountYields

企業のように、都市が使える資源の個数に応じて、都市の産出が増えます（v2）。

- 値: `<BonusCountYield>`（`<BonusType>` と `<YieldsProduced>`）のリスト。`<iYield>` は食料・生産力・商業の順で、企業と同じ 1/100 単位です（50 = 0.5）。
- 個数には、開発した資源、交易網でつながった資源と輸入、施設の変化（`Transform`）で吸収した資源が入ります。
- 産出ごとに合計してから切り上げます。維持費はかかりません。建物などの % の補正が掛かります。
- 説明文は産出と値ごとに 1 行です。Python は `CvTraitInfo.getBonusCountYield(iBonus, iYield)`。

```xml
<BonusCountYields>
	<BonusCountYield>
		<BonusType>BONUS_WHEAT</BonusType>
		<YieldsProduced><iYield>50</iYield><iYield>0</iYield><iYield>0</iYield></YieldsProduced>
	</BonusCountYield>
</BonusCountYields>
```

### TraitInfo/BonusYieldChanges

- 値: `<BonusYieldChange>`（`<BonusType>` と `<Yields>`）のリスト。
- プレイヤーの領土の、その資源のあるタイルの産出に足す。資源はタイルの持ち主から見えているもの（それを見せる技術を持つ）が対象で、使えるか（施設・技術）は問わない。
- 説明文は、地形・地形の特徴・施設と同じ行にまとめる。

### TraitInfo/ImprovedBonusYieldChanges

- 値: `<ImprovedBonusYieldChange>`（`<BonusType>` と `<Yields>`）のリスト。
- そのタイルに資源があり、その資源を使える施設（金なら鉱山、小麦なら農場）があるとき、施設の産出に足す。施設の持ち主が志向を持ち、資源が持ち主から見えている必要がある。労働者の作業の説明にも出る。
- `BonusYieldChanges` は施設を問わない。
- 平和なときだけ効かせるには、`ConditionalFreeTraits` の `bAtPeace` を使う。
- 説明文は、たとえば「開発済みの次の資源より商業 +3: 銅、…」（産出と値ごとに 1 行）。

```xml
<ImprovedBonusYieldChanges>
	<ImprovedBonusYieldChange>
		<BonusType>BONUS_COPPER</BonusType>
		<Yields>
			<iYield>0</iYield>
			<iYield>0</iYield>
			<iYield>3</iYield>
		</Yields>
	</ImprovedBonusYieldChange>
</ImprovedBonusYieldChanges>
```

## 専門家と偉人

### TraitInfo/SpecialistYieldChanges、SpecialistCommerceChanges

- 専門家の**種類ごと**の産出・商業（`SpecialistExtraCommerces` は全専門家で共通）。
- `SpecialistYieldChanges`: `<SpecialistYieldChange>`（`<SpecialistType>` と `<YieldChanges>`）のリスト（建物のタグと同じ書式）。
- `SpecialistCommerceChanges`: `<SpecialistCommerceChange>`（`<SpecialistType>` と `<CommerceChanges>`）のリスト。
- その種類の専門家 1 人につき足す。都市に定住した偉人（無償の専門家）も 1 人として数える。
- 商業は都市の基本の商業に足され、商業の内訳と AI の見積もりにも入る。
- 説明文は専門家ごとに 1 行（たとえば「科学者: +1 食料」）。
- 既存のセーブ: 開始時。
- Python: `CvTraitInfo.getSpecialistYieldChange(eSpecialist, eYield)`、`getSpecialistCommerceChange(eSpecialist, eCommerce)`、`CyPlayer.getSpecialistTypeExtraCommerce(eSpecialist, eCommerce)`。

```xml
<SpecialistCommerceChanges>
	<SpecialistCommerceChange>
		<SpecialistType>SPECIALIST_SCIENTIST</SpecialistType>
		<CommerceChanges>
			<iCommerce>0</iCommerce>
			<iCommerce>0</iCommerce>
			<iCommerce>2</iCommerce>
		</CommerceChanges>
	</SpecialistCommerceChange>
</SpecialistCommerceChanges>
```

### TraitInfo/SpecialistSlotChanges

- 値: `<SpecialistSlotChange>`（`<SpecialistType>` と `<iSlots>`）のリスト。
- 全都市で、その専門家の枠をこの数だけ増やす（建物の `SpecialistCounts` の枠に足す）。都市画面・AI・Python もこれを使う。
- `-1`（マイナスの値）で、カースト制のように無制限になる。どれかの志向が `-1` なら無制限。
- 志向を失って枠を超えたときは、本体の仕組みで市民に戻る。
- 「首都だけ」という指定はできない。
- 説明文は、増える枠の数と、`-1` のときは「無制限」で出る。
- Python: `CyPlayer.getTraitSpecialistSlotChange(eSpecialist)`、`CvTraitInfo.getSpecialistSlotChange(i)`。

### TraitInfo/SpecialistGreatPeoplePoints

- 値: `<SpecialistGreatPeoplePoint>`（`<SpecialistType>`、`<UnitClassType>`、`<iGreatPeoplePoints>`）のリスト（v3）。
- その専門家 1 人につき、都市に、その偉人のポイントが毎ターン入る。元のゲームの普通の専門家は 3。
- 定住した偉人は、元のゲームでは偉人ポイントを出さない。このタグで出せるようになる（例: 定住した大科学者が、次の大科学者を呼ぶ）。
- 定住した偉人の名前は `SPECIALIST_GREAT_PRIEST`・`SPECIALIST_GREAT_ARTIST`・`SPECIALIST_GREAT_SCIENTIST`・`SPECIALIST_GREAT_MERCHANT`・`SPECIALIST_GREAT_ENGINEER`・`SPECIALIST_GREAT_GENERAL`・`SPECIALIST_GREAT_SPY`。
- 普通の専門家にも書ける。元のゲームのポイントに足される。
- 偉人率の補正（%）も掛かる。
- 志向をゲーム中に得た・失ったときは、いる専門家の分がすぐに足し引きされる。すでに持っている志向のこの値を XML で変えたら、新しいゲームで確かめる。
- 説明文は、たとえば「定住した大科学者: 大科学者の偉人ポイント+3」。専門家の説明にも出る。
- Python: `CvTraitInfo.getNumSpecialistGreatPeoplePoints()`、`getSpecialistGreatPeopleSpecialist(i)`、`getSpecialistGreatPeopleUnitClass(i)`、`getSpecialistGreatPeoplePoints(i)`。

```xml
<SpecialistGreatPeoplePoints>
	<SpecialistGreatPeoplePoint>
		<SpecialistType>SPECIALIST_GREAT_SCIENTIST</SpecialistType>
		<UnitClassType>UNITCLASS_SCIENTIST</UnitClassType>
		<iGreatPeoplePoints>3</iGreatPeoplePoints>
	</SpecialistGreatPeoplePoint>
</SpecialistGreatPeoplePoints>
```

### TraitInfo/ImprovementSpecialistThresholds

- 値: `<ImprovementSpecialistThreshold>`（`<ImprovementType>` と `<iThreshold>`）のリスト（v3）。
- 都市圏のその施設 `iThreshold` か所ごとに、その都市に無償の専門家が 1 人付く（端数は切り捨て）。建物は要らない。
- 数えるのは、その都市が使うタイルの施設。市民が働いていないタイルも数える。
- `ReplacedImprovement` で置き換えた固有の施設は、元の施設としても数える。成長する施設（小屋→町）は、段階ごとに別の施設。
- 施設ごとに別々に数える。複数の志向が同じ施設を書いていれば、それぞれの人数を足す。
- AI の労働者は、その施設を少し好んで作る。
- 説明文は、たとえば「都市圏の農場3か所ごとに、その都市に無償の専門家+1」。
- Python: `CvTraitInfo.getImprovementSpecialistThreshold(iImprovement)`（なければ 0）。

```xml
<ImprovementSpecialistThresholds>
	<ImprovementSpecialistThreshold>
		<ImprovementType>IMPROVEMENT_FARM</ImprovementType>
		<iThreshold>3</iThreshold>
	</ImprovementSpecialistThreshold>
</ImprovementSpecialistThresholds>
```

### TraitInfo/CapitalBuildingEffects（v3）

首都以外の都市にある建造物 1 つごとに、首都が効果を得るリストです。

| `CapitalBuildingEffect` のタグ | 意味 |
|---|---|
| `BuildingClassType` | 数える建造物のクラス（必須）。固有建造物も同じクラスとして数える。 |
| `iFreeSpecialist` | 首都の無償の専門家（0 以上）。 |
| `iHappiness`、`iHealth` | 首都の幸福と衛生（0 以上）。 |
| `YieldChanges` | 首都の産出。`<iYield>` のリスト（食料・生産・商業の順）。 |
| `CommerceChanges` | 首都の商業。`<iCommerce>` のリスト（金・研究・文化・諜報の順）。 |

- 首都にある建造物と、陳腐化した建造物は数えません。
- 遷都すると、効果は新しい首都に移ります。
- **AI:** 首都以外の都市で、その建造物を優先して建てます。
- 説明文に、項目ごとに 1 行出ます。
- Python: `CvTraitInfo.getNumCapitalBuildingEffects()`・`getCapitalBuildingEffectClass(i)`・`getCapitalBuildingEffectSpecialist(i)`・`getCapitalBuildingEffectHappiness(i)`・`getCapitalBuildingEffectHealth(i)`・`getCapitalBuildingEffectYield(i, iYield)`・`getCapitalBuildingEffectCommerce(i, iCommerce)`。

```xml
<CapitalBuildingEffects>
	<CapitalBuildingEffect>
		<BuildingClassType>BUILDINGCLASS_CASTLE</BuildingClassType>
		<iFreeSpecialist>1</iFreeSpecialist>
		<iHappiness>1</iHappiness>
		<iHealth>1</iHealth>
	</CapitalBuildingEffect>
</CapitalBuildingEffects>
```

### TraitInfo/GreatPeopleClassRateModifiers

- 値: `<GreatPeopleClassRateModifier>`（`<UnitClassType>` と `<iGreatPeopleRateModifier>`）のリスト。
- 都市の専門家・建物が出す、そのクラスの偉人のポイントに、この % をかける。その偉人が生まれる確率の重みと、都市の偉人ポイントの合計の両方に使う。
- 偉人ポイントの内訳に「専門家ごとの補正（志向）」の行が出る。

### TraitInfo/GoldenAge

黄金期に関するノード。中のタグはすべて省略できる。

| タグ | 値 | 意味 |
|---|---|---|
| `iGreatPeopleRateModifier` | 整数（%） | 黄金期の間の、全都市の偉人ポイント。本体の黄金期の +100% に足す。内訳では「黄金期のため」の行に含まれる。 |
| `UnitClasses` | `<UnitClassType>` のリスト | このクラスのユニットも、偉人と同じく黄金期を起こせる。行動ボタン・必要な人数・一緒に消費する偉人の選び方は本体のまま。 |
| `iUnitsChange` | 整数 | 黄金期に必要な偉人の数（本体は 1 + 偉人で起こした回数）に足す。最低 1 人。-1 なら 1・1・2・3… 人。 |

- `UnitClasses`: 違う種類を揃える判定はユニットの型で数えるので、大将軍は大科学者などと別の 1 種類になる（大将軍 2 人では 2 種類にならない）。志向を持つプレイヤーのユニットだけに効く。AI はこのタグを考えない。
- `iUnitsChange`: 偉人を消費しない黄金期（建物・イベント）は回数に数えない（本体どおり）。
- このノードのほかのタグは、マニュアルの別の章にある。

```xml
<GoldenAge>
	<iGreatPeopleRateModifier>50</iGreatPeopleRateModifier>
	<iUnitsChange>-1</iUnitsChange>
	<UnitClasses>
		<UnitClassType>UNITCLASS_GREAT_GENERAL</UnitClassType>
	</UnitClasses>
</GoldenAge>
```

### TraitInfo/GreatPeopleHurry

- 値: `iGoldPerPoint` と `UnitClassType`（省略できる）を持つノード。
- 金で**偉人を買える**。都市画面の偉人のプログレスバー（本体ではクリックしても何も起きない）をクリックすると確認の画面が出る。「はい」で、足りない偉人ポイント（閾値 − 今のポイント）を金で買い、**その場で偉人が生まれる**。
- 値段は、足りないポイント × `iGoldPerPoint`。必要なポイントは偉人が生まれるたびに増えるので、値段も上がる。ゲーム速度は閾値に入っている。
- `UnitClassType` を書くと、買ったポイントはすべてそのクラスの文明のユニットに入る（固有の偉人にも対応）。必ずその偉人が生まれる。ほかの種類の溜まっていたポイントは、ふだんの誕生と同じく消える。
- 省略すると（または文明にそのクラスのユニットがないと）、今の種類ごとのポイントの割合で配り、本体と同じ抽選で偉人が決まる。
- 使えないとき: 都市の種類ごとのポイントの合計が 0 のとき、金が足りないとき。偉人バーのマウスオーバーに、値段か使えない理由が出る。
- 買うとバーが 0 になるので、1 都市につき 1 ターンに 1 回。
- 暴動中の都市でも買える。
- `iGoldPerPoint` は志向の合計（0 以下なら使えない）。クラスは、`iGoldPerPoint` が正でクラスを書いた最初の志向のもの。
- マルチプレイでも同期する。AI は使わない。
- Python: `CvTraitInfo.getGreatPeopleHurryGold()`、`getGreatPeopleHurryUnitClass()`、`CyPlayer.getGreatPeopleHurryGold()`、`getGreatPeopleHurryUnit()`（-1 は割合）、`CyCity.getTotalGreatPeopleUnitProgress()`、`getGreatPeopleHurryPoints()`、`getGreatPeopleHurryCost()`、`canHurryGreatPeople()`、`hurryGreatPeople()`（最後はマルチプレイでは全員のコンピューターで呼ぶ）。

```xml
<GreatPeopleHurry>
	<iGoldPerPoint>3</iGoldPerPoint>
	<UnitClassType>UNITCLASS_ARTIST</UnitClassType>
</GreatPeopleHurry>
```

### TraitInfo/iGreatPeopleToCapitalPercent（v3）

- 値: 整数（%）。複数の志向は合計。
- 首都以外の都市の偉人ポイントの N% が、毎ターン首都に集まる。偉人は首都で生まれる。元のゲームでは、都市ごとに別々にたまる。
- 偉人の種類ごとのポイントも集まるので、生まれる偉人の種類は、国じゅうの専門家と世界遺産で決まる。
- 100 未満のとき、残りのポイントは消える。
- 国家叙事詩など都市の偉人率は、その都市のポイントにだけかかる。
- 首都がない間は、元のゲームと同じく都市ごとにたまる。
- 都市画面の偉人のバーは、どの都市でも首都のバーの中身になる。首都の「+N/ターン」とターン数には、ほかの都市の分も入る。
- **AI:** 専門家を選ぶとき、首都のバーの中身を見る。
- Python: `CvTraitInfo.getGreatPeoplePoolPercent()`、`CyCity.getGreatPeoplePoolProgress()`、`getGreatPeopleBarRate()`。

```xml
<iGreatPeopleToCapitalPercent>100</iGreatPeopleToCapitalPercent>
```

### TraitInfo/bUnsettleGreatPeople、UnsettleSpecialists

- `bUnsettleGreatPeople`: 真偽。都市に定住した偉人をユニットに戻せる。
- `UnsettleSpecialists`: `<SpecialistType>` のリスト。同じだが、書いた専門家として定住した偉人だけ。どちらかが許せば戻せる。
- 都市画面の右下の、定住した専門家のアイコン（本体ではクリックしても何も起きない）をクリックすると、確認の画面が出る。「はい」で、無料の専門家が 1 人減り、その都市に偉人ユニットが出る。ユニットは偉人の誘拐と同じもの（文明の固有ユニット）。
- ユニットはそのターンから動け、技術・黄金期・別の都市への定住など何にでも使える（制限なし）。
- 戻せる数は、建物に由来しない無料の専門家の数（イベントで得たものも含む）。
- 世界ユニット（`iMaxGlobalInstances`）でも戻せる。本体の上限は「作った数」で数え、減らないので、定住しても作り直せず、戻しても数は変わらない。
- マルチプレイでも同期する。AI は使わない。
- `UnsettleSpecialists` の説明文は、`bUnsettleGreatPeople` があるときは出ない。
- Python: `CvTraitInfo.isUnsettleGreatPeople()`、`isUnsettleSpecialist(eSpecialist)`、`CyPlayer.isUnsettleGreatPeople()`、`canUnsettleSpecialist(eSpecialist)`、`CyCity.canUnsettleGreatPerson(eSpecialist)`、`unsettleGreatPerson(eSpecialist)`（最後はマルチプレイでは全員のコンピューターで呼ぶ）。

```xml
<UnsettleSpecialists>
	<SpecialistType>SPECIALIST_ARTIST</SpecialistType>
</UnsettleSpecialists>
```

## 商業・金・生産

### TraitInfo/GoldInterest

- 値: `iPercent`（必須）と `iMax`（省略できる）を持つノード。
- 国庫の利子。毎ターン、国庫の `iPercent`%（切り捨て）の金を得る。1 ターンの上限は `iMax`（省略・-1・0 で上限なし）。
- 複数の志向があれば、志向ごとに計算して足す。国庫が 0 以下なら 0。
- ターンの収入に含まれるので、画面上部の 1 ターンの資金と AI の見積もりに入る。財務担当相の収入に「利子」の行が出る。
- 説明文は、たとえば「毎ターン国庫の 3% の金を得る（最大 25）」。

```xml
<GoldInterest>
	<iPercent>3</iPercent>
	<iMax>25</iMax>
</GoldInterest>
```

### TraitInfo/iTradeRouteCulturePercent（v4）

- 値: 整数（%）。都市が毎ターン生む文化のこの割合が、その都市の交易路の相手の外国都市にも、自分の文化として入る。元の都市の文化は減らない。
- 相手の都市の周りの土地にも同じ量が入る。範囲は、その都市に貯まった自分の文化のレベルまで広がる。
- 貯まった文化は、本体のルールどおり、他国の文化による不満・反乱・国境に効く。相手は、国境開放をやめるか、外国との交易を止める社会制度（重商主義）で防げる。
- 都市画面の交易路の説明に、相手に入る量が出る。
- Python: `CvTraitInfo.getTradeRouteCulturePercent()`。

### TraitInfo/iTradeRouteCultureToCapitalPercent（v4）

- 値: 整数（%）。全都市の交易路の相手の外国都市が毎ターン生む文化のこの割合が、自分の首都にも入る。相手の文化は減らない。
- 首都の文化の倍率（大聖堂など）は掛からない。
- 都市画面の首都の文化の数字に含まれ、内訳は文化のバーの説明と交易路の説明に出る。
- Python: `CvTraitInfo.getTradeRouteCultureToCapitalPercent()`、`CyCity.getCultureIncomeTimes100()`（首都に入る分も含めた 1 ターンの文化）。

### TraitInfo/bKeepTradeRoutesDuringWar（v4）

- 値: 真偽。戦争になっても、宣戦の時点であった外国都市との交易路が切れない。志向を持つ側の交易路だけで、相手側の交易路は切れる。
- 戦争中に、ほかの敵の都市と新しい交易路は始まらない。講和したあとも、国境開放を結び直すまで残る。
- 交易路は本体どおり収入の大きい順に選ばれるので、もっとよい交易路があれば替わる。港の封鎖、無秩序、どちらかの重商主義の間は止まる。
- Python: `CvTraitInfo.isKeepTradeRoutesDuringWar()`。

```xml
<iTradeRouteCulturePercent>20</iTradeRouteCulturePercent>
<iTradeRouteCultureToCapitalPercent>20</iTradeRouteCultureToCapitalPercent>
<bKeepTradeRoutesDuringWar>1</bKeepTradeRoutesDuringWar>
```

### TraitInfo/TransitTrade（v4）

中継交易。自分が両方と交易できる（国境開放があり、どちらも重商主義でない）2 つの文明の、互いの交易から利益を得る。2 つの文明は何も失わない。

| タグ | 値 | 意味 |
|---|---|---|
| `iTradeRoutePercent` | 整数（%） | 2 つの文明の間の交易路が毎ターン生む商業（両方向の合計）のこの % を、金銭で得る。 |
| `iMaxGold` | 整数 | その金銭の 1 ターンの上限。省略か -1 なら上限なし。 |
| `bSupplyBonuses` | 真偽 | 2 つの文明が取引で渡し合っている資源が、自分の首都にも届く。 |
| `iMaxBonuses` | 整数 | 届く資源の、1 種類ごとの上限（個数）。省略か -1 なら上限なし。 |

- 届いた資源は、ほかの文明に売れない。
- 取引が始まったり終わったりすると、すぐに変わる。金銭は自分のターンの始めにも計算し直す。
- 複数の志向が持つときは、金銭を足し、資源は最も大きい上限を使う。
- 財務担当相の収入に「中継交易」と出る。
- Python: `CyPlayer.getTransitTradeGold()`・`getTransitBonus(eBonus)`、`CvTraitInfo` の `isTransitTrade()`・`getTransitTradeRoutePercent()`・`getTransitTradeMaxGold()`・`isTransitTradeSupplyBonuses()`・`getTransitTradeMaxBonuses()`。

```xml
<TransitTrade>
	<iTradeRoutePercent>10</iTradeRoutePercent>
	<bSupplyBonuses>1</bSupplyBonuses>
	<iMaxBonuses>1</iMaxBonuses>
</TransitTrade>
```

### TraitInfo/IncomingTradeRoutes（v4）

ほかの文明の都市から、自分の都市への交易路に効く。本体では、交易路の収入は相手を選んだ側の都市だけに入る。

| タグ | 値 | 意味 |
|---|---|---|
| `bPreferred` | 真偽 | 自分と交易できる（国境開放があり、どちらも重商主義でない）文明の都市は、外国との交易路を、ほかの文明の都市より先に自分の都市に向ける。相手の国内の交易路は変わらない。 |
| `iTradeRoutePercent` | 整数（%） | ほかの文明が、自分の都市への交易路から毎ターン得る商業のこの % を、金銭で得る。相手は何も失わない。 |
| `iMaxGold` | 整数 | その金銭の 1 ターンの上限。省略か -1 なら上限なし。 |

- 1 つの都市は、同じ相手の交易路に 1 回しか入らない。自分の都市が足りなければ、残りの交易路はほかの文明に向いたままになる。
- `bPreferred` だけでは自分の収入は増えない。`iTradeRoutePercent` と組にするとよい。
- 交易路は、相手が選び直すとき（相手のターンの始めや国境開放のとき）に変わる。金銭は、自分のターンの始めと、取引が始まったとき・終わったときに計算し直す。
- 複数の志向が持つときは、金銭を足す。`bPreferred` を持つ文明が 2 つあれば、その間では収入の大きい順になる。
- 相手の都市画面の交易路の説明に、理由が出る。財務担当相の収入には「外国からの交易路」と出る。
- Python: `CyPlayer.getIncomingTradeGold()`、`CvTraitInfo` の `isIncomingTradeRoutesPreferred()`・`getIncomingTradeRoutePercent()`・`getIncomingTradeMaxGold()`。

```xml
<IncomingTradeRoutes>
	<bPreferred>1</bPreferred>
	<iTradeRoutePercent>25</iTradeRoutePercent>
</IncomingTradeRoutes>
```

### TraitInfo/iDebtTurns

- 値: 整数（ターン数）（v3）。省略すると 0（元のゲームのまま）。
- 借金。ターンの終わりの赤字で、国庫がマイナスになってもよくなる。元のゲームでは国庫は 0 で止まり、ユニットがストライキを起こす。
- 限度額は「支出の `iDebtTurns` ターン分」。支出は、都市・ユニット・社会制度の維持費とインフレの合計（財務担当相の経費から、ほかの文明への支払いを除いたもの）。国の大きさと時代で増え、税率では変わらない。
- 限度額を超える赤字のターンには、国庫は限度額で止まり、元のゲームと同じストライキになる（続くと、2 ターン目からユニットが解散する）。
- 国庫がマイナスの間は、金を払うこと（金での緊急生産、アップグレード、取引など）はできない。人口での緊急生産のように、金のかからないことはできる。
- 借金に利子は付かない。返すまで消えず、志向をゲーム中に失っても残る。
- 税率の自動調整（国庫がマイナスになりそうなとき、金の割合が上がる）も、限度額までは働かない。AI はわざと借金をせず、赤字の間ストライキにならないだけ。
- 画面の左上の金は「-240/-300」のように、限度額も出る。財務担当相にも限度額が出る。
- 複数の志向の値は足す。
- 説明文は、たとえば「ターンの終わりの赤字で国庫がマイナスになっても、支出の 3 ターン分まではストライキが起きない」。
- Python: `CvTraitInfo.getDebtTurns()`、`CyPlayer.getDebtLimit()`。

```xml
<iDebtTurns>5</iDebtTurns>
```

### TraitInfo/iNonMilitaryProductionModifier

- 値: 整数（%）（v3）。
- 軍事ユニットでないユニット（`UnitInfo` の `bMilitaryProduction` が 0）の生産。元のゲームでは、開拓者・労働者・宣教師・重役・スパイ。
- 作業船・斥候・探検家は、元のゲームでは軍事ユニットに入る（`iMilitaryProductionModifier` のほうが効く）。
- 開拓者と労働者の生産のうち、食料から回る分には掛からない。
- 生産の内訳に「軍事以外のユニット建設のために +25%」と出る。
- Python: `CvTraitInfo.getNonMilitaryProductionModifier()`。

```xml
<iNonMilitaryProductionModifier>25</iNonMilitaryProductionModifier>
```

### TraitInfo/SpecialBuildingProductionModifiers

- 値: `<SpecialBuildingProductionModifier>`（`<SpecialBuildingType>` と `<iProductionModifier>`）のリスト。
- 特別な建物（`SPECIALBUILDING_TEMPLE` など）の建物の生産（%）。本体の特別な建物の `ProductionTraits` の志向版で、その値に足される。生産の内訳と志向の説明文に、同じ行で出る（「生産速度 2 倍」など）。

### TraitInfo/iCapitalBuildingProductionModifier

- 値: 整数（%）。
- 首都にすでにある種類の建物を、首都以外の都市で建てるときの生産。

### TraitInfo/iPillageGoldModifier、Conquest/iGoldModifier

- `iPillageGoldModifier`（整数、%）: 施設の略奪で得る資金。
- `Conquest/iGoldModifier`（整数、%）: 都市を征服したときの資金。別の章にある `Conquest` ノードの中に書く。
- Python の関数（`doPillageGold`、`doCityCaptureGold`）の結果にかける。-100 以下で 0。

### TraitInfo/BonusProductionModifiers

- 値: `<BonusProductionModifier>`（`<BonusType>`、`<iProductionModifier>`、`<bWorldWondersOnly>`（省略できる））のリスト。
- その資源を使える都市の生産（%）。`bWorldWondersOnly` なしならユニット・建物・プロジェクトのすべて、ありなら世界遺産だけ（建物の「大理石で遺産の生産」のような使い方）。
- 生産の内訳に「○○を使えるため（志向）」の行が出る。

### TraitInfo/FreeBonuses

- 値: `<FreeBonus>`（`<BonusType>` と `<iNumBonuses>`）のリスト。
- その資源をその数だけ持つ。輸入した資源と同じく首都の交易網に数えるので、遷都しても新しい首都に移り、交易にも出せる。

```xml
<FreeBonuses>
	<FreeBonus>
		<BonusType>BONUS_HORSE</BonusType>
		<iNumBonuses>1</iNumBonuses>
	</FreeBonus>
</FreeBonuses>
```

### TraitInfo/WorldWonderCommerceChanges、GlobalWorldWonderCommerceChanges、WorldWonderYieldChanges、GlobalWorldWonderYieldChanges

同じ名前の建物のタグの志向版。前の 2 つは `<iCommerce>` のリスト、後の 2 つは `<iYield>` のリスト。

- `WorldWonderCommerceChanges`・`WorldWonderYieldChanges`: 各都市で、その都市にある世界遺産 1 つにつき。
- `GlobalWorldWonderCommerceChanges`・`GlobalWorldWonderYieldChanges`: 全都市で、プレイヤーが持つ世界遺産 1 つにつき。
- 陳腐化した世界遺産も数える。
- 都市の基本の商業・産出に足す。建物の商業とは別の要素で、内訳に「世界遺産（志向）により」の行が出る。
- 都市ごとのタグは、都市画面の建造物の欄に、世界遺産ごとの値も出る。

```xml
<WorldWonderCommerceChanges>
	<iCommerce>0</iCommerce>
	<iCommerce>0</iCommerce>
	<iCommerce>2</iCommerce>
</WorldWonderCommerceChanges>
```

### TraitInfo/BuildingEraChanges（v3）

- 値: `<BuildingEraChange>` のリスト。それぞれに `BuildingClassType` と、`YieldChanges`（`<iYield>` のリスト）・`CommerceChanges`（`<iCommerce>` のリスト）の片方か両方。省略可。
- その建物クラスの建物が、建てたあとにプレイヤーが新しい時代に入るたびに、産出と商業を足します。研究 +2 なら、古代に建てた図書館は古典で +2、中世で +4、ルネサンスで +6 です。中世に建てた図書館は、ルネサンスで +2 から始まります。早く建てて長く持つほど得になります。
- 建物の商業に入るので、都市の % も掛かります。陳腐化した建物では止まります。
- 建てた年は、都市が征服されても残ります。奪った都市の古い建物は、そのあとに新しい持ち主が入った時代の分だけ効きます。壊れて建て直すと、数え直しです。ほかの建物の効果で無償で付いている建物には効きません。
- この機能より前のセーブでは、ロードしたあとに入った時代だけを数えます。
- AI は、建物の価値に、あと 2 つの時代の分を足します。
- 説明文に「図書館（建てたあとに時代が進むごとに）: +2 研究」と出ます。志向を持つプレイヤーには、建物の説明にも出ます。
- Python: `CvTraitInfo.getBuildingEraYieldChange(iBuildingClass, iYield)`・`getBuildingEraCommerceChange(iBuildingClass, iCommerce)`、`CyCity.getNumErasSinceBuilt(iBuilding)`。

```xml
<BuildingEraChanges>
	<BuildingEraChange>
		<BuildingClassType>BUILDINGCLASS_LIBRARY</BuildingClassType>
		<CommerceChanges>
			<iCommerce>0</iCommerce>
			<iCommerce>2</iCommerce>
		</CommerceChanges>
	</BuildingEraChange>
</BuildingEraChanges>
```

### TraitInfo/NearbyCityCommerce

- 値: `iRange`（タイル数）、`CommerceChanges`（`<iCommerce>` のリスト）を持つノード。
- プレイヤーの各都市が、`iRange` タイル以内にある自分のほかの都市 1 つにつき、商業を得る。距離はタイルの距離（都市圏と同じ形。範囲 3 なら 37 タイル）。海の向こうや別の大陸の都市も数える。自分自身は数えない。
- v2 から [CityEffects](trait-cities.md#traitinfocityeffects) の `CityEffect` の中にも書ける。そのときは条件を満たす都市だけが受け取る（数える相手の都市には条件をかけない）。
- 複数の志向・項目があれば、それぞれの範囲で数えて足す。
- **v1.0 の `bDoubleInCapital`（首都では値を 2 倍）は v3 で削除した**: 同じ `NearbyCityCommerce` を `bCapital` の `CityEffect` にもう 1 つ書く。
- そのつど数え直す。都市の建設・喪失、遷都、志向の変化で更新される。
- 内訳に「近隣の都市（志向）」の行が出る。

```xml
<NearbyCityCommerce>
	<iRange>3</iRange>
	<CommerceChanges>
		<iCommerce>0</iCommerce>
		<iCommerce>0</iCommerce>
		<iCommerce>1</iCommerce>
	</CommerceChanges>
</NearbyCityCommerce>
```

## 幸福・健康

### TraitInfo/iWeLoveTheKingChance

- 値: 整数（%、0〜100）。
- 国王感謝祭の確率。毎ターン決め直す。本体の条件（反乱中でない、怒っている市民がいない、不衛生でない、人口が `WE_LOVE_THE_KING_POPULATION_MIN_POPULATION`（8）以上）を満たす都市は、先にこの % で判定し、外れたら本体の判定をする。
- 100 なら必ず開く（乱数を使わない）。値は志向の合計。

### TraitInfo/HappyYieldPercents、HappyCommercePercents、HealthyYieldPercents、HealthyCommercePercents

- 値: `HappyYieldPercents` と `HealthyYieldPercents` は `<iYield>` のリスト、`HappyCommercePercents` と `HealthyCommercePercents` は `<iCommerce>` のリスト。
- **余剰の幸福**（幸福 − 不満、正のとき）・**余剰の健康**（健康 − 不衛生、正のとき）1 につき、都市が産出・商業を得る。
- 単位は 1/100。100 なら 1 につき +1、50 なら 2 につき +1。志向の値を合計してから、余剰の数をかけて 100 で割り、切り捨てる。
- `AngryYieldChanges` の逆で、同じ仕組み。都市のターンの初めと、人間のプレイヤーの都市の作業が変わったときに計算する。
- 内訳の行は、怒っている市民がいれば「怒り」、いなければ「余剰の幸福」（健康も同じ）。
- 志向だけのタグ（建物・社会制度にはない）。
- 特定の時代だけ効かせるには、`ConditionalFreeTraits` の `EraMax` を使う。
- 説明文は、たとえば「余剰の幸福 1 につき金 +1」「余剰の健康 1 につき食料 +0.50」。

```xml
<HealthyYieldPercents>
	<iYield>50</iYield>
</HealthyYieldPercents>
```

### TraitInfo/BuildingHappinessChanges、BuildingHealthChanges

- 値: `<BuildingHappinessChange>`（`<BuildingClassType>`、`<iHappinessChange>`）と `<BuildingHealthChange>`（`<BuildingClassType>`、`<iHealthChange>`）のリスト。
- その建物クラスの建物の幸福・健康。社会制度のタグの志向版だが、建物クラスで引くので、固有建造物や、学んだ・占領した他の文明の建物にも効く。

### TraitInfo/BonusHappinessChanges、BonusHealthChanges

- 値: `<BonusHappinessChange>`（`<BonusType>`、`<iHappinessChange>`）と `<BonusHealthChange>`（`<BonusType>`、`<iHealthChange>`）のリスト。
- その資源を持つ全都市の幸福・健康。資源ごとに、正の値は幸福、負の値は不満として数える。
- 内訳に「資源（志向）により」の行が出る。都市画面の資源の欄の値にも含まれる。

### TraitInfo/iBonusStackLimit

- 値: int。同じ資源を複数持つ都市で、その資源の幸福・衛生を、持っている数だけ重ねて数えます。値は重ねて数える個数の上限です（2 なら 2 個分まで）。-1 で上限なし、0（省略）は元のゲームと同じ 1 個分です。複数の志向にあるときは、いちばん緩い値です。
- 2 個目以降も、1 個分の値を丸ごと数えます（資源そのもの、建物の `BonusHappinessChanges`・`BonusHealthChanges`、志向の同名のタグ）。
- 数は、都市が使える数です（交易網の中の数。輸入・企業の分も含みます）。`bModifierPerBonus` の資源は対象外です（もともと 1 個ごとに数えます）。
- 重ねた分は「資源（志向）により」の行に出ます。そのつど計算するので、既存のセーブにも効きます。
- AI は、重ねた分が要るか（幸福・衛生の余裕）を考えて、資源を売り買いします。
- Python: `CyPlayer.getBonusStackLimit()`。

### TraitInfo/CommerceHappinesses、CommerceHealths

- 値: `<iCommerce>` のリスト。
- 商業の配分による幸福（健康）。建物のタグと同じで、値は配分 100% あたりの幸福（10 なら配分 10% につき +1）。`CommerceHealths` はその健康版で、この Mod が新しく足した。
- 幸福は、内訳の本体の行に合算される。健康は内訳に「商業の配分（志向）により」の行が別に出て、都市画面の配分の欄にも出る。
- Python: `CvTraitInfo.getCommerceHappiness(i)`、`getCommerceHealth(i)`、`CyPlayer.getTraitCommerceHealth(eCommerce)`。

```xml
<CommerceHappinesses>
	<iCommerce>0</iCommerce>
	<iCommerce>0</iCommerce>
	<iCommerce>10</iCommerce>
</CommerceHappinesses>
```
