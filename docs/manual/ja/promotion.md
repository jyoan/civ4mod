# 昇進のタグ

この Mod が `Assets\XML\Units\CIV4PromotionInfos.xml` の `PromotionInfo` に足したタグ。このために Schema の `CIV4UnitSchema.xml` を Mod に加えてあるので、タグは Schema の順序で書く。タグはすべて省略できる。省略すると 0・偽・「なし」になる。戦闘力のタグは `promotion-combat.md`、呪文は `spell.md`。

昇進の与え方:

- ユニットは、本体どおり（レベルアップ）、`UnitInfo/FreePromotions`、志向の昇進の組（`FreePromotionSets`）、呪文、Python から昇進を得る。
- ユニットの状態を表す昇進（「毒」「祝福」など）は、レベルアップで選べないように `UnitCombats` を空にする。

## 経験値と消滅

### PromotionInfo/Expire

| タグ | 値 | 意味 |
|---|---|---|
| `iChance` | 整数（%） | 持ち主のターンの開始時に、この確率で昇進が消える。 |
| `bByCombat` | 真偽 | 戦闘で生き残ると昇進が消える。 |
| `bWhenHealed` | 真偽 | ターンの開始時にダメージが 0 なら昇進が消える。 |

### PromotionInfo/FreeXP

| タグ | 値 | 意味 |
|---|---|---|
| `iPerTurn` | 整数 | 毎ターンの開始時（回復の後）に得る経験値。 |
| `iCap` | 整数 | `iPerTurn` で、経験値がこの値より増えない。既定 100。 |
| `iTurns`（v4） | 整数 | `iPerTurn` を、毎ターンではなくこのターン数ごとに得る。ユニットが作られたターンから数える。標準の速度のターン数で、ほかの速度では伸び縮みする。既定 1。 |

戦闘の経験値ではないので、補正を受けず、大将軍のポイントにもならない。

```xml
<Expire>
	<iChance>20</iChance>
	<bByCombat>1</bByCombat>
</Expire>
<FreeXP>
	<iPerTurn>1</iPerTurn>
	<iCap>50</iCap>
</FreeXP>
```

### PromotionInfo/BarbarianExperience

蛮族と動物との戦闘の経験値。経験値を得る側のユニットの昇進で決まる。

| タグ | 値 | 意味 |
|---|---|---|
| `bNoCap`（v3） | 真偽 | 蛮族・動物との戦闘の経験値に上限がない。本体は、ユニットの経験値が蛮族相手で 10、動物相手で 5 に達すると増えない。 |
| `bGreatGeneral`（v3） | 真偽 | 蛮族・動物との戦闘の経験値も、大将軍のポイントになる。本体ではならない。`bNoCap` がなくても使える。 |

```xml
<BarbarianExperience>
	<bNoCap>1</bNoCap>
	<bGreatGeneral>1</bGreatGeneral>
</BarbarianExperience>
```

## 戦闘の結果

ここでいう戦闘は通常の攻撃・防御。空中戦・迎撃・爆撃・付随ダメージ・核は含まない。**勝利**は、相手が倒れて自分が生き残ったとき（自爆ユニットは勝者ではない。撤退は勝者なし）。判定は、ユニットが**戦闘中に持っていた**昇進で行う。

結果は次の順に起きる: 勝利の昇進 → 資金 → 国庫 → 回復 → 捕獲 → 奴隷化 → 昇進の奪取。

### PromotionInfo/CombatPromotions

| タグ | 値 | 意味 |
|---|---|---|
| `Victory` | `<PromotionType>` | 勝利すると、この昇進を得る。 |
| `iVictoryChance` | 整数（%） | `Victory` の確率。既定 100。 |
| `Apply` | `<PromotionType>` | 戦闘の後、生き残った相手にこの昇進を与える（与える側が倒れていても与える）。 |
| `iApplyChance` | 整数（%） | `Apply` の確率。既定 100。 |
| `iStealChance` | 整数（%） | 勝利すると、この確率（昇進の合計）で、相手が戦闘中に持っていて自分が持っていない昇進を 1 つ、ランダムに得る。 |
| `iStealCount` | 整数 | 勝利すると、相手が戦闘中に持っていて自分が持っていない昇進を、この個数まで奪う（昇進の合計。どれかが -1 なら全部）。自分の兵科では選べない昇進も付く。系統の手前から順に奪う（戦闘術Ⅰ → Ⅱ）。大将軍と状態の昇進は除く。動物からは奪わない。 |

