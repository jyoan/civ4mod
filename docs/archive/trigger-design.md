# Python なしで書けるトリガーの設計案（V3）

> **保管（2026-12-31）: 段階 A〜D はすべて実装済み。今の使い方は `docs/manual/ja/actions.md`、作りは `docs/tags/actions.md`。**

2026-12-20 の設計。同じ日にユーザーが下の「決定」を確認し、段階 A から作る。

段階 A（志向）と段階 B（ユニットと昇進）は同じ日に実装した。できたものの使い方は `docs/manual/ja/actions.md`、作りは `docs/tags/actions.md`。そのあとの C1・C2（ほかの Info）と D（入門の章と見本）も同じ日に終えた。設計から変えた点は、それぞれの「段階 〜 で変えた点」。

## 狙い

「いつ・どんなときに・何が起きるか」を、Python を書かずに XML だけで書けるようにする。説明文も自動で出す。

実在の文明の志向とユニットのフック 28 件（2.0 時点）で数えると、**12 件が XML だけで書ける**。残り 16 件のほとんどは、優先地域・暦の偉人・徴兵やゲリラの計算など、その文明だけの仕組みなので Python のまま残す。Python のフックはなくさない。

## 形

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

- 1 つの `Action` は、`When`（いつ。1 つ）、`If`（条件。省略すると常に）、`Do`（効果）からなる
- `If` に書いた条件は**すべて**満たす必要がある。一覧（`BuildingClasses` など）は、どれか 1 つに当てはまればよい
- `Do` に書いた効果は**すべて**起きる
- 「A または B のとき」は `Action` を 2 つ書く
- `When` の名前は、今の Python のフックの名前から `Py` を取ったもの。覚える名前は 1 組で済む
- 名前に `Trigger` や `Event` を使わないのは、BtS のランダムイベント（`EventTriggerInfo`・`EventInfo`）と紛らわしいため。`Action`・`When`・`If`・`Do` は、どの Schema ともぶつからないことを確かめた

### 例

| やりたいこと | 今の Python | 新しい形 |
|---|---|---|
| 首都を建てたら斥候 1 体 | `pCity.isCapital() and createUnits(pPlayer, 'UNITCLASS_SCOUT', 1, pCity.plot())` | `OnCityFounded` / `bCapital` / 斥候 1 |
| 蛮族以外の都市を征服したら黄金時代（半分の長さ） | `bConquest and not gc.getPlayer(iOldOwner).isBarbarian() and startGoldenAge(pPlayer, 50)` | `OnCityAcquired` / `bConquest`・`bBarbarian` 0 / `iGoldenAgePercent` 50 |
| 宣戦されたら 5 ターンだけ志向を得る | `gainTraitForTurns(pPlayer, 'TRAIT_GREAT_RETURN', scaleBySpeed(5, 'GoldenAge'))` | `OnWarDeclared` / なし / 期間つきの志向 5 ターン |

自動で出る説明文の例: 「穀物庫・水道橋を建てたとき: 都市の人口 +1」。

## いつ（`When`）

### 志向

今ある 50 のフックがそのまま使える。どれも最後は `CvPlayer::callTraitPythonHook` の 1 か所を通り、都市・ユニット・タイルも渡しているので、そこに差し込めば全部で動く。

### ユニットと昇進（ユーザーの案から）

今はユニットと昇進で使えるものがばらばらなので、**両方で同じ一覧**にする。Python のフック（`PyOn〜`）と `Actions` の両方で使えるようにする。

| `When` | いつ | ユニット | 昇進 |
|---|---|---|---|
| `OnCreated` | ユニットが作られた | 今もある | 追加 |
| `OnDeath` | 死んだ・解散した | 今もある | 追加 |
| `OnCombatWin` | 戦闘で敵を倒した（**kill**） | 追加 | 今もある |
| `OnCombatLoss` | 戦闘で負けた | 追加 | 今もある |
| `OnBeginTurn` | ターンの初め | 追加 | 今もある |
| `OnMove` | 1 タイル動いた（**moving**） | 追加 | 追加 |
| `OnImprovementBuilt` | 施設や道を作り終えた（**build**） | 追加 | 追加 |
| `OnPillage` | 略奪した | 追加 | 追加 |
| `OnCityCaptured` | 都市を占領した | 追加 | 追加 |
| `OnPromoted` | 昇進を得た | 追加 | 追加（その昇進を得たとき） |
| `OnWithdraw` | 戦闘から撤退した | 追加 | 追加 |

注意すること:

- 戦闘のフックの名前は、今は志向が `PyOnCombatWon`・`PyOnCombatLost`、昇進が `PyOnCombatWin`・`PyOnCombatLoss` と違っている。`When` ではどちらの綴りでも受け付ける
- **`OnMove` は 1 歩ごとに呼ばれる**。何も書いていないユニットには負担がかからないよう、持っている昇進の数え直し（`updatePromotionCounts`）のときに印を付けておき、印のあるユニットだけ調べる。空輸・降下・押し出しのような瞬間移動では呼ばない
- `OnMove` の最中はグループで移動している途中なので、ユニットをその場で消す効果は使えない（BtS の遅延死を使う）
- 「作業が終わった」ときだけ呼び、途中のターンでは呼ばない
- 都市が**ユニットを生産した**ときは、志向の `OnUnitBuilt`（今もある）を使う

### そのほか（あとの段階）

- 建物: `OnBuilt`・`OnBeginTurn`（今もある）に、`OnCityAcquired`（建物のある都市を得た）・`OnLost` を足す
- 技術・社会制度: 今ある 3 つを `Actions` でも使えるようにする
- 新しく足す: 宗教・企業（広まった・創始された）、プロジェクト（完成）、施設（できた・略奪された）
- 志向に足す候補: 資源を得た・失った、諜報任務の成功・失敗、決議の可決、ユニットのアップグレード

## 条件（`If`）

