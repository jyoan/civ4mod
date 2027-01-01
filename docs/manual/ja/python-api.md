# Python から仕組みを動かす関数

この Mod の仕組みは、タグを書けば自動で動きます。この章の関数は、同じ仕組みを Python から動かします。タグにはない時点で仕組みを動かせます（あるタイルだけの迷宮の壁、投票なしの破門と十字軍、寝返るユニット、ほかの指導者から得る志向、独立戦争、地図の端のつながりなど）。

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
| `CyPlayer.changeLeader(eLeader)`（v3） | 指導者を替える。[actions.md](actions.md) の `LeaderType` と同じ。 |
| `CyPlayer.setTraitTurns(eTrait, iTurns)` | その志向を `iTurns` ターン持つ。0 で終わる（[trait-hooks.md](trait-hooks.md)）。 |
| `CyPlayer.setTraitCounter(eTrait, iValue)`・`changeTraitCounter(eTrait, iChange)` | 志向のカウンター（[trait-hooks.md](trait-hooks.md)）。 |
| `CyPlayer.updateConditionalTraits()` | `ConditionalFreeTraits` の条件を、ターンの初めを待たずに今調べ直す。 |
| `CyPlayer.gainBasicTraitsOf(eFrom, bAll, szMessageKey)` | `eFrom` の指導者と文明の基本の志向（`bBasicTrait`）のうち、まだ持っていないものを永久に得る。1 つをランダムに（`bAll` が偽）、またはすべて（`bAll` が真）。`eFrom` が最初から持つ志向で、ゲーム中に得たものは含まない。`TraitGain` のタグと同じ働き。志向ごとにメッセージ `szMessageKey`（`%s1` が `eFrom` の指導者、`%s2` が志向）が出る。Mod のキーは `TXT_KEY_MISC_TRAIT_GAINED_BY_CAPITAL`・`TXT_KEY_MISC_TRAIT_GAINED_BY_ELIMINATION`・`TXT_KEY_MISC_TRAIT_GAINED_BY_FRIENDLY`。該当する志向がなければ何もしない。 |

## 迷宮の壁

壁はタイルの辺に立ちます。`raiseLabyrinth`（[trait-hooks.md](trait-hooks.md)）の壁と同じく、タイルの持ち主と交戦中のチームのユニットを止めます。万里の長城の絵か、辺の線（[labyrinth-walls.md](labyrinth-walls.md)）で表示します。

| 関数 | 働き |
|---|---|
| `CyPlayer.makeLabyrinth(iOpenPercent, iGateEdges)` | そのプレイヤーの国土を今すぐ迷宮にする（宣戦されたときの `raiseLabyrinth` と同じ）。国土にもう壁があれば何もせず `False` を返す。 |
| `CyPlayer.hasLabyrinth()` | そのプレイヤーのタイルに壁があれば真。 |
| `CyPlayer.clearLabyrinth()` | そのプレイヤーのすべてのタイルの迷宮の壁を消す。志向の `Borders/Wall` の壁は残る。 |
| `CyPlot.getOutpostPlayer()` | 施設の `bClaimsPlot` でそのタイルを領土にしている文明。なければ -1。 |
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
| `CyPlayer.excommunicate(eVote, eVoteSource)` | 投票元 `eVoteSource` の決議 `eVote` が可決されたのと同じく、そのプレイヤーを破門する。決議の `Excommunication` の値（無政府期間、投票できる加盟国との取引の停止、不満、態度とその減衰。[trait-diplomacy.md](trait-diplomacy.md)）を使う。宗教は投票元の宗教で、投票元に宗教がなければ（使徒宮殿が建っていない）そのプレイヤーの国教。どちらもなければ、無政府期間と取引の停止だけが起きる。`Excommunication` のない決議では何もしない。本人にメッセージが出る。 |
| `CyPlayer.liftExcommunication()` | そのプレイヤーの破門を一度に解く。不満、態度、新しい取引の禁止、票の 0 がなくなる。始まった無政府期間は続き、破棄された取引は戻らない。本人にメッセージが出る。破門されていなければ `False` を返す。 |
| `CyPlayer.startCrusade(eVote, eLeader, eVoteSource, eReligion, bAtWar, bDeclareWar, iTurns, bCheckCooldown, szMessageKey)` | 投票なしで、そのプレイヤーへの十字軍を始める。効果は決議 `eVote` の `Crusade` の値（ターン数、和平不可、昇進、`CrusaderTraits`、`TargetTraits`、態度、待ち期間、`bEndOnConversion`。[trait-diplomacy.md](trait-diplomacy.md)）。決議は、機関が選べるものでなくてかまわない（`DiploVotes` が空の決議は提案されないが、ここでは使える）。下を参照。 |
| `CyPlayer.endCrusade()` | そのプレイヤーへの十字軍を今すぐ終える。期間が切れたときと同じく、十字軍の昇進と志向が外れ、次の十字軍までの待ち期間が始まる。そのプレイヤーへの十字軍がなければ（`getCrusadeVote()` が -1）何もしない。 |

