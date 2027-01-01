# 志向のタグ: Python フックと条件

志向は、ゲーム中に何かが起きたときに Python の式を実行できます（フック、`PyOn...`）。また、条件が成り立ったときにプレイヤーへ志向を与えることもできます（`ConditionalFreeTraits`）。この章では、フックと、フックの中で呼べる共通関数（`CvHookUtils.py`）、カウンターと期間つきの志向、条件を説明します。タグはすべて省略できます。スキーマは `CIV4CivilizationsSchema.xml`、志向は `CIV4TraitInfos.xml` にあります。

Python が要らない効果も多くあります。まず [actions.md](actions.md) を見てください。`Actions` はフックと同じ出来事を使え、説明文も自動で出ます。

タグとフックの使い分け: 1 つの文明だけが使う、出来事で 1 回起きる効果（都市の建設・獲得、技術、宣戦、ゲーム開始など）は、フックで書くのが簡単です。ゲーム中ずっと効く数値（産出・戦闘力・維持費・移動力など）、タイルごと・戦闘ごと・産出の計算のたびに呼ばれるもの（Python では重い）、許可を決めるもの、状態を保存するものは、ほかの章のタグにします。

## フックの仕組み

- フックは XML に書く Python の式です。`EntryPoints\CvTraitInterface.py` が評価します（呪文の `PyResult` と同じ方式）。Python 2.4 には条件式（`a if c else b`）がないので、`条件 and 処理(...)` と書きます。
- その志向を持つプレイヤーごとに、志向の番号順に呼びます。社会制度・建物・技術が `FreeTraits` で与えた志向でも呼ばれます。
- 式で使える名前: `pPlayer`（`CyPlayer`）、`eTrait`（志向の番号）、フックごとの引数（下の表）。`CvHookUtils.py` のすべての関数を、接頭辞なしで呼べます。`Cy` 型の引数（`pCity`・`pUnit`・`pPlot`）は、式が終わるとゲームが解放するので、保存しないでください。
- 1 つのフックで 2 つのことをするには、タプルで書きます: `(addBuilding(pCity, 'BUILDINGCLASS_WALLS'), gainTraitForTurns(pPlayer, 'TRAIT_EXAMPLE', 3))`。
- マルチプレイでは、どのフックも全員のコンピューターで同じ順に呼ばれます（`CvEventManager` のイベントと同じ）。乱数は `CyGame().getSorenRandNum(iNum, "reason")` を使います。
- **フックの説明文は自動では出ません。** 効果の説明は志向の `Help` に書きます（元のゲームの志向のテキストは `[NEWLINE][SPACE][SPACE][ICON_BULLET]` で始まります）。
- ゲームの初期化前とワールドビルダーでは、フックは呼ばれません（書いてあるものを除く）。
- Python から式を読むには `CvTraitInfo.getPythonHookByTag('PyOnBeginTurn')`。

```xml
<PyOnBuildingBuilt>isBuildingClassIn(eBuilding, ['BUILDINGCLASS_GRANARY']) and pCity.changePopulation(1)</PyOnBuildingBuilt>
```

## フックの一覧

表の「名前」は、`pPlayer`・`eTrait` のほかに式で使える名前です。

### 時間とプレイヤー

| フック | 呼ばれるとき | 名前 |
|---|---|---|
| `PyOnGameStart` | ゲーム開始時に 1 回（開始時の資金とユニットを配ったあと）。シナリオでは呼ばない（シナリオは開始時の配布がない）。開始時に持つ志向だけ（初期の社会制度・技術の `FreeTraits` と、`ConditionalFreeTraits` で与えた志向を含む）。`FoundingVassal` で参加した AI には呼ばない。 | なし |
| `PyOnTurnStart`（v3） | そのプレイヤーのターンの初め。ユニットが動けるようになり、まだ動いていないとき（AI も）。`PyOnBeginTurn` は都市の処理のときに呼ばれるので、1 人用のゲームでは、人間がターンの終了を押したあとになる。 | なし |
| `PyOnBeginTurn` | そのプレイヤーのターンの初め。 | なし |
| `PyOnEndTurn` | そのプレイヤーのターンの終わり（AI も）。 | なし |
| `PyOnGained` | ゲーム中にその志向を得たとき（`ConditionalFreeTraits` の条件、`FreeTraits`、期間つきの志向、Python）。 | なし |
| `PyOnLost` | その志向を失ったとき。 | なし |

`PyOnGained` と `PyOnLost` は、プレイヤーがその志向を持つようになった・持たなくなったときだけ呼ばれます。ゲーム開始時に持っている志向では呼ばれず、指導者・文明がすでに与えている志向をほかから得たときも呼ばれません。

### 都市と建物

| フック | 呼ばれるとき | 名前 |
|---|---|---|
| `PyOnCityFounded` | プレイヤーが都市を建設したあと。 | `pCity` |
| `PyOnCityAcquired` | プレイヤーが都市を獲得したあと（征服・取引・文化）。征服した都市は、そのあとで破壊されることがある。 | `pCity`, `iOldOwner`, `bConquest`, `bTrade`（1 か 0） |
| `PyOnCityLost` | プレイヤーが都市を失ったあと（征服・取引・文化）。元の持ち主が生きているときだけ。あとで破壊される都市でも呼ばれる。 | `pCity`（もう新しい持ち主の都市）, `iNewOwner`, `bConquest`, `bTrade`, `iPopulation`, `iCultureLevel`（征服で人口が 1 減る前の人口と、元の持ち主にとっての文化レベル） |
| `PyOnCityRazed` | 都市を破壊する側。都市が消える直前に呼ぶ。 | `pCity`, `iPreviousOwner`（-1 のこともある） |
| `PyOnCityLiberated` | 都市を解放した側。渡したあとに呼ぶ。 | `pCity`（もう相手の都市）, `iNewOwner`, `bConquest`（征服した都市なら 1） |
| `PyOnOtherCityFounded` | **ほかのプレイヤー**が都市を建設したあと、生きているほかの全プレイヤー（蛮族も含む）について呼ぶ。 | `pCity`（建てたプレイヤーは `pCity.getOwner()`） |
| `PyOnCityGrowth` | 食料がたまって人口が増えたとき（移民・緊急生産の人口は含まない）。 | `pCity` |
| `PyOnCultureExpansion` | 文化レベルが上がって国境が広がったとき。 | `pCity`, `iCultureLevel` |
| `PyOnCityHurry` | 都市の緊急生産（人口・資金）。 | `pCity`, `eHurry` |
| `PyOnBuildingBuilt` | プレイヤーの都市が生産で建物を完成したあと（無料の建物・イベント・Python で置いた建物は呼ばない。建物の `PyOnBuilt` と同じ建物）。 | `pCity`, `eBuilding` |
| `PyOnProjectBuilt` | 都市がプロジェクトを完成したあと。 | `pCity`, `eProject` |
| `PyOnOtherWonderBuilt` | 他のプレイヤーが世界遺産・チーム遺産・国家遺産を完成させたとき（作った本人には呼ばない）。 | `pCity`, `eBuilding`, `iBuilder` |
| `PyOnImprovementChanged` | プレイヤーのタイルの施設が変わったあと（作業員の建設、小屋の成長、略奪、イベントなど）。持ち主のいないタイルでは呼ばない。持ち主は国境が変わる前のプレイヤー。 | `pPlot`（`CyPlot`）, `eOld`, `eNew`（なしは -1） |

### ユニットと戦闘

元のゲームの Python イベントが呼ばれる場所で呼びます。