| 種類 | タグ | 備考 |
|---|---|---|
| プレイヤー | 戦争中・平和・国教・時代・社会制度・技術・黄金時代・都市数・資源・属国など 23 種 | `ConditionalFreeTraits` の条件をそのまま使う |
| 都市 | 首都・海沿い・淡水・川・丘・海外・征服した・国教がある・人口など 10 種 | `CityCondition` をそのまま使う |
| ユニット | `UnitClasses`・`UnitCombats`・`Promotions`・`Domains`・`iMinLevel`・`bWounded` | 新規 |
| タイル | `Terrains`・`Features`・`Improvements`・`bHills`・`bOwnTerritory`・`bRivalTerritory`・`bInCity` | 新規。`OnMove` で特に使う |
| 出来事の中身 | `BuildingClasses`・`Techs`・`Religions`・`Projects`・`Civics`・`bConquest`・`bFirst`・`bAggressor`・`bAttacker`・`bBarbarian` | 新規。その出来事が持つものだけ書ける |
| 回数 | `iChance`（%）・`iEveryTurns`・`iEveryTimes`（N 回に 1 回）・`iMaxTimes`（1 ゲームに何回まで）・`bOncePerTurn` | 新規。後の 3 つは回数をセーブする |

出来事に合わない条件（`OnTechAcquired` に `BuildingClasses` など）を書くと、`check_refs` と `xml.log` に出す。黙って無視しない。

## 効果（`Do`）

「誰に」は出来事から決まる。出来事に都市があればその都市、なければ首都。ユニットはその出来事のユニット。変えたいときだけ `<Target>` を書く（`CAPITAL`・`ALL_CITIES`・`OPPONENT`）。

| 種類 | 効果 | 段階 |
|---|---|---|
| プレイヤー | 資金、黄金時代（長さの %）、志向（永続・期間つき）、研究の蓄積、偉人ポイント | 1 |
| 都市 | 人口、生産、食料、文化、建物、布教ユニット・企業の幹部（出来事の宗教・企業）、不満・幸福（期間つき） | 1 |
| ユニットを作る | `UnitClass` と数（その文明の固有ユニットになる） | 1 |
| ユニット | 経験値、回復（%）、ダメージ、昇進を得る・失う、移動力の回復、その場で行動終了 | 2 |
| タイル | 施設・道・地形の特徴を置く、消す | 2 |
| 知らせ | `Message`（テキストキー。省略すると標準の文） | 1 |
| Python | `<Python>` に式を 1 行。`If` の条件は XML で書き、効果だけ Python にできる | 1 |

- 数値をゲーム速度で変えるときは `<SpeedScale>Train</SpeedScale>` のように書く（今の `scaleBySpeed` と同じ）。省略すると書いた数のまま
- 最後の `<Python>` は、XML だけでは足りなくなった人が、全部を書き直さずに済むための出口

## 説明文

`When`・`If`・`Do` のそれぞれに短い文を用意し、つないで 1 行にする。都市とプレイヤーの条件の文は今あるもの（`getCityConditionText`・`getConditionalFreeTraitConditions`）を使う。志向・ユニット・昇進の説明とペディアに自動で出るので、`Help` を手で書かなくてよい。自動の文を出したくないときは `<bHidden>1</bHidden>`。

## 作り

- 新しいファイル `CvActions.h`・`CvActions.cpp` に、読み込み・条件・効果・説明文をまとめる。志向・ユニット・昇進は、一覧を 1 つ持って呼ぶだけにする（ほかの Mod に移植しやすい）
- 型の名前（`BUILDINGCLASS_〜` など）は、すべての XML を読み終えてから番号に変える。志向より後に読まれる Info でも、順番を気にせず書ける
- 乱数はゲームの同期乱数を使い、全員のコンピューターで同じ順に動かす（マルチプレイ）
- 効果がまた同じ出来事を起こして止まらなくなるのを防ぐため、動いている最中の同じ `Action` は呼ばない
- 同じ出来事では、`Actions` を先に、Python のフックを後に動かす
- AI も同じ効果を得る。AI が狙って使うコードは足さない（2026-12-23: AI が Info を選ぶときの価値だけは、`Action` の `iAIValue` で書けるようにした。`docs/tags/actions.md`）

## 作る順番

| 段階 | 内容 | 規模 |
|---|---|---|
| A | 仕組みの本体。志向の 50 の出来事、表の「段階 1」の効果、説明文、検査、検証用の志向、マニュアル（日英） | 大 |
| B | ユニットと昇進。上の 11 の出来事（Python のフックも）、「段階 2」の効果、ユニットとタイルの条件 | 中 |
| C | 建物・技術・社会制度、新しく宗教・企業・プロジェクト・施設 | 中 |
| D | マニュアルの入門の章（「最初の志向を作る」）と、コピーして使える見本 10 個ほど | 小 |

ユニットと昇進のフックを先に使いたければ、B のうち Python のフックの部分だけを A より前に作れる（小さい）。

## 決定（2026-12-20 ユーザー）

1. 形と名前は `Actions`／`When`／`If`／`Do`
2. 順番は A → B → C → D
3. `OnMove` は 1 歩ごとに呼ぶ。`bOncePerTurn` で 1 ターンに 1 回に絞れるようにする
4. 今の文明の 12 件は書き換えない。新しい文明から使う
5. CLAUDE.md の方針に「`Actions` で書けるものは `Actions`、書けないものだけ Python」を足す。ゲーム速度で変わる値も、`SpeedScale` を付ければ `Actions` に書いてよい

## 段階 A で変えた点

- `bNotBarbarian` はやめて、はい・いいえの条件はすべて 3 状態にした（1 = そうである、0 = そうでない、タグなし = どちらでも）。`<bBarbarian>0</bBarbarian>` と書く。`bConquest` などでも「〜以外」を書けるようになった
- `iEveryTimes`（N 回に 1 回）を足した
- `Target` が `ALL_CITIES` のとき、`Do` の中の `CityCondition` で都市を選べる
- 不満は `iAngerTurns`、幸福は `iHappyTurns`（どちらもターン数）
- 間違いのある Action はメッセージボックスと `xml.log` に出し、その Action だけを止める

## 段階 B で変えた点

