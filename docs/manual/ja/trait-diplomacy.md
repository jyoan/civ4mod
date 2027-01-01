# 志向のタグ: 外交

この Mod が `CIV4TraitInfos.xml` の `TraitInfo` に追加したタグのうち、AI の態度・ほかの文明の情報・接触前の諜報・属国・取引・ユニットの貸与・不可侵条約と開戦・バチカン宮殿や国連の決議に関するものです（スキーマは `CIV4CivilizationsSchema.xml`）。タグはすべて省略でき、書かなければ 0・false・空のリストになります。タグはスキーマの順に書きます。志向の章に共通のルール（すべての志向の値が合計される）は `trait-economy.md` と同じです。

外交に関するほかのタグは別の章にあります。`iAttitudeChange` と `PeaceAnger` は `trait-rules.md`、`Reveal/Bonuses` は `trait-territory.md`、取引の能力（`bTechTrading` など）は `trait-rules.md` のノード `Abilities`、スパイは `espionage.md` です。

## ほかの文明の情報

### TraitInfo/Reveal

ほかの文明の内情を、指導者名（メイン画面の右下）と指導者の顔（外交画面・外交顧問）のツールチップに出す、3 つのタグを持つノードです。プレイヤーの志向のどれかが持っていれば有効です（このノードの `Bonuses` は `trait-territory.md` にあります）。

| タグ | 意味 |
|---|---|
| `bWonderProduction` | 相手の都市が建造中の世界遺産を表示する。 |
| `bWarPlans` | 相手の戦争計画を表示する（AI のみ）。 |
| `bHiddenAttitude` | 元のゲームが隠している AI の態度の内訳を表示する。 |

**`bWonderProduction`**

- 相手の都市のうち、生産の先頭が世界遺産の都市ごとに、ツールチップに「建造中「ピラミッド」：「都市名」」と出ます。こちらの地図でその都市が未確認なら、都市名は「？？？」です。
- 人間の相手にも出ます。
- **アナウンス:** 志向を持つ人間のプレイヤー（相手のチームと接触済み）に、文明名を付けたメッセージが出ます。例「モンゴル：建造中「ピラミッド」：「？？？」」。都市が見えていれば、矢印でその場所を示します。都市のターンの終わりに、生産の先頭の世界遺産が前回の判定から変わっていたときに出ます。別の遺産に切り替えたとき、切り替えて戻ったときにも出ます。セーブを読み込んだ直後には出ません。

**`bWarPlans`**

- 相手のチームが戦争計画（準備中・自分から始めた戦争・応戦のすべて）を持っていれば、ツールチップに「戦争計画「文明名」・「都市名」」と出ます。計画が複数あれば、AI がいちばん狙っているものを出します。
- 都市は、狙われたチームの全都市のうち、AI にとって標的としての価値が最も高いものです。文明名はその都市の持ち主（都市がなければチームのリーダー）です。未接触の文明と未確認の都市は「？？？」です。
- AI の文明の行は、見ている側が操作中のプレイヤーのときだけ出ます（外交顧問の AI 同士の関係には出ません）。人間の文明では同じツールチップに出ます。
- **アナウンス:** 志向を持つ人間のプレイヤーに、AI のチームが計画なしから新しい計画を持ったときにメッセージが出ます（準備中・戦争・応戦のどれでも。準備中から総力戦への切り替えでは出ません）。都市はチームのリーダーから見て選びます。

**`bHiddenAttitude`**

- 元のゲームのツールチップに出ない AI の態度の補正も、ほかの補正と同じく緑（プラス）・赤（マイナス）の行で出します。操作中のプレイヤーの志向で決まるので、外交顧問での AI 同士の態度にも出ます。
- 項目: 指導者の性格（`iBaseAttitude`）、難易度（相手の難易度の `iAttitudeChange`）、和平への姿勢の近さ（AI 同士だけ）、好戦性への敬意（AI 同士だけ）、チームの人数の差、順位の差（`iWorseRankDifferenceAttitudeChange`・`iBetterRankDifferenceAttitudeChange`）、ともに下位（+1）、戦争での劣勢（`iLostWarAttitudeChange`）。
- 表示される行の合計が態度の値になります（-100〜100 に収める前）。

- 同じ情報を、諜報ポイントが足りる相手の分だけ見せるには、パッシブの諜報任務を使います（`espionage.md` の `bSeeWonderProduction` など）。
- 説明文には、タグごとに 1 行出ます。
- Python: `CyPlayer.isRevealWonderProduction()`・`isRevealWarPlans()`・`isRevealHiddenAttitude()`、`CvTraitInfo` にも同名。

```xml
<Reveal>
	<bWonderProduction>1</bWonderProduction>
	<bWarPlans>1</bWarPlans>
	<bHiddenAttitude>1</bHiddenAttitude>
</Reveal>
```

## 諜報

### TraitInfo/bStockEspionageBeforeContact

- 値: boolean。v2 で追加しました。
- ほかの文明と接触する前に出た諜報ポイント（宮殿・建物、志向の `ExplorationRewards`）を貯めておきます。最初の接触の次のターンに、出会った文明に対するポイントとして、いつもの比重で分けます。元のゲームでは、接触前の分は失われます。
- 会った文明がすべて滅びると、次の接触まで、また貯めます。
- 諜報のスライダーは、元のゲームと同じで、接触するまで動かせません。
- 金と研究は、元のゲームでも、接触や都市の前に失われることはありません。
- 人間には、貯めた分を使えるようになったときにメッセージが出ます。志向の説明文に 1 行出ます。
- Python: `CvTraitInfo.isStockEspionageBeforeContact()`、貯めている量は `CyPlayer.getStockedEspionage()`。

## AI の態度

### TraitInfo/iDenounceAttitudeChange

- 値: int。
- この志向を持つプレイヤーに宣戦したチームのプレイヤーへの、ほかのプレイヤー（AI）の態度が、この値だけ変わります（負の値で下がる）。その戦争が続く間だけ効きます（講和で消える。記憶ではありません）。
- 数えないもの: 志向を持つプレイヤーのチーム自身（元のゲームに「宣戦された」の記憶があるため）、宣戦したチーム自身、志向を持つチームと出会っていないチーム。
- 複数のチームに宣戦していれば、その分を合計します。
- 態度の内訳に「-2: 宣戦した戦争への非難」と出ます。
- Python: `CvTraitInfo.getDenounceAttitudeChange()`、`CyPlayer.getDenounceAttitudeChange()`。
- **宣戦した側の記録:** チームごとに「今の戦争を自分が宣戦したか」を記録します。防衛協定で参戦したチームは、宣戦した側にしません（そこから続けて起きる参戦も同じ）。宣戦した側の属国が付き合って宣戦した場合は、属国も宣戦した側です。宣戦された側の属国・宗主国に宣戦した場合も、宣戦した側です。戦争中に加わったチーム（永久同盟の合流、属国になった・属国を得た）は、加わった先のチームの記録を写します。ゲーム開始時からの戦争（蛮族・シナリオ）は、どちらも宣戦した側ではありません。Python: `CyTeam.isWarDeclaredOn(eTeam)`・`isAtDefensiveWar()`（自分のチームに宣戦した、蛮族・小文明以外のチームと交戦中。`ConditionalFreeTraits` の `bDefensiveWar` と同じ）。

### TraitInfo/Liberation

- 値: `iGreatGenerals` と `iAttitudeChange`（どちらも省略可）を持つノード。
- 征服した都市を解放したときの見返りです。解放は元のゲームのもので、外交画面で都市を解放先の文明に渡す（取引の「解放」）か、都市を占領したときのポップアップで解放を選びます。
- 対象は、今の持ち主が征服で得た都市だけです。取引・贈与・文化による寝返りで得た都市は入りません。解放された都市は取引で渡るので、取り返して解放し直しても何も起きません（同じ都市で何度も得られません）。このタグを足す前のセーブの都市は、征服で得たものでも入りません。
- `iGreatGenerals`: 解放した側の首都に、この数の大将軍が生まれます。ユニットは、指導者の昇進を持つ最初のユニットの、その文明のユニットです（固有の大将軍に置き換わる文明ではそれ）。無償で、次の大将軍の閾値は上がりません。首都がなければ生まれません。
- `iAttitudeChange`: 都市を受け取った文明の、解放した側への態度が、1 都市ごとにこの値だけずっと上がります（減りません）。態度の内訳に「我々の都市を解放してくれた」と出ます。元のゲームの「都市を解放してくれた」の記憶（少しずつ減る）は、これとは別に付きます。
- 複数の志向の値は足されます。AI は解放をあまり行わないので、主に人間のプレイヤー向けです。
- 説明文に、それぞれ 1 行出ます。
- Python: `CyPlayer.getLiberationAttitude(ePlayer)`、`CyCity.isAcquiredByConquest()`、`CvTraitInfo.getLiberationGreatGenerals()`・`getLiberationAttitudeChange()`。

```xml
<Liberation>
	<iGreatGenerals>1</iGreatGenerals>
	<iAttitudeChange>2</iAttitudeChange>
</Liberation>
```

## 取引

### TraitInfo/Deals

- 値: 5 つの省略可のタグを持つノード。AI との取引の条件です。複数の志向の値は足されます（`bBuyCities` と `bReexport` はどれかが持っていれば有効）。AI 同士の取引には効きません（志向を持つプレイヤーが AI でも、ほかの AI がそのプレイヤーと取引するときには効きます）。

