# 志向のタグ（Python フック・条件）

志向の Python フック（`Py...`）と `CvHookUtils.py` の共通関数、志向の条件（`ConditionalFreeTraits`）。


## `TraitInfo/PyOnGameStart`、`PyOnBeginTurn`、`PyOnCityFounded`、`PyOnCityAcquired`、`PyOnCorporationFounded`、`PyOnCityLost`、`PyOnBuildingBuilt`、`PyOnReligionFounded`、`PyOnGained`、`PyOnLost`

- ファイル: `CIV4TraitInfos.xml`
- 志向の Python フック。
- Python の式を書き、`EntryPoints\CvTraitInterface.py` が評価する（呪文の `PyResult` と同じ方式）。
- 式は初めて使うときに 1 回だけコンパイルし、その結果を使い回す（2026-12-17。今は `CvHookErrors.evalHook`。志向・建物・昇進・技術・社会制度・ユニットのフック、`PyCondition`、呪文の 3 つの式のすべて）。`eval` に文字列を渡すと毎回コンパイルし直すため。先頭の空白とタブを飛ばすのは `eval` と同じ。
- その志向を持つプレイヤーごとに、志向の番号順に呼ぶ（`CvPlayer::doTraitPythonHook`）。
- `FreeTraits` で社会制度・建物・技術から与えた志向でも呼ばれる。
- 式で使える名前: `pPlayer`（CyPlayer）・`eTrait`、`PyOnCityFounded` / `PyOnCityAcquired` は `pCity`（CyCity）、`PyOnCityAcquired` はさらに `iOldOwner`・`bConquest`・`bTrade`（1 か 0）。
- 呼ぶ時: `PyOnGameStart` はゲーム開始時に 1 回（`CvGame::setInitialItems` で開始時の資金とユニットを配った後。シナリオは開始時の配布がないので呼ばない。開始時に持つ志向（初期の社会制度・技術の `FreeTraits` を含む）だけ）、`PyOnBeginTurn` はそのプレイヤーのターンの初め（`CvPlayer::doTurn` の `onBeginPlayerTurn` の直後）、`PyOnCityFounded` は都市を建設した後（`CvPlayer::found` の `onCityBuilt` の直後）、`PyOnCityAcquired` は都市を獲得した後（征服・取引・文化。`CvPlayer::acquireCity` の `onCityAcquired` の直後。征服した都市はその後で破壊されることがある）。
- `PyOnCorporationFounded`（2026-11-15 に追加）はそのプレイヤーが企業を設立した後（`CvGame::makeCorporationFounded`。本社の都市が初めて企業を持ったとき。ワールドビルダーとゲーム開始前は呼ばない）で、名前は `pPlayer`・`eTrait`・`pCity`（本社）・`eCorporation`。
- `PyOnCityLost`（2026-11-19 に追加）はそのプレイヤーが都市を失った後（征服・取引・文化。`CvPlayer::acquireCity` で新しい持ち主の `PyOnCityAcquired` の直後に、元の持ち主について呼ぶ。征服した都市を破壊するかはその後で決まるので、**破壊された都市でも呼ばれる**（都市が破壊されるのは占領された直後だけ）。元の持ち主が生きているときだけ）で、名前は `pPlayer`・`eTrait`・`pCity`（もう新しい持ち主の都市）・`iNewOwner`・`bConquest`・`bTrade`・`iPopulation`・`iCultureLevel`（失う前の人口と、元の持ち主にとっての文化レベル。征服で人口が 1 減る前の値）。
- 共通関数 `createPartisans(pPlayer, pCity, iNum, iCultureLevel)`（2026-11-19）: 首都で今徴兵できるユニット（`CyCity.getConscriptUnit`。徴兵の値が最大のもの）を iNum 体、都市の隣のタイルにランダムに置く（`isPartisanPlot`: 陸で、通行不能でも都市でもなく、そのプレイヤーと交戦中のユニットがいない。隣に 1 つもなければ 2 タイル先）。
- 文化レベルの段階まで戦闘術を与える（貧弱で戦闘術Ⅰ … 伝説でⅠ～Ⅵ。`PARTISAN_PROMOTIONS`）。
- 本人にメッセージ `TXT_KEY_MISC_PARTISANS_CREATED`。
- 首都・徴兵できるユニット・置けるタイルのどれかがなければ何もしない。
- 例: `bConquest and createPartisans(pPlayer, pCity, 2 + iPopulation, iCultureLevel)`（Python 2.4 は条件式がないので `and` で書く）。
- 共通関数 `createBarbarianUnits(pCity, 'UNITCLASS_WARRIOR', iNum, iRange)`（2026-12-12。物語のイベントの盗賊など）: 都市から iRange タイル以内の陸（都市のタイル、通行不能、都市、ユニットのいるタイルを除く）に、蛮族の文明のそのユニットを 1 体ずつランダムに置く。置いた数を返す。
  - 「蛮族なし」のゲームや、置けるタイルがなければ置かない。
  - イベントの `PythonCallback` からは、`CvRandomEventInterface.py` の短い関数で呼ぶ（`docs/tags/civic.md` の `EventTriggerInfo/bNoIgnore`）。
- 共通関数 `raiseLabyrinth(pPlayer, bAggressor, iOpenPercent, iGateEdges)`（2026-12-13）: 宣戦されたら国土を迷宮にする。仕組みは見出し「`raiseLabyrinth`」。
- `PyOnBuildingBuilt`（2026-11-22 に追加。バビロニアの案）はそのプレイヤーの都市が生産で建物を完成した後（`CvCity::popOrder` で、建物の `PyOnBuilt` の直後、`onBuildingBuilt` の前。建物の `PyOnBuilt` と同じく、無料の建物・イベント・Python で置いた建物では呼ばない）で、名前は `pPlayer`・`eTrait`・`pCity`・`eBuilding`。
- 共通関数 `isBuildingClassIn(eBuilding, ['BUILDINGCLASS_GRANARY', ...])`（その建物の種類が一覧のどれか。固有建物も種類で判定する）。
- 例: `isBuildingClassIn(eBuilding, ['BUILDINGCLASS_GRANARY']) and pCity.changePopulation(1)`。
- `PyOnReligionFounded`（2026-11-22 に追加。ユスティニアヌス1世の案）はそのプレイヤーが宗教を創始した後（`CvPlayer::foundReligion` で聖都を決め、宗教の無料のユニット（BtS の宣教師 1 体）を配った後。技術で創始したとき、宗教を選ぶオプションで選んだとき、開始時代が遅いゲームで聖都のない宗教が割り当てられたとき（`CvGame::doHolyCity`。無料のユニットはない）も呼ぶ。ワールドビルダーとゲーム開始前は呼ばない）で、名前は `pPlayer`・`eTrait`・`pCity`（聖都）・`eReligion`。
- 共通関数 `createMissionaries(pPlayer, eReligion, iNum, pCity)`: その宗教を広める文明のユニット（宣教師）を都市に iNum 体作る（`createExecutives` の宗教版）。
- 例: `createMissionaries(pPlayer, eReligion, 2, pCity)`。
- 共通関数 `foundReligionInFirstCity(pPlayer, 'RELIGION_CHRISTIANITY')`（2026-12-05。バチカンの案）: `PyOnCityFounded` で、最初の都市を建てたときにその宗教を創始する（枠もその宗教のもの。その宗教の技術ではもう創始されない）。すでに創始されていれば何もしない。
- `PyOnGained` / `PyOnLost`（2026-11-19 に追加。Mod Helper の考え方）は、その志向をゲーム中に得た・失ったとき（`CvPlayer::changeFreeTraitCount` で持つかどうかが変わったとき。条件つきの志向、社会制度・建物・技術の `FreeTraits`、期間つきの志向、Python）に、その志向について呼ぶ（`CvPlayer::doTraitGainedPythonHook`）。
- 名前は `pPlayer`・`eTrait`。
- ゲーム開始の時点で持っている志向（開始時に条件で得たものも。`isFinalInitialized` の前）では呼ばない。
- 指導者・文明の志向と同じ志向をほかから得ても、持つかどうかは変わらないので呼ばない。
- **期間つきの志向**（2026-11-19。DynTraits の考え方）: `CvPlayer::setTraitTurns(eTrait, iTurns)` でその志向を iTurns ターン持つ（0 で終わる）。
- 残りターンが 1 以上の間、`getFreeTraitCount` に 1 つ数えるので、ほかからも得ている志向は期間が終わっても残る。
- そのプレイヤーのターンの初め（`doTurn` の `updateConditionalTraits` の直後、`PyOnBeginTurn` の前）に 1 ずつ減る（`doTraitTurns`）。
- 得た・終わったとき本人にメッセージ（`TXT_KEY_MISC_TEMPORARY_TRAIT_GAINED` / `_ENDED`。持つかどうかが変わったときだけ）。
- ゲーム中の指導者の説明（`parsePlayerLeaderTraits`）では志向の名前の後に「（残り N ターン）」（`TXT_KEY_TRAIT_TURNS_LEFT`。exe が使う `parseTraits` は引数を変えられないので `parseTraitsWithTurns` を足した）。
- セーブに保存（`CvPlayer::m_paiTraitTurns`、`uiFlag=12`。古いセーブは期間つきの志向なし）。
- Python は `CyPlayer.getTraitTurns(eTrait)` / `setTraitTurns(eTrait, iTurns)`、共通関数 `gainTraitForTurns(pPlayer, 'TRAIT_X', iTurns)`（すでに期間つきなら長い方。重ねない。ゲーム速度で変えるなら `scaleBySpeed(iTurns, 'GoldenAge')`）。
- 永続的に与えるのは `gainTrait(pPlayer, 'TRAIT_X')`（`CyPlayer.changeFreeTraitCount(eTrait, 1)`。すでに持っていれば何もしない。与えたら `True`。2026-11-26）。
- 共通関数 `makeCityPlotHills(pCity, 'TERRAIN_PLAINS')`（2026-11-19。エチオピアの案）: 都市のタイルをその地形の丘陵にする（`PyOnCityFounded` から。`CyPlot.setPlotType`・`setTerrainType`。残せない地形の特徴は消す）。
- 共通関数 `addStartLakes(pPlayer, iNum)`（2026-12-26。アステカの「人身供犠」）: 開始位置の都市圏（半径 2）に湖が `iNum` タイル以上あるようにする（`PyOnGameStart` から）。
  - 足りない分は、平らな陸のタイル（川・資源・施設・ユニット・開始位置がなく、隣に海がない）を湖にする。開始位置の隣が先。条件に合うタイルがなければ、作れるだけ作る（`canMakeStartLake`）。
  - 開始位置が基準なので、開拓者を遠くへ動かして建てた首都には残らない。ペディアの開始位置の好み（`iStartBiasLake`）とは別に働く。
- 共通関数 `addCityBonuses(pCity, ['BONUS_FISH', 'BONUS_CRAB', 'BONUS_CLAM'], iNum, 'IMPROVEMENT_FISHING_BOATS', iNumImproved)`（2026-12-24。マウイの「神の釣り針」）: 都市の周りに資源を `iNum` 個湧かせる（`PyOnCityFounded` から）。
  - 場所: 都市の隣のタイルからランダムに選び、隣になければ都市圏のほかのタイル。他国の領土、施設のあるタイル、湖、すでに資源のあるタイルは除く（`cityBonusPlots`）。資源が置ける地形だけで、緯度は問わない（`canHaveBonus`）。
  - 種類: 一覧からランダムに選び、全部の種類が 1 回ずつ出るまで同じものは出ない。
  - 最初の `iNumImproved` 個には、その施設も置く（技術は問わない）。省けば資源だけ。
  - 持ち主にメッセージ（`szTextKey`。初めは `TXT_KEY_MISC_CITY_BONUSES`、`''` で出さない）。湧いた数を返す。