- ユニットとタイルの条件は `If` の直下ではなく、`UnitCondition`・`OpponentCondition`・`PlotCondition` の中に書く。`If` の直下の `Promotions`・`Improvements` は「得た昇進」「作った施設」で、「持っている昇進」「タイルにある施設」と名前がぶつかるため。相手のユニットの条件も書けるようになった
- タイルの条件に `Routes`・`bRiver`・`bCoastal`、ユニットの効果に `bKillUnit`（使い切る）を足した
- 志向の `Actions` でも、ユニットやタイルのある出来事なら、ユニットとタイルの条件と効果を使える
- 新しいユニットは、都市のない出来事では、首都ではなく自分のユニットのタイルに出る（志向の `OnCombatWon` なども変わった）
- `OnBeginTurn` はターンの処理の最後に移した（移動力を足しても消えないように）。昇進の今までの `PyOnBeginTurn` も同じ
- `PyCondition` でも、出来事のフックの名前（`pUnit`・`pPlot` など）を全部使える
- `OnMove` の印（書いていないユニットを調べない工夫）は、昇進の数え直しには付けず、Info ごとに「その出来事があるか」を先に見る形にした
- 回数はユニット 1 体ごとに数え、アップグレードで引き継ぐ
- `StackPromotions` の付け外しでは `OnPromoted` を起こさない（1 歩ごとに付いたり外れたりするため）

## 段階 C の設計案（2026-12-20。決定待ち）

建物・技術・社会制度・宗教・企業・プロジェクト・施設の `Info` に、ユニット・昇進と同じ形で `Actions` と Python のフックを足す。

### 形

- 書き方は段階 B と同じ。`<Actions>` と、同じ出来事の `PyOn〜` の両方を書ける。条件・効果の種類は増やさない（今ある `If`・`Do` をそのまま使う）。
- 志向と違い、`Info` の `Actions` は、その `Info` に出来事が起きたら**だれにでも**動く。建物なら、その都市の持ち主。AI も同じ効果を得る（段階 A・B と同じく、AI は狙って行動しない）。
- `When` の表に、その `Info` 自身を表す引数（建物の `BuildingClasses` など）は持たせない。「この建物が建ったとき」は `Info` に書いた時点で決まっているため。書くと「この出来事には使えない」と出る。
- 今ある Python のフックのタグ（`PyOnBuilt`・`PyOnBeginTurn`・`PyOnDiscovered`・`PyOnAdopt`・`PyOnRevoke`）は名前も呼ばれる時点も変えない。実在の文明の XML は書き換えなくてよい。

### 出来事（`When`）

動くプレイヤーは、その出来事の主役。`Target` を書かなければ、効果は主役と、出来事の都市（なければ首都）に起きる。名前は `pPlayer` に続く Python の名前。

| Info | `When` | いつ | 主役 | 名前 | 今 |
|---|---|---|---|---|---|
| 建物 | `OnBuilt` | 都市が生産で完成させた（無料の建物・イベント・Python は含まない） | 都市の持ち主 | `pCity`, `eBuilding` | あり |
| 建物 | `OnBeginTurn` | 毎ターン、その建物を持つ都市ごとに（陳腐化していないとき）。成長と生産の前 | 持ち主 | `pCity`, `eBuilding` | あり |
| 建物 | `OnCityAcquired` | その建物のある都市を得た（征服・取引・文化）。残った建物だけ | 新しい持ち主 | `pCity`, `eBuilding`, `iOldOwner`, `bConquest`, `bTrade` | 新 |
| 建物 | `OnCityLost` | その建物のある都市を失った（破壊を含む） | 元の持ち主 | `pCity`（相手の都市。破壊されたらなし）, `eBuilding`, `iNewOwner`, `bConquest`, `bTrade` | 新 |
| 技術 | `OnDiscovered` | チームが得た。チームの各プレイヤーに 1 回、技術の効果のあと | そのプレイヤー | `eTech`, `bFirst` | あり |
| 社会制度 | `OnAdopt` | 採用した | 採用したプレイヤー | `eCivic` | あり |
| 社会制度 | `OnRevoke` | やめた（やめるほうが先） | 同上 | `eCivic` | あり |
| 社会制度 | `OnBeginTurn` | 採用している間、毎ターン | 同上 | `eCivic` | 新 |
| 宗教 | `OnFounded` | 創始された | 創始したプレイヤー | `pCity`（聖都）, `eReligion` | 新 |
| 宗教 | `OnSpread` | 都市に広まった | 都市の持ち主 | `pCity`, `eReligion` | 新 |
| 企業 | `OnFounded` | 創始された | 創始したプレイヤー | `pCity`（本社）, `eCorporation` | 新 |
| 企業 | `OnSpread` | 都市に広まった | 都市の持ち主 | `pCity`, `eCorporation` | 新 |
| プロジェクト | `OnBuilt` | 都市が完成させた | 都市の持ち主 | `pCity`, `eProject` | 新 |
| 施設 | `OnBuilt` | 労働者が作り終えた | 作ったプレイヤー | `pPlot`, `pUnit`, `eImprovement` | 新 |
| 施設 | `OnPillage` | 略奪された（略奪した側） | 略奪したプレイヤー | `pPlot`, `pUnit`, `eImprovement`, `iPlotOwner` | 新 |
| 施設 | `OnPillaged` | 略奪された（された側） | タイルの持ち主 | `pPlot`, `eImprovement`, `iPillager` | 新 |

- 技術には `OnBeginTurn` を足さない。「持っている間ずっと」は、ほかのタグで書ける。
- 施設には `OnBeginTurn` を足さない。マップ上の全施設を毎ターン調べることになり、重い。
- 国教の採用は、志向の `OnStateReligionChanged` がある。宗教 `Info` には足さない。

### 条件と効果

- `CityCondition`: 都市のある出来事ではその都市、ないもの（技術・社会制度・施設）では首都。
- `PlotCondition`: 施設の出来事と、建物・プロジェクト・宗教・企業の都市のタイル。
- `UnitCondition`: 施設の `OnBuilt`・`OnPillage`（作った・略奪したユニット）。
- ユニットへの効果は、同じ施設の出来事でだけ使える（作ったユニットに経験値など）。タイルへの効果は、都市以外のタイルで使える（作った施設の上に道を敷くなど）。
- 新しいユニットが出る場所は、今のまま: 出来事の都市 → 自分のユニットのタイル → 首都。

### 回数のセーブ

- 建物: **都市ごと**。`CvCity` の保存ブロックに足す。都市が持ち主を変えると数え直す（征服した都市で、もう一度 1 回目から）。
- ほかの `Info`: **プレイヤーごと**。`CvPlayer` の記録（志向と同じ入れ物）に、`ActionOwnerTypes` の末尾へ新しい種類を足す。
- `Info` のキャッシュ: `CvBuildingInfo`・`CvTechInfo`・`CvCivicInfo`・`CvImprovementInfo` のブロックの `uiFlag` を上げる。古いキャッシュは、今のフックの文字列から読む（ユニットと同じ）。宗教・企業・プロジェクトにはキャッシュがない。

