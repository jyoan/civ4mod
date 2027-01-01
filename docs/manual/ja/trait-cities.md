# 志向のタグ（都市・文化圏）

この Mod が `CIV4TraitInfos.xml` の `TraitInfo` に足したタグ（Schema は `CIV4CivilizationsSchema.xml`）のうち、都市の建設・都市圏・国境・占領した都市・都市の建物に関するもの。すべて省略できる。省略すると 0・偽・空のリストになる。タグは Schema の順序で書く（「Cities and culture」「Buildings and wonders」の見出しが置き場所の目安）。志向の章に共通する規則（志向の値は合計される）は `trait-economy.md` と同じ。

建物に同名のタグがあるものは、その旨を書いてある。建物のタグは `building-civ.md`。

## 都市圏（半径）

### TraitInfo/iCityRadiusChange、CityRadiusCultureLevel

- 値: `iCityRadiusChange` は整数、`CityRadiusCultureLevel` は `CULTURELEVEL_...`（省略できる）。
- 都市圏の半径が、この値だけ広がる。本体は全都市が半径 2（21 タイル）固定。この Mod では都市ごとに半径を持ち、既定は 2、最大は 4（57 タイル。3 周目と 4 周目が加わる）。都市の半径は、持ち主の半径（2 + 志向の `iCityRadiusChange` の合計、1〜4）と、その都市の建物の `iPlotRadius` の大きい方。
- `CityRadiusCultureLevel` を書くと、都市の文化レベルがそれ以上のときだけ効く（文化の量でなく文化レベルなのは、文化レベルの閾値がゲーム速度ごとに決まっているため）。反乱中の都市は文化レベル 0 なので、条件のある広がりは、反乱が終わるまで効かない。基本の半径（2）は文化レベルで変わらない。
- 新しい都市と占領した都市は、新しい持ち主の半径になる。既存の都市は、次のターンに合わせる（既存のセーブでも効く）。半径が狭まるときは、外れるタイルの市民を外す。
- 3・4 周目のタイルは、本体と同じく、自分の国境の中でないと働かせられない。国境が 3 タイルまで広がるのは文化レベル 3（標準速度で文化 100）、4 タイルまでは文化レベル 4（文化 500）。
- 都市画面の文化のバーのマウスオーバーに、「都市圏の半径: 2（文化レベル未熟で 3）」と出る。都市画面を開くときのカメラは、3 周目や 4 周目のタイルを働かせられる都市では、その分遠くなる。
- 説明文は、たとえば「都市圏の半径+1（最大4）」。
- Python: `CyCity.getPlotRadius()`、`getNumCityPlots()`。

```xml
<iCityRadiusChange>1</iCityRadiusChange>
<CityRadiusCultureLevel>CULTURELEVEL_DEVELOPING</CityRadiusCultureLevel>
```

### TraitInfo/iCultureRangeChange

- 値: 整数（マイナスも可）。
- 全都市の文化圏（国境）の広がりが +N。本体では文化レベルの番号がそのまま広がりで、これに足す。文化を持つ都市は隣のタイルを失わない（文化レベル 1 以上なら広がり 1 以上）。
- プラスのときは、文化がまだない都市（建設した直後）も文化レベル 1 として数え、建設したときに、広がりの内側のタイル（隣のタイルより外）に、隣のタイルと同じ初期の文化（`FREE_CITY_ADJACENT_CULTURE`）を置くので、建設したその場で国境が広がる（これがなければ、次のターンに広がった）。
- 文化レベルの閾値と、都市圏の半径（`iCityRadiusChange`）は変えない。広がりが大きくなるので、タイルへ加わる文化（`CITY_FREE_CULTURE_GROWTH_FACTOR` 分）も増える。
- ほかのプレイヤーの文化がそのタイルへ広がる範囲は変えない（持ち主の分だけ）。
- 範囲が広がったタイルは、次のターンに文化が加わってから領土になる。
- Python: `CyCity.getCultureRange()`、`CyPlayer.getCultureRangeChange()`。

### TraitInfo/CultureVictory（v4）

- ノード。持ち主が文化勝利に必要とする都市の数と文化を変える。元の条件（本体では、全盛の都市 3 つ）に代わる。

| タグ | 意味 |
|---|---|
| `iNumCities` | 必要な都市の数。省略すると元のまま。 |
| `iCulturePercent` | 1 都市に必要な文化。勝利条件の文化レベル（全盛）の閾値に対する %。省略すると 100。 |

- 文化の量はゲーム速度に合わせて変わる。通常の速度では、全盛が 50,000 なので、200 は 100,000。
- チーム戦では、メンバーの誰かの条件を、チーム全員の都市で満たせば勝つ。複数の志向が持つときは、必要な文化の合計が最も少ないもの。
- AI も自分の条件で文化勝利を狙う。勝利画面には、それぞれの条件が出る。
- Python: `CyPlayer.getCultureVictoryCities(eVictory)`、`getCultureVictoryThreshold(eVictory)`、`hasCultureVictoryCities(eVictory)`。

### TraitInfo/iVictoryLandPercentChange（v4）

- 値: 整数（マイナスも可）。制覇勝利に必要な陸地の割合に足す（-10 なら、51% が 41% になる）。人口の条件は変わらない。
- Python: `CyPlayer.getVictoryLandPercent(eVictory)`。

### TraitInfo/ExtraCultureLevels（v4）