- 共通関数 `buildRouteToCapital(pCity, 'ROUTE_ROAD', iMaxDistance)`（2026-11-23。Civ6 のローマの案）: 首都から陸路 iMaxDistance タイル以内でつながる都市なら、首都までその道を敷く（`PyOnCityFounded` から。技術は問わない）。
- 経路は同じ陸地の、通行不能でなく、持ち主がいないか自チームのタイルだけを通る、iMaxDistance タイル以内の経路のうち、労働者の経路のようにコストが最小のもの（Python のダイクストラ法。状態は (x, y, タイル数)。`isImprovementPassable` は見ない）。
- コストは `CvHookUtils.py` の定数 `ROUTE_COST_*`: 同等以上の道があるタイル 1、ないタイルは移動コスト（地形または地形の特徴 + 丘陵）× 10、川を渡ると +30、斜めに（川の角で）渡るとさらに +30（2026-11-23。最初はタイル数が最小の経路にしていたが、川沿いで川を何度もまたぐ道になり見た目が不自然だった）。
- 同等以上の道（`CvRouteInfo` の `iValue`。鉄道は道路で置き換えない）があるタイルと都市のタイルはそのまま。
- 道を敷いたタイル数を返す（経路がなければ -1）。
- 例: `buildRouteToCapital(pCity, 'ROUTE_ROAD', 15)`。
- 共通関数 `createCityConscripts(pPlayer, iMinPopulation)`（2026-11-19）: 首都と人口 iMinPopulation 以上の都市に、その都市で今徴兵できるユニットを 1 体ずつ出し、本人に数のメッセージ（`TXT_KEY_MISC_CITY_CONSCRIPTS_CREATED`）。
- 共通関数 `createConscripts(pPlayer, pCity, iNum)`（2026-11-28。オスマンのデヴシルメ）: その都市で今徴兵できるユニットを都市に iNum 体出す（メッセージなし）。出した数を返す（徴兵できるユニットがなければ 0）。
- 共通関数 `countCityReligions(pCity, eExceptReligion)`（2026-11-28）: 都市にある宗教の数。`eExceptReligion` は数えない（省略か -1 ならすべて数える。`pPlayer.getStateReligion()` を渡すと、国教がないときはすべて数える）。
- 例: `bConquest and createConscripts(pPlayer, pCity, 1 + countCityReligions(pCity, pPlayer.getStateReligion()))`。
- 共通関数 `isSpecialBuildingIn(eBuilding, ['SPECIALBUILDING_MONASTERY'])`（2026-11-28。ユスティニアヌス1世）: その建物の特別な分類が一覧のどれか（すべての宗教の僧院など）。宗教は `gc.getBuildingInfo(eBuilding).getReligionType()`。
- 共通関数 `barbarianTribute(pPlayer, iGoldPerCity)`（2026-12-12。ヴァンダルの案）: `PyOnBeginTurn` で、蛮族と平和な間、蛮族の都市 1 つ（発見していない都市も）につき金 iGoldPerCity を得て、メッセージ（`TXT_KEY_MISC_BARBARIAN_TRIBUTE`）を出す。蛮族の都市の数を返す。
- 共通関数 `extendGoldenAge(pPlayer, eTrait, iTurns)`（2026-11-28。ペリクレス）: 黄金時代のあいだなら iTurns ターン延ばす。1 回の黄金時代で延ばす合計は通常の黄金時代の長さ（`CyPlayer.getGoldenAgeLength`）まで。延ばした合計は志向のカウンターに入れるので、`<PyOnGoldenAgeStart>pPlayer.setTraitCounter(eTrait, 0)</PyOnGoldenAgeStart>` で 0 に戻す。延ばしたら本人にメッセージ（`TXT_KEY_MISC_GOLDEN_AGE_EXTENDED`。延びたターン数。都市の偉人はプレイヤーのターンの終わりの、黄金時代の残りを 1 減らす前に生まれるので、画面の残りターンは減らずに同じ数のままになる）。延ばしたターン数を返す。
- 共通関数 `forceGameOption(pPlayer, eTrait, 'GAMEOPTION_RAGING_BARBARIANS')`（2026-11-29。チンギス・ハーンの破壊的な蛮族）: ゲームオプションを有効にする（`CyGame().setOption`）。オプションはゲーム全体に 1 つなので、志向を持つプレイヤーだけでなく全員に効く（AI の志向でも有効にする）。セーブに入り、志向を失っても戻さない。`PyOnGameStart` から呼ぶ。
- 有効にできるのは `CvHookUtils.py` の `FORCEABLE_GAME_OPTIONS` だけ（使うたびに毎回確かめるオプション。DLL と Python でオプションを確かめているところをすべて見て分けた）。1 都市チャレンジは従来どおり人間のプレイヤーにだけ効く。永久戦争・AI どうしの永久戦争は出会ったときに宣戦する（開始時の `CvGame::initDiplomacy` はもう終わっている）。
- `UNFORCEABLE_GAME_OPTIONS`（アドバンス・スタート、どの文明でも指導者、ランダムな性格、新しい乱数の種、Mod のロック、部族の村なし）は `PyOnGameStart` より前にしか使われないので、有効にしない。どちらの一覧にもないオプションも有効にしない。
- 矛盾する組み合わせは `CONFLICTING_GAME_OPTIONS` に手で書いてある: 蛮族なしと破壊的な蛮族、永久戦争と永久平和、AI どうしの永久戦争と永久平和、永久戦争と恒久同盟、都市の寝返りなしと征服後の寝返り、1 都市チャレンジと都市の破壊なし（1 都市チャレンジは占領した都市を必ず破壊する）。片方が有効なら、もう片方は有効にしない（ゲームの設定が優先、志向どうしは先にフックが呼ばれたほうが優先）。
- **ゲームオプションを足したら**、DLL と Python でそのオプションを確かめているところを読み、2 つの一覧のどちらかに入れ、矛盾する組み合わせを足す（自動では調べられない）。
- 全員の人間のプレイヤーに、イベントログのメッセージと「OK」のポップアップ（`BUTTONPOPUP_TEXT`。`PyOnGameStart` のメッセージは画面が出る前なのでイベントログにしか残らないため）で知らせる（`%s1` 指導者名（プレイヤー名ではない）、`%s2` 志向、`%s3` オプション）: 有効にした `TXT_KEY_HOOK_GAME_OPTION_ON`（緑）、すでに有効 `_ALREADY_ON`、矛盾 `_CONFLICT`（`%s4` 矛盾するオプション）、開始後は効かない `_INEFFECTIVE`、未確認 `_UNCHECKED`（赤）。オプションが有効なら True を返す。
- 1 つのフックで 2 つのことをするには、タプルで書く（`(addBuilding(pCity, 'BUILDINGCLASS_WALLS'), gainTraitForTurns(pPlayer, 'TRAIT_X', 3))`）。
- どれも `CvEventManager` のイベントと同じく全マシンで呼ばれるので、乱数は `getSorenRandNum`。
- `CvTraitInterface.py` の共通関数: 値 `scaleBySpeed(iValue, 'Train')`（ゲーム速度の `iTrainPercent` などで掛ける）・`startEra()`・`isEveryTurns(iTurns)`・`capitalPlot(pPlayer)`、効果 `gainGold`・`createUnits(pPlayer, 'UNITCLASS_X', iNum, pPlot)`（文明のユニット）・`addBuilding(pCity, 'BUILDINGCLASS_X')`（文明の建物）。
- 2026-11-15 に、都市の判定 `isCoastalCity(pCity)`（海に面する）・`isOverseasCity(pCity)`・`isNewWorldCity(pCity)` と、`createExecutives(pPlayer, eCorporation, iNum, pCity)`（その企業を広める文明のユニット）を足した。
- `gainEspionagePoints(pPlayer, iPoints)`（2026-12-25）: 出会っているすべての文明（チーム）への諜報ポイントを `iPoints` ずつ増やす。
- `isDistantCity(pPlayer, pCity, iMinCoastalDistance)`・`grantNextBonus(pPlayer, eTrait, pCity, ['BONUS_SPICES', 'BONUS_INCENSE'], iNum, iMinCoastalDistance)`（2026-12-25）: `PyOnCityFounded` 用。首都と違う陸地（`CyCity.area`）か、同じ陸地なら首都から `iMinCoastalDistance` マス以上離れた沿岸の都市に、一覧の次の資源を `iNum` 個出させる（`CyCity.changeFreeBonus`。技術も施設も要らない）。資源ごとに 1 ゲームに 1 回で、志向のカウンターを使う。
- `countGreatPeopleBorn()`・`addCultureForGreatPeople(pCity, iCulturePerPerson)`（2027-01-01。ヴィクトリアの万国博覧会）: 全プレイヤー（滅んだ文明も）の `getGreatPeopleCreated` の合計と、その 1 人につき都市に足す文化。`UnitGreatWork` の速度で変わり、メッセージは `TXT_KEY_MISC_GREAT_PEOPLE_CULTURE`。大将軍と無償の偉人は、BtS がこの数に入れない。
- `addRandomPromotion(pUnit, ['PROMOTION_COMBAT1', 'PROMOTION_DRILL1'])`（2026-12-25）: 一覧のうち、まだ持っていない昇進を 1 つランダムに得て、持ち主にメッセージを出す。
- `addColonyBuildings(pCity, ['BUILDINGCLASS_LIGHTHOUSE'], ['BUILDINGCLASS_HARBOR'], True)`（2026-12-05。ポルトガルの式を関数にした）: 都市が海外か新大陸なら（`bCoastalOnly` が True なら海に面した都市だけ） 1 つ目の一覧の建物、新大陸ならさらに 2 つ目の一覧の建物を置く（`addBuilding`）。
- 効果の説明は志向の `Help` に書く（志向の説明文に出る。BtS の志向のテキストと同じく `[NEWLINE][SPACE][SPACE][ICON_BULLET]` で始める）。
- キャッシュなし（`CvTraitInfo` はストリーム版の `read` / `write` を持たない）。
- 共通の関数は 2026-11-14 に `CvHookUtils.py` へ移した（`CvTraitInterface.py`・`CvHookInterface.py`・`CvSpellInterface.py` が import する）。
- **2026-11-23 に追加したフック**（どれもゲーム開始前とワールドビルダーでは呼ばない）: `PyOnTechAcquired` はチームが技術を得た後（`CvTeam::setHasTech` で技術の `PyOnDiscovered` と同じ場所。研究・取引・遺跡・諜報・Python と経路を問わない。開始時の技術では呼ばない）で、名前は `pPlayer`・`eTrait`・`eTech`・`bFirst`（そのチームが最初に得た技術なら 1）。
- `PyOnGreatPersonBorn` は偉人が生まれた後（`CvPlayer::createGreatPeople` の `onGreatPersonBorn` の後。戦闘で生まれた偉大な将軍のように都市がないときも呼ぶ）で、名前は `pPlayer`・`eTrait`・`pUnit`（CyUnit）・`pCity`（都市がなければ `pCity.isNone()` が真）。
- `PyOnGoldenAgeStart` / `PyOnGoldenAgeEnd` は黄金時代が始まった・終わったとき（`CvPlayer::changeGoldenAgeTurns` で黄金時代かどうかが変わったとき。延長では呼ばない）で、名前は `pPlayer`・`eTrait`。
- `PyOnWarDeclared` は戦争が始まった後（`CvTeam::declareWar` の `changeWar` の後。`CvTeam::doWarPeaceTraitPythonHooks`）に両方のチームのプレイヤーについて呼び、名前は `pPlayer`・`eTrait`・`iOtherTeam`・`bAggressor`（宣戦した側なら 1。防衛協定や属国で参戦したチームも宣戦した側になる）・`bDefensivePact`（防衛協定による参戦と、それに続く宣戦なら、両方の側で 1。2026-12-31）。
- `PyOnPeaceMade` は講和した後（`CvTeam::makePeace`）に両方のチームのプレイヤーについて呼び、名前は `pPlayer`・`eTrait`・`iOtherTeam`。
- `PyOnEraChanged` は新しい時代に入った後（`CvPlayer::setCurrentEra`。後の時代の技術を得ると時代を飛ばすことがある。開始時の時代では呼ばない）で、名前は `pPlayer`・`eTrait`・`eEra`・`iOldEra`。
- DLL では `CvPlayer::doTraitPythonHook(eHook)`（引数なし）か `doTraitPythonHook(eHook, CvTraitHookArgs().addCity(pCity).addInt(eX))`（引数を順に足す。都市・ユニット・マップ上の位置・整数）で呼ぶ。1 つの志向にだけ呼ぶ共通部分は `callTraitPythonHook`。
- Python では `CvTraitInterface.py` の `onTraitHook` が式を評価する。DLL がフックのタグ・式・`pPlayer`・`eTrait`・引数を渡し、引数の名前は同じファイルの `HOOK_ARGUMENTS` の表で決まる（式の中の名前は 2026-12-03 の前と同じ。ただし `argsList` と、`PyOnImprovementChanged` の `iX`・`iY` は見えなくなった（`pPlot` を使う）。式は `CvHookUtils` の名前と引数を 1 つの名前空間に入れて評価するので、式の中の lambda や内包表記からも引数が見える。`pPlot` などの Cy 型の引数は式が終わると DLL が解放するので、保存しない）。
- Python から式を引くには `CvTraitInfo.getPythonHookByTag('PyOnBeginTurn')`（旧 `getPyOnBeginTurn` などの getter は削除した）。
- **フックを足す手順**（2026-12-03 に表にした）: `CvEnums.h` の `TRAIT_PYHOOK_LIST` に 1 行（末尾）、`CvTraitInterface.py` の `HOOK_ARGUMENTS` に 1 行、`CIV4CivilizationsSchema.xml` の `ElementType` と `TraitInfo` の `element`、呼ぶ場所で `doTraitPythonHook`、この docs に項目。読み込みと名前の表は自動で増える。
- **志向のカウンター**（2026-11-23）: プレイヤーごと・志向ごとの整数（`CvPlayer::m_paiTraitCounter`、セーブに保存、`uiFlag=19`。古いセーブは 0）。
- DLL は使わず、フックの式で数えるためのもの。
- 志向を失っても残る。
- 同じ志向のフックは 1 つのカウンターを共有する。
- Python は `CyPlayer.getTraitCounter(eTrait)` / `setTraitCounter(eTrait, iValue)` / `changeTraitCounter(eTrait, iChange)`、共通関数 `addTraitCounter(pPlayer, eTrait, iChange)`（足して新しい値を返す。`eTrait` は志向の名前の文字列でもよい）・`countEvery(pPlayer, eTrait, iEvery)`（1 足して iEvery 回目に真を返し、0 に戻す）。
- 共通関数 `isUnitClassIn(pUnit, ['UNITCLASS_GREAT_GENERAL'])`・`isTechIn(eTech, ['TECH_WRITING'])` も足した。
- **2026-11-23 に追加したフック（2 回目）**（どれもゲーム開始前とワールドビルダーでは呼ばない）: `PyOnFirstContact` はそのプレイヤーのチームがほかのチームと初めて出会った後（`CvTeam::makeHasMet` の `firstContact` の後。ユニットでも連絡先の取引でも。蛮族は除く）で、名前は `pPlayer`・`eTrait`・`iOtherTeam`。
- `PyOnProjectBuilt` はそのプレイヤーの都市がプロジェクトを完成した後（`CvCity::popOrder` で `changeProjectCount` の後）で、名前は `pPlayer`・`eTrait`・`pCity`・`eProject`。
- `PyOnVassalGained` はほかのチームがそのプレイヤーのチームの属国になった後（`CvTeam::setVassal` の `vassalState` の後）で、名前は `pPlayer`・`eTrait`・`iVassalTeam`・`bCapitulated`（降伏による属国なら 1）。
- `PyOnReligionSpread` はそのプレイヤーの都市に宗教が広まった後（`CvCity::setHasReligion` の `religionSpread` の後。自然な伝播・宣教師・聖都・イベントなど、告知するときだけ。都市の持ち主が変わって引き継ぐ宗教では呼ばない）で、名前は `pPlayer`・`eTrait`・`pCity`・`eReligion`。
- `PyOnCivicChanged` はそのプレイヤーが社会制度を変えた後（`CvPlayer::setCivics` で社会制度の `PyOnAdopt` の後。変わった枠ごとに 1 回）で、名前は `pPlayer`・`eTrait`・`eCivic`・`iOldCivic`（`CivicOptionExtraSlots` の空いた枠は -1）。
- `PyOnCircumnavigated`（2026-11-23 に追加）はそのプレイヤーのチームが世界一周を達成した後（`CvTeam::testCircumnavigated`。1 番目は船の移動力のボーナスを得た後。ゲーム開始時の達成では呼ばない）で、名前は `pPlayer`・`eTrait`・`iOrder`（1 番目なら 1、2 番目なら 2…）。
- このため世界一周の判定を**チームごと**にしたが、ゲームのルールは元のまま: 移動力 +`CIRCUMNAVIGATE_FREE_MOVES` と通知は 1 番目のチームだけで、2 番目以降のチームは志向のフックの効果だけを得る（通知もない）。
- 順位は `CvTeam::m_iCircumnavigatedOrder`（セーブする。`CvTeam` の `uiFlag` 1。Python は `CyTeam.getCircumnavigatedOrder()`）。
- 共通関数 `gainCircumnavigationMoves(pPlayer)`: そのプレイヤーのチームが 1 番目と同じ移動力のボーナスと通知（`TXT_KEY_MISC_YOU_CIRC_GLOBE`）を得る。
- 例: `iOrder &gt; 1 and gainCircumnavigationMoves(pPlayer)`（XML では `&gt;`）。
- プレイヤーごとに呼ばれるので、この志向を持つ 2 人のチームでは 2 回得る。
- `PyOnFarthestVoyage`（2026-12-24 に追加。エンリケ航海王子のため）は自分の船が、首都からの距離の記録を伸ばした後（`CvUnit::move` から `CvPlayer::doFarthestVoyage`。ユニットの `OnMove` のすぐ後）で、名前は `pPlayer`・`eTrait`・`pUnit`（船）・`pPlot`・`iPercent`・`iOldPercent`（前の記録）。
  - 距離は `plotDistance`（首都とタイル）を、地図の最大距離（`CvMap::maxPlotDistance`。左右がつながる地図では半周分）に対する % にしたもの（切り捨て）。大きさの違う地図でも同じ値を使える。標準の地図（84 × 52、左右がつながる）の最大距離は 72 タイル。
  - 1% 以上伸びたときだけ呼ぶ。1 タイルで何 % か進むこともある（極小の地図など）ので、段階は `iOldPercent < 25 <= iPercent` の形で調べる（`Actions` なら `iVoyagePercent`）。
  - 数えるのは海の領域のユニットの 1 歩ごと（作業船も。輸送されているユニット・瞬間移動は数えない）。首都がなければ数えない。
  - 記録（`CvPlayer::m_iFarthestVoyage`、`CvPlayer` のブロックの `uiFlag` 9）は、このフックか `OnFarthestVoyage` の Action がある志向を持つ間だけ伸びる（`CvPlayer::hasTraitEvent`）。ゲーム中に志向を得ると 0 から始まり、遠くにいる船が次に動いたときに、まとめて達成する。プレイヤーに 1 つなので、2 つの志向で使うと、あとから得たほうは前の記録の続きになる。
  - 首都が移っても、記録は残る。
  - Python: `CyPlayer.getFarthestVoyage()`
  - 検証: `TRAIT_TEST_VOYAGE`