### 作り

- 新しいクラス `CvInfoEvents`（`CvInfoEvents.h`・`.cpp`）。作りは `CvUnitEvents` と同じ（フックの文字列と `CvActionList`）。出来事の表は、`Info` の種類ごとのマクロの一覧。確認済みの `CvUnitEvents` には触らない。
- `Actions` の `When` の表（`CvActions.cpp`）に、種類ごとの表を足す。
- 呼び出す場所:

| 出来事 | 場所 |
|---|---|
| 建物の `OnBuilt`・`OnBeginTurn` | `CvCity.cpp` の 2 か所（今あるフックの所） |
| 建物の `OnCityAcquired`・`OnCityLost` | `CvPlayer::acquireCity`（志向の `OnCityAcquired`・`OnCityLost` の所） |
| 技術 | `CvTeam::setHasTech` |
| 社会制度 | `CvCivicSlots.cpp` の採用・やめる所。`OnBeginTurn` は `CvPlayer::doTurn` |
| 宗教・企業 | 志向の `OnReligionFounded`・`OnReligionSpread`・`OnCorporationFounded`・`OnCorporationSpread` の所 |
| プロジェクト | `CvCity.cpp` の完成の所（志向の `OnProjectBuilt` の隣） |
| 施設 | `CvUnit::build`・`CvUnit::pillage`（ユニットの `OnImprovementBuilt`・`OnPillage` の隣） |

- 説明文: `parseActions` を、建物・技術・社会制度・宗教・企業・プロジェクト・施設のヘルプの関数（ペディアも）から呼ぶ。
- Python: `CvHookInterface.py` に `Info` の種類ごとの名前の表を足し、今の `onBuildingBuilt` などの関数をその 1 つにまとめる。`CvHookErrors.py` と `check_hooks.py` も同じ表を読む。
- Schema: `CIV4BuildingsSchema.xml`・`CIV4TechnologiesSchema.xml`・`CIV4GameInfoSchema.xml`（社会制度・宗教・企業・プロジェクト）・`CIV4TerrainSchema.xml`（施設）に、`If`・`Do` の要素（96 個）を足す。この 4 つには、同じ名前の要素がすでに 2〜7 個ある（`FreeTraits`・`TechType`・`CivicType` など）。定義が同じなら重ねず、違えば合わせる。4 回手で写すと食い違うので、**共通の部分を 1 つのファイルに置き、`tools\make_actions_schema.py` が 6 つの Schema（志向・ユニットも）の目印のあいだに差し込む**。`check_hooks.py` は、差し込んだ部分が共通のものと同じかも調べる。
- 検証用データ: 小さな検証用の `Info` を種類ごとに足す（`BUILDING_TEST_EVENTS` など。志向 `TRAIT_TEST_EVENTS` を持つプレイヤーだけが使える）。宗教と企業の検証には、創始する検証用の技術と、広める検証用のユニットも要る。`CIV4ReligionInfo.xml` はまだ Mod に無いので、元のファイルをコピーして、未改変のままコミットしてから編集する。

### 段階の分け方（提案）

| 段階 | 内容 | 規模 |
|---|---|---|
| C1 | `CvInfoEvents`、建物・技術・社会制度（今のフックを移す。新しい出来事は建物の 2 つと社会制度の `OnBeginTurn`）、Schema の共通化ツール、検証用データ | 大（段階 B と同じくらい） |
| C2 | 宗教・企業・プロジェクト・施設（出来事とフックを新しく足す）、検証用データ（宗教と企業が重い） | 中 |

C1 のあとでユーザーが確認してコミットし、C2 に進む。

### 決定（2026-12-20 ユーザー）

6 つとも提案どおりに決まった。

1. 段階を C1・C2 に分けるか（提案: 分ける）。
2. 建物の回数を都市ごとにし、都市が持ち主を変えたら数え直すか（提案: そうする）。
3. 建物の `OnBuilt` は、今のフックと同じ「生産で完成」だけにするか。無料の建物・イベントでも起こすなら、別の出来事（`OnAdded` など）にする（提案: 今のまま。別の出来事は足さない）。
4. 社会制度に `OnBeginTurn` を足すか。技術・施設には足さない（提案: 社会制度だけ足す）。
5. 新しい `Info`（宗教・企業・プロジェクト・施設）にも Python のフックを足すか（提案: 足す。同じ表から自動で出る）。
6. Schema の共通化ツールを作るか（提案: 作る）。

## 段階 C1 で変えた点

2026-12-20。建物・技術・社会制度の `Actions` と、今あるフックの付け替え。仕様は `docs/tags/actions.md`（段階 C1 の項）と `docs/manual/ja/actions.md`。

- 汎用の `CvInfoEvents`（`CvInfoEvents.h`・`.cpp`）。`CvUnitEvents` と同じ作り（式の文字列と `CvActionList`）で、Info の種類ごとの出来事の表（`g_aszBuildingEventTags` など）を使う。種類は `ActionOwnerTypes` の末尾に足した（`ACTION_OWNER_BUILDING`・`TECH`・`CIVIC`）。C2 の種類も同じように足せる。
- 今のフック `PyOnBuilt`・`PyOnBeginTurn`・`PyOnDiscovered`・`PyOnAdopt`・`PyOnRevoke` は、名前も呼ばれる時点もそのまま、`CvInfoEvents` に移した。式の文字列のメンバと getter（`getPyOnBuilt` など）、`doBuildingPythonHook`・`doTechPythonHook`・`doCivicPythonHook`、Python の `onBuildingBuilt` などの関数は無くなった。キャッシュは、古い形のものも読める（ブロックの `uiFlag`: 建造物 20、技術 4、社会制度 12）。
- 新しい出来事: 建造物の `OnCityAcquired`・`OnCityLost`、社会制度の `OnBeginTurn`。
- 決定のとおり: 建造物の回数は都市ごと（`CvCity` のブロックの `uiFlag` 2。`OnBuilt`・`OnBeginTurn` だけ。都市が持ち主を変えると新しい都市なので数え直し）、技術と社会制度はプレイヤーごと。`OnBuilt` は生産で完成したときだけ。技術と施設には `OnBeginTurn` を足さない。
- Python の呼び出しは `onInfoHook` / `isInfoHookTrue` の 1 組（先頭に種類の名前）。引数の名前は `INFO_HOOK_ARGUMENTS`。Info 自身（`eBuilding`・`eTech`・`eCivic`）は出来事の引数ではなく、`iInfo` から付く。
- Schema: `tools\actions_schema.xml` と `tools\make_actions_schema.py`（`--check` は check_hooks が呼ぶ）。ユニットのスキーマの section を、この仕組みに置き換えた（中身は同じ）。建造物のスキーマでは `PrereqBuildingClass` が別の意味なので、建造物の Action では使えない。
- 検証用データ: `BUILDING_TEST_EVENTS`・`BUILDINGCLASS_TEST_EVENTS`・`TECH_TEST_EVENTS`、`CIVIC_TEST_EVENTS` に Action と Python のフック。
- 残り: C2（宗教・企業・プロジェクト・施設）、D（初心者向けの章と 10 個ほどの見本）。

