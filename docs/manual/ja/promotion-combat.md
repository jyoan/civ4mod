# 昇進のタグ: 戦闘力

この Mod が `Assets\XML\Units\CIV4PromotionInfos.xml` の `PromotionInfo` の `ConditionalCombat` ノードに足したタグ。戦闘の相手・場所・持ち主の状態によって、戦闘力を % で変える。戦闘の結果（金・捕獲・経験値など）とそのほかの昇進のタグは `promotion.md`。

- タグはすべて省略でき、`<ConditionalCombat>` の中に Schema の順序で書く。省略すると 0（書いてあるものは「上限なし」）になる。
- 特に書いていなければ、補正は攻撃でも防御でも効き、ユニットのほかの戦闘力の補正に足され、ユニットの持つすべての昇進の値が合計される。
- 値は戦闘のたびに（戦闘力を表示するたびに）数えるので、すぐに変わる。AI が計算する勝率には含まれるが、AI の昇進の評価は変えていない。
- 昇進の説明文に効果が出て、戦闘の勝率の内訳には補正ごとに 1 行出る。相手によらない補正は、ユニットの説明の「戦闘力 +X%」にも含まれる。
- 昇進をユニットに与えるには、`UnitInfo/FreePromotions` か、志向の昇進の組（`FreePromotionSets`。`bFreePromotionAllUnitCombats` で全戦闘ユニットに配れる）を使う。

```xml
<ConditionalCombat>
	<iInBorders>15</iInBorders>
	<iOtherReligion>10</iOtherReligion>
	<iGoldenAge>10</iGoldenAge>
</ConditionalCombat>
```

## 場所・時期

値はすべて整数（%）。

| タグ | 意味 |
|---|---|
| `iInBorders` | ユニットのいるタイルが自国の領土（タイルの持ち主がユニットの持ち主）。攻撃でも、ユニット自身のいるタイルで判定する。 |
| `iOverseas` | ユニットのいるタイルが、持ち主の首都とは別の地域。外洋はどの地域にも属さないので海外にならない。攻撃でも、ユニット自身のいるタイルで判定する。 |
| `iForeignTerritory` | ユニットのいるタイルが他国の領土（タイルの持ち主が自分のチーム以外）。持ち主のないタイルでは効かない。攻撃でも、ユニット自身のいるタイルで判定する。 |
| `iFlatland` | 平地での戦闘。丘陵・山・水域でなく、森林・ジャングル（防御ボーナスのある地形の特徴）もないタイルで、平地の都市も入る。攻撃されたタイル（防衛する側のいるタイル）で判定し、攻撃でも防御でも効く。元のゲームの `iHillsAttack`・`iHillsDefense` と同じ判定で、そちらに負の値を書けば「丘陵が苦手」にできる。 |
| `iCoastal`（v3） | 海に面した陸にいる陸のユニット（港の都市も）と、近海にいる船。湖と外洋では効かない。どの国の海岸でも、攻撃でも防御でも、ユニット自身のいるタイルで判定する。航空ユニットには効かない。 |
| `iFlatlandWithdrawal`（v3） | 戦闘力ではなく、退却のチャンス（撤退率）に足す。平地（`iFlatland` と同じ）にいる敵を**攻撃するとき**だけ効く。足した合計は 90% まで。撤退したときに経験値などを与えるには、昇進の [Actions](actions.md) の `OnWithdraw` を使う。 |
| `iAnarchy` | 持ち主が無政府状態の間。 |
| `iGoldenAge` | 持ち主が黄金期の間。 |
| `iGoldenAgeAdvantage` | 持ち主が黄金期で、戦闘の相手のプレイヤーが黄金期でないとき（蛮族は黄金期にならないので常に当てはまる）。`iGoldenAge` とは別のタグ。 |
| `iDefense` | そのユニットが防衛するとき。 |

- `iAnarchy` と `iGoldenAge` は、`ConditionalFreeTraits` で戦闘力の補正を持つ志向を付け外しする形の代わり。昇進は付いたままで、効果だけがその間に出るので、今いるユニットにもすぐ効く。

## 相手

