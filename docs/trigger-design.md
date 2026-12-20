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
