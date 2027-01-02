# 志向のタグ（軍事）

この Mod が `CIV4TraitInfos.xml` の `TraitInfo` に足したタグ（Schema は `CIV4CivilizationsSchema.xml`）のうち、ユニット・戦闘・征服・昇進・経験値・維持費に関するもの。すべて省略できる。省略すると 0・偽・空のリストになる。タグは Schema の順序で書く。志向の章に共通する規則（志向の値は合計される、`<iYield>` と `<iCommerce>` の順序）は `trait-economy.md` と同じ。

いくつかのノードは、ほかの章と共有している。`Conquest` と `Borders` のタグは `trait-territory.md` と `trait-economy.md` にもあり、`GoldenAge` は `trait-economy.md` にある。

## ユニットの昇進

### TraitInfo/FreePromotionSets

- 値: `<FreePromotionSet>` のリスト。省略できる。
- 志向が、生産したり得たりしたユニット（新しく作られるユニット。既存のセーブでも新しいユニットには効く）に昇進を与える。志向の `FreePromotions`・`FreePromotionUnitCombats` と併用できる。
- 各組は `<FreePromotions>`（必須。昇進のリスト）と、**どのユニットに**与えるかの指定を持つ。指定はすべて省略できる。

| タグ | 意味 |
|---|---|
| `FreePromotionUnitCombats` | 兵科のリスト（既存のタグと同じ書式）。 |
| `FreePromotionUnitClasses` | `<UnitClassType>` のリスト。兵科のない労働者や開拓者も指定できる。 |
| `bFreePromotionNoUnitCombat` | 兵科のないユニットすべて。労働者、開拓者、宣教師、幹部、偉人、スパイ、作業船など。 |
| `bFreePromotionAllUnitCombats` | 兵科のあるユニットすべて（戦闘ユニット）。 |
| `FreePromotionDomains` | `<DomainType>` のリスト。書くと、その領域のユニットだけに絞る（ほかの指定にも効く）。`bFreePromotionAllUnitCombats` だけで領域を書かなければ、全領域（陸・海・空）。 |

- どれかの指定に当てはまるユニットが、組の昇進をすべて得る。
- その兵科が本来取れる昇進かは確かめない。
- `bFreePromotionAllUnitCombats` は、昇進の戦闘力の効果を全戦闘ユニットに与えるときに使う。

```xml
<FreePromotionSets>
	<FreePromotionSet>
		<FreePromotions>
			<PromotionType>PROMOTION_EXAMPLE</PromotionType>
		</FreePromotions>
		<bFreePromotionAllUnitCombats>1</bFreePromotionAllUnitCombats>
		<FreePromotionDomains>
			<DomainType>DOMAIN_LAND</DomainType>
		</FreePromotionDomains>
	</FreePromotionSet>
</FreePromotionSets>
```

### TraitInfo/StackPromotions

- 値: `<StackPromotion>` のリスト。省略できる。
- 自分の別のユニットが同じタイルにいる間、ユニットが昇進を得る（随行。たとえば、大将軍が軍に昇進を与える）。各組は次を持つ。

| タグ | 意味 |
|---|---|
| `StackUnitClasses` | 必須。`<UnitClassType>` のリスト。どれか 1 つの自分のユニットがタイルにいれば、その組が有効になる。 |
| `StackPromotionTypes` | 必須。`<PromotionType>` のリスト。昇進をすべて与える。 |
| `StackUnitCombats` | `<UnitCombatType>` のリスト。昇進を得るユニットの兵科。省略すると、兵科のあるユニットすべて。 |
| `bStackHeldOnly`（v4） | 1 なら、`StackUnitClasses` のユニットが自分で持っている昇進だけを、同じタイルのユニットに付ける。そのユニット自身の昇進は変えない。 |
| `bStackUnitsToo` | 1 なら、`StackUnitClasses` のユニット自身も、組の対象になる自分の別のユニットが同じタイルにいる間、昇進を得る（兵科のない大将軍にも付き、軍と足並みを揃える）。 |

- 対象のユニットは、同じタイルに組のユニットクラスの自分のユニット（自分自身を除く）がいる間その昇進を持ち、いなくなると失う。
- 同じ昇進が複数の組にあるときは、どれか 1 つの組が当てはまれば持つ。
- ユニットがタイルに出入りするたびに（生成・死亡も含む）、昇進を計算し直す。志向を得た・失ったときは全ユニットを計算し直す。スタックで動くときは、全員が動き終わってから計算し直す。
- 移動のコストは移る前に引くので、組のユニットのタイルから出る 1 歩は昇進の効果（移動力・`bEnemyRoute`・`iMoveDiscountChange`）が効き、着いた時点で外れる。組のユニットのタイルに入る 1 歩は効かず、着いてから付く。
- 昇進はどう得たかを見ずに外すので、この用途だけの状態の昇進（`UnitCombats` が空）を使う。
- 説明文は組ごとに 1 行で、たとえば「大将軍と同じタイルにいるユニット: 随行」と出る。

```xml
<StackPromotions>
	<StackPromotion>
		<StackUnitClasses>
			<UnitClassType>UNITCLASS_GREAT_GENERAL</UnitClassType>
		</StackUnitClasses>
		<StackPromotionTypes>
			<PromotionType>PROMOTION_ESCORT</PromotionType>
		</StackPromotionTypes>
		<bStackUnitsToo>1</bStackUnitsToo>
	</StackPromotion>
</StackPromotions>
```

