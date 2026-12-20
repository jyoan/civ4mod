# Python なしで書けるトリガーの設計案（V3）

2026-12-20 の設計。同じ日にユーザーが下の「決定」を確認し、段階 A から作る。

段階 A（志向）と段階 B（ユニットと昇進）は同じ日に実装した。できたものの使い方は `docs/manual/ja/actions.md`、作りは `docs/tags/actions.md`。設計から変えた点は末尾の「段階 A で変えた点」「段階 B で変えた点」。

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
- AI も同じ効果を得る。AI が狙って使うコードは足さない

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