- 戦闘で消える昇進（`Expire/bByCombat`）は、勝利の効果を与える前に外す。勝利で得た昇進は、その戦闘では消えない。
- その兵科で昇進を取れるかは確かめない。
- 大将軍の昇進（`bLeader`）と、状態の昇進（`UnitCombats` が空）は奪えない。
- 昇進を奪ったときは、両者にメッセージが出る。

```xml
<CombatPromotions>
	<Victory>PROMOTION_BLOODLUST</Victory>
	<iVictoryChance>50</iVictoryChance>
	<Apply>PROMOTION_POISONED</Apply>
</CombatPromotions>
```

### PromotionInfo/CombatSpoils

値はすべて勝者の昇進の値の**合計**で、攻撃でも防御でも働く。

| タグ | 値 | 意味 |
|---|---|---|
| `iGold` | 整数 | 勝利したときに得る資金。合計が正のとき。 |
| `iGoldPerStrength` | 整数（%） | 勝利したときの資金。倒したユニットの基本の戦闘力（`iCombat`）のこの % の金。ゲーム速度の `iTrainPercent` をかける（標準 100、マラソン 300）。蛮族・動物に勝っても得る。`iGold` と合わせて 1 つのメッセージで出る。 |
| `iGoldStealPercent` | 整数（%） | 倒したユニットの持ち主の国庫から、この % を奪う。 |
| `iGoldStealMax` | 整数 | `iGoldStealPercent` で奪う最大額。省略・-1・0 なら上限なし。 |
| `iHealPercent` | 整数（%） | 勝利したときに回復するダメージ。 |
| `iCapturePercent` | 整数（%） | 倒したユニットと同じ種類のユニットを、勝者のタイルに新しく作る確率。 |
| `iBarbarianCapturePercent`（v3） | 整数（%） | 倒したのが蛮族のユニットのとき、`iCapturePercent` に足す確率。動物は捕獲しない。 |
| `CapturePrereqTech`（v3） | 技術 | この昇進の `iCapturePercent` は、持ち主のチームがこの技術を得てから働く。`iBarbarianCapturePercent` には関係しない。 |
| `CostCommercePercents` | `<iCommerce>` を金・研究・文化・諜報の順に | 倒したユニットの種類の生産コスト（ゲーム速度の `iTrainPercent` をかける）のこの % を、その商業として得る。金は国庫、研究は研究中の技術、文化は首都、諜報は倒したユニットの文明への諜報ポイント（蛮族には捨てる）。作れないユニット（動物）からは得ない。 |
| `iExperiencePercent` | 整数（%） | 倒したユニットの経験値のこの % を得る。 |
| `bUpgradeToLoser` | 0/1 | 倒したユニットのユニットクラスが、自分のアップグレードの線の先（何段先でも）にあれば、そのクラスの自分の文明のユニットに変わる。資金・前提の技術・資源は要らず、ターンも終わらない。昇進・経験値・ダメージ・移動力は引き継ぐ。 |

- 捕獲したユニットは、倒したユニットの昇進と経験値を引き継がないが、新しいユニットが得る昇進は付く。そのターンは動けない。
- 捕獲しないのは、倒したのが動物、陸と海などドメインが違う、陸のユニットが水上から勝った（船からの攻撃）、勝者が蛮族のとき。

```xml
<CombatSpoils>
	<iGold>10</iGold>
	<iGoldStealPercent>10</iGoldStealPercent>
	<iGoldStealMax>100</iGoldStealMax>
	<iCapturePercent>25</iCapturePercent>
</CombatSpoils>
```

### PromotionInfo/Enslavement

勝利すると、このノードを持つ昇進を順に判定し、倒した相手を、勝者の文明のユニットとして勝者のタイルに作る。そのターンは動けない。

| タグ | 値 | 意味 |
|---|---|---|
| `iChance` | 整数（%） | 確率。 |
| `EnslavedUnitClass` | `<UnitClassType>` | 作るユニットのユニットクラス。 |
| `UnitClasses` | `<EnslavementUnitClass>` のリスト | 倒した相手のユニットクラスから、作るユニットクラスを決める対応表。各項目は `<UnitClassType>`（倒したユニット）と `<EnslavedUnitClass>`（作るユニット）。表にない相手は `EnslavedUnitClass` を使う。作るユニットクラスを `NONE` と書くと、そのユニットクラスは捕らえない。 |