| タグ | 値 | 意味 |
|---|---|---|
| `bBuyCities` | boolean | 平時でも AI がこのプレイヤーに都市を売る（元の AI は、戦争を終える取引でしか都市を出さない）。 |
| `iCityValueModifier` | int（%） | このプレイヤーが取引で受け取る都市の値段（-50 で半額）。戦争を終える取引で都市を要求するときにも効く。このプレイヤーが AI に都市を渡すときは変わらない。 |
| `iGoldLimitModifier` | int（%） | AI がこのプレイヤーに 1 回の取引で出す金の上限（一括・毎ターンの両方）。指導者の `iMaxGoldTradePercent` などの後に掛ける。AI の所持金・研究の蓄え・収入による上限はそのまま。 |
| `iGoldValueModifier` | int（%） | このプレイヤーが出す金（一括・毎ターン）を AI が評価する価値。元のゲームでは金 1 が価値 2（財政難なら 3）。50 なら AI が求める金は 2/3 になる。取引の評価・AI の逆提案・AI からの技術取引の提案で使われる。 |
| `bReexport`（v3） | boolean | 取引で輸入した資源を、ほかの文明に輸出できる（元のゲームでは、自分で産んだ資源だけ）。 |

- **`bBuyCities`:** 首都・属国・「都市の排除」のゲームオプションの制限は元のままです。AI は都市の値段（下記）と釣り合えば売ります。元の外交画面は、平時の人間と AI の取引で、都市を都市としか組み合わせられません。どちらかのプレイヤーが `bBuyCities` を持つときは、都市を毎ターンでない品物（金・技術など）と同じ取引に載せられます（毎ターンの品物とは元のとおり組み合わせられません）。都市の重要さ（聖都・遺産）は値段に入りません（元の式のまま）。
- **`bReexport`:** 1 つの輸入は 1 回しか使えません。輸出すると、自国ではその資源を使えなくなります。輸入の取引が消えて足りなくなると、輸出の取引も消えます。
- **画面の値段:** 外交画面で AI の都市にカーソルを乗せると「値段の目安: [金]N（価値 V）」と出ます（志向に関係なく、相手が AI の都市すべて）。V は受け取る側から見た価値で、N は V を AI がこちらの金につける価値で割って切り上げた額です。平時は金 N だけで取引が成立します。戦争中は戦争を終える価値が加わるので、目安になりません。
- Python: `CyPlayer.isBuyCities()`・`getDealCityValueModifier()`・`getDealGoldLimitModifier()`・`getDealGoldValueModifier()`・`isReexport()`。

```xml
<Deals>
	<bBuyCities>1</bBuyCities>
	<iCityValueModifier>-50</iCityValueModifier>
	<iGoldValueModifier>50</iGoldValueModifier>
</Deals>
```

### TraitInfo/LendLease

- 値: 7 つの省略可のタグを持つノード。レンドリース: 自国の都市にいるユニットを、平和な文明の首都に送って、その文明のものにします。複数の志向の値は足されます（`bLendLease`・`bOpenBordersOnly`・`bMilitaryOnly` はどれかが持っていれば有効）。AI は、戦争も戦争の準備もしていないとき、守備に余る軍事の陸上ユニットを、相互通行条約を結んで戦争中の友好的な文明へ、1 ターンに 1 体送ります。大量に送って相手を財政難にすることは防いでいません。

| タグ | 値 | 意味 |
|---|---|---|
| `bLendLease` | boolean | 自国の都市にいるユニットに、行動ボタン「レンドリース」が出る（絵は「贈る」と同じ）。都市の外では出ない。 |
| `iResearchPercent` | int（%） | 送ったユニット（積み荷を含む）の生産コストの合計のこの割合を、研究として得る。 |
| `iGoldPercent` | int（%） | 同じく、金として得る。 |
| `iAttitudeChange` | int | 1 回送るごと（何体でも 1 回）に、相手の、こちらへの態度のうち「取引」の分が、ちょうどこの値だけ上がる。 |
| `iAttitudeLimit` | int | `iAttitudeChange` で上げる上限。省略（0）か 5 以上なら 4（元のゲームの上限）。 |
| `bOpenBordersOnly` | boolean | 相互通行条約を結んだ文明にだけ送れる。チームメイトと自分の属国には条約なしで送れる（自分の宗主国には条約が要る）。省略したら条約は要らない。 |
| `bMilitaryOnly` | boolean | 軍事ユニットだけを送れる。軍事かどうかはユニットの `bMilitaryProduction`（軍事ユニットの生産の補正と同じ判定）で、開拓者・労働者・スパイ・幹部・宣教師・偉人などは非軍事、作業船は軍事。省略したら非軍事ユニットも送れる。 |

- **ボタン:** 送れる文明が 1 つもなければ無効になります。押すと送り先を選ぶポップアップが出ます。一覧に出る文明は、生きていて、出会っていて、戦争中でなく、首都がある文明です（チームメイト・属国も含み、蛮族は含みません）。各ボタンには、指導者名（と文明名）、その文明が戦争中の相手（こちらが出会っている文明）、態度（AI だけ）、研究と金の見込みが出ます。一部のユニットだけ送れるときは、ボタンに「N 体中 M 体」と出ます。1 体も送れない文明は、本文に灰色の文字で理由と一緒に並びます（最初に送れなかったユニットの理由）。
- **ユニットごとの条件:** 自国の都市にいる。企業の幹部でない。艦船は、相手の首都が沿岸（`MIN_WATER_SIZE_FOR_OCEAN` 以上の水域に接する）。相手のユニットクラスの数の上限（チーム・プレイヤー）に達していない。相手の AI が受け取る（財政難の AI は、必要な労働者・作業船・宣教師しか受け取らない）。`bOpenBordersOnly` のときは相互通行条約、`bMilitaryOnly` のときは軍事ユニットであること。条約のない文明も一覧に出て、灰色の文字で理由と一緒に並びます。
- **送ったあと:** 選択中のユニットを（移動の命令と同じく）1 つのグループにまとめて送ります。送るのは、そのグループのユニットとその積み荷のうち、条件を満たすものです。ユニットは相手の首都に現れます。積み荷は降ろした状態で現れ、送れない積み荷は元の都市に降ろされます。経験値・昇進・ダメージ・残りの移動力は引き継ぎます。UnitAI はそのユニットの既定の UnitAI になります（元の「贈る」は贈った側の UnitAI を引き継ぎます）。Python のイベント `unitGifted` はユニットごとに出ます。ユニットの `PyOnCreated` / `PyOnDeath` は呼ばれません。元の「贈る」が足す「援助してくれた」の値（生産コストの 1/5）は足しません（`iAttitudeChange` で決めます）。
- **`iResearchPercent`・`iGoldPercent`:** 生産コストは贈る側のもの（ゲーム速度・時代などの補正込み）で、送る前にまとめて計算し、合計に 1 回だけ割合を掛けます。研究は研究中の技術に入り、研究中の技術がなければ繰り越しに入ります。
- **`iAttitudeChange`:** 元のゲームの「取引」の態度は、(援助の値 + 貿易の値の差) / ((出会ってからのターン数 + 1) × 5) で 0〜4 です。普通の取引で上がった分と上限を共有します。値は減りませんが、割る数が毎ターン増えるので、時間とともに薄れます（元のゲームどおり）。元のゲームどおり、受け取った文明と戦争中の文明からの態度が下がることがあります。
- Python: `CyPlayer.isLendLease()`・`getLendLeaseResearchPercent()`・`getLendLeaseGoldPercent()`・`getLendLeaseAttitudeChange()`・`getLendLeaseAttitudeLimit()`・`isLendLeaseOpenBordersOnly()`・`isLendLeaseMilitaryOnly()`・`canLendLeaseTo(ePlayer)`、`CommandTypes.COMMAND_LEND_LEASE`。

```xml
<LendLease>
	<bLendLease>1</bLendLease>
	<iResearchPercent>25</iResearchPercent>
	<iGoldPercent>25</iGoldPercent>
	<iAttitudeChange>1</iAttitudeChange>
</LendLease>
```

## 属国

### TraitInfo/bHumanCanBeVassal

- 値: boolean。
- 人間のプレイヤーが、AI のプレイヤーの属国（平和的な属国・降伏）になれます。元のゲームは、人間を人間の属国にしかしません（属国になる側のプレイヤーの志向を見ます）。
- AI の宗主国は、AI 同士のときと同じく、属国の戦争・和平を引き受けられるときだけ受け入れます。それ以外は贈り物と同じく受け入れます。属国の側は人間なので、その側の判定は素通りです。
- 属国になったあとは、元のゲームの人間どうしの属国と同じです。宗主国の戦争に加わり、単独で宣戦・和平できず、平和的な属国は `PEACE_TREATY_LENGTH` ターン後に解消でき、降伏は属国の反乱の条件を満たすと解消でき、宗主国は解消できません。
- AI の側から人間に属国化・降伏を求めることはありません。
- `ConditionalFreeTraits` の `bVassal` と組み合わせます。
- Python: `CyPlayer.isHumanCanBeVassal()`、`CvTraitInfo.isHumanCanBeVassal()`。

### TraitInfo/FoundingVassal

- 値: ノード（すべて省略可。ノードを書けば有効）。
- 最初の都市を建てると、AI の文明がその近くでゲームに参加し、永久同盟としてチームに加わります。`bVassalState` が 1 なら、チームではなく属国になります。

| タグ | 意味 |
|---|---|
| `CivilizationType` | 参加する文明。 |
| `LeaderType` | その指導者。 |
| `HandicapType` | この AI の難易度（下記）。 |
| `iRange` | 最初の都市からの距離（省略時 5、最小 1）。 |
| `CivilizationTypes` | 候補の文明のリスト。 |
| `bTechCostMember` | 1 にすると、参加した AI も研究コストのメンバー数の補正に数える。 |
| `bVassalState`（v3） | 1 にすると、参加した AI はチームに加わらず、自発的な属国になる（下記）。 |