| フック | 呼ばれるとき | 名前 |
|---|---|---|
| `PyOnUnitBuilt` | 都市で訓練して出来上がったユニット（偉人の誕生・イベント・小屋・ほかの作り方は含まない）。 | `pCity`, `pUnit` |
| `PyOnUnitKilled` | 倒した側のフック。`pUnit` は倒された敵ユニットで、まだ消えていない（式を抜けると消える）。自分のユニットを自分で倒す・遅延した死の 2 度目・アップグレードによる置き換えは呼ばない。 | `pUnit`, `iVictimOwner` |
| `PyOnUnitLost` | 自分のユニットが無くなるとき。倒された以外に、解散・使い切り（開拓者の都市建設・偉人の参加など）・捕獲も含む。`iKiller` は倒した側のプレイヤー（いなければ -1）。アップグレードによる置き換え、遅延した死の 2 度目、プレイヤーが死んだあと、ワールドビルダーでは呼ばない。ユニットの `PyOnDeath` と同じ時点で、ユニットはまだ地図の上にある（`pUnit.plot()` が使える）。 | `pUnit`, `iKiller` |
| `PyOnUnitPromoted` | プレイヤーが昇進を選んだとき。志向や社会制度が与える無料の昇進では呼ばない。 | `pUnit`, `ePromotion` |
| `PyOnPillage` | 略奪した側のフック。壊した施設・道がある略奪だけ。 | `pUnit`, `eImprovement`, `eRoute`, `iPlotOwner` |
| `PyOnPillaged` | 略奪されたタイルの持ち主のフック（持ち主が略奪した本人のときは呼ばない）。 | `pPlot`, `eImprovement`, `eRoute`, `iPillager` |
| `PyOnCombatWon`, `PyOnCombatLost` | 通常の戦闘の勝者・敗者のフック。どちらもまだ生きている。爆撃・空爆・核は含まない。撤退（双方が生き残る）ではどちらも呼ばない。 | `pUnit`（そのプレイヤーのユニット）, `pEnemy`, `bAttacker`（`pUnit` が攻撃側なら 1） |
| `PyOnGreatPersonBorn` | 偉人が生まれたあと（戦闘で生まれた偉大な将軍のように都市がないときも呼ぶ）。 | `pUnit`, `pCity`（都市がなければ `pCity.isNone()` が真） |
| `PyOnGoodyReceived` | 小屋（村）の報酬を受け取ったとき。 | `pPlot`, `eGoody` |

**注意:** `PyOnCombatWon`・`PyOnCombatLost`・`PyOnUnitBuilt` の式で、`pUnit` や `pEnemy` を動かす・消す・アップグレードしないでください（呼んだ側の処理がそのあともそのユニットを使います）。数値を読む・別の物（資金・経験値・別のユニットの作成）に作用するのは構いません。

### 宗教と企業

| フック | 呼ばれるとき | 名前 |
|---|---|---|
| `PyOnReligionFounded` | プレイヤーが宗教を創始したあと（聖都を決め、宗教の無料のユニット（元のゲームでは宣教師 1 体）を配ったあと）。技術で創始したとき、宗教を選ぶオプションで選んだとき、開始時代が遅いゲームで聖都のない宗教が割り当てられたとき（無料のユニットはない）も呼ぶ。 | `pCity`（聖都）, `eReligion` |
| `PyOnReligionSpread` | プレイヤーの都市に宗教が広まったあと（自然な伝播・宣教師・聖都・イベントなど、告知するときだけ。都市の持ち主が変わって引き継ぐ宗教では呼ばない）。 | `pCity`, `eReligion` |
| `PyOnLastReligionClaimed` | `trait-rules.md` の `bClaimLastReligion` を参照。 | `pCity`, `eReligion` |
| `PyOnOtherReligionFounded` | `trait-religion.md` を参照。 | `pCity`, `eReligion`, `iFounder` |
| `PyOnStateReligionChanged` | 国教が変わったとき。 | `eReligion`, `iOldReligion`（なしは -1） |
| `PyOnCorporationFounded` | プレイヤーが企業を設立したあと（本社の都市が初めて企業を持ったとき）。 | `pCity`（本社）, `eCorporation` |
| `PyOnCorporationSpread` | 都市に企業が広まったとき（本社の創設は `PyOnCorporationFounded`）。 | `pCity`, `eCorporation` |

### 技術・時代・社会制度

| フック | 呼ばれるとき | 名前 |
|---|---|---|
| `PyOnTechAcquired` | チームが技術を得たあと（研究・取引・小屋・諜報・Python と経路を問わない。技術の `PyOnDiscovered` と同じ場所）。開始時の技術では呼ばない。 | `eTech`, `bFirst`（そのチームが最初に得たなら 1） |
| `PyOnEraChanged` | プレイヤーが新しい時代に入ったあと（後の時代の技術を得ると時代を飛ばすことがある）。開始時の時代では呼ばない。 | `eEra`, `iOldEra` |
| `PyOnCivicChanged` | プレイヤーが社会制度を変えたあと（社会制度の `PyOnAdopt` の後。変わった枠ごとに 1 回）。 | `eCivic`, `iOldCivic`（`CivicOptionExtraSlots` の空いた枠は -1） |
| `PyOnAnarchyStart`, `PyOnAnarchyEnd` | 無政府状態が始まる・終わるとき（社会制度・国教の変更、スパイによるものも）。終わるときは、無政府のあとの黄金時代の処理のあとに呼ぶ。 | なし |
| `PyOnGoldenAgeStart`, `PyOnGoldenAgeEnd` | 黄金時代が始まった・終わったとき（延長では呼ばない）。 | なし |
| `PyOnCircumnavigated` | プレイヤーのチームが世界一周を達成したあと（下の補足を参照）。 | `iOrder` |
| `PyOnFarthestVoyage`（v3） | 自分の船が、首都からの距離の記録を伸ばしたあと（下の補足を参照）。 | `pUnit`, `pPlot`, `iPercent`, `iOldPercent`（前の記録） |
| `PyOnTimeZones`（v3） | 自分の都市がある時間帯の数が、過去最多になったとき（下の補足を参照）。 | `iZones`, `iOldZones`（前の記録） |

### 外交と戦争

| フック | 呼ばれるとき | 名前 |
|---|---|---|
| `PyOnWarDeclared` | 戦争が始まったあと、両方のチームのプレイヤーについて呼ぶ。 | `iOtherTeam`, `bAggressor`（宣戦した側なら 1。防衛協定や属国で参戦したチームも宣戦した側になる）, `bDefensivePact`（防衛協定による参戦なら、両方の側で 1） |
| `PyOnPeaceMade` | 講和したあと、両方のチームのプレイヤーについて呼ぶ。 | `iOtherTeam` |
| `PyOnFirstContact` | プレイヤーのチームがほかのチームと初めて出会ったあと（ユニットでも連絡先の取引でも。蛮族は除く）。 | `iOtherTeam` |
| `PyOnVassalGained` | ほかのチームがプレイヤーのチームの属国になったあと。 | `iVassalTeam`, `bCapitulated`（降伏による属国なら 1） |
| `PyOnVassalLost` | 宗主国側。属国との関係が終わったとき（独立・解放・属国の消滅）。 | `iVassalTeam` |
| `PyOnBecameVassal` | 属国側。宗主国に従ったとき。 | `iMasterTeam`, `bCapitulated` |
| `PyOnFreedFromMaster` | 属国側。宗主国から離れたとき。 | `iMasterTeam` |
| `PyOnPlayerEliminated` | プレイヤーが最後の都市を占領した相手が滅亡したあと（下の補足を参照）。 | `iEliminatedPlayer` |

### 一部のフックの補足

