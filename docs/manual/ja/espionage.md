# 諜報任務のタグ

この Mod が `CIV4EspionageMissionInfo.xml` の `EspionageMissionInfo` に足したタグ（Schema は `GameInfo\CIV4GameInfoSchema.xml`）。すべて省略できる。`<EspionageMissionInfo>` の末尾に、下の順序で置く。省略すると 0・偽・空のリストになる。

## EspionageMissionInfo/PrereqOrTraits

- ファイル: `CIV4EspionageMissionInfo.xml`
- 値: `<TraitType>` のリスト。省略できる（既定は空のリスト = 制限なし）。
- 列挙した志向の**どれか 1 つ**を持つプレイヤーだけが、その任務を使える。志向は指導者のものでも文明のものでもよい。
- スパイの任務の一覧、諜報アドバイザーの費用の表示、AI の判断に効く。
- 志向の説明文に「使える諜報任務: …」の行が出る（その志向を `PrereqOrTraits` に書いた任務の名前）。
- この行は、文明選択の画面やメインメニューのシヴィロペディアにも出る（v2 から）。

```xml
<EspionageMissionInfo>
	...
	<PrereqOrTraits>
		<TraitType>TRAIT_SECRET_POLICE</TraitType>
	</PrereqOrTraits>
</EspionageMissionInfo>
```

## EspionageMissionInfo/DisableTraits

- 値: `<TraitType>` のリスト。省略できる。
- 列挙した志向の**どれか 1 つ**を持つプレイヤーは、`PrereqOrTraits` で許されていても、その任務を使えない。
- 志向の説明文に「使えない諜報任務: …」の行が出る。
- 特定の文明から任務を外すときに使う（たとえば、スパイを破壊工作に使わない平和的な文明）。

```xml
<DisableTraits>
	<TraitType>TRAIT_PEACEFUL</TraitType>
</DisableTraits>
```

### Python

- `CyPlayer.isEspionageMissionAllowed(eMission)`: `PrereqOrTraits` と `DisableTraits` から見て、そのプレイヤーが任務を使えれば真。

## EspionageMissionInfo/bKillGreatPerson

- 値: 真偽。既定は偽。
- 対象の都市に定住している偉人を殺す任務。取り除かれるのは、建物に由来しない無料の専門家 1 人、つまり定住した偉人（イベントで得た専門家も数える）。
- 任務に `bIsTwoPhases` 1 が要る。第 1 段階で、スパイが専門家の種類（その都市にいるもの）を選ぶ。
- 費用は `iCost`。研究で払うほかの任務と同じく、ゲームの速度で変わる（遅いほど高い）。
- 対象には、偉人が殺されたことが知らされる。

## EspionageMissionInfo/bKidnapGreatPerson

- 値: 真偽。既定は偽。
- `bKillGreatPerson` と同じく、対象の都市の定住した偉人を取り除き、その偉人のユニットを、任務を行ったプレイヤーの**首都**に作る。
- 首都のないプレイヤーは誘拐できない。
- 専門家の種類を選ぶので、任務に `bIsTwoPhases` 1 が要る。
- 双方にメッセージが出る。

```xml
<EspionageMissionInfo>
	<Type>ESPIONAGEMISSION_KIDNAP_GREAT_PERSON</Type>
	...
	<iCost>800</iCost>
	<bIsTwoPhases>1</bIsTwoPhases>
	<bTargetsCity>1</bTargetsCity>
	<iDifficultyMod>50</iDifficultyMod>
	...
	<bKidnapGreatPerson>1</bKidnapGreatPerson>
</EspionageMissionInfo>
```

### Python

- `CyPlayer.getGreatPersonUnit(eSpecialist)`: その専門家の種類の偉人が変わるユニット。

### Mod が足した任務

| 任務 | iCost | iDifficultyMod |
|---|---|---|
| `ESPIONAGEMISSION_KILL_GREAT_PERSON` | 500 | 25 |
| `ESPIONAGEMISSION_KIDNAP_GREAT_PERSON` | 800 | 50 |