**`startCrusade` の引数:**

- **候補**は、`eLeader`（プレイヤー）、`eVoteSource` の投票できる加盟国、国教が `eReligion` の文明、`bAtWar` が真ならそのプレイヤーと戦争中の文明です。外すものには -1（または偽）を渡します。そのプレイヤーのチームは加わりません。
- `bDeclareWar` が真なら、候補は宣戦できればそのプレイヤーに宣戦します。決議に `bSecretaryGeneralNoWar` があれば、`eVoteSource` の事務総長のチームは宣戦しません。そのプレイヤーと戦争中の候補が十字軍の参加国です。参加国がいなくても十字軍は始まります（そのときは `TargetTraits` の志向をそのプレイヤーが持つだけです）。
- **十字軍の宗教**（`bEndOnConversion` に使う）は `eReligion`、-1 なら `eVoteSource` の宗教です。`getCrusadeReligion()` で読めます。
- `iTurns` の -1 は決議の `iTurns` です。どちらもゲーム速度の割合を掛けます。0 なら候補が宣戦するだけで、`False` を返します。
- `bCheckCooldown` が真なら、前の十字軍の待ち期間の間は何もしません。そのプレイヤーへの十字軍がすでにあれば、先に終わります。
- メッセージ `szMessageKey`（`%s1` そのプレイヤーの文明）が、そのプレイヤーと参加国に出ます。空なら `TXT_KEY_MISC_CRUSADE_BEGINS` です。
- 十字軍が始まれば `True` を返します。`CvHookUtils.py` の共通関数 `startCrusade` は、名前で受け取ります（[trait-hooks.md](trait-hooks.md)）。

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
| `CyUnit.turnTo(eDirection)`（v3） | ユニットを `eDirection`（`DirectionTypes`）の方向に向け、残りの移動力をすべて使う。向きが戦闘に効くのは、昇進の `Facing`（[promotion-combat.md](promotion-combat.md)）を持つユニットだけ。 |

## 独立戦争

| 関数 | 働き |
|---|---|
| `CyPlayer.setIndependenceMaster(eMaster, iPeacePercent, iCityPercent, iEliminatePercent)` | この属国（どの属国でもよい）の宗主国 `eMaster` を、独立戦争の相手にする。`FoundingOverlord` で作られた宗主国と同じく（[trait-diplomacy.md](trait-diplomacy.md)）、どの形で属国を抜けても独立戦争になり、その終わりに、通常の長さの `iPeacePercent`（戦果が上回っての講和）、`iCityPercent`（宗主国から奪った都市を持ったままの講和）、`iEliminatePercent`（宗主国を滅ぼした）% の黄金期を得る。-1 なら `FoundingOverlord` を持つ志向の値。値は保存される。独立戦争の最中か、`eMaster` がそのプレイヤーの宗主国（そのプレイヤーのチームが属国になっているチームのリーダー）でなければ `False` を返す。 |
| `CyPlayer.declareIndependence()` | `setIndependenceMaster` か `FoundingOverlord` の後（`getIndependenceState()` が 1）、属国が今すぐ独立戦争を宣言する。属国の取引を解消できるまでのターン数を待たない。戦争が始まれば `True` を返す。 |