- **`PyOnCircumnavigated`:** 世界一周の判定は**チームごと**にしましたが、ゲームのルールは元のままです。移動力 +`CIRCUMNAVIGATE_FREE_MOVES` と通知は 1 番目のチームだけで、2 番目以降のチームは志向のフックの効果だけを得ます（通知もありません）。`iOrder` は 1 番目なら 1、2 番目なら 2 です。プレイヤーごとに呼ばれるので、この志向を持つ 2 人のチームでは 2 回得ます。ゲーム開始時に達成していた世界一周では呼びません。このタグを足す前のセーブで達成済みのゲームでは、誰が 1 番目か分からないので、2 番目以降は起きません。
- **`PyOnFarthestVoyage`:** 距離は、地図の最大距離（左右がつながる地図では半周分）に対する % です。標準の大きさの地図では、1 タイルが約 1.4% です。記録は、このフックか `OnFarthestVoyage` の Action を持つ志向がある間だけ伸び、首都が移っても残ります。決まった距離で 1 回だけ起こすには `iOldPercent &lt; 25 &lt;= iPercent and startGoldenAge(pPlayer)` のように書くか、[Actions](actions.md) の `iVoyagePercent` を使います。今の記録は `CyPlayer.getFarthestVoyage()` です。
- **`PyOnTimeZones`:** 時間帯は [TimeZones](trait-cities.md#traitinfotimezonesv3) のタグで決まります。都市を建てたときはすぐに、征服や取引で得た都市は、そのターンの終わりまで持っていれば数えます。都市を建てられる陸のない時間帯は、残りのすべてに都市があるときに、まとめて数に入ります。都市を失っても記録は減りません。
- **`PyOnPlayerEliminated`:** プレイヤーが最後の都市を占領した相手が滅亡したあと、志向のほかの処理（`TraitGain/bOnElimination`）の後に呼びます。占領した相手の最後の都市がほかの理由（文化による寝返り・取引など）で失われたときも、最後に都市を占領したプレイヤーに呼びます。「完全な征服」のオプションでは、ユニットもすべて失って滅亡したときに呼びます。最後の都市の占領では、先に `PyOnCityAcquired` が呼ばれます（両方に書けば両方の効果が起きます）。

## 式を間違えたとき

XML の Python の式（志向・建物・昇進・技術・社会制度・ユニットのフック、`PyCondition`、呪文）に間違いがあると、ゲームが場所と内容を教えます。

- **画面とイベントログ:** 赤い文字で「XML の式の誤り: TRAIT_EXAMPLE の PyOnCityFounded: NameError: name 'gainGolds' is not defined」のように出ます。項目の `Type`、タグ、間違いの内容の順です。同じ間違いは 1 ゲームに 1 回だけ出ます。
- **`PythonErr.log`:** 式の全文も書きます。場所は `My Games\Beyond the Sword\Logs` です（日本語版のフォルダ名は `Beyond the Sword(J)`。`CivilizationIV.ini` の `LoggingEnabled = 1` が必要）。

ゲームの開始時とロード時に、すべての式を調べます。文法の間違いと、存在しない名前は、フックが呼ばれる前に分かります。それ以外の間違い（`pPlayer` にないメソッドなど）は、その式が初めて実行されたときに出ます。

| 内容 | よくある原因 |
|---|---|
| `SyntaxError: invalid syntax (character 19)` | コンマや括弧が足りない。数字は、式の先頭から数えた文字の位置です。`a if 条件 else b` は使えません（`条件 and a` と書く）。 |
| `NameError: name 'gainGolds' is not defined` | 関数の名前の間違い。 |
| `NameError: name 'pCity' is not defined` | そのフックでは使えない名前（上の表を見てください）。 |
| `AttributeError: ... has no attribute 'changGold'` | `pPlayer.` や `pCity.` の後の名前の間違い。 |
| `TypeError: gainGold() takes exactly 2 arguments (1 given)` | 引数の数の間違い。 |

`PyCondition` では、項目の名前は、条件を満たしたときに**与える**志向です。

ソースを持っているなら、`tools\check_hooks.py` がゲームを起動せずに同じ間違いと、引数の数、メソッドの名前を調べます（Python 3 が必要。`python -I tools\check_hooks.py`）。

## 期間つきの志向とカウンター

- **期間つきの志向:** `CyPlayer.setTraitTurns(eTrait, iTurns)` で、その志向を `iTurns` ターン持ちます（0 で終わる）。残りターンが 1 以上の間は志向の持ち元の 1 つに数えるので、ほかからも得ている志向は、期間が終わっても残ります。そのプレイヤーのターンの初め（`PyOnBeginTurn` の前）に 1 ずつ減ります。得たとき・終わったときに本人へメッセージが出ます。ゲーム中の指導者の説明では、志向の名前のあとに「（残り N ターン）」と出ます。セーブされます。Python は `getTraitTurns(eTrait)`・`setTraitTurns(eTrait, iTurns)`、共通関数 `gainTraitForTurns(pPlayer, 'TRAIT_X', iTurns)`（すでに期間つきなら長いほう。重ねません。ゲーム速度で変えるなら `scaleBySpeed(iTurns, 'GoldenAge')`）。
- **永続的に与える:** `gainTrait(pPlayer, 'TRAIT_X')`（すでに持っていれば何もしない。与えたら `True`）。
- **カウンター:** プレイヤーごと・志向ごとの整数です（セーブされる。古いセーブは 0 から）。ゲームは使わず、フックの式で数えるためのものです。志向を失っても残り、同じ志向のフックは 1 つのカウンターを共有します。Python は `CyPlayer.getTraitCounter(eTrait)`・`setTraitCounter(eTrait, iValue)`・`changeTraitCounter(eTrait, iChange)`、共通関数 `addTraitCounter(pPlayer, eTrait, iChange)`（足して新しい値を返す。`eTrait` は志向の名前の文字列でもよい）・`countEvery(pPlayer, eTrait, iEvery)`（1 足して `iEvery` 回目に真を返し、0 に戻す）。

## 共通関数

どれも `CvHookUtils.py`（とその末尾で読み込むファイル）にあり、志向のフックの式、`PyCondition`、建物・昇進・技術・社会制度・ユニットの Python フックの中で呼べます。名前は文字列（`'UNITCLASS_WARRIOR'`）で書き、`tools\check_refs.ps1` が確かめます。ゲームを変える関数は、マルチプレイでは全員のコンピューターで呼ばれます。

### 値と判定

| 関数 | 意味 |
|---|---|
| `scaleBySpeed(iValue, szPercent)` | `iValue` にゲーム速度の割合を掛ける（`'Train'`・`'Construct'`・`'Research'`・`'Growth'`・`'GreatPeople'`・`'GoldenAge'` など。`CIV4GameSpeedInfo.xml` のタグから `i` と `Percent` を除いたもの）。 |
| `startEra()` | ゲームを開始した時代（古代は 0）。 |
| `isEveryTurns(iTurns)` | ゲームのターン数が `iTurns` の倍数のとき真。 |
| `capitalPlot(pPlayer)` | 首都のタイル（首都がなければ `None`）。 |
| `isCoastalCity(pCity)` | 都市が海（湖でなく外洋）に面している。 |
| `isOverseasCity(pCity)`, `isNewWorldCity(pCity)` | 都市が持ち主の首都と別の地域にある / どのプレイヤーも開始しなかった地域にある（地域は `trait-territory.md`）。 |
| `isBuildingClassIn(eBuilding, [...])`, `isSpecialBuildingIn(eBuilding, [...])` | その建物が、建物クラスの一覧（固有建物も）/ 特別建物の一覧（すべての宗教の僧院など）のどれかである。 |
| `isUnitClassIn(pUnit, [...])`, `isTechIn(eTech, [...])`, `isCivicIn(eCivic, [...])` | ユニットクラス・技術・社会制度について同様。 |
| `isOnFeature(pUnit, 'FEATURE_FOREST')` | ユニットがその地形の特徴のあるタイルにいる。 |
| `countGreatPeopleBorn()`（v4） | 世界のすべての文明（滅んだ文明も）の都市で、これまでに生まれた偉人の数。大将軍と、技術などで無償で得た偉人は数えない。 |
| `countCityReligions(pCity, eExceptReligion)` | 都市にある宗教の数。`eExceptReligion` は数えない（省略か -1 ならすべて数える。`pPlayer.getStateReligion()` を渡すと、国教がないときはすべて数える）。 |
| `infoDescription('Tech', eTech)`, `cityName(pCity)` | Info の名前（-1 なら `'-'`）、都市の名前（都市がなければ `'-'`）。 |
| `showMessage(pPlayer, 'TXT_KEY_X', (引数, ...))` | そのプレイヤーのイベントログにテキストを出す。引数はテキストの `%s1`・`%s2`…。 |

### 効果

| 関数 | 意味 |
|---|---|
| `gainGold(pPlayer, iGold)` | 金（負で失う）。 |
| `gainEspionagePoints(pPlayer, iPoints)`（v3） | 出会っている文明それぞれへの諜報ポイント（負で失う）。 |
| `gainProduction(pCity, iProduction)` | 都市がいま作っているもの（ユニット・建物・プロジェクト）に生産を足す。作るものがないとき、富などの仕事のとき、`pCity.isNone()` のときは何もしない。 |
| `gainImprovementProduction(pCity, iProduction)` | 伐採の生産と同じく都市に貯め、次の生産に生産の補正込みで足す（仕事をしている間も残る）。都市の生産の内訳に「施設の転換により」の行が出る。 |
| `createUnits(pPlayer, 'UNITCLASS_X', iNum, pPlot)` | その文明のそのクラスのユニットを作る。 |
| `createExecutives(pPlayer, eCorporation, iNum, pCity)`, `createMissionaries(pPlayer, eReligion, iNum, pCity)` | その企業・宗教を広めるユニットを作る。 |
| `createBarbarianUnits(pCity, 'UNITCLASS_WARRIOR', iNum, iRange)` | 都市から `iRange` タイル以内の陸（都市・通行不能・ユニットのいるタイルを除く）に、蛮族のユニットを 1 体ずつランダムに置く。「蛮族なし」のゲームや、置けるタイルがなければ置かない。置いた数を返す。 |
| `foundReligionInFirstCity(pPlayer, 'RELIGION_CHRISTIANITY')` | `PyOnCityFounded` 用。最初の都市を建てたときに、その宗教を創始する（枠もその宗教のもの。以後、その宗教の技術では創始されない）。すでに創始されていれば何もしない。 |
| `addColonyBuildings(pCity, lszOverseas, lszNewWorld, bCoastalOnly)` | `PyOnCityFounded` 用。都市が海外か新大陸なら 1 つ目の一覧の建物を、新大陸ならさらに 2 つ目の一覧の建物を与える（一覧は建物クラス）。`bCoastalOnly` が `True` なら、海に面した都市だけ。 |
| `barbarianTribute(pPlayer, iGoldPerCity)` | `PyOnBeginTurn` 用。蛮族と平和な間、蛮族の都市 1 つ（発見していない都市も）につき金 `iGoldPerCity` を得て、メッセージを出す。蛮族の都市の数を返す。 |
| `rewardImprovementReplaced(pPlayer, pPlot, eOld, eNew, szNewImprovement, dGoldPercents, dProductions, szGoldMessage, szProductionMessage)` | `PyOnImprovementChanged` 用。施設が `szNewImprovement` に置き換わったら、古い施設ごとの値で、金（`dGoldPercents`: 大商人の交易任務の金の 1/4 に対する %）と、タイルを使う都市への施設の転換の生産（`dProductions`。ゲーム速度で変わる）を与える。テキストキーを渡せばメッセージも出す。(金, 生産) を返す。 |
| `raiseLabyrinth(pPlayer, bAggressor, iOpenPercent, iGateEdges)` | `PyOnWarDeclared` 用。宣戦されたら国土を迷宮にする（下の節）。壁を作ったら `True`。 |
| `startCrusade(pTarget, 'VOTE_X', pLeader, szVoteSource, szReligion, bAtWar, bDeclareWar, iTurns, bCheckCooldown, szMessageKey)` | 投票なしで、決議の `Crusade` の効果で `pTarget` への十字軍を始める（`CyPlayer.startCrusade`。[python-api.md](python-api.md)）。必要なのは最初の 2 つだけで、省略すると `pLeader`（プレイヤー）`None`、`szVoteSource`（`'DIPLOVOTE_POPE'`）`None`、`szReligion`（`'RELIGION_ISLAM'`）`None`、`bAtWar` `False`、`bDeclareWar` `True`、`iTurns` -1（決議の値）、`bCheckCooldown` `False`、`szMessageKey` `''`。例: `startCrusade(gc.getPlayer(iVictim), 'VOTE_HOLY_WAR', pPlayer, szReligion = 'RELIGION_ISLAM')`。始まったら `True`。 |
| `excommunicate(pTarget, 'VOTE_EXCOMMUNICATE', 'DIPLOVOTE_POPE')` | 投票なしで、決議の `Excommunication` の値で `pTarget` を破門する（`CyPlayer.excommunicate`）。 |
| `setMapWrap(bWrapX, bWrapY, bMeltIce)` | 地図と志向のつながりに足して、地図の端をつなぎ、氷を解かす（`CyMap.setExtraWrap`）。 |
| `setIndependenceMaster(pPlayer, iPeacePercent, iCityPercent, iEliminatePercent)` | `pPlayer` の今の宗主国を独立戦争の相手にする（`CyPlayer.setIndependenceMaster`。% は省略でき、-1 は志向の値）。属国でなければ `False`。そのあと `pPlayer.declareIndependence()` で戦争が始まる。 |
| `createConscripts(pPlayer, pCity, iNum)` | その都市で今徴兵できるユニットを `iNum` 体出す。出した数を返す（なければ 0）。 |
| `createCityConscripts(pPlayer, iMinPopulation)` | 首都と人口 `iMinPopulation` 以上の都市に、徴兵できるユニットを 1 体ずつ出し、本人に数のメッセージを出す。 |
| `createPartisans(pPlayer, pCity, iNum, iCultureLevel)` | 首都で今徴兵できるユニットを `iNum` 体、都市の隣のタイルにランダムに置く（陸で、通行不能でも都市でもなく、そのプレイヤーと交戦中のユニットがいないタイル。隣に 1 つもなければ 2 タイル先）。文化レベルの段階まで戦闘術を与える（貧弱で戦闘術Ⅰ … 伝説でⅠ～Ⅵ）。本人にメッセージ。首都・徴兵できるユニット・置けるタイルのどれかがなければ何もしない。 |
| `addBuilding(pCity, 'BUILDINGCLASS_X')` | 持ち主の文明のその建物を与える。 |
| `addCulture(pCity, iCulture)` | 持ち主の文化（文化範囲のタイルにも）。 |
| `addCultureForGreatPeople(pCity, iCulturePerPerson)`（v4） | `countGreatPeopleBorn()` の 1 人につき、都市に文化を足す。偉大な芸術家の傑作と同じくゲーム速度で変わる。持ち主にメッセージを出す。 |
| `addPromotion(pUnit, 'PROMOTION_X')` | 昇進を与える。 |
| `addRandomPromotion(pUnit, ['PROMOTION_X', 'PROMOTION_Y'])`（v3） | 一覧のうち、まだ持っていない昇進を 1 つランダムに与え、持ち主にメッセージを出す。 |
| `stopTheWorld(pPlayer, iTurns)`（v3） | ほかの全文明と蛮族を `iTurns` ターン（省略すると 1）止める（下の節）。 |
| `offerReligionErasure(pPlayer, pCity, iGoldPerBuilding, iAnarchyTurns, iAttitude)`（v3） | `PyOnCityAcquired` 用。都市が宗教の聖都なら、その宗教を世界から消すかを選ぶ（下の節）。 |
| `eraseHolyCityReligions(pPlayer, pCity, iGoldPerBuilding, iAnarchyTurns, iAttitude)`（v3） | 都市が聖都になっている宗教を、聞かずに消す（下の節）。 |
| `grantNextBonus(pPlayer, eTrait, pCity, ['BONUS_X', 'BONUS_Y'], iNum, iMinCoastalDistance)`（v3） | `PyOnCityFounded` 用。首都と別の陸地の都市か、首都から `iMinCoastalDistance` タイル以上離れた沿岸の都市（0 なら別の陸地だけ）が、一覧の次の資源を `iNum` 個出すようになる。技術も施設も要らない。資源ごとに 1 ゲームに 1 回で、志向のカウンターを使う。 |
| `healUnit(pUnit, iPercent)` | 最大体力のこの割合だけ回復する。 |
| `gainExperience(pUnit, iExperience)` | ユニットの経験値 +N。戦闘の経験値ではないので、経験値の補正・大将軍ポイント・上限なし。 |
| `keepExperienceOnUpgrade(pUnit)` | ユニットを、自分と同じ種類の大将軍が合流したユニットとして扱う。元のゲームはアップグレードのとき、大将軍が合流していないユニットの経験値を `MAX_EXPERIENCE_AFTER_UPGRADE`（10）で切り捨てるが、このユニットは切り捨てられない（アップグレードした後も同じ）。大将軍が合流したユニットと同じく、倒されると「将軍が戦死」のメッセージが出て、戦闘の演出と守るユニットの選択（同じ強さなら合流したユニットが後）も変わる。大将軍の昇進（`PROMOTION_LEADER`）は付けない（必要ならユニットの `FreePromotions` で付ける。元のゲームのその昇進は `iUpgradeDiscount` 100 で、アップグレードが無料になる）。ユニットの `PyOnCreated` から使う。 |
| `makeCityPlotHills(pCity, 'TERRAIN_PLAINS')` | 都市のタイルをその地形の丘陵にする（`PyOnCityFounded` から。残せない地形の特徴は消す）。 |
| `addCityBonuses(pCity, ['BONUS_FISH', 'BONUS_CRAB'], iNum, 'IMPROVEMENT_X', iNumImproved)`（v3） | 都市の周りの空いたタイルに、一覧の資源を `iNum` 個湧かせ、最初の `iNumImproved` 個には施設も置く（`PyOnCityFounded` から。施設と個数は省略可）。都市の隣から選び、なければ都市圏のほかのタイル。資源が置ける地形だけで、湖・他国の領土・施設のあるタイルは除く。種類がひと回りするまで同じ資源は出ない。本人にメッセージを出し、湧いた数を返す。 |
| `summonAtEnemyFleet(pPlayer, eTrait, 'UNITCLASS_X', iTurns, iMaxPerWar, iMinUnits)`（v3） | `PyOnTurnStart` から。ほかの文明が仕掛けてきた戦争の間、自分の領海にいる敵の船の隣に、そのユニットを 1 つ出す。`iTurns` ターンで消え（0 なら残る）、1 つの戦争で `iMaxPerWar` 回まで、同時に 1 つだけ。周りの敵のユニットが（積み荷も入れて）`iMinUnits` より少なければ出ない（省くと 1）。自分と、そばの敵にメッセージが出る（そのあとの 2 つの引数で、テキストキーを変えられる。`''` で出さない）。志向のカウンタを使う。例は [`bAIControl`](promotion.md) の嵐。 |
| `buildRouteToCapital(pCity, 'ROUTE_ROAD', iMaxDistance)` | 首都から陸路 `iMaxDistance` タイル以内でつながる都市なら、首都までその道を敷く（`PyOnCityFounded` から。技術は問わない）。経路は同じ陸地の、通行不能でなく、持ち主がいないか自チームのタイルだけを通り、`iMaxDistance` タイル以内の経路のうち、労働者の経路のようなコストが最小のものです。同等以上の道があるタイルは 1、ないタイルは地形（または地形の特徴 + 丘陵）の移動コスト × 10、川を渡ると +30、斜めに（川の角で）渡るとさらに +30。同等以上の道があるタイル（鉄道は道路で置き換えない）と都市のタイルはそのまま。道を敷いたタイル数を返す（経路がなければ -1）。 |
| `startGoldenAge(pPlayer, iPercent = 100)` | 通常の長さのこの割合の黄金時代を始める（ゲーム速度などの補正込み。最低 1 ターン）。進行中なら延びる（`PyOnGoldenAgeStart` は呼ばれない）。偉人を消費した回数に数えないので、次に必要な偉人の数は増えない。 |
| `extendGoldenAge(pPlayer, eTrait, iTurns)` | 黄金時代のあいだなら `iTurns` ターン延ばす（黄金時代でなければ何もしない）。1 回の黄金時代で延ばす合計は、通常の黄金時代の長さまで。延ばした合計は志向のカウンターに入れるので、`<PyOnGoldenAgeStart>pPlayer.setTraitCounter(eTrait, 0)</PyOnGoldenAgeStart>` で 0 に戻します。延ばしたら本人にメッセージを出し、延ばしたターン数を返す。（都市の偉人はプレイヤーのターンの終わりの、黄金時代の残りを 1 減らす前に生まれるので、画面の残りターンは減らずに同じ数のままになる。） |
| `gainCircumnavigationMoves(pPlayer)` | そのプレイヤーのチームが、1 番目に世界一周したチームと同じ移動力のボーナスと通知を得る。 |
| `attractImmigrants(pPlayer, pPlot, iPopulation, iUnhappyPopulation, lszBonuses, iMinPopulation, bOncePerBonus, szTextKey, szLeftTextKey)` | `OnImprovementChanged` 用。`pPlot` の資源を目当てに、出会った各文明の最大の都市から `iPopulation`、不満な市民のいる都市から `iUnhappyPopulation` の人口が移る（`iMinPopulation` は残る。省略は 1）。移った人口は `pPlot` に近い都市から 1 ずつ。`lszBonuses`（省略か `[]` はどの資源でも）で資源を、`bOncePerBonus`（省略は True）で資源の種類ごとに 1 回かを決める。`szTextKey`・`szLeftTextKey` で、受け入れた側と出て行かれた側のメッセージを変えられる。移った人数を返す。 |
| `playerData(pPlayer)`、`savePlayerData(pPlayer, dData)` | フックがプレイヤーごとに覚えておく辞書（セーブされる）。 |
| `playerCities(pPlayer)` | プレイヤーの都市の一覧。 |
| `forceGameOption(pPlayer, eTrait, 'GAMEOPTION_X')` | ゲームオプションを有効にする（下記）。 |
| `improvementReplacedValue(eOld, eNew, szNew, dValues)` | `PyOnImprovementChanged` 用。新しい施設が `szNew` なら、辞書 `dValues`（施設の種類 → 数）の古い施設の値。ほかは 0。 |
| `greatMerchantTradeGold(iTradeProfit)` | 大商人の交易任務の金。`(iBaseTrade + iTradeMultiplier × iTradeProfit)` にゲーム速度の交易の割合を掛ける（ゲームと同じ）。`iTradeProfit` は行き先の交易路の利益の代わりの値（5 で外国の人口 12 程度の都市）。 |

例:

```xml
<PyOnCityLost>bConquest and createPartisans(pPlayer, pCity, 2 + iPopulation, iCultureLevel)</PyOnCityLost>
<PyOnCityAcquired>bConquest and createConscripts(pPlayer, pCity, 1 + countCityReligions(pCity, pPlayer.getStateReligion()))</PyOnCityAcquired>
<PyOnReligionFounded>createMissionaries(pPlayer, eReligion, 2, pCity)</PyOnReligionFounded>
<PyOnCircumnavigated>iOrder &gt; 1 and gainCircumnavigationMoves(pPlayer)</PyOnCircumnavigated>
<PyOnImprovementChanged>gainImprovementProduction(pPlot.getWorkingCity(), improvementReplacedValue(eOld, eNew, 'IMPROVEMENT_WORKSHOP', {'IMPROVEMENT_FARM': scaleBySpeed(30, 'Train')}))</PyOnImprovementChanged>
```

### forceGameOption

- ゲームオプションをゲーム全体で有効にします。オプションはゲーム全体に 1 つなので、志向を持つプレイヤーだけでなく全員に効きます（AI の志向でも有効にします）。セーブに入り、志向を失っても戻しません。`PyOnGameStart` から呼びます。
- 有効にできるのは `CvHookGameOptions.py` の `FORCEABLE_GAME_OPTIONS` にあるオプションだけです: `NO_CITY_RAZING`・`NO_CITY_FLIPPING`・`FLIPPING_AFTER_CONQUEST`・`NO_BARBARIANS`・`RAGING_BARBARIANS`・`AGGRESSIVE_AI`・`PICK_RELIGION`・`NO_TECH_TRADING`・`NO_TECH_BROKERING`・`PERMANENT_ALLIANCES`・`ALWAYS_WAR`・`ALWAYS_WAR_AI`・`ALWAYS_PEACE`・`ONE_CITY_CHALLENGE`・`NO_CHANGING_WAR_PEACE`・`COMPLETE_KILLS`・`NO_VASSAL_STATES`・`NO_EVENTS`・`NO_ESPIONAGE`・`MULTIPLE_PRODUCTION`（すべて接頭辞 `GAMEOPTION_` を付けます）。ゲームが、使うたびに毎回確かめているオプションです。1 都市チャレンジは従来どおり人間のプレイヤーにだけ効きます。永久戦争は、出会ったときに宣戦します（開始時の外交はもう終わっています）。
- `PyOnGameStart` より前にしか使われないオプション（アドバンス・スタート、どの文明でも指導者、ランダムな性格、新しい乱数の種、Mod のロック、部族の村なし、文明の志向なし・指導者の志向なしのオプション）は `UNFORCEABLE_GAME_OPTIONS` にあり、断られます。どちらの一覧にもないオプションも断られます。
- 矛盾する組み合わせは `CONFLICTING_GAME_OPTIONS` に手で書いてあります: 蛮族なしと破壊的な蛮族、永久戦争と永久平和（どちらの永久戦争も）、永久戦争と恒久同盟、都市の寝返りなしと征服後の寝返り、1 都市チャレンジと都市の破壊なし（1 都市チャレンジは占領した都市を必ず破壊する）。片方が有効なら、もう片方は有効にしません（ゲームの設定が優先、志向どうしは先にフックが呼ばれたほうが優先）。
- **ゲームオプションを足したら**、DLL と Python でそのオプションを確かめているところを読み、2 つの一覧のどちらかに入れ、矛盾する組み合わせを足してください（自動では調べられません）。
- 全員の人間のプレイヤーに、イベントログのメッセージと「OK」のポップアップで知らせます（`PyOnGameStart` のメッセージは画面が出る前なので、イベントログにしか残らないため）。有効にした（緑）、すでに有効、矛盾、開始後は効かない、未確認（赤）の 5 種類です。オプションが有効なら `True` を返します。

```xml
<PyOnGameStart>forceGameOption(pPlayer, eTrait, 'GAMEOPTION_RAGING_BARBARIANS')</PyOnGameStart>
```

### raiseLabyrinth（迷宮）

宣戦された側（`bAggressor` が偽）で、国土にまだ壁がなければ、国土のタイルの辺に壁を立てます。

```xml
<PyOnWarDeclared>raiseLabyrinth(pPlayer, bAggressor, 25, 6)</PyOnWarDeclared>
```

- **作り方:** ユニットが入れる自国の陸のタイルを、辺でつながるまとまりごとに（山脈と水で分かれます）、どの 2 つのタイルの間にも道がある形にします。そのほかの内側の辺には壁を置きますが、`iOpenPercent`% は開けたままにします（100 で内側の壁なし、0 で道が 1 本だけ）。都市が閉じ込められることはありません。
- **外周:** 外周の辺（他国や無主の陸、水との辺。山岳との辺は除く）にも壁を置き、`iGateEdges` 本に 1 本を門として開けます。0 なら外周に壁を置きません。
- **壁の効果:** 持ち主と交戦中のチームのユニットは、壁のある辺を、移動でも攻撃でもまたげません。航空ユニットは越えます。斜めの移動も、壁の角をすり抜けられません。
- **寿命:** 戦争が続く間は残ります。チームがどの文明（蛮族・小文明を除く）とも交戦しなくなると、壁はすべて消えます。持ち主が変わったタイルの壁も消えます。セーブされます。
- 見えているタイルの壁は、万里の長城の絵か、辺の線として地図に出ます（[labyrinth-walls.md](labyrinth-walls.md)）。持ち主と交戦中の文明にメッセージが出ます（`szMessageKey` で替えられます）。
- 乱数は `getSorenRandNum` を使うので、マルチプレイでずれません。
- 説明文は自動では出ないので、志向の `Help` に書きます。

### stopTheWorld（世界を止める）

v3 で足しました。ほかの全文明が `iTurns` ターン（省略すると 1）、無政府状態になり、そのユニットは移動も攻撃もできなくなります。防御と回復はできます。

- **止まるもの:** ほかの全文明と、蛮族のユニット。宗教志向の文明も止まります。
- **止まらないもの:** 自分のチームと属国。
- 自分だけが 1 ターン多く動けるのと同じなので、[`iStockPerEra`](improvement-civic.md) のプロジェクトのように、回数を絞って使います。
- 止まるターンは足し算です。同じターンに 2 回起きると、2 ターン止まります。
- `PythonText` に `TXT_KEY_ACTION_STOP_THE_WORLD` を書くと、効果が説明文に出ます。
- メッセージを変えるには、3 番目と 4 番目の引数にテキストキーを書きます（自分・チーム・属国へのものと、止まった文明へのもの。`%d1` はターン数。前者は、`%d2` が交戦中の文明のターン数）。
- 5 番目の引数（省略すると 1）は、**交戦中の文明**の止まるターンの倍率です。`2` なら、交戦中の文明は `iTurns` の 2 倍止まります。蛮族は `iTurns` のままです。
- ターン数はゲーム速度で変わりません。変えるには、`iTurns` に `scaleBySpeed(2, 'Anarchy')` のように書きます（`scaleBySpeed(2, 'Anarchy')` は、迅速 1・普通 2・優雅 3・マラソン 4 ターン）。

次の例の 2 つ目の `Action` は、AI のためのものです。`bAtWar` の条件と `iAIValue` を持つので、AI は戦争をしている間だけ、このプロジェクトに価値を付けて作ります。

```xml
<ProjectInfo>
	<Type>PROJECT_EXAMPLE_STOP</Type>
	<PrereqOrTraits>
		<TraitType>TRAIT_EXAMPLE</TraitType>
	</PrereqOrTraits>
	<iMaxGlobalInstances>-1</iMaxGlobalInstances>
	<iMaxTeamInstances>-1</iMaxTeamInstances>
	<iStockPerEra>1</iStockPerEra>
	<iCostGrowthPercent>50</iCostGrowthPercent>
	<Actions>
		<Action>
			<When>OnBuilt</When>
			<Do>
				<Python>stopTheWorld(pPlayer)</Python>
				<PythonText>TXT_KEY_ACTION_STOP_THE_WORLD</PythonText>
				<Message>NONE</Message>
			</Do>
		</Action>
		<Action>
			<When>OnBuilt</When>
			<If>
				<bAtWar>1</bAtWar>
			</If>
			<Do>
				<Message>TXT_KEY_MISC_WORLD_STOPPED_AT_WAR</Message>
			</Do>
			<bHidden>1</bHidden>
			<iAIValue>100</iAIValue>
		</Action>
	</Actions>
</ProjectInfo>
```

### offerReligionErasure（宗教を世界から消す）

v3 で足しました（`CvHookReligion.py`）。聖都を占領したとき、その宗教を世界から消せます。人間はポップアップで選び、AI は必ず消します。

```xml
<PyOnCityAcquired>bConquest and offerReligionErasure(pPlayer, pCity, 10, 1, -3)</PyOnCityAcquired>
```

- **なくなるもの:** すべての都市の信仰と聖都、その宗教の寺院・僧院・大聖堂・聖堂（建物の `ReligionType`）、宣教師。その宗教の使徒宮殿もなくなります。ほかの世界遺産は残ります。消えた宗教は二度と創始されません。
- **得るもの:** 壊した建物 1 つにつき `iGoldPerBuilding` の金（ゲーム速度で変わります）。
- **国教にしていた文明:** 国教を失い、`iAnarchyTurns` ターンの無政府状態になります。消したプレイヤーへの態度が `iAttitude` だけ変わり、元に戻りません。
- `eraseHolyCityReligions` は、占領のときでなくても、都市が聖都になっている宗教を消します。[`bPrereqHolyCity`](improvement-civic.md) のプロジェクトの `PyOnBuilt` に書くと、すでに持っている聖都の宗教を消すプロジェクトになります。
- 宗教を 1 つ指定して消すには `eraseReligion(pPlayer, eReligion, iGoldPerBuilding, iAnarchyTurns, iAttitude)` を使います。
- 説明文は自動では出ないので、志向の `Help` に書きます。

## 暦による偉人

### chooseGreatPeopleByCalendar(pPlayer, eTrait, szTech, iCycleYears, iCycleEndYear, szTechTrait)

- `PyOnBeginTurn` に書く関数です（`CvHookCalendar.py`）。チームが `szTech` を持っていれば（`None` なら最初から）、暦の周期が終わるたびに偉人を 1 人選び、首都に出します。`szTechTrait` は省略できます。
- 周期は `iCycleYears` 年で、`iCycleEndYear` 年に 1 つ終わり、その前後も `iCycleYears` 年ごとに終わります（フックはゲームのターンが進む前に呼ばれるので、次のターンの年と今のターンの年をはさむ区切りを数えます。暦はゲーム速度ごとに年の進み方が違うので、速度の補正は要りません）。そのターンに終わった周期の数を返す（0 なら終わっていない）ので、式で `and` につなげられます。
- 選べるのは、既定のユニットが偉人として都市に定住できる（`GreatPeoples` を持つ）ユニットクラス（元のゲームでは預言者・芸術家・科学者・商人・技術者・大将軍・大スパイの 7 種）のうち、その文明にユニットがあるものです（固有ユニットで出します）。一度選んだものは、全員を選ぶまで選べず、全員を選ぶとまた全員を選べます。
- 人間は選択の画面（Esc では閉じられない。ボタンはユニットの名前とアイコン）で選びます。選んだ結果はモッドのネットメッセージで全員のコンピューターに届き、そこでユニットを出すので、マルチプレイでずれません。AI は乱数で選びます。
- 首都がないときや、選ぶ前にロードして画面が消えたとき（選択の画面はセーブされない）は未選択のまま残り、次のターンの初めにもう一度画面を出します。未選択が 2 つ以上なら、1 つ選ぶたびに次の画面を出します。出したときに本人にメッセージ（首都の位置。偉人の誕生の音）が出ます。
- `szTechTrait`（省略可）: チームが `szTech` を持っていれば、その志向を永続的に与えます（`gainTrait`）。与えるのは、技術を得た次のターンの初めです。`bLongCountCalendar` を持つ志向を書けば、偉人を解禁するのと同じ技術で暦が切り替わります（技術名を 1 か所に書けます）。
- フックの説明文は自動では出ないので、志向の `Help` に書きます。

```xml
<PyOnBeginTurn>chooseGreatPeopleByCalendar(pPlayer, eTrait, 'TECH_WRITING', 394, 2012, 'TRAIT_EXAMPLE_LONG_COUNT')</PyOnBeginTurn>
```

### TraitInfo/bLongCountCalendar

- 値: boolean。
- そのプレイヤーの画面の右上の日付を、年の代わりにマヤの長期暦（`長期暦 13.0.0.0.0`。バクトゥン.カトゥン.トゥン.ウィナル.キン）で出します。
- 西暦 2012 年 12 月 21 日を 13.0.0.0.0 とし（GMT 相関）、ターンの月から日数を数えます（1 か月 = 365.2425 / 12 日）。紀元前 3114 年 8 月 11 日の基準日より前は、その前の周期（同じく 13.0.0.0.0 で終わる）で数えます。ゲームの暦は細かくても月までなので、下の 2 桁はおおよその値です。暦がターン数（`CALENDAR_TURNS`）のときは変えません。
- 日付にマウスを重ねると、ゲームの暦の日付（「紀元前3760年」など）が出ます。イベントログ・リプレイ・セーブ名・勝利の画面などの日付は西暦のままです。
- `chooseGreatPeopleByCalendar` とは別のタグなので、片方だけでも使えます。
- Python: `CyPlayer.isLongCountCalendar()`、`CvTraitInfo.isLongCountCalendar()`。

## 優先地域（条約）

世界を 2 つの半分に分ける条約（トルデシリャス条約のようなもの）のための関数です（`CvHookTreaty.py`）。効果は志向の説明文には自動で出ません。

| 関数 | 書く場所 | 意味 |
|---|---|---|
| `chooseTreatyZone(pPlayer, eTrait)` | 1 回だけ（たとえば `PyOnProjectBuilt`） | その時点の首都の x を線として固定し、地図の西半分か東半分をそのプレイヤーの地域に選ぶ。人間はポップアップで選び、AI は陸のタイルが多い側（同数なら西）。選ぶと全員にメッセージが出る。首都が移っても線は動かない。東西につながった地図では、線の列と地球の反対側の列は両方に入り、残りを半分ずつ分ける。つながっていない地図では、線の位置で分ける（均等にならない）。状態は志向のカウンターに入る。選択待ちのままロードしたら、`treatyZoneTurn` が次のターンにもう一度出す。 |
| `treatyZoneTurn(pPlayer, eTrait, iGoldPerCity, szSource)` | `PyOnBeginTurn` | 地域にあるほかのプレイヤー（蛮族を除く）の都市 1 つにつき、金 `iGoldPerCity`。金を得たターンは本人に「（`szSource` の名前）より[金]N を取得。」と出る（`szSource` は `'PROJECT_TORDESILLAS'` のような種類の名前で、接頭辞でプロジェクト・建物・志向・社会制度・技術を見分ける。省略すると志向の名前）。いつ誰が建てた都市でも、占領・譲渡で持ち主が変わった都市でも、そのときの状態で数える。都市の数を返す。 |
| `offerTreatyTerms(pPlayer, eTrait, pCity, iGold, 'BUILDINGCLASS_X')` | `PyOnOtherCityFounded` | ほかのプレイヤー（蛮族・同じチームを除く）が地域に都市を建てたら、建てた側が 1 つ選ぶ: `iGold` ゴールドを払う（それだけの資金があるときだけ）、建てた側のチームが持ち、志向の持ち主のチームが持たない技術をランダムに 1 つ渡す（今研究できるものがあればその中から）、その都市にその種類の建物（既定の建物）が建つ。人間はポップアップ、AI はランダム。結果は両方にメッセージが出る。ポップアップに答える前にロードすると、条件はなくなる（もう一度は出ない）。 |

- **色分け:** 開拓者など都市を建てられるユニットを選んでいる間、地域の見えている陸のタイルを、地域の持ち主のメインの色で塗ります。ゲームが消す層に描くので、選択を外すと消えます。`PyOnBeginTurn` に `treatyZoneTurn` を書いた志向が対象です。

```xml
<PyOnProjectBuilt>chooseTreatyZone(pPlayer, eTrait)</PyOnProjectBuilt>
<PyOnBeginTurn>treatyZoneTurn(pPlayer, eTrait, 2, 'PROJECT_TORDESILLAS')</PyOnBeginTurn>
<PyOnOtherCityFounded>offerTreatyTerms(pPlayer, eTrait, pCity, 100, 'BUILDINGCLASS_WALLS')</PyOnOtherCityFounded>
```

## TraitInfo/ConditionalFreeTraits

- 値: `<ConditionalFreeTrait>` のリスト。何個でも書けます。
- この志向を持つ間、各項目は条件を満たすときにその志向を与えます。各項目は `TraitType`（与える志向）と条件（どれも省略可）を持ち、**書いた条件のすべて**を満たすときに与えます。
- 与えた志向がさらに `ConditionalFreeTraits` を持っていてもかまいません（変化がなくなるまで繰り返します）。ただし輪（A が B を、B が A を与える。ほかの志向を経由する場合と、自分自身を与える場合も）にすると、一度得た志向が互いを与え合い、条件が外れても残ります（`tools\check_refs.ps1` が警告します）。
- 既存のセーブでは、次のターンの初めに与えます。

**条件**

| タグ | 意味 |
|---|---|
| `bAtWar` | 蛮族・小文明以外のどこかと交戦中（チーム単位）。 |
| `bAtPeace` | 交戦していない。 |
| `bDefensiveWar` | 自分のチームに宣戦してきた、蛮族・小文明以外のチームと交戦中。 |
| `bOutmatched`（v3） | 交戦中の文明の軍事力の合計が、属国を含む自分のチームの軍事力より上（ゲーム情報の画面の軍事力。蛮族・小文明は数えない）。反映は最大 1 ターン遅れる。 |
| `bInvaded`（v3） | 交戦中の文明の戦える陸のユニットが、自分のチームの領土の陸のタイルにいる（船に乗ったユニットと、蛮族・小文明のユニットは数えない）。反映は最大 1 ターン遅れる。 |
| `StateReligion` | その宗教が国教。 |
| `bNoStateReligion` | 国教なし。 |
| `EraMin`, `EraMax` | そのプレイヤーの今の時代が範囲内。 |
| `PrereqCivic` | その社会制度を採用中。 |
| `bFavoriteCivic` | 指導者の `FavoriteCivic` を採用中（`ReplacedCivic` で置き換えた制度も採用中として扱う）。AI の性格ではなくプレイヤーの指導者で引くので、性格ランダムのオプションでも変わらない。制度をやめると外れる。説明文には、読んでいるプレイヤーがその志向を持っていれば、その指導者の制度名も出す。社会制度の画面では、その制度の名前を黄色にし、説明欄に行を出す。同じ項目のほかの条件は見ない。 |
| `iMinUnitsKilled` | ゲーム全体で倒した敵ユニットの累計が N 体以上（蛮族・動物も数える。倒した側のプレイヤーに数え、輸送中のユニットも 1 体ずつ数える。捕獲は数えない）。 |
| `iMinCitiesConquered` | 占領した都市の累計が N 個以上（征服で数えるので、奪い返しも破壊した都市も数え、文化による転向と取引は数えない。解放で元の持ち主に戻った場合は受け取った側に数える）。 |
| `PrereqTech` | チームがその技術を持っている（技術で目覚める志向用）。 |
| `bGoldenAge`, `bNoGoldenAge` | 黄金時代中 / 黄金時代でない。 |
| `bAnarchy`, `bNoAnarchy` | 無政府状態中 / 無政府状態でない。 |
| `iMinCities`, `iMaxCities` | 都市数が N 以上 / N 以下（0 は制限なし）。 |
| `PrereqBonus` | その資源を使える（首都の交易網の資源で、交易画面と同じ数え方）。ターンの初めにだけ更新するので、反映は最大 1 ターン遅れる。 |
| `PrereqBuildingClass` | その建物クラスの建物をどこかの都市に持つ（陳腐化していても数える）。生産で完成したときと都市の取得・破壊で更新し、無料の建物・イベント・Python で置いた建物はターンの初めに反映する。 |
| `bVassal`, `bHasVassal` | チームが属国である / 属国を持つ。人間のプレイヤーが属国になるには `bHumanCanBeVassal` が要る（`trait-diplomacy.md`）。 |
| `iMinScoreRank` | スコアの順位が N 位以下（1 が首位）。ターンの初めにだけ更新する。 |
| `PrereqAndTraits`（v4） | 並べた志向（`TraitType`）をすべて持っている。 |
| `PyCondition` | Python の式（名前は `pPlayer` と、与える志向 `eTrait`）。ほかの条件をすべて満たすときに最後に評価し、真なら満たす。ゲームを変えてはいけない。判定し直すのは下に書いた時点とターンの初めなので、資金や人口の条件は次のターンに反映される。 |
| `PyConditionText` | 説明文に出す条件のテキストキー（省略すると「特別な条件」）。 |

- **戦績:** 2 つの累計は減らないので、この 2 つの条件だけの志向は、一度得ると失いません（成長する志向）。条件を満たした瞬間に志向を与え、本人にだけメッセージが出ます。
- **条件を判定し直すとき:** 戦争の開始・終了、戦績の増加、国教の変更、時代の変化、社会制度の変更、黄金時代・無政府状態の開始・終了、都市の建設・獲得・破壊、技術の取得、属国の変化、`ConditionalFreeTraits` を持つ志向を得た・失ったとき、ゲーム開始時（`PyOnGameStart` の前）、ターンの初め（`PyOnBeginTurn` の前。ほかの経路の変化もここで反映）です。志向そのものが条件を変える組み合わせ（例: 都市数で得た志向が都市数を変える）は付け外しを繰り返しえますが、判定するのはこの時点だけなので、止まらなくなることはありません。
- **説明文:** 志向に「攻撃志向を得る（戦時）」のような行が出ます（志向・宗教・社会制度はリンク）。戦績の条件・都市数・スコアの順位は、読んでいるプレイヤーがその志向を持っていれば、現在の値も出します。建物は建物クラスの既定の建物の名前です。`PrereqCivic` の項目は、その社会制度の説明にも出ます（「X があれば Y を得る（平時）」。置き換えた制度の説明にも出る。ゲーム中は操作中のプレイヤーの志向の分だけ、ペディアでは全部）。
- Python: `CyPlayer.getConditionalTraitCount(eTrait)`・`updateConditionalTraits()`・`getNumUnitsKilled()`・`getNumCitiesConquered()`、`CvTraitInfo.getNumConditionalFreeTraits()`・`getConditionalFreeTraitType(i)`。

```xml
<ConditionalFreeTraits>
	<ConditionalFreeTrait>
		<TraitType>TRAIT_AGGRESSIVE</TraitType>
		<bAtWar>1</bAtWar>
	</ConditionalFreeTrait>
	<ConditionalFreeTrait>
		<TraitType>TRAIT_EXAMPLE_VETERAN</TraitType>
		<iMinUnitsKilled>50</iMinUnitsKilled>
	</ConditionalFreeTrait>
	<ConditionalFreeTrait>
		<TraitType>TRAIT_EXAMPLE_RICH</TraitType>
		<bNoAnarchy>1</bNoAnarchy>
		<PyCondition>pPlayer.getGold() &gt;= 200</PyCondition>
	</ConditionalFreeTrait>
</ConditionalFreeTraits>
```

## DLL にフックを足すには

DLL を改造して新しいフックを足すときは、次を行います。`CvEnums.h` の `TRAIT_PYHOOK_LIST` の末尾に 1 行。`CvTraitInterface.py` の `HOOK_ARGUMENTS` に 1 行（`pPlayer`・`eTrait` の後の引数の名前）。`CIV4CivilizationsSchema.xml` の `ElementType` と `TraitInfo` の `element`。出来事が起きる場所で `CvPlayer::doTraitPythonHook(eHook)`（引数があるときは `doTraitPythonHook(eHook, CvTraitHookArgs().addCity(pCity).addInt(eX))`。引数は順に足す。都市・ユニット・マップ上の位置・整数）を呼びます。読み込みと名前の表は自動で増えます。`CvActions.cpp` の `g_aActionEvents` にも 1 行（とその文章）を足すと、`Actions` でもその出来事を使えます。

ユニットと昇進のフックは `CvUnitEvents.h` の `UNIT_EVENT_LIST` に、建造物・技術・社会制度・宗教・企業・プロジェクト・施設のフックは `CvInfoEvents.cpp` の `g_asz〜EventTags` に足します（[actions.md](actions.md#dll-に足すには)）。そのほかの Info のフックは、`CvHookErrors.py` の `INFO_HOOKS` に 1 行足し（モジュール・Info・タグ・引数の名前）、式を `evalHook` で評価します。