`PrereqOrTraits` を書いていないので、誰でも使える。特殊能力にするには `PrereqOrTraits` を足す。

## EspionageMissionInfo/bSwitchAnyCivic、iSwitchCivicCostFactor

- 値: `bSwitchAnyCivic` は真偽（既定は偽）、`iSwitchCivicCostFactor` は整数（既定 0）。
- 対象のプレイヤーに、そのプレイヤーが採用できて今は採用していない社会制度へ変えさせる任務。本体の任務は、スパイの文明が持つ社会制度にしか変えさせられない。このタグは、対象が採用できる**どの**社会制度でも選べる。
- 任務に `bIsTwoPhases` 1 が要る。第 1 段階で、スパイが社会制度を選ぶ。
- 社会制度の分野が複数の枠を持つとき（`CivicOptionExtraSlots`）は、最初の枠の社会制度が入れ替わる。
- `iSwitchCivicCostFactor` は費用の係数で、社会制度を変える本体の任務と同じ使い方（本体は 60000）。費用は `iDifficultyMod` でも変わる。

```xml
<iSwitchCivicCostFactor>90000</iSwitchCivicCostFactor>
...
<bSwitchAnyCivic>1</bSwitchAnyCivic>
```

### Mod が足した任務

`ESPIONAGEMISSION_SUBVERT_CIVIC`: 係数 90000（本体の任務は 60000）、`iDifficultyMod` 50。

## EspionageMissionInfo/bSwitchAnyReligion、bSwitchNoReligion、iSwitchReligionCostFactor

- 値: `bSwitchAnyReligion` と `bSwitchNoReligion` は真偽（既定は偽）、`iSwitchReligionCostFactor` は整数（既定 0）。
- `bSwitchAnyReligion`: 対象の都市のどれかにある宗教のうち、今の国教でないものへ、国教を変えさせる。
- `bSwitchNoReligion`: 選択肢に「国教なし」も入る。
- 宗教を選ぶので、任務に `bIsTwoPhases` 1 が要る。
- `iSwitchReligionCostFactor` は費用の係数（本体は 60000）。`iSwitchCivicCostFactor` と同じ使い方。
- 国教が廃止されたとき、対象には「敵のスパイが聖職者を掌握し、国教を廃止させた」と知らされる。

```xml
<iSwitchReligionCostFactor>90000</iSwitchReligionCostFactor>
...
<bSwitchAnyReligion>1</bSwitchAnyReligion>
<bSwitchNoReligion>1</bSwitchNoReligion>
```

### Mod が足した任務

`ESPIONAGEMISSION_SUBVERT_RELIGION`: 係数 90000（本体の任務は 60000）、`iDifficultyMod` 50。

## EspionageMissionInfo/bSeeWonderProduction、bSeeWarPlans、bSeeHiddenAttitude

- 値: 真偽。既定は偽。
- パッシブの任務（`bIsPassive` 1）に書く。相手への諜報ポイントが費用以上ある間、その相手の情報が見える。スパイは要らず、ポイントは減らない。元のゲームの `bSeeDemographics`・`bSeeResearch` と同じ働き方。

| タグ | 見えるもの |
|---|---|
| `bSeeWonderProduction` | 相手の都市が建造中の世界遺産 |
| `bSeeWarPlans` | 相手の戦争計画（AI のみ） |
| `bSeeHiddenAttitude` | 元のゲームが隠している、その相手の態度の内訳（ほかの AI への態度も） |

