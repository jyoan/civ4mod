# ユニットのタグ

この Mod が `Assets\XML\Units\CIV4UnitInfos.xml` に足したタグ。このために Schema の `CIV4UnitSchema.xml` を Mod に加えてあるので、タグは Schema の順序で書く。タグはすべて省略できる。省略すると 0・偽・「なし」になる。

## UnitInfo/PrereqOrTraits

同じ名前のタグが `BuildingInfo`（`CIV4BuildingInfos.xml`）と `CivicInfo`（`CIV4CivicInfos.xml`）にもあり、同じように働く。

- 値: `<TraitType>` のリスト。省略できる。
- 列挙した志向の**どれか 1 つ**を持つプレイヤーだけが、そのユニットを生産・建物を建設・社会制度を採用できる。志向は指導者のものでも文明のものでもよい。
- ユニット・建物は、条件を満たさないプレイヤーの生産の一覧に出ない。社会制度は採用できず、社会制度の画面の一覧にも出ない。
- 止めるのは生産・建設・採用だけ。無料で配られるもの（開始ユニット、文明の無料建物、技術の無料ユニット、世界遺産の無料建物、イベント）は止めない。
- アップグレード先のユニットと、偉人が建てる建物は、生産の判定を通るので制限される。
- 説明文は「必要条件: A または B」（志向名はリンク）。ペディアでは常に、ゲーム中は条件を満たさないときだけ出る。
- そのつど判定するので、既存のセーブにも効く。
- 位置は、ユニット・建物は `PrereqBonuses` の後、社会制度は `TechPrereq` の後。

```xml
<PrereqOrTraits>
	<TraitType>TRAIT_INDUSTRIOUS</TraitType>
	<TraitType>TRAIT_ORGANIZED</TraitType>
</PrereqOrTraits>
```

## UnitInfo/CityPrereqs

ユニットを生産する都市への条件。同じノード・同じタグが `BuildingInfo` にもあり、同じように働く。

ノードの中では、リストは「どれか 1 つ」、別々のタグは**すべて**必要。

| タグ | 値 | 意味 |
|---|---|---|
| `iPopulation` | 整数 | 都市の人口がこの値以上。 |
| `CultureLevel` | `CULTURELEVEL_...` | 都市の文化レベルがこの値以上。 |
| `OrTerrains` | `<TerrainType>` のリスト | 都市圏にこれらの地形のどれかがある。`TERRAIN_HILL`・`TERRAIN_PEAK` は丘陵・山岳のタイルを指す（丘陵のタイルは元の地形が別でも丘陵として数える。山岳のタイルは `TERRAIN_PEAK` だけ）。 |
| `OrFeatures` | `<FeatureType>` のリスト | 都市圏にこれらの地形の特徴のどれかがある。 |
| `RawVicinityBonuses` | `<BonusType>` のリスト | 都市圏にこれらの資源のどれかがある（未開発でもよい）。チームから見えている資源だけ数える。 |
| `VicinityBonuses` | `<BonusType>` のリスト | 都市圏にこれらの資源のどれかがあり、開発済み（その施設があり、チームが使える技術を持つ）。交易網への接続は問わない。 |
| `OrImprovements` | `<ImprovementType>` のリスト | 都市圏にこれらの施設のどれかがある。 |

- 都市圏は都市の今の作業半径（3 周目も数える）で、都市の持ち主のチームのタイルだけを数える。別の都市が働かせているタイルも数える。
- リストが空か省略なら、調べない。
- 地形・地形の特徴・未開発の資源は、満たすまで生産の一覧に出ない。開発済みの資源・施設・文化レベル・人口は灰色で出る。
- 人口は、生産の列に入れるときだけ確かめる。ほかの条件は生産中も確かめ、満たさなくなったユニットは列から外れる。
- アップグレードは本体と同じく、新しいユニットを生産できる都市が要る。都市の中や近くでアップグレードするユニットは、条件を満たす都市が要る。
- AI も条件を守る。
- 説明文は、たとえば「必要条件: 都市圏に 森 または ジャングル」。ペディアでは常に、ゲーム中は満たしていない条件だけ出る。
- そのつど判定するので、既存のセーブにも効く。