| タグ | 意味 |
|---|---|
| `iOtherReligion` | 持ち主に国教があり、相手の文明の国教がそれと違うとき。国教なしも違う扱いなので、蛮族にも効く。 |
| `iBarbarian`（v3） | 相手が蛮族のとき（動物も）。難易度による蛮族へのボーナスとは別に足す。 |
| `iStateReligionCityAttack` | 持ち主の国教が広まっている都市を攻撃するとき。都市攻撃の補正（`iCityAttack` と同じ位置）。持ち主に国教がなければ効かない。 |
| `iConqueredCityAttack` | 元の持ち主（建設した文明）と今の持ち主が違う都市を攻撃するとき。都市攻撃の補正。自分が建設して奪われた都市にも、ほかの文明どうしの戦争で奪われた都市にも効く。 |
| `iStrongerEnemy` | 相手が、持ち主より軍事力が上の文明のとき（ゲーム情報の画面の軍事力）。蛮族のチームは対象外。 |
| `iFormerMaster` | 相手が、持ち主のチームの現在またはかつての宗主国のとき。属国は宗主国と戦争できないので、実際に効くのはかつての宗主国。属国の状態が終わったとき（独立、降伏の解消、解放）に宗主国を記録し、ゲームの終わりまで残す。古いセーブには記録がない。 |
| `iRevenge` | 相手が、持ち主の都市を一度でも征服したことのあるプレイヤーのとき（征服が対象。取り返しても記録は消えない）。 |
| `iJustWar`（v3） | 正戦の相手のとき、大義 1 つごとに足す %。大義は志向の `JustWar`（[trait-diplomacy.md](trait-diplomacy.md)）が決めるので、持ち主がその志向を持っていなければ効かない。国籍を隠した相手（蛮族として扱われる）には効かない。 |

値はすべて整数（%）。相手との厭戦感情は次の節。

### ConditionalCombat/iWarWeariness、iWarWearinessMax

- 値: 整数。`iWarWeariness` は % にかける係数、`iWarWearinessMax` は結果の上限（%。省略・-1・0 なら上限なし）。
- 相手のチームとの厭戦感情を、それが生むはずの不満の割合（%）にする。厭戦感情による不満と同じ計算だが、相手のチームの分だけ。相手の `iEnemyWarWearinessModifier` は入れない。自分の志向・社会制度・建物の `iWarWearinessModifier` はかけない（-100% でも数える）。厭戦感情は不満が 0 でも数え続け、戦争中は少しずつ減り、和平で 99% 減る。
- 戦闘力の補正は、その割合 × `iWarWeariness` / 100。`iWarWearinessMax` で頭打ちにする。
- 昇進が複数あれば、どちらの値も足す。

```xml
<iWarWeariness>50</iWarWeariness>
<iWarWearinessMax>100</iWarWearinessMax>
```

### ConditionalCombat/TechGap

- 値: `<TechGap>` ノードの中に、整数の `iPerTech`・`iPerTechCost`・`iMax`（どれも省略できる）。
- 相手のチームが持つ技術が持ち主のチームより多いとき、その差が開くほど戦闘力が増える。持ち主のほうが進んでいるときは 0。相手が蛮族のチームでも数える（動物も蛮族のチーム）。
- `iPerTech`: 持っている技術の個数の差 1 個につきの戦闘力 %。
- `iPerTechCost`: 持っている技術の費用（XML の基本値 `iCost`）の合計の差が、平均的な技術 1 個分につきの戦闘力 %。平均的な技術 1 個の費用は、全技術の費用の合計 ÷ 技術の数。ゲーム速度・難易度・都市の数では変わらず、後ろの時代の技術の差ほど大きく効く。
- `iMax`: 結果の上限（%。省略・-1・0 なら上限なし）。
- 昇進が複数あれば、3 つとも足す。`iPerTech` と `iPerTechCost` の両方を書いたときは、足した結果に上限をかける。

```xml
<TechGap>
	<iPerTech>3</iPerTech>
	<iMax>60</iMax>
</TechGap>
```

## ConditionalCombat/AttitudeCombatPercents