- Python: `CvTraitInfo.getNumStackPromotionSets()`、`getStackPromotionSetNumUnitClasses(i)`、`getStackPromotionSetUnitClass(i, j)`、`getStackPromotionSetNumPromotions(i)`、`getStackPromotionSetPromotion(i, j)`、`getStackPromotionSetNumUnitCombats(i)`、`getStackPromotionSetUnitCombat(i, j)`、`isStackPromotionSetStackUnitsToo(i)`。
- AI は、組のユニットクラスのうち大将軍・指揮官（戦わないユニット）を、クラスごとに 1 体だけ主力の攻撃部隊に同行させる（使い切らない）。

### TraitInfo/CombatLevel（v4）

- 値: ノード。省略できる。文明の戦闘レベル 1 につき、全ユニットの戦闘力が上がる。

| タグ | 意味 |
|---|---|
| `iCombatPercent` | 必須。レベル 1 につき全ユニットの戦闘力 +X%。 |
| `iMaxLevel` | レベルの上限。省略か -1 で上限なし。 |
| `bGreatGenerals` | 1 なら、大将軍が生まれるたびにレベルが 1 上がる。 |
| `bNoGreatGeneralUnit` | `bGreatGenerals` と使う。1 なら、レベルが上がるときは大将軍が現れない。 |
| `bAfterTactics` | `bGreatGenerals` と使う。1 なら、`Commander` の普及の権利にならなかった大将軍だけを数える。 |

- レベルは、`Actions` の `iCombatLevel`（[actions.md](actions.md)）でも上げ下げできる。技術・勝利・建物の完成など、どの出来事でもよい。`CombatLevel` のある志向を複数持つときは、`iCombatLevel` はそのすべてに効く。

```xml
<CombatLevel>
	<iCombatPercent>5</iCombatPercent>
	<bGreatGenerals>1</bGreatGenerals>
	<bNoGreatGeneralUnit>1</bNoGreatGeneralUnit>
</CombatLevel>
```

- Python: `CyPlayer.getCombatLevel()`、`getCombatLevelPercent()`、`CvTraitInfo.getCombatLevelPercent()`、`getMaxCombatLevel()`、`isCombatLevelGreatGenerals()`、`isCombatLevelNoGreatGeneralUnit()`、`isCombatLevelAfterTactics()`。

### TraitInfo/Commander（v4）

- 値: ノード。省略できる。大将軍の代わりに、指揮官のユニットが習得した戦術を、全軍に普及する。

| タグ | 意味 |
|---|---|
| `UnitClassType` | 必須。指揮官のユニットクラス。 |
| `iMaxExperiencePerCombat` | 指揮官と同じタイルの自分の陸上ユニットが戦闘で得た経験値を、指揮官も得る。その 1 回の戦闘の上限。省略か -1 で上限なし、0 で得ない。 |
| `TacticTraits` | 必須。`<TraitType>` のリスト。1 つの戦術が 1 つの志向で、その志向の `FreePromotionSets` の昇進が戦術の昇進になる。 |

- 指揮官が、ある戦術の昇進をすべて持つと、その戦術を習得したことになる。大将軍が生まれる場面で、大将軍の代わりに「普及の権利」を 1 つ得る。権利を使うと、習得した戦術の志向を文明が得る。人間は選択画面で選び、AI はリストの順に普及する。まだ普及していない戦術がなくなれば、大将軍はふつうに生まれる。
- 戦術の志向の `FreePromotionSet` に `bFreePromotionExistingUnits` 1 を書くと、普及したときに、今いるユニットにも昇進が付く。
- 指揮官と同じタイルのユニットにだけ先に効かせるには、`StackPromotions` に指揮官のユニットクラスと戦術の昇進を書き、`bStackHeldOnly` を 1 にする。
- 指揮官は、`Actions` の `UnitClasses` などで自分で与える。指揮官だけの兵科（`UnitCombatType`）を作り、戦術の昇進の `UnitCombats` に書けば、ほかのユニットはその昇進を選べない。

```xml
<Commander>
	<UnitClassType>UNITCLASS_EXAMPLE_COMMANDER</UnitClassType>
	<iMaxExperiencePerCombat>1</iMaxExperiencePerCombat>
	<TacticTraits>
		<TraitType>TRAIT_EXAMPLE_SIEGE_TACTIC</TraitType>
		<TraitType>TRAIT_EXAMPLE_HOME_TACTIC</TraitType>
	</TacticTraits>
</Commander>
```

- Python: `CyPlayer.isCommanderPlayer()`、`getCommanderRights()`、`countCommanderTacticsLeft()`、`countCommanderTacticsReady()`、`showCommanderPopup()`。

## ユニットの種類ごとの経験値・生産・アップグレード

### TraitInfo/UnitCombatFreeExperiences、UnitCombatProductionModifiers

- 同名の `UnitCombatProductionModifiers` が `CivicInfo`（`CIV4CivicInfos.xml`）にもある。
- `UnitCombatFreeExperiences`: `<UnitCombatFreeExperience>`（`<UnitCombatType>` と `<iExperience>`。建物のタグと同じ書式）のリスト。その兵科の新しいユニットの経験値。都市で生産したユニットだけ。
- `UnitCombatProductionModifiers`: `<UnitCombatProductionModifier>`（`<UnitCombatType>` と `<iProductionModifier>`）のリスト。その兵科のユニットの生産（%）。
- 既存の `iFreeExperience`・`iMilitaryProductionModifier` に上乗せされる。
- 持っている志向と今の社会制度を、そのつど合計するので、社会制度の切り替えもすぐ反映され、既存のセーブでも効く。
- 生産の内訳では、志向の分は志向の行に含まれ、社会制度の分は別の行で出る。

