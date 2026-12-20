# 志向のタグ: Actions（Python なしで書く、出来事の効果）

`Actions` を使うと、ゲーム中に何かが起きたときに志向の効果を起こせます。都市を建設したらユニットを得る、遺産を完成させたら資金を得る、宣戦されたら数ターンだけ別の志向を得る、といったものです。書くのは XML だけで、志向の説明文は自動で出ます。スキーマは `CIV4CivilizationsSchema.xml`、志向は `CIV4TraitInfos.xml` にあります。v3 で加わった機能で、今のところ使えるのは志向だけです。

Action で足りないときは Python のフック（[trait-hooks.md](trait-hooks.md)）を使うか、効果だけを Python で書きます（下の `Python`）。ゲーム中ずっと効く数値（産出・戦闘力・維持費など）は Action ではなく、志向のほかの章のタグです。

## TraitInfo/Actions

```xml
<Actions>
	<Action>
		<When>OnBuildingBuilt</When>
		<If>
			<BuildingClasses>
				<BuildingClassType>BUILDINGCLASS_GRANARY</BuildingClassType>
				<BuildingClassType>BUILDINGCLASS_AQUEDUCT</BuildingClassType>
			</BuildingClasses>
		</If>
		<Do>
			<iPopulation>1</iPopulation>
		</Do>
	</Action>
</Actions>
```

説明文には「穀物庫・水道橋を建てたとき: 人口+1」と出ます。

- 値: `<Action>` の一覧。いくつでも書けます。1 つの Action は `When`（出来事。1 つ）、`If`（条件。省略できます）、`Do`（効果）からなります。
- `If` に書いた条件は**すべて**成り立つ必要があります。一覧（`BuildingClasses` など）は、その中のどれか 1 つが出来事のものなら成り立ちます。
- `Do` に書いた効果は**すべて**起きます。`If` と `Do` の中のタグの順番は自由です。
- 「A または B のとき」は Action を 2 つ書きます。
- 同じ出来事の Action は XML の順に動き、そのあとに同じ出来事の Python フックが動きます。
- AI も同じ効果を得ますが、それを狙って行動することはありません。
- 動いている最中の Action は、もう一度始まりません。たとえば、`OnCultureExpansion` で文化を得る Action が終わらなくなることはありません。

## When: 出来事