## 段階 C2 の作業計画（2026-12-20。決定済み）

宗教・企業・プロジェクト・施設の `Actions` と Python のフック。出来事の表（段階 C の設計案の表）は決まっているので、ここは作る順番、C1 で分かったこと、検証用データ、決める点。

### 出来事（表のとおり）

| Info | `When` | 呼ぶ場所（今ある志向のフックの隣） | Python の名前（`Info` 自身は除く） |
|---|---|---|---|
| 宗教 | `OnFounded` | `CvPlayer::foundReligion`（聖都が決まったあと。`PyOnReligionFounded` の所） | `pCity`（聖都） |
| 宗教 | `OnSpread` | `CvCity::setHasReligion`（`bAnnounce` のときだけ。`PyOnReligionSpread` の所） | `pCity` |
| 企業 | `OnFounded` | `CvGame::makeCorporationFounded`（本社の都市があるとき） | `pCity`（本社） |
| 企業 | `OnSpread` | `CvCity::setHasCorporation`（`PyOnCorporationSpread` の所） | `pCity` |
| プロジェクト | `OnBuilt` | `CvCity.cpp` の完成の所（`PyOnProjectBuilt` の所） | `pCity` |
| 施設 | `OnBuilt` | `CvUnit::doImprovementBuiltEvent`（ユニットの `OnImprovementBuilt` の所。施設ができたときだけ。道だけのときは起きない） | `pPlot`, `pUnit` |
| 施設 | `OnPillage` | `CvUnit::pillage`（略奪された施設があるとき。道だけのときは起きない） | `pPlot`, `pUnit`, `iPlotOwner` |
| 施設 | `OnPillaged` | 同じ所（持ち主が別のプレイヤーのとき。主役は持ち主） | `pPlot`, `iPillager` |

- どれも、ゲーム開始前とワールドビルダーでは起こさない（志向のフックと同じ）。`Info` の出来事のあと（Action が先、フックが後）は C1 と同じ。
- 志向のフックの隣に足すので、同じ出来事を志向の `Actions` と `Info` の `Actions` の両方に書くと、志向のほうが先に動く。

### C1 で分かったことの反映

- **種類を足す手順は済んでいる**（`CvInfoEvents.h` の先頭）: `ActionOwnerTypes` の末尾に 4 つ（`ACTION_OWNER_RELIGION`・`CORPORATION`・`PROJECT`・`IMPROVEMENT`）、`g_aInfoEventKinds` に 4 行、列挙とタグの表、`CvActions.cpp` の表、`INFO_HOOK_ARGUMENTS`、`CvHookErrors.py` の `allHookExpressions`。`isInfoEventOwner` は「`ACTION_OWNER_BUILDING` 以降」なので、そのまま使える。
- **Schema の共通の部分は 5 つの Schema にもう入っている**（GameInfo と Terrain も段階 C1 で書き込んだ）。足すのは、`ReligionInfo`・`CorporationInfo`・`ProjectInfo`（GameInfo）と `ImprovementInfo`（Terrain）への `PyOn〜` の宣言と `Actions` の要素だけ。
- 宗教・企業の `Info` には、ブロックの関数（`readTraitWorkshop` など）がまだない。`CvInfoBlocks.cpp` に作り、BtS の `read` から 1 行で呼ぶ。プロジェクトは `readTraitWorkshop` がある。施設はキャッシュ（`read` / `write` の `uiFlag` を 1 つ上げる。古いキャッシュには出来事がないので読み飛ばすだけ）。宗教・企業・プロジェクトにはキャッシュがない。
- Python の定義（`.def`）は、`CyInfoInterface3.cpp` が上限に近い（C1204）ので、宗教・企業・プロジェクトは `CyInfoInterface4.cpp` に書く。施設は `CyInfoInterface2.cpp` のまま足せるか、ビルドで確かめる。
- 回数は、全部プレイヤーごと（`CvPlayer` の記録。保存の形は変わらない）。都市ごとにするものは無い。
- **ワールドビルダーでは出来事が起きない**ので、検証は実際に遊んで起こす。検証用の技術を研究できるようにしたのと同じ。

### 作る順番

1. C++: `ActionOwnerTypes`・`CvInfoEvents`（列挙・タグ・種類の表）・`CvActions.cpp` の表と名前・`CvInfos.h` のメンバーと getter（4 クラス）・`CvInfoBlocks.cpp`・`CvInfoTags.cpp`・`CvXMLLoadUtilitySet.cpp` の解決・`CyInfoInterface*` の `.def`・呼ぶ場所 7 か所・ヘルプ（`setReligionHelp`・`setCorporationHelp`・`setProjectHelp`・`setImprovementHelp` から `parseActions`）・`TXT_KEY_ACTION_〜`。
2. Python: `INFO_HOOK_ARGUMENTS` に 4 種類、`CvHookErrors.py`、`check_hooks.py`（表の照合）。
3. Schema: `PyOn〜` の宣言と要素、`Actions`。`make_actions_schema.py --check`。
4. XML と検証用データ（下）。`CIV4ReligionInfo.xml` は Mod にまだ無いので、`<BTS>` から複製する。**未改変の複製を先にコミットする**（編集前の複製をスクラッチパッドに残し、コミットのときに先にそれだけを 1 件にして、続けて編集を 1 件にする）。
5. ドキュメント: マニュアル（ja / en）の `actions.md` に表と節、`docs/tags/actions.md`・`docs/tags/` の宗教・企業・プロジェクト・施設の項、`docs/test-data*.md`、`docs/trigger-design.md`（「段階 C2 で変えた点」）。
6. ビルド・3 つの検査・キャッシュを消す・起動。ユーザーの確認のあと、test-log・コミット・push・civ-design へのマージ・配置。