- `PyOnTimeZones`（2026-12-24 に追加。フェリペ2世のため）は、自分の都市がある時間帯（`TimeZones`。`trait-cities.md`）の数が過去最多になったとき（`CvPlayer::doTimeZones`）で、名前は `pPlayer`・`eTrait`・`iZones`・`iOldZones`（前の記録）。
  - 調べるのは都市を建てたとき（`PyOnCityFounded` のすぐ後）と、毎ターン（`CvPlayer::doTurn`）。征服・取引で得た都市は、そのターンの終わりにまだ持っていれば数える（占領してすぐ破壊した都市は数えない）。
  - 都市を建てられる陸のない時間帯は、残りのすべてに自分の都市があるときに、まとめて数に入れる。どの地図でも全部の時間帯に届く。陸の判定は、不毛な地形（海岸や淡水のそばだけの地形はその条件も）・山・都市を建てられない地形の特徴で見て、持ち主とほかの都市との距離は見ない。
  - 記録（`CvPlayer::m_iTimeZoneRecord`、`CvPlayer` のブロックの `uiFlag` 11）は、このフックか `OnTimeZones` の Action がある志向を持つ間だけ伸びる。都市を失っても減らないので、取り戻しても二度は起きない。首都の % は今の数で決まる（こちらは減る）。
  - Python: `CyPlayer.getTimeZoneRecord()`
  - 検証: `TRAIT_TEST_TIME_ZONES`
- 地図の条件は `CvGame::isCircumnavigationMap()` に分け、`circumnavigationAvailable()`（AI が狙うかの判定）は「まだ誰も達成していない」のまま。
- 変更前のセーブで達成済みのゲームでは、誰が 1 番目か分からないので 2 番目以降は起きない。
- 共通関数 `startGoldenAge(pPlayer)`: 通常の長さの黄金期を始める（進行中なら延びる。偉人は消費しない。長さの % は `PyOnPlayerEliminated` の項）。
- 例: `iOrder == 1 and startGoldenAge(pPlayer)`。
- 共通関数 `isCivicIn(eCivic, ['CIVIC_REPRESENTATION'])` も足した。
- 共通関数 `showMessage(pPlayer, 'TXT_KEY_X', (引数, ...))`（そのプレイヤーのイベントログにテキストを出す。引数はテキストの %s1, %s2...）・`infoDescription('Tech', eTech)`（Info の名前。-1 なら '-'）・`cityName(pCity)`（都市がなければ '-'）も足した

## XML の Python の式の誤りの表示（`CvHookErrors.py`）

- 2026-12-20（V3。SDK を触らない人が間違いに気づけるようにする）。対象は上のすべての式。
- 式の評価はすべて `evalHook(項目の Type, タグ, 式, globals(), 引数の名前の辞書)` を通す（`CvTraitInterface.py`・`CvHookInterface.py`（`evalInfoHook`）・`CvSpellInterface.py`）。評価のしかたは志向のフックに合わせた: モジュールの名前と引数を 1 つの辞書に入れるので、どの式の lambda からも引数が見える。
- 誤りが出ると、場所と内容を出してから、同じ例外をもう一度投げる（ゲームの動きは前と同じ）:
  - 画面とイベントログ（赤、`TXT_KEY_MISC_XML_HOOK_ERROR`）:「XML の式の誤り: TRAIT_X の PyOnCityFounded: NameError: name 'gainGolds' is not defined」。同じ場所の同じ誤りは 1 ゲームに 1 回、全部で 10 個まで（`MAX_HOOK_ERRORS_SHOWN`）。そのコンピューターのプレイヤーにだけ出し、ゲーム状態は変えない。
  - `Logs\PythonErr.log`: 式の全文も書く。トレースバックの `File` も、`<string>` ではなく `TRAIT_X, PyOnCityFounded` になる。
- ゲームの開始時とロード時に、`checkHookExpressions`（`CvEventManager.onGameStart`・`onLoadGame`）がすべての式を実行せずに調べる: 文法の誤りと、どこにも無い名前（Python 2.4 のバイトコードから読む名前を集める）。フックが呼ばれるのを待たずに分かる。画面にまだ出せないときは、次のプレイヤーのターンの初めに出す（`showHookErrors`）。
- `PyCondition` の場所は、条件を持つ志向ではなく、**与える志向**（DLL が渡すのがそれだけのため）。式は `CvTraitInfo.getConditionalFreeTraitPyCondition(i)` で引く。
- ゲームの前の検査は `tools\check_hooks.py`（`check_refs.ps1` が実行する。`docs/build-env.md`）。
- 志向以外のフックを足すときは、`CvHookErrors.py` の `INFO_HOOKS` に 1 行足す（モジュール・Info・タグ・引数の名前）。志向のフックは `HOOK_ARGUMENTS`、ユニットと昇進は `UNIT_HOOK_ARGUMENTS`、建造物・技術・社会制度・宗教・企業・プロジェクト・施設は `INFO_HOOK_ARGUMENTS`（`CvHookInterface.py`）から読むので何も要らない。
- 検証: `TRAIT_TEST_PYTHON_API` の `PyOnLost`（わざと 0 で割る）。

