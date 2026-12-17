# Python から仕組みを動かす関数

この Mod の仕組みは、タグを書けば自動で動きます。この章の関数は、同じ仕組みを Python から動かします。タグにはない時点で仕組みを動かせます（あるタイルだけの迷宮の壁、投票なしの破門、寝返るユニット、ほかの指導者から得る志向など）。

呼ぶ場所は、志向の Python フック（[trait-hooks.md](trait-hooks.md)）、建物・昇進・技術・社会制度・ユニットのフック、呪文の `PyResult`（[spell.md](spell.md)）、ランダムイベントの `PythonCallback`、`CvEventManager.py` です。仕組みの状態を読む関数（`get...`・`is...`・`can...`）は、ほかの章のタグの項目に書いてあります。

## 呼んでよい場所

- **ゲーム状態を変えます。** すべてのマシンで同じ順に動くコードからだけ呼んでください。フック、呪文、イベントのコールバック、すべてのマシンに届く `CvEventManager.py` のイベント（`onBeginPlayerTurn`・`onCityBuilt` など）です。
- **画面からは呼ばないでください。** 画面・ポップアップ・インターフェースのボタン・`onUpdate` の Python は、1 人のプレイヤーのマシンでしか動きません。そこでゲームを変えると、マルチプレイが同期しなくなります。人間のプレイヤーに選ばせるときは、画面から `CyMessageControl().sendModNetMessage(iData1, iData2, iData3, iData4, iData5)` で選択を送り、すべてのマシンで動く `CvEventManager.onModNetMessage` で関数を呼びます。`iData1` の負の数の一部はこの Mod が使っています（`CvHookCalendar.py` の先頭に一覧があります）。ほかの数を選んでください。
- **乱数**は、自分のコードでも `CyGame().getSorenRandNum(iNum, "reason")` を使います。下の関数は自分でそれを使っています。
- **名前ではなく番号で渡します。** 引数は Info とプレイヤーの番号です（`gc.getInfoTypeForString('VOTE_EXCOMMUNICATE')`、`pPlayer.getID()`、`CardinalDirectionTypes.CARDINALDIRECTION_NORTH`）。範囲外の番号では何もしません。値を返す関数は、そのとき `False`、0、`None` のオブジェクト（`isNone()`）を返します。
- **説明文は自動では出ません。** フックがすることは、志向（またはほかの Info）の `Help` に書いてください。

`CvHookUtils.py` の共通関数（`createPartisans`・`raiseLabyrinth`・`gainTrait` など。[trait-hooks.md](trait-hooks.md)）は、これらの関数を使って作ってあり、種類の名前を文字列で受け取ります。合うものがあればそちらを使ってください。

## 志向

| 関数 | 働き |
|---|---|
| `CyPlayer.changeFreeTraitCount(eTrait, iChange)` | 志向を与える（+1）・取り上げる（-1）。[misc.md](misc.md) の「ゲーム中の志向の付け外し」。 |
| `CyPlayer.setTraitTurns(eTrait, iTurns)` | その志向を `iTurns` ターン持つ。0 で終わる（[trait-hooks.md](trait-hooks.md)）。 |
| `CyPlayer.setTraitCounter(eTrait, iValue)`・`changeTraitCounter(eTrait, iChange)` | 志向のカウンター（[trait-hooks.md](trait-hooks.md)）。 |
| `CyPlayer.updateConditionalTraits()` | `ConditionalFreeTraits` の条件を、ターンの初めを待たずに今調べ直す。 |
| `CyPlayer.gainBasicTraitsOf(eFrom, bAll, szMessageKey)` | `eFrom` の指導者と文明の基本の志向（`bBasicTrait`）のうち、まだ持っていないものを永久に得る。1 つをランダムに（`bAll` が偽）、またはすべて（`bAll` が真）。`eFrom` が最初から持つ志向で、ゲーム中に得たものは含まない。`TraitGain` のタグと同じ働き。志向ごとにメッセージ `szMessageKey`（`%s1` が `eFrom` の指導者、`%s2` が志向）が出る。Mod のキーは `TXT_KEY_MISC_TRAIT_GAINED_BY_CAPITAL`・`TXT_KEY_MISC_TRAIT_GAINED_BY_ELIMINATION`・`TXT_KEY_MISC_TRAIT_GAINED_BY_FRIENDLY`。該当する志向がなければ何もしない。 |

## 迷宮の壁

壁はタイルの辺に立ちます。`raiseLabyrinth`（[trait-hooks.md](trait-hooks.md)）の壁と同じく、タイルの持ち主と交戦中のチームのユニットを止めます。辺の線、または万里の長城の絵（[labyrinth-walls.md](labyrinth-walls.md)）で表示します。

| 関数 | 働き |
|---|---|
| `CyPlayer.makeLabyrinth(iOpenPercent, iGateEdges)` | そのプレイヤーの国土を今すぐ迷宮にする（宣戦されたときの `raiseLabyrinth` と同じ）。国土にもう壁があれば何もせず `False` を返す。 |
| `CyPlayer.hasLabyrinth()` | そのプレイヤーのタイルに壁があれば真。 |
| `CyPlayer.clearLabyrinth()` | そのプレイヤーのすべてのタイルの壁を消す。 |
| `CyPlot.getLabyrinthWalls()` | そのタイルの壁をビットで返す。北 1、東 2、南 4、西 8（`1 << CardinalDirectionTypes`）。 |
| `CyPlot.isLabyrinthWall(eEdge)` | そのタイルのその辺に壁があれば真。 |
| `CyPlot.setLabyrinthWall(eEdge, bValue)` | そのタイルのその辺に壁を置く（`True`）・消す（`False`）。 |
| `CyPlot.clearLabyrinthWalls()` | そのタイルの壁をすべて消す。 |