- 表示の中身と出る場所は、志向の `Reveal`（`trait-diplomacy.md`）と同じ。`Reveal` はすべての文明について常に見え、任務はポイントが足りる相手だけが見える。どちらかを満たせば見える。
- 新しい世界遺産と戦争計画を知らせるメッセージも、そのときポイントが足りている相手の分だけ出る。
- 費用は `iCost`。ほかのパッシブの任務と同じく、相手がこちらに持つ諜報ポイントが多いほど高くなる。
- 1 つの任務に複数のタグを書ける。
- `PrereqOrTraits` を省くと、すべての文明が使える。
- 表示だけの効果なので、AI には得がない。
- この Mod の任務には、このタグを使ったものはない。

```xml
<EspionageMissionInfo>
	<Type>ESPIONAGEMISSION_SEE_WAR_PLANS</Type>
	...
	<iCost>150</iCost>
	<bIsPassive>1</bIsPassive>
	<bIsTwoPhases>0</bIsTwoPhases>
	<bTargetsCity>0</bTargetsCity>
	<bSelectPlot>0</bSelectPlot>
	<TechPrereq>NONE</TechPrereq>
	...
	<PrereqOrTraits>
		<TraitType>TRAIT_SPY_NETWORK</TraitType>
	</PrereqOrTraits>
	<bSeeWarPlans>1</bSeeWarPlans>
</EspionageMissionInfo>
```

### Python

- `CyPlayer.canSeeWonderProduction(ePlayer)`・`canSeeWarPlans(ePlayer)`・`canSeeHiddenAttitude(ePlayer)`: 志向の `Reveal` か任務で、そのプレイヤーの情報が見えれば真。

## EspionageMissionInfo/SmuggleBonuses

- 値: `<BonusType>` のリスト（v3）。省略できる（既定は空のリスト = 密輸しない任務）。
- 相手の領土にある、リストの資源のタイルの上で、スパイが行う任務。成功すると、その資源が 1 つ、任務を行ったプレイヤーの**首都**に加わる。
- 相手のタイル・施設・資源は変わらない。タイルに施設がなくてもよく、都市のタイルでもよい。
- その資源を自分で持っているプレイヤーは、任務を行えない。自分の領土にある資源（施設がなくても）、建物・企業・志向が与える資源、前に密輸した資源を、持っているものに数える。取引で受け取っている資源は数えない。
- 首都のないプレイヤーは密輸できない。
- 密輸した資源は、首都を移しても、首都を奪われても、新しい首都に移る。ほかの文明との取引にも出せる。
- 資源の `TechCityTrade` は見ない。技術を条件にするには、任務の `TechPrereq` に書く。
- 費用は `iCost`。研究で払うほかの任務と同じく、ゲームの速度で変わる。
- 任務には `bSelectPlot` 1、`bTargetsCity` 0、`bIsTwoPhases` 0 と書く（施設を破壊する本体の任務と同じ）。
- 志向の説明文の「使える諜報任務: …」の行では、任務の名前のあとに資源の名前が並ぶ。
- 対象には、資源が密輸されたことが知らされる。

```xml
<EspionageMissionInfo>
	<Type>ESPIONAGEMISSION_SMUGGLE_SILK</Type>
	...
	<iCost>75</iCost>
	<bIsTwoPhases>0</bIsTwoPhases>
	<bTargetsCity>0</bTargetsCity>
	<bSelectPlot>1</bSelectPlot>
	<TechPrereq>TECH_CALENDAR</TechPrereq>
	...
	<iDifficultyMod>-50</iDifficultyMod>
	...
	<PrereqOrTraits>
		<TraitType>TRAIT_SILK_MONKS</TraitType>
	</PrereqOrTraits>
	<SmuggleBonuses>
		<BonusType>BONUS_SILK</BonusType>
		<BonusType>BONUS_DYE</BonusType>
	</SmuggleBonuses>
</EspionageMissionInfo>
```

### Python

- `CyPlayer.getSmuggledBonus(eBonus)`: そのプレイヤーが密輸した、その資源の数。

## EspionageMissionInfo/BuyCity

都市を買収する任務の条件と値段（v3）。都市を買収する任務は、元のゲームの `iBuyCityCostFactor` を 0 より大きくすると働く（元のゲームの XML にはその任務がない）。`BuyCity` は、それに条件を足す。