- 同じ戦闘で `iCapturePercent` の捕獲が起きたとき、倒したのが動物のとき、勝者が蛮族のとき、倒したのが消える召喚ユニットのときは、奴隷化しない。
- 作るユニットがそのタイルにいられないとき（陸のユニットを海上に。勝者の都市・砦は可）や、ユニットクラスの数の上限に達しているときも奴隷化しない。
- 両者にメッセージが出る。

```xml
<Enslavement>
	<iChance>50</iChance>
	<EnslavedUnitClass>UNITCLASS_WORKER</EnslavedUnitClass>
	<UnitClasses>
		<EnslavementUnitClass>
			<UnitClassType>UNITCLASS_SETTLER</UnitClassType>
			<EnslavedUnitClass>UNITCLASS_SETTLER</EnslavedUnitClass>
		</EnslavementUnitClass>
		<EnslavementUnitClass>
			<UnitClassType>UNITCLASS_SCOUT</UnitClassType>
			<EnslavedUnitClass>NONE</EnslavedUnitClass>
		</EnslavementUnitClass>
	</UnitClasses>
</Enslavement>
```

## 移動

### PromotionInfo/bRivalTerritory

- 値: 真偽。既定は偽。
- 国境を開いていない他国の領土にも入れる。`UnitInfo` の同名のタグと同じ。

### PromotionInfo/Movement/bRiverNavigation

- 値: 真偽。既定は偽。
- 艦船が川を進める。
- 川に面した陸のタイル（都市を除く）に入れる。水のタイルからはどの川のタイルにも入れる（河口）。陸のタイルどうしでは、川に沿うとき、または川をはさんで向かい合うときだけ進める。
- 都市は本体のまま（味方の都市だけ。運河）。
- 川のタイルの移動コストは、地形・地形の特徴によらず 1 で、道路は使わない。
- 川のタイルは船が行動できる場所になるので、船はそこで自分で守る（地形の防御も受ける）。
- 船から陸のユニットへの攻撃と、陸の施設の略奪はできない（本体と同じ）。`Movement/bRiverAttack` があれば攻撃できる。
- 船が運んでいる陸上ユニットは、タイルが陸なので普通の移動で降りられ、そこから攻撃しても上陸攻撃の不利はない。
- 全員が川を進めるグループを川のタイルへ動かすと、積んだユニットを上陸させずに船ごと進む。
- 他国の領土に入る条件は変えない。
- AI の船も川を通り、川のタイルを行き先・攻撃の相手の候補にする。川を使う計画までは立てない。
- Python: `CvPromotionInfo.isRiverNavigation()`、`CyUnit.isRiverNavigation()`。

### PromotionInfo/Movement/bRiverAttack

- 値: 真偽。既定は偽。
- 川のタイルに入れる船（`bRiverNavigation`）が、そのタイルにいる陸のユニットを攻撃・捕獲できる。勝った船はそのタイルに移る。
- 海から攻撃すると、本体の上陸攻撃の不利がかかる。
- Python: `CvPromotionInfo.isRiverAttack()`、`CyUnit.isRiverAttack()`。

### PromotionInfo/Movement/bFreeEmbark

- 値: 真偽。既定は偽。
- 陸上ユニットが海上の船に乗るときは移動力を使わず（最小の 1/60）、船に積まれても残りの移動力を捨てない。海上の船から陸へ降りるときは、普通の移動と同じく降りた先の地形のコストを払う。
- 本体では、乗るのに 1 を使い、積まれると残りの移動力をすべて捨て、降りるのに残りの移動力をすべて使う。
- 上陸攻撃の不利は変えない。
- 都市や川のタイルにいる船（陸のタイル）との乗り降りは、もともと普通の移動。
- Python: `CvPromotionInfo.isFreeEmbark()`、`CyUnit.isFreeEmbark()`。

### PromotionInfo/Movement/ImpassablePlotPassages

- 値: `<ImpassablePlotPassage>` のリスト。省略できる。
- 各項目は `<TerrainType>` **か** `<FeatureType>` のどちらかと、次のタグを持つ。