## 地図の端

| 関数 | 働き |
|---|---|
| `CyMap.setExtraWrap(bWrapX, bWrapY, bMeltIce)` | 地図の東西の端（`bWrapX`）と南北の端（`bWrapY`）をつなぎ、地図の氷をすべて解かす（`bMeltIce`）。次に呼ぶまで続く（保存される）。地図スクリプトと志向のつながりに足すもので、`False` にしても、それらがつないだ端は切らず、志向が解かした氷も戻さない。氷は端をつないでいるかどうかに関係なく解ける。端が変わると、都市・文化圏・視界・経路・交易路を計算し直し、人間のプレイヤーにメッセージが出る。値は `isExtraWrapX()`・`isExtraWrapY()`・`isExtraMeltIce()`、今の端のつながりは `isWrapX()`・`isWrapY()` で読む。 |

## 施設

| 関数 | 働き |
|---|---|
| `CyPlot.transformImprovement()` | そのタイルの施設を今すぐ変化させる（施設の `Transform`。[improvement-civic.md](improvement-civic.md)）。市民が必要なターン数を働いたときと同じで、新しい施設、地形・地物・形の変化、タイルの都市への資源の吸収が起きる。ターン数の数え直しも始まる。`Transform` のある施設がなければ何もせず `False` を返す。ターン数は `getTransformTurnsLeft()` と `CyGame().getImprovementTransformTurns(eImprovement)` で読む。 |

## 画面の説明文（v3）

| 関数 | 働き |
|---|---|
| `CyGameTextMgr().getWidgetHelp(iWidget, iData1, iData2, bOption)` | 画面の部品にマウスを重ねたときに出る文を返す。`iWidget` は部品の種類（`int(WidgetTypes.WIDGET_HELP_HEALTH)` など）、`iData1`・`iData2` は Python の画面で部品に渡す値と同じ。開いている都市や選んだユニットについて書く部品では、先にその都市を開くか、ユニットを選んでおく。 |
| `CyGameTextMgr().getPlotHelp(pPlot, pCity, bAlt)` | 地図のタイル `pPlot` にマウスを重ねたときに出る文を返す（`pCity` は `None`）。`pCity` を渡し、`pPlot` を `None` にすると、都市の名前のバーの文。`bAlt` が `True` なら、Alt キーを押したときの文（選んだユニットの勝率）。 |

この 2 つは文を返すだけでゲームを変えないので、画面からも呼べます。説明文が正しく出るかを Python で調べるときに使えます。`iData1`・`iData2` には、その部品に合う番号だけを渡してください（本体の関数をそのまま呼ぶので、範囲外の番号では強制終了することがあります）。

## 取引（v4）

| 関数 | 働き |
|---|---|
| `CyGame.implementDeal(eWho, eOtherWho, aTrades, aOtherTrades)`（v4） | `eWho` が `aTrades` を、`eOtherWho` が `aOtherTrades` を渡す取引を、相手に聞かずに今すぐ結ぶ。どちらも `TradeData` のリスト（空でもよい）。渡せないもの（`CyPlayer.canTradeItem`）は入れない。 |

## そのほかの関数

次の関数は、タグと一緒に説明してあります。

| 関数 | 章 |
|---|---|
| `CyCity.relocate(eDirection)`（都市が 1 タイル動く） | [improvement-civic.md](improvement-civic.md) |
| `CyCity.unsettleGreatPerson(eSpecialist)`・`hurryGreatPeople()` | [trait-economy.md](trait-economy.md) |
| `CyGame.changeForceCivicCount(eCivic, iChange)` | [improvement-civic.md](improvement-civic.md) |
| `CyPlayer.ignoreEvent(iEventTriggeredId)` | [trait-rules.md](trait-rules.md) |
| `CyPlayer.provokeWar(eTarget)`（AI の `eTarget` がこのプレイヤーに宣戦布告する） | [trait-diplomacy.md](trait-diplomacy.md) |
| `CyUnit.cast(iSpell)`・`setHasCasted(bValue)`・`setDuration(iValue)`・`changeDuration(iChange)` | [spell.md](spell.md) |