- **発動:** 都市を建てる処理の最後（`PyOnCityFounded` と `CityFoundedUnits` の後）です。1 プレイヤーにつき 1 回だけです（都市をすべて失って建て直しても発動せず、何も起きなかったときも済みになります）。複数の志向が持つときは、番号の小さい志向を使います。蛮族と小さい文明は対象外です。上級スタートでは、最初の都市を置いた時点で発動します（都市を売り戻しても AI は残ります）。
- **プレイヤーの枠:** 一度も参加していない枠、次に滅んだプレイヤーの枠（チームも滅んでいるもの）の順です（植民地の分離と同じ）。空きがなければ何も起きません。
- **文明と指導者:** 組み合わせは自由です。すでに参加したプレイヤーが使っている、蛮族、`NONE`、省略のときは、自動で選びます。`CivilizationTypes` を書いたときは、`CivilizationType` が使えないか省略のとき、候補のうち使われていない文明からランダムに選びます（`bAIPlayable` は見ないので、選べない文明も候補にできます）。候補がすべて使われていれば自動です。説明文は「A, B のどれか（ランダム）」です。文明の自動は植民地の分離と同じで、自分以外の、未使用で AI がプレイできる文明から、`DerivativeCiv` を優先し、あとは乱数で選びます。指導者の自動は、未使用のものから乱数で、その文明の指導者を先に、次に予約された指導者以外の全指導者を選びます（ゲームオプション「どの指導者でも全文明を指導できる」でも文明の指導者を先に選ぶので、参加した文明は自分の指導者になります）。
- **予約された指導者:** `bPlayable` と `bAIPlayable` がどちらも 0 の文明にしかいない指導者です（参加する文明の指導者、蛮族の指導者）。ゲームオプション「どの指導者でも全文明を指導できる」でも、ほかの文明には付きません。ゲーム開始時にゲームが AI に付けたものは、未使用の指導者（その文明の指導者を優先）に替えます。人間が選んだものはそのままです。
- **場所:** 最初の都市から `iRange` タイル以内で、3 タイル以上（`iRange` が 3 未満ならその値以上）離れた、同じ大陸の陸地です。通行可能で、誰の領土でもなく、ユニットがおらず、部族集落がないタイルです。その中で、新しい AI の開始位置としての価値が最大のタイルを選びます（価値がどれも 0 なら最も近いタイル）。候補がなければ何も起きません（プレイヤーを足す前に調べます）。
- **参加の処理:** プレイヤーを足し（植民地の分離と同じ）、開始時の資金、開始位置を与え、チームに加え（永久同盟の合流と同じ。技術・地図・接触・戦争をチームで共有）、ユニットを与えます。
- **ユニット:** その難易度の AI がゲーム開始時に持つ初期ユニットすべてです。文明の初期ユニット × （時代の `iStartingUnitMultiplier` + `HandicapType` の `iAIStartingUnitMultiplier`）、防衛ユニット・労働者・探索ユニットをそれぞれ、時代の値 + 自分の難易度の値 + `HandicapType` の `iAI〜` 体です。種類はチームの技術で決まります。貴族・古代なら、開拓者 1 体と探索ユニット（戦士か斥候）1 体です。上級スタートのゲームでも、開始ポイントではなくユニットを出します。
- **AI の難易度:** AI 自身の難易度は標準（貴族）です。`HandicapType` を書くと、この AI の AI 補正（`iAITrainPercent`・`iAIGrowthPercent`・`iAIUnitCostPercent` など）は、ゲームの難易度ではなくその難易度のものになります。`NONE` または省略ならゲームの難易度で、ほかの AI と同じです（チーム単位の `iAIDeclareWarProb` はゲームの難易度のままです）。研究はチームで共有するので、研究コストには効きません。
- **チームへの影響:** 参加した AI は、研究コストのメンバー数の補正（`TECH_COST_EXTRA_TEAM_MEMBER_MODIFIER`）と、チームの難易度の平均（研究コストに使う）に数えません（参加した AI しか生きていなければ数えます）。`bTechCostMember` を 1 にすると、参加した AI も研究コストのメンバー数の補正に数えます（通常の永久同盟と同じ。チームの難易度の平均には今までどおり数えません）。チームの参加していないメンバーのだれかが、`bTechCostMember` が 1 の `FoundingVassal` を持つ志向を持てば、チームの参加した AI すべてを数えます。説明文に行が出ます。そのほかはチーム戦の仕様どおりです（AI の指導者の志向のうちチームで効くもの、諜報任務のコストがメンバー数倍になることなど）。
- **属国にする（`bVassalState`）:** 参加した AI は自分のチームのまま、植民地の独立と同じ規則の属国になります。技術・地図・研究は共有せず、AI は自分の文明の初期技術で始まります。国力の差では離れません。宗主国が AI のときは、20 ターン（`PEACE_TREATY_LENGTH` の 2 倍）たったあと、態度が指導者の `VassalRefuseAttitudeThreshold`（`CIV4LeaderHeadInfos.xml`）以下になると離れます。宗主国が人間のときは、態度が悪くても自分からは離れませんが、資源の貢物の要求を断って戦争になることがあります。どちらも、起きにくくするには `ATTITUDE_FURIOUS` を書きます。`bTechCostMember` は意味がありません。ゲームオプション「属国なし」のときと、自分がだれかの属国のときは、何も起きません。
- 参加した AI の志向に `FoundingVassal` があっても発動しません。ゲーム開始時の志向のフック（`PyOnGameStart`）は、参加した AI では呼ばれません。参加した AI の指導者が `TraitGain/RandomBasic` の志向を持てば、参加したときにすぐ基本志向を得ます（`iTurns` 0 で「1 つだけランダムに得て入れ替えない」。神聖ローマの諸侯用）。
- **メッセージ:** 「（文明）の（指導者）が（自分）と永久同盟を結び、ゲームに参加」を、そのチームを知るプレイヤーに出し、リプレイにも残します。
- Python: `CvTraitInfo.isFoundingVassal()`・`getFoundingVassalCivilization()`・`getFoundingVassalLeader()`・`getFoundingVassalHandicap()`・`getFoundingVassalRange()`・`getNumFoundingVassalCivilizations()`・`getFoundingVassalCivilizations(i)`・`isFoundingVassalTechCostMember()`・`isFoundingVassalState()`、`CyPlayer.getAIHandicapType()`・`isFoundingVassal()`。

```xml
<FoundingVassal>
	<CivilizationTypes>
		<CivilizationType>CIVILIZATION_EXAMPLE_A</CivilizationType>
		<CivilizationType>CIVILIZATION_EXAMPLE_B</CivilizationType>
	</CivilizationTypes>
	<HandicapType>HANDICAP_NOBLE</HandicapType>
	<iRange>6</iRange>
</FoundingVassal>
```

### TraitInfo/FoundingOverlord

- 値: ノード（すべて省略可。ノードを書けば有効）。
- 最初の都市を建てると、AI の文明が遠くでゲームに参加し、このプレイヤーはその属国（取引による属国）になります。あとで独立する植民地向けです。

| タグ | 意味 |
|---|---|
| `CivilizationType`・`LeaderType`・`HandicapType`・`CivilizationTypes` | `FoundingVassal` と同じ。 |
| `iMinAreaPlots` | 相手を置く別の大陸に要る、陸のタイルの数（v3）。省略時 20。 |
| `iPeaceGoldenAgePercent` | 独立戦争が、宗主国より戦果が多い状態での講和で終わったときの黄金期（%）。省略時 100。 |
| `iCityGoldenAgePercent` | この戦争で宗主国から奪った都市を持った状態で講和したときの黄金期（%）。省略時 200。 |
| `iEliminateGoldenAgePercent` | 講和せずに宗主国を滅ぼしたときの黄金期（%）。省略時 300。 |

- **発動:** `FoundingVassal` の次に、最初の都市を建てる処理の最後で起きます。1 プレイヤーにつき 1 回です。複数の志向が持つときは、番号の小さい志向を使います。何も起きないとき: 属国なしのゲームオプション、すでに誰かの属国、空きの枠がない、文明か指導者が残っていない、置ける場所がない。
- **枠・文明・指導者・AI の補正:** `FoundingVassal` と同じです。
- **技術:** ゲーム開始時と同じ無料の技術です（難易度の `FreeTechs`・`AIFreeTechs`、開始時代より前の時代の技術、文明の `FreeTechs`）。プレイヤーの技術は受け継ぎません。
- **場所:** 陸で、通行可能で、誰の領土でもなく、ユニットがおらず、部族集落がないタイルです。最初の都市と別の大陸で、陸のタイルが `iMinAreaPlots` 以上ある大陸に候補があれば、そちらだけにします（小島を外す）。その中で、いちばん遠い候補の距離の半分以上離れたタイルに絞り、開始位置としての価値が最も高いタイルを選びます。（最初の案「価値が最高値の半分以上のうち、いちばん遠いタイル」が北の極地の小島を選んだので、遠さより土地の良さを優先する形にしました。）
- **ユニット:** `FoundingVassal` と同じく、AI の初期ユニットすべてです。指導者の `TraitGain/RandomBasic` もすぐ得ます。
- **属国:** 接触させてから、植民地と同じ方法で属国にします（属国の状態と、保存される取引）。人間でも取引の一覧に出て、`PEACE_TREATY_LENGTH` ターン後に解消できます（宗主国はできません）。`bHumanCanBeVassal` は要りません。
- **独立戦争の始まり:** どの形で属国を抜けても、宗主国と戦争になります。取引を解消したら、取引が消えたあとに宗主国が宣戦します。要求を拒否したときは、元のゲームどおり宗主国が宣戦します。属国のまま宗主国に宣戦することもできます（属国の取引を解消できる時期から。`PEACE_TREATY_LENGTH` ターン後）。外交の会話の宣戦、領土に入るときの宣戦の確認、ほかの文明からの宣戦の依頼が使えます。そのほかの抜け方（宗主国がほかの国の属国になったなど）は、ターンの始めに宗主国が宣戦します。宗主国との戦争が始まると独立戦争になり、始まったターンを記録します。始まったことはメッセージで知らされます。
- **独立戦争の終わり**（1 回きり）:
  - 講和せずに宗主国を滅ぼした（戦争中に宗主国が滅んだ）: `iEliminateGoldenAgePercent`。
  - 講和の時点で、この戦争で宗主国から奪った都市（自分のチームが建てた都市は除く）を持っている: `iCityGoldenAgePercent`。
  - 講和の時点で、こちらの戦果（ユニットを倒す・都市を占領すると増え、宣戦で 0 に戻る）が宗主国より多い: `iPeaceGoldenAgePercent`。
  - それ以外の講和: 黄金期なし。
  - 黄金期は通常の長さの % です。結果はメッセージで知らされます。独立戦争の前に宗主国が滅んだら、それで終わりです（黄金期なし）。
