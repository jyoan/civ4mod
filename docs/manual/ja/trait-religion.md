# 志向のタグ（宗教）

この Mod が `CIV4TraitInfos.xml` の `TraitInfo` に足したタグ（Schema は `CIV4CivilizationsSchema.xml`）のうち、都市の宗教・宣教師・宗教の伝播・他国の文化による不満に関するもの。すべて省略できる。タグは Schema の順序で書く。`Religion` ノードは「Religions and corporations」の見出しの下に置く。

志向は指導者のものでも文明のものでもよく、プレイヤーが持つ志向の値は合計される。

## TraitInfo/Religion

**都市にある宗教 1 つにつき**ボーナスを与えるノード。どの宗教でも、その都市にあれば数える。そのつど数えるので、宗教が都市に広まる・消えるとすぐに変わる。

| タグ | 値 | 意味 |
|---|---|---|
| `iHappiness` | 整数 | 宗教 1 つにつき、都市の幸福（マイナスなら不満）。 |
| `iHealth` | 整数 | 宗教 1 つにつき、都市の健康。 |
| `Commerces` | `<iCommerce>` のリスト | 宗教 1 つにつき、都市の商業。金・研究・文化・諜報の順。 |
| `CommercePercents` | `<iCommerce>` のリスト | 宗教 1 つにつき、都市の商業の補正（%）。同じ順。 |
| `Yields` | `<iYield>` のリスト | 宗教 1 つにつき、都市の産出。食料・生産・商業の順。 |
| `YieldPercents` | `<iYield>` のリスト（v3） | 宗教 1 つにつき、都市の産出の補正（%）。同じ順。 |
| `iExperience` | 整数 | 宗教 1 つにつき、その都市で作ったユニットの経験値（徴兵は本体どおり半分）。 |
| `iGreatPeopleRate` | 整数（%） | 宗教 1 つにつき、都市の偉人率の補正。 |
| `bNoStateReligion` | 真偽（v3） | プレイヤーは国教を持てない。宗教の数とは関係なく効く。 |
| `NaturalSpread` | ノード（v4） | すでに宗教がある都市にも、宗教が自然に広まる。下の [NaturalSpread](#traitinforeligionnaturalspreadv4) を参照。 |

- リストは項目の数より短くてよい。残りは 0。
- `Commerces` と `Yields` は、本体の宗教が与える商業（聖都の聖堂など）に足される。都市画面の内訳では宗教の分に入る。
- 幸福・健康・補正は、都市の内訳に「都市の宗教の数により」の行で出る。
- 都市画面の宗教のアイコンの説明に、その宗教の分の値が出る（たとえば「+5% 研究」）。
- 志向の説明文に、それぞれの行が出る（たとえば「都市の宗教 1 つにつき +1 文化」）。
- `bNoStateReligion` があると、どの社会制度を採用しても国教がない状態になる。改宗できず、外交やスパイでも改宗させられない。志向を失うと、前の国教に戻る。AI は、国教に関する社会制度の効果を数えずに社会制度を選ぶ。

```xml
<Religion>
	<iHappiness>1</iHappiness>
	<iHealth>1</iHealth>
	<Commerces>
		<iCommerce>0</iCommerce>
		<iCommerce>0</iCommerce>
		<iCommerce>1</iCommerce>
	</Commerces>
	<CommercePercents>
		<iCommerce>0</iCommerce>
		<iCommerce>5</iCommerce>
	</CommercePercents>
	<iExperience>1</iExperience>
	<iGreatPeopleRate>5</iGreatPeopleRate>
</Religion>
```

### Python

- `CvTraitInfo`: `getHappinessPerReligion()`、`getHealthPerReligion()`、`getCommercePerReligion(eCommerce)`、`getCommercePercentPerReligion(eCommerce)`、`getYieldPerReligion(eYield)`、`getExperiencePerReligion()`、`getGreatPeopleRatePerReligion()`、`isNoStateReligion()`。
- `CyPlayer`: `getHappinessPerReligion()`、`getHealthPerReligion()`、`getCommercePerReligion(eCommerce)`、`getYieldPerReligion(eYield)`。プレイヤーの志向の合計を返す。`isNoStateReligion()`、`getLastStateReligion()`（社会制度や志向のせいで効いていない間も含めた国教。なければ -1）。

### TraitInfo/Religion/NaturalSpread（v4）

本体では、宗教が自然に（宣教師なしで）広まるのは、宗教が 1 つもない都市だけです。このノードがあると、すでに宗教がある都市にも広まります。

| タグ | 値 | 意味 |
|---|---|---|
| `bIntoOwnCities` | 真偽 | 自分の都市に、どの宗教も広まる。 |
| `bStateReligion` | 真偽 | 自分の国教が、すべての文明の都市に広まる。 |
| `iMaxReligions` | 整数 | 宗教がこの数以上ある都市には広まらない。省略か -1 なら上限なし。 |
| `iChancePercent` | 整数（%） | 本体の確率に足す %。-50 で半分、100 で 2 倍。 |

- `bIntoOwnCities` と `bStateReligion` のどちらかが要る。両方書いてもよい。
- ほかの条件は本体のまま: 聖都のように宗教の影響力を持つ都市と交易網でつながっていて、近いほど広まりやすい。国教以外の広まりを止める社会制度（神権政治）も効く。戦争で交易網が切れると止まる。1 つの都市に 1 ターンに 1 つまで。

```xml
<Religion>
	<NaturalSpread>
		<bStateReligion>1</bStateReligion>
		<iMaxReligions>3</iMaxReligions>
		<iChancePercent>-50</iChancePercent>
	</NaturalSpread>
</Religion>
```

Python: `CvTraitInfo.isNaturalSpreadIntoOwnCities()`、`isNaturalSpreadStateReligion()`、`getNaturalSpreadMaxReligions()`、`getNaturalSpreadChancePercent()`。

## TraitInfo/SpecialBuildingNotRequireds

- 値: `<SpecialBuildingNotRequired>` のリスト。それぞれ `<SpecialBuildingType>` と `<bNotRequired>` を持つ。省略できる。
- 同じタグ・同じ書式が `CivicInfo` にもある（組織宗教など）。
- その特別な建物を前提にするユニット（たとえば宣教師は僧院が要る）を、その建物なしで作れる。都市にその宗教があるという条件は変わらない。
- 志向の説明文に「僧院がなくても宣教師を作れる」と出る。
- Python: `CvTraitInfo.isSpecialBuildingNotRequired(eSpecialBuilding)`。

```xml
<SpecialBuildingNotRequireds>
	<SpecialBuildingNotRequired>
		<SpecialBuildingType>SPECIALBUILDING_MONASTERY</SpecialBuildingType>
		<bNotRequired>1</bNotRequired>
	</SpecialBuildingNotRequired>
</SpecialBuildingNotRequireds>
```

## TraitInfo/bOtherReligionsToCapital

- 値: 真偽。既定は偽。
- ほかの文明が宗教を創始すると、その宗教が自分の首都に広まる。
- 志向を得る前に創始された宗教にはさかのぼらない。ゲーム開始前とワールドビルダーでは起きない。首都がなければ何もしない。
- 志向の説明文に行が出る。
- Python: `CvTraitInfo.isOtherReligionsToCapital()`。

## TraitInfo/PyOnOtherReligionFounded

- 値: Python の式（文字列）。省略できる。
- ほかの文明（生きているプレイヤー）が宗教を創始した後に呼ぶフック。`bOtherReligionsToCapital` で首都に広めた後に呼ばれる。その志向を持つプレイヤーについて呼ぶ。
- 式の中で使える名前: `pPlayer`（志向を持つプレイヤー）、`eTrait`、`pCity`（新しい宗教の聖都）、`eReligion`、`iFounder`（創始したプレイヤーの番号）。
- ほかのフックと同じく、ゲーム開始前とワールドビルダーでは呼ばない。
- フックの説明文は自動では出ないので、志向の `Help` に手で書く。
- 例: 首都に宣教師を 1 人出す。

```xml
<PyOnOtherReligionFounded>createMissionaries(pPlayer, eReligion, 1, pPlayer.getCapitalCity())</PyOnOtherReligionFounded>
```

## TraitInfo/bNoForeignCultureAnger

- 値: 真偽。既定は偽。
- そのプレイヤーの都市に、ほかの文明の文化による不満が出ない。本体では、生きているほかのチームの文化を数え、戦争中のチームの文化は多く数える。
- 志向の説明文に行が出る。
- Python: `CvTraitInfo.isNoForeignCultureAnger()`。