- 値: `<AttitudeCombatPercent>`（`<AttitudeType>` と `<iCombatPercent>`）のリスト。最後に `<iMaxPercent>`（省略できる。既定 -1 = 上限なし）。
- 持ち主に対してその態度を持つ AI の文明 1 つにつき、戦闘力が `iCombatPercent`% 変わる（マイナスも可）。攻撃でも防御でも効く。
- 数えるのは、生きていて出会っている AI の文明。人間・蛮族・自分のチームのメンバーは数えない。態度は外交画面に出るもの（属国は友好的になる）。
- 昇進ごとに値を合計して `iMaxPercent` で頭打ちにし、そのあと昇進どうしを足す。
- 態度ごとの文明の数は、そのプレイヤーのターンの初めと、宣戦・講和のあとに数え直す（宣戦した直後の攻撃から、新しい値が効く）。ほかの態度の変化（要求を断る、宗教・社会制度を変える、新しい文明と出会うなど）は、次のターンの初めまで待つ。数はセーブに保存される。
- ユニットの説明に「（うち AI の態度から +X%）」と出る。勝率の内訳には態度ごとに 1 行（たとえば「「いらだっている」の文明より: +10%」）、上限で削られた分は「上限を超えた分: -X%」と出る。
- Python: `CvPromotionInfo.getAttitudeCombatPercent(eAttitude)`、`getAttitudeCombatMaxPercent()`、`CyUnit.getAttitudeCombatPercent()`、`CyPlayer.getAttitudeCombatCount(eAttitude)`。

```xml
<AttitudeCombatPercents>
	<AttitudeCombatPercent>
		<AttitudeType>ATTITUDE_FURIOUS</AttitudeType>
		<iCombatPercent>20</iCombatPercent>
	</AttitudeCombatPercent>
	<AttitudeCombatPercent>
		<AttitudeType>ATTITUDE_ANNOYED</AttitudeType>
		<iCombatPercent>10</iCombatPercent>
	</AttitudeCombatPercent>
	<iMaxPercent>60</iMaxPercent>
</AttitudeCombatPercents>
```

## ConditionalCombat/AttackFromTerrains、AttackFromFeatures

- 値: `<AttackFromTerrain>`（`<TerrainType>` と `<iAttackFromTerrain>`）のリストと、`<AttackFromFeature>`（`<FeatureType>` と `<iAttackFromFeature>`）のリスト。
- **攻撃する側**のいるタイルの地形・地形の特徴によって、攻撃の戦闘力（%）が変わる。防御には効かない。
- 山岳は `TERRAIN_PEAK` で書く（その下の地形は数えない）。丘陵は、下の地形と `TERRAIN_HILL` の両方を数える。地形の特徴の分も足す。
- Python: `CvPromotionInfo.getAttackFromTerrainPercent(i)`、`getAttackFromFeaturePercent(i)`、`CyUnit.getAttackFromPlotPercent(pPlot)`。

```xml
<AttackFromTerrains>
	<AttackFromTerrain>
		<TerrainType>TERRAIN_HILL</TerrainType>
		<iAttackFromTerrain>25</iAttackFromTerrain>
	</AttackFromTerrain>
</AttackFromTerrains>
<AttackFromFeatures>
	<AttackFromFeature>
		<FeatureType>FEATURE_FOREST</FeatureType>
		<iAttackFromFeature>25</iAttackFromFeature>
	</AttackFromFeature>
</AttackFromFeatures>
```

## 持ち主が持っているもの

### ConditionalCombat/BuildingCombatPercents、iBuildingCombatMaxPercent

- 値: `<BuildingCombatPercent>` のリストと、整数の `iBuildingCombatMaxPercent`（既定 -1 = 上限なし）。
- 各項目は `<BuildingClassType>` **か** `<SpecialBuildingType>` のどちらか（両方書けば建物クラス）、`<iCombatPercent>`（建物 1 つあたり）、`<bStateReligion>`（省略できる。既定 0）を持つ。
- 持ち主の全都市にあるその建物 1 つにつき、戦闘力が `iCombatPercent`% 変わる。場所を問わず、攻撃でも防御でも効く。
- 特別な建物は、既定の建物がそれに属する建物クラスをすべて数える（`SPECIALBUILDING_TEMPLE` なら 7 宗教の寺院）。
- **陳腐化した建物は数えない**。陳腐化させない志向（`bIgnoreBuildingObsolescence`・`NoObsoleteBuildingClasses`・`NoObsoleteSpecialBuildings`）で残っている建物は数える。
- `bStateReligion`: 宗教が持ち主の国教と同じ建物クラスだけを数える。国教がなければ 0。宗教のない建物クラスに付けると常に 0。
- `iBuildingCombatMaxPercent` は、その昇進の項目の合計の上限。昇進が複数あれば、昇進ごとに上限をかけてから足す。
- 説明文に「自国の兵舎 1 つにつき戦闘力 +5%」「（国教のもの）」「自国の建造物による戦闘力は最大 +20%」と出る。ユニットのマウスオーバーには「（うち建造物から +8%）」。
- Python: `CvPromotionInfo.getNumBuildingCombatPercents()`、`getBuildingCombatBuildingClass(i)`、`getBuildingCombatSpecialBuilding(i)`、`getBuildingCombatPercent(i)`、`isBuildingCombatStateReligion(i)`、`getBuildingCombatMaxPercent()`、`CyUnit.getBuildingCombatPercent()`。