## `TraitInfo/ConditionalFreeTraits`

- ファイル: `CIV4TraitInfos.xml`
- `<ConditionalFreeTrait>` を何個でも書ける。
- 各項目は `TraitType`（与える志向）と条件（どれも省略可。書いたものすべてを満たすとき）:
  - `bAtWar`（蛮族・小文明以外のどこかと交戦中。チーム単位）
  - `bAtPeace`（交戦していない）
  - `bDefensiveWar`（自分のチームに宣戦してきた、蛮族・小文明以外のチームと交戦中。宣戦した側の記録 `CvTeam::isAtDefensiveWar` は `docs/tags/trait-diplomacy.md` の `iDenounceAttitudeChange`。2026-11-28、チャーチル用）
  - `bOutmatched`（交戦中の文明（蛮族・小文明は除く）の軍事力の合計が、属国を含む自分のチームの軍事力より上。軍事力はゲーム情報の画面の値で、敵の側は属国も 1 チームずつ足す。`CvTeam::isOutmatchedInWar`。2026-12-24、チャーチル用）
  - `bInvaded`（交戦中の文明（蛮族・小文明は除く）の、戦える陸のユニットが、自分のチームの領土の陸のタイルにいる。船に乗っているユニットと、労働者・斥候でも戦闘力のないものは数えない。`CvTeam::isInvaded`。2026-12-24、チャーチル用）
  - `bOutmatched`・`bInvaded` は、軍事力やユニットの位置が変わるたびには判定しない（`PrereqBonus` と同じく、ターンの初めと、ほかの条件を判定し直すとき）。反映は最大 1 ターン遅れる。Python は `CyTeam.isOutmatchedInWar()`・`isInvaded()`
  - `StateReligion`（その宗教が国教）
  - `bNoStateReligion`（国教なし）
  - `EraMin` / `EraMax`（そのプレイヤーの今の時代が範囲内）
  - `PrereqCivic`（その社会制度を採用中）
  - `bFavoriteCivic`（指導者の `FavoriteCivic` を採用中。`ReplacedCivic` で置き換えた制度も採用中として扱う。AI の性格ではなくプレイヤーの指導者で引くので、性格ランダムのオプションでも変わらない。制度をやめると外れる。説明文には、読んでいるプレイヤーがその志向を持っていれば、その指導者の制度名も出す。社会制度の画面では、その制度の名前を黄色にし、説明欄に `TXT_KEY_CIVIC_FAVORITE_GIVES_TRAIT` を出す（`CvPlayer::getFavoriteCivicTraits`・`isFavoriteCivicWithTraits`。同じ項目のほかの条件は見ない））
  - `iMinUnitsKilled`（ゲーム全体で倒した敵ユニットの累計が○体以上。蛮族・動物も数える。倒した側のプレイヤーに数え、輸送中のユニットも 1 体ずつ数える。捕獲は数えない。`CvUnit::kill`）
  - `iMinCitiesConquered`（占領した都市の累計が○個以上。`acquireCity` の `bConquest` で数えるので、奪い返しも破壊した都市も数え、文化による転向と取引は数えない。解放で元の持ち主に戻った場合は受け取った側に数える）。
- 累計は減らないので、この 2 つの条件だけの志向は一度得ると失わない（成長する志向）。
- 累計は `CvPlayer::m_iNumUnitsKilled` / `m_iNumCitiesConquered`（セーブに保存、`CvPlayer` の `uiFlag=7`。古いセーブは 0 から数える）。
- 条件を満たした瞬間に志向を与え、本人にだけメッセージ `TXT_KEY_MISC_TRAIT_GAINED_BY_RECORD` を出す。
- この志向を持つ間、条件を満たす項目の志向を与える（ex 氏の CivGoldEmpires の双頭志向・転生志向・五賢帝を XML で書くためのもの）。
- 与えた数は `CvPlayer::m_paiConditionalTraitCount` に持ち（セーブに保存、`CvPlayer` の `uiFlag=4`）、`changeFreeTraitCount` で差分だけ足し引きする（`CvPlayer::updateConditionalTraits`）。
- 計算し直すのは、交戦状態の変化（`CvTeam::setAtWar`。宣戦・和平）、戦績の増加（`changeNumUnitsKilled`・`changeNumCitiesConquered`）、国教の変更（`setLastStateReligion`）、時代の変化（`setCurrentEra`）、社会制度の変更（`setCivics`。国教の有無もここで変わる）、`ConditionalFreeTraits` を持つ志向を得た・失ったとき、ゲーム開始時（`PyOnGameStart` の前）、ターンの初め（`PyOnBeginTurn` の前。無政府期間などほかの経路の変化もここで反映）。
- 与えた志向がさらに `ConditionalFreeTraits` を持っていてもよい（変化がなくなるまで繰り返す）。
- ただし輪（A が B を、B が A を与える。ほかの志向を経由する場合と、自分自身を与える場合も）にすると、一度得た志向が互いを与え合い、条件が外れても残る（`tools\check_refs.ps1` が警告する）。
- 既存のセーブでは、次のターンの初めに与える。
- 説明文は `TXT_KEY_TRAIT_CONDITIONAL_FREE_TRAIT`（「攻撃志向を得る（戦時）」「組織志向を得る（平時、検証用社会制度を採用）」。志向・宗教・社会制度はリンク）で、条件は `TXT_KEY_CONDITION_*`。
- 戦績の条件は、読んでいるプレイヤーがその志向を持っていれば現在の数も出す。
- `PrereqCivic` の項目は社会制度の説明にも出す（`TXT_KEY_CIVIC_CONDITIONAL_FREE_TRAIT` / `_IF`。「検証用志向があれば検証用志向（蛮族）を得る（平時）」。置き換えた制度の説明にも出す。ゲーム中は操作中のプレイヤーの志向の分だけ、ペディアでは全部）。
- 条件の文は `getConditionalFreeTraitConditions` で作る。
- 読み込みは、この志向より後の志向と社会制度を参照するので種類を文字列のまま持ち、`CvTraitInfo::readPass3()` で番号に変える（このため `readPass3()` を呼ぶ位置を社会制度の読み込みの後に移した）。
- Python は `CyPlayer.getConditionalTraitCount(eTrait)` / `updateConditionalTraits()` / `getNumUnitsKilled()` / `getNumCitiesConquered()`、`CvTraitInfo.getNumConditionalFreeTraits()` / `getConditionalFreeTraitType(i)`。
- `PrereqTech`（チームがその技術を持っている。技術を得たとき `CvTeam::setHasTech` で更新。RFC のドイツ「産業主義の後」のような、技術で目覚める志向）。
- `bGoldenAge` / `bNoGoldenAge`（黄金時代中 / 黄金時代でない。`changeGoldenAgeTurns` で始まり・終わりに更新）、`bAnarchy` / `bNoAnarchy`（無政府状態中 / 無政府状態でない。`changeAnarchyTurns`）、`iMinCities` / `iMaxCities`（都市数が○以上 / ○以下。0 は制限なし。都市の建設（`found`。`PyOnCityFounded`・`CityFoundedUnits` の前）、取得（`acquireCity`。新旧の持ち主。`PyOnCityAcquired` の前）、破壊（`raze`）で更新）、`PrereqBonus`（その資源を使える。首都の交易網の資源で、交易画面と同じ `getNumAvailableBonuses`。ターンの初めにだけ更新するので、反映は最大 1 ターン遅れる）、`PrereqBuildingClass`（その建物クラスの建物をどこかの都市に持つ。陳腐化していても数える `getBuildingClassCount`。生産で完成したとき（`CvCity::popOrder`）と都市の取得・破壊で更新し、無料の建物・イベント・Python で置いた建物はターンの初めに反映）、`bVassal` / `bHasVassal`（チームが属国である / 属国を持つ。`CvTeam::setVassal` で両方のチームのプレイヤーを更新。人間のプレイヤーが属国になるには志向の `bHumanCanBeVassal` が要る）、`iMinScoreRank`（スコアの順位が○位以下。1 が首位。順位は `CvGame::updateScore` のものなので、ターンの初めにだけ更新）。
- `PrereqAndTraits`（2026-12-31。`TraitType` の一覧）: 並べた志向をすべて持っている。志向を得た・失ったときに判定し直す（そのため、志向の増減のたびに `updateConditionalTraits` を呼ぶ）。説明文は `TXT_KEY_CONDITION_ALL_TRAITS`。
- 説明文の条件は `TXT_KEY_CONDITION_GOLDEN_AGE` など（都市数は `_CITIES_RANGE` / `_MIN_CITIES` / `_MAX_CITIES`）。
- 都市数とスコアの順位は、読んでいるプレイヤーがその志向を持っていれば現在の値も出す。
- 建物は建物クラスの既定の建物の名前（リンク）。
- 資源と建物クラスは `readPass3()` で番号に変える（1 項目につき 7 個の種類を文字列で持つ）。
- 志向そのものが条件を変える組み合わせ（例: 都市数で得た志向が都市数を変える）は付け外しを繰り返しうるが、判定するのは上の時点とターンの初めだけなので、止まらなくなることはない。
- `PyCondition`（Python の式。ほかの条件をすべて満たすときに最後に評価し、真なら満たす。`CvHookInterface.py` の `isConditionTrue` が `pPlayer`・`eTrait`（与える志向）で `eval` する。ゲームを変えてはいけない。判定し直すのは上の時点とターンの初めなので、資金や人口の条件は次のターンに反映）と`PyConditionText`（説明文に出す条件のテキストキー。省略すると `TXT_KEY_CONDITION_PYTHON`「特別な条件」）

## `chooseGreatPeopleByCalendar(pPlayer, eTrait, szTech, iCycleYears, iCycleEndYear, szTechTrait)`（`PyOnBeginTurn` に書く共通関数）

- ファイル: `CvHookUtils.py`
- Civ5 のマヤの長期暦（2026-11-23）。
- チームが `szTech` を持っていれば（`None` なら最初から）、暦の周期が終わるたびに偉人を 1 人選び、首都に出す。
- 周期は `iCycleYears` 年で、`iCycleEndYear` 年に 1 つ終わり、その前後も `iCycleYears` 年ごとに終わる（`calendarCyclesEnded`。フックはゲームのターンが進む前に呼ばれるので、次のターンの年 `getTurnYear(iTurn + 1)` と今のターンの年をはさむ区切りを数える。暦はゲーム速度ごとに年の進み方が違うので、速度の補正は要らない）。
- 選べるのは、既定のユニットが偉人として都市に定住できる（`GreatPeoples` を持つ）ユニットクラス（`greatPeopleUnitClasses`。BtS では預言者・芸術家・科学者・商人・技術者・大将軍・大スパイの 7 種）のうち、その文明にユニットがあるもの。
- 文明の固有ユニットで出す。
- 一度選んだものは、全員を選ぶまで選べず、全員を選ぶとまた全員を選べる（`greatPersonChoices`）。
- 人間は選択の画面（`BUTTONPOPUP_PYTHON`。Esc では閉じられない。ボタンはユニットの名前とアイコン。ボタンの関数 `chooseGreatPersonCallback` は、exe が `EntryPoints` のモジュールからしか呼べない（`Can't find module CvHookUtils` になった）ので、`setPythonModule("CvTraitInterface")` で呼ぶ。`CvTraitInterface` は `CvHookUtils` を `import *` している）で選び、選んだ結果は `CyMessageControl().sendModNetMessage`（`MOD_NET_MESSAGE_CHOOSE_GREAT_PERSON` = -20261123。DLL の bChooseGoody の -20261110 と重ならない）から `CvEventManager.onModNetMessage` → `receiveModNetMessage` で全員のコンピューターに届き、そこでユニットを出す（マルチプレイでずれない）。
- AI は `getSorenRandNum` で選ぶ。
- 状態は志向のカウンターに持つ（下位 24 ビットが選んだ偉人、上位が未選択の数。`greatPersonChoiceState`）。
- 首都がないときや、選ぶ前にロードして画面が消えたとき（選択の画面はセーブされない）は未選択のまま残り、次のターンの初めにもう一度画面を出す。
- 未選択が 2 つ以上なら、1 つ選ぶたびに次の画面を出す。
- 出したときに本人にメッセージ `TXT_KEY_MISC_CALENDAR_GREAT_PERSON`（首都の位置。偉人の誕生の音）。
- 画面の文 `TXT_KEY_POPUP_CHOOSE_GREAT_PERSON`。
- 説明文は自動で出ないので、志向の `Help` に書く。
- 省略できる `szTechTrait`（2026-11-26）: チームが `szTech` を持っていれば、その志向を永続的に与える（`gainTrait`）。`bLongCountCalendar` の子の志向を書けば、偉人と同じ技術で暦が切り替わる（技術名を 1 か所に書くため。`ConditionalFreeTraits` の `PrereqTech` を使わない）。
- 与えるのはフックが呼ばれるターンの初めなので、技術を得た次のターンの初めになる。
- 周期が終わったターンは周期の数を返す（式で `and` につなげられる）