- **辺には 2 つの側があります。** 隣り合うどちらかのタイルに壁があれば、その辺は閉じます（向こう側のタイルでは反対の辺の壁）。辺を開けるには、両方のタイルの壁を消します。
- **壁が効くのは持ち主のいるタイルだけ**で、その持ち主と交戦中のチームのユニットに効きます。持ち主のいないタイルや平和なときは、残っていても何も止めません。
- **壁が消えるとき:** タイルの持ち主が変わったとき。また、チームが和平してどの文明（蛮族と小文明は除く）とも戦争していなくなると、そのプレイヤーの壁がすべて消えます。この章の関数で置いた壁も同じです。

## 使徒宮殿の決議

| 関数 | 働き |
|---|---|
| `CyPlayer.excommunicate(eVote, eVoteSource)` | 投票元 `eVoteSource` の決議 `eVote` が可決されたのと同じく、そのプレイヤーを破門する。決議の `Excommunication` の値（無政府期間、投票できる加盟国との取引の停止、不満、態度とその減衰。[trait-diplomacy.md](trait-diplomacy.md)）を使う。宗教は投票元の宗教で、投票元に宗教がなければ（使徒宮殿が建っていない）そのプレイヤーの国教。どちらもなければ、無政府期間と取引の停止だけが起きる。`Excommunication` のない決議では何もしない。 |
| `CyPlayer.endCrusade()` | そのプレイヤーへの十字軍を今すぐ終える。期間が切れたときと同じく、昇進が外れ、次の十字軍までの待ち期間が始まる。そのプレイヤーへの十字軍がなければ（`getCrusadeVote()` が -1）何もしない。 |

## ユニットの貸与

| 関数 | 働き |
|---|---|
| `CyPlayer.lendLease(eTarget, iUnitID)` | ユニット `iUnitID` とそのグループのユニットを `eTarget` に送る。行動ボタン「レンドリース」でポップアップから選んだときと同じで、`LendLease` の条件・研究・資金・態度もそのまま（[trait-diplomacy.md](trait-diplomacy.md)）。プレイヤーに `bLendLease` がない、`canLendLeaseTo(eTarget)` が偽、ユニットを送れない（自分の都市にいる必要がある）ときは何もしない。送ったかどうかは、あとで `pPlayer.getUnit(iUnitID).isNone()` で確かめる。 |

## 態度

| 関数 | 働き |
|---|---|
| `CyPlayer.changeLiberationAttitude(ePlayer, iChange)` | そのプレイヤー（AI）の `ePlayer` への態度を `iChange` 変える。`Liberation/iAttitudeChange` が足す値と同じで、態度の説明の「我々の都市を解放してくれた」の行に出る。保存され、減衰しない。`getLiberationAttitude(ePlayer)` で読む。 |

## ユニット

| 関数 | 働き |
|---|---|
| `CyUnit.joinPlayer(ePlayer)` | そのユニットが、同じタイルで `ePlayer` のユニットになる（`Barbarian/bUnitsJoin` で蛮族が配下になるのと同じ）。経験値・レベル・昇進・損傷・使った移動力・名前は残り（アップグレードと同じ）、新しい持ち主の無料の昇進が付く。ユニットの `PyOnCreated` と `PyOnDeath` は呼ばない。死ぬところのユニット、輸送中のユニット、ユニットを載せているユニットはできない。自分の持ち主や、生きていないプレイヤーにもできない。新しいユニットを返し、何もしなかったときは `None` のオブジェクトを返す。元のユニットはなくなるので、返ったユニットを使う。 |

## 施設

| 関数 | 働き |
|---|---|
| `CyPlot.transformImprovement()` | そのタイルの施設を今すぐ変化させる（施設の `Transform`。[improvement-civic.md](improvement-civic.md)）。市民が必要なターン数を働いたときと同じで、新しい施設、地形・地物・形の変化、タイルの都市への資源の吸収が起きる。ターン数の数え直しも始まる。`Transform` のある施設がなければ何もせず `False` を返す。ターン数は `getTransformTurnsLeft()` と `CyGame().getImprovementTransformTurns(eImprovement)` で読む。 |

## そのほかの関数

次の関数は、タグと一緒に説明してあります。

| 関数 | 章 |
|---|---|
| `CyCity.relocate(eDirection)`（都市が 1 タイル動く） | [improvement-civic.md](improvement-civic.md) |
| `CyCity.unsettleGreatPerson(eSpecialist)`・`hurryGreatPeople()` | [trait-economy.md](trait-economy.md) |
| `CyGame.changeForceCivicCount(eCivic, iChange)` | [improvement-civic.md](improvement-civic.md) |
| `CyPlayer.ignoreEvent(iEventTriggeredId)` | [trait-rules.md](trait-rules.md) |
| `CyUnit.cast(iSpell)`・`setHasCasted(bValue)`・`setDuration(iValue)`・`changeDuration(iChange)` | [spell.md](spell.md) |