```xml
<UnitCombatProductionModifiers>
	<UnitCombatProductionModifier>
		<UnitCombatType>UNITCOMBAT_ARCHER</UnitCombatType>
		<iProductionModifier>25</iProductionModifier>
	</UnitCombatProductionModifier>
</UnitCombatProductionModifiers>
```

### TraitInfo/ExtraTrainedUnits（v4）

都市がユニットを生産すると、同じユニットがさらに付いてきます。同名のタグが `BuildingInfo`（`CIV4BuildingInfos.xml`）にもあり、そちらはその建物がある都市だけで効きます。

値は `<ExtraTrainedUnit>` のリストで、1 つの中に次を書きます。

| タグ | 値 | 意味 |
|---|---|---|
| `UnitCombats` | `<UnitCombatType>` のリスト | 対象の兵科 |
| `UnitClasses` | `<UnitClassType>` のリスト | 対象のユニットの種類（固有ユニットも含む） |
| `UnitTypes` | `<UnitType>` のリスト | 対象のユニットそのもの（固有ユニットだけを指せる） |
| `Domains` | `<DomainType>` のリスト | さらに、この領域のユニットだけに絞る |
| `iExtraUnits` | 整数 | 付いてくる数。省略すると 1 |
| `iEveryTimes` | 整数 | N 体生産するごとに 1 回。省略すると毎回 |
| `iCostPercent` | 整数（%） | 対象のユニットの生産コストの増減 |
| `iExperiencePercent` | 整数（%） | 付いてくるユニットが受け取る、都市の経験値の割合。省略すると 0 |

- `UnitCombats`・`UnitClasses`・`UnitTypes` は、どれか 1 つに当てはまれば対象です。3 つとも省略すると全ユニットが対象です。
- 数に限りのあるユニット（世界・国家ユニットと宣教師など）には付きません。徴兵・イベント・`Actions` で得たユニットにも付きません。
- `iEveryTimes` は、志向では自分の全都市を通して、建物では都市ごとに数えます。`iCostPercent` は、付いてこない回の分にもかかります。
- 付いてくるユニットは次のターンから動けます。都市の無償の昇進は、`iExperiencePercent` に関係なく付きます。生産の出来事（`OnUnitBuilt`・`PyOnUnitBuilt`）は、生産した 1 体にだけ起きます。
- 別の種類のユニットを付けたいときは、`Actions` の `OnUnitBuilt` を使います（[actions.md](actions.md)）。
- AI は、付いてくる分だけそのユニットと建物を高く評価します。
- Python: `CyCity.getNextExtraTrainedUnits(eUnit)`（次の 1 体に付いてくる数）・`getExtraTrainedUnitsPercent(eUnit)`（100 体につき何体付くか）。

```xml
<ExtraTrainedUnits>
	<ExtraTrainedUnit>
		<UnitCombats>
			<UnitCombatType>UNITCOMBAT_MOUNTED</UnitCombatType>
		</UnitCombats>
		<iExperiencePercent>50</iExperiencePercent>
	</ExtraTrainedUnit>
</ExtraTrainedUnits>
```

### TraitInfo/DomainFreeExperiences、DomainProductionModifiers、iHealRateChange

同じ名前の建物のタグの志向版。全都市に効く。

- `DomainFreeExperiences`: `<DomainFreeExperience>`（`<DomainType>` と `<iExperience>`）のリスト。その領域の新しいユニットの経験値。
- `DomainProductionModifiers`: `<DomainProductionModifier>`（`<DomainType>` と `<iProductionModifier>`）のリスト。その領域のユニットの生産（%）。生産の内訳の「○○ユニット」の行に合算される。
- `iHealRateChange`: 整数（%）。都市にいるユニットの回復。

### TraitInfo/UnitCombatUpgradeDiscounts

- 同名のタグが `CivicInfo` にもある。
- 値: `<UnitCombatUpgradeDiscount>`（`<UnitCombatType>` と `<iUpgradeDiscount>`。% で、マイナスなら割増）のリスト。
- **アップグレード元**のユニットの兵科で判定する。
- ユニットの昇進による割引（と `UnitInfo/iUpgradeDiscount`）に**足し算**して、1 回で引く。合計 100% 以上で無料。
- 持っている志向と社会制度をそのつど合計するので、既存のセーブでも効く。
- 説明文は費用の増減として出る（たとえば「-50%」）。

### TraitInfo/UpgradeAnywhereUnitCombats

- 同名のタグが `CivicInfo` と `BuildingInfo` にもある。
- 値: `<UpgradeAnywhereUnitCombat>`（`<UnitCombatType>`、`<bUpgradeAnywhere>`、`<bExcludeEnemyTerritory>`（省略できる。既定 0））のリスト。
- その兵科（アップグレード元）は、**自チームの領土の外でもアップグレードできる**。`bExcludeEnemyTerritory` が 1 なら、交戦中のチームの領土では不可。
- 有効になるのは、その志向を持つ、その社会制度を採用している、その建物を（陳腐化していない状態で）どこかの都市に持つ、のどれか。複数が許可していて、どれか 1 つでも敵国でも可なら、敵国でも可。
- 緩めるのは「領土内にいること」と「最寄りの都市が同じ大陸・水域にあること」の 2 点だけ。移動力・費用・近くに、アップグレード先を生産できる自チームの都市（海洋は沿岸都市）が要ることは、本体どおり。