- 最後の文化レベル（全盛）の上に、段階を足す。`ExtraCultureLevel` 1 つが 1 段階で、`iCulturePercent` は全盛の閾値に対する %（100 より大きい数）。
- 1 段階ごとに、都市の文化圏の広がりが +1。名前は「全盛 Lv2」「全盛 Lv3」…になる。都市の防御など、文化レベルで決まるほかのものは全盛のまま。
- Python: `CyCity.getExtraCultureLevel()`、`CyCity.getCultureLevelName()`。

1 つの都市の 100,000 の文化で勝ち、そこまでに文化圏が 2 段階大きくなる志向:

```xml
<CultureVictory>
	<iNumCities>1</iNumCities>
	<iCulturePercent>200</iCulturePercent>
</CultureVictory>
<ExtraCultureLevels>
	<ExtraCultureLevel>
		<iCulturePercent>140</iCulturePercent>
	</ExtraCultureLevel>
	<ExtraCultureLevel>
		<iCulturePercent>170</iCulturePercent>
	</ExtraCultureLevel>
</ExtraCultureLevels>
```

## 都市の建設

### TraitInfo/iMaxCities、iMaxCitiesPercent

- 値: 整数。両方とも省略・-1・0 なら上限なし。
- 建設できる都市の数の上限。上限は、`iMaxCities` + マップサイズの `iTargetNumCities`（`CIV4WorldInfo.xml`。デュエル・小 4、やや小・標準 5、大・特大 6）の `iMaxCitiesPercent`%（切り捨て、最低 1）。
- 複数の志向が上限を持つときは、最も小さいもの。
- 都市の数（征服した都市も含む）が上限に達すると、本体の一都市チャレンジと同じものが止まる: 都市の建設（AI の候補地にもならない）、開拓者（`bFound` のユニット）の生産（生産の一覧から消える）、部族集落の開拓者、開始時の開拓者（都市と開拓者の合計が上限まで）。
- 征服・取引・文化の寝返りでは、上限を超えて都市を得てよい。超えている間は建設できない。上限に達する前に作った開拓者は残る（建設はできない）。
- 説明文は「建設できる都市は 3 都市まで」。`iMaxCitiesPercent` があれば「（マップの大きさで変わる）」が付き、数はそのゲームのマップサイズで計算する。
- Python: `CyPlayer.getMaxCities()`（-1 で上限なし）、`isMaxCitiesReached()`。

```xml
<iMaxCities>2</iMaxCities>
<iMaxCitiesPercent>50</iMaxCitiesPercent>
```

### TraitInfo/bOneCityChallenge

- 値: boolean。
- この志向を持つプレイヤーは、ゲームオプション「1つの都市でチャレンジ」を選んだのと同じになります。**AI にも効き**、ほかのプレイヤーには効きません。
- 2 つ目の都市を建設できず、取引で受け取れず、占領した都市は自動で破壊します。国家遺産の上限などのオプションの規則も同じです（国家遺産の上限は志向の `iMaxNationalWondersPerCityForOCC` で変えられます）。
- ゲーム中に得た・失った志向にもすぐ効きます（すでに持っている都市はそのままです）。
- Python: `CyPlayer.isOneCityChallenge()`。

### TraitInfo/iMinCityRangeChange、bFoundInForeignTerritory

- `iMinCityRangeChange`（整数）: 都市どうしの最低距離 `MIN_CITY_RANGE`（`GlobalDefines.xml`。本体は 2 で、間に 2 マス必要）に足す。志向の合計で、0 未満にはならない。-1 で間に 1 マス、-2 で隣接も可。正の値で厳しくもできる。範囲内に都市があると建てられないこと（同じ大陸の都市だけ数える）は本体と同じ。建設のボタンの説明（「N マス以内に都市がある」）も、この値を使う。
- `bFoundInForeignTerritory`（真偽）: 他国の文化圏にも都市を建てられる（平時も。ユニットが入れる領土なら。平時は開放国境が必要）。都市のタイルは自分の領土になり、周りのタイルは本体どおり文化の強い方のもの。文化による寝返りも起こりうる。
- AI は、これらを狙って都市を建てるわけではない。
- 説明文は、その志向の値だけで計算した距離と、`bFoundInForeignTerritory` の行。
- Python: `CyPlayer.getMinCityRange()`、`isFoundInForeignTerritory()`、`CvTraitInfo.getMinCityRangeChange()`、`isFoundInForeignTerritory()`。

### TraitInfo/iNewCityPopulation、bNewCityStateReligion

- 同名のタグが `BuildingInfo`（`CIV4BuildingInfos.xml`）にもある。
- `iNewCityPopulation`（整数）: 建設した都市（開拓者などで建てたもの。占領した都市は含まない）の人口 +N。人口は 1 未満にしない。アドバンスドスタートでは、この分の人口は売れない。
- `bNewCityStateReligion`（真偽）: 建設した都市に、国教が広まる（国教があれば。メッセージが出る）。
- 有効になるのは、その志向を持つか、その建物（陳腐化していないもの）をどこかの都市に持つとき。建物は、何都市にあっても 1 回分。値は足し算（国教はどれか 1 つで有効）。
- そのつど合計するので、既存のセーブにも効く。
- 説明文は「新しい都市の人口 +1」など。志向と建物で共通。

### TraitInfo/NewCityCultureLevel

- 同名のタグが `BuildingInfo` にもある。
- 値: `CULTURELEVEL_...`。
- 建設した都市（占領した都市は含まない）の文化を、その文化レベルの閾値（ゲーム速度ごと）まで増やす。すでに多ければそのまま。国境もその文化レベルの範囲に広がり、文化レベルの条件のある都市圏の広がり（`CityRadiusCultureLevel` など）も、最初から効く。
- 有効になるのは、志向と、建物（陳腐化していないものをどこかの都市に持つ）。その中で最も高い文化レベルを使う。
- 説明文は「新しい都市は文化レベル未熟から始まる」。

