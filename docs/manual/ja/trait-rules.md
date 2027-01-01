# 志向のタグ: ルール

この Mod が `CIV4TraitInfos.xml` の `TraitInfo` に追加したタグのうち、社会制度・技術・陳腐化・固有ユニット・急使・ランダムイベント・ゲームのルールに関するものです（スキーマは `CIV4CivilizationsSchema.xml`）。タグはすべて省略でき、書かなければ 0・false・空のリストになります。タグはスキーマの順に書きます。志向の章に共通のルール（すべての志向の値が合計される）は `trait-economy.md` と同じです。Python フックと `ConditionalFreeTraits` は `trait-hooks.md`、外交は `trait-diplomacy.md` にあります。

## 社会制度

社会制度を禁止する志向は、禁止される社会制度の側に書きます（社会制度の [DisableTraits](improvement-civic.md#civicinfodisabletraits)）。v1.0 の、志向の側に書く `ForbiddenCivics` は v3 で削除しました。

### TraitInfo/NoAnarchyCivics

- 値: `<CivicType>` のリスト。省略可。
- この志向を持つプレイヤーは、書かれた社会制度に変えても無政府状態になりません。社会制度の `iAnarchyLength` は足されず、その分野の変更も数えられません（基本の期間と都市数による分）。
- ほかの社会制度も同時に変えるときは、無政府状態はそちらの分だけです。分野の変更が数えられないのは、その分野で新しく採用する社会制度がすべてこのリストにあるときだけです（追加の枠の社会制度を外すだけの変更は数えられます）。
- 社会制度の画面に出る無政府状態の期間と AI の判断も、同じルールです。
- 志向の説明文に「無政府状態なしで変更できる社会制度: 解放」と出ます。社会制度の説明文には志向が出ます（`NoTechCivics` と同様）。
- Python: `CvTraitInfo.isNoAnarchyCivic(i)`、`CyPlayer.isNoAnarchyCivic(eCivic)`。

### TraitInfo/CivicOptionExtraSlots

- 値: `<CivicOptionExtraSlot>` のリスト。それぞれに `<CivicOptionType>` と `<iExtraSlots>`。省略可。
- その分野の社会制度を `1 + iExtraSlots` 個まで同時に採用できます（志向の合計。上限は `MAX_CIVIC_SLOTS` の 3）。書かれていない分野は 1 のままです。
- **ルール:** 同じ社会制度を 2 つの枠に入れることはできません。2 番目以降の枠は空でもかまいません（ゲーム中に志向を得た直後は空です）。維持費は社会制度ごとに払います。無政府状態は、分野の社会制度の組が変わると 1 つの分野の変更として数え（枠を入れ替えるだけなら変更ではありません）、以前に採用していなかった社会制度ごとにその `iAnarchyLength` が足されます。決議で分野が強制されている間は、0 番目の枠だけを使います（ほかの枠は空）。
- 志向を失うと、なくなった枠の社会制度は無政府状態なしで外されます（社会制度の変更で `PrereqCivic` の志向を失うときは、同じ革命で選んだ枠も外されます）。
- 外交での社会制度の変更要求、技術を覚えたあとのポップアップ、AI、スパイ、Python の `setCivics` は、その社会制度がどの枠にもなければ 0 番目の枠に入れます（`setCivics` で 2 番目の枠にある社会制度を指定すると、それが 0 番目に移り、0 番目にあったものは外れます）。AI は 2 番目以降の枠を使いません。
- **画面:** 枠が 2 つ以上ある分野は見出しに「(2)」などと出ます。社会制度をクリックすると追加・解除します（最後の 1 つは外せません。枠が埋まっているときは最後の枠を置き換えます）。ヘルプには、そのクリックでの無政府状態と維持費が出ます。
- Python: `CyPlayer.getNumCivicSlots(eOption)`・`getCivicSlot(eOption, iSlot)`・`getMaxCivicSlots()`。Python の `getCivicAnarchyLength`・`getCivicUpkeep`・`sendUpdateCivics` はすべての枠のリストを受け取ります（分野ごとに 1 つのリストを渡すと、ほかの枠はそのままです）。古いセーブでは 2 番目以降の枠は空です。

```xml
<CivicOptionExtraSlots>
	<CivicOptionExtraSlot>
		<CivicOptionType>CIVICOPTION_LEGAL</CivicOptionType>
		<iExtraSlots>1</iExtraSlots>
	</CivicOptionExtraSlot>
</CivicOptionExtraSlots>
```

### TraitInfo/CivicRules

- 社会制度が文明全体に与える真偽値のルールをまとめたノードです。名前は `CIV4CivicInfos.xml` と同じです。社会制度か志向のどちらかが持っていれば有効です（両方が持っているときは、片方を失っても切れません）。説明文は社会制度のものです。

| タグ | 意味 |
|---|---|
| `bNoForeignTrade` | 外国の都市との交易路がなくなる。 |
| `bNoCorporations` | 企業の効果がなくなる。 |
| `bNoForeignCorporations` | 外国の企業の効果がなくなる。 |
| `bNoNonStateReligionSpread` | 国教以外の宗教が広まらない。 |
| `bStateReligion` | 国教を持てる。元のゲームでは、自由宗教だけが国教を持てず、ほかの社会制度（異教・組織宗教・神権政治・平和主義など）では持てる。自由宗教でも国教を持たせたいときにこのタグを使う。説明文は「国教を持てる」。 |

- 国教を持てる志向を失い、社会制度も許していないときは、国教の効果が止まります（元のゲームと同じ）。
- 無制限の専門家（`SpecialistValids`）は `SpecialistSlotChanges` の `-1` で書けるので、このノードにはありません。
- Python: `CvTraitInfo.isCivicRuleByTag('bNoForeignTrade')`。

```xml
<CivicRules>
	<bStateReligion>1</bStateReligion>
</CivicRules>
```

### TraitInfo/RuleChanges（v3）

- 値: `RuleChange` のリスト。それぞれ、定数の名前 `DefineName` と、足す数 `iChange`（マイナスも可）を持つ。
- `GlobalDefines.xml` の定数は、元のゲームでは全文明に共通です。このノードは、志向を持つプレイヤーの値だけを変えます。ほかの文明の値は変わりません。
- 全文明の値を変えたいときは、`GlobalDefines.xml` を書き換えます。志向はその値に足し引きします。
- 複数の志向が同じ定数を変えるときは、合計します。結果は、下の表の範囲に収まります。
- 変えられるのは、次の 30 個です。

| 定数 | 元の値 | 範囲 | 意味 |
|---|---|---|---|
| `CITY_HEAL_RATE` | 20 | 0〜100 | 都市でのユニットの回復（%）。 |
| `FRIENDLY_HEAL_RATE` | 15 | 0〜100 | 自国・同じチーム・属国などの領土での回復（%）。 |
| `NEUTRAL_HEAL_RATE` | 10 | 0〜100 | 中立の土地での回復（%）。 |
| `ENEMY_HEAL_RATE` | 5 | 0〜100 | 敵の領土での回復（%）。 |
| `MAX_FORTIFY_TURNS` | 5 | 0〜100 | 守りを固めたボーナスが増え続けるターン数。スパイが都市で待つ割引のターン数も同じ。 |
| `FORTIFY_MODIFIER_PER_TURN` | 5 | 0〜100 | 守りを固めたボーナスの、1 ターンごとの増え方（%）。 |
| `RIVER_ATTACK_MODIFIER` | -25 | -100〜100 | 川を渡って攻撃するときの修正（%）。プラスにすると、川越しの攻撃が有利になる。 |
| `AMPHIB_ATTACK_MODIFIER` | -50 | -100〜100 | 船の上から陸を攻撃するときの修正（%）。 |
| `MAX_WITHDRAWAL_PROBABILITY` | 90 | 0〜100 | 退却のチャンスの上限（%）。選ばずに得た昇進でも超えません。全員の値は Mod の `GlobalDefinesAlt.xml` で変えられます。 |
| `MAX_EXPERIENCE_PER_COMBAT` | 10 | 1〜1000 | 1 回の戦闘で得られる経験値の上限。 |
| `WARLORD_EXTRA_EXPERIENCE_PER_UNIT_PERCENT` | 0 | 0〜50 | 大将軍が同じマスのユニットに与える経験値の、2 体目からの 1 体ごとの増え方（%）。合計で +50% まで。元のゲームは 0。 |
| `SHIP_BLOCKADE_RANGE` | 3 | 1〜10 | 船の海上封鎖が届くマス数。 |
| `MAX_CITY_DEFENSE_DAMAGE` | 100 | 0〜100 | 自国の都市の防御が、砲撃で失われる割合の上限（%）。0 なら砲撃されない。 |
| `CITY_DEFENSE_DAMAGE_HEAL_RATE` | 5 | 0〜100 | 砲撃された自国の都市の防御の、1 ターンごとの回復（%）。 |
| `GREAT_PEOPLE_THRESHOLD_INCREASE` | 50 | 0〜1000 | 偉人が 1 人生まれるごとに、次に必要なポイントが増える割合（%）のうち、自分の分。チームの分（+50%）は別に足され、この定数では変わらない。志向を持つ前に増えた分は変わらない。 |
| `GREAT_GENERALS_THRESHOLD` | 30 | 1〜10000 | 大将軍の誕生に必要な経験ポイントの基本値（ゲーム速度などの補正の前）。 |
| `GREAT_GENERALS_THRESHOLD_INCREASE` | 50 | 0〜1000 | 大将軍が 1 人生まれるごとに、次に必要な経験ポイントが増える割合（%）のうち、自分の分。チームの分（+50%）は別に足され、この定数では変わらない。すでに増えた分は変わらない。 |
| `GOLDEN_AGE_UNITS_MULTIPLIER` | 1 | 0〜100 | 偉人で黄金時代を起こすたびに、次に必要な偉人が増える人数。0 ならいつも 1 人で起こせる。 |
| `FOOD_CONSUMPTION_PER_POPULATION` | 2 | 1〜10 | 市民 1 人が食べる食料。 |
| `CITY_GROWTH_MULTIPLIER` | 2 | 0〜100 | 都市の成長に必要な食料が、人口 1 ごとに増える量（ゲーム速度の補正の前）。元のゲームの必要量は 20 + 人口 × 2。 |
| `HURRY_POP_ANGER` | 1 | 0〜10 | 人口を使う緊急生産 1 回で不満になる人数。 |
| `HURRY_ANGER_DIVISOR` | 10 | 1〜1000 | その不満が続くターン数（標準の速度）。 |
| `MAXED_BUILDING_GOLD_PERCENT` | 100 | 0〜1000 | ほかの文明に先に建てられた遺産の生産を、ゴールドに換える割合（%）。あふれて失われる建造物の生産も同じ。 |
| `UNIT_UPGRADE_COST_PER_PRODUCTION` | 3 | 0〜100 | アップグレードの費用の、生産コストの差 1 ごとのゴールド。 |
| `OVERSEAS_TRADE_MODIFIER` | 100 | 0〜10000 | 別の大陸の都市との交易路の割り増し（%）。相手の都市の収入は変わらない。 |
| `TECH_COST_KNOWN_PREREQ_MODIFIER` | 20 | 0〜1000 | 「どれか 1 つでよい」前提技術を 1 つ知るごとの、研究の割り増し（%）。 |
| `MIN_REVOLUTION_TURNS` | 5 | 0〜100 | 社会制度を変えてから、次に変えられるまでのターン数（無政府状態は別）。0 でも 1 ターンは待つ。 |
| `MIN_CONVERSION_TURNS` | 5 | 0〜100 | 国教を変えてから、次に変えられるまでのターン数。0 でも 1 ターンは待つ。 |
| `VASSAL_HAPPINESS` | 1 | 0〜10 | 属国 1 つごとに、自国の都市で増える幸福。自国が属国のときは、同じ数の不満になる。 |
| `ESPIONAGE_EACH_TURN_UNIT_COST_DECREASE` | 10 | 0〜100 | スパイが都市で 1 ターン待つごとの、諜報任務の費用の割引（%）。待つターン数の上限は `MAX_FORTIFY_TURNS`。合計で 100% を超えると 0 になる。 |

- 戦闘の定数は、志向を持つプレイヤーのユニットに、どこにいても効きます。`RIVER_ATTACK_MODIFIER` と `AMPHIB_ATTACK_MODIFIER` は、そのユニットが攻めるときだけです。
- 都市の定数は、志向を持つプレイヤーの都市に効きます。都市の防御の 2 つは、だれが攻めても同じです。
- 偉人が 1 人生まれると、次に必要なポイントは、元のゲームでは合計 +100% 増えます。自分の分（`GREAT_PEOPLE_THRESHOLD_INCREASE`）の +50% と、チームの分の +50% です。このノードで変わるのは自分の分だけなので、`iChange` を −50 にしても、増え方は +50% までしか減りません。どちらも、10 人目からは 2 倍、20 人目からは 3 倍になります。大将軍（`GREAT_GENERALS_THRESHOLD_INCREASE`）も同じです。
- 表に無い名前を書くと、ゲームの起動時に「XML Error」が出て、その行は無視されます。
- **AI:** AI にも同じ値が効きます。市民の配置・都市の建設地・緊急生産・砲撃などの判断も、その値で計算します。
- 説明文に、定数ごとの行が出ます。例: 「都市にいるユニットの回復: 毎ターン50%（通常20%）」。
- Python: `CvTraitInfo.getRuleChangeByName('CITY_HEAL_RATE')`、`CyPlayer.getRuleValue('CITY_HEAL_RATE')`。`getRuleValue` は、表に無い定数ではファイルの値を返します。

次の例では、川を渡る攻撃のペナルティ（−25%）がなくなり、都市での回復が 20% から 50% になります。

```xml
<RuleChanges>
	<RuleChange>
		<DefineName>RIVER_ATTACK_MODIFIER</DefineName>
		<iChange>25</iChange>
	</RuleChange>
	<RuleChange>
		<DefineName>CITY_HEAL_RATE</DefineName>
		<iChange>30</iChange>
	</RuleChange>
</RuleChanges>
```

### TraitInfo/PeaceAnger

- 値: `iPerTurn`（必須）・`iDecayPerTurn`（省略可）・`iMax`（必須）を持つノード。
- 平和によって都市が不満を持つ効果です（戦争疲弊の反対）。どの文明とも戦争していないターンごとに `iPerTurn` ずつ増え（小さい文明は数えません）、戦争中のターンごとに `iDecayPerTurn` ずつ減ります。上限は `iMax` です（0 なら効果なし）。
- 単位は社会制度の `iCivicPercentAnger` と同じで、人口の 0.1%（50 なら 5%）です。蛮族との戦争は数えません。増加と減少はゲームスピードの `iGrowthPercent` で割ります（マラソンなら 3 分の 1）。戦争疲弊の補正は受けません。複数の志向の値は足されます。
- 値はプレイヤーごとに保存されます。
- 説明文に 1 行出て、都市の不満の内訳にもその行が出ます。
- Python: `getPeaceAngerPercentAnger()`。

```xml
<PeaceAnger>
	<iPerTurn>2</iPerTurn>
	<iDecayPerTurn>10</iDecayPerTurn>
	<iMax>100</iMax>
</PeaceAnger>
```

### TraitInfo/GoldenAge/iAnarchyPercent

- 値: int（%）。ノード `GoldenAge` の中（`trait-economy.md` を参照）。
- 社会制度または宗教の変更による無政府状態が終わると、その無政府状態のターン数のこの割合の長さの黄金時代が始まります。
- ゲームスピードは元のゲームの黄金時代と同じ比率で適用します。無政府状態のターン数をスピードの `iAnarchyPercent` で割って標準スピードにそろえ、`iGoldenAgePercent` を掛けます（エピック: 無政府 150%・黄金時代 125%、クイック: 67% と 80%）。黄金時代の長さの補正 `iGoldenAgeModifier` も掛かります。100 分の 1 ターンまで計算し、最後に四捨五入して、最低 1 ターンです。
- マップの大きさ・都市の数・開始時代は、無政府状態の長さを通じて効きます（志向に独自の補正はありません）。
- 数えるのは、社会制度または宗教の変更で足された分を上限に、実際に無政府状態だったターン数です（スパイの工作による無政府状態は数えません）。無政府状態がなければ黄金時代もありません（精神的志向とゼウス像は発動しません）。

### TraitInfo/BuildingEffects

- 建物が全都市またはプレイヤーに与える値を、志向で与えるためのノードです。名前と形式は `CIV4BuildingInfos.xml` と同じです。全都市に置くダミー建物の代わりになります。志向の値は合計されます。説明文は建物のものです。

| タグ | 値 | 意味 |
|---|---|---|
| `iAnarchyModifier` | int（%） | 無政府状態の長さと、社会制度・国教の変更の待ち時間。-100 で無政府状態なし。建物と違い、進行中の革命・改宗のタイマーは変えない。 |
| `iHurryAngerModifier` | int（%） | 急使による不満の長さ。 |
| `iAirUnitCapacity` | int | 都市が収容できる航空ユニットの数。 |
| `iAirlift` | int | 空輸の回数。全都市が空輸の出発地・到着地になれる。 |
| `Airlift` | ノード | `iAirlift` の空輸の制限と名前（下の表。v3）。 |
| `bAllowsNukes` | boolean | 核兵器を使えるようになる。建物やプロジェクトと同じく全プレイヤーに効き、あとで志向を失っても戻らない。核ユニットの技術は別に必要。 |
| `bNukeImmuneBuildings` | boolean | このプレイヤーの都市が核攻撃を受けても建物が壊れない（建物のタグ `bNukeImmune` を都市全体に与える）。ユニットと人口は影響を受ける。 |
| `GlobalSeaPlotYieldChanges` | `<iYield>` のリスト | 全都市の海タイルの産出（食料・生産・商業）。 |
| `iGlobalSpaceProductionModifier` | int（%） | 全都市で、宇宙船の部品（`bSpaceship` のプロジェクト）の生産に足す補正。都市の生産の説明にも出る。 |

| `Airlift` のタグ | 値 | 意味 |
|---|---|---|
| `iRange` | int | 空輸が届くマス数。0 か省略で無制限。 |
| `CityCondition` | ノード | 出発地と到着地の両方が満たす条件。[CityEffects](trait-cities.md) の `CityCondition` と同じ。`bCoastal` なら、海に面した都市どうしに限る。 |
| `bNoOcean` | boolean | 外洋を越えられない。浅い海でつながった島へは飛べる。 |
| `OceanTech` | 技術 | この技術があれば、`bNoOcean` があっても外洋を越えられる。 |
| `Text`・`Help`・`Button` | テキストキー・テキストキー・画像 | 空輸のボタンの名前・説明・アイコン（[trait-cities.md](trait-cities.md)）。 |

- 都市ごとの値（急使による不満・航空ユニット・空輸）はそのつど合計するので、志向を得たあとに建てた都市にも、失ったときにも効きます。
- 空輸の制限は、志向の空輸にだけかかります。出発する都市に空港（`iAirlift` のある建物）があれば、制限はありません。
- 航空ユニットの上限が下がっても、超えた分は追い出されません。急使による不満の残りターンは、志向を得たとき・失ったときに調整されません。
- Python: `CvTraitInfo.getAnarchyModifier()`・`getHurryAngerModifier()`・`getAirUnitCapacity()`・`getAirlift()`・`getAirliftRange()`・`isAirliftNoOcean()`・`getAirliftOceanTech()`・`isAllowsNukes()`・`isNukeImmuneBuildings()`・`getGlobalSeaPlotYieldChange(i)`・`getGlobalSpaceProductionModifier()`。

```xml
<BuildingEffects>
	<iAnarchyModifier>-50</iAnarchyModifier>
	<GlobalSeaPlotYieldChanges>
		<iYield>0</iYield>
		<iYield>0</iYield>
		<iYield>1</iYield>
	</GlobalSeaPlotYieldChanges>
</BuildingEffects>
```

### TraitInfo/Spaceship

- 宇宙船（プロジェクトの部品をそろえて打ち上げ、到着すると勝つ勝利条件）の打ち上げに関するノードです。どのタグも省略できます。値は志向の合計で、同じチームの生存しているプレイヤーの分も足します。部品の生産の補正は、上の `BuildingEffects` の `iGlobalSpaceProductionModifier` です。

| タグ | 値 | 意味 |
|---|---|---|
| `iLaunchDelayPercent` | int（%） | 打ち上げから到着（勝利）までのターン数の増減。-50 で半分、+50 で 1.5 倍。 |
| `iLaunchSuccessChange` | int | 到着の判定の成功率に足す値（パーセントポイント）。成功率は 100% が上限。負の値で下がる。 |

- 到着までのターン数: 元の計算（勝利タイプの `VictoryDelayTurns` に、ゲームスピードと、エンジンやスラスターが不足したときの遅れを掛けたもの）の結果に、さらに掛けます。元の 10% より短くはならず、最低 1 ターンです。元から 0 ターンの勝利は 0 のままです。打ち上げの瞬間に決まり、そのあとに志向を失っても変わりません。打ち上げ確認の画面の到着予定日と、宇宙船の画面の日数にも反映されます。
- 成功率: 元の計算（100% から、ケーシングなどの不足 1 個につき `iSuccessRate` を引く）に足します。最小の部品数に満たないときは 0% のままです。判定は到着のときに 1 回で、そのときのチームの志向で計算します。宇宙船の画面の「成功率」にも反映されます。
- AI は、打ち上げの判断に同じ計算を使うので、成功率が足りるなら部品が不足していても打ち上げます。
- 説明文に 1 行ずつ出ます。
- Python: `CvTraitInfo.getLaunchDelayPercent()`・`getLaunchSuccessChange()`。

```xml
<Spaceship>
	<iLaunchDelayPercent>-25</iLaunchDelayPercent>
	<iLaunchSuccessChange>20</iLaunchSuccessChange>
</Spaceship>
```

## 技術と研究

### TraitInfo/KnownTechCost

- 値: `iModifier`・`iLimit`・`iUnknownModifier`（v2）を持つノード。どれも省略できます。
- 研究コスト（%）です。その技術を持っていて、出会っているほかのチーム（生存しているもの。小さい文明と蛮族は除く）ごとに、コストが `iModifier` ずつ変わります（-10 なら -10%）。合計は `iLimit` で止まります（-75 なら -75% まで）。`iLimit` が 0 なら上限なしです（研究コストは最低 1）。
- `iUnknownModifier`: 出会っているほかのチームが、まだ 1 つもその技術を持っていないときの研究コスト（%）です（-15 なら -15%）。まだ誰とも出会っていなければ、すべての技術に効きます。
- チームの研究コストに掛けます。チームのメンバーのうち、最も安くなるものを使います。
- 元のゲームの「その技術を知っているチームの数による研究速度」（研究力に加わるもの）とは別に、上乗せで働きます。
- 説明文に 1 行ずつ出ます。

```xml
<KnownTechCost>
	<iModifier>-10</iModifier>
	<iLimit>-75</iLimit>
	<iUnknownModifier>-15</iUnknownModifier>
</KnownTechCost>
```

### TraitInfo/TechShare（v3）

ほかの文明が持つ技術を、自動で得るノードです。`iTeams` だけなら、元のゲームのプロジェクト「インターネット」と同じ働きです。

| タグ | 意味 |
|---|---|
| `iTeams` | 出会った文明のうち、この数の文明が持つ技術を得る。省略すると 1。 |
| `AttitudeThreshold` | 自分への態度がこれ以上の AI の指導者だけを数える（`ATTITUDE_PLEASED`・`ATTITUDE_FRIENDLY` など）。人間は数えない。省略すると、だれでも数える。 |
| `iMaxPerTurn` | 1 ターンに得る技術の数の上限。省略・-1・0 は制限なし。 |

- 前提技術がなくても得ます。同じチームの文明は 1 つに数えます。
- `iTeams` だけのときは、だれかが技術を得たとき、新しい文明に出会ったとき、この志向を得たときに、その場で得ます。複数の志向・同じチームのプレイヤー・インターネットの間では、いちばん小さい数を使います。
- `AttitudeThreshold` か `iMaxPerTurn` を書くと、ターンの始めに調べ、研究費の安い技術から得ます。
- 自発的な属国の AI は、いつも `ATTITUDE_FRIENDLY` です。
- **AI:** そのまま効きます。
- 説明文に、条件と上限の行が出ます。
- Python: `CvTraitInfo.getTechShare()`・`getTechShareAttitude()`・`getTechShareMaxPerTurn()`。

```xml
<TechShare>
	<iTeams>2</iTeams>
	<AttitudeThreshold>ATTITUDE_FRIENDLY</AttitudeThreshold>
	<iMaxPerTurn>1</iMaxPerTurn>
</TechShare>
```

### TraitInfo/IgnoreTechPrereqs

- 値: `iEras`（v2）と、`<TechType>` のリスト `<Techs>`（v3）を持つノード。どちらも省略できます。
- `Techs` の技術は、時代に関係なく、前提技術を持っていなくても研究できます。技術の取引や譲渡でも受け取れます。以下は `iEras` の説明です。
- 技術の時代が、今の時代（持っている技術のいちばん新しい時代）から `iEras` 先の時代まででなら、前提技術を持っていなくても研究できます。1 なら、今の時代と次の時代の技術です。次の時代の技術を得ると今の時代が上がるので、さらに先まで届きます。研究コストは変わりません。
- 無料の技術（オラクルなど）の選択と、偉人の技術発見にも効きます。技術の取引と部族集落の技術には効きません。
- 研究の予約は、前提を飛ばせる技術の前提を入れません。AI もそのまま使います。
- 説明文に 1 行出ます。
- Python: `CyPlayer.getIgnoreTechPrereqEras()`・`canIgnoreTechPrereqs(eTech)`・`isTechPrereqsKnown(eTech, bTrade)`、`CvTraitInfo.isIgnoreTechPrereq(eTech)`（`Techs`）。

```xml
<IgnoreTechPrereqs>
	<iEras>1</iEras>
	<Techs>
		<TechType>TECH_IRON_WORKING</TechType>
	</Techs>
</IgnoreTechPrereqs>
```

### TraitInfo/RivalTechCosts

- 値: `<RivalTechCost>`（`<TechType>` と `<iModifier>`、%）のリスト（v3）。
- 技術の秘密です。この志向を持つ文明がその技術を得るまで、ほかの文明の、その技術の研究コストが `iModifier`% 変わります。
- まだ出会っていない文明にも効きます。同じチームには効きません。
- この志向を持つ文明がその技術を得るか、滅びると、元の研究コストに戻ります。持つ文明がいくつかあれば、いちばん大きい値だけが効きます。
- 志向の説明文のほかに、技術の説明にも「研究費 +100%（ローマがこの技術を得るまで）」のように出ます。出会っていない文明の名前は出ません。
- AI は、研究コストが高い技術を後回しにします。
- Python: `CvTraitInfo.getRivalTechCostModifier(eTech)`。

```xml
<RivalTechCosts>
	<RivalTechCost>
		<TechType>TECH_IRON_WORKING</TechType>
		<iModifier>100</iModifier>
	</RivalTechCost>
</RivalTechCosts>
```

### TraitInfo/iTechCostModifier

- 値: int（%）。
- 技術の研究コストで、最後に適用します（チームの生存メンバーの平均）。一部の時代だけ効かせたいとき（たとえば「中世の終わりまで -40%」）は、`ConditionalFreeTraits` の `EraMax` と組み合わせます。

### TraitInfo/FreeTechs

- 値: `<FreeTech>`（`<TechType>` と `<bFreeTech>`）のリスト。文明の `FreeTechs` と同じ形式。
- ゲーム開始時にチームがその技術を得ます（`ConditionalFreeTraits` のあと、`PyOnGameStart` の前。条件で開始時に得た志向も数えます）。文明の開始時の技術と同じく、前提技術は調べません。ゲーム中に得た志向では与えられません。
- 技術の価値は開始時代で変わります（後の時代から始めるなら、すでに持っています）。
- 説明文に「ゲーム開始時の技術: 車輪、陶器」（リンク）と出ます。
- Python: `CvTraitInfo.isFreeTech(eTech)`。

### TraitInfo/NoTechProcesses

- 値: `<ProcessType>`（富・研究・文化）のリスト。
- 都市が、その `TechPrereq` なしでその仕事を選べます（アルファベットなしで研究、通貨なしで富）。
- 志向を失うと、都市が続けられるかを次に調べたときに、その仕事が外れます（元のゲームと同じ）。
- 説明文に「技術なしで選べる仕事: 富、研究」と出ます（文明選択の画面など、ゲーム開始前にも出ます）。
- Python: `CyPlayer.isNoTechProcess(eProcess)`、`CvTraitInfo.isNoTechProcess(eProcess)`。

### TraitInfo/Abilities

- 技術の能力のうち、志向になかったものをまとめたノードです。名前と形式は `CIV4TechInfos.xml` と同じです。志向を得たときにチームへ与えられ、失ったときに外されます。同じチームの複数のプレイヤーが同じ能力を持つときは、プレイヤーごとにカウントが増えます（1 人が失っても外れません）。
- 真偽値のタグ（すべて省略可。1 で有効）:

| タグ | 意味 |
|---|---|
| `bOpenBordersTrading` | 国境開放条約を交渉できる。 |
| `bDefensivePactTrading` | 防衛協定。 |
| `bPermanentAllianceTrading` | 恒久同盟（ゲームオプション `GAMEOPTION_PERMANENT_ALLIANCES` も必要）。 |
| `bVassalStateTrading` | 属国を取引できる。 |
| `bMapTrading` | 地図を取引できる。 |
| `bTechTrading` | 技術を取引できる。 |
| `bGoldTrading` | 金を取引できる。 |
| `bBridgeBuilding` | 川の上に道路を作れる。 |
| `bIrrigation` | 農場から農場へ灌漑が広がる。 |
| `bIgnoreIrrigation` | 水がなくても農場を作れる。 |
| `bWaterWork` | 水タイルを働かせられる。 |
| `bExtraWaterSeeFrom` | 水上の視界 +1。 |
| `bRiverTrade` | 川が交易網につながる。 |

- `iFeatureProductionModifier`: 森林を伐採したときに労働者が得る生産力（%）。技術のタグと同じです。
- `DomainExtraMoves`: `<DomainExtraMove>`（`<DomainType>` と `<iExtraMoves>`）のリスト。チームのユニットの領域ごとの移動力の追加。
- `CommerceFlexible`: `<bFlexible>` が 4 つ。順は金・研究・文化・スパイ。1 にすると、その商業のスライダーを動かせます。
- `TerrainTrades` は古いタグで、このノードの外にあります（`TraitInfo/TerrainTrades`、`trait-territory.md`）。
- 説明文は技術のものです。
- 一度だけ起きる技術の能力（`bMapCentering`・`bMapVisible`、最初に技術を得たときの無料ユニット・技術）はこのノードにはありません。フックで書きます。
- 取引の条件はチームの関数を使うので、AI も同じルールに従います。
- チームが合流するとき（属国の合流、恒久同盟）、プレイヤーの志向の値は新しいチームに移ります。
- Python: `CvTraitInfo.isAbilityByTag('bIrrigation')`・`getDomainExtraMoves(eDomain)`・`isCommerceFlexible(eCommerce)`・`getFeatureProductionModifier()`。

```xml
<Abilities>
	<bBridgeBuilding>1</bBridgeBuilding>
	<DomainExtraMoves>
		<DomainExtraMove>
			<DomainType>DOMAIN_SEA</DomainType>
			<iExtraMoves>1</iExtraMoves>
		</DomainExtraMove>
	</DomainExtraMoves>
</Abilities>
```

## 宗教

### TraitInfo/iReligionSpreadChange, iCorporationSpreadChange

- 値: int（%）。
- 宣教師が宗教を広める確率と、幹部が企業を広める確率に足します。元のゲームの確率（ユニットの `ReligionSpreads`・`CorporationSpreads`、他チームの都市では半分、宗教や企業が少ない都市ほど高い）を先に計算し、そこに足すので、100 なら必ず成功します。
- 企業を広げる費用は元のゲームのままです。都市から都市への宗教の自然な伝播には影響しません。確率は画面に出ません（元のゲームと同じ）。
- 説明文は、100 以上なら「必ず成功する」、それ以外は変化量を表示します。

### TraitInfo/bNoCorporationCompetition（v3）

- 値: boolean。既定は偽。
- 元のゲームでは、前提の資源を 1 つでも共有する企業は競合し、同じ都市に共存できません。このタグがあると、そのプレイヤーの都市では競合しません。同じ都市に何社でも置け、本社も同じ都市に集められます。それぞれの企業が、同じ資源を満額で数えます。
- 効くのは、志向を持つプレイヤーの**都市**です。ほかの文明の重役が進出してくるときにも効きます。志向を持つプレイヤーが他国の都市に進出するときは、元のとおり競合します。
- 維持費は 1 社ごとに掛かります。競合する企業がある都市への進出費用の割り増しはなくなります。
- 都市の持ち主が変わっても、志向を失っても、共存している企業はそのまま残ります。そのあと競合する企業が新しく入ると、元のとおり追い出されます。
- Python: `CvTraitInfo.isNoCorporationCompetition()`。

```xml
<bNoCorporationCompetition>1</bNoCorporationCompetition>
```

### TraitInfo/bClaimLastReligion, PyOnLastReligionClaimed

- 値: `bClaimLastReligion` は boolean。`PyOnLastReligionClaimed` は Python の式（フック）。
- 対象は、技術で創始される宗教のうち、枠がまだ空いていて、その技術をどのチームもまだ持っていないものです。ほかのチームが宗教を創始して、残りが**1 つ**になると、志向を持つプレイヤーはその技術を無料で得て、その宗教を創始します。創始は通常どおり行われ（聖都・無料の宣教師・`PyOnReligionFounded`）、そのあとで `PyOnLastReligionClaimed` が呼ばれます。
- **割り込み:** 残りが 2 つのとき、ほかのチームがそのうち 1 つの技術を最初に得ると、志向の持ち主が先に取るかどうかを判定します。第三のチーム（そのチームでも志向の持ち主のチームでもない）のプレイヤーがもう 1 つの宗教の技術を研究中で、1 ターン以内に終わりそうで（`getResearchTurnsLeft` が 1 で研究力が正）、いま得た技術の基本研究コストのほうが高いときは、志向の持ち主がその宗教を先に取ります。技術を得たチームは技術だけを得て、宗教は得ません。もう 1 つの宗教は、研究した文明が通常どおり創始します。研究コストが同じか低ければ割り込みは起きず、通常どおり創始されたあとに、持ち主が最後の 1 つを取ります。この予測は外れることがあり（技術の交換・偉人による研究・研究の変更）、そのときは割り込みが起きないか、持ち主が 1 つ取ったあとに残りがもう 1 つだけになります。
- 技術は、そのチームの「最初の発見」ボーナスのあとに与えられるので、志向の持ち主は 2 番目に得ることになります。
- 残った宗教を持ち主自身のチームが創始したときは何も起きません。複数のプレイヤーが志向を持つときは、プレイヤー番号が最も小さい 1 人だけです。都市のないプレイヤーと蛮族は除きます。
- ゲームオプション「宗教を選ぶ」では、枠（技術）を数え、創始される宗教は AI が選ぶ方法で決まります（人間にもポップアップは出ません）。ゲームの初期化前と WorldBuilder では何も起きません。
- フックで使える名前は `pPlayer`・`eTrait`・`pCity`（聖都）・`eReligion` です。フックの説明文は自動では出ないので、`Help` に書きます。
- 例（聖都に偉大な預言者が現れる。偉人の誕生としては数えないので、次の偉人のポイントは増えません）:

```xml
<bClaimLastReligion>1</bClaimLastReligion>
<PyOnLastReligionClaimed>createUnits(pPlayer, 'UNITCLASS_PROPHET', 1, pCity.plot())</PyOnLastReligionClaimed>
```

## ユニット・建物・生産

### TraitInfo/UniqueUnits, UniqueBuildings

- 値: `<UniqueUnit>`（`<UnitClassType>`・`<UnitType>`）と `<UniqueBuilding>`（`<BuildingClassType>`・`<BuildingType>`）のリスト。文明の XML と同じく、クラスごとに書きます。
- 志向の固有ユニット・固有建物です。ユニットはそのクラスに属している必要があります（違うとゲーム開始時にエラーになります）。
- **志向は文明の固有のものより優先されます。** 複数の志向が同じクラスを持つときは、XML の順で最初のものを使います。偉人・偉大な将軍も固有にできます。
- プレイヤーが知る範囲のどこでも働きます（Python の `CyPlayer` に同名の関数があります）。文明のペディアのページのように文明ごとに表示するものは、文明の XML のままです。
- ゲーム中に志向を得たときは、そのあとの生産から固有のものに変わります。すでにあるユニットと建物はそのままで、生産キューにあった古いものは続けられません。
- 元のゲームの偉大な将軍は `iLeaderExperience` などを持つすべてのユニットからランダムに選ばれますが、プレイヤーのユニットに変換されるように直してあります（文明の固有の偉大な将軍も働きます）。
- 志向の説明文に、それぞれ 1 行出ます。ユニット・建物の説明文には志向の名前が出ます。
- 変わらないもの: Mod に入れていない BtS の Python ファイル（`CvAdvisorUtils`・`CvRandomEventInterface`・`CvTechSplashScreen`）と、捕獲したユニット（`getCaptureUnitType`）は、文明の XML を使います。

```xml
<UniqueUnits>
	<UniqueUnit>
		<UnitClassType>UNITCLASS_SWORDSMAN</UnitClassType>
		<UnitType>UNIT_EXAMPLE_SWORDSMAN</UnitType>
	</UniqueUnit>
</UniqueUnits>
```

### TraitInfo/NoObsolescence

陳腐化を止めるノードです。

| タグ | 値 | 意味 |
|---|---|---|
| `bAllBuildings` | boolean | どの建物も陳腐化しない。 |
| `BuildingClasses` | `<BuildingClassType>` のリスト | これらのクラスの建物は陳腐化しない（固有建物も）。 |
| `SpecialBuildings` | `<SpecialBuildingType>` のリスト | 特別建物で同じことをする。修道院は宗教ごとに建物クラスが違うので、`SPECIALBUILDING_MONASTERY` と書く。 |
| `bAllBonuses` | boolean | どの資源も陳腐化しない。 |
| `Bonuses` | `<BonusType>` のリスト | これらの資源は陳腐化しない。 |

- **建物:** 志向を持つプレイヤーの都市では、その建物は陳腐化しません。建物の `ObsoleteTech` も、特別建物の `ObsoleteTech` も無視されます。陳腐化しない建物は、その技術のあとでも建てられます。陳腐化はチーム単位ですが、効果が残るのは志向を持つメンバーの都市だけです。ゲーム中は、志向で無視される建物には建物の「X で陳腐化」も技術の「X を陳腐化する」も出ません（ペディアは常に出します）。資源（`TechObsolete`。元のゲームのデータでは使われていません）とイベント（`ObsoleteTechs`）は対象外です。
- **新しいゲームで確かめてください:** 既存のセーブで志向を与えると、すでに陳腐化で消えた効果は戻らず、その建物が壊れたときの値もずれます。
- **資源:** 元のゲームで陳腐化する資源は、毛皮（プラスチック）・象牙（産業主義）・鯨（内燃機関）です。陳腐化はチーム単位なので、チームの生存プレイヤーのだれかが志向を持っていれば、チーム全体で陳腐化しません。ゲーム中に志向を得る・失うと、そのチームのタイルの資源が数え直されます。交易は元のゲームと同じで、受け取る側で陳腐化している資源は取引できません。
- 説明文に「建物は陳腐化しない」または「陳腐化しない: 城、大図書館、修道院」（リンク）と出ます。資源も同様です。

```xml
<NoObsolescence>
	<BuildingClasses>
		<BuildingClassType>BUILDINGCLASS_CASTLE</BuildingClassType>
	</BuildingClasses>
	<SpecialBuildings>
		<SpecialBuildingType>SPECIALBUILDING_MONASTERY</SpecialBuildingType>
	</SpecialBuildings>
	<Bonuses>
		<BonusType>BONUS_IVORY</BonusType>
	</Bonuses>
</NoObsolescence>
```

### TraitInfo/iMaxNationalWondersPerCity, iMaxNationalWondersPerCityForOCC

- 値: int。
- 1 つの都市が建てられる国家遺産の最大数です。志向を持つプレイヤーでは、`GlobalDefines.xml` の `MAX_NATIONAL_WONDERS_PER_CITY`（通常 2）と `MAX_NATIONAL_WONDERS_PER_CITY_FOR_OCC`（1 都市チャレンジの人間プレイヤー用。通常 5）を**置き換えます**（define より小さい値も有効です）。
- `-1` は無制限、`0`（既定）は未設定で define を使います。複数の志向があるときは、最も緩いものを使います（`-1` が最優先、なければ最大値）。
- ゲーム中に志向が変わると、すぐ反映されます。上限を下げても、すでに建てた国家遺産は消えません。
- Python: `CyPlayer.getMaxNationalWondersPerCity()`。

### TraitInfo/Hurrys

- 値: `<Hurry>` のリスト。省略可。
- 急使の種類を開放し、その内容を変えます。各項目は `<HurryType>` と、次の省略可のタグを持ちます。

| タグ | 意味 |
|---|---|
| `bUnitsOnly` | ユニットだけ。 |
| `bBuildingsOnly` | 建物だけ（すべての種類）。 |
| `bWondersOnly` | 遺産だけ（世界・チーム・国家）。 |
| `bWorldWondersOnly` | 世界遺産だけ。 |
| `bNationalWondersOnly` | 国家遺産だけ。 |
| `iCostModifier` | その急使の費用（%）。 |
| `bIgnoreCostModifier` | 遺産などの追加費用（`iHurryCostModifier`）を無視する。割引は残る。 |
| `iExperience` | この方法で急使したユニットの経験値（そのほかには効果なし。エラーにもならない）。 |

- 対象を決める 5 つのタグがどれも書かれていないときは、ユニットとすべての建物が対象です。複数書いたときは、どれかに当てはまればよい扱いです。
- 対象に合う項目があれば、社会制度なしでその急使を使えます。費用・追加費用の無視・経験値は、社会制度が開放した急使にも働きます。
- 費用は急使の種類を渡して適用するので、人口による急使でも生産力が完成まで足されます（AI の見積もりの一部は種類を渡しません）。
- 経験値は、急使した都市で次に完成する同じ種類のユニットに与えられます。
- 説明文に、たとえば「社会制度なしで金による急使ができる（ユニット）: 費用 -25%、急使したユニットの経験値 +3」と出ます。
- Python: `CvTraitInfo.getNumHurrys()`・`getHurryType(i)`・`getHurryCostModifier(i)`・`getHurryExperience(i)`、`CyPlayer.isTraitHurry(eHurry, eUnit, eBuilding)`・`getTraitHurryCostModifier(eHurry, eUnit, eBuilding)`・`getTraitHurryExperience(eHurry, eUnit)`。

```xml
<Hurrys>
	<Hurry>
		<HurryType>HURRY_GOLD</HurryType>
		<bUnitsOnly>1</bUnitsOnly>
		<iCostModifier>-25</iCostModifier>
		<iExperience>3</iExperience>
	</Hurry>
</Hurrys>
```

### TraitInfo/FoodProduction（`CivicInfo` にも同名タグ、v3）

- 値: 次のフラグを中に書くノード。省略可。いくつ書いてもよく、どれかに当てはまればよい扱いです。`Hurry` の `bUnitsOnly` などは対象を絞りますが、こちらのフラグは対象を足します（何も書かなければ効果はありません）。

| タグ | 余った食料を使って作るもの |
|---|---|
| `bUnits` | すべてのユニット。 |
| `bBuildings` | すべての建物（遺産も入る）。 |
| `bWorldWonders` | 世界遺産。 |
| `bNationalWonders` | 国家遺産。 |
| `bProjects` | プロジェクト。 |

- 都市が対象のものを作っている間、余った食料も生産に加わります。元のゲームの開拓者や労働者と同じ仕組みです。食料 1 つが生産力 1 になり、生産の % は食料の分には掛かりません。その間、都市は成長しません（貯めた食料は減りません）。
- 軍事ユニットだけでよければ、元のゲームの `bMilitaryFoodProduction` を使います。
- 完成までのターン数の表示、市民の自動の割り当て、AI の見積もりにも、食料が入ります。
- `bUnits` や `bBuildings` を付けると、都市は何かを作っている間ずっと成長しません。世界遺産などに絞ると、「どこで、いつ建てるか」を選ぶ能力になります。
- そのつど判定します。志向を得る・失う、社会制度を変えると、すぐに切り替わります。
- AI の都市は、人口 4 未満でまだ育つうちは、食料を使う建物やプロジェクトを始めません。軍事ユニットなどは、平和で、守備のユニットがいて、ほかに建てるものがあるときだけ後回しにします。AI は、社会制度のこのタグを価値に数えません（`iAIWeight` で足せます）。
- 説明文に、たとえば「余った食料も世界遺産の生産力になる（その間、都市は成長しない）」と出ます。
- Python: `CvTraitInfo`・`CvCivicInfo` の `isFoodProductionUnits()`・`isFoodProductionBuildings()`・`isFoodProductionWorldWonders()`・`isFoodProductionNationalWonders()`・`isFoodProductionProjects()`、`CyCity.isBuildingFoodProduction(iBuilding)`・`isProjectFoodProduction(iProject)`。

```xml
<FoodProduction>
	<bWorldWonders>1</bWorldWonders>
	<bProjects>1</bProjects>
</FoodProduction>
```

### TraitInfo/LockedImprovements

- 値: `<ImprovementType>` のリスト。省略可。
- プレイヤーのタイルでは、これらの改善をほかの改善に置き換えられません（同じチームの労働者を含め、だれがやっても）。道路と、地形の特徴を取り除くだけの作業は許されます。
- 持ち主のユニットは、その改善のあるタイルを略奪できません（道路も略奪できません）。ほかのプレイヤーによる略奪は元のゲームと同じで、略奪されたあとはほかの改善を建てられます。
- 社会制度が `FreeTraits` で志向を与えているときは、社会制度を外すとロックも終わります。
- 説明文に「ほかの改善に変更できず、自分で略奪もできない改善: 工房」と出ます。
- Python: `CvTraitInfo.isLockedImprovement(eImprovement)`、`CyPlayer.isLockedImprovement(eImprovement)`。

```xml
<LockedImprovements>
	<ImprovementType>IMPROVEMENT_WORKSHOP</ImprovementType>
</LockedImprovements>
```

## ランダムイベント

### TraitInfo/Events

7 つのタグを持つノードです。

| タグ | 値 | 意味 |
|---|---|---|
| `bIgnore` | boolean | ランダムイベントのウィンドウに「このイベントを無視する」という選択肢が加わる。選べる選択肢がなく、ウィンドウが出ないイベントには加わらない。イベントの XML は変えず、良いイベントにも出る。`bNoIgnore` のトリガーには加わらない。 |
| `bAvoidBad` | boolean | 悪いイベント（いちばん良い選択肢でも AI の評価がマイナス）を、新しいイベントの抽選の前に候補から外す。代わりにほかのイベントが選ばれる。ウィンドウは出ず、発生率も下がらない。すぐ起きるトリガー（`iWeight` -1: クエストの完了、連続イベントの続き）と `bNoIgnore` のトリガーは外さない。効果を Python で書いたイベント（BtS の蛮族の来襲など）は、評価がマイナスにならないので外れない。 |
| `iChanceChange` | int | 毎ターンの新しいイベントの確率に足す（時代の `iEventChancePerTurn`。100 分の 1 の単位で、古代 1 から未来 10）。100 以上なら毎ターン判定を通る（そのうえで、起きうるトリガーから重みで 1 つが選ばれる）。最初の 20 ターン（`FIRST_EVENT_DELAY_TURNS`）は、それでもイベントが起きない。 |
| `bNoFirstDelay` | boolean | 最初の 20 ターンの待ち時間をなくす。ゲーム開始直後からイベントを判定する。 |
| `iChancePercent` | int | 新しいイベントの確率（時代の値 + `iChanceChange`）に掛ける %。200 で 3 倍（古代 1% → 3%、未来 10% → 30%）。`iChanceChange` と違い、どの時代でも同じ倍率になる。 |
| `IgnoreButton` | テキストキー | `bIgnore` の選択肢の文言（元は「このイベントを無視する（何も起きない）」）。色はテキストに書く。複数の志向にあれば XML で先の志向のもの。 |
| `IgnoreMessages` | `<IgnoreMessage>` のリスト（テキストキー） | イベントを無視したときに、小さなウィンドウで出す文言。持っている志向すべての文言から 1 つをランダムに選ぶ。 |

- **無視:** 選択肢の効果は何も適用されず、トリガーは、選択肢を選んだときと同じく起きたものとして数えます（繰り返さないトリガーは二度と来ない。世界・チームのトリガーはほかのプレイヤーにも数えられる。世界ニュースは出ない。トリガーの `PythonCallback` は呼ばれる。ただし BtS のトリガーにはない）。
- 無視できないもの: クエスト（無視は辞退を意味する。報酬のウィンドウで選ぶと報酬を失う）、前の選択で予約された後続のイベント（`AdditionalEvent` のカウントダウン。ウィンドウなしで適用される）、他国の選択による効果。
- マルチプレイでは同期されます。AI は、いちばん良い選択肢でも評価がマイナスのときに無視します。
- `IgnoreMessages` のウィンドウは、無視したプレイヤーのコンピューターだけに出ます（表示だけなので同期しません）。AI が無視したときは出ません。
- 説明文にそれぞれ 1 行出ます（`bNoFirstDelay` は `FIRST_EVENT_DELAY_TURNS` の値を表示）。`IgnoreButton` と `IgnoreMessages` は出ません。
- Python: `CvTraitInfo.isIgnoreEvents()`・`isAvoidBadEvents()`・`getEventChanceChange()`・`isNoFirstEventDelay()`・`getEventChancePercent()`・`getIgnoreEventButton()`・`getNumIgnoreEventMessages()`・`getIgnoreEventMessage(i)`、`CyPlayer.isIgnoreEvents()`・`getEventChanceChange()`・`isNoFirstEventDelay()`・`getEventChancePercent()`・`ignoreEvent(iEventTriggeredId)`（マルチプレイでは全員のコンピュータで呼ぶ）。

```xml
<Events>
	<bIgnore>1</bIgnore>
	<iChanceChange>10</iChanceChange>
	<bNoFirstDelay>1</bNoFirstDelay>
	<iChancePercent>200</iChancePercent>
	<IgnoreButton>TXT_KEY_MY_IGNORE_EVENT</IgnoreButton>
	<IgnoreMessages>
		<IgnoreMessage>TXT_KEY_MY_IGNORE_EVENT_MESSAGE_1</IgnoreMessage>
		<IgnoreMessage>TXT_KEY_MY_IGNORE_EVENT_MESSAGE_2</IgnoreMessage>
	</IgnoreMessages>
</Events>
```

## そのほか

### TraitInfo/iInflationModifier

- 値: int（%）。
- インフレ率の補正です。志向の合計を補正に足します（イベントの `iInflationModifier` と同様）。-50 で半分、-100 でインフレなし。AI の難易度の `iAIInflationPercent` に足されます。
- そのつど計算するので、既存のセーブでも、志向を得た・失ったターンから効きます。
- Python: `CvTraitInfo.getInflationModifier()`（プレイヤーのインフレ率は元のゲームの `CyPlayer.calculateInflationRate()`）。

### TraitInfo/iAttitudeChange

- 値: int。ほかのプレイヤー（AI）のこのプレイヤーに対する態度が +N されます。外交画面の態度の一覧に「志向による印象」の行が出ます。

### TraitInfo/bGraphicalOnly（v2）

- 値: boolean。`Help` のすぐ後に書きます。
- シヴィロペディアの志向の一覧に出しません。効果は変わりません。
- どの指導者も文明も持たない志向を、XML に残したまま隠すのに使います。元のゲームの Info に共通のタグで、v2 で志向にも書けるようになりました。