| タグ | 値 | 意味 |
|---|---|---|
| `iDamagePercent` | 整数（%） | そこで自分のターンの開始時を迎えると、最大 HP のこの % のダメージを受ける（0 で無傷。**死ぬことがある**。輸送中は受けない）。 |
| `iExtraMoveCost` | 整数 | そのタイルに入る追加の移動コスト。省略できる。 |
| `bRemoveFeature` | 真偽 | そのタイルに入ると地形の特徴が消える。省略できる。 |

- 書いた通行不可タイルに入れる。`TERRAIN_PEAK` は山岳のタイルを指す。
- 同じタイルに複数の昇進が当てはまるときは、最も少ないダメージと最も少ない追加コストを使う。
- **陸上ユニットは氷河（`FEATURE_ICE`）の上も歩ける**。本体の氷河は水上にしかなく、陸上ユニットは水上に入れないが、書いてあればこの規則を外す。氷河にいる陸上ユニットは海からの攻撃の扱いを受けない（上陸のペナルティなし、砲兵も攻撃可、撤退可）。
- 船が陸に入れない規則は変えないので、`TERRAIN_PEAK` を書いても船は山岳に入れない（氷河には入れる）。ユニットの `TerrainImpassables` も変えないので、ガレー船のように外洋に入れない船は、外洋の上の氷河にも入れない（自国の文化圏内なら入れるのは、本体の外洋と同じ）。
- `bRemoveFeature` で水上の特徴を消すのは船だけで、氷河を歩く陸上ユニットは消さない。氷河が消えたところに陸上ユニットがいれば、最寄りの有効なタイルへ移る。
- 攻撃は本体のまま。昇進のないユニットは、通行不可タイルのユニットを近接攻撃できない（砲撃・空爆は可）。
- 昇進を失ったときはそのタイルに留まる。出ることはできるが（本体の無効な場所からの移動と同じく移動力をすべて使う）、ダメージは受けなくなる。
- 説明文は、たとえば「通行できる: 氷河」「通行できる: 山岳（そこでターンを迎えると最大HPの34%のダメージ）」。
- Python: `CvPromotionInfo.getNumImpassablePlotPassages()`、`getImpassablePlotPassageTerrain(i)`、`getImpassablePlotPassageFeature(i)`、`getImpassablePlotPassageDamage(i)`。

```xml
<Movement>
	<bRiverNavigation>1</bRiverNavigation>
	<ImpassablePlotPassages>
		<ImpassablePlotPassage>
			<FeatureType>FEATURE_ICE</FeatureType>
			<iDamagePercent>0</iDamagePercent>
			<iExtraMoveCost>1</iExtraMoveCost>
			<bRemoveFeature>1</bRemoveFeature>
		</ImpassablePlotPassage>
		<ImpassablePlotPassage>
			<TerrainType>TERRAIN_PEAK</TerrainType>
			<iDamagePercent>34</iDamagePercent>
		</ImpassablePlotPassage>
	</ImpassablePlotPassages>
	<iRiverCrossingDamagePercent>10</iRiverCrossingDamagePercent>
</Movement>
```

### PromotionInfo/Movement/iRiverCrossingDamagePercent

- 値: 整数（%）。既定 0。
- 川を渡るたびに、最大 HP のこの % のダメージを受ける（昇進の合計）。
- グループの移動の途中なので死なせず、HP 1 で止める。
- 水陸両用や橋梁建設があっても受ける。AI は避けない。

## 略奪

### PromotionInfo/Pillage

| タグ | 値 | 意味 |
|---|---|---|
| `bNoMoveCost` | 真偽 | 略奪で移動力を使わない（本体は 1 使う）。略奪を始めるのに移動力が残っている必要があるのは本体と同じ。同じタイルの施設と道路を続けて略奪し、そのまま進める。 |
| `iHealPercent` | 整数（%） | 略奪するたびに、最大 HP のこの % を回復する（合計）。 |
| `iExperience` | 整数 | 施設を略奪するたびに得る経験値（合計）。道路の略奪と、自分のチームの領土の略奪では得ない。戦闘の経験値ではないので、大将軍のポイントにならず、指揮官（Leadership）の % もかからない。 |

```xml
<Pillage>
	<bNoMoveCost>1</bNoMoveCost>
	<iHealPercent>25</iHealPercent>
	<iExperience>1</iExperience>
</Pillage>
```

## 沈んだ船の積み荷

### PromotionInfo/Shipwreck