```xml
<UpgradeAnywhereUnitCombats>
	<UpgradeAnywhereUnitCombat>
		<UnitCombatType>UNITCOMBAT_NAVAL</UnitCombatType>
		<bUpgradeAnywhere>1</bUpgradeAnywhere>
		<bExcludeEnemyTerritory>1</bExcludeEnemyTerritory>
	</UpgradeAnywhereUnitCombat>
</UpgradeAnywhereUnitCombats>
```

### TraitInfo/iMaxExperienceAfterUpgrade、iExpOutsideBordersChange

- `iMaxExperienceAfterUpgrade`（整数）: アップグレードしたあとに残る経験値の上限。本体は `MAX_EXPERIENCE_AFTER_UPGRADE`（`GlobalDefines.xml`、10）で切り詰める（大将軍が加わったユニットは切り詰めない）。この値で置き換える。`-1` は切り詰めない（全部残る）、`0`（既定）は define のまま。複数の志向では、`-1` が最優先で、ほかは最大値。
- `iExpOutsideBordersChange`（整数）: 戦ったタイル（防御側のタイル）が自分の領土でないときに、戦闘の経験値に足す。本体の `iExpInBorderModifier` と同じ扱いで、勝ったとき・撤退したとき・迎撃など、戦闘の経験値すべてに効き、指揮官（Leadership）の % もかかる。蛮族からの経験値の上限は本体どおり。大将軍のポイントには数えない。

### TraitInfo/bUpgradeKeepMoves、bUpgradeWithoutMoves

- `bUpgradeKeepMoves`（0/1）: アップグレードしても移動力が残る（本体は使い切る）。残りの移動力はアップグレードの前と同じ。同じターンに何段も続けてアップグレードできる（費用はそのたびにかかる）。
- `bUpgradeWithoutMoves`（0/1）: 移動力を使い切ったユニットもアップグレードできる。領土・費用・アップグレード先を生産できる都市の条件は本体どおり。
- どちらも、どれかの志向が持っていれば有効。AI のアップグレードにも効く。

### TraitInfo/iUnitCostModifier、iBuildingCostModifier

- 値: 整数（%）。
- すべてのユニット、またはすべての建物（不思議を含む）の生産コスト。本体の補正（ゲーム速度・開始時代・AI の難易度、ユニットは開拓者などの追加コスト）の後にかける。-100 以下で 0、コストは最低 1。
- 生産コストから計算するアップグレードの費用・資金での購入の費用も変わる。
- 生産の速さ（`iMilitaryProductionModifier` など）とは別の値。
- 説明文は、たとえば「ユニットの生産コスト -20%」。

### TraitInfo/BuildingCosts（v3）

- 値: `<BuildingCost>` のリスト。それぞれに `BuildingType` と `iCost`（1 以上）。省略可。
- 志向を持つプレイヤーには、その建物の生産コストが `iCost`（標準の速度の値）になる。元のコストより安くも高くもできる。複数の志向にあるときは、いちばん安い値。
- 自分のコストがない建物（`iCost` が -1。企業の本社・聖廟・アカデミー・士官学校など、偉人が建てるもの）も、生産で建設できるようになる。偉人で建てる方法もそのまま使える。
- 技術・資源・宗教・数の制限などの条件は変わらない。企業の本社なら、技術と、都市にその企業の資源が要る。
- ゲーム速度などの補正と `iBuildingCostModifier` は、そのあとにかかる。企業の本社は世界遺産の扱いなので、遺産の生産の補正も効く。
- 説明文は、たとえば「生産力 600 で建設できる: シリアル・ミル, …」。コストのない建物のペディアにも、建設できる志向が出る。
- Python: `CvTraitInfo.getBuildingProductionCost(iBuilding)`（なければ 0）、`CyPlayer.getBuildingProductionCost(iBuilding)`（建設できなければ -1）。

```xml
<BuildingCosts>
	<BuildingCost>
		<BuildingType>BUILDING_ACADEMY</BuildingType>
		<iCost>240</iCost>
	</BuildingCost>
</BuildingCosts>
```

## 徴兵と維持費

### TraitInfo/Conscription

徴兵の条件を持つノード。条件は `GlobalDefines.xml` にあり、これらのタグで加減する（複数の志向は合計）。

| タグ | 値 | 意味 |
|---|---|---|
| `iMaxConscript` | 整数 | 毎ターン徴兵できる数（社会制度と同じく、マップの大きさの `iMaxConscriptModifier` で補正）。国家主義などの社会制度なしでも徴兵できるようになる。ゲーム開始時に適用（開始時）。 |
| `iPopulationModifier` | 整数（%） | 失う人口の計算に使う、ユニットの生産コストを増減する（`CONSCRIPT_POPULATION_PER_COST` 60 で割る。最低 1 人は失う）。 |
| `iMinCityPopulationChange` | 整数 | 必要な人口の基本値 `CONSCRIPT_MIN_CITY_POPULATION`（5）に足す（0 未満にしない）。これに失う人口を足したものが必要な人口。 |
| `iMinCulturePercentChange` | 整数 | 都市のタイルで必要な自国の文化の % `CONSCRIPT_MIN_CULTURE_PERCENT`（10）に足す（0〜100）。 |
| `iPopAngerChange` | 整数 | 1 回の徴兵の不満の人数 `CONSCRIPT_POP_ANGER`（3）に足す（0 未満にしない）。0 なら不満なし。 |
| `iAngerLengthPercent` | 整数（%） | 不満の期間 `CONSCRIPT_ANGER_DIVISOR`（10 ターン × ゲーム速度）を増減する（最低 1 ターン）。 |
| `bNoExperiencePenalty` | 真偽 | 徴兵したユニットも、都市の経験値（兵舎など）を半分にせず全部得る。 |