### TraitInfo/CityFoundedUnits

- 値: `<CityFoundedUnit>`（`<UnitClassType>`、`<iNumUnits>`（省略できる。既定 1）、`<CityCondition>`（v2。省略できる））のリスト。
- 都市を建設するたびに得るユニット。ユニットはそのプレイヤーの文明のユニット（文明や志向の固有ユニットに置き換わる）。`PyOnCityFounded` の後に、建設した都市に作る。
- `CityCondition`: 建設した都市が、書いた条件をすべて満たすときだけ。条件の種類は [CityEffects](#traitinfocityeffects) と同じ。新しい都市の人口と国教が決まった後に判定する。建設した都市なので、`bFormerCapital` と `bConquered` には当てはまらない。
- 艦船は、条件がなくても、海に面した都市のときだけ（内陸の都市では動けないため）。
- 最初の都市も含む。占領や取引で得た都市には付かない。
- 説明文はユニットごとに 1 行（ユニット名は既定のユニット）。条件があれば行末に付く（「（海に面した都市で）」など。艦船にはいつも付く）。
- **v1.0 の `bCoastalOnly` は v3 で削除した**: 代わりに `CityCondition` の `bCoastal` を書く。残っている XML は、ゲームが読み込むときに Schema の検査で失敗する。
- Python: `CvTraitInfo.getNumCityFoundedUnits()`、`getCityFoundedUnitClass(i)`、`getCityFoundedUnitNum(i)`。v2 で `isCityFoundedUnitCoastalOnly(i)` を削除した。

```xml
<CityFoundedUnits>
	<CityFoundedUnit>
		<UnitClassType>UNITCLASS_WORKER</UnitClassType>
		<iNumUnits>1</iNumUnits>
	</CityFoundedUnit>
	<CityFoundedUnit>
		<UnitClassType>UNITCLASS_ARCHER</UnitClassType>
		<CityCondition>
			<bCoastal>1</bCoastal>
		</CityCondition>
	</CityFoundedUnit>
</CityFoundedUnits>
```

### TraitInfo/BuildingEffects/Airlift の Text・Help・Button（v3）

- `Help`（テキストキー）は、名前の下の説明文を差し替える。
- 型: テキストキーと画像のパス。志向の `iAirlift` で空輸する都市で、空輸のボタンに出す名前とアイコンを変える。空港のある都市は通常の空輸のまま。

### TraitInfo/iDistantCityPlotHelp（v3）

- 型: int（首都からのマス数）。建設できるユニットを選んでタイルにマウスを乗せると、そこに建てた都市が「遠方の都市」（首都と別の陸地か、沿岸で首都からこのマス数以上。`CvHookUtils.isDistantCity` と同じ条件）になるかを表示する。表示だけで、効果はない。`grantNextBonus` などに渡すマス数と同じ値を書く。0（省略）は表示なし。

```xml
<iDistantCityPlotHelp>10</iDistantCityPlotHelp>
```

### TraitInfo/CityFoundedTerrains

都市を建設すると、都市のタイルと周りのタイルの地形が変わります（v3）。

- 値: `<iRange>`（都市から何マスまでか。省略すると 1）と、`<CityFoundedTerrain>`（`<TerrainType>` が `<NewTerrainType>` に変わる）のリスト。
- 丘・森などの特徴・資源・施設は残ります。山と、ほかの文明の領土のタイルは変わりません。陸を水に、水を陸に変えることはできません。
- 最初の都市も含みます。占領や取引で得た都市では起きません。変わった地形は、あとで元に戻りません。
- AI は、都市を建てる場所を、変わった後の産出で選びます。
- Python: `CvTraitInfo.getCityFoundedTerrainRange()`、`getNumCityFoundedTerrains()`、`getCityFoundedTerrainFrom(i)`、`getCityFoundedTerrainTo(i)`。

```xml
<CityFoundedTerrains>
	<iRange>1</iRange>
	<CityFoundedTerrain>
		<TerrainType>TERRAIN_TUNDRA</TerrainType>
		<NewTerrainType>TERRAIN_GRASS</NewTerrainType>
	</CityFoundedTerrain>
</CityFoundedTerrains>
```

### TraitInfo/RelocateWaterRanges

都市の移動（`ProjectInfo/RelocateDirection`）が、技術に応じて水タイルを越えられます（v2）。

- 値: `<RelocateWaterRange>`（`<TechType>` と `<iWaterPlots>`）のリスト。持っている技術の中で最も大きい値を使います。
- 移動する方向の隣が水なら、その直線上で `iWaterPlots` 以下の水を越えた、最初の陸へ移ります。隣が陸なら 1 タイルです。
- 水を越える移転先は、一度見たことのあるタイルに限ります。都市を建てられる条件は、1 タイルの移動と同じです。
- 首都と別の大陸の都市には、元のゲームの植民地の維持費がかかります。
- Python は `CvTraitInfo.getRelocateWaterPlots(iTech)`。

```xml
<RelocateWaterRanges>
	<RelocateWaterRange>
		<TechType>TECH_SAILING</TechType>
		<iWaterPlots>1</iWaterPlots>
	</RelocateWaterRange>
</RelocateWaterRanges>
```

## 占領した都市と文化による寝返り

### TraitInfo/iOccupationTimeModifier

- 同名のタグが `BuildingInfo` にもある。
- 値: 整数（%）。占領した都市の反乱期間（征服した側の値）。本体の反乱期間「(3 + 人口の 50%) × (100 − 自チームの文化の割合)%」にかける。-100 以下で反乱なし。
- 占領した都市がすでに反乱中だった場合（奪い合いの最中など）、引き継いだ残りのターンにも、同じ % をかける（「反乱なし」を -100 で書けるように）。奪還では、本体と同じく引き継がない。取引・文化による転向では、そのまま引き継ぐ。
- 有効になるのは、その志向を持つか、その建物（陳腐化していないもの）をどこかの都市に持つとき。値は足し算。
- 説明文は、たとえば「占領した都市の反乱期間 -50%」。

### BuildingInfo/iOccupationTimeModifierPerCity（v3）

- 値: 整数（%）。`iOccupationTimeModifier` と同じく、占領した都市の反乱期間を変える。違いは数え方で、その建物（陳腐化していないもの）のある自国の都市**1 つにつき**足す。`iOccupationTimeModifier` は、何都市にあっても 1 回分。
- 普通の建物に付けて、建てるほど反乱が短くなる文明を作れる。-10 なら、10 都市に建てると反乱なし。
- 志向の `iOccupationTimeModifier` とも足し合わせる。
- 説明文は、たとえば「この建造物のある自国の都市1つにつき、占領した都市の反乱期間-10%」。
- Python: `CvBuildingInfo.getOccupationTimeModifierPerCity()`、合計は `CyPlayer.getOccupationTimeModifier()`。

### TraitInfo/CultureFlip

文化による反乱と寝返りを持つノード。本体の流れは次のとおり。文化で上回られた（文化の持ち主が別チーム）占拠中でない都市は、毎ターン、`REVOLT_TEST_PROB` × (100 − ユニットの反乱防止)% の確率で判定され、`rand(cultureStrength) > cultureGarrison` なら反乱する（守備ユニットの HP が半分になる）。寝返る条件は、「都市の寝返りなし」オプションが無効、相手が元の持ち主でない（「征服後の寝返り」オプションで無視）、相手の文化による反乱が `NUM_WARNING_REVOLTS`（1）回以上、のすべて。満たさなければ、反乱回数が 1 増えて占拠される。

| タグ | 値 | 誰の | 意味 |
|---|---|---|---|
| `bNoFlip` | 真偽 | 都市の持ち主 | 寝返らない。反乱・占拠・ダメージは起きる。 |
| `bNoRevoltAndNoFlip` | 真偽 | 都市の持ち主 | 反乱の確率を 0 にするので、反乱も寝返りも起きない。 |
| `bInstantFlip` | 真偽 | 文化で上回っている側 | 反乱回数の条件だけを外し、1 回目の反乱で寝返る。オプションと元の持ち主の条件は残る。 |
| `iRevoltChance` | 整数（%） | 文化で上回っている側（合計） | `REVOLT_TEST_PROB` を (100 + 値)% にする（ユニットの反乱防止の前。0 未満にはならない）。都市画面の文化のマウスオーバーの「反乱の確率」にも反映される。 |

- 蛮族の都市は、本体どおり常に寝返る。
- 説明文は行ごとに出る。志向が `bNoFlip` と `bNoRevoltAndNoFlip` の両方を持つ場合は、後者だけ出る。
- Python: `CvTraitInfo.isNoCultureFlip()`、`isNoRevoltAndNoCultureFlip()`、`isInstantCultureFlip()`、`getCultureRevoltChance()`、と `CyPlayer` の同名の関数。

```xml
<CultureFlip>
	<bNoFlip>1</bNoFlip>
	<iRevoltChance>-50</iRevoltChance>
</CultureFlip>
```

## 都市の建物と遺産

### TraitInfo/CityPlotBuildingProductionModifiers

- 値: `<CityPlotBuildingProductionModifier>` のリスト。省略できる。
- 都市圏の地形・地形の特徴のタイル 1 つにつき、対象の建物の生産（%）。
- 各項目は次を持つ。
  - タイルの条件: `TerrainType`・`FeatureType`（どちらかか、両方。両方なら両方に当てはまるタイル）
  - 対象（どれか 1 つ）: `BuildingClassType`、`SpecialBuildingType`、`bReligiousBuildings`（宗教の建物すべて。寺院・僧院・大聖堂など）、`bWorldWonders`（世界遺産すべて）
  - `iProductionModifier`
- 数えるタイルは、都市圏のうち自国の領土のもの。都市のタイルは数えない。働いているかは問わない。
- 丘陵は `TERRAIN_HILL` と下の地形の両方、山岳は `TERRAIN_PEAK` として数える。施設の下に残る地形の特徴（`FeatureEffects/Maintain`）も数える。
- そのつど数えるので、タイルが変わるとすぐに変わる。生産の内訳に行が出る。
- Python: `CyCity.countCityPlots(eTerrain, eFeature)`、`getCityPlotBuildingProductionModifier(eBuilding)`。

```xml
<CityPlotBuildingProductionModifiers>
	<CityPlotBuildingProductionModifier>
		<TerrainType>TERRAIN_HILL</TerrainType>
		<bReligiousBuildings>1</bReligiousBuildings>
		<iProductionModifier>5</iProductionModifier>
	</CityPlotBuildingProductionModifier>
</CityPlotBuildingProductionModifiers>
```

### TraitInfo/iWonderGreatPeopleTurns、iWonderProductionCulturePercent

プレイヤーの都市が、世界遺産を生産で完成させたとき:

- `iWonderGreatPeopleTurns`（整数）: その遺産の偉人ポイント（`iGreatPeopleRateChange`）× N ターン分を、その都市の偉人ポイントと、その偉人の種類のポイントの両方に足す。補正なし。ゲーム速度の `iGreatPeoplePercent` をかける。
- `iWonderProductionCulturePercent`（整数、%）: その遺産の生産コスト（ゲーム速度に合う）の N% を、その都市の文化に足す。
- 征服で得た遺産、大預言者が建てる聖地、設立で置かれる企業の本社は、生産で完成しないので対象外。
- どちらも、イベントログにメッセージが出る。
- Python: `CvTraitInfo` の同名の getter。

### TraitInfo/NationalWonderMaxChanges

- 値: `<NationalWonderMaxChange>`（`<BuildingClassType>` と `<iMaxChange>`（足す数。負なら減る。上限は 0 未満にならない））のリスト。
- 国家遺産を建てられる数を増やす。建物クラスの `iMaxPlayerInstances` に足す。上限のない建物（-1）には効かない。
- AI も同じ判定で建てる。建物の説明の「あと N 個建設できます」も、増えた数で出る。ゲーム開始前（プレイヤーなし）の説明は、本体の数のまま。
- 志向を失って上限より多く持っている場合、建物は残る（新しく建てられないだけ）。
- `bGovernmentCenter` の建物が複数あると、遠い都市の維持費は、いちばん近い政府の中心からの距離で決まる（本体の計算のまま）。
- 説明文は、たとえば「紫禁城を 3 つまで建設できる」。
- Python: `CyPlayer.getMaxPlayerBuildingClassInstances(eBuildingClass)`、`CvTraitInfo.getNationalWonderMaxChange(eBuildingClass)`。

```xml
<NationalWonderMaxChanges>
	<NationalWonderMaxChange>
		<BuildingClassType>BUILDINGCLASS_FORBIDDEN_PALACE</BuildingClassType>
		<iMaxChange>2</iMaxChange>
	</NationalWonderMaxChange>
</NationalWonderMaxChanges>
```

### TraitInfo/WonderReplica（v3）

ほかの文明の都市にある世界遺産を、自国にも 1 つずつ建てられるノードです。元のゲームでは、世界遺産は世界に 1 つだけです。

| タグ | 意味 |
|---|---|
| `iCostModifier` | 複製の生産コスト（%）。50 なら 1.5 倍。省略すると原本と同じ。 |
| `bDefeatedOnly` | 1 なら、破った文明の遺産だけ。破った文明とは、自国の属国か、自国がその文明の都市を奪って持っている相手。 |

- 中のタグを書かずに `<WonderReplica/>` だけでも働きます。
- 原本のある都市を、自分のチームが見つけている必要があります。技術や地形など、ほかの条件は元のゲームのままです。
- 原本が都市ごとなくなった遺産は建てられません。使徒座聖堂と国連も建てられません。
- 複製は原本と同じ建物です。無料の技術や黄金時代など、完成したときの効果も起きます。
- 遺産競争に負けても、その都市を見つけていれば、生産はゴールドにならずに複製として続きます。
- **AI:** 同じ条件で複製を建てます。
- 建物の説明に「世界遺産の複製」と出ます。
- Python: `CvTraitInfo.isWonderReplica()`・`getWonderReplicaCostModifier()`・`isWonderReplicaDefeatedOnly()`、`CyPlayer.canReplicateWonder(eBuildingClass)`・`isWonderReplica(eBuilding)`。

```xml
<WonderReplica>
	<iCostModifier>50</iCostModifier>
	<bDefeatedOnly>1</bDefeatedOnly>
</WonderReplica>
```

## 都市の条件ごとの効果（v2）

### TraitInfo/CityEffects

- 値: `<CityEffect>` のリスト。各項目は、条件 `<CityCondition>` と効果のタグを持つ。条件を満たす都市にだけ、その項目の効果が出る。
- `CityCondition`（`iMinPopulation`・`iMaxPopulation`・`iMinReligions` は整数、ほかは真偽。書いたものをすべて満たす都市。`CityCondition` を書かなければ全都市）:
  - `bCapital`: 首都。
  - `bCoastal`: 海に面した都市（港を建てられるのと同じ判定。小さい湖は入らない）。
  - `bFreshWater`: 淡水のある都市（川・湖・オアシス。志向の水道と、下の淡水の効果も）。
  - `bRiver`: 川沿いの都市。
  - `bFormerCapital`: ほかの文明の首都だった都市。都市は、最後にその都市を首都にしたプレイヤーを覚える。首都にしたときに記録し、都市の持ち主が変わるとき（征服・取引・文化による寝返り・解放）に、新しい持ち主へ引き継ぐ。記録が今の持ち主以外の都市が対象。占領した首都も、相手が遷都する前の古い首都も入る。自分が遷都で離れた首都は入らない。自分の首都を奪われて取り返したときも入らない。
  - `bHills`: 丘陵の都市。
  - `bOverseas`: 海外の都市（首都と別の地域。地域は [trait-territory.md](trait-territory.md)）。遷都すると、どの都市が海外かも変わる。
  - `bConquered`: 占領した都市。今の持ち主が征服で得た、ほかのプレイヤー（蛮族も）が建てた都市。取引・贈与・文化による寝返りで得た都市は入らない。自分が建てた都市を奪われて取り返したときも入らない。
  - `bStateReligion`: 持ち主の国教が広まっている都市。国教がなければ、どの都市も当てはまらない。
  - `iMinPopulation`: 人口が N 以上の都市（0 は条件なし）。
  - `iMaxPopulation`（v3）: 人口が N 以下の都市（0 は条件なし）。
  - `iMinReligions`（v4）: 宗教が N 個以上ある都市（0 は条件なし）。
- 効果のタグ（社会制度・建物と同じ名前のものは、効果も同じ）。同じ効果を持つ項目がいくつも当てはまる都市では、値を合計する:
  - `iHappiness`（整数）: 幸福。合計がマイナスなら不満になる。
  - `iHealth`（整数）: 衛生。合計がマイナスなら不衛生になる。
  - `iFreeSpecialist`（整数）: 無償の専門家（種類は自由）。マイナスの値は、建物などで得たほかの無償の専門家を減らす。市民は減らない。
  - `iTradeRoutes`（整数）: 交易路の数。ほかの交易路と合わせて、`MAX_TRADE_ROUTES` が上限。
  - `bFreshWater`（真偽、v3）: 都市のタイルが淡水になる。淡水の衛生（元のゲームでは +2）が付き、官吏（灌漑を広げる技術）のあとは、都市から上下左右の農場へ灌漑が広がる（丘陵の都市からは広がらない。元のゲームの規則）。川ができるわけではないので、条件の `bRiver`・水車・堤防などには効かない。
  - `bAddsFreshWater`（真偽、v3）: 都市のタイルに加えて、隣の 8 タイルも淡水になる（オアシスの隣と同じ）。官吏の前でも、そこに農場を作れる。隣のタイルに別の都市があれば、その都市にも淡水の衛生が付く（ほかの文明の都市も）。
  - `bFreshWater` と `bAddsFreshWater` は、`CityCondition` に `bFreshWater` を書いた項目では働かない。
  - `iFreeCitizen`（整数、v3）: 無償の市民。人口に含まれずにタイルで働く市民で、食料を消費せず、不満や不衛生の原因にもならない。専門家にはならない。合計が負なら 0 人。
  - `FreeCitizenPlots`（v3）: `iFreeCitizen` の市民が働けるタイル。`bUnimproved`（真偽。施設のないタイル。水域も入る）と、`Improvements`（`<ImprovementType>` のリスト）のどちらかに当てはまるタイルで働ける。書かなければ、どのタイルでも働ける。いくつもの項目が当てはまる都市では、人数は合計し、働けるタイルはどれかの項目が許すものになる。都市は、無償の市民を一番良いタイルに自動で置く。都市画面では、人口の市民と同じようにタイルのクリックで動かせる。
  - `YieldChanges`（`<iYield>` のリスト）: 都市の産出に足す固定値。建物などの % が掛かる。
  - `CommerceChanges`（`<iCommerce>` のリスト）: 都市の商業に足す固定値。建物などの % が掛かる。
  - `PopulationYieldPercents`（`<iYield>` のリスト）: その都市の人口 1 につき足す産出。単位は 1/100（50 なら人口 2 につき +1）。合計してから切り捨てる。怒っている市民も数える。
  - `PopulationCommercePercents`（`<iCommerce>` のリスト）: その都市の人口 1 につき足す商業。単位は 1/100。商業は端数も数えるので、切り捨てない。
  - `YieldModifiers`（`<iYield>` のリスト）: 産出の補正（%）。
  - `CommerceModifiers`（`<iCommerce>` のリスト）: 商業の補正（%）。
  - `TerrainYieldPercents`: `<TerrainYieldPercent>`（`<TerrainType>` と `<Yields>`）のリスト。単位は 1/100。都市圏にあるその地形のタイル（自国の領土だけ。都市のタイルも数える）1 つにつき、都市の産出に足す（合計してから切り捨て）。タイルそのものの産出は変わらない。ターンの初めと、志向や都市の条件（首都・人口・宗教など）が変わったときに更新される。
  - `BuildingProductionModifiers`: `<BuildingProductionModifier>`（`<BuildingClassType>` と `<iProductionModifier>`）のリスト。建物クラスの生産（%）。
  - `NearbyCityCommerce`: 志向の直下の同名のタグ（[経済](trait-economy.md#traitinfonearbycitycommerce)）と同じ。条件を満たす都市だけが受け取る。
- そのつど計算するので、既存のセーブにも効き、遷都・都市の獲得・人口や宗教の変化にすぐに従う。淡水は、既存のセーブでは次のターンから効く。
- 説明文は効果ごとに 1 行で、行末に条件が付く（「（首都で）」「（全都市で）」「（次のすべてに当てはまる都市で: 海に面した都市、川沿いの都市）」）。都市の内訳にも行が出る。
- **v1.0 の旧タグ（v3 で削除）**: v2 では次のタグを `CityEffects` の項目に読み替えていたが、v3 では読まず、残っている XML はゲームが読み込むときに Schema の検査で失敗する。`CityEffects` に書く（`<CapitalTerrainYieldPercent>` は `<TerrainYieldPercent>`、`<FormerCapitalBuildingProductionModifier>` は `<BuildingProductionModifier>` になる）。[CityFoundedUnits](#traitinfocityfoundedunits) の `bCoastalOnly` も削除した。
  - `CapitalYieldModifiers`・`CapitalCommerceModifiers`・`CapitalTerrainYieldPercents` → `bCapital` の項目の `YieldModifiers`・`CommerceModifiers`・`TerrainYieldPercents`
  - `FormerCapitalBuildingProductionModifiers` → `bFormerCapital` の項目の `BuildingProductionModifiers`
  - `NearbyCityCommerce` の `bDoubleInCapital` → 同じ `NearbyCityCommerce` を持つ `bCapital` の項目をもう 1 つ
- v1.0 の `CapitalYieldModifiers`・`CapitalCommerceModifiers` を持つ志向で始めた v1.0 のセーブは、その志向を `CityEffects` に書き直して続けると、首都の分が二重になる。新しいゲームで始める。
- Python: `CvTraitInfo.getNumCityEffects()`、`CyCity.getCityEffectBuildingProductionModifier(eBuilding)`、`isFreshWaterCity(bAround)`、`getFreeCitizens()`、`getWorkingFreeCitizens()`、`isFreeCitizenPlot(pPlot)`、`getFormerCapitalOwner()`、`isFormerForeignCapital()`。v2 で次を削除した: `CvTraitInfo.getCapitalYieldModifier(i)`、`getCapitalCommerceModifier(i)`、`getCapitalTerrainYieldPercent(iTerrain, iYield)`、`getFormerCapitalBuildingProductionModifier(iBuildingClass)`、`getNearbyCityRange()`、`getNearbyCityCommerce(i)`、`isNearbyCityDoubleInCapital()`、`CyCity.getFormerCapitalBuildingProductionModifier(eBuilding)`。

```xml
<CityEffects>
	<CityEffect>
		<CityCondition>
			<bCapital>1</bCapital>
		</CityCondition>
		<iHappiness>2</iHappiness>
		<iTradeRoutes>1</iTradeRoutes>
		<bFreshWater>1</bFreshWater>
		<YieldModifiers>
			<iYield>0</iYield>
			<iYield>25</iYield>
		</YieldModifiers>
		<TerrainYieldPercents>
			<TerrainYieldPercent>
				<TerrainType>TERRAIN_DESERT</TerrainType>
				<Yields>
					<iYield>50</iYield>
					<iYield>0</iYield>
					<iYield>100</iYield>
				</Yields>
			</TerrainYieldPercent>
		</TerrainYieldPercents>
	</CityEffect>
	<CityEffect>
		<CityCondition>
			<bCoastal>1</bCoastal>
			<bRiver>1</bRiver>
		</CityCondition>
		<CommerceModifiers>
			<iCommerce>0</iCommerce>
			<iCommerce>50</iCommerce>
		</CommerceModifiers>
	</CityEffect>
	<CityEffect>
		<iFreeCitizen>1</iFreeCitizen>
		<FreeCitizenPlots>
			<bUnimproved>1</bUnimproved>
			<Improvements>
				<ImprovementType>IMPROVEMENT_FARM</ImprovementType>
			</Improvements>
		</FreeCitizenPlots>
	</CityEffect>
	<CityEffect>
		<CityCondition>
			<bStateReligion>1</bStateReligion>
			<iMinPopulation>6</iMinPopulation>
		</CityCondition>
		<iFreeSpecialist>1</iFreeSpecialist>
		<PopulationCommercePercents>
			<iCommerce>0</iCommerce>
			<iCommerce>50</iCommerce>
		</PopulationCommercePercents>
		<CommerceModifiers>
			<iCommerce>10</iCommerce>
		</CommerceModifiers>
	</CityEffect>
	<CityEffect>
		<CityCondition>
			<bFormerCapital>1</bFormerCapital>
		</CityCondition>
		<BuildingProductionModifiers>
			<BuildingProductionModifier>
				<BuildingClassType>BUILDINGCLASS_GREAT_PALACE</BuildingClassType>
				<iProductionModifier>100</iProductionModifier>
			</BuildingProductionModifier>
		</BuildingProductionModifiers>
	</CityEffect>
</CityEffects>
```

### TraitInfo/TimeZones（v3）

地図を東西に同じ幅の「時間帯」に分け、自分の都市がある時間帯 1 つにつき、首都の産出を増やします。

| 子要素 | 内容 |
|---|---|
| `iNumZones` | 時間帯の数。省略時は 12 |
| `iMinLandPlots` | 陸のタイル（山を除く）がこの数より少ない時間帯を「海の時間帯」にする。海の時間帯は、自分の船が一度入れば、都市がなくても、そのあとずっと数える。省略時は 0（海の時間帯なし）。使うときの `iNumZones` は 31 まで |
| `YieldModifiers` | 時間帯 1 つにつき首都の産出に足す %。`<iYield>` を食料・生産・商業の順に並べる |
| `CommerceModifiers` | 時間帯 1 つにつき首都の商業に足す %。`<iCommerce>` を金・研究・文化・諜報の順に並べる |

- 同じ時間帯に都市がいくつあっても 1 つと数えます。都市を失うと減り、首都が移ると新しい首都に付きます。
- 地図の幅で割るので、どの大きさの地図でも時間帯の数は同じです。標準の大きさの地図（幅 84）を 12 に分けると、1 つは 7 タイルです。
- 志向を持つプレイヤーが開拓者（か、開拓者を乗せた船）を選ぶと、探索済みのタイルに時間帯が縞模様で出ます。自分の都市がない時間帯は黄、数えている時間帯は緑、まだ自分の船が入っていない海の時間帯は青です。タイルの説明にも時間帯の番号が出ます。
- 決まった数の時間帯に都市を持ったときの効果は、[Actions](actions.md) の `OnTimeZones` と `iTimeZones` で書きます。
- AI は、自分の都市がない時間帯の候補地を少し優先します。海の時間帯のために船を送ることはありません。
- Python: `CvTraitInfo.getNumTimeZones()`・`getSeaZoneLand()`・`getTimeZoneYieldModifier(eYield)`・`getTimeZoneCommerceModifier(eCommerce)`、`CyPlayer.getNumTimeZones()`・`getTimeZone(iX)`・`isCityTimeZone(iZone)`・`isSeaTimeZone(iZone)`・`isTimeZoneHeld(iZone)`（その時間帯を数えているか）・`getNumCityTimeZones()`・`getTimeZoneRecord()`

例: 時間帯 1 つにつき首都の生産と商業 +5%。12 の時間帯すべてに都市を持つと、黄金時代が 1 回始まる。

```xml
<TimeZones>
	<iNumZones>12</iNumZones>
	<YieldModifiers>
		<iYield>0</iYield>
		<iYield>5</iYield>
		<iYield>5</iYield>
	</YieldModifiers>
</TimeZones>
<Actions>
	<Action>
		<When>OnTimeZones</When>
		<If>
			<iTimeZones>12</iTimeZones>
		</If>
		<Do>
			<iGoldenAgePercent>100</iGoldenAgePercent>
		</Do>
	</Action>
</Actions>
```

### TraitInfo/FoodSharing（v3）

交易網でつながった自分の都市どうしで、毎ターン、余った食料を分け合います。余った食料とは、都市が産出する食料から、市民が食べる分と不衛生の分を引いたもの（都市画面の毎ターンの「+N」）です。

| タグ | 内容 |
|---|---|
| `iPercent` | 都市の余った食料のうち、集める割合（%） |
| `iFullCityPercent` | 人口が増えると怒る市民が出る都市の、余った食料のうち、集める割合（%）。省くと `iPercent` と同じ |
| `iDeliveryBonus` | 届く食料が増える割合（%）。50 なら、10 を送ると 15 届く。省くと 0 |

- まず、食料が足りない都市に、人口の少ない順に渡します。残りは、成長できる都市に、人口の少ない順に、そのターンに成長できる分まで渡します。
- 食料は、余りの多い都市から取ります。合計は変わりません。端数は切り捨てます。どの都市も受け取れない分は、元の都市に残ります。
- 「成長できる都市」には、人口が増えると怒る市民が出る都市、「成長を避ける」を選んだ都市、開拓者や労働者を作っている都市は入りません。
- 反乱中と無政府状態の都市は、出しも受け取りもしません。
- 都市画面の食料の行と、人口のバーの説明に、受け取る量か送る量が出ます。
- AI の都市でも自動で働きます。元のゲームでは、AI と市民の自動配置は、人口が増えると怒る市民が出る都市で食料を作るのをやめます。この志向があると、食料を受け取れる都市がほかにある間は、食料を生産力と同じ価値で数えます。
- Python: `CvTraitInfo.getFoodSharingPercent()`・`getFoodSharingCappedPercent()`・`getFoodSharingDeliveryBonus()`、`CyCity.getSharedFood()`（送るときはマイナス）

```xml
<FoodSharing>
	<iPercent>30</iPercent>
	<iFullCityPercent>100</iFullCityPercent>
</FoodSharing>
```


### TraitInfo/SeaCities（v3）

海の文明のための、都市を建てる場所のきまりです。

| タグ | 内容 |
|---|---|
| `bFoundInOcean` | 真偽。船に乗った開拓者が、外洋で都市を建てられる。タイルは島になり、周りの外洋は近海に変わる |
| `IslandTerrain` | 島の地形（`TERRAIN_PLAINS` など）。省くと草原 |
| `bIslandHills` | 真偽。島を丘陵にする |
| `bNoInlandCities` | 真偽。海に面していない陸に、都市を建てられない |

- 船が外洋にいるときに、船ではなく開拓者を選ぶと、都市の建設のボタンが出ます。船とほかの積み荷は、できた都市の港に残ります。
- できるのはふつうの沿岸の都市です。船・灯台・港を作れ、別の大陸の都市として交易路の利益も増えます。島の都市圏はほとんどが海なので、生産力は低くなります。
- 建てられるのは、陸と隣り合っていない、氷のない外洋です。同じ大陸でなくても、ほかの都市から 2 タイル（`iMinCityRangeChange` で変わる）より離れている必要があります。タイルに資源があれば消えます。
- `bNoInlandCities` があっても、征服や取引で得た内陸の都市は持てます。海のない地図では働きません。
- AI は、外洋に出られる船を作れるようになると、自分の都市の近くの外洋にも都市を建てます。
- 都市を建てたときに周りの海へ資源を湧かせるには、`PyOnCityFounded` で [`addCityBonuses`](trait-hooks.md) を使います。
- Python: `CvTraitInfo.isFoundInOcean()`・`getIslandTerrain()`・`isIslandHills()`・`isNoInlandCities()`、`CyPlayer.isFoundInOcean()`・`isNoInlandCities()`

```xml
<SeaCities>
	<bFoundInOcean>1</bFoundInOcean>
	<IslandTerrain>TERRAIN_PLAINS</IslandTerrain>
	<bIslandHills>1</bIslandHills>
	<bNoInlandCities>1</bNoInlandCities>
</SeaCities>
<PyOnCityFounded>addCityBonuses(pCity, ['BONUS_FISH', 'BONUS_CRAB', 'BONUS_CLAM'], 2, 'IMPROVEMENT_FISHING_BOATS', 1)</PyOnCityFounded>
```