```xml
<BuildingCombatPercents>
	<BuildingCombatPercent>
		<BuildingClassType>BUILDINGCLASS_BARRACKS</BuildingClassType>
		<iCombatPercent>5</iCombatPercent>
	</BuildingCombatPercent>
	<BuildingCombatPercent>
		<SpecialBuildingType>SPECIALBUILDING_TEMPLE</SpecialBuildingType>
		<iCombatPercent>3</iCombatPercent>
		<bStateReligion>1</bStateReligion>
	</BuildingCombatPercent>
</BuildingCombatPercents>
<iBuildingCombatMaxPercent>20</iBuildingCombatMaxPercent>
```

### ConditionalCombat/BonusCombatPercents、iBonusCombatMaxPercent

- 値: `<BonusCombatPercent>`（`<BonusType>` と `<iCombatPercent>`）のリストと、整数の `iBonusCombatMaxPercent`（昇進ごとの上限。省略・-1・0 なら上限なし）。
- 持ち主がその資源を持つ数 1 つにつき、戦闘力が `iCombatPercent`% 変わる。数は `BonusAffinities` と同じく、首都の交易網の中の数（輸入も含む）。
- 昇進が複数あれば、昇進ごとに上限をかけてから足す。
- ユニットのマウスオーバーに「（うち資源から +N%）」と出る。
- Python: `CvPromotionInfo.getBonusCombatPercent(i)`、`getBonusCombatMaxPercent()`、`CyUnit.getBonusCombatPercent()`。

```xml
<BonusCombatPercents>
	<BonusCombatPercent>
		<BonusType>BONUS_HORSE</BonusType>
		<iCombatPercent>5</iCombatPercent>
	</BonusCombatPercent>
</BonusCombatPercents>
<iBonusCombatMaxPercent>25</iBonusCombatMaxPercent>
```

資源によって基本の戦闘力そのものを変えるには、`promotion.md` の `BonusAffinities` を使う。

### ConditionalCombat/CivicCombatPercents（v4）

- 値: `<CivicCombatPercent>` のリスト。中身は `<CivicType>`、`<iCombatPercent>`、省略できる `<bNotOwnCivic>`。
- その社会制度を採用している文明のユニットとの戦闘で、戦闘力が `iCombatPercent`% 変わる。攻撃でも防御でも効く。
- `bNotOwnCivic` が 1 なら、自国も同じ社会制度を採用している間は効かない（省略時 0）。
- 相手が当てはまる項目はすべて足す。昇進が複数あれば、それも足す。
- `ReplacedCivic` で置き換えた社会制度も、元の社会制度と同じに数える。
- 蛮族と、国籍を隠したユニットには効かない。
- AI の指導者にその社会制度を嫌わせるには、指導者の `DislikedCivics` を別に書く。
- Python: `CvPromotionInfo.getNumCivicCombats()`・`getCivicCombatCivic(i)`・`getCivicCombatPercent(i)`・`isCivicCombatNotOwnCivic(i)`、`CyUnit.getCivicCombatModifier(ePlayer)`。

```xml
<CivicCombatPercents>
	<CivicCombatPercent>
		<CivicType>CIVIC_HEREDITARY_RULE</CivicType>
		<iCombatPercent>25</iCombatPercent>
		<bNotOwnCivic>1</bNotOwnCivic>
	</CivicCombatPercent>
</CivicCombatPercents>
```

## ConditionalCombat/Encirclement