- 説明文に、文明・難易度・独立戦争・3 つの結果の行が出ます。
- Python: `CvTraitInfo.isFoundingOverlord()`・`getFoundingOverlordCivilization()`・`getFoundingOverlordLeader()`・`getFoundingOverlordHandicap()`・`getNumFoundingOverlordCivilizations()`・`getFoundingOverlordCivilizations(i)`・`getIndependencePeaceGoldenAgePercent()`・`getIndependenceCityGoldenAgePercent()`・`getIndependenceEliminateGoldenAgePercent()`、`CyPlayer.getFoundingOverlord()`・`getIndependenceState()`（0 なし、1 属国、2 独立戦争、3 終わり）。どの属国も、Python から同じ独立戦争を持てます: `setIndependenceMaster`・`declareIndependence`（[python-api.md](python-api.md)）。
- AI はこのタグを使いこなしません。AI の植民地は要求にいつも応じ、自分から属国を抜けません（それには AI の判断コードが要ります）。

```xml
<FoundingOverlord>
	<CivilizationType>CIVILIZATION_EXAMPLE_MOTHER_COUNTRY</CivilizationType>
	<iPeaceGoldenAgePercent>100</iPeaceGoldenAgePercent>
	<iCityGoldenAgePercent>200</iCityGoldenAgePercent>
	<iEliminateGoldenAgePercent>300</iEliminateGoldenAgePercent>
</FoundingOverlord>
```

### TraitInfo/PersonalUnion（v3）

- 値: ノード（すべて省略可。ノードを書けば有効）。
- 最初の都市を建てると、別の文明がその近くでゲームに参加し、同じチームになります。`bPlayBoth` が 1 なら、シングルプレイの人間は両方の文明を自分で動かします。1 人の君主が 2 つの国を治める同君連合向けです。

| タグ | 意味 |
|---|---|
| `CivilizationType` | 参加する文明。すでにゲームにいる文明でも参加する。省略すると、ゲームにいない文明から選ぶ。 |
| `LeaderType` | その指導者。省略したとき、またはすでにゲームにいるときは、ほかの指導者から選ぶ。 |
| `iRange` | 最初の都市からの最大の距離（タイル）。省略時 5。 |
| `iMinRange` | 最初の都市からの最小の距離（タイル）。省略時 3。置ける場所がなければ 3 まで近づける。 |
| `bPlayBoth` | 1 にすると、人間が参加した文明の手番も動かす。シングルプレイだけ。 |
| `bShareGold` | 1 にすると、首都同士が交易網でつながっている間、互いの国庫のゴールドを使える。 |
| `bShareBonuses` | 1 にすると、首都同士が交易網でつながっている間、互いの資源を使える。 |

- **発動:** `FoundingOverlord` の次に、最初の都市を建てる処理の最後で起きます。1 プレイヤーにつき 1 回です。空きの枠がないとき、指導者が残っていないとき、置ける場所がないときは何も起きません。
- **手番（`bPlayBoth`）:** 志向を持つ文明の手番のすぐ後に、参加した文明の手番が来ます。そのあとでほかの文明が動きます。画面は、その手番の文明のものに替わります。AI からの会話は、志向を持つ文明に来ます。ホットシートとネットワークのゲーム、AI がこの志向を持つときは、参加した文明を AI が動かします。
- **研究:** 普通のチームと同じく共同で、技術のコストはメンバーの人数の分だけ上がります（`TECH_COST_EXTRA_TEAM_MEMBER_MODIFIER`。元のゲームで +50%）。首都がつながっていなくても共同です。
- **国庫（`bShareGold`）:** 国庫は 2 つのままで、つながっている間は合計を使えます。支払いは自分の国庫が先で、足りない分を相手の国庫から出します。
- **資源（`bShareBonuses`）:** つながっている間、2 つの首都の交易網が、2 つの文明の資源の合計を数えます。それぞれの手番の始めに数え直します。
- **参加した文明の能力:** 参加した文明の志向は、`FoundingVassal` も含めてすべて働きます（`PersonalUnion` だけは働きません）。
- **滅亡:** どちらかの文明が滅んでも、残ったほうで続けられます。
- 説明文に、文明・手番・国庫・資源・研究の行が出ます。
- Python: `CvTraitInfo.isPersonalUnion()`・`getPersonalUnionCivilization()`・`getPersonalUnionLeader()`・`getPersonalUnionRange()`・`getPersonalUnionMinRange()`・`isPersonalUnionPlayBoth()`・`isPersonalUnionShareGold()`・`isPersonalUnionShareBonuses()`、`CyPlayer.getUnionPlayer()`（相手の番号。いなければ -1）・`isUnionHead()`（志向を持つ側か）・`isUnionHuman()`（人間が両方を動かしているか）・`isUnionLinked()`（首都同士がつながっているか）・`getUnionBonus(eBonus)`（相手から来ている資源の数）
- AI: 2 つの文明を、永久同盟の 2 人の AI として動かします。

```xml
<PersonalUnion>
	<CivilizationType>CIVILIZATION_HOLY_ROMAN</CivilizationType>
	<LeaderType>LEADER_CHARLEMAGNE</LeaderType>
	<iRange>10</iRange>
	<iMinRange>6</iMinRange>
	<bPlayBoth>1</bPlayBoth>
	<bShareGold>1</bShareGold>
	<bShareBonuses>1</bShareBonuses>
</PersonalUnion>
```

### TraitInfo/SplitEmpire（v3）

植民地を独立させる条件を変えるノードです。元のゲームでは、首都と別の大陸を丸ごと、都市が 2 つ以上あり、自分の植民地の首都がまだないときだけ独立させられます。

| タグ | 意味 |
|---|---|
| `bSameArea` | 首都以外の好きな都市を選んで独立させられる。首都と同じ大陸でもよい。選んだ都市が新しい文明の首都になる。 |
| `bColonyArea` | 自分の植民地の首都がある大陸でも独立させられる。1 つの大陸に植民地をいくつも作れる。 |
| `iRange` | `bSameArea` で、選んだ都市からこのタイル数以内の自分の都市も一緒に移る。省略すると 0 で、選んだ都市だけ。 |
| `iMinCities` | 必要な都市の数。省略すると、大陸ごとなら 2、選んだ都市なら 1。 |
| `iMaxColonies` | 同時に持てる植民地の数。省略と -1 は制限なし。 |
| `CivilizationTypes` | 独立した国がなる文明の一覧。まだゲームにいないものからランダムに選ぶ。全部使ったあとと、省略したときは、元のゲームと同じ選び方。 |

- 首都と、選んだ都市より首都のほうが近い都市は残ります。距離は海をまたいで数えるので、群島でも使えます。
- 新しい文明は、元のゲームの植民地と同じです。自分の技術をすべて持つ AI で、自発的な属国になり、都市ごとに守備兵が 2 体付きます。プレイヤーの枠を 1 つ使い、枠は全部で 18 です。
- `CivilizationTypes` には、選択画面に出ない文明（`bPlayable`・`bAIPlayable` が 0）も書けます。この志向のためだけの国を用意できます。
- 属国が 1 つ増えるごとに、宗主国の全都市の幸福が 1 増えます。強すぎるときは `iMaxColonies` で絞ります。
- 自分がだれかの属国のときと、ゲームオプション「属国なし」のときは、独立させられません。
- **操作:** 内政アドバイザーの右下のボタンを押すと、独立させられる都市の組ごとのボタン（一緒に移る都市の名前が並ぶ）が出ます。どの都市を選んでも同じ組になるときは、ボタンは 1 つで、その中で人口がいちばん多い都市（名前の先頭）が首都になります。大陸ごとの分離と同じ組は出しません。
- **解放:** 1 つの大陸に植民地がいくつもあるとき、都市を解放する相手は、首都がいちばん近い植民地です。
- **AI:** 戦争中でないとき、産出のわりに維持費が高い都市の組を手放します。都市が 4 つ以上残り、組が全都市の 3 分の 1 以下のときだけです。聖都・世界遺産のある都市・得たばかりの都市は手放しません。AI がこの方法で手放すのは、植民地が 3 つになるまでです。
- 説明文に、タグごとの行が出ます。
- Python: `CvTraitInfo.isSplitEmpire()`・`isSplitSameArea()`・`isSplitColonyArea()`・`getSplitRange()`・`getSplitMinCities()`・`getSplitMaxColonies()`・`getNumSplitCivilizations()`・`getSplitCivilization(i)`、`CyPlayer.isSplitSameArea()`・`isSplitColonyArea()`・`getSplitMaxColonies()`・`getNumColonies()`・`canSplitCity(pCity)`・`splitEmpireCity(pCity)`。

```xml
<SplitEmpire>
	<bSameArea>1</bSameArea>
	<bColonyArea>1</bColonyArea>
	<iRange>4</iRange>
	<iMaxColonies>3</iMaxColonies>
	<CivilizationTypes>
		<CivilizationType>CIVILIZATION_CELT</CivilizationType>
		<CivilizationType>CIVILIZATION_VIKING</CivilizationType>
	</CivilizationTypes>
</SplitEmpire>
```

### TraitInfo/VassalLoyalty（v3）

自分の属国が、自分から離れるのを抑えるノードです。宗主国の志向に書きます。

| タグ | 意味 |
|---|---|
| `bAllVassals` | 1 ならすべての属国、0（省略時）なら自国から生まれた属国（独立させた植民地と、`FoundingVassal` の `bVassalState` の文明）だけに効く。 |
| `bNoIndependence` | 属国の側から属国をやめられない。AI の属国は、資源の貢物の要求も断らない。 |
| `iAttitude` | 属国の AI の、自分への態度に足す値。 |