```xml
<CityPrereqs>
	<iPopulation>3</iPopulation>
	<CultureLevel>CULTURELEVEL_FLEDGLING</CultureLevel>
	<OrFeatures>
		<FeatureType>FEATURE_FOREST</FeatureType>
		<FeatureType>FEATURE_JUNGLE</FeatureType>
	</OrFeatures>
	<VicinityBonuses>
		<BonusType>BONUS_IRON</BonusType>
		<BonusType>BONUS_COPPER</BonusType>
	</VicinityBonuses>
</CityPrereqs>
```

## UnitInfo/iStationedAttitudeChange

- 値: 整数。既定 0。
- そのユニットがほかのプレイヤーの都市のタイルにいる間、その都市の持ち主（AI）の、ユニットの持ち主への態度が、この値だけ上がる（負なら悪化）。使節に使う。
- 都市ごと・ユニットごとに足し合わせる。見えないユニット（スパイなど）も数える。
- 外交画面の態度の内訳に「+3: 都市に滞在する使節による印象」と出る。
- ユニットの説明（ペディア・生産の候補・マップ上のユニット）に「ほかの文明の都市にいる間、その文明の態度 +3」と出る。

## UnitInfo/iUpgradeDiscount

- 値: 整数（%）。既定 0。
- そのユニット**から**アップグレードするときの費用の割引率。100 で無料、負なら割増。
- 昇進の割引と、志向・社会制度の `UnitCombatUpgradeDiscounts` に**足し算**して、1 回で引く。合計 100% 以上で無料。
- `UnitCombatUpgradeDiscounts` と違い、兵科のないユニット（偉人など）にも効く。
- Python の `getUpgradePriceOverride` が値を返したときは、そちらが優先される（本体どおり）。
- ユニットの説明に「アップグレードに必要な資金 -100%」と出る。

## UnitInfo/iGreatWorkOccupationTurns

- 値: 整数。既定 0。
- 偉人の傑作（`iGreatWorkCulture`）を作ったときの、都市の反乱（占領）の扱い。0 は本体どおり反乱を終わらせる。1 以上の N なら、反乱の期間を N ターン短くするだけ。
- 傑作の文化の量と、文化の更新のタイマーは本体のまま。
- ユニットの説明の傑作の行の下に「大作は反乱を終わらせず、反乱の期間を N ターン短くする」と出る。
- 偉人の 3 つの任務（`iBaseHurry`・`iBaseTrade`・`iGreatWorkCulture`）は、本体でも偉人かどうかを見ない。値を書けば、労働者のような偉人でないユニットも使える。新しいコードは要らない。

## UnitInfo/iCostGrowthPercent、CostGrowthUnitClasses

- 値: `iCostGrowthPercent` は整数（%）、`CostGrowthUnitClasses` は `<UnitClassType>` のリスト。どちらも省略できる。
- 列挙したユニットクラスのユニットを都市で完成させるたびに、このユニットの生産コストが `iCostGrowthPercent`% ずつ**複利**で増える。50 なら 1.5 倍ずつ（基本コスト 40 が 60、90、135…）。
- 数えるのは、プレイヤーごとの「都市で完成させた数」。死んだり定住したりしても減らない。イベント・呪文・買収で得たユニットは数えない。
- 世界ユニット（`iMaxGlobalInstances` が 1）のように、クラスごとに 1 体しか作れないユニットを、まとめて 1 つの系列として数えるために使う。`iInstanceCostModifier` は今いる数を数えるので、この用途には使えない。
- ユニットの説明に「作るたびにコストが 50% ずつ増える（複利）」と出る。

```xml
<iCostGrowthPercent>50</iCostGrowthPercent>
<CostGrowthUnitClasses>
	<UnitClassType>UNITCLASS_PHILOSOPHER_A</UnitClassType>
	<UnitClassType>UNITCLASS_PHILOSOPHER_B</UnitClassType>
</CostGrowthUnitClasses>
```

## UnitInfo/EraCombats（v3）