- `PyOnOtherReligionFounded`（2026-11-28）は `docs/tags/trait-religion.md`。

## `TraitInfo/PyOnOtherCityFounded`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-24（トルデシリャス条約の案）。
- **ほかのプレイヤーが**都市を建設した後（`CvPlayer::found` で、建てたプレイヤーの `PyOnCityFounded` の直後）に、生きているほかの全プレイヤー（蛮族も含む）について呼ぶ。
- 名前は `pPlayer`（志向の持ち主）・`eTrait`・`pCity`（建てたプレイヤーの都市。建てた人は `pCity.getOwner()`）。
- DLL は `CvPlayer::doTraitPythonHook(TRAIT_PYHOOK_OTHER_CITY_FOUNDED, pCity)`

## 世界を止める（`stopTheWorld`）

- ファイル: `CvHookUtils.py`
- 2026-12-25（2026-12-28 にゲームで確認）。メイヴのマハの呪い。
- `stopTheWorld(pPlayer, iTurns = 1, szMessageKey, szStoppedMessageKey, iWarMultiplier = 1)`: ほかの全文明が、次の自分の番から `iTurns` ターン止まる。プロジェクトの `OnBuilt` のほか、`pPlayer` の番に起きる出来事ならどれにでも書ける。
  - `pPlayer` と**交戦中の文明は `iTurns * iWarMultiplier` ターン**（2026-12-28。蛮族は `iTurns` のまま）。
  - ゲーム速度で変えるには、`iTurns` に `scaleBySpeed(2, 'Anarchy')` のように書く（`iAnarchyPercent`: 迅速 67・普通 100・優雅 150・マラソン 200。2 ターンなら 1・2・3・4）。
  - 止まる文明は無政府状態になり（宗教志向でも起きる。すでに無政府状態なら、その長さに足す）、全ユニットが移動も攻撃もできない（`setImmobileTimer`）。防御と回復はできる。
  - **蛮族**のユニットも止まる。**同じチームと属国は止まらない**。`pPlayer` が属国のとき、主人は止まる。
  - 止まるターンは足し算になる。同じターンに 2 回呼ぶと 2 ターン、続くターンに 1 回ずつ呼んでも続けて止まる。
  - `m_iImmobileTimer` は持ち主の番の初めに 1 減る。1 は終わった番の残り、2 で次の番が止まるので、`max(今の値, 1) + iTurns` を入れる。同時ターンのマルチプレイでは、番号が `pPlayer` より小さいプレイヤーはもうそのターンを始めているので、`今の値 + iTurns` を入れる。
  - 止まっている間に生まれた蛮族のユニットは動ける。`SPECIALIST_LAOZI` のいる都市（`bNoAnarchyDisorder`）は、無政府状態でも働く。
  - メッセージ: 本人・同じチーム・属国に `TXT_KEY_MISC_WORLD_STOPPED`（`%d1` はターン数、`%d2` は交戦中の文明のターン数）、止まった文明に `TXT_KEY_MISC_WORLD_STOPPED_US`（`%d1` はその文明のターン数）。`''` なら出さない。会ったことのない文明にも出るので、だれが止めたかは書かない。
- 説明文は `Actions` の `PythonText` に `TXT_KEY_ACTION_STOP_THE_WORLD` を書くと出る。
- **AI に戦争中だけ作らせる**には、プロジェクトの `Actions` に、`If` が `bAtWar` で `iAIValue` を持つ Action（`bHidden`、`Do` は `Message` だけ）を足す。平時の価値が 0 になり、AI は選ばない（`AI_projectValue`）。戦争中に作り始めて、完成する前に和平すると、平時に完成することはある。例は `PROJECT_TEST_STOP_WORLD`。

## 宗教を世界から消す（`offerReligionErasure`・`eraseHolyCityReligions`・`eraseReligion`）

- ファイル: `CvHookReligion.py`
- 2026-12-25（2026-12-28 にゲームで確認）。織田信長の比叡山焼き討ち。
- `offerReligionErasure(pPlayer, pCity, iGoldPerBuilding, iAnarchyTurns, iAttitude)`: `PyOnCityAcquired` 用。都市が宗教の聖都なら、その宗教を消すかを選ぶ。人間はポップアップ（宗教ごとに 1 つ。`TXT_KEY_POPUP_ERASE_RELIGION`、ModNetMessage `-20261226`。2026-12-28 まで `-20261225` で、DLL の `Conquest/Knowledge` の番号と重なり、人間の答えが DLL に取られていた）、AI は必ず消す。例: `bConquest and offerReligionErasure(pPlayer, pCity, 10, 1, -3)`
  - 答えが届いたとき、聖都がほかのプレイヤーのものなら何もしない。続けて出る「都市を破壊するか」で破壊して聖都がなくなっていても、消せる。
  - 答える前にロードすると、もう一度は出ない（プロジェクトのほうで消せる）。
- `eraseHolyCityReligions(pPlayer, pCity, ...)`: 都市が聖都になっている宗教を、聞かずにすべて消す（`bPrereqHolyCity` のプロジェクトの `PyOnBuilt` 用）。消した数を返す。
- `eraseReligion(pPlayer, eReligion, ...)`: 宗教を消す。どの都市にもなければ何もしない。
  - 全都市（蛮族も）から宗教がなくなり、聖都もなくなる。創始された記録は残るので、二度と創始されない。
  - `ReligionType` がその宗教の建物（寺院・僧院・大聖堂・聖堂）と、その宗教の決議の建物（`VoteSourceType`。使徒宮殿とバチカン）を壊す。ほかの世界遺産は残る。決議の宗教は「なし」に戻す。
  - その宗教を広めるユニット（宣教師）が消える。
  - 国教にしていた文明は国教を失い、`iAnarchyTurns` ターンの無政府状態（宗教志向でも起きる）と、`pPlayer` への態度 `iAttitude`（`AI_changeAttitudeExtra`。消えない。同じチームは除く）。社会制度が国教を認めていない間の、前の国教も消える。
  - 壊した建物 1 つにつき `iGoldPerBuilding` の金（ゲーム速度の `Train` で掛ける）。世界中の分を数える。
  - 全員に `TXT_KEY_MISC_RELIGION_ERASED`、国教だった文明に `TXT_KEY_MISC_STATE_RELIGION_ERASED`、本人に没収した金 `TXT_KEY_MISC_RELIGION_ERASED_GOLD`。
- 志向とプロジェクトの説明文には自動で出ないので、`Help` と `Strategy` に書く。

## 優先地域（`chooseTreatyZone`・`treatyZoneTurn`・`offerTreatyTerms`）

- ファイル: `CvHookUtils.py`
- 2026-11-24（トルデシリャス条約の案）。
- **地域**: `chooseTreatyZone(pPlayer, eTrait)`（`PyOnProjectBuilt` などに 1 回）で、その時点の首都の x を線として固定し、地図の西半分か東半分を優先地域に選ぶ。
- 人間はポップアップ（`TXT_KEY_POPUP_CHOOSE_TREATY_ZONE`。ModNetMessage `-20261124` で全員に送る）、AI は陸のタイルが多い側（同数なら西）。
- 選ぶと全員にメッセージ（`TXT_KEY_MISC_TREATY_ZONE_CHOSEN`）。
- 首都が移っても線は動かない。
- 東西につながった地図では、線の列と地球の反対側の列は両方に入り、残りを半分ずつ（`isInTreatyZone`）。
- つながっていない地図では線の位置で分ける（均等にならない）。
- 状態は志向のカウンター（側 + 4 × 線の x。0 = 未設定、3 = 選択待ち）。
- 選択待ちのままロードしたら、`treatyZoneTurn` が次のターンにもう一度出す。
- **収入**: `treatyZoneTurn(pPlayer, eTrait, iGoldPerCity, szSource)`（`PyOnBeginTurn`）で、優先地域にあるほかのプレイヤー（蛮族を除く）の都市 1 つにつき金 iGoldPerCity。
- 金を得たターンは本人に「<szSource の名前>より[金]N を取得。」（`TXT_KEY_MISC_TREATY_ZONE_INCOME`。szSource は `'PROJECT_TORDESILLAS'` のような種類の名前で、接頭辞でプロジェクト・建物・志向・社会制度・技術を見分ける。省略すると志向の名前）。
- いつ誰が建てた都市でも、占領・譲渡で持ち主が変わった都市でも、そのときの状態で数える。
- 都市の数を返す。
- 共通関数 `treatyTermsGold(pCity, iGoldPerPopulation)`（2026-12-05。トルデシリャスの式を関数にした）: 条件の金の額。iGoldPerPopulation × 人口 ×（建てた側の時代 + 1）× ゲーム速度（`Train`）。例: `offerTreatyTerms(pPlayer, eTrait, pCity, treatyTermsGold(pCity, 25), 'BUILDINGCLASS_X')`
- **条件**: `offerTreatyTerms(pPlayer, eTrait, pCity, iGold, 'BUILDINGCLASS_X')`（`PyOnOtherCityFounded`）で、ほかのプレイヤー（蛮族・同じチームを除く）が優先地域に都市を建てたら、建てた側が 1 つ選ぶ: iGold ゴールドを払う（それだけの資金があるときだけ）、建てた側のチームが持ち志向の持ち主のチームが持たない技術をランダムに 1 つ渡す（今研究できるものがあればその中から）、その都市にその種類の建物（既定の建物）が建つ。
- 人間はポップアップ（`TXT_KEY_POPUP_TREATY_TERMS`。ModNetMessage `-20261127`）、AI はランダム。
- 結果は両方にメッセージ（`TXT_KEY_MISC_TREATY_TERMS_*`）。
- ポップアップに答える前にロードすると、条件はなくなる（もう一度は出ない）。
- **色分け**: 開拓者など都市を建てられるユニットを選んでいる間、優先地域の見えている陸のタイルを地域の持ち主のメインの色で塗る（`updateTreatyZonePlots`。`CvGameUtils.updateColoredPlots` から。DLL が消す `PLOT_LANDSCAPE_LAYER_BASE` に描くので選択を外すと消える）。
- 対象は `PyOnBeginTurn` に `treatyZoneTurn` を書いた志向

## `TraitInfo/bLongCountCalendar`

- ファイル: `CIV4TraitInfos.xml`
- Civ5 のマヤ（2026-11-23）。
- そのプレイヤーの画面の右上の日付を、年の代わりにマヤの長期暦（`長期暦 13.0.0.0.0`。バクトゥン.カトゥン.トゥン.ウィナル.キン）で出す（`CvGameTextMgr::setInterfaceTime` → `setLongCountStr`。exe と `CvMainInterface.py` の `getInterfaceTimeStr` が使う）。
- 西暦 2012 年 12 月 21 日を 13.0.0.0.0 とし（GMT 相関）、ターンの月（`getTurnMonthForGame`。1 か月 = 365.2425 / 12 日）から日数を数える。
- 紀元前 3114 年 8 月 11 日の基準日より前は、その前の周期（同じく 13.0.0.0.0 で終わる）で数える。
- ゲームの暦は細かくても月までなので、下の 2 桁はおおよその値。
- 暦がターン数（`CALENDAR_TURNS`）のときは変えない。
- 日付にマウスを重ねると、ゲームの暦の日付（「紀元前3760年」など。`setTimeStr`）が出る（`CvMainInterface.py` の `TimeText` の 2 か所を `WIDGET_GENERAL` の `iData1` = -20261124（`CvDefines.h` の `WIDGET_DATA_INTERFACE_TIME`）にし、`CvDLLWidgetData::parseHelp` の `WIDGET_GENERAL` で出す。BtS ではこの部品に説明がなかった。長期暦でないプレイヤーには何も出さない）。
- イベントログ・リプレイ・セーブ名・勝利の画面などの日付は西暦のまま。
- 説明文 `TXT_KEY_TRAIT_LONG_COUNT_CALENDAR`、日付 `TXT_KEY_TIME_LONG_COUNT`。
- Python: `CyPlayer.isLongCountCalendar()`、`CvTraitInfo.isLongCountCalendar()`。
- 偉人の選択（`chooseGreatPeopleByCalendar`）とは別のタグなので、片方だけでも使える
- 偉人の解禁と同じ技術で暦を切り替えるには、このタグを子の志向に持たせ、`chooseGreatPeopleByCalendar` の `szTechTrait` でその志向を与える