- 値: `iSidePercent`・`iRearPercent`・`iMaxUnitsPerPlot`（どれも整数。省略できる）を持つノード。
- 包囲と支援。周囲の味方のユニットが戦闘力を足す（攻撃側は側面攻撃、守る側は支援）。
- **中心**のタイルは、攻撃するときは守る側のタイル、守るときは自分のタイル。中心の周囲 8 タイルのうち、攻撃側のいるタイルを除く 7 タイルにいる、自分と同じチームのユニットを数える。
- 攻撃側のいるタイルから見て中心の向こう側の 3 タイル（135° と 180°）が**背後**で、1 体につき `iRearPercent`。残りの 4 タイルが**横**で、1 体につき `iSidePercent`。
- 1 タイルで数えるのは `iMaxUnitsPerPlot` 体まで（既定 -1 = 上限なし）。全体の上限はない。横 10%・背後 20%・1 タイル 1 体なら、最大で 4 × 10% + 3 × 20% = +100%。
- 数えるユニット: 戦うことができる（戦闘力 1 以上）、同じドメイン（陸なら陸、海なら海。航空は数えない）、輸送中でない。移動を終えたユニット、要塞化・負傷したユニットも数える。同盟国・属国のユニットは数えない。
- 攻撃でも防御でも効く。都市への攻撃、都市での防御にも効く。
- 昇進が複数あれば、% は合計し、1 タイルの体数の上限は最も大きいもの（どれかが -1 なら上限なし）。
- 勝率の内訳に、攻撃側は「包囲 +30%（横 10%、後 20%）」、守る側は「支援 …」と出る。
- 本体の騎乗ユニットの側面攻撃（`FlankingStrikes`）とは別物なので、名前を `Encirclement` にした。
- Python: `CvPromotionInfo.getEncirclementSidePercent()`、`getEncirclementRearPercent()`、`getEncirclementMaxUnitsPerPlot()`、`CyUnit.getEncirclementPercent(pCenter, pFront)`（中心のタイルと攻撃側のタイル）。

```xml
<Encirclement>
	<iSidePercent>10</iSidePercent>
	<iRearPercent>20</iRearPercent>
	<iMaxUnitsPerPlot>1</iMaxUnitsPerPlot>
</Encirclement>
```

## ConditionalCombat/Facing

- 値: `iFrontPercent`・`iSidePercent`・`iRearPercent`（どれも整数の %。負の値も書ける。省略すると 0）を持つノード（v3）。
- 守るとき、攻撃してきた相手のいる方向で戦闘力が変わる。
  - **正面**（向いている方向のタイルと、その両隣）: `iFrontPercent`
  - **真横**（2 タイル）: `iSidePercent`
  - **背後**（3 タイル）: `iRearPercent`
- 攻撃するときと、都市の中では効かない。砦では効く。隣でないタイルからの攻撃にも効かない。
- ユニットの向きは、最後に動いた方向になる。攻撃したユニットは相手の方を向く。作られたばかりのユニットは南を向く。
- このタグを持つユニットは、攻撃されると、**戦闘のあとで**相手の方を向く。1 体で攻撃して振り向かせ、反対側の別の 1 体で背後を突ける。
- ユニットが重なっているときは、この補正を含めて一番強いものが守る。別々の方向を向かせておけば、囲まれても背後を見せない。
- このタグを持つユニットには「向きを変える」のボタンが出る。押してからタイルを選ぶと、選んでいるユニットがその方向を向く。残りの移動力をすべて使うので、そのターンは回復も要塞化も進まない。
- ユニットを選ぶと、正面のタイルが緑、背後のタイルが赤になる。ユニットの説明には「正面: 北東」のように出る（見えている敵のユニットも）。
- **AI:** ターンの終わりに、近くの敵の方を向き直す。重なったユニットは、別々の方向を受け持つ。攻撃では、勝率を通して背後を突く。昇進を選ぶときの価値は付かないので、選ばせたいなら `iAIWeight` を書く。
- 昇進が複数あれば、値を合計する。
- Python: `CvPromotionInfo.getFacingFrontPercent()`・`getFacingSidePercent()`・`getFacingRearPercent()`、`CyUnit.isFacingCombat()`・`getFacingCombatPercent(pFrom)`（攻撃してくる側のタイル）・`turnTo(eDirection)`。

```xml
<Facing>
	<iFrontPercent>50</iFrontPercent>
	<iRearPercent>-50</iRearPercent>
</Facing>
```