この昇進を持つ船が消えると、乗っているユニットは死なずに、近くの陸か都市へ移る（漂着）。

| タグ | 値 | 意味 |
|---|---|---|
| `iRange` | 整数 | 船のタイルから何タイル以内（縦・横・斜めの歩数）へ移れるか。1 以上で有効。 |
| `iHealthPercent` | 整数（%） | 移ったユニットの体力を、今の体力のこの % にする（1 より下げない）。省略・0・100 なら今のまま。 |
| `DeadlyTerrains` | `<TerrainType>` のリスト | 船がこの地形のタイルで消えたときは、本体どおり全員死ぬ。書いていない地形（川や都市の陸のタイルも）では助かる。 |

- 船の消え方は問わない（戦闘・航空攻撃・核・解散・資金不足の解散・イベント）。持ち主が滅びるときとワールドビルダーでの削除は除く。
- 陸のユニット（非戦闘ユニットも）は、ふだんの移動で入れる陸のタイルへ移る。戦争中の相手の領土には移るが、通行条約のない平時の相手の領土には移らない。
- 航空機とミサイルは、基地にできる自分か味方の都市（空きがあるもの）へ移る。
- 敵の都市と、見えている敵のユニットがいるタイルには移らない。移れるタイルがなければ、そのユニットは死ぬ。
- 一番近いタイルを選ぶ。同じ距離なら戦争中の相手の領土でないタイル。船が川や都市の陸のタイルにいれば、そこで降りるだけ。
- 移ったユニットはそのターンは動けない。持ち主にメッセージが出る。
- 効くかどうかは船の昇進で決まる。全部の船に配るときは、志向の `FreePromotionSets` で `bFreePromotionAllUnitCombats` と `bFreePromotionNoUnitCombat` に `FreePromotionDomains` の `DOMAIN_SEA` を付ける。
- Python: `CvPromotionInfo.getShipwreckRange()`、`getShipwreckHealthPercent()`、`getNumShipwreckDeadlyTerrains()`、`getShipwreckDeadlyTerrain(i)`。

```xml
<Shipwreck>
	<iRange>3</iRange>
	<iHealthPercent>50</iHealthPercent>
	<DeadlyTerrains>
		<TerrainType>TERRAIN_OCEAN</TerrainType>
	</DeadlyTerrains>
</Shipwreck>
```

## そのほかの能力

### PromotionInfo/bNoDamagePenalty

- 値: 真偽。既定は偽。
- 傷を負っても戦闘力が下がらない。戦闘の勝率とダメージは、無傷と同じになる。
- HP はそのままなので、耐えられる攻撃の回数は減り、0 になれば死ぬ。
- 航空ユニットには効かない。
- ユニットの表示（ホバー、スタックの一覧、選択中のパネル）も無傷の戦闘力になる。
- 軍事顧問の戦力の合計は、HP の分を引いたまま。

### PromotionInfo/bChooseGoody

- 値: 真偽。既定は偽。
- その昇進を持つユニットが部族集落に入ると、人間のプレイヤーには報酬を選ぶ画面が出る。
- 選択肢は、難易度の報酬の一覧（`HandicapInfo/Goodies`）のうち、そこで受け取れるもの。悪い報酬（`bBad`。敵対的な蛮族など）は除く。ボタンの文字は報酬の内容から作る（金額はゲーム速度の補正込みの範囲）。
- 選択肢が 1 つならそのまま受け取り、0 なら本体どおりランダム。
- 部族集落は入った時点で消える。
- 選んだ結果は全員のパソコンに送るので、マルチプレイでも同期する。
- AI は本体どおりランダム。Python の `doGoody` が部族集落を処理したときは本体どおり。
- 画面を開いたままセーブして読み込むと、報酬は失われる。

### PromotionInfo/bAIControl（v3）

- 値: 真偽。既定は偽。
- その昇進を持つユニットは、人間のプレイヤーのものでも AI が動かす。選んで見ることはできるが、命令はできず、ほかのユニットとグループを組めない。ターンの終了を待たせない。
- 近くの敵を攻撃し（勝率 20% 以上）、いなければ見回る。
- **嵐**: `bOnlyDefensive` のユニットに、周りにダメージを与える[呪文](spell.md)（`iDamage`・`iRange`・`bAllowAI`。条件はそのユニットかユニットの分類か昇進）を持たせると、攻撃の代わりに敵を追い、毎ターンの終わりに呪文を唱える。積み荷のある船を先に狙う。戦闘力を高くしておけば、倒されず、そのタイルを塞ぐ。
- 嵐のタイルに自分のユニットがいると、嵐が代わりに防御する。
- ユニットの `FreePromotions` で持たせる。敵の艦隊のそばに出すには、志向の `PyOnTurnStart` で [`summonAtEnemyFleet`](trait-hooks.md) を使う。
- Python: `CvPromotionInfo.isAIControl()`、`CyUnit.isAIControl()`