## `TraitInfo/PyOnPlayerEliminated`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-26（大キュロスの案）。
- そのプレイヤーが最後の都市を占領した相手が滅亡した後（`CvPlayer::setAlive(false)`。`TraitGain/bOnElimination` と同じく `m_eLastConqueror` で判定し、その処理の後）に呼ぶ。
- 名前は `pPlayer`（志向の持ち主）・`eTrait`・`iEliminatedPlayer`。
- 占領した相手の最後の都市がほかの理由（文化による寝返り・取引など）で失われたときも、最後に都市を占領したプレイヤーに呼ぶ。
- 「完全な征服」のオプションでは、ユニットもすべて失って滅亡したときに呼ぶ。
- 最後の都市の占領では、先に `PyOnCityAcquired` が呼ばれる（両方に書けば両方の効果が起きる）。
- DLL は `doTraitPythonHookInts(TRAIT_PYHOOK_PLAYER_ELIMINATED, 1, eEliminated)`。
- 共通関数 `startGoldenAge(pPlayer, iPercent = 100)`（2026-11-26 に `iPercent` を追加）: 通常の長さ（`getGoldenAgeLength`。ゲーム速度などの補正込み）の iPercent % の黄金期を始める。最低 1 ターン。
- 進行中なら延びる（`PyOnGoldenAgeStart` は呼ばれない）。
- 偉人を消費した回数に数えないので、次に必要な偉人の数は増えない

## `TraitInfo/PyOnImprovementChanged`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-26（毛沢東の大躍進の案）。
- そのプレイヤーのタイルの施設が変わった後に呼ぶ（`CvPlot::setImprovementType`。作業員の建設、小屋の成長、略奪、イベントなど）。
- 持ち主のいないタイルと、ゲームの初期化が終わる前（`isFinalInitialized`）は呼ばない。
- 古い施設の文化で国境が変わる処理より前に呼ぶので、持ち主は変わる前のプレイヤー。
- 名前は `pPlayer`・`eTrait`・`pPlot`（`CyPlot`）・`eOld`・`eNew`（施設の番号。なしは -1）。
- DLL はタイルを座標で渡し、`CvTraitInterface.py` の `onImprovementChanged` が `CyMap().plot` で `pPlot` にする（`CvPlayer::doImprovementChangedPythonHook`）。
- 共通関数:
  - `improvementReplacedValue(eOld, eNew, szNew, dValues)`: 新しい施設が `szNew` なら、辞書 `dValues`（施設の種類 → 数）の古い施設の値。ほかは 0
  - `gainProduction(pCity, iProduction)`: 都市がいま作っているもの（ユニット・建物・プロジェクト）に生産を足す。生産の種類や作るものがないとき、`pCity.isNone()` のときは何もしない
  - `gainImprovementProduction(pCity, iProduction)`: 伐採の生産と同じく都市に貯め、次の生産に生産の補正込みで足す（生産の種類の間は残る）。都市画面の生産の内訳に「施設の転換により：30」の行を出す（`CvCity::m_iImprovementProduction`、`TXT_KEY_MISC_HELP_PROD_IMPROVEMENTS`。`CvCity` の `uiFlag` を 7 にした。Python は `CyCity.getImprovementProduction()`・`changeImprovementProduction(iChange)`）
  - `greatMerchantTradeGold(iTradeProfit)`: 大商人（`UNITCLASS_MERCHANT` の標準ユニット）の交易任務の金。`(iBaseTrade + iTradeMultiplier × iTradeProfit) × iUnitTradePercent / 100`（`CvUnit::getTradeGold` と同じ）。`iTradeProfit` は行き先の交易の利益の代わりの値（5 で外国の人口 12 程度の都市）
- 例（農地を工房に替えると、そのタイルの都市に生産 30 × 速度）:
  - `gainImprovementProduction(pPlot.getWorkingCity(), improvementReplacedValue(eOld, eNew, 'IMPROVEMENT_WORKSHOP', {'IMPROVEMENT_FARM': scaleBySpeed(30, 'Train')}))`
- `rewardImprovementReplaced(pPlayer, pPlot, eOld, eNew, 'IMPROVEMENT_WORKSHOP', {'IMPROVEMENT_TOWN': 100}, {'IMPROVEMENT_FARM': 30}, szGoldMessage, szProductionMessage)`（2026-12-05。人民公社の式を関数にした）: 古い施設ごとに、金（大商人の交易任務の金の 1/4 の %）と、タイルを使う都市への施設の転換の生産（× ゲーム速度 `Train`）を与える。テキストキーを渡せばメッセージも出す（金は施設名と金、生産は都市名と生産）。(金, 生産) を返す。
- `bClaimsPlot` の施設は無所属のタイルに建てるので、領土になった直後にこの出来事を呼ぶ（2026-12-31。それまでは呼ばれなかった）。
- `attractImmigrants(pPlayer, pPlot, iPopulation, iUnhappyPopulation, lszBonuses, iMinPopulation, bOncePerBonus, szTextKey, szLeftTextKey)`（2026-12-31。オーストラリアの「ゴールドラッシュ」）: `pPlot` の資源を目当てに、出会った文明から人口が移る。最大の都市から `iPopulation`、不満のある都市から `iUnhappyPopulation`（`iMinPopulation` は残る）。移った人口は `pPlot` に近い都市から 1 ずつ。`lszBonuses`（空ならどの資源でも）、`bOncePerBonus`（資源の種類ごとに 1 回。移住があったときに数える）で絞る。メッセージは `szTextKey`・`szLeftTextKey`（省略時は `TXT_KEY_MISC_IMMIGRANTS`・`_LEFT`）。
- `playerData(pPlayer)`・`savePlayerData(pPlayer, dData)`: フックがプレイヤーごとに覚えておく辞書（`ScriptData` に pickle。セーブされる）。`playerCities(pPlayer)`: 都市の一覧。

## `gainExperience(pUnit, iExperience)`、`keepExperienceOnUpgrade(pUnit)`（共通関数）

- ファイル: `CvHookUtils.py`
- 2026-11-26（シャルルマーニュの聖騎士の案）。ユニットの `PyOnCreated` などから使う。
- `gainExperience`: ユニットの経験値 +iExperience（`CyUnit.changeExperience`。戦闘の経験値ではないので、経験値の補正・大将軍ポイント・上限なし）。
- `keepExperienceOnUpgrade`: ユニットを、自分と同じ種類の大将軍が合流したユニットとして扱う（`CyUnit.setLeaderUnitType`）。
- BtS はアップグレードのとき、大将軍が合流していないユニットの経験値を `MAX_EXPERIENCE_AFTER_UPGRADE`（10）で切り捨てる（`CvUnit::upgrade`）。この関数を使ったユニットは切り捨てられない。
- アップグレードした後のユニットも同じ扱い（`CvUnit::convert` が引き継ぐ）。
- 大将軍が合流したユニットと同じく、倒されると全プレイヤーに「将軍が戦死」のメッセージ（`TXT_KEY_MISC_GENERAL_KILLED`）が出て、戦闘の演出と守るユニットの選択（同じ強さなら合流したユニットが後）も変わる。
- 大将軍の昇進（`PROMOTION_LEADER`）は付けない（必要ならユニットの `FreePromotions` で付ける。BtS の大将軍の昇進は `iUpgradeDiscount` 100 で、アップグレードが無料になる）

## `TraitInfo/PyOnUnitBuilt` ほか（ユニット・戦闘・略奪・昇進のフック）

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-03（段階 3）。BtS の Python イベント（`CvEventReporter`）が呼ばれる場所で、志向のフックを呼ぶ。式の書き方・名前は他のフックと同じ（`pPlayer`・`eTrait` と下の引数）。マルチプレイでも全員の PC で同じ順に呼ばれる。
- `PyOnUnitBuilt`（`pCity`・`pUnit`）: 都市で訓練して出来上がったユニット（`CvCity::popOrder`。偉人の誕生・イベント・小屋・ほかの作り方は含まない）。
- `PyOnUnitKilled`（`pUnit`・`iVictimOwner`）: 倒した側のフック。`pUnit` は倒された敵ユニットで、まだ消えていない（式を抜けると消える）。自分のユニットを自分で倒す・遅延した死の 2 度目・アップグレードによる置き換えは呼ばない。
- `PyOnUnitLost`（`pUnit`・`iKiller`）: 自分のユニットが無くなるとき。倒された以外に、解散・使い切り（開拓者の都市建設・偉人の参加など）・捕獲も含む。`iKiller` は倒した側のプレイヤー（いなければ -1）。アップグレードによる置き換え（古いユニットは遅延して消される）、遅延した死の 2 度目、プレイヤーが死んだあと、ワールドビルダーでは呼ばない。`PyOnDeath`（ユニットの Python フック）と同じ時点で、ユニットはまだ地図の上にある（`pUnit.plot()` が使える）。
- `PyOnUnitPromoted`（`pUnit`・`ePromotion`）: プレイヤーが昇進を選んだとき（`CvUnit::promote`）。志向や社会制度が与える無料の昇進（`setHasPromotion`）では呼ばない。
- `PyOnPillage`（`pUnit`・`eImprovement`・`eRoute`・`iPlotOwner`）: 略奪した側。壊した施設・道がある略奪だけ。
- `PyOnPillaged`（`pPlot`・`eImprovement`・`eRoute`・`iPillager`）: 略奪された側（タイルの持ち主が略奪した本人でないとき）。
- `PyOnCombatWon`・`PyOnCombatLost`（`pUnit`・`pEnemy`・`bAttacker`）: 通常の戦闘（`CvUnit::updateCombat`）の勝者・敗者のフック。`pUnit` はそのプレイヤーのユニット、`pEnemy` は相手、`bAttacker` は `pUnit` が攻撃側か。どちらもまだ生きている。爆撃・空爆・核は含まない。
- 撤退（双方が生き残る）ではどちらのフックも呼ばない。
- 注意: `PyOnCombatWon`・`PyOnCombatLost`・`PyOnUnitBuilt` の式で、`pUnit` や `pEnemy` を動かす・消す・アップグレードしない（呼んだ側の処理がそのあともそのユニットを使う）。数値を読む・別の物（資金・経験値・別のユニットの作成）に作用するのは構わない。

## `TraitInfo/PyOnCityRazed` ほか（都市のフック）

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-03（段階 3）。
- `PyOnCityRazed`（`pCity`・`iPreviousOwner`）: 都市を破壊する側。都市が消える直前に呼ぶ（征服した都市を破壊するとき。`iPreviousOwner` はその前の持ち主で、-1 のこともある）。破壊された側は従来どおり `PyOnCityLost`。
- `PyOnCityLiberated`（`pCity`・`iNewOwner`・`bConquest`）: 都市を解放した側（2026-12-31）。`pCity` はもう相手の都市。征服した都市なら `bConquest` が 1、植民地などへ渡したほかの解放は 0。`Actions` は `OnCityLiberated`。
- `PyOnCityGrowth`（`pCity`）: 食料がたまって人口が増えたとき（`CvCity::doGrowth`。移民・緊急生産の人口は含まない）。
- `PyOnCultureExpansion`（`pCity`・`iCultureLevel`）: 文化レベルが上がって国境が広がったとき。
- `PyOnCityHurry`（`pCity`・`eHurry`）: 都市の緊急生産（人口・資金）。
- `PyOnCorporationSpread`（`pCity`・`eCorporation`）: 都市に企業が広まったとき（本社の創設は `PyOnCorporationFounded`）。
- `PyOnOtherWonderBuilt`（`pCity`・`eBuilding`・`iBuilder`）: 他のプレイヤーが世界遺産・チーム遺産・国家遺産を完成させたとき（`PyOnBuildingBuilt` と同じ作り方のもの）。作った本人には呼ばない。