- 徴兵ボタンの説明と AI の判断も、同じ値を使う。
- Python: `CvTraitInfo.getConscriptPopulationModifier()`、`getConscriptMinCityPopulationChange()`、`getConscriptMinCulturePercentChange()`、`getConscriptPopAngerChange()`、`getConscriptAngerLengthPercent()`、`isNoConscriptExperiencePenalty()`、`CyPlayer.isNoConscriptExperiencePenalty()`。

```xml
<Conscription>
	<iMaxConscript>2</iMaxConscript>
	<iPopAngerChange>-3</iPopAngerChange>
	<bNoExperiencePenalty>1</bNoExperiencePenalty>
</Conscription>
```

### TraitInfo/bMilitaryFoodProduction

- 値: 真偽。社会制度のタグの志向版。余剰の食料を軍事ユニットの生産に回す。ゲーム開始時に適用（開始時）。ほかのユニット・建物・世界遺産・プロジェクトに回すのは `FoodProduction`（[trait-rules.md](trait-rules.md)）。

### TraitInfo/iBaseFreeUnits、iBaseFreeMilitaryUnits、iFreeUnitsPopulationPercent、iFreeMilitaryUnitsPopulationPercent、iGoldPerUnit、iGoldPerMilitaryUnit、iCorporationMaintenanceModifier、iMaintenanceModifier

社会制度・建物の同名のタグの志向版。

| タグ | 値 | 意味 |
|---|---|---|
| `iBaseFreeUnits` | 整数 | 無料で維持できるユニットの数。 |
| `iBaseFreeMilitaryUnits` | 整数 | 無料で維持できる軍事ユニットの数。 |
| `iFreeUnitsPopulationPercent` | 整数（%） | 総人口の % 分の、無料で維持できるユニット。 |
| `iFreeMilitaryUnitsPopulationPercent` | 整数（%） | 同じく軍事ユニット。 |
| `iGoldPerUnit` | 整数 | 無料の数を超えたユニット 1 体あたりの維持費（難易度の `iUnitCostPercent` がかかる）。 |
| `iGoldPerMilitaryUnit` | 整数 | 同じく軍事ユニット 1 体あたり。 |
| `iCorporationMaintenanceModifier` | 整数（%） | 企業の維持費（-100 以下でなし）。 |
| `iMaintenanceModifier` | 整数（%） | 都市の維持費。全都市。そのつど計算する。 |

- `iMaintenanceModifier` 以外は、ゲーム開始時に適用する（開始時）。

### TraitInfo/iUnitUpkeepModifier

- 値: 整数（%）。ユニット費（国外の補給費を除く維持費）を増減する。-50 で半分、-100 以下で無料。そのつど計算する。

### TraitInfo/iUnitSupplyModifier

- 値: 整数（%）。国外にいるユニットの補給費を増減する。-50 で半分、-100 以下で無料。そのつど計算する。

## 戦闘

### TraitInfo/bStackCityDefense

- 値: 真偽。既定は偽。
- 都市の防御で、文化による防御（文化レベルの `iCityDefenseModifier`）と建造物の防御（城壁など）の大きい方ではなく、両方を**足す**（本体は大きい方）。プレイヤー全体の都市の防御（チチェン・イッツァなど）は、これまでどおりさらに足す。
- 建造物の防御を無視するユニット（火薬以降）への防御は、本体と同じく文化による防御だけ。
- 都市の防御が上がるので、砲撃で 0 にするのにかかる回数も増える。
- どれかの志向が持っていれば有効。AI は、防御の建物の価値を文化による防御で減らさない。

### TraitInfo/Borders/iEnemyMoveCost

- 値: 整数。`Borders` ノードの中に書く。`Borders` のほかのタグは `trait-territory.md` にある。
- そのプレイヤーの領土のタイルに入る、交戦中のチームの陸上ユニットの移動コストが、この値だけ増える（地形のコストに足し、ユニットの移動力全部まで。川を渡るコストと同じ扱い）。敵は相手の領土の道路を使えないので、道路では避けられない。経路探索もこれを考える。

### TraitInfo/Borders/EnemyAttrition

- 値: `iPercent`（必須）と `iLimit`（省略できる）を持つノード。`Borders` の中に書く。
- 自国の領土の敵ユニットの損耗。プレイヤーのターンの初めに、自国の領土にいる、交戦中のチーム（蛮族を含む）のユニットが、最大 HP の `iPercent`% を失う（陸・海・空）。
- `iLimit`（既定 100）を超えるダメージにはならない（50 なら HP 50% で止まる）。
- 100 なら、HP が尽きたユニットは死に、損耗を与えたプレイヤーが倒したことになる。
- 複数の志向では、損耗は合計、上限は損耗を持つ志向のうち最大。

```xml
<Borders>
	<iEnemyMoveCost>1</iEnemyMoveCost>
	<EnemyAttrition>
		<iPercent>10</iPercent>
		<iLimit>50</iLimit>
	</EnemyAttrition>
</Borders>
```

### TraitInfo/Siege（v3）

敵の都市を囲み、飢えさせて開城させる。都市の周囲 8 タイルを軍と船でふさぐと、包囲になる。

| タグ | 省略時 | 意味 |
|---|---|---|
| `iMaxOpenPlots` | 1 | 続けて空いていてよいタイルの数。1 なら、平地の都市は 1 つおきに 4 タイルをふさげば足りる。0 なら、8 タイルすべて。 |
| `iFoodPercent` | 0 | 包囲された都市に入る食料（%）。0 なら、まったく入らない。 |
| `iSurrenderTurns` | 5 | 食料が尽きてから開城するまでのターン数。ゲーム速度で伸び縮みする。0 なら、開城しない。 |
| `iGarrisonDamage` | 10 | 食料が尽きたあと、守備隊が毎ターン失う HP（最大 HP の %）。 |
| `iGarrisonDamageLimit` | 90 | 守備隊のダメージの上限（最大 HP の %）。100 なら、飢えで死ぬこともある。 |