### 検証用データ

建物・技術・社会制度は志向 `TRAIT_TEST_EVENTS`（社会制度 `CIVIC_TEST_EVENTS`）を持つプレイヤーだけが使えた。宗教・企業は創始と伝播が全プレイヤーに起きるので、この `Info` を使うのは検証用の技術を研究したときだけにする（`AI 評価 -10000`）。

| 新しい `Info` | 中身 |
|---|---|
| `TECH_TEST_FOUNDING`（検証用技術（創始）） | 研究できる。研究すると検証用の宗教と企業を創始する（`TechPrereq`）。`iGridX` 1・`iGridY` 20 |
| `RELIGION_TEST_EVENTS`（検証用宗教） | 複製元は既存の宗教。`OnFounded` 資金 +71、`OnSpread` 資金 +72（聖都以外）、Python のフック。創始者に検証用宣教師を 2 人（`FreeUnitClass`） |
| `CORPORATION_TEST_EVENTS`（検証用企業） | `OnFounded` 資金 +73、`OnSpread` 資金 +74、Python のフック。創始者に検証用経営者を 2 人 |
| `UNITCLASS_TEST_MISSIONARY`・`UNIT_TEST_MISSIONARY`、`UNITCLASS_TEST_EXECUTIVE`・`UNIT_TEST_EXECUTIVE` | 検証用宗教・企業を広める（`ReligionSpreads` / `CorporationSpreads`）。外観は既存の宣教師・経営者 |
| `PROJECT_TEST_EVENTS`（検証用プロジェクト（Actions）） | 志向 `TRAIT_TEST_EVENTS` が前提。`OnBuilt` 資金 +75 と、その都市の `CityCondition` の例 |
| `IMPROVEMENT_TEST_EVENTS`（検証用施設（Actions））と `BUILD_TEST_EVENTS` | 検証用労働者が作れる。`OnBuilt` 資金 +76 と作ったユニットに経験値、`OnPillage` 資金 +77、`OnPillaged` 資金 +78 |

- 数字は C1 と同じく、すべて違う値にする（メッセージの数でどの Action が動いたか分かる）。Python のフックは `[検証] …` と出る。
- 確かめ方: 検証用文明で `TECH_TEST_FOUNDING` を研究する（宗教と企業の `OnFounded`）→ 宣教師・経営者で都市に広める（`OnSpread`）→ 検証用プロジェクトを作る → 検証用労働者で施設を作る（`OnBuilt`）→ 検証用の戦士で略奪する（`OnPillage`）。`OnPillaged` は AI の国境内の施設を略奪されるか、自分の施設を AI に略奪される必要がある（難しければ省略。持ち主が違うことの確認は、`iPlotOwner` の値のメッセージで）。

### 決める点

1. **検証用の技術を新しく足すか**。提案: 足す（`TECH_TEST_FOUNDING`）。C1 で確認済みの `TECH_TEST_EVENTS` に、宗教と企業の創始を付けない。
2. **広めるユニットを検証用に足すか**。提案: 足す（宣教師・経営者の 2 種類のユニットとクラス）。足さないと、宗教は自然の伝播を待つだけになり、企業は確かめられない。
3. 検証用の宗教を足すと、宗教の数が 1 つ増える。ゲームの宗教の一覧（ペディア・都市の画面）に出る。**検証用 Info だけの影響なので許す**（既存の検証用データ（技術・建物）と同じ扱い）。ペディアと都市画面で宗教が 8 つのときの表示に問題があれば、確かめて直す。

### 決定（2026-12-20 ユーザー）

「決める点」の 3 つとも提案どおり（検証用の技術を足す・広めるユニットを足す・検証用の宗教が一覧に出るのを許す）。

### リスク

- 宗教・企業の `Info` は元の XML の項目が多い（宗教は `Button`・`Image` など）。複製して名前と数値だけを変える。アイコンの文字（`GameFont`）は、宗教・企業を足した順に升が決まるので、複製しただけでは別の企業の絵がずれる（実際にずれた。2026-12-20）。複製した検証用には `FontSymbolOf` で複製元の記号を借りる。
- 宗教が 1 つ増えることによる、Python の画面（ペディア・宗教の画面）の固定長の配列がないか。`CvHookErrors`・`PythonErr.log` で確かめる。
- 企業の伝播（`CvUnit::spreadCorporation`）が、前提の資源を要るか。複製元の資源の前提を外した検証用企業にする。

## 段階 C2 で変えた点

2026-12-20。宗教・企業・プロジェクト・施設の `Actions` と Python のフック。仕様は `docs/tags/actions.md`（段階 C2 の項）と `docs/manual/ja/actions.md`。