- 値: `<EraCombat>` のリスト。それぞれに `<EraType>` と `<iCombat>` を書く。
- 持ち主の今の時代の値が、ユニットの戦闘力になる。持ち主が新しい時代に入ると、その種類のユニットは、アップグレードしなくても、すべて新しい戦闘力になる。
- リストにない時代では、ふつうの `iCombat` が戦闘力になる。`iCombat` も書き、0 にはしない（0 のユニットは戦えない）。
- ユニットの説明に「戦闘力は時代で変わる: 古代 3, 古典時代 4」のように出る。

```xml
<EraCombats>
	<EraCombat>
		<EraType>ERA_ANCIENT</EraType>
		<iCombat>3</iCombat>
	</EraCombat>
	<EraCombat>
		<EraType>ERA_CLASSICAL</EraType>
		<iCombat>4</iCombat>
	</EraCombat>
</EraCombats>
```

## UnitInfo/bAttackOnlyInOwnBorders（v3）

- 値: 0 か 1。既定 0。
- 自分の領土のタイルでだけ攻撃できる。領土の外では、敵のユニットがいるタイルや敵の都市に入れない。ほかのタイルには自由に行け、攻撃されたときはどこでも守る。
- ユニットの説明に「自分の領土の外では攻撃できない」と出る。

```xml
<bAttackOnlyInOwnBorders>1</bAttackOnlyInOwnBorders>
```

## UnitInfo/bNoGrantedExperience（v4）

- 値: 0 か 1。既定 0。
- よそから与えられる経験値を受け取らない: 大将軍が同じタイルのユニットに分ける経験値と、部族の村の経験値。大将軍はこのユニットを数えず、ほかのユニットだけで分ける。
- 戦闘、昇進の `FreeXP`、`Actions` と Python で得る経験値は、そのまま入る。
- 戦えないユニットが昇進を取れるとき（時間や出来事で育つ総督など）に付ける。付けないと、大将軍と 2 人だけのタイルで、大将軍の経験値をすべて受け取れる。

```xml
<bNoGrantedExperience>1</bNoGrantedExperience>
```

## UnitInfo/RefugeImprovements（v3）

- 値: `<RefugeImprovement>`（施設の名前）のリスト。
- AI の労働者と、自動化した労働者のためのタグ。2 タイル以内に敵が来ると、自分の領土の 6 タイル以内にある、いちばん近いこの施設へ行ってこもる。なければ、本体と同じく都市へ戻る。プレイヤーが手で動かす労働者には効かない。
- 戦える労働者を、上の 2 つのタグと一緒に作るために使う。そのようなユニットには、本体の次のタグも要る。
	- `iCombatLimit` は 100。本体の労働者は 0 で、0 のユニットは一度も攻撃できない。
	- `NotUnitAIs` に、`UNITAI_WORKER` 以外のすべての役割を書く。書かないと、AI が戦闘や探索にも使い、そのユニットは自動化できない。

```xml
<RefugeImprovements>
	<RefugeImprovement>IMPROVEMENT_FORT</RefugeImprovement>
</RefugeImprovements>
```

## UnitInfo/Actions と Python のフック（v3）

その種類のユニットに何かが起きたとき（生まれた、死んだ、戦闘に勝った・負けた、撤退した、ターンの初め、1 歩進んだ、施設や道を作った、略奪した、都市を占領した、昇進を得た）に効果を起こせる。`UnitInfo/Actions` に XML だけで書く方法と、`PyOnCreated` などの Python のフックがある。どちらも [actions.md](actions.md) を参照。

```xml
<Actions>
	<Action>
		<When>OnImprovementBuilt</When>
		<Do>
			<iGold>5</iGold>
		</Do>
	</Action>
</Actions>
```

## Python

- `CvUnitInfo.getPrereqPopulation()`、`getNumPrereqOrTerrains()`、`getPrereqOrTerrain(i)`、ほかの `CityPrereqs` のリストにも同じ形の関数がある。
- `CvUnitInfo.getStationedAttitudeChange()`、`getUpgradeDiscount()`、`getCostGrowthPercent()`。