## `TraitInfo/PyOnVassalLost` ほか（外交・内政のフック）

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-03（段階 3）。
- `PyOnVassalLost`（`iVassalTeam`）: 宗主国側。属国との関係が終わったとき（独立・解放・属国の消滅）。
- `PyOnBecameVassal`（`iMasterTeam`・`bCapitulated`）: 属国側。宗主国に従ったとき（宗主国側は従来どおり `PyOnVassalGained`）。
- `PyOnFreedFromMaster`（`iMasterTeam`）: 属国側。宗主国から離れたとき。
- `PyOnStateReligionChanged`（`eReligion`・`iOldReligion`）: 国教が変わったとき（なしは -1）。
- `PyOnAnarchyStart`・`PyOnAnarchyEnd`（引数なし）: 無政府状態が始まる・終わるとき（社会制度・国教の変更、スパイによるものも）。終わるときは無政府のあとの黄金時代の処理のあとに呼ぶ。
- `PyOnEndTurn`（引数なし）: そのプレイヤーのターンの終わり（`CvPlayer::doTurn` の最後）。AI も呼ぶ。
- `PyOnGoodyReceived`（`pPlot`・`eGoody`）: 小屋（村）の報酬を受け取ったとき。
- `PyOnTurnStart`（引数なし。2026-12-24。北条時宗のため）: そのプレイヤーのターンの初め、ユニットの移動力が戻ったあとで、まだ動かしていないとき（`CvPlayer::doTurnUnits` の終わり）。AI も呼ぶ。`PyOnBeginTurn` は都市の処理（`CvPlayer::doTurn`）の中なので、シングルプレイでは人間がターンの終了を押したあとに呼ばれる。敵の動きのあと、自分が動く前に何かを起こすときは `PyOnTurnStart` を使う。`Actions` では `OnTurnStart`。
- 共通関数 `summonAtEnemyFleet(pPlayer, eTrait, 'UNITCLASS_X', iTurns, iMaxPerWar, iMinUnits, szTextKey, szEnemyTextKey)`（2026-12-24。北条時宗の「神風」。`PyOnTurnStart` から）: ほかの文明が自分に仕掛けた戦争の間、自分の領海にいる敵の艦隊の隣に、ユニットを 1 つ出す。
  - 場所: 仕掛けてきた文明の船（見えているもの）に隣り合う、ユニットのいない水のタイル（湖と氷は除く）。そのタイルの周り 3×3 に、その文明のユニットが一番多いところ。積み荷も数え、陸のユニットも数える。`iMinUnits`（省くと 1）より少なければ出さない。同じ数ならランダム。
  - `iTurns` ターンで消える（0 なら残る）。前のものが残っている間は出ない。
  - 回数: 志向のカウンタ（`setTraitCounter`）で数え、`iMaxPerWar` 回まで。仕掛けられた戦争が 1 つもなくなると 0 に戻る。戦争が重なっている間は、合わせて `iMaxPerWar` 回。
  - メッセージ: 自分（`szTextKey`）と、そばに船のいる敵（`szEnemyTextKey`）に、地図の矢印つきで出す。`%s1` はユニット、`%s2` は相手の文明。`''` で出さない。
  - 属国の戦争も、仕掛けられたものなら入る（`CyTeam.isWarDeclaredOn`）。
  - 検証: `TRAIT_TEST_STORM`

## `raiseLabyrinth(pPlayer, bAggressor, iOpenPercent, iGateEdges)`（迷宮。`PyOnWarDeclared` に書く共通関数）

- 2026-12-13（ミノア文明の案）。宣戦された側（`bAggressor` が 0）で、国土にまだ壁がなければ、国土を迷宮にする（`CyPlayer.makeLabyrinth`。仕組みは `CvLabyrinth.cpp`）。壁を作ったら True を返す。
- 例: `raiseLabyrinth(pPlayer, bAggressor, 25, 6)`。
- 迷宮の作り方:
  - 対象は自国の陸のタイルのうち、ユニットが入れるもの（山岳と水を除く。都市を含む）。辺でつながるタイルのまとまり（山脈・水で分かれた部分）ごとに作る。
  - まとまりごとに、ランダムな全域木の道を作る（深さ優先で、行ける間は進み、行き止まりで戻る。長く曲がりくねった通路になる）。どの 2 つのタイルの間にも道があるので、都市が閉じ込められることはない。
  - 道に使わなかった内側の辺には壁を置く。ただし `iOpenPercent`% は開けたままにする（回り道ができる。100 で内側の壁なし、0 で道が 1 本だけ）。
  - 資源（まだ見えていないものも）のあるタイルどうしの辺と、北東と南西の斜め向かいのタイルがどちらも資源のタイル（またはマップの外）である角に接する辺には、内側でも外周でも壁を置かない（資源のあるタイルの壁と角の塔はほかのタイルが描くので、描けるタイルのない所を作らない。下の「表示」。`canDrawEdgeWall`。2026-12-16、ユーザーの案）。外周では門が増えることになる。
  - 外周の辺（他国・無主の陸、水との辺。山岳との辺は除く）にも壁を置き、`iGateEdges` 本に 1 本を門として開ける（まとまりごとに、陸の辺と水の辺のそれぞれ最低 1 本）。`iGateEdges` が 0 なら外周に壁を置かない。湖との辺も水の辺に数える。
  - 乱数は `getSorenRandNum`（マルチプレイで同期する）。
- 壁の効果: 持ち主と交戦中のチームのユニットは、壁のある辺をまたげない（移動も攻撃も。経路探索の `pathValid` と、AI の直接攻撃の `CvSelectionGroup::groupAttack`）。航空ユニットは越える。自国・交戦していない文明のユニットは通れる。
  - 斜めの移動は、角に接する 4 辺のどれかにそのユニットを止める壁があり、角を回る 2 歩の経路（縦→横・横→縦）がどちらも通れない（壁があるか、間のタイルが山岳か、陸どうしの移動で間が水）ときに止める。壁の線を角ですり抜けられない。角に壁がなければ BtS のとおり。
- 壁の寿命: 戦争が続く間は保つ（別の国から宣戦されても作り直さない）。チームが文明（蛮族・小文明を除く）のどこともと交戦していなくなったら、その持ち主の壁をすべて消す（`CvTeam::setAtWar`）。タイルの持ち主が変わったら、そのタイルの壁を消す（`CvPlot::setOwner`。隣の自国のタイルが持つ、そのタイルへの辺の壁は残る）。
- データ: `CvPlot::m_iLabyrinthWalls`（4 辺のビット。その上の 4 ビットは国境の壁 `Borders/Wall` で、`trait-territory.md`。セーブに保存、`CvPlot` の `uiFlag=3`）。内側の壁は両側のタイル、外周の壁は自国側のタイルだけが持つ。
- 表示: 辺の橙の線（`CvGame::addLabyrinthColoredPlots`、`CvLabyrinth.cpp`）か、モジュール `Assets\Modules\EdgeWalls`（ini の `ModularLoading = 1` で読む。2026-12-16 に本体の XML から分けた）があれば、万里の長城のブロックと角の塔。枠組みの Mod の ini は 0（線）、文明の Mod（`Trait_Workshop_Civs.ini`）は 1（絵。2026-12-29、ユーザーの要望で 3.0 の既定にした）。値を変えると、変える前のセーブは読めない（資源の数が変わる）。絵のときは、ワールドビルダーの資源の一覧の末尾に、壁の資源 63 個が砦のアイコンで並ぶ（一覧は exe が作るので隠せない）。線は、絵がその辺を描くはずのタイルに絵の定義がないときだけ描くので、定義が一部だけでも欠けた所が線になる。使い方と差し替え方は `docs/manual/ja/labyrinth-walls.md`。以下は長城の絵の仕組み。タイルの地面の飾り（プロットビルダー）は施設 1 つと資源 1 つを置くので、壁は資源の枠に入れる（見た目だけで、実際の施設・資源・産出は変わらない）:
  - 資源のない見えている（探索済みの）タイルが、壁を**資源**として描く（`BONUS_EDGE_WALL_<部品>`、`CvPlot::getVisibleBonusState`・`getVisibleEdgeWallBonus`）。農場・小屋・鉱山などの施設の絵はそのまま出る
  - 資源のあるタイル（まだ見えていない資源も。チームによって描き方が変わらないように）は壁を描かず、その辺の壁は向こう側のタイルが描く（`getEdgeWallDrawer`）。以前（9c51099〜）は資源が見えるタイルで壁を施設の枠（`IMPROVEMENT_EDGEWALL_<部品>`）に描いていたが、改良済みの資源の施設の絵（牧草地・鉱山など）が消えるのでやめた（2026-12-16、ユーザーの判断）。資源のあるタイルどうしの辺の壁（ワールドビルダーで資源を置いたときなど）は線になる
  - タイルが描く部品は `getEdgeWallPicture`: 各辺と各角の塔を 1 つのタイルだけが描く（モデルはタイルの中央の地面の高さに立つので、2 つのタイルが同じ塔を描くと上下にずれて二重に見えた。2026-12-16）。辺は、両側にある（内側の）壁はその辺が北か西の辺になるタイル、片側だけ（外周）の壁は持っているタイルが描き、そのタイルに資源があって向こう側になければ、または向こう側が低ければ（資源がない場合。平地 0・丘陵と水 1・山岳 2、`getEdgeWallHeight`）向こう側が描く。角の塔は、そこで接する 4 本の辺のどれかに壁があるとき、北東側のタイルが南西の角の塔（`T`）として描き、そのタイルに資源があるか（マップの外か）南西側のタイルのほうが低ければ、南西側のタイルが北東の角の塔（`U`）として描く（`getCornerTowerDrawer`）。モデルは描くタイルの中央の高さに立つので、山脈の西の縁の角の塔が山頂の高さに浮き、丘陵の北の辺の壁が高かった（2026-12-16）。水の高さは確かめていないので、丘陵と同じに数えて陸のタイルに描かせる。迷宮の外の、自分の壁がないタイルも描くことがある。部品の名前は辺を北・東・南・西の順、塔があれば最後に `T`・`U`（`_N`・`_NESW`・`_NT`・`_T`・`_SU`・`_TU` など 63 通り）で、`getEdgeWallBonus` が引く。壁や資源が増減したら、そのタイルと周りの 8 タイルを `setLayoutDirty(true)` で描き直す（`setEdgeWallLayoutDirty`。`CvPlot::setBonusType` からも）
  - 資源 63 個は `bGraphicalOnly`（ペディアに出ない）。資源はマップに置かれない（`iPlacementOrder` -1、置ける地形なし）。フォントのアイコンを持たず、`CvGameTextMgr::assignFontIds` は番号を進めないし、記号の位置を決める資源の総数にも数えない（数えると資源の後ろの記号がずれる。総数に数えていた間は、壁を入れて資源が 50 個以上になると「・」などが欠けて、ペディアの文章が崩れた。2026-12-16 に直した）。アートは部品ごとの `ART_DEF_BONUS_EDGE_WALL_<部品>`（下）。テキストは `TXT_KEY_BONUS_EDGE_WALL_<部品>`、ペディアの本文 `TXT_KEY_EDGE_WALL_PEDIA`
  - 絵は辺ごとにブロック（`Great_Wall_1Unit.nif`）5 個（間隔 30。ゲームが資源のモデルを約 0.9 倍にするので、位置は 0.9 で割って置く。`docs/build-env.md`）、`T` は南西の角、`U` は北東の角に塔（`Great_Wall_Tower.nif`）。塔が角を受け持つので、曲がり角・T 字・十字もつながる。2026-12-16 の試行: 塔を南西の角だけにすると（31 通り）資源のタイルの角だけ塔が欠けて目立ち、塔を辺の中央に移すと（15 通り）壁が細切れに見えて不自然だった（どちらもユーザーの判断）。部品を並べた 1 つのモデル `Art/Structures/Buildings/Great_Wall/EdgeWall_<部品>.nif`（`tools\make_edge_wall_nif.py` が書く）。ゲームは L システムのアートのない資源のモデルをタイルの中央に置く。施設を L システムで並べると、施設 31 個の名前で L システムの施設の一覧が長くなり、ゲームが落ちた（2026-12-16。`docs/build-env.md` の「L システムでわかったこと」）
  - 壁の見た目だけを見るシナリオ `Claude_Test_Walls`（`tools\make_wall_test_map.py`。壁の資源を直接置く。モジュールが必要）。長城そのものを建てる作業と効果は未作成