- 完全に止めるなら `bNoIndependence`、離れにくくするだけなら `iAttitude` を書きます。両方書くこともできます。
- 元のゲームでは、宗主国が人間のとき、AI の属国は態度が悪くても自分からは離れません。人間にとっての利点は、主に貢物を断られないことです。宗主国が AI のときは、離れるかどうかに効きます。
- `bNoIndependence` でも、宗主国がほかの国の属国になると離れます。`FoundingOverlord` の独立戦争も止めません。
- 属国の指導者の名前の説明に、独立できないことと態度の行が出ます。
- Python: `CvTraitInfo.isVassalLoyaltyAll()`・`isVassalNoIndependence()`・`getVassalLoyaltyAttitude()`、`CyTeam.isVassalNoIndependence(eMaster)`。

```xml
<VassalLoyalty>
	<bAllVassals>1</bAllVassals>
	<bNoIndependence>1</bNoIndependence>
</VassalLoyalty>
```

### TraitInfo/MultipleMasters（v3）

同時に複数の国の属国になれるようにするノードです。属国になる側の志向に書きます。ノードを書けば有効で、中のタグはすべて省略できます。人間のプレイヤーが AI の属国になるには、`bHumanCanBeVassal` も書きます。

| タグ | 意味 |
|---|---|
| `iMaxMasters` | 宗主国の数の上限。省略すると -1 で、制限なし。 |
| `TechType` | 自分がこの技術を持っていれば、宗主国が封建制を知らなくても属国になれる。省略すると元のゲームと同じ。 |
| `iTradeCommercePercent` | 各宗主国が外国との交易路から得る商業の、この % を首都の商業に足す。宗主国の商業は減らない。 |
| `bNoUnhappiness` | 属国であることによる不満をなくす。 |
| `iHappiness`、`iHealth` | 宗主国 1 か国ごとに、すべての都市に足す幸福と衛生（0 以上）。 |
| `iMaxBonusMasters` | 商業・幸福・衛生で数える宗主国の数の上限。省略すると -1 で、制限なし。商業は多い国から数える。 |

- 宗主国どうしの戦争には加わらず、両方の属国のままでいます。ほかの宗主国の属国との戦争にも加わりません。
- それ以外の宗主国の戦争には、元のゲームと同じく加わります。そのとき、ほかの宗主国は巻き込まれません。
- 自分が宣戦されると、すべての宗主国が参戦します。貢物を断ってある宗主国と戦争になると、残りの宗主国が味方で参戦します。
- 宗主国の 1 つが講和しても、別の宗主国が戦争中なら、その戦争は続きます。どの宗主国も戦っていない戦争は終わります。
- 宗主国が戦争している相手の属国には、戦争が終わるまでなれません。
- 降伏による属国には使えません。降伏した国は、2 か国目の属国になれません。
- 宗主国は自分の属国に宣戦できません。宗主国が多いほど攻められにくくなるので、強すぎるときは `iMaxMasters` か `iMaxBonusMasters` を書きます。
- 宗主国が増えると、貢物の要求も増えます。`iTributeDemandTurns` で減らせます（すべての宗主国を合わせた間隔です）。
- **AI:** この志向を持つ AI は、自分より強く、態度が悪くない文明に、遠くても属国になることを申し出ます。態度の基準は、指導者の `VassalRefuseAttitudeThreshold` です。
- 説明文に、タグごとの行が出ます。
- Python: `CvTraitInfo.isMultipleMasters()`・`getMaxMasters()`・`getMastersTech()`・`getMasterTradePercent()`・`isNoMasterUnhappiness()`・`getMasterHappiness()`・`getMasterHealth()`・`getMaxBonusMasters()`、`CyTeam.isMultipleMasters()`・`getNumMasters()`・`getMaxMasters()`・`canTakeMaster(eMaster)`・`isVassalNeutral(eTeam)`、`CyPlayer.getMasterHappiness()`・`getMasterHealth()`・`getMasterTradeCommerce()`。

```xml
<bHumanCanBeVassal>1</bHumanCanBeVassal>
<MultipleMasters>
	<TechType>TECH_WRITING</TechType>
	<iTradeCommercePercent>25</iTradeCommercePercent>
	<bNoUnhappiness>1</bNoUnhappiness>
	<iHappiness>1</iHappiness>
	<iHealth>1</iHealth>
	<iMaxBonusMasters>3</iMaxBonusMasters>
</MultipleMasters>
```

### TraitInfo/Submission（v3）

AI の降伏の条件を変えるノードです。元のゲームでは、AI が降伏するのは戦争中だけです。平和なときの属国化は、相手の態度で決まります。

| タグ | 意味 |
|---|---|
| `bBeforeWar` | 平和なときも、外交の取引で AI に「降伏」を求められる。相手の態度は関係なく、軍事力の差で決まる。 |
| `iPowerModifier` | AI が降伏するか属国になるかを決めるとき、自国の軍事力をこの % だけ高く数える。戦争中の降伏と、平和なときの属国化にも効く。 |

- 平和なときに降伏するのは、軍事力 × 1.4 が、全文明の平均以下で、しかも自国の軍事力の 3 分の 2 以下の相手です。陸で攻め込めない相手には、自国の軍事力が半分に数えられます。
- 遠すぎる相手と、戦争や講和の都合がつかない相手は断ります。元のゲームの属国化と同じです。
- 降伏した相手は、戦争で降伏した属国と同じ扱いです。
- 属国の取引には、元のゲームと同じく封建制度が要ります。最初から使うには、`Abilities` の `bVassalStateTrading` を一緒に書きます。
- **AI:** 戦争を計画した AI は、相手が AI なら、宣戦の前に降伏を求めます。応じれば戦争をやめます。人間には求めません。
- 説明文に、タグごとの行が出ます。
- Python: `CvTraitInfo.isSubmissionBeforeWar()`・`getSubmissionPowerModifier()`、`CyTeam.isSubmissionBeforeWar()`。

```xml
<Submission>
	<bBeforeWar>1</bBeforeWar>
	<iPowerModifier>50</iPowerModifier>
</Submission>
```

### TraitInfo/iTributeDemandTurns

- 値: int（ターン）。
- AI の宗主国がこのプレイヤーに資源を要求するのは、N ターンに 1 回までになります（ゲーム速度の `iGrowthPercent` で調整）。元の AI の宗主国は、属国が取引できて自分にない資源があれば、毎ターンでも要求します。どの宗主国にも効きます。
- 最後に要求されたターンは保存されます。要求の内容と、拒否したときの宣戦は元のゲームどおりです。
- 説明文に 1 行出ます。
- Python: `CvTraitInfo.getTributeDemandTurns()`、`CyPlayer.getTributeDemandTurns()`（調整後）・`isTributeDemandWaiting()`。

## 戦争と平和

### TraitInfo/iNonAggressionTurns（v3）

- 値: int（ターン）。標準の速度での値で、ゲーム速度の `iGrowthPercent` で調整します。省略すると 0 で、条約は結べません。
- このプレイヤーは、外交の取引でほかの文明と「相互不可侵条約」を結べます。結ぶと、そのターン数の間、どちらの側も相手に宣戦布告できません。取引の画面では見出し「条約」の下に「相互不可侵条約（20 ターン）」と出て、相互通行条約と同じように両方の側に同時に置かれます。
- どちらか片方が志向を持っていれば結べます。両方が持つときは、長い方のターン数です。
- 技術は要らず、出会ったときから結べます。次のときは結べません: 戦争中、すでに条約がある、どちらかが属国、同じチーム、開戦も和平も変えられないゲームオプション。
- 元のゲームの和平条約と同じ仕組みなので、宣戦できるかを確かめるものすべてに効きます（AI の宣戦、参戦の依頼、イベント、十字軍、`ProvokeWar` など）。防衛協定の相手が攻撃されても、攻撃した側と条約があれば参戦しません。
- ターン数が過ぎると自動で終わり、もう一度結べます。それまでは、どちらからも破棄できません。ほかの品目と一緒に取引しても条約だけは別の取引になるので、条約が終わってもほかの品目は残ります。
- どちらかがほかの文明の属国になると、条約は消えます。元のゲームが宣戦の可否を確かめずに起こす戦争（宗主国の戦争に加わるときなど）も止められず、そのときも消えます。
- **AI:** 受けるかどうかは態度と軍事力で決まります。「不満はない」以上なら受けます。「用心している」なら、自分の軍事力が相手の 1.5 倍を超えるときだけ断ります。「いらだっている」なら、相手の軍事力が自分の 1.1 倍以上のときだけ受けます。「怒っている」なら断ります。最大の敵と、戦争を計画している相手のものも断ります。AI のほうから持ちかけることもあります（どこかと戦争をしているか計画しているとき、態度が「不満はない」以上のとき、相手の軍事力が自分の 1.1 倍以上のとき。1 ターンに 1/20 の確率）。
- 指導者名のツールチップに「相互不可侵条約: あと 12 ターン」と出ます。結んだことは、両方の文明を知るプレイヤーにメッセージで伝わります。
- 説明文に 1 行出ます。
- Python: `CvTraitInfo.getNonAggressionTurns()`、`CyPlayer.getNonAggressionTurns(ePlayer)`（今結んだときのターン数）、`CyTeam.getNonAggressionTurnsLeft(eTeam)`・`isNonAggressionPact(eTeam)`。取引の品目は `TradeableItems.TRADE_NON_AGGRESSION` です。

```xml
<iNonAggressionTurns>20</iNonAggressionTurns>
```

### TraitInfo/ProvokeWar（v3）

AI の文明を挑発して、こちらに宣戦布告させる能力です。ノードを書くと有効になり、中の 2 つのタグは省略できます（どちらも省くときは `<ProvokeWar/>`）。