- C1 の `CvInfoEvents` に 4 種類を足しただけ（種類を足す手順は `CvInfoEvents.h` の先頭のとおりで済んだ）。`ActionOwnerTypes` の末尾に 4 つ、列挙とタグの表、`CvActions.cpp` の表と名前、`CvInfos.h` のメンバーと getter、`CvXMLLoadUtilitySet.cpp` の解決、`CyInfoInterface4.cpp` の `.def`、`INFO_HOOK_ARGUMENTS`、`CvHookErrors.py`、`check_hooks.py`。
- 施設だけは、出来事の引数にユニットとタイルを入れた（`OnBuilt`: `pUnit`, `pPlot`、`OnPillage`: ＋ `iPlotOwner`、`OnPillaged`: `pPlot`, `iPillager`）。`UnitCondition` とユニットへの効果が使える。計画の表では `pPlot`, `pUnit` の順だったが、ユニットの出来事に合わせてユニットを先にした。
- Action が `bKillUnit` でユニットを消せるので、施設の出来事を呼ぶ関数は「ユニットがまだあるか」を返し、あとのユニットの出来事と `kill(true)`（`CvUnit::build` の `Kill` の作業）はそのときだけ行う。段階 B の `doImprovementBuiltEvent` もこの形にした。
- 宗教の `OnSpread` は、志向の `PyOnReligionSpread` と同じ条件（広まったと知らされるとき）。創始のときの聖都にも起きる。企業の `OnSpread` は、志向のフックにはないゲーム開始前・ワールドビルダーの除外を足した。
- `CIV4ReligionInfo.xml` を本体から複製した（未改変の複製を先に 1 件コミットし、検証用データを次のコミットにする）。
- 検証で見つけた直し（2026-12-20）: 検証用の宗教を足したので、フォントのシートの升が 2 つずれて、あとに並ぶ企業の記号が別の絵になった（都市の旗のアイコン）。新しいタグ `FontSymbolOf`（宗教・企業。別の宗教・企業の記号を借りて、升を取らない）で直した。civ-design の東インド会社（28・29 番目の升に絵がある）も、検証用の企業が先に升を取るとずれるので、検証用には必ず付ける。企業の検証用は、前提の資源が空だと広められなかったので `BONUS_TEST` にして、`TRAIT_TEST_EVENTS` の `FreeBonuses` で与える。
- 検証用データ: `TECH_TEST_FOUNDING`・`RELIGION_TEST_EVENTS`・`CORPORATION_TEST_EVENTS`・検証用宣教師と経営者（ユニットとクラス）・`PROJECT_TEST_EVENTS`・`IMPROVEMENT_TEST_EVENTS`・`BUILD_TEST_EVENTS`。
- 広めた側の出来事（2026-12-20 ユーザーの指示）: 宗教・企業の `OnSpread` は広まった都市の持ち主に起きるので、広めたユニットの持ち主のために、ユニットの出来事 `OnSpreadReligion`・`OnSpreadCorporation` を足した（`UNIT_EVENT_LIST` の末尾）。
- 残り: D（初心者向けの章と 10 個ほどの見本）。

## 段階 D の作業計画（2026-12-20。決定済み）

初心者向けの章と、コピーして使える見本 10 個。DLL・Schema・Python は変えない（マニュアルと、確かめるためのツールだけ）。記号（`GameFont`）を足しやすくする 2 つの案（DLL の升の割り当て、絵を貼るツール）は、この Mod の狙いから外れるので見送り（2026-12-20 ユーザー）。`FontSymbolOf` は残す。

### 作る章（日英）

1. `first-trait.md`「最初の志向を作る」。C++ も Python も知らない人が、上から順にまねすれば、自分の志向を持つ指導者で遊べるところまで。
   1. 作るもの: 「開拓者志向」（都市を建設すると労働者 1 体）。要るもの（配布物とテキストエディタだけ）
   2. Mod のフォルダを複製する（フォルダと `.ini` の名前、置き場所、拡張子の表示、`Program Files` の書き込みの許可）
   3. 志向を 1 つ足す（`CIV4TraitInfos.xml` の末尾に 12 行ほど）。`When`・`Do` の読み方
   4. 名前を付ける（自分のテキストファイルを 1 つ作る）
   5. 指導者に持たせる（`CIV4LeaderHeadInfos.xml` の `Traits` を 1 か所）
   6. 起動して確かめる（キャッシュを消す、指導者の選択画面で説明文を見る、都市を建てる）
   7. 育てる: `If` を足す（首都なら斥候 2 体）、いつも効くタグを足す（衛生 +1）。「出来事のときに 1 回」と「いつも」の違い
   8. うまくいかないとき（症状から探す表: 起動時の XML のエラー、`Actions of 〜` のメッセージ、`TXT_KEY_〜` のまま出る、何も変わらない、途中で落ちる）
   9. 次に読むもの（見本 → `actions.md` → 分野の章 → 最後に Python のフック）
2. `samples.md`「コピーして使える見本」。はじめに貼り方（新しい項目ごと貼るもの・今ある項目に `<Actions>` だけ足すもの）と、「やりたいこと → 元にする見本」の表。見本ごとに、できること・貼るファイル・XML・ゲームに出る説明文・変えてみるところ、の順。章の最後に「専用のタグと `Actions` のどちらで書くか」の早見表。
3. `README.md` の章の一覧のいちばん上に「はじめての人へ」の欄。`actions.md` の先頭から 2 つの章へリンク。

### 見本の一覧

どれも Python なし。下書きを作り、Schema の検査と `check_hooks` で誤りがないことを確かめた（20 個の Action）。

| | 見本 | 書く場所 | 起きること | 覚えられること |
|---|---|---|---|---|
| 1 | 祭り志向 | 新しい志向 | 劇場・コロシアムを建てると、全都市が 10 ターン幸福。黄金時代が始まると、全都市に食料 | 一覧の条件、`ALL_CITIES`、`SpeedScale` |
| 2 | 復讐志向 | 新しい志向 | 宣戦されると 10 ターンだけ攻撃志向を得る。都市を奪われると、首都に槍兵 2 体 | 期間つきの志向、`0` の条件、`CAPITAL` |
| 3 | 征服王志向 | 新しい志向 | 蛮族以外の都市を征服するたびに大将軍のポイントとその都市の文化。3 回目までは半分の長さの黄金時代も | 同じ出来事に 2 つの Action、`iMaxTimes` |
| 4 | 止まらない狂戦士 | 今あるユニット（ベルセルク） | 攻撃で勝つと体力が 30% 回復し、もう 1 歩動ける（1 ターンに 1 回） | ユニットへの効果、`bOncePerTurn` |
| 5 | よみがえる不死隊 | 今あるユニット（不死隊） | 戦闘で倒れても、30% の確率で首都に 1 体あらわれる | `iChance`、死ぬユニットに使える効果 |
| 6 | 略奪者 | 新しい昇進 | 略奪すると資金 +15 と回復。都市を占領すると資金 +50。戦闘に勝つと 25% で捕虜の労働者 1 体 | 昇進の作り方、兵科の指定、相手の条件 |
| 7 | 森の民 | 新しい昇進 | 森・密林に入ると移動力が 1 戻る（1 ターンに 1 回）。森で負傷していると、毎ターン 10% 余分に回復 | タイルとユニットの条件 |
| 8 | 英雄の集まる都市 | 今ある建物（英雄叙事詩） | 10 ターンごとに剣士 1 体。ルネサンス時代からはマスケット兵 | 時代で分ける、`iEveryTimes` |
| 9 | 解放の喜びと反動 | 今ある社会制度（奴隷解放） | 最初の採用で全都市が 10 ターン幸福。やめると 10 ターン不満 | 採用とやめたときの組、繰り返しの防止 |
| 10 | 信仰の広まり | 今ある宗教（仏教） | 広まった都市に文化 +20。国教なら 10 ターン幸福も | 宗教のファイル、プレイヤーの条件 |