| タグ | 値 | 意味 |
|---|---|---|
| `bArmy` | boolean | 戦争中の相手の都市で、隣に自分の陸上ユニットがいるときだけできる。 |
| `bNoCapital` | boolean | 首都は買収できない。 |
| `iCostPerPopulation` | int | 人口が 1 増えるごとに、費用に足す %。 |
| `iCostPerDefender` | int | 都市を守るユニット 1 体ごとに、費用に足す %。 |

- 費用の元は `iBuyCityCostFactor` ÷ 100（標準の速度のとき。ゲームの速度で変わる）。そこに、上の 2 つと、距離・文化・都市で待ったスパイなど、元のゲームの補正が掛かる。
- 成功すると、都市が自分のものになる。人口と建物は減らず、反乱の期間もない。
- `bArmy` があると、隣にいた一番強いユニットが入城し（移動力はなくなる）、都市にいた敵は近くのタイルへ出される。ないと、平和な相手の都市も買収できる。
- `bArmy` で数えるのは、戦えて、都市を占領できる陸のユニット。輸送中のものと、国籍を隠したものは数えない。
- 講和の交渉では、都市を占領したのと同じ戦勝点が付く。
- 「都市 1 つの挑戦」のプレイヤーは使えない。
- どの文明でも使えないように、`PrereqOrTraits` を書く。
- 志向の説明文に、任務ごとの条件と値段の行が出る。

```xml
<EspionageMissionInfo>
	<Type>ESPIONAGEMISSION_EXAMPLE_BUY_CITY</Type>
	...
	<iCost>0</iCost>
	<bIsTwoPhases>0</bIsTwoPhases>
	<bTargetsCity>1</bTargetsCity>
	<bSelectPlot>0</bSelectPlot>
	...
	<iBuyCityCostFactor>30000</iBuyCityCostFactor>
	...
	<PrereqOrTraits>
		<TraitType>TRAIT_EXAMPLE_BRIBERY</TraitType>
	</PrereqOrTraits>
	<BuyCity>
		<bNoCapital>1</bNoCapital>
		<bArmy>1</bArmy>
		<iCostPerPopulation>10</iCostPerPopulation>
		<iCostPerDefender>25</iCostPerDefender>
	</BuyCity>
</EspionageMissionInfo>
```

## AI

AI は、スパイの狙いを評価するときに、この Mod の任務も使う。

- 対象を不幸にする任務は、`PrereqOrTraits` を持つ任務（特殊能力）のときだけ評価する。評価は、対象の余っている幸福を超えて任務が生む怒った市民 1 人・1 ターンごとに 16。
- 偉人の殺害と誘拐は、偉人ポイント 1 点につき 250 で評価する。誘拐は同じ値をもう一度足し、さらに偉人の閾値の値を足す。AI は、任務の費用が貯まるまで都市にとどまって諜報ポイントを貯めることがある。
- 社会制度を変えるのは、対象にとって悪くなる社会制度のときだけ。値は、対象の人口 1 人につき 2 に、損失の 2 倍を足したもの。
- 宗教を変えるときは、宗教の価値の損失に、人口 1 人につき 3 と損失を足して評価する。AI は自分の国教を廃止させることはしない。
- 資源の密輸は、その資源をもう 1 つ得る価値の 2 倍で評価する。AI のスパイは、費用を払える対象のタイルへ 10 ターン以内で着けるなら向かい、着いた次のターンに任務を行う。態度が「親しみを感じている」相手からは密輸しない。
- 都市の買収ができる AI は、戦争の前と戦争中に諜報ポイントを溜め、自分の軍隊が近くにいる敵の都市にスパイを送り、費用が足りしだい買収する。戦争中は、都市を 2 つ買える分が溜まるまで、その相手への任務には使わない。
- 任務の無政府状態のカウンターは AI は使わない。