| タグ | 意味 |
|---|---|
| `OptionText` | 会話の選択肢のテキストキー。省略すると「挑発して、宣戦布告させる。（相手から開戦）」。 |
| `MessageText` | 宣戦布告のときに出すメッセージのテキストキー。`%s1` がこのプレイヤー、`%s2` が相手の名前。省略すると「〜が〜を挑発し、宣戦布告させました！」。 |

- AI の指導者との会話で「話題を変えよう...」を選ぶと、この選択肢が出ます。選ぶと、その文明はすぐにこちらへ宣戦布告します。費用も、回数や間隔の制限もありません。
- 宣戦したのは相手なので、元のゲームの規則がそのまま働きます。こちらの防衛協定の相手は参戦し、相手の防衛協定は破棄され、宣戦した側への態度の悪化は相手に付きます。相手の属国も参戦します。
- 相手が宣戦布告できないときは、選択肢が出ません（和平条約の間、相互不可侵条約の間、すでに戦争中など）。人間のプレイヤー、属国、蛮族には使えず、自分が属国の間も使えません。
- **AI:** この志向を持つ AI は、戦争を始めるとき、自分から宣戦布告する代わりにこれを使います。使えない相手（人間など）には、ふつうに宣戦布告します。
- 説明文に、`OptionText` の文で始まる 1 行が出ます。
- Python: `CvTraitInfo.isProvokeWar()`・`getProvokeWarOptionText()`・`getProvokeWarMessageText()`、`CyPlayer.canProvokeWar(eTarget)`・`provokeWar(eTarget)`・`getProvokeWarOptionKey()`。

```xml
<ProvokeWar>
	<OptionText>TXT_KEY_TRAIT_EXAMPLE_INSULT</OptionText>
	<MessageText>TXT_KEY_TRAIT_EXAMPLE_INSULT_MESSAGE</MessageText>
</ProvokeWar>
```

### TraitInfo/HireWar（v3）

AI に、取引で宣戦布告させる能力（元のゲームの「〜に宣戦布告する」の取引）を強くするノードです。AI を雇って攻めさせ、奪った都市を受け取る契約も作れます。どのタグも省略できます。

| タグ | 値 | 意味 |
|---|---|---|
| `bIgnoreAttitude` | boolean | AI が、こちらや相手への態度を理由に断らない。戦力が足りないときや、別の戦争（とその計画）があるときなどは、元のゲームどおり断る。 |
| `iPriceModifier` | int（%） | 宣戦布告の値段。-50 で半額。 |
| `iMaxCities` | int | 雇った AI がその戦争で相手から奪った都市のうち、先に奪ったものから、このプレイヤーが受け取る数。0 ならなし、-1 ですべて。 |
| `CityCondition` | ノード | 受け取る都市の条件。[CityEffects](trait-cities.md) の `CityCondition` と同じ。都市を奪った AI が持っている間に調べるので、`bCoastal` などの場所の条件・人口・`bFormerCapital` を使う。省略時はすべての都市。 |
| `iGarrison` | int | 受け取った都市に付く守備のユニットの数。 |
| `iTurns` | int | 契約の長さ（標準の速度のターン数。ゲーム速度で変わる）。0 なら、その戦争が終わるまで。 |
| `bTotalWar` | boolean | 雇った AI が全面戦争をする。0 なら、元のゲームの限定的な戦争。 |

- 都市は、このプレイヤーのターンの始めに渡ります。建物は残り、反乱の期間はありません。それまでに相手が取り返した都市と、雇われた側の最後の都市は渡りません。雇われた AI は、渡すことになる都市を破壊しません。
- 契約が終わるのは、決めた数の都市を受け取ったとき、2 つの文明が講和したとき、どちらかが滅びたとき、`iTurns` が過ぎたとき、雇った側と雇われた側が戦争になったときです。
- 相手の文明は、元のゲームと同じく、戦争に引き込んだことを根に持ちます。こちらが相手と戦争になることはありません。
- マルチプレイで人間を雇っても、都市の契約は付きません。
- **AI:** `iMaxCities` のある志向を持つ AI は、嫌いな文明の都市を狙って、ほかの AI を金（足りなければ技術も）で雇います。
- 取引の画面で宣戦布告の項目にカーソルを乗せると、値段の目安と受け取る都市が出ます。雇った相手の指導者名には、契約の内容が出ます。
- Python: `CvTraitInfo.isHireWarIgnoreAttitude()`・`getHireWarPriceModifier()`・`getHireWarMaxCities()`・`getHireWarGarrison()`・`getHireWarTurns()`・`isHireWarTotal()`、`CyPlayer.getHireWarPriceModifier()`・`getHireWarCitiesLeft(eHiredTeam, eTargetTeam)`。

```xml
<HireWar>
	<bIgnoreAttitude>1</bIgnoreAttitude>
	<iMaxCities>1</iMaxCities>
	<CityCondition>
		<bCoastal>1</bCoastal>
	</CityCondition>
	<iGarrison>2</iGarrison>
</HireWar>
```

### TraitInfo/Marriage（v3）

外交の取引で「婚姻」を結び、満期に相手の都市を継承する能力です。取引の画面の「条約」に「婚姻（N ターン）」が出ます。志向を持つ側が継承します（両方が持てば、お互いに）。

| タグ | 値 | 意味 |
|---|---|---|
| `iTurns` | int | 婚姻の長さ（標準の速度のターン数。ゲーム速度で変わる）。必須。1 以上。 |
| `AttitudeThreshold` | `ATTITUDE_*` | AI が、この態度以上なら応じる。省略すると、「怒っている」でなければ応じる。 |
| `iAttitudeChange` | int | 婚姻中、お互いの態度に足す値。 |
| `iMinCities` | int | 相手の都市がこの数以上のときだけ、婚姻と継承ができる（最低 2）。 |
| `iMaxCities` | int | 満期に継承する都市の数。自分の首都に近いものから。相手の首都は渡らない。0 ならなし、-1 なら首都を除くすべて。 |
| `bExtinction` | boolean | 婚姻中に相手（AI）の首都がほかの勢力に征服されると、相手の残りの都市をすべて継承する。 |
| `iGarrison` | int | 継承した都市ごとに付く守備のユニットの数。 |

- 1 つの文明と結べるのは、ゲームを通して 1 回だけです。同時にいくつもの文明と結べます。技術は要りません（技術のあとにしたいときは、志向の `PrereqTech` を使います）。
- お互いが戦争になると、婚姻は終わり、何も継承できません。婚姻そのものは、宣戦布告を禁じません。
- 都市は、継承する側のターンの始めに渡ります。建物は残り、反乱の期間はありません。
- 「都市 1 つの挑戦」のプレイヤーは、継承する側になれません。
- **AI:** 戦争を計画している相手や最大の敵とは結びません。応じるときに、見返りは求めません。志向を持つ AI は自分から持ちかけ、人間には金を付けて提案します。婚姻中の相手には、戦争を仕掛けません。
- 取引の項目にカーソルを乗せると、いま継承する見込みの都市が出ます。指導者名には、残りのターンが出ます。
- Python: `CvTraitInfo.getMarriageTurns()`・`getMarriageAttitudeThreshold()`・`getMarriageAttitudeChange()`・`getMarriageMinCities()`・`getMarriageMaxCities()`・`isMarriageExtinction()`・`getMarriageGarrison()`、`CyPlayer.canMarry(ePlayer)`・`isMarried(ePlayer)`・`getMarriageTurns(ePlayer)`。

```xml
<Marriage>
	<iTurns>30</iTurns>
	<AttitudeThreshold>ATTITUDE_PLEASED</AttitudeThreshold>
	<iAttitudeChange>2</iAttitudeChange>
	<iMinCities>3</iMinCities>
	<iMaxCities>1</iMaxCities>
	<bExtinction>1</bExtinction>
	<iGarrison>1</iGarrison>
</Marriage>
```

### TraitInfo/PeaceTribute（v3）

戦争を優勢のまま講和で終えると、相手が市民を貢ぎ物として納めます。相手のいちばん大きい都市の人口が減り、自分の首都の人口が増えます。

| タグ | 値 | 意味 |
|---|---|---|
| `iTurns` | int | 納める間隔（標準の速度のターン数。ゲーム速度で変わる）。必須。 |
| `iPayments` | int | 納める回数。省略すると 1。 |
| `iPopulation` | int | 1 回に納める人口。省略すると 1。 |
| `iMinWarSuccess` | int | 戦勝点で、相手をいくつ上回れば得られるか。省略すると 1。 |

- 戦勝点は、元のゲームが戦争ごとに数えている値です。攻撃に勝つと 4、防衛に勝つと 3、ユニットを捕獲すると 1、都市を占領すると 10 増えます。
- 最初の貢ぎ物は、講和の次のターンに届きます。宣戦したのがどちらでも得られます。
- 都市には人口が 1 残ります。どの都市も人口 1 なら、その回は何も届きません。
- お互いがまた戦争になると、残りはなくなります。
- 指導者名の説明に、残りの回数と次までのターン数が出ます。志向を持つプレイヤーには、戦争中の相手について、あといくつ戦勝点が要るかも出ます。
- **AI:** 志向を持つ AI も自動で受け取ります。講和するかどうかの判断は、元のゲームのままです。
- Python: `CvTraitInfo.getPeaceTributeTurns()`・`getPeaceTributePayments()`・`getPeaceTributePopulation()`・`getPeaceTributeMinWarSuccess()`、`CyPlayer.getTributePaymentsLeft(ePayer)`・`getTributeTurnsLeft(ePayer)`・`getTributeWarSuccessLeft(eTeam)`。

例: 9 ターンごとに 3 回、人口 1 ずつ。

```xml
<PeaceTribute>
	<iTurns>9</iTurns>
	<iPayments>3</iPayments>
	<iPopulation>1</iPopulation>
	<iMinWarSuccess>10</iMinWarSuccess>
</PeaceTribute>
```

### TraitInfo/JustWar（v3）