- ふさがれたタイルになるのは、都市の持ち主と戦争中のユニット（味方の文明のものも）がいるタイル、船が海上封鎖している海、山などの通行不能のタイル、湖、地図の端。海のタイルは船でふさぐ。
- 囲む側の陸の戦闘ユニットが、少なくとも 1 体は要る。
- 包囲された都市は、都市のタイルでしか働けず、中のユニットは回復しない。食料が尽きると、人口が毎ターン 1 減る。
- 開城すると、守備隊は解散する。都市は征服したことになるが、残った人口と建造物は減らない。周囲で一番強いユニットが入城する。
- 囲みに `iMaxOpenPlots` を超える穴が開くと包囲が解け、ターン数は 0 に戻る。都市の持ち主は、自分のターンのうちに破ればよい。
- 都市にマウスを重ねると、包囲している文明と、開城までのターン数が出る。志向を持つプレイヤーには、戦争中の敵の都市に、あといくつ空いているかも出る。
- 複数の志向が持つときは、一番早く開城する志向の値をまとめて使う。
- **AI:** 志向を持つ AI は、強攻できない都市の周囲に軍を分けて待つ。包囲された AI は、守備隊が打って出る。
- Python: `CvTraitInfo.isSiege()`、`getSiegeMaxGap()`、`getSiegeFoodPercent()`、`getSiegeSurrenderTurns()`、`getSiegeGarrisonDamage()`、`getSiegeGarrisonDamageLimit()`、`CyCity.getBesieger()`（なければ -1）、`CyCity.getSiegeTurns()`、`CyCity.getSiegeTurnsLeft()`（開城しないなら -1）、`CyCity.getSiegeGap()`。

```xml
<Siege>
	<iMaxOpenPlots>1</iMaxOpenPlots>
	<iSurrenderTurns>5</iSurrenderTurns>
	<iGarrisonDamage>10</iGarrisonDamage>
</Siege>
```

### TraitInfo/iEnemyWarWearinessModifier

- 同じ名前の建物のタグと同じ。
- 値: 整数（%）。そのプレイヤーのチームと交戦中のチームが、この戦争で受ける厭戦感情が、この % だけ変わる。
- 永久同盟でチームが変わるときは、この値も新しいチームへ移る。

### TraitInfo/iSummonDuration

- 値: 整数（ターン）。呪文で召喚したユニットが消えるまでのターンに足す。FFH2 と同じ名前。

### TraitInfo/GoldenAge/iLandMovesChange、iSeaMovesChange

- 値: 整数。`GoldenAge` ノードの中に書く（`trait-economy.md` を参照）。
- 持ち主が黄金期の間、陸上ユニット（`iLandMovesChange`）・艦船（`iSeaMovesChange`）の移動力が、この値だけ増える。非戦闘ユニットも含む。
- 使った移動力を数えるので、黄金期が始まったターンの途中から増え、終わると戻る。
- 移動力が 0 のユニットと航空ユニット（行動範囲で動く）は対象外。
- ユニットの説明の移動力にも出る。
- Python: `CyPlayer.getGoldenAgeMovesChange(eDomain)`。

## 征服

次はすべて `Conquest` ノードの中に書く。ほかの章にも `Conquest` のタグがある。都市を征服したときに働く（取引・文化による転向では働かない）。

```xml
<Conquest>
	<iCulturePercent>50</iCulturePercent>
	<iBuildingSurviveModifier>25</iBuildingSurviveModifier>
	<bNoPopulationLoss>1</bNoPopulationLoss>
	<bNoAutoRaze>1</bNoAutoRaze>
	<bLearnUniqueUnits>1</bLearnUniqueUnits>
	<bLearnUniqueBuildings>1</bLearnUniqueBuildings>
	<bHeal>1</bHeal>
</Conquest>
```

### Conquest/iCulturePercent

- 値: 整数（%、0〜100。志向の合計）。
- 都市にある、ほかの全プレイヤーの文化と、都市圏のタイルの元の持ち主の文化の、この % を、征服した側の文化に移す。
- 反乱期間の計算（自チームの文化の割合）より前に行うので、反乱も短くなる。

### Conquest/iBuildingSurviveModifier

- 値: 整数（%。合計）。
- 建物が残る確率（建物の `iConquestProbability`）の補正。確率に (100 + 値) ÷ 100 をかけ、0〜100 に収める。マイナスなら壊れやすくなる。
- 確率 0 の建物（宮殿など）と `bNeverCapture` は変わらない。奪還では、本体と同じくすべて残る。

### Conquest/bNoPopulationLoss

- 値: 真偽。
- 占領しても、人口が 1 減らない（本体は、奪還以外で 1 減る）。人口 1 のまま大きくなったことのない都市が自動で破壊される規則は、`bNoAutoRaze` で外す。

### Conquest/bNoAutoRaze

- 値: 真偽。
- 占領した都市が、一度も人口 2 以上になったことがなくても（最大人口は元の持ち主の記録を引き継ぐ）、自動で破壊しない。征服した側の志向で判定する。
- 人間には、普通の都市と同じく破壊するか残すかの画面が出て、AI は自分で決める。
- 都市の除去数の上限があるゲームと、一都市チャレンジの人間のプレイヤーは、本体のまま。
- Python: `CyPlayer.getConquestCulturePercent()`、`getConquestBuildingSurviveModifier()`、`isNoConquestPopulationLoss()`、`isNoAutoRaze()`、と `CvTraitInfo` の同名の関数。