- 1〜3 は志向なので、入門の章の手順がそのまま使える。難しいほうへ順に並べてある。
- 技術・プロジェクト・企業・施設も同じ形で書けることは、最後に 1 行の例で示す（見本にはしない）。
- どの効果も AI は受けるだけ（狙って使わない）。困る見本はない。

### 確かめ方

- **マニュアルの XML をそのまま動かす。** 新しいツール `tools\make_sample_mod.py` が、マニュアルの XML のブロックを取り出し、配布物と同じ中身（検証用データなし）の複製に、章の手順どおりに足して、`Mods\Trait_Workshop_Samples` を作る。書いた例と動かした例がずれない。日本語版と英語版のマニュアルで XML が同じことも、このツールが調べる。
- できた複製を `check_refs -Assets`・`check_hooks`・MSXML で調べ、`launch.ps1 -Mod Trait_Workshop_Samples` で起動する。確認が終わったら、このフォルダは消す。
- ゲームでは、入門の志向と見本 1〜3 を指導者に持たせ、4〜10 はワールドビルダーでユニット・建物・技術を置いて確かめる（コンソールは使わない）。
- 検証用データ（`TEST`）は足さない。新しいタグがないため。

### 決める点と決定（2026-12-20 ユーザー。3 つとも提案どおり）

今ある昇進と志向のタグ・文明は、`Actions` に書き換えない（ユーザーの質問を受けて調べた結果。下の「今あるタグと `Actions`」）。

1. **見本をどう渡すか。** 提案: マニュアルに書くだけ（貼って使う）。遊べる見本の Mod は、上のツールで手元に作れるので、配布物に入れるかは公開のときに決める。追加読み込みのモジュールにはしない（スキーマの写しを保つ手間があり、`ModularLoading = 1` にすると迷宮の壁の資源も一緒に入るため）。
2. **入門の章での足し方。** 提案: Mod のフォルダを複製して、本体のファイルの末尾に直接足す。配布物の `CIV4TraitInfos.xml` は 12 志向だけで短く、エラーの行番号もわかりやすい。
3. **日本語の書き方。** 提案: 自分のテキストファイルは `encoding="Shift_JIS"` にして、日本語をそのまま書くと教える（手元にある国内の Mod の多くがこの形）。数値文字参照（`&#25126;`）は、Mod 本体のファイルの書き方として一言だけ触れる。メモ帳の標準の UTF-8 は、ゲームで試したところ読み込みのエラーになったので（2026-12-20。`docs/xml-rules.md`）、Shift_JIS のまま教える。

### 今あるタグと `Actions`（2026-12-20 の調べ）

civ-design の昇進・志向・フックを `Actions` で書き、Schema の検査と `check_hooks` に通した（ゲームでは動かしていない）。「何かが起きたときに 1 回」の効果は書け、「ずっと効く」効果は書けない。

- 同じことが書ける: `CityFoundedUnits`、`Enslavement`（1 種類だけ作るとき。作られたユニットがそのターンから動ける点が違う。動物は兵科がないので、相手の兵科を書けば外れる）、`Pillage`（回復・移動力・経験値。道の略奪でも起きる）、`FreeXP`（上限 `iCap` は書けない）、`Expire`、`CombatPromotions` の `Victory` と `Apply`、志向の Python フック 28 個のうち 11 個。
- 書けない: 戦闘力（`ConditionalCombat`）・産出・維持費・移動などずっと効くもの、割合で計算するもの（`CombatSpoils` の `iGoldStealPercent`・`iGoldPerStrength`）、全ユニットへの効果（`Conquest/bHeal`）、ランダムな志向（`TraitGain`）、宗教を広める効果（`bNewCityStateReligion`）、昇進を奪う効果（`iStealChance`）、相手と同じ種類のユニットの捕獲（`iCapturePercent`）。
- 決定: 書き換えない。動作は確認済みで、遊びは変わらず、細かい違いと確かめ直す手間だけが増えるため。見本と早見表の材料にする。

### 作る順番

1. 日本語の 2 つの章と README（XML のブロックは、ツールが文章の「貼る場所」を読んで足す。見えない印は付けない）
2. `tools\make_sample_mod.py`。複製を作って検査し、起動する
3. ユーザーの確認。説明文の例を、ゲームに出たとおりに直す
4. 英語の 2 つの章と README
5. `docs/` の索引・test-log・配布物の README の「自分の Mod を作るには」から入門の章への案内。コミット・push・civ-design へのマージ

### リスク

- `Program Files` の中は、管理者でないと保存できないことがある。`ドキュメント\My Games\Beyond the Sword(J)\MODS` に置けるなら、そちらを勧めたい。日本語版で読めるかを確認のときに調べる。
- 入門の章の指導者のファイルは約 3 万行ある。`LEADER_〜` の検索のしかたを書く。
- 本体の XML のスキーマは順番が決まっている。見本の `<Actions>` は、どの Info でも「この行のあとに貼る」と書ける所を 1 つ選ぶ（今ある項目は、終わりのタグの直前でよいことを下書きで確かめた）。

## 段階 D で変えた点

- Mod の置き場所は `ドキュメント\My Games\Beyond the Sword(J)\MODS` を勧める（日本語版で読めることを確認した。英語版は `(J)` のない同じ場所）。
- ユニットを指したときの説明（`setUnitHelp`）にも、ユニットの種類と持っている昇進の `Actions` を出すようにした（ユーザーの要望。`setUnitHelpActions`）。それまではペディアだけだった。
- テキストのファイルを UTF-8 にする案は、ゲームで読み込みのエラーになったので使わない（`docs/xml-rules.md`）。英語の章は、英字だけなら何で保存してもよいと書く。
- 英語の章の XML は日本語の章と同じ（名前と `encoding` だけが違う）。`make_sample_mod.py` が比べる。英語の「Help in the game」は、英語版では動かさず、`TXT_KEY_ACTION_〜` と BtS の英語のテキストから組み立てたもの。次に英語版を動かすときに見比べる。
- `make_sample_mod.py` に `--check`（検査だけ。ゲームが起動中でも使える）を足した。
- README の `actions.md` の紹介が「志向・ユニット・昇進」のままだったので、10 種類に直した。