戦争の相手に対する「大義」があるかを調べ、大義のある戦争（正戦）に利点を与えます。宣戦する前から、正戦になるかどうかが画面に出ます。

| タグ | 値 | 意味 |
|---|---|---|
| `bDefense` | boolean | 大義「防衛」: 相手が自分に宣戦した。 |
| `bRecovery` | boolean | 大義「回復」: 相手が、もと自分の都市を持っている。 |
| `bPunishment` | boolean | 大義「懲罰」: 相手がほかの文明に宣戦し、その戦争が続いている。 |
| `bNoWarWeariness` | boolean | 正戦の相手との厭戦感情が、不幸を生まない。 |
| `bNoAttitudePenalty` | boolean | 大義のある相手に宣戦しても、その友好国の態度が悪くならない。 |

- 書いた大義だけを数えます。大義を 1 つも書かなければ、正戦になる戦争はありません。
- 戦闘力の補正は、昇進の `ConditionalCombat/iJustWar`（大義 1 つごとの %。[promotion-combat.md](promotion-combat.md)）です。志向の無償の昇進で、ユニットに持たせます。
- **回復:** 取引・贈与・婚姻で渡した都市と、独立させた植民地の都市は数えません。スパイに買収された都市と、決議で渡された都市は数えます。
- **懲罰:** 宣戦された側の文明は、自分が出会っていて、自分と戦争中でないものに限ります。その文明も自分から始めた戦争を続けていれば、数えません。
- 宗主国と属国は 1 つの陣営とみなします。陣営のどれかへの大義は、陣営の全員に効きます。蛮族には大義がありません。
- 厭戦感情そのものは溜まり続け、正戦でなくなると不幸として出ます。
- 宣戦された相手自身の態度は、元のゲームと同じだけ悪くなります。
- 志向を持つプレイヤーには、「正戦（戦闘力 +20%）: 防衛（宣戦された）、回復（ハーグを奪われている）」か「正戦ではない」と出ます。場所は、宣戦の確認の窓、スコアの文明名のマウスオーバー、外交の会話（自分から宣戦する選択肢と、参戦を頼まれて受ける選択肢）、戦争を求める決議の投票の窓です。
- **AI:** 大義のない相手には宣戦しにくく、大義のある相手には宣戦しやすくなります。AI に参戦を頼む値段も、大義があれば安く、なければ高くなります。
- Python: `CvTraitInfo.isJustWar()`・`isJustWarDefense()`・`isJustWarRecovery()`・`isJustWarPunishment()`・`isJustWarNoWarWeariness()`・`isJustWarNoAttitudePenalty()`、`CyPlayer.hasJustWarTrait()`・`getJustWarCauses(eTeam)`（今ある大義の合計。防衛 1・回復 2・懲罰 4）・`isJustWar(eTeam)`・`getJustWarCombatPercent(eTeam)`・`getJustWarCausesText(eTeam)`、`CyCity.isCededBy(ePlayer)`（そのプレイヤーが渡した都市か）。

```xml
<JustWar>
	<bDefense>1</bDefense>
	<bRecovery>1</bRecovery>
	<bPunishment>1</bPunishment>
	<bNoWarWeariness>1</bNoWarWeariness>
	<bNoAttitudePenalty>1</bNoAttitudePenalty>
</JustWar>
```

## 決議（バチカン宮殿・国連・国際会議）

決議の機関（バチカン宮殿 `DIPLOVOTE_POPE`、国連 `DIPLOVOTE_UN`、この Mod の国際会議 `DIPLOVOTE_CONGRESS`）に関するタグです。志向の 2 つのタグと、`CIV4VoteInfo.xml`（元のゲームのコピー。スキーマは `CIV4GameInfoSchema.xml`）の決議の 4 つのタグがあります。決議の足し方は元のゲームと同じで、`VoteInfo` を末尾に足します。

### TraitInfo/Excommunication

- 値: `AttitudeThreshold`（`ATTITUDE_FURIOUS`〜`ATTITUDE_FRIENDLY`）を持つノード。書かなければ破門できません。複数の志向にあるときは、いちばん甘い値です。
- 破門の決議（下の `VoteInfo/Excommunication`）で、志向を持つプレイヤーの相手への態度がこの値以下なら、その相手を破門の対象にできます。ほかの条件: 別のチームの生きている文明（蛮族・小文明を除く）で、出会っていて、双方の国教が同じ。
- **態度の数え方:** AI はふだんの態度です。人間は記憶の部分だけなので、どの文明にも用心から始まり、相手のしたことだけで動きます。
- この志向を持つ人間のプレイヤーは、AI から要求（貢ぎ物・援助・改宗・社会制度・参戦・通商停止）をされると、受けても断っても、その AI に「図々しい要求をした」の記憶を 1 つ持ちます（元のゲームは、AI 側にしか記録しません）。
- 外交の態度の説明に、相手への自分の態度と、破門の対象かどうかが出ます。
- Python: `CyPlayer.getExcommunicationAttitude()`・`canExcommunicate(eTarget)`・`getExcommunicationJudgeAttitude(eTarget)`、`CvTraitInfo.getExcommunicationAttitude()`。

```xml
<Excommunication>
	<AttitudeThreshold>ATTITUDE_ANNOYED</AttitudeThreshold>
</Excommunication>
```

### TraitInfo/VoteSources

- 値: 決議の機関ごとの効果をまとめたノード。3 つの子はどれも省略できます。

| タグ | 値 | 意味 |
|---|---|---|
| `AlwaysSecretaryGeneral` | `<DiploVoteType>` のリスト | その機関が活動していて、志向を持つプレイヤーが正式加盟国なら、そのチームが常に事務総長（バチカン宮殿では教皇）になる。その間は事務総長の選挙を行わない。正式加盟国でなくなれば、元のゲームどおりに戻る。 |
| `ExtraVotes` | `<ExtraVote>`（`<DiploVoteType>`・`<iPercent>`）のリスト | その機関で票があるとき、全プレイヤーの元の票の合計のこの割合を、追加の票として持つ。勝利の決議には効かない。 |
| `IntervalPercents` | `<IntervalPercent>`（`<DiploVoteType>`・`<iPercent>`）のリスト | 志向を持つプレイヤーのチームが事務総長のとき、その機関の決議の間隔をこの割合だけ変える（-50 で半分）。 |

- 複数の志向の値は足されます（`AlwaysSecretaryGeneral` は、どれかが持てば有効）。
- Python: `CyPlayer.isAlwaysSecretaryGeneral(eVoteSource)`・`getVoteSourceExtraVotesPercent(eVoteSource)`・`getVoteSourceIntervalPercent(eVoteSource)`、`CvTraitInfo` の同名の関数。

```xml
<VoteSources>
	<AlwaysSecretaryGeneral>
		<DiploVoteType>DIPLOVOTE_POPE</DiploVoteType>
	</AlwaysSecretaryGeneral>
	<ExtraVotes>
		<ExtraVote>
			<DiploVoteType>DIPLOVOTE_POPE</DiploVoteType>
			<iPercent>20</iPercent>
		</ExtraVote>
	</ExtraVotes>
	<IntervalPercents>
		<IntervalPercent>
			<DiploVoteType>DIPLOVOTE_POPE</DiploVoteType>
			<iPercent>-50</iPercent>
		</IntervalPercent>
	</IntervalPercents>
</VoteSources>
```

### VoteInfo/PrereqOrTraits

- 値: `<TraitType>` のリスト。省略できます。
- 事務総長のチームのプレイヤーがどれかの志向を持つときだけ、その決議を選択肢に出します。

### VoteInfo/Excommunication

- 値: ノード。あれば、その決議は破門の決議になります。

| タグ | 値 | 意味 |
|---|---|---|
| `iAnarchyTurns` | int | 可決されたとき、破門された国の無政府期間（ゲーム速度の割合を掛けて切り上げ）。 |
| `iUnhappiness` | int | 決議の宗教がある都市の不満。 |
| `iAttitudeChange` | int（負の値） | その宗教を国教にしている別のチームからの態度。 |
| `iDecayTurns` | int | このターン数ごとに（ゲーム速度の割合を掛ける）、不満と態度が 1 ずつ 0 に戻る。0 なら戻らない。両方が 0 になると破門は終わる。 |
| `bStopTrading` | boolean | 投票できる加盟国との取引をすべて破棄し、破門の間は新しい取引も結べない。和平は結べる。和平と属国の取引は残る。 |

- **選択肢:** 事務総長のチームが `TraitInfo/Excommunication` で破門できる正式加盟国ごとに 1 つ。
- **可決後:** 破門の間、その国は、その機関の決議の票が 0 になります（加盟国からは外れません）。破門の間は、再び対象になりません。事務総長は、その国の「図々しい要求をした」の記憶を忘れます。否決なら何も起きません。拒否（背く）はできません。
- **AI の投票:** 対象は反対します。ほかは、自分も破門できるか、対象への態度が「用心している」以下なら賛成します。AI の事務総長は、賛成する破門の選択肢を優先して選びます。
- 都市の不満の説明と態度の説明に、破門の行と残りターン数が出ます。
- Python: `CyPlayer.getExcommunicationReligion()`・`getExcommunicationUnhappiness()`・`getExcommunicatedAttitude(eFromPlayer)`・`isExcommunicated(eVoteSource)`・`isExcommunicationTradeBanned(ePlayer)`・`getExcommunicationTurnsLeft()`。投票なしの破門と破門を解くのは `excommunicate(eVote, eVoteSource)`・`liftExcommunication()`（[python-api.md](python-api.md)）。

```xml
<Excommunication>
	<iAnarchyTurns>2</iAnarchyTurns>
	<iUnhappiness>3</iUnhappiness>
	<iAttitudeChange>-4</iAttitudeChange>
	<iDecayTurns>10</iDecayTurns>
	<bStopTrading>1</bStopTrading>
</Excommunication>
```

### VoteInfo/Crusade

- 値: ノード。あれば、十字軍の決議になります。元のゲームの宣戦の決議（`bForceWar`）と違い、戦争中でない異教徒にも出せます。