- メッセージ: 本人と、交戦中の文明のプレイヤーに `TXT_KEY_MISC_LABYRINTH_RAISED`（`%s1` 文明の名前。引数 `szMessageKey` で替えられる）。
- 説明文は自動で出ないので、志向の `Help` に手で書く。
- 検証: 志向 `TRAIT_TEST_LABYRINTH`。

## Python から仕組みを動かす関数（`CyPlayer.excommunicate` ほか 21 個）

- 2026-12-17（V3 の見直しの介入点の段階 A）。既存の C++ の仕組みを、フックから呼べるように公開した（新しい仕組みはない）。マニュアルの章 `docs/manual/en|ja/python-api.md` に、既存の関数（`changeFreeTraitCount`・`makeLabyrinth`・`relocate` など）と合わせて一覧がある。
- ゲーム状態を変えるので、すべてのマシンで動くコード（フック・呪文・イベントのコールバック・`CvEventManager` のイベント）からだけ呼ぶ。画面からは `sendModNetMessage` で送る。
- 引数の範囲は `Cy*.cpp` の側で確かめ、範囲外なら何もしない（`CvPlayer` などの関数の `FAssert` に届かない）。
- `CyPlayer`（`CyPlayerInterface3.cpp`。`CyPlayerInterface2.cpp` も C1067 の上限に達したので分けた）:
  - `clearLabyrinth()`: そのプレイヤーのタイルの迷宮の壁をすべて消す（国境の壁 `Borders/Wall` は残る。`CvPlayer::clearLabyrinth`。和平のときと同じ）。
  - `excommunicate(eVote, eVoteSource)`: その決議の `Excommunication` で破門する（`CvPlayer::excommunicate`。決議の可決と同じ）。生きているプレイヤーだけ。宗教は投票元の宗教、なければ国教。**どちらもないときは不満と態度を変えない**（2026-12-17 に `CvPlayer::excommunicate` を修正。以前は、別の宗教の破門が解けて、見えない不満の値が残った。決議からの呼び出しは使徒宮殿の宗教が必ずあるので変わらない）。無政府期間と取引の停止は起きる。
  - `endCrusade()`: そのプレイヤーへの十字軍を終える（`CvPlayer::endCrusade`。十字軍の対象のプレイヤーが `m_eCrusadeVote` を持つ）。十字軍がなければ何もしない。
  - `lendLease(eTarget, iUnitID)`: そのユニットのグループを送る（`CvPlayer::lendLease`。条件はすべて関数の中で確かめる）。
  - `changeLiberationAttitude(ePlayer, iChange)`: そのプレイヤーの `ePlayer` への態度（`m_aiLiberationAttitude`）。
  - `gainBasicTraitsOf(eFrom, bAll, szMessageKey)`: `eFrom` の基本の志向を得る（`CvPlayer::gainBasicTraitsOf`。`TraitGain` と同じ）。`szMessageKey` が空なら何もしない。
- `CyPlot`: `getLabyrinthWalls()`・`isLabyrinthWall(eEdge)`・`setLabyrinthWall(eEdge, bValue)`・`clearLabyrinthWalls()`（そのタイルのビットだけを変える。調べる関数と `clearLabyrinthWalls` は国境の壁も含み、`setLabyrinthWall` は迷宮の壁だけ。辺は両側のどちらかにビットがあれば閉じる）、`transformImprovement()`（`CvPlot::transformImprovement` に耕している都市 `getWorkingCity()` を渡す。`Transform` のない施設では `NewImprovement` の `NONE` で施設が消えてしまうので、`getImprovementTransformTurns` が 0 なら何もせず False）。
- `CyUnit.joinPlayer(ePlayer)`: `CvUnit::joinPlayer`（蛮族の帰順と同じ）。蛮族の帰順の呼び出しと同じく、死ぬところ・輸送中・ユニットを載せているユニットは除く。自分の持ち主と生きていないプレイヤーも除く。新しいユニットを返す（`manage_new_object`。何もしなければ `isNone()`）。
- 段階 B（2026-12-17）: 新しい設計の 9 個（ユーザーの判断: XML から引数を渡しやすく、十字軍の効果は決議の XML に持たせ、使徒宮殿の決議と同じ処理を通す）。
  - `CyPlayer.startCrusade(eVote, eLeader, eVoteSource, eReligion, bAtWar, bDeclareWar, iTurns, bCheckCooldown, szMessageKey)`: 異教徒の側で呼ぶ。効果はその決議の `Crusade`（ターン・和平不可・昇進・`CrusaderTraits`・`TargetTraits`・態度・終了後のターン・`bEndOnConversion`。`docs/tags/trait-diplomacy.md`）。決議は機関が提案できるものでなくてよい（`DiploVotes` が空でよい）。候補は `eLeader`・`eVoteSource` の投票できる加盟国・国教が `eReligion` の文明・`bAtWar` なら戦争中の文明（-1 は外す。自分のチームは入らない）。`bDeclareWar` なら候補が宣戦し（宣戦できる候補だけ。`eVoteSource` があり決議に `bSecretaryGeneralNoWar` があれば事務総長のチームは除く）、異教徒と戦争中の候補が参加国。十字軍の宗教は `eReligion`、-1 なら `eVoteSource` の宗教。`iTurns` -1 は決議の `iTurns`（どちらもゲーム速度の割合を掛ける。0 なら宣戦だけで False）。`bCheckCooldown` なら前の十字軍の終了後のターンの間は何もしない。すでにある十字軍は先に終わる。異教徒と参加国にメッセージ `szMessageKey`（`%s1` 異教徒の文明。空なら `TXT_KEY_MISC_CRUSADE_BEGINS`）。参加国がいなくても始まる（異教徒の志向だけ）。始まったら True。
    - 決議の可決（`CvPlayer::startCrusade(kData)`）も、候補（投票できる加盟国で背かなかった国）を作って同じ `beginCrusade` を呼ぶ。
  - `CyPlayer.getCrusadeReligion()`: 十字軍の宗教（異教徒の側。-1 なし）。
  - `CyPlayer.excommunicate` は、本人にメッセージ（`TXT_KEY_MISC_EXCOMMUNICATED`、宗教がなければ `TXT_KEY_MISC_EXCOMMUNICATED_NO_RELIGION`）を出すようにした（決議の可決では出さない。BtS の決議の結果の表示がある）。
  - `CyPlayer.liftExcommunication()`: 破門を一度に解く（ユーザーの判断。不満・態度・戻りのターン・取引の禁止・票の 0 がすべてなくなる。始まった無政府期間と、破棄された取引はそのまま）。本人にメッセージ `TXT_KEY_MISC_EXCOMMUNICATION_LIFTED`。破門されていなければ False。
  - `CyMap.setExtraWrap(bWrapX, bWrapY, bMeltIce)`・`isExtraWrapX()`・`isExtraWrapY()`・`isExtraMeltIce()`: 地図の端のつながりと氷（`docs/tags/trait-territory.md` の `MapWrap`）。
  - `CyPlayer.setIndependenceMaster(eMaster, iPeacePercent, iCityPercent, iEliminatePercent)`: 属国の今の宗主国 `eMaster` を独立戦争の相手にする（`FoundingOverlord` と同じ状態 1。`docs/tags/trait-diplomacy.md`）。生きていない、独立戦争の最中、`eMaster` が宗主国でないときは False。黄金期の % の -1 は `FoundingOverlord` を持つ志向の値。
  - `CyPlayer.declareIndependence()`: 状態 1 の属国が、すぐ独立戦争を宣言する（`CvTeam::declareWar`。属国の取引が消えて独立戦争が始まる）。始まったら True。
  - 共通関数（`CvHookUtils.py`。名前を文字列で渡す）:
    - `startCrusade(pTarget, 'VOTE_X', pLeader = None, szVoteSource = None, szReligion = None, bAtWar = False, bDeclareWar = True, iTurns = -1, bCheckCooldown = False, szMessageKey = '')`。例: `startCrusade(gc.getPlayer(iVictim), 'VOTE_HOLY_WAR', pPlayer, szReligion = 'RELIGION_ISLAM')`。
    - `excommunicate(pTarget, 'VOTE_EXCOMMUNICATE', 'DIPLOVOTE_POPE')`。
    - `setMapWrap(bWrapX, bWrapY, bMeltIce)`。
    - `setIndependenceMaster(pPlayer, iPeacePercent = -1, iCityPercent = -1, iEliminatePercent = -1)`: 今の宗主国のチームのリーダーを渡す。属国でなければ False。
    - `infoTypeOrNone(szType)`: 名前の番号、`None` か空なら -1（上の関数の省略できる引数用）。
- 検証: 志向 `TRAIT_TEST_PYTHON_API`（段階 B の十字軍と破門も）・`TRAIT_TEST_PYTHON_WRAP`・`TRAIT_TEST_PYTHON_INDEPENDENCE`、決議 `VOTE_TEST_HOLY_WAR`、志向 `TRAIT_TEST_HOLY_WAR_CRUSADER`・`TRAIT_TEST_HOLY_WAR_TARGET`（`docs/test-data.md`）。

## `TraitInfo` の Python フックの一覧（2026-12-03 時点）

- `PyOnGameStart`・`PyOnTurnStart`・`PyOnBeginTurn`・`PyOnEndTurn`・`PyOnGained`・`PyOnLost`
- 都市: `PyOnCityFounded`・`PyOnCityAcquired`・`PyOnCityLost`・`PyOnCityRazed`・`PyOnCityLiberated`・`PyOnCityGrowth`・`PyOnCultureExpansion`・`PyOnCityHurry`・`PyOnBuildingBuilt`・`PyOnProjectBuilt`・`PyOnOtherCityFounded`・`PyOnOtherWonderBuilt`
- ユニット・戦闘: `PyOnUnitBuilt`・`PyOnUnitKilled`・`PyOnUnitLost`・`PyOnUnitPromoted`・`PyOnPillage`・`PyOnPillaged`・`PyOnCombatWon`・`PyOnCombatLost`・`PyOnGreatPersonBorn`・`PyOnGoodyReceived`
- 宗教・企業: `PyOnReligionFounded`・`PyOnReligionSpread`・`PyOnLastReligionClaimed`・`PyOnOtherReligionFounded`・`PyOnStateReligionChanged`・`PyOnCorporationFounded`・`PyOnCorporationSpread`
- 技術・時代・社会制度: `PyOnTechAcquired`・`PyOnEraChanged`・`PyOnCivicChanged`・`PyOnAnarchyStart`・`PyOnAnarchyEnd`・`PyOnGoldenAgeStart`・`PyOnGoldenAgeEnd`・`PyOnImprovementChanged`
- 外交: `PyOnWarDeclared`・`PyOnPeaceMade`・`PyOnFirstContact`・`PyOnVassalGained`・`PyOnVassalLost`・`PyOnBecameVassal`・`PyOnFreedFromMaster`・`PyOnPlayerEliminated`・`PyOnCircumnavigated`・`PyOnFarthestVoyage`・`PyOnTimeZones`
- 追加の手順は `CvEnums.h` の `TRAIT_PYHOOK_LIST` のコメントのとおり（表に 1 行、`CvTraitInterface.py` の `HOOK_ARGUMENTS`、Schema、呼ぶ場所）。

