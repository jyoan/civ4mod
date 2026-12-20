# コピーして使える見本

`Actions` だけで作った見本が 10 個あります。Python も C++ も使いません。そのまま貼れば動くので、まず動かして、数や名前を変えてみてください。

はじめての人は、先に [first-trait.md](first-trait.md) で志向を 1 つ作ってください。Mod の複製・名前の付け方・キャッシュの消し方は、そこに書いてあります。`When`・`If`・`Do` に書けるもののすべては [actions.md](actions.md) にあります。

## やりたいことから選ぶ

| やりたいこと | 元にする見本 |
|---|---|
| 建物を建てたら、国じゅうに良いことが起きる | [1. 祭り志向](#1-祭り志向) |
| 攻め込まれたら、しばらく強くなる。何ターンかだけ志向を持つ | [2. 復讐志向](#2-復讐志向) |
| 征服するたびにごほうび。ただし回数に上限を付ける | [3. 征服王志向](#3-征服王志向) |
| 勝つと回復する、続けて動ける | [4. 止まらない狂戦士](#4-止まらない狂戦士) |
| 倒されても、ときどき復活する。確率で起きる | [5. よみがえる不死隊](#5-よみがえる不死隊) |
| 略奪や勝利で、資金や捕虜を得る | [6. 略奪者](#6-略奪者) |
| 森や砂漠など、地形で変わる | [7. 森の民](#7-森の民) |
| 何ターンかごとにユニットが出る建物。時代で中身が変わる | [8. 英雄の集まる都市](#8-英雄の集まる都市) |
| 社会制度を採用したとき・やめたときに何かが起きる | [9. 解放の喜びと反動](#9-解放の喜びと反動) |
| 宗教が広まった都市に良いことが起きる | [10. 信仰の広まり](#10-信仰の広まり) |

## 貼り方

見本は 2 種類あります。「貼る場所」に、どちらかが書いてあります。

- **新しく足すもの**（見本 1〜3・6・7）: 志向や昇進を、まるごと 1 つ足します。ファイルのいちばん下の `</TraitInfos>` か `</PromotionInfos>` の**すぐ上**に貼ります。名前も要るので、自分のテキストのファイルに [見本の名前](#見本の名前) を足します。数が増えるので、キャッシュを消します。
- **今あるものに足すもの**（見本 4・5・8〜10）: 今あるユニットなどに、`<Actions>` を足します。ファイルの中で名前（`UNIT_VIKING_BESERKER` など）を検索し、そこから下へ進んで、最初に出てくる終わりのタグ（`</UnitInfo>` など）の**すぐ上**に貼ります。名前は元のままです。

志向（見本 1〜3）は、貼ったあとで指導者に持たせます（[first-trait.md](first-trait.md) の手順 4）。

「ゲームに出る説明」は、ゲームが `Actions` から自動で作る文です。自分で書く必要はありません。（資金）や（幸福）のような所は、ゲームではアイコンになります。

## 1. 祭り志向

劇場かコロシアムを建てるたびに、**すべての都市**が 10 ターンのあいだ幸福になります。黄金時代が始まると、すべての都市に食料が入ります。

貼る場所: `Civilizations\CIV4TraitInfos.xml` の `</TraitInfos>` のすぐ上

```xml
<TraitInfo>
	<Type>TRAIT_FESTIVAL</Type>
	<Description>TXT_KEY_TRAIT_FESTIVAL</Description>
	<ShortDescription>TXT_KEY_TRAIT_FESTIVAL_SHORT</ShortDescription>
	<Actions>
		<Action>
			<When>OnBuildingBuilt</When>
			<If>
				<BuildingClasses>
					<BuildingClassType>BUILDINGCLASS_THEATRE</BuildingClassType>
					<BuildingClassType>BUILDINGCLASS_COLOSSEUM</BuildingClassType>
				</BuildingClasses>
			</If>
			<Do>
				<Target>ALL_CITIES</Target>
				<iHappyTurns>10</iHappyTurns>
			</Do>
		</Action>
		<Action>
			<When>OnGoldenAgeStart</When>
			<Do>
				<Target>ALL_CITIES</Target>
				<SpeedScale>Growth</SpeedScale>
				<iFood>15</iFood>
			</Do>
		</Action>
	</Actions>
</TraitInfo>
```

ゲームに出る説明:

- 劇場・コロシアムを建てたとき: 10ターン+1（幸福）（全都市で）
- 黄金時代が始まったとき: +15（食料）（全都市で）

覚えること:

- `BuildingClasses` のような一覧は、その中の**どれか 1 つ**に当てはまれば動きます。
- `Target` がなければ、効果は出来事の都市だけに起きます。`ALL_CITIES` で全都市、`CAPITAL` で首都になります。
- `SpeedScale` を書くと、数がゲーム速度に合わせて変わります。`Growth` は都市の成長と同じ割合なので、マラソンでも速い速度でも、同じくらいのありがたみになります。

変えてみる:

- 幸福のかわりに文化: `iHappyTurns` を `<iCulture>50</iCulture>` に。
- 首都だけにする: `ALL_CITIES` を `CAPITAL` に。
- 世界遺産で祭りをする: `BUILDINGCLASS_THEATRE` を `BUILDINGCLASS_GREAT_WALL` などに。

## 2. 復讐志向

ほかの文明から宣戦されると、10 ターンのあいだだけ攻撃志向を得ます。都市を奪われると、首都に槍兵が 2 体あらわれます。

貼る場所: `Civilizations\CIV4TraitInfos.xml` の `</TraitInfos>` のすぐ上

```xml
<TraitInfo>
	<Type>TRAIT_AVENGER</Type>
	<Description>TXT_KEY_TRAIT_AVENGER</Description>
	<ShortDescription>TXT_KEY_TRAIT_AVENGER_SHORT</ShortDescription>
	<Actions>
		<Action>
			<When>OnWarDeclared</When>
			<If>
				<bAggressor>0</bAggressor>
			</If>
			<Do>
				<SpeedScale>GoldenAge</SpeedScale>
				<FreeTraits>
					<TraitType>TRAIT_AGGRESSIVE</TraitType>
				</FreeTraits>
				<iTraitTurns>10</iTraitTurns>
			</Do>
		</Action>
		<Action>
			<When>OnCityLost</When>
			<If>
				<bConquest>1</bConquest>
			</If>
			<Do>
				<Target>CAPITAL</Target>
				<UnitClasses>
					<UnitClassType>UNITCLASS_SPEARMAN</UnitClassType>
				</UnitClasses>
				<iNumUnits>2</iNumUnits>
			</Do>
		</Action>
	</Actions>
</TraitInfo>
```

ゲームに出る説明:

- 戦争が始まったとき（相手からの宣戦）: 攻撃志向を10ターン得る
- 都市を失ったとき（征服で）: 槍兵を2体（首都で）

覚えること:

- はい・いいえの条件は、`1` が「そうであるとき」、`0` が「**そうでない**とき」です。`<bAggressor>0</bAggressor>` は「自分からの宣戦ではないとき」になります。書かなければ、どちらでも動きます。
- `FreeTraits` に `iTraitTurns` を付けると、期間つきになります。付けなければ、ずっと持ち続けます。
- 志向の昇進（攻撃志向の「戦闘Ⅰ」など）は、そのあいだに**新しく作った**ユニットに付きます。今いるユニットには付きません。

変えてみる:

- 自分から宣戦したときに: `<bAggressor>1</bAggressor>` に。
- 自分で作った志向を期間つきで与える: `TRAIT_AGGRESSIVE` を、その志向の名前に。「激怒」のような、ふだんはだれも持たない志向を作っておくと、好きな効果をまとめて期間つきで出せます。

## 3. 征服王志向

蛮族以外の都市を征服するたびに、大将軍の経験ポイントと、その都市の文化を得ます。はじめの 3 回は、半分の長さの黄金時代も始まります。

貼る場所: `Civilizations\CIV4TraitInfos.xml` の `</TraitInfos>` のすぐ上

```xml
<TraitInfo>
	<Type>TRAIT_CONQUEROR</Type>
	<Description>TXT_KEY_TRAIT_CONQUEROR</Description>
	<ShortDescription>TXT_KEY_TRAIT_CONQUEROR_SHORT</ShortDescription>
	<Actions>
		<Action>
			<When>OnCityAcquired</When>
			<If>
				<bConquest>1</bConquest>
				<bBarbarian>0</bBarbarian>
			</If>
			<Do>
				<iGreatGeneralPoints>5</iGreatGeneralPoints>
				<iCulture>20</iCulture>
			</Do>
		</Action>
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
	</Actions>
</TraitInfo>
```

ゲームに出る説明:

- 都市を獲得したとき（征服で、相手が蛮族以外）: 大将軍の経験ポイント+5、+20（文化）
- 都市を獲得したとき（征服で、相手が蛮族以外、1ゲームに3回まで）: 黄金時代（通常の50%の長さ）

覚えること:

- `If` の条件は、**すべて**に当てはまらないと動きません。「A または B」にしたいときは、`Action` を 2 つ書きます。
- 同じ出来事に、いくつ `Action` を書いてもかまいません。ここでは「毎回のごほうび」と「3 回までのごほうび」に分けています。

変えてみる:

- 2 回に 1 回: `iMaxTimes` を `<iEveryTimes>2</iEveryTimes>` に。
- 海外の都市だけ: `If` に `<CityCondition><bOverseas>1</bOverseas></CityCondition>` を足します。

## 4. 止まらない狂戦士

ヴァイキングの固有ユニット、ベルセルクが、攻撃で勝つと体力を 30% 回復し、もう 1 歩動けるようになります。1 ターンに 1 回だけです。

貼る場所: `Units\CIV4UnitInfos.xml` の `UNIT_VIKING_BESERKER` の `</UnitInfo>` のすぐ上

```xml
<Actions>
	<Action>
		<When>OnCombatWin</When>
		<If>
			<bAttacker>1</bAttacker>
			<bOncePerTurn>1</bOncePerTurn>
		</If>
		<Do>
			<iHeal>30</iHeal>
			<iMoves>1</iMoves>
		</Do>
	</Action>
</Actions>
```

ゲームに出る説明:

- 戦闘に勝ったとき（攻撃側、1ターンに1回まで）: HPが30%回復、このターンの移動力+1

覚えること:

- ユニットに書いた `Actions` は、その種類のユニット全部に効きます。
- `iMoves` で増やしても、元の移動力より多くはなりません。使った分が戻る、と考えてください。
- 攻撃したユニットは、ふつうそのターンにもう攻撃できません。続けて攻撃もさせたいときは、電撃戦の昇進（`PROMOTION_BLITZ`）を、ユニットの `FreePromotions` で付けます。

変えてみる:

- 守って勝ったときも: `bAttacker` の行を消します。
- 勝つたびに経験値: `Do` に `<iExperience>2</iExperience>` を足します。
- 手負いの敵に勝ったときだけ、のように相手で変える: `If` に `<OpponentCondition>` を書きます（見本 6）。

## 5. よみがえる不死隊

ペルシャの固有ユニット、不死隊が、戦闘で倒されても 30% の確率で首都に 1 体あらわれます。

貼る場所: `Units\CIV4UnitInfos.xml` の `UNIT_PERSIA_IMMORTAL` の `</UnitInfo>` のすぐ上

```xml
<Actions>
	<Action>
		<When>OnCombatLoss</When>
		<If>
			<iChance>30</iChance>
		</If>
		<Do>
			<Target>CAPITAL</Target>
			<UnitClasses>
				<UnitClassType>UNITCLASS_CHARIOT</UnitClassType>
			</UnitClasses>
		</Do>
	</Action>
</Actions>
```

ゲームに出る説明:

- 戦闘に負けたとき（30%の確率）: チャリオット兵を1体（首都で）

覚えること:

- ユニットは**種類**（`UNITCLASS_〜`）で書きます。不死隊はチャリオット兵のかわりのユニットなので、ペルシャがチャリオット兵を得ると不死隊になります。
- あらわれるのは新しいユニットです。倒されたユニットの経験値や昇進は引き継ぎません。
- 倒されたユニットには、回復や昇進の効果は使えません（もういないためです）。新しいユニット・資金・都市への効果は使えます。
- `OnDeath` にすると、解散したときにも動きます。解散してもとを取られないように、ここでは `OnCombatLoss` を使っています。

変えてみる:

- 弔い合戦: `Do` を `<iGreatGeneralPoints>2</iGreatGeneralPoints>` に。
- 倒された場所にあらわれる: `Target` の行を消します。

## 6. 略奪者

新しい昇進です。施設か道を略奪すると資金と体力、都市を占領すると資金を得ます。戦闘に勝つと、25% の確率で捕虜の労働者が 1 体付いてきます。白兵戦ユニットと騎乗ユニットが、「戦闘Ⅰ」のあとに選べます。

貼る場所: `Units\CIV4PromotionInfos.xml` の `</PromotionInfos>` のすぐ上

```xml
<PromotionInfo>
	<Type>PROMOTION_PLUNDERER</Type>
	<Description>TXT_KEY_PROMOTION_PLUNDERER</Description>
	<PromotionPrereq>PROMOTION_COMBAT1</PromotionPrereq>
	<UnitCombats>
		<UnitCombat>
			<UnitCombatType>UNITCOMBAT_MELEE</UnitCombatType>
			<bUnitCombat>1</bUnitCombat>
		</UnitCombat>
		<UnitCombat>
			<UnitCombatType>UNITCOMBAT_MOUNTED</UnitCombatType>
			<bUnitCombat>1</bUnitCombat>
		</UnitCombat>
	</UnitCombats>
	<Button>,Art/Interface/Buttons/Promotions/Combat4.dds,Art/Interface/Buttons/Promotions_Atlas.dds,3,6</Button>
	<Actions>
		<Action>
			<When>OnPillage</When>
			<Do>
				<iGold>15</iGold>
				<iHeal>20</iHeal>
			</Do>
		</Action>
		<Action>
			<When>OnCityCaptured</When>
			<Do>
				<iGold>50</iGold>
			</Do>
		</Action>
		<Action>
			<When>OnCombatWin</When>
			<If>
				<OpponentCondition>
					<UnitCombats>
						<UnitCombatType>UNITCOMBAT_MELEE</UnitCombatType>
						<UnitCombatType>UNITCOMBAT_ARCHER</UnitCombatType>
						<UnitCombatType>UNITCOMBAT_MOUNTED</UnitCombatType>
						<UnitCombatType>UNITCOMBAT_GUN</UnitCombatType>
					</UnitCombats>
				</OpponentCondition>
				<iChance>25</iChance>
			</If>
			<Do>
				<UnitClasses>
					<UnitClassType>UNITCLASS_WORKER</UnitClassType>
				</UnitClasses>
			</Do>
		</Action>
	</Actions>
</PromotionInfo>
```

ゲームに出る説明:

- 略奪したとき: +15（資金）、HPが20%回復
- 都市を占領したとき: +50（資金）
- 戦闘に勝ったとき（相手が白兵戦ユニット・弓兵ユニット・騎乗ユニット・火器ユニット、25%の確率）: 労働者を1体

覚えること:

- 昇進では、`UnitCombats` に書いた兵科だけが、レベルアップで選べます。`PromotionPrereq` は、先に必要な昇進です。
- `OpponentCondition` は、**相手のユニット**の条件です。動物には兵科がないので、兵科を書くと、動物からは捕虜を得ません。
- 昇進の `UnitCombats` と、`OpponentCondition` の中の `UnitCombats` は、書き方が少し違います。見本の形のまま、名前だけを変えてください。
- `Button` はアイコンです。ここでは「戦闘Ⅳ」の絵を借りています。

変えてみる:

- 蛮族からは捕虜を得ない: 3 つ目の `If` に `<bBarbarian>0</bBarbarian>` を足します。
- はじめから持たせる: 志向の `FreePromotions`（攻撃志向が見本になります）に、この昇進を書きます。

## 7. 森の民

新しい昇進です。森林かジャングルに入ると、使った移動力が 1 戻ります（1 ターンに 1 回）。森林かジャングルで負傷したままターンを迎えると、余分に 10% 回復します。偵察ユニットと白兵戦ユニットが、「レンジャーⅠ」のあとに選べます。

貼る場所: `Units\CIV4PromotionInfos.xml` の `</PromotionInfos>` のすぐ上

```xml
<PromotionInfo>
	<Type>PROMOTION_FOREST_FOLK</Type>
	<Description>TXT_KEY_PROMOTION_FOREST_FOLK</Description>
	<PromotionPrereq>PROMOTION_WOODSMAN1</PromotionPrereq>
	<UnitCombats>
		<UnitCombat>
			<UnitCombatType>UNITCOMBAT_RECON</UnitCombatType>
			<bUnitCombat>1</bUnitCombat>
		</UnitCombat>
		<UnitCombat>
			<UnitCombatType>UNITCOMBAT_MELEE</UnitCombatType>
			<bUnitCombat>1</bUnitCombat>
		</UnitCombat>
	</UnitCombats>
	<Button>,Art/Interface/Buttons/Promotions/Combat4.dds,Art/Interface/Buttons/Promotions_Atlas.dds,3,6</Button>
	<Actions>
		<Action>
			<When>OnMove</When>
			<If>
				<PlotCondition>
					<Features>
						<FeatureType>FEATURE_FOREST</FeatureType>
						<FeatureType>FEATURE_JUNGLE</FeatureType>
					</Features>
				</PlotCondition>
				<bOncePerTurn>1</bOncePerTurn>
			</If>
			<Do>
				<iMoves>1</iMoves>
			</Do>
		</Action>
		<Action>
			<When>OnBeginTurn</When>
			<If>
				<UnitCondition>
					<bWounded>1</bWounded>
				</UnitCondition>
				<PlotCondition>
					<Features>
						<FeatureType>FEATURE_FOREST</FeatureType>
						<FeatureType>FEATURE_JUNGLE</FeatureType>
					</Features>
				</PlotCondition>
			</If>
			<Do>
				<iHeal>10</iHeal>
			</Do>
		</Action>
	</Actions>
</PromotionInfo>
```

ゲームに出る説明:

- 移動したとき（森林・ジャングル、1ターンに1回まで）: このターンの移動力+1
- ターンの開始時（負傷している、森林・ジャングル）: HPが10%回復

覚えること:

- `PlotCondition` はタイル、`UnitCondition` は自分のユニットの条件です。
- `OnMove` は **1 歩ごと**に起きます。`bOncePerTurn` を付けないと、森が続くかぎり、どこまでも進めてしまいます。

変えてみる:

- 砂漠の民: `<Features>…</Features>` を `<Terrains><TerrainType>TERRAIN_DESERT</TerrainType></Terrains>` に。
- 自分の領土だけ: `PlotCondition` の中に `<bOwnTerritory>1</bOwnTerritory>` を足します。

## 8. 英雄の集まる都市

英雄叙事詩のある都市に、10 ターンごとに剣士が 1 体あらわれます。ルネサンス時代からは、マスケット兵になります。

貼る場所: `Buildings\CIV4BuildingInfos.xml` の `BUILDING_HEROIC_EPIC` の `</BuildingInfo>` のすぐ上

```xml
<Actions>
	<Action>
		<When>OnBeginTurn</When>
		<If>
			<EraMax>ERA_MEDIEVAL</EraMax>
			<iEveryTimes>10</iEveryTimes>
		</If>
		<Do>
			<UnitClasses>
				<UnitClassType>UNITCLASS_SWORDSMAN</UnitClassType>
			</UnitClasses>
		</Do>
	</Action>
	<Action>
		<When>OnBeginTurn</When>
		<If>
			<EraMin>ERA_RENAISSANCE</EraMin>
			<iEveryTimes>10</iEveryTimes>
		</If>
		<Do>
			<UnitClasses>
				<UnitClassType>UNITCLASS_MUSKETMAN</UnitClassType>
			</UnitClasses>
		</Do>
	</Action>
</Actions>
```

ゲームに出る説明:

- 毎ターン、この建物がある都市で（中世まで、10回に1回）: 剣士を1体
- 毎ターン、この建物がある都市で（ルネサンス時代以降、10回に1回）: マスケット兵を1体

覚えること:

- 建物の `OnBeginTurn` は、その建物がある都市ごとに、毎ターン起きます。回数も都市ごとに数えます。
- 「10 ターンごと」の書き方は 2 つあります。`iEveryTimes` は**建ててから**数えて 10 回目ごと、`iEveryTurns` は**ゲームのターンの番号**が 10 で割り切れるときです。
- 「もし〜なら A、そうでなければ B」は、条件が重ならない `Action` を 2 つ並べて書きます。
- 技術や資源がなくても、ユニットはあらわれます。気になるときは、`If` に `<PrereqTech>TECH_IRON_WORKING</PrereqTech>` などを足します。

変えてみる:

- 大きな都市だけ: `If` に `<CityCondition><iMinPopulation>8</iMinPopulation></CityCondition>` を足します。
- ユニットのかわりに偉人ポイント: `Do` を `<iGreatPeoplePoints>20</iGreatPeoplePoints>` に。

## 9. 解放の喜びと反動

奴隷解放を**はじめて**採用すると、すべての都市が 10 ターンのあいだ幸福になります。やめると、すべての都市で 10 ターンのあいだ不満が出ます。

貼る場所: `GameInfo\CIV4CivicInfos.xml` の `CIVIC_EMANCIPATION` の `</CivicInfo>` のすぐ上

```xml
<Actions>
	<Action>
		<When>OnAdopt</When>
		<If>
			<iMaxTimes>1</iMaxTimes>
		</If>
		<Do>
			<Target>ALL_CITIES</Target>
			<iHappyTurns>10</iHappyTurns>
		</Do>
	</Action>
	<Action>
		<When>OnRevoke</When>
		<Do>
			<Target>ALL_CITIES</Target>
			<iAngerTurns>10</iAngerTurns>
		</Do>
	</Action>
</Actions>
```

ゲームに出る説明:

- この社会制度を採用したとき（1ゲームに1回まで）: 10ターン+1（幸福）（全都市で）
- この社会制度をやめたとき: 10ターン（不満）（全都市で）

覚えること:

- 社会制度・技術・宗教・建物に書いた `Actions` は、**どの文明にも**効きます。AI も同じ効果を受けます。
- 社会制度は、採用とやめるのを繰り返せます。ごほうびには `iMaxTimes` を付けておくと、繰り返して得をすることがなくなります。

変えてみる:

- 採用しているあいだ、毎ターン: `OnBeginTurn` を使います。ただし「都市の幸福 +1」のように、ずっと効く効果は、`Actions` ではなく、社会制度に元からあるタグで書きます。
- 決まった文明だけ: `Actions` を、社会制度ではなく志向に書きます。`When` を `OnCivicChanged`、`If` を `<Civics><CivicType>CIVIC_EMANCIPATION</CivicType></Civics>` にします。

## 10. 信仰の広まり

仏教が都市に広まると、その都市の文化が 20 増えます。国教が仏教なら、その都市は 10 ターンのあいだ幸福にもなります。

貼る場所: `GameInfo\CIV4ReligionInfo.xml` の `RELIGION_BUDDHISM` の `</ReligionInfo>` のすぐ上

```xml
<Actions>
	<Action>
		<When>OnSpread</When>
		<Do>
			<iCulture>20</iCulture>
		</Do>
	</Action>
	<Action>
		<When>OnSpread</When>
		<If>
			<StateReligion>RELIGION_BUDDHISM</StateReligion>
		</If>
		<Do>
			<iHappyTurns>10</iHappyTurns>
		</Do>
	</Action>
</Actions>
```

ゲームに出る説明:

- この宗教が都市に広まったとき: +20（文化）
- この宗教が都市に広まったとき（国教が仏教）: 10ターン+1（幸福）

覚えること:

- 宗教の `OnSpread` は、**広まった都市の持ち主**に起きます。広めた側（宣教師の持ち主）にごほうびを出すには、宣教師のユニットに `OnSpreadReligion` を書きます。
- `StateReligion` は、プレイヤーの条件です。戦争中（`bAtWar`）、技術（`PrereqTech`）、時代（`EraMin`）なども、同じように `If` に書けます。一覧は [actions.md](actions.md#プレイヤー) にあります。

変えてみる:

- 創始した文明に: `OnSpread` を `OnFounded` に。都市は聖都になります。

## ほかのものにも書けます

技術・企業・プロジェクト・施設にも、見本 4 や 8 と同じ形で書けます。終わりのタグのすぐ上に `<Actions>` を足します。

| 書く場所 | 例 |
|---|---|
| 技術 | `OnDiscovered` と `<bFirst>1</bFirst>` で、「世界で最初に発見した文明に大科学者」 |
| 企業 | `OnFounded` で、「設立した文明に資金 +200」 |
| プロジェクト | `OnBuilt` と `ALL_CITIES` で、「アポロ計画の完成で、全都市が祝う」 |
| 施設 | `OnBuilt` で、「要塞を作ったら資金 +20」 |

## 見本の名前

見本 1〜3・6・7 の名前です。自分のテキストのファイル（[first-trait.md](first-trait.md) の手順 3 で作った `CIV4GameText_MyMod.xml`）の `</Civ4GameText>` の**すぐ上**に、使うものだけを貼ります。

```xml
<TEXT>
	<Tag>TXT_KEY_TRAIT_FESTIVAL</Tag>
	<English>Festive</English>
	<French>Festive</French>
	<German>Festive</German>
	<Italian>Festive</Italian>
	<Spanish>Festive</Spanish>
	<Japanese>祭り志向</Japanese>
</TEXT>
<TEXT>
	<Tag>TXT_KEY_TRAIT_FESTIVAL_SHORT</Tag>
	<English>Fes</English>
	<French>Fes</French>
	<German>Fes</German>
	<Italian>Fes</Italian>
	<Spanish>Fes</Spanish>
	<Japanese>祭</Japanese>
</TEXT>
<TEXT>
	<Tag>TXT_KEY_TRAIT_AVENGER</Tag>
	<English>Avenger</English>
	<French>Avenger</French>
	<German>Avenger</German>
	<Italian>Avenger</Italian>
	<Spanish>Avenger</Spanish>
	<Japanese>復讐志向</Japanese>
</TEXT>
<TEXT>
	<Tag>TXT_KEY_TRAIT_AVENGER_SHORT</Tag>
	<English>Ave</English>
	<French>Ave</French>
	<German>Ave</German>
	<Italian>Ave</Italian>
	<Spanish>Ave</Spanish>
	<Japanese>讐</Japanese>
</TEXT>
<TEXT>
	<Tag>TXT_KEY_TRAIT_CONQUEROR</Tag>
	<English>Conqueror</English>
	<French>Conqueror</French>
	<German>Conqueror</German>
	<Italian>Conqueror</Italian>
	<Spanish>Conqueror</Spanish>
	<Japanese>征服王志向</Japanese>
</TEXT>
<TEXT>
	<Tag>TXT_KEY_TRAIT_CONQUEROR_SHORT</Tag>
	<English>Con</English>
	<French>Con</French>
	<German>Con</German>
	<Italian>Con</Italian>
	<Spanish>Con</Spanish>
	<Japanese>征</Japanese>
</TEXT>
<TEXT>
	<Tag>TXT_KEY_PROMOTION_PLUNDERER</Tag>
	<English>Plunderer</English>
	<French>Plunderer</French>
	<German>Plunderer</German>
	<Italian>Plunderer</Italian>
	<Spanish>Plunderer</Spanish>
	<Japanese>略奪者</Japanese>
</TEXT>
<TEXT>
	<Tag>TXT_KEY_PROMOTION_FOREST_FOLK</Tag>
	<English>Forest Folk</English>
	<French>Forest Folk</French>
	<German>Forest Folk</German>
	<Italian>Forest Folk</Italian>
	<Spanish>Forest Folk</Spanish>
	<Japanese>森の民</Japanese>
</TEXT>
```

## 専用のタグと Actions のどちらで書くか

**「何かが起きたときに 1 回」なら `Actions`、「ずっと効く」なら専用のタグ**です。迷ったら、説明文にしてみてください。「〜したとき、〜を得る」は `Actions`、「〜が +10%」は専用のタグです。

| 作りたいもの | 書き方 | 読む章 |
|---|---|---|
| 戦闘力 +10%、都市の攻撃 +20% | 専用のタグ。`Actions` では書けない | [promotion-combat.md](promotion-combat.md) |
| 産出・商業・幸福・衛生・維持費が変わる | 専用のタグ。`Actions` では書けない | [trait-economy.md](trait-economy.md) |
| 国境・移動・通れる地形が変わる | 専用のタグ。`Actions` では書けない | [trait-territory.md](trait-territory.md)、[promotion.md](promotion.md) |
| 戦争中だけ、黄金時代のあいだだけ、ある志向を持つ | 専用のタグ `ConditionalFreeTraits`。条件が成り立っているあいだ、ずっと持つ | [trait-hooks.md](trait-hooks.md) |
| 何かが起きてから N ターンだけ、ある志向を持つ | `Actions`（見本 2） | [actions.md](actions.md) |
| 相手の資金の一部を奪う、倒した敵と同じユニットを得る | 専用のタグ `CombatSpoils`。`Actions` で書けるのは、決まった数と決まったユニットだけ | [promotion.md](promotion.md) |
| 都市を征服すると、全ユニットが回復する | 専用のタグ `Conquest/bHeal`。`Actions` で回復するのは、その出来事のユニットだけ | [trait-military.md](trait-military.md) |
| 上のどれでもない、その場の計算や特別な動き | `Actions` の `Python`、または Python のフック | [trait-hooks.md](trait-hooks.md) |

両方で書けるものもあります。**細かい決まりまで要るときは専用のタグ、条件を自由に組み合わせたいときは `Actions`** が向いています。

| 作りたいもの | 専用のタグ | `Actions` で書くと |
|---|---|---|
| 都市を建設するとユニットを得る | `CityFoundedUnits`（[trait-cities.md](trait-cities.md)） | 同じ（[first-trait.md](first-trait.md)） |
| 勝つと捕虜を得る | `Enslavement`（[promotion.md](promotion.md)）。相手ごとに違うユニットにできる。捕虜はそのターン動けない。相手にも知らせが出る | 見本 6。捕虜はそのターンから動ける |
| 略奪で回復・経験値 | `Pillage`（[promotion.md](promotion.md)）。経験値は施設を略奪したときだけ | 見本 6。道の略奪でも起きる |
| 毎ターン経験値 | `FreeXP`（[promotion.md](promotion.md)）。上限を決められる | `OnBeginTurn` と `iExperience`。上限はない |
| 時間や回復で消える昇進 | `Expire`（[promotion.md](promotion.md)） | `OnBeginTurn` と `LosePromotions` |
| 勝つと昇進を得る | `CombatPromotions`（[promotion.md](promotion.md)） | `OnCombatWin` と `GainPromotions`。相手や場所の条件を付けられる |