```xml
<PromotionInfo>
	<Type>PROMOTION_STORM</Type>
	<Description>TXT_KEY_PROMOTION_STORM</Description>
	<bAIControl>1</bAIControl>
	<Button>...</Button>
</PromotionInfo>
```

### PromotionInfo/bForcedLabor

- 値: 真偽。既定は偽。
- この昇進を持つユニットが作業（施設・道・森の伐採など、すべての作業）をすると、その作業はすぐに終わる。
- 本来かかったターン数 T は、同じ持ち主の、同じタイルで同じ作業をしている `bForcedLabor` のユニット（動けないものを除く）の作業量の合計から出す。
- 作業したユニットはこのターンの移動を終え、T ターンの間は動けない（動けないタイマー。自分のターンの終わりに 1 減る）。完成が早いだけで、再び動けるのは強制労働なしと同じターン（前借り）。例: 2 ターンの作業は 1 ターン目に完成し、2 ターン目は動けず、3 ターン目から動ける。
- スタックなら全員が同じターン数になる。ユニットのマウスオーバーに残りターンが出る。
- 作業の費用（金）は本体どおり。
- 労働者のような兵科のないユニットは、レベルアップで取れない。`UnitInfo/FreePromotions` か、志向の `FreePromotionSets`（`FreePromotionUnitClasses`）で配る。

### PromotionInfo/bHiddenNationality

- 値: 真偽。既定は偽。
- 国籍を隠す（FFH2 と同じ名前・動き）。本体は `UnitInfo` で私掠船だけが持つ能力だが、この Mod ではユニットごとに、ユニットの種類か昇進で働く。
- ほかのチームには蛮族に見え（自国の都市の中では見える）、ツールチップに持ち主が出ない。
- 常に敵対する。宣戦せずに攻撃でき、攻撃もされる（自国の都市の中では普通）。どの国の領土にも入れる。厭戦感情と戦果に数えない。
- 昇進で国籍を隠したユニットは捕獲しない（ユニットも都市も）。私掠船は本体どおり。
- 輸送船が国籍を隠していなければ、乗っているユニットも隠れない。
- 国籍を隠したユニットと隠していないユニットは、同じスタックにできない。
- 昇進の付け外しで状態が変わると、封鎖をやめ、スタックから外れる。

### PromotionInfo/FeatureSpreads

- 値: `<FeatureSpread>` のリスト。省略できる。
- ターンの終わりに、地形の特徴をまく。

| タグ | 値 | 意味 |
|---|---|---|
| `FeatureType` | `<FeatureType>` | まく地形の特徴。 |
| `iSpreadChance` | 整数（%） | タイルごとの確率。 |
| `iSpreadRange` | 整数 | 0（既定）はユニットのいるタイルだけ。N は周囲 N マスの正方形。 |
| `bNotOwnPlot` | 真偽 | ユニットのいるタイルにはまかない。 |
| `bForce` | 真偽 | 既存の地形の特徴を置き換え、施設を消す。 |

- `bForce` がなければ、森が自然に広がるときと同じ条件で、置けるタイルにだけ置く（地形の特徴も施設もなく、資源があればその資源がその地形の特徴を許す）。
- `bForce` は核の死の灰と同じ扱い。陸で、通行可で、都市以外のタイルだけ。核に耐える地形の特徴は置き換えない。恒久的な施設（`bPermanent`）と名所（`iUniqueChance`）のあるタイルは飛ばす。死の灰（`FEATURE_FALLOUT`）は置ける地形がないので `bForce` が必要。
- 持ち主に関係なく、他国の領土にもまく。
- 乱数は、置けるタイルでだけ引く。