### Conquest/bLearnUniqueUnits、bLearnUniqueBuildings

- 値: 真偽。
- 都市を征服すると（割譲・文化による寝返り・蛮族からは学ばない）、都市を失った文明の固有ユニット・固有建造物（文明の XML のもの。相手の志向の固有は含まない）を学ぶ。
- 自分に固有がない種類だけ。種類ごとのユニット・建物は、志向の `UniqueUnits` / `UniqueBuildings`、文明の固有、学んだもの、普通のもの、の順に決まる。
- 同じ種類は、後に学んだものに替わる（中国の楼閣のあとビザンチンを征服すると、劇場の枠はヒッポドローム）。
- 学んだものはプレイヤーごとにセーブされ、志向を持っている間だけ使われる。
- いるユニットはそのまま。自分の全都市で、その種類の建物を、学んだ建物に建て替える（建てた人と時期は引き継ぐ。沿岸専用などの立地の条件は見ない）。無償の建物はそのまま。生産キューのユニット・建物は学んだものに置き換わり、生産量も移る。占領した都市そのものの建物は、学んだあとに渡すので、学んだものになる。
- 学ぶとメッセージが出る。
- Python: `CyPlayer.isConquestLearnUniqueUnits()`、`isConquestLearnUniqueBuildings()`、`getLearnedUnit(eUnitClass)`、`getLearnedBuilding(eBuildingClass)`（なければ -1）。

### Conquest/Knowledge（v3）

征服した都市から、相手の文明の技術か、研究を得る。1 つの都市につき 1 回。

| タグ | 省略時 | 意味 |
|---|---|---|
| `bTech` | 1 | 相手が知っていて、自分が今すぐ研究できる技術（前提技術がそろったもの）を 1 つ得る。2 つ以上あれば、画面で選ぶ。AI は残りの研究が一番多いもの。 |
| `bTechFromBarbarians` | 0 | 1 なら、蛮族の都市からも技術を得る。0 なら、蛮族の都市から得るのは研究だけ。 |
| `iResearchPerPopulation` | 20 | 得られる技術がないとき: 征服する前の人口 1 につき得る研究。ゲーム速度で伸縮する。 |
| `iResearchBuildingCostPercent` | 20 | 得られる技術がないとき: 残った建造物の費用（`iCost`）の合計のうち、研究になる %。ゲーム速度で伸縮する。 |
| `iResearchCulturePercent` | 10 | 得られる技術がないとき: 都市にある文化（全プレイヤーの合計）のうち、研究になる %。 |

```xml
<Conquest>
	<Knowledge>
		<bTech>1</bTech>
		<iResearchPerPopulation>20</iResearchPerPopulation>
		<iResearchBuildingCostPercent>20</iResearchBuildingCostPercent>
		<iResearchCulturePercent>10</iResearchCulturePercent>
	</Knowledge>
</Conquest>
```

- 一度でも持ったことのある都市からは、何も得ない（自分が建てた都市、前に征服した都市、取引や文化で手に入れた都市）。
- 都市を破壊しても得る。`Siege` で開城した都市は建造物がすべて残るので、研究が増える。
- 研究は、研究中の技術に入る。
- 技術を得なくする（研究だけにする）なら、`bTech` を 0 にする。
- 他国の都市のマウスオーバーに、得られるものが出る。
- 複数の志向が持つときは、数値を足し、真偽はどれか 1 つで有効。
- **AI:** 技術か研究を多く得られる都市を、優先して狙う。
- Python: `CvTraitInfo.isConquestKnowledge()`、`isConquestTech()`、`isConquestTechFromBarbarians()`、`getConquestResearchPerPopulation()`、`getConquestResearchBuildingCostPercent()`、`getConquestResearchCulturePercent()`。

### Conquest/bLearnFromVassals、bStackUniques

- 値: 真偽（v3）。`bLearnUniqueUnits`・`bLearnUniqueBuildings` と一緒に書く。
- `bLearnFromVassals`: ほかの文明が属国になったときも、その文明の固有を学ぶ（降伏、平和的な属国化、独立させた自分の植民地）。属国が離れても失わない。
- `bStackUniques`: 学んだ固有を、自国の固有や先に学んだ固有と**並べて**使う。
  - 自国の固有があるか、すでに学んだ種類では、新しい固有が追加され、どちらも作れる。固有のない種類で最初に学んだものは、これまでどおり普通のものと替わる。
  - 同じ種類の固有建造物が、1 つの都市に並んで建つ。効果は足される。ほかの建物の前提の数では、都市ごとに 1 つと数える。社会制度などの、種類ごとの幸福と衛生は、1 つにだけ付く。
  - 世界遺産・チーム遺産・国家遺産は並ばない。
  - 都市を取られると、並んだ建物は相手の建物 1 つにまとまる。
  - 志向を失うと、並べた固有は作れなくなる（建ったものは残る）。
- AI は、生産するものを選ぶときに、並べた固有も比べる。
- Python: `CyPlayer.isLearnFromVassals()`、`isStackUniques()`、`getNumTrainableUnits()`、`getTrainableUnit(i)`、`getNumConstructableBuildings()`、`getConstructableBuilding(i)`。`i` は種類の番号で、種類の数から先が並べた固有（なければ -1）。都市画面を変えた Mod では、`getCivilizationUnit(i)` の代わりにこれを使うと、並べた固有も一覧に出る。