| タグ | 値 | 意味 |
|---|---|---|
| `bNoStateReligion` | boolean | 国教のない文明も異教徒に数える。 |
| `iTurns` | int | 十字軍のターン数（ゲーム速度の割合を掛ける）。0 なら宣戦だけで、下の効果はない。 |
| `bNoPeace` | boolean | 期間中、参加国と異教徒は和平できない。 |
| `PromotionType` | 昇進 | 期間中、参加国のユニット（兵科のあるもの）が持つ。期間中に作ったユニットも持つ。 |
| `iAttitudeChange` | int | 期間中の、参加国の異教徒への態度。 |
| `AttitudeThreshold` | 態度 | AI が賛成する、異教徒への態度の上限（省略は用心）。 |
| `iDefyMemoryCount` | int | 背いた国を、ほかの投票できる加盟国が「戦争への協力を拒否した」として、この回数覚える。 |
| `bSecretaryGeneralNoWar` | boolean | 事務総長のチームは宣戦しない。 |
| `iCooldownTurns` | int | 十字軍が終わったあと、同じ文明への十字軍を選択肢に出さないターン数（ゲーム速度の割合を掛ける）。 |
| `CrusaderTraits` | `TraitType` の一覧 | 期間中、参加国が持つ志向。異教徒と戦争中でなくなった参加国からは外れる。志向の `PyOnGained`・`PyOnLost` が、参加と離脱のフックになる。 |
| `TargetTraits` | `TraitType` の一覧 | 期間中、異教徒が持つ志向。 |
| `bEndOnConversion` | boolean | 異教徒が十字軍の宗教を国教にすると、期間の途中でも終わる。 |

- **選択肢:** 異教徒ごとに 1 つ。異教徒は、次のすべてを満たす文明です: 正式加盟国でない、属国でない、国教が決議の宗教以外、その国への十字軍がまだない、別のチームの正式加盟国が出会っていて戦争中か宣戦できる。宗教のない機関（国連）では出ません。
- **可決:** 背かなかった投票できる加盟国が宣戦します（宣戦できない国は加わりません）。その国と戦争中の国が参加国です。期間が終わるか異教徒が滅びるとメッセージが出ます（戦争は続きます）。
- **背く:** 異教徒と戦争中でない加盟国は背けます（事務総長と異教徒は背けません）。背いた国は加わらず、都市に不満が付きますが、加盟国からは外れません。
- **AI の投票:** 異教徒は反対します。異教徒と未接触なら棄権し、戦争中なら賛成します。決議の宗教が国教で、異教徒への態度が `AttitudeThreshold` 以下なら賛成します。異教徒への態度が「不満はない」以上で、戦争中でなく、事務総長と友好的でない AI は背きます。
- **投票なしで:** フックから、決議の効果で十字軍を始め、参加する国を選べます。`CyPlayer.startCrusade` と共通関数 `startCrusade` です（[python-api.md](python-api.md)）。`DiploVotes` が空の決議は提案されないので、Python だけが始める十字軍の効果を持たせられます。
- Python: `CyPlayer.getCrusadeVote()`・`getCrusadeTurns()`・`getCrusadeCooldown()`・`getCrusadeReligion()`・`isCrusader(ePlayer)`・`getCrusadeAttitude(eFromPlayer)`（異教徒の側で呼ぶ）。

```xml
<Crusade>
	<bNoStateReligion>1</bNoStateReligion>
	<iTurns>10</iTurns>
	<bNoPeace>1</bNoPeace>
	<PromotionType>PROMOTION_EXAMPLE_CRUSADER</PromotionType>
	<iAttitudeChange>-2</iAttitudeChange>
	<AttitudeThreshold>ATTITUDE_CAUTIOUS</AttitudeThreshold>
	<iDefyMemoryCount>2</iDefyMemoryCount>
	<bSecretaryGeneralNoWar>1</bSecretaryGeneralNoWar>
	<iCooldownTurns>20</iCooldownTurns>
	<CrusaderTraits>
		<TraitType>TRAIT_EXAMPLE_CRUSADER</TraitType>
	</CrusaderTraits>
	<TargetTraits>
		<TraitType>TRAIT_EXAMPLE_HEATHEN</TraitType>
	</TargetTraits>
	<bEndOnConversion>1</bEndOnConversion>
</Crusade>
```

### VoteInfo/Law（v3）

- 値: ノード。あれば、その決議は「法」になります。可決すると、廃止されるまで、すべての文明に効き続けます。

| タグ | 値 | 意味 |
|---|---|---|
| `iRepealThreshold` | int | 廃止に必要な票の割合（%）。省略すると 51。法を定めるときの割合は `iPopulationThreshold`。 |
| `GameOptions` | `GameOptionType` の一覧 | 法がある間、そのゲームオプションが有効になる。 |
| `bFreeSeas` | boolean | どの文明の船も、相互通行条約なしで他国の領海に入れる。他国の港には入れない。 |
| `bNoNewWars` | boolean | ほかの文明に宣戦できない（蛮族とは戦える）。今の戦争は続く。 |
| `bNoNewVassals` | boolean | 新しく属国になることも、植民地を独立させることもできない。今の属国はそのまま。 |
| `bNoSpyMissions` | boolean | スパイは任務を行えない。諜報ポイントで見える情報は変わらない。 |
| `bNoHiddenNationality` | boolean | ユニットは国籍を隠せない（私掠船と、昇進の `bHiddenNationality`）。戦争中の相手しか攻撃できなくなる。 |

- 元のゲームのタグ `bFreeTrade`・`iTradeRoutes`・`bNoNukes`・`ForceCivics` も、法の効果に使えます。法がなくなると、効果も消えます。
- **提案:** 機関の事務総長（議長）が、まだない法を定めるか、今ある法を廃止するかを 1 つ選びます。このゲームで何も変えない法は、選択肢に出ません（たとえば、そのゲームオプションが初めから有効なとき）。
- **投票:** 可決された法は、だれも拒否できません。議長の文明も従います。
- **矛盾する設定:** ゲームの設定と矛盾するオプションは、法でも有効になりません（「常に戦争」のゲームでの永久同盟など）。
- **失効:** 機関の建物が世界に 1 つもなくなると、その機関の法はすべて効力を失います。
- `Help`（`VoteInfo` の `Description` の次。省略可）: 補足の文のテキストキー。自動の説明の後に出ます。
- **AI:** 議長と友好的なら賛成します。そうでなければ、軍事力・技術・文化・諜報の順位、海沿いの都市の数、戦争の計画、指導者の性格から、自分に得かどうかで決めます。どちらでもなければ棄権します。AI の議長は、自分に得な法のうち、通りそうなものを提案します。
- Python: `CyGame.isVotePassed(eVote)`（法なら、今あるかどうか）・`isLaw(eVote)`・`getLawHelp(eVote)`・`isFreeSeas()`・`isNoNewWars()`・`isNoNewVassals()`・`isNoSpyMissions()`・`isNoHiddenNationality()`。

```xml
<iPopulationThreshold>75</iPopulationThreshold>
...
<Law>
	<iRepealThreshold>51</iRepealThreshold>
	<GameOptions>
		<GameOptionType>GAMEOPTION_NO_CITY_RAZING</GameOptionType>
	</GameOptions>
	<bNoNewWars>1</bNoNewWars>
</Law>
```

#### 国際会議（DIPLOVOTE_CONGRESS）（v3）

`CIV4VoteSourceInfos.xml` に、3 つ目の機関「国際会議」を足してあります（10 ターンごと）。使うには、建物の `DiploVoteType` に `DIPLOVOTE_CONGRESS` と書きます。この機関には事務総長を選ぶ決議がないので、選挙はなく、建物の持ち主がそのまま議長になります。建物のある都市が占領されると、占領した文明が議長になります。

`CIV4VoteInfo.xml` には、国際会議の 9 つの法があります。どれも人口の票の 51% で定まり（不戦条約だけ 75%）、51% で廃止されます。会議の建物がないゲームでは、何も起きません。

| 法 | 効果 |
|---|---|
| `VOTE_LAW_FREE_SEAS`（海洋の自由） | `bFreeSeas` と `bFreeTrade` |
| `VOTE_LAW_NO_RAZING`（都市を焼くな） | `GAMEOPTION_NO_CITY_RAZING` |
| `VOTE_LAW_NO_TECH_BROKERING`（発明の保護） | `GAMEOPTION_NO_TECH_BROKERING`。法の前に得た技術は、そのまま取引できる。 |
| `VOTE_LAW_NO_CITY_FLIPPING`（領土の保全） | `GAMEOPTION_NO_CITY_FLIPPING` |
| `VOTE_LAW_NO_NEW_WARS`（不戦条約） | `bNoNewWars` |
| `VOTE_LAW_PERMANENT_ALLIANCES`（集団安全保障） | `GAMEOPTION_PERMANENT_ALLIANCES` |
| `VOTE_LAW_NO_NEW_VASSALS`（属国の禁止） | `bNoNewVassals` |
| `VOTE_LAW_NO_SPY_MISSIONS`（諜報の禁止） | `bNoSpyMissions` |
| `VOTE_LAW_NO_HIDDEN_NATIONALITY`（国籍秘匿の禁止） | `bNoHiddenNationality` |

会議の建物の例。`bPrereqMetAllCivs` は [building-civ.md](building-civ.md) を参照。

```xml
<BuildingInfo>
	<BuildingClass>BUILDINGCLASS_EXAMPLE_CONGRESS</BuildingClass>
	<Type>BUILDING_EXAMPLE_CONGRESS</Type>
	...
	<PrereqOrTraits>
		<TraitType>TRAIT_EXAMPLE_JURIST</TraitType>
	</PrereqOrTraits>
	<bPrereqMetAllCivs>1</bPrereqMetAllCivs>
	...
	<DiploVoteType>DIPLOVOTE_CONGRESS</DiploVoteType>
	...
</BuildingInfo>
```