```xml
<FeatureSpreads>
	<FeatureSpread>
		<FeatureType>FEATURE_FOREST</FeatureType>
		<iSpreadChance>25</iSpreadChance>
		<iSpreadRange>1</iSpreadRange>
		<bNotOwnPlot>1</bNotOwnPlot>
	</FeatureSpread>
</FeatureSpreads>
```

### PromotionInfo/BonusAffinities

同じノード・同じタグが `UnitInfo`（`CIV4UnitInfos.xml`）にもある。名前は FFH2 と同じ。

- 値: `<BonusAffinity>` のリスト。各項目は `<BonusType>` と `<iAffinity>`。省略できる。
- 持ち主がその資源を持つ数 1 つにつき、ユニットの戦闘力（基本の戦闘力）が `iAffinity` だけ変わる（マイナスも可）。
- 数は、首都の交易網の中の数（輸入も含む。首都がなければ 0）。ユニットと、持っているすべての昇進の値を合計する。
- そのつど計算するので、資源の数が変わるとすぐに変わる。
- 基本の戦闘力が 0 のユニット（労働者など）には効かず、効くユニットの戦闘力は 1 未満にならない。
- ユニットと昇進の説明に「持っている銀 1 つにつき戦闘力 +1」、ユニットのマウスオーバーに「（今 +3）」と出る。
- Python: `CvUnitInfo` と `CvPromotionInfo` の `getBonusAffinity(eBonus)`。

```xml
<BonusAffinities>
	<BonusAffinity>
		<BonusType>BONUS_SILVER</BonusType>
		<iAffinity>1</iAffinity>
	</BonusAffinity>
</BonusAffinities>
```

### PromotionInfo/Construction

- 値: `<BuildTypes>`（`<BuildType>` のリスト）と `<iWorkRate>` を持つノード。
- この昇進を持つユニットは、ユニットの種類の `Builds` に加えて、`BuildTypes` の作業もできます（兵科のあるユニットに、道路や砦を造らせるときに使います）。
- `iWorkRate` は、ユニットの作業速度に足します（労働者は 100。兵科のあるユニットは 0 なので、書かないと作業が進みません）。前提技術・領土・労働者速度の補正は、労働者と同じです。
- 書いた作業を置き換える固有の作業（`ReplacedBuild`・`UnitsFromBuild`）もできます。
- AI は、労働者の役割にはせず、平時は自国に道路を敷き、戦争で敵の都市を攻め落とせないときに `bEnemyTerritory` の施設を造ります。
- 労働者の自動化のボタンは出ません。
- Python: `CvPromotionInfo.isConstruction()`・`getConstructionWorkRate()`・`getNumConstructionBuilds()`・`getConstructionBuild(i)`・`isConstructionBuild(iBuild)`。

```xml
<Construction>
	<BuildTypes>
		<BuildType>BUILD_ROAD</BuildType>
	</BuildTypes>
	<iWorkRate>100</iWorkRate>
</Construction>
```

## 都市での駐在（v4）

### PromotionInfo/Presences

この昇進を持つユニットが都市のタイルにいる間だけ働く効果。`<Presence>` のリストで、都市の種類ごとに効果を変えられる。総督、使節、潜入した工作員などに使う。

| タグ | 値 | 意味 |
|---|---|---|
| `CityOwner` | 下の 3 つ | どの都市で働くか。`OWN`（自分とチームの都市）、`FOREIGN`（戦争していない他の文明の都市）、`ENEMY`（戦争中の相手の都市）。必ず書く。 |
| `CityCondition` | 都市の条件 | 都市を絞る（`bCapital` で首都だけなど。[actions.md](actions.md) と同じ条件）。省略できる。 |
| `iMilitaryProductionModifier` | 整数（%） | その都市の軍事ユニットの生産。 |
| `iCombatPercent` | 整数（%） | その都市から `iRange` タイル以内の、自分のユニットの戦闘力。 |
| `iRange` | 整数 | `iCombatPercent` の範囲。省略すると都市のタイルだけ。 |
| `iCityAttackPercent` | 整数（%） | その都市を攻撃する、自分のユニットの戦闘力。 |
| `iAttitudeTurns` | 整数（ターン数） | このターン数ごとに、都市の持ち主の自分への態度が +1。 |
| `iMaxAttitude` | 整数 | その態度の上限。省略か -1 なら上限なし。 |
| `iAttitudeDecayTurns` | 整数（ターン数） | ユニットが去ったあと、このターン数ごとに 1 ずつ戻る。省略すると戻らない。 |
| `bRevealWarPlans` | 真偽 | 都市の持ち主の戦争計画が見える。 |
| `bRevealHiddenAttitude` | 真偽 | 都市の持ち主の態度の、隠れた部分が見える。 |
| `bAlwaysTalks` | 真偽 | 都市の持ち主の AI が、戦争中でも交渉を拒まない。条件を受けるかどうかは、AI がいつもどおり決める。 |