`When` は、志向の Python フックの名前から `Py` を取ったものです。`OnCityFounded` は `PyOnCityFounded` の出来事です。それぞれがいつ起きるかは[フックの一覧](trait-hooks.md#フックの一覧)にあります。50 個すべてを使えます。

| 分野 | 出来事 |
|---|---|
| 時間とプレイヤー | `OnGameStart`、`OnBeginTurn`、`OnEndTurn`、`OnGained`、`OnLost` |
| 都市と建物 | `OnCityFounded`、`OnCityAcquired`、`OnCityLost`、`OnCityRazed`、`OnOtherCityFounded`、`OnCityGrowth`、`OnCultureExpansion`、`OnCityHurry`、`OnBuildingBuilt`、`OnProjectBuilt`、`OnOtherWonderBuilt`、`OnImprovementChanged` |
| ユニットと戦闘 | `OnUnitBuilt`、`OnUnitPromoted`、`OnGreatPersonBorn`、`OnCombatWon`、`OnCombatLost`、`OnUnitKilled`、`OnUnitLost`、`OnPillage`、`OnPillaged`、`OnGoodyReceived`、`OnCircumnavigated` |
| 宗教と企業 | `OnReligionFounded`、`OnLastReligionClaimed`、`OnOtherReligionFounded`、`OnReligionSpread`、`OnStateReligionChanged`、`OnCorporationFounded`、`OnCorporationSpread` |
| 技術・時代・社会制度 | `OnTechAcquired`、`OnEraChanged`、`OnCivicChanged`、`OnAnarchyStart`、`OnAnarchyEnd`、`OnGoldenAgeStart`、`OnGoldenAgeEnd` |
| 外交と戦争 | `OnFirstContact`、`OnWarDeclared`、`OnPeaceMade`、`OnVassalGained`、`OnVassalLost`、`OnBecameVassal`、`OnFreedFromMaster`、`OnPlayerEliminated` |

`OnCombatWin` と `OnCombatLoss`（昇進のフックの名前）は、`OnCombatWon` と `OnCombatLost` と同じ意味です。

## If: 条件

### 出来事の中身

その中身を持つ出来事でだけ使えます。ほかの出来事に書くとエラーの表示が出て、その Action は動きません。

| タグ | 意味 | 使える出来事 |
|---|---|---|
| `BuildingClasses` | 建物がこの種類のどれか（固有の建物は、その種類として数えます）。 | `OnBuildingBuilt`、`OnOtherWonderBuilt` |
| `UnitClasses` | ユニットがこの種類のどれか。戦闘の出来事では自分のユニット、`OnUnitKilled` では倒したユニットです。 | `OnUnitBuilt`、`OnUnitPromoted`、`OnUnitKilled`、`OnUnitLost`、`OnCombatWon`、`OnCombatLost`、`OnPillage`、`OnGreatPersonBorn` |
| `Techs` | 技術。 | `OnTechAcquired` |
| `Religions` | 宗教。 | `OnReligionFounded`、`OnLastReligionClaimed`、`OnOtherReligionFounded`、`OnReligionSpread`、`OnStateReligionChanged`（新しい国教） |
| `Corporations` | 企業。 | `OnCorporationFounded`、`OnCorporationSpread` |
| `Projects` | プロジェクト。 | `OnProjectBuilt` |
| `Civics` | 採用した社会制度。 | `OnCivicChanged` |
| `Improvements` | 施設。 | `OnImprovementChanged`（新しい施設）、`OnPillage`、`OnPillaged` |
| `Promotions` | 昇進。 | `OnUnitPromoted` |
| `bConquest` | 征服による。 | `OnCityAcquired`、`OnCityLost` |
| `bTrade` | 取引による。 | `OnCityAcquired`、`OnCityLost` |
| `bFirst` | 世界で最初。 | `OnTechAcquired`、`OnCircumnavigated` |
| `bAggressor` | 自分の側が宣戦した。 | `OnWarDeclared` |
| `bAttacker` | 自分のユニットが攻撃した側。 | `OnCombatWon`、`OnCombatLost` |
| `bCapitulated` | 降伏による（平和な合意ではない）。 | `OnVassalGained`、`OnBecameVassal` |
| `bBarbarian` | 相手が蛮族。 | 相手のプレイヤーがいる出来事すべて |

はい・いいえの 7 つのタグには 3 つの状態があります。`1` = そうでなければならない、`0` = そうであっては**ならない**、タグなし = どちらでもよい、です。たとえば `<bBarbarian>0</bBarbarian>` は「相手が蛮族以外」です。

### プレイヤー

[ConditionalFreeTraits](trait-hooks.md#traitinfoconditionalfreetraits) の条件は、すべて `If` の中に直接書けます: `bAtWar`、`bAtPeace`、`bDefensiveWar`、`StateReligion`、`bNoStateReligion`、`EraMin`、`EraMax`、`PrereqCivic`、`bFavoriteCivic`、`iMinUnitsKilled`、`iMinCitiesConquered`、`PrereqTech`、`bGoldenAge`、`bNoGoldenAge`、`bAnarchy`、`bNoAnarchy`、`iMinCities`、`iMaxCities`、`PrereqBonus`、`PrereqBuildingClass`、`bVassal`、`bHasVassal`、`iMinScoreRank`、`PyCondition`、`PyConditionText`。`PyCondition` では `pPlayer` と `eTrait`（この Action を持つ志向）の名前を使えます。

### 都市

`CityCondition`: 出来事の都市が、書いた条件をすべて満たす必要があります。都市のない出来事では首都を見ます。条件は [CityEffects](trait-cities.md#traitinfocityeffects) と同じです（`bCapital`、`bCoastal`、`bConquered`、`iMinPopulation` など）。

### 回数

| タグ | 意味 |
|---|---|
| `iChance` | この % の確率で起きます。 |
| `iEveryTurns` | ターンの番号が N で割り切れるターンだけ（`OnBeginTurn` と `OnEndTurn` 用）。 |
| `iEveryTimes` | N 回に 1 回。ほかの条件が成り立った N 回目、2N 回目、3N 回目…だけ起きます。 |
| `iMaxTimes` | 1 ゲームに N 回まで。 |
| `bOncePerTurn` | 1 ターンに 1 回まで。 |

回数はプレイヤーごとにセーブされます。志向を失ってもう一度得ても、回数は続きから数えます。

## Do: 効果

### だれが得るか

| `Target` | 得るもの |
|---|---|
| （タグなし） | 本人。都市の効果は出来事の都市に起きます。出来事に都市がないか、その都市がほかの文明のものなら首都に起きます。 |
| `CAPITAL` | 本人。都市の効果は首都に起きます。 |
| `ALL_CITIES` | 本人。都市の効果はすべての都市に起きます。`Do` の中に `<CityCondition>` を書くと、条件を満たす都市だけです。 |
| `OPPONENT` | 出来事の相手（都市を失った文明、戦争の相手など）。都市の効果は、出来事の都市が相手のものならその都市、そうでなければ相手の首都に起きます。相手がチームなら、そのチームの代表のプレイヤーです。蛮族と滅んだ文明には何も起きません。 |

### プレイヤーの効果

| タグ | 効果 |
|---|---|
| `iGold` | 資金。 |
| `iResearch` | 今研究している技術のビーカー。 |
| `iGoldenAgePercent` | 通常の長さのこの % の黄金時代（100 = 通常）。黄金時代のあいだなら、その分だけ延びます。 |
| `iGreatGeneralPoints` | 大将軍の経験ポイント。 |
| `FreeTraits` | この志向を得ます（`TraitType` の一覧）。永続です。`iTraitTurns` を付けると期間つきになります。 |
| `iTraitTurns` | `FreeTraits` の志向を持つターン数。すでに期間つきで持っている志向は、長い方になります。 |

### 都市の効果

| タグ | 効果 |
|---|---|
| `iPopulation` | 人口。減っても 1 は残ります。 |
| `iProduction` | 生産中のもののハンマー。 |
| `iFood` | 蓄えた食料。 |
| `iCulture` | 文化。 |
| `iGreatPeoplePoints` | 偉人ポイント。`GreatPersonClassType`（`UNITCLASS_PROPHET` など）を付けると、その偉人の確率が上がります。 |
| `iHappyTurns` | このターン数だけ幸福が増えます（量は、本体のイベントと同じ `GlobalDefines.xml` の `TEMP_HAPPY`）。 |
| `iAngerTurns` | このターン数だけ、緊急生産のあとと同じ不満が出ます。 |
| `BuildingClasses` | この建物が無料で建ちます。その文明に固有の建物があれば、それになります。そこに建てられない建物（海沿いでない都市の灯台など）は飛ばします。 |

### ユニット

| タグ | 効果 |
|---|---|
| `UnitClasses` | この種類のユニットを 1 体ずつ得ます。その文明に固有のユニットがあれば、それになります。船は海沿いの都市にだけ出ます。 |
| `iNumUnits` | `UnitClasses` のそれぞれの数。 |
| `iMissionaries` | 出来事の宗教の宣教師の数。出来事に宗教がなければ国教の宣教師です。 |
| `iExecutives` | 出来事の企業の重役の数（`OnCorporationFounded` と `OnCorporationSpread` だけ）。 |

都市のないプレイヤーは、開始地点のタイルでユニットを得ます。

### そのほか

| タグ | 効果 |
|---|---|
| `SpeedScale` | 数値をゲーム速度で変えます。値は、`CIV4GameSpeedInfo.xml` の % の名前から `i` と `Percent` を取ったものです: `Train`、`Construct`、`Create`、`Research`、`Growth`、`Build`、`Improvement`、`GreatPeople`、`Anarchy`、`GoldenAge`、`Hurry`、`UnitTrade`、`UnitGreatWork`。`iPopulation`、ユニットの数、`iGoldenAgePercent`（黄金時代の長さはもともとゲーム速度で変わります）は変わりません。省略すると、書いた数のままです。 |
| `Python` | Python の式。その出来事のフックと同じ名前を使えます。効果だけに Python が要るときに使います。条件は `If` に書いたままにできます。 |
| `PythonText` | `Python` が何をするかのテキストキー。説明文とメッセージに出ます。 |
| `Message` | メッセージのテキストキー。`%s1` は志向、`%s2` は効果、`%s3` は都市です。`NONE` ならメッセージを出しません。タグがなければ標準のメッセージが出ます。ただし、毎ターン動く `OnBeginTurn`・`OnEndTurn` の Action では、標準のメッセージは出ません。 |

- どの数値も負にできます（ユニットの数と `iGoldenAgePercent` は正だけ）。減る量は、今ある量までです。
- `<Action>` の中（`Do` の隣）に `<bHidden>1</bHidden>` を書くと、志向の説明文に出ません。

## 例

首都を建設したら斥候 2 体:

```xml
<Action>
	<When>OnCityFounded</When>
	<If>
		<CityCondition>
			<bCapital>1</bCapital>
		</CityCondition>
	</If>
	<Do>
		<UnitClasses>
			<UnitClassType>UNITCLASS_SCOUT</UnitClassType>
		</UnitClasses>
		<iNumUnits>2</iNumUnits>
	</Do>
</Action>
```

蛮族以外の都市を征服したら半分の長さの黄金時代。1 ゲームに 3 回まで:

```xml
<Action>
	<When>OnCityAcquired</When>
	<If>
		<bConquest>1</bConquest>
		<bBarbarian>0</bBarbarian>
		<iMaxTimes>3</iMaxTimes>
	</If>
	<Do>
		<iGoldenAgePercent>50</iGoldenAgePercent>
	</Do>
</Action>
```

宣戦されたら 5 ターン（通常の速度で）だけ別の志向を得る:

```xml
<Action>
	<When>OnWarDeclared</When>
	<If>
		<bAggressor>0</bAggressor>
	</If>
	<Do>
		<SpeedScale>GoldenAge</SpeedScale>
		<FreeTraits>
			<TraitType>TRAIT_PROTECTIVE</TraitType>
		</FreeTraits>
		<iTraitTurns>5</iTraitTurns>
	</Do>
</Action>
```

条件は XML、効果だけ Python:

```xml
<Action>
	<When>OnCityAcquired</When>
	<If>
		<bConquest>1</bConquest>
	</If>
	<Do>
		<Python>createConscripts(pPlayer, pCity, 1 + countCityReligions(pCity))</Python>
		<PythonText>TXT_KEY_MY_CONSCRIPTS</PythonText>
	</Do>
</Action>
```

## Action を間違えたとき

- ゲームが XML を読むときに、メッセージボックスと `xml.log` に間違いが出ます。たとえば `Actions of TRAIT_X, OnCityFounded: If/UnitClasses does not fit this event`（この出来事には使えない条件）です。その Action だけが動かず、ほかは動きます。
- ソースのリポジトリの `tools\check_hooks.py` は、ゲームを起動せずに同じ間違いを見つけます。存在しない `When` には、いちばん近い名前も出します。
- `Python` と `PyCondition` の間違いは、フックの間違いと同じように出ます（[式を間違えたとき](trait-hooks.md#式を間違えたとき)）。場所は `TRAIT_X, Actions/OnCityFounded` のように出ます。

## Python から

`CvTraitInfo.getNumActions()`、`getActionWhen(i)`（間違いのある Action では空）、`getActionPython(i)`、`getActionPyCondition(i)`。

## DLL に足すには

すべて `CvActions.cpp` にあり、何を足すかは先頭のコメントにあります。出来事の中身の条件は `g_aActionLists` か `g_aActionFlags` に 1 行足します。数値の効果は `ACTION_EFFECT_LIST` に 1 行と、`doPlayerEffects` か `doCityEffects` に `case` を足します。そのあと、スキーマに要素を、`CIV4GameText_TraitWorkshop_Actions.xml` に文章を足します。`check_hooks.py` が表を読むので、1 行に 1 項目で書いてください。