### Conquest/bHeal

- 値: 真偽。
- 都市を征服すると、そのプレイヤーの全ユニットが全回復する（征服したユニットの持ち主の志向で判定）。

## 志向を得る

志向は、ゲーム中にほかの志向を与えることができる。得た志向は失わない。

### TraitInfo/bBasicTrait

- 値: 真偽。
- 基本志向の印。本体の指導者の志向 11 個（攻撃・防衛・カリスマ・帝国主義・金融・組織・創造・勤労・哲学・拡張・宗教）と、この Mod の海洋志向・農耕志向・騎馬志向（[misc.md](misc.md)）に `1` を書いてある。文明固有・指導者固有の志向には書かない。

### TraitInfo/TraitGain/bOnCapitalCapture、bOnElimination

- `bOnCapitalCapture`: 戦争で相手の首都を占領すると（占領した時点で首都だった都市。その場で破壊しても数える）、相手の基本志向のうち自分が持っていないものから 1 つをランダムに得る。
- `bOnElimination`: 相手が滅びると、相手の最後の都市を占領したプレイヤーが、相手の基本志向のうち持っていないものをすべて得る。滅亡の判定は本体のまま（完全抹殺のオプションでは、最後のユニットが倒されたときに、最後の都市を占領したプレイヤーが得る）。
- 候補は、相手の指導者と文明の志向（相手がゲーム中に得た志向は含まない）。候補がなければ何も得ない。
- 首都が最後の都市なら、首都の 1 つを得たあと、滅亡で残りを得る。
- 本人にメッセージが出る（たとえば「徳川家康の首都を陥落させ、攻撃志向を得ました！」）。
- 志向の説明文に行が出る。基本志向そのものの説明文には何も出ない。
- Python: `CvTraitInfo.isBasicTrait()`、`isGainTraitOnCapitalCapture()`、`isGainTraitsOnElimination()`。

```xml
<TraitGain>
	<bOnCapitalCapture>1</bOnCapitalCapture>
	<bOnElimination>1</bOnElimination>
</TraitGain>
```

### TraitInfo/TraitGain/RandomBasic

- 値: `iTurns` と `iCount`（どちらも必須。ノードがあればオン）を持つノード。
- `iCount` が 1 以上の志向を持つ間、ゲーム開始時とターンの初めに、前回の変化から `iTurns` ターン過ぎていれば、前回得た志向の代わりに、基本志向を `iCount` 個ランダムに（重複なし）得る。
- `iTurns` はゲーム速度で変わる（× `iGrowthPercent` / 100、最低 1。普通の 3 は、エピック 4・マラソン 9・迅速 2）。
- 初回（ゲーム開始時、またはゲーム中にこの志向を得た次のターンの初め）はすぐに得る。
- `iTurns` が 0 なら、初回に得たあとは入れ替えない。複数の志向が持つ場合、間隔は 1 以上の値の最短で、すべて 0 なら入れ替えない。説明文は「基本志向を 1 個ランダムに得る（入れ替わらない）」。
- 候補は、ほかの経路（指導者・文明・条件・社会制度など）で持っていない基本志向で、前回得た志向も候補に戻る。候補が足りなければ、ある分だけ。前回と同じ志向が選ばれたら外さずに残す（効果と `PyOnLost` / `PyOnGained` は動かない）。
- この志向を失うと、次のターンの初めに、得た志向をすべて外す。
- 複数の志向が持つ場合、個数は合計、間隔は最短。
- 得たときに、本人に、得た志向のメッセージが出る。
- 説明文は、たとえば「3 ターンごとに、基本志向を 3 個ランダムに得る（前回得た志向と入れ替わる）」。ターン数はゲーム速度を反映する。
- Python: `CvTraitInfo.isRandomBasicTraits()`、`getRandomBasicTraitTurns()`（`iTurns`。速度の補正前）、`getRandomBasicTraitCount()`、`CyPlayer.isRandomBasicTrait(eTrait)`、`getRandomBasicTraitTurn()`。

```xml
<TraitGain>
	<RandomBasic>
		<iTurns>3</iTurns>
		<iCount>2</iCount>
	</RandomBasic>
</TraitGain>
```

### TraitInfo/TraitGain/OnFriendly

- 値: `bAll`（省略できる。既定 0）を持つノード。ノードがあればオン。
- 自分のターンの初めに、出会っている AI のプレイヤー（生存・人間でない・蛮族でない）のうち、自分への本当の態度が「親しみを感じている」のもの（同じチーム・属国が自動でそうなる分は含まない）から、その指導者と文明の基本志向のうち自分が持っていないものを得る。`bAll` が 0 なら 1 つをランダムに、1 ならすべて。
- **1 人の AI につき 1 回だけ**。「親しみを感じている」になった時点で印を付け、いったん下がって再び上がっても、もう得ない。候補がすべて重複していて何も得なかったときも印を付ける。
- 態度がすでに「親しみを感じている」の AI がいる状態でこの志向を得ると、次のターンの初めに得る。
- 複数の志向が持つ場合、どれかが `bAll` 1 ならすべて。
- 本人にメッセージが出る（たとえば「徳川家康と親密になり、攻撃志向を得ました！」）。
- Python: `CvTraitInfo.isGainTraitsOnFriendly()`、`isGainTraitsOnFriendlyAll()`、`CyPlayer.isFriendlyTraitGainedFrom(ePlayer)`。

```xml
<TraitGain>
	<OnFriendly>
		<bAll>1</bAll>
	</OnFriendly>
</TraitGain>
```