- ターン数は標準の速度のもので、ほかの速度では伸び縮みする。
- 複数のユニットや昇進の値は足す。態度の上限は、最も大きいものを使う。
- ほかの文明の都市に入れるのは、そこに入れるユニットだけ（国境開放、`bRivalTerritory` など）。敵の都市には、大スパイのような見えないユニット（`Invisible`）なら入って残れる。
- AI: 戦えないユニットがこの昇進を持つと、効果の大きい都市へ移ってとどまる。
- Python: `CyUnit.getPresenceCombatPercent()`・`getPresenceCityAttackPercent(pCity)`、`CyCity.getPresenceMilitaryProductionModifier()`、`CyPlayer.getPresenceAttitude(ePlayer)`（このプレイヤーの、`ePlayer` への態度）・`AI_isWillingToTalk(ePlayer)`、`CvPromotionInfo.getNumPresences()`・`getFreeXPTurns()`。

```xml
<FreeXP>
	<iPerTurn>1</iPerTurn>
	<iTurns>3</iTurns>
</FreeXP>
<Presences>
	<Presence>
		<CityOwner>OWN</CityOwner>
		<iMilitaryProductionModifier>20</iMilitaryProductionModifier>
	</Presence>
	<Presence>
		<CityOwner>FOREIGN</CityOwner>
		<CityCondition>
			<bCapital>1</bCapital>
		</CityCondition>
		<iAttitudeTurns>10</iAttitudeTurns>
		<iMaxAttitude>3</iMaxAttitude>
		<iAttitudeDecayTurns>10</iAttitudeDecayTurns>
	</Presence>
</Presences>
```

## Actions と Python のフック（v3）

昇進は、持っているユニットに何かが起きたとき（戦闘に勝った、1 歩進んだ、施設を作った、略奪した、昇進を得たなど、11 の出来事）に効果を起こせる。多くの効果は Python なしで、`PromotionInfo/Actions` に XML だけで書ける。出来事・条件・効果の表と例は [actions.md](actions.md)。

Action で足りないときは、同じ出来事の Python のフックを使う。式は `EntryPoints\CvHookInterface.py` が評価する。そのファイルの先頭に、フックごとの呼ばれる時点・使える名前・サンプル・決まりをまとめてある。共通の関数は `CvHookUtils.py`（`gainGold`・`createUnits`・`addPromotion`・`healUnit`・`addCulture`・`isOnFeature` など。志向・呪文のフックからも使える）。

タグは `PyOnCreated`、`PyOnDeath`、`PyOnCombatWin`、`PyOnCombatLoss`、`PyOnWithdraw`、`PyOnBeginTurn`、`PyOnMove`、`PyOnImprovementBuilt`、`PyOnPillage`、`PyOnCityCaptured`、`PyOnPromoted`、`PyOnSpreadReligion`、`PyOnSpreadCorporation`。いつ呼ばれるかと、それぞれで使える名前は [actions.md の表](actions.md#ユニットと昇進の出来事)にある。

- 撤退は勝ちでも負けでもない（`PyOnWithdraw`）。
- `PyOnMove` は 1 歩ごとに呼ばれる。重い処理を書かない。
- 昇進は、戦闘中に持っていたもので判定するので、戦闘で外れる昇進のフックも呼ばれる。
- どのフックでも使える名前: `pUnit`、`pPlayer`（持ち主）、`ePromotion`。
- 戦闘のフックでは `pUnit`・`pOpponent` を消したり回復させたりしない。ユニットを消すときは、遅延の `pUnit.kill(True, -1)` を使う。
- ワールドビルダーでは呼ばない。
- フックの説明文は自動では出ないので、昇進の `Help` に手で書く（`Actions` の説明文は自動で出る）。

```xml
<PyOnCombatWin>gainGold(pPlayer, 5)</PyOnCombatWin>
<PyOnBeginTurn>healUnit(pUnit, 10)</PyOnBeginTurn>
```
