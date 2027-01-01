# 施設・作業のタグ

## 施設・作業

### `ImprovementInfo/AdjacentPeakYieldChanges`

- ファイル: `CIV4ImprovementInfos.xml`
- 隣接する山岳のタイル 1 つにつき、施設の産出に加算（Civ5 のインカの棚田）。
- 隣接は 8 方向（`CvPlot::getNumAdjacentPeaks`）。
- `CvPlot::calculateImprovementYieldChange` で足すので、作業の説明の予測にも含まれる。
- 山岳はゲーム中ふつう変わらないので、隣のタイルが山岳に変わっても（ワールドビルダーなど）そのタイルの産出が計算し直されるまで反映されない。
- 説明文は施設の説明に「+1[食料] (隣接する山岳1つにつき)」（`TXT_KEY_MISC_PER_ADJACENT_PEAK`）。
- キャッシュの形式: `CvImprovementInfo` `uiFlag=1`。
- 施設の XML と Schema（`Terrain/CIV4ImprovementInfos.xml`・`CIV4TerrainSchema.xml`）はこのために Mod に追加した

### `ImprovementInfo/AdjacentImprovementYieldChanges`、`AdjacentFeatureYieldChanges`

- ファイル: `CIV4ImprovementInfos.xml`
- 隣接するタイル（8 方向）1 つにつき、施設の産出に加算（Civ6 の隣接ボーナス）。
- `<AdjacentImprovementYieldChange>`（`ImprovementType` + `Yields`）・`<AdjacentFeatureYieldChange>`（`FeatureType` + `Yields`）を何個でも書ける。
- 施設は、書いた施設とその上位の施設（コテージなら集落・村・町）を数えるので、同じ系統は一番下の施設だけを書く（両方書くと両方足される）。
- 自分と同じ施設も書ける（並べるほど強くなる）。
- 隣接するタイルの持ち主は問わない。
- `CvPlot::calculateImprovementYieldChange` で足すので、作業の説明の予測にも含まれる。
- 施設か地形の特徴が変わると、周りの施設の産出を計算し直す（`CvPlot::updateAdjacentImprovementYields`）。
- 施設が後ろの施設を参照できるように `readPass2` で読む。
- 説明文は施設の説明とペディアに「(隣接する○○ 1つにつき)」。
- キャッシュの形式: `CvImprovementInfo` `uiFlag=5`

### `ImprovementInfo/AdjacentPlotYieldChanges`

- ファイル: `CIV4ImprovementInfos.xml`
- 2026-12-11。隣接するタイル（8 方向）のうち、書いた地形のタイルの産出に加算する（施設のあるタイルではなく、隣のタイルが得る）。パチャクティのアンデネス（隣の山岳の食料 +1）のため。
- `<AdjacentPlotYieldChange>`（`TerrainType` + `Yields`）を何個でも書ける。`TERRAIN_HILL`・`TERRAIN_PEAK` は丘陵・山岳のタイルを表す（丘陵のタイルは元の地形と `TERRAIN_HILL` の両方、山岳のタイルは `TERRAIN_PEAK` だけが当たる。志向の `TerrainYieldChanges` と同じ）。
- 隣のタイルの施設・地形の特徴は問わない。複数の施設が隣にあれば、それぞれの分を足す。
- 施設のタイルと受け取るタイルの持ち主が同じときだけ（持ち主のいないタイルどうしでも足さない）。
- 受け取るタイルが働かせられないと意味がない（山岳はふつう産出 0 で働かせられない。インカの「アンデスの民」のように、志向で山岳に産出があるときに使う）。
- `CvPlot::calculateYield` で足す（`CvPlot::getAdjacentPlotYieldChange`）。施設の作業の説明の予測には含まれない（施設のタイルの産出ではないため）。
- 施設が変わったときと、施設のタイルの持ち主が変わったときに、周りのタイルの産出を計算し直す（`CvPlot::updateAdjacentPlotYields`）。
- 説明文は施設の説明とペディアに「+1[食料] (隣接する山岳のタイルに)」（`TXT_KEY_MISC_TO_ADJACENT_TYPE`）。
- キャッシュの形式: `CvImprovementInfo` `uiFlag=11`

### `ImprovementInfo/iUniqueRange`、`iMaxPerCity`、`iMaxPerPlayer`

- ファイル: `CIV4ImprovementInfos.xml`
- 施設の数の制限（`iUniqueRange` は C2C と同じ名前）。
- どれも同じ系統（最終的な上位の施設が同じ。コテージと集落など）を数え、作業を始めるときと作業中の毎ターンに確かめる（`CvPlot::canBuild` の `bTestVisible` でないとき。`CvPlot::getImprovementLimit`）。
- 作業のボタンは表示されたまま押せなくなり、ボタンの説明に理由が赤字で出る。
- 施設の上位への成長は制限しない。
- `iUniqueRange`: 同じ系統の施設からこの距離以内には作れない（`plotDistance`。1 なら隣接 8 タイル）。
- `iMaxPerCity`: そのタイルを働かせられる自分の各都市の都市圏に、同じ系統の施設がこの数あると作れない（重なった都市圏では、どの都市にも空きが要る）。
- `iMaxPerPlayer`: 自国の領土（`CvPlayer::getImprovementCount`。自分が持つタイル）に同じ系統の施設がこの数あると作れない（領土の外の施設は数えない）。
- 0 は制限なし

### `ImprovementInfo/iRange`、`iHealRateChange`、`iRangeDefenseModifier`

- ファイル: `CIV4ImprovementInfos.xml`
- 範囲内のユニットへの効果（FFH2 と同じ名前。FFH2 の `iHealRateChange` は施設の上のユニットだけだが、この Mod は `iRange` の範囲に広げた）。
- 施設のタイルから `iRange`（`plotDistance`。0 なら施設のタイルだけ）以内にいる、**施設のタイルを持つチーム**のユニットの回復（% / ターン。`CvUnit::healRate`）と防御（%。`CvPlot::defenseModifier` に足すので、戦闘のオッズとタイルの説明では地形の防御に含まれ、防御ボーナスを受けないユニットには効かない）。
- 施設の上に敵のユニットがいる間は効かない。
- 複数の施設の効果は重ならず、いちばん大きい値だけ（正の値だけ）。
- 領土の外の施設（持ち主がいない）は効かない。
- 効果を持つ施設がなければ周りを探さない（`getMaxImprovementRange`）。
- `CvPlot::getImprovementRangeValue`。
- キャッシュの形式: `CvImprovementInfo` `uiFlag=6`

### `ImprovementInfo/bEnemyTerritory`

- ファイル: `CIV4ImprovementInfos.xml`
- 2026-12-10（豊臣秀吉の一夜城）。交戦中の敵の領土にも造れる施設。**`bOutsideBorders` 1 と一緒に書く**（BtS の砦は、中立の土地には造れるが、他国の領土には造れず、他国の領土にある砦は防御も効かない）。
- 敵の領土にある間も、施設の上にいる「持ち主と交戦中のチーム」のユニットに、`iDefenseModifier`・`iHealRateChange`・`iRangeDefenseModifier` が効く。範囲（`iRange`）は広がらず、施設のタイルだけ。
- 中立の土地でも、上のユニットに `iHealRateChange`・`iRangeDefenseModifier` が効く（書かない施設は持ち主がいないと効かない）。
- 元の施設は壊れる（`bPermanent` の施設と、持ち主の志向の `LockedImprovements` の施設は置き換えられない）。
- `bActsAsCity` は変えない。敵の領土では都市として機能せず、都市用の回復・昇進・駐留の効果は付かない。タイルの持ち主は、ふつうの自国の施設として使える。
- AI は、自分が使える `bEnemyTerritory` の施設を略奪しない（`CvUnitAI::AI_pillageValue`）。造る AI は昇進の `Construction`（`docs/tags/promotion.md`）。
- `CvPlot::isEnemyTerritoryImprovement(eTeam)`。`canBuild`・`defenseModifier`・`getImprovementRangeValue` が見る。
- 説明文 `TXT_KEY_IMPROVEMENT_ENEMY_TERRITORY`（`iRange` が 0 なら `TXT_KEY_IMPROVEMENT_RANGE_NOTE` は出さない）。作業できない理由は `TXT_KEY_ACTION_NEEDS_ENEMY_TERRITORY`。
- Python は `CvImprovementInfo.isEnemyTerritory()`。
- キャッシュの形式: `CvImprovementInfo` `uiFlag=10`

### `ImprovementInfo/iPlotVisibilityChange`

- ファイル: `CIV4ImprovementInfos.xml`
- 施設のタイルの持ち主は、そのタイルから `PLOT_VISIBILITY_RANGE`（1）+ この値のタイルまで見える（見張り台・烽燧台）。
- ユニットは要らない。
- FFH2・C2C の `iVisibilityChange`（施設の上にいるユニットの視界）とは別物で、ユニットの視界はユニットが動くたびに計算するため、ユニットがいる間に施設が変わると視界の数がずれる。
- こちらはタイルの持ち主の視界（`CvPlot::getOwnerVisibilityRange`）に足し、持ち主が変わるとき（`setOwner`）、施設が変わるとき（`setImprovementType`）、地形の特徴が変わるとき（`updateSeeFromSight` の範囲を最大の値まで広げた）に同じ範囲で足し引きする。
- **ゲームの途中でこの値を変えると、すでにある施設の視界の数がずれる**（新しいゲームで確かめる）

### `ImprovementInfo/iCulture`、`iCultureRange`

- ファイル: `CIV4ImprovementInfos.xml`
- 施設の文化と国境（名前は C2C と同じ。C2C は文化の仕組みごと作り変えているので、作りは別物）。
- 施設のタイルの持ち主は、毎ターン、そこから `iCultureRange`（`plotDistance`。0 なら施設のタイルだけ）以内の各タイルに `iCulture` の文化を得る（`CvPlot::doImprovementCulture`。`CvPlot::doTurn` から。他国のタイルにも入るので、他国の国境を押し返す）。
- BtS はタイルの持ち主を「文化が一番多く、そのタイルを都市の文化圏に含む文明」で決めるので、その範囲を持ち主の文化圏の範囲内として扱う（`CvPlot::isWithinCultureRange` → `isImprovementCultureRange`）。
- これで、都市の文化圏の外にも国境が広がる。
- **自国の領土の施設だけ**（持ち主のいないタイルの施設は何もしない。領土の外に建てて国境を主張する仕組みは、後で FFH2 の集落として作る予定）。
- 施設のタイルの持ち主が変わると、範囲も新しい持ち主のものになる（周りのタイルは次のターンの文化で決め直される）。
- 施設がなくなると、その範囲のタイルの持ち主をすぐ決め直す（`setImprovementType`）。
- セーブする値はない。
- `iCulture` が 0 なら `iCultureRange` も働かない。
- キャッシュの形式: `CvImprovementInfo` `uiFlag=7`

### `ImprovementInfo/bClaimsPlot`、`Outpost`（`bOutsideCityRadius`・`iMaxCityDistance`・`iForeignCityExclusionRange`・`iCompensationGold`）、`bUpgradeUnworked`

- ファイル: `CIV4ImprovementInfos.xml`（コードは `CvOutposts.cpp`）
- 2026-12-31（オーストラリアのアウトバック）。同じ日のレビューで、領土にする `bClaimsPlot` と、場所を絞る `Outpost` に分けた。どちらか片方だけでも使える。
- `bClaimsPlot`: 1 なら、建てたタイルが都市なしで領土になる。
- `Outpost` の子（どれも省略でき、省略した制限はかからない）:
  - `bOutsideCityRadius`: 建てる文明の**どの都市の都市圏の外**でもあること
  - `iMaxCityDistance`: 自国のどれかの都市の中心から `plotDistance` でこの値以内。省略か -1 なら制限なし
  - `iForeignCityExclusionRange`: 他の文明（蛮族を除く）の都市がこの値以内にないこと。あとから都市ができたら、`bClaimsPlot` の施設を失う（下）
  - `iCompensationGold`: 失ったときの金銭（下）
- 場所の判定は `CvPlot::getOutpostSiteLimit`（どの制限で建てられないかを返す。`canBuild` の `bTestVisible` でないとき）。押せないボタンの説明には、当てはまらない制限の文だけが赤字で出る。
- どのタイルに建てられるかは BtS のタグで決める。**資源の上だけ**にするなら、`TerrainMakesValids` などを書かず、`BonusTypeStructs` に資源を並べる（`bBonusMakesValid`・`bBonusTrade`）。`bOutsideBorders` 1 も要る（中立地に建てるため）。
- 建てた文明をタイルが覚え（`CvPlot::m_eOutpostPlayer`。セーブする）、そのタイルは都市がなくてもその文明の文化圏の内側に数える（`isImprovementCultureRange`）。完成したその場で領土になる。資源は**ふつうの資源と同じく、道路（か川・海岸）で首都につながると使える**。
- 無所属のタイルに建てたときは、領土になった直後に、志向の `OnImprovementChanged`（`PyOnImprovementChanged`）を呼ぶ（2026-12-31）。
- `bClaimsPlot` の施設を失う条件（どれも施設が消える）:
  - 他のチーム（蛮族を除く）が `iForeignCityExclusionRange` 以内に都市を建てる・都市を移す（`CvPlayer::removeOutpostsNear`）→ `iCompensationGold` を得る
  - 他のチームの文化がタイルを取る（`CvPlot::checkOutpost`）→ `iCompensationGold` を得る（蛮族に取られたときはなし）
  - 略奪される → **金銭なし**
  - 建てた文明が滅びる
- `iCompensationGold` はゲーム速度の `iTrainPercent` で伸び縮みする。
- 自国の都市があとから近くにできても残る。別の施設に建て替えると領土の主張もなくなる。
- `bUpgradeUnworked`: 市民が働かなくても `ImprovementUpgrade` の施設に育つ（志向の `bImprovementUpgradeUnworked` は全施設、こちらはこの施設だけ）。
- **上位の施設（育ったあと）にも `bClaimsPlot` を書く**（書かないと、育ったときに領土の主張がなくなる）。文化圏の広がりは施設ごとの `iCulture`・`iCultureRange`。
- AI: 労働者が、都市圏の外の見えている資源を選んで向かう（`CvUnitAI::AI_outpost`、`AI_workerMove`）。道路はあとから `AI_connectBonus` がつなぐ。人間の自動労働者は使わない。
- 説明文 `TXT_KEY_IMPROVEMENT_OUTPOST_OUTSIDE_RADIUS`・`_MAX_DISTANCE`・`_FOREIGN_CITY`・`_BONUS_ONLY`・`_CLAIM`・`_LOST`（`iForeignCityExclusionRange` があれば `_LOST_CITY`）・`_COMPENSATION`、`TXT_KEY_IMPROVEMENT_UPGRADE_UNWORKED`。メッセージは `TXT_KEY_MISC_OUTPOST_LOST_CITY`・`_CULTURE`・`_BARBARIAN` と、金銭があるときだけ続く `TXT_KEY_MISC_OUTPOST_COMPENSATION`。
- Python: `CvImprovementInfo.isClaimsPlot()`・`isOutpostOutsideCityRadius()`・`getOutpostMaxCityDistance()`・`getOutpostForeignCityExclusionRange()`・`getOutpostCompensationGold()`・`isUpgradeUnworked()`、`CyPlot.getOutpostPlayer()`。
- キャッシュの形式: `CvImprovementInfo` `uiFlag=19`、`bClaimsPlot` と `bOutsideCityRadius` は `uiFlag=21`
- 検証: `IMPROVEMENT_TEST_OUTPOST`（全部入り）、`IMPROVEMENT_TEST_CLAIM`（`bClaimsPlot` だけ）。自動テスト `outpost`・`claimsPlot`・`outpostAI`

### `ImprovementInfo/bTunnel`

- ファイル: `CIV4ImprovementInfos.xml`
- 2026-12-11。山脈を抜ける近道（Civ6 のトンネル）の入口。パチャクティのトンネルのため。上を歩く `bMakesPassable` とは別の仕組み。
- 山岳だけに作れる（`TerrainMakesValids` に `TERRAIN_PEAK` を書く。`bMakesPassable` と同じく、通れないタイルに作れる）。作業できる労働者は、作る前の山岳に入れる（`CvUnit::canEnterImpassablePlot`）。
- **山脈**: 8 方向につながった山岳。番号はタイルごとに `CvMap::calculatePeakRanges` で計算し、セーブしない（地図と施設から同じものが計算される）。山岳か入口が変わると計算し直す。
- 1 つの山脈に入口が 2 つ以上あると（`CvPlot::isTunnelActive`）、その山脈の山岳はすべて:
  - 陸上ユニットが通れる（`CvUnit::canUseTunnel`）。道路と同じ判定で、戦争中の相手の領土の山岳は、敵の道路を使えるユニット（特別奇襲など `isEnemyRoute`）だけ。判定はタイルごとなので、山脈が複数の国にまたがると、タイルの持ち主ごとに決まる。ほかの文明も使える
  - 山岳から山岳への移動は最小のコスト（1/60）。入口に入るときと、山脈から出るときは通常のコスト
  - 中では止まれない（経路探索の目的地にならない。`pathDestValid`）
  - 山脈と外のタイルの出入りは入口だけ（`pathValid` と `CvPlot::isTunnelStep`）
  - 交易網では道路として扱い、外のタイルとは入口でだけつながる（`isNetworkRoute`・`isTradeNetworkImpassable`・`isTradeNetworkConnected`）
- トンネルがなくても山岳に入れるユニット（`bCanMoveImpassable`、志向の `PassableTerrains` など）には、これまでどおり（止まれる、出入りの制限なし）。
- 入口ができる・なくなると、全プレイヤーの交易網（`CvPlayer::updatePlotGroups`）と経路のキャッシュを作り直す（`CvPlot::updateTunnels`）。
- 中で移動が止まったユニット（出口の外に敵が現れたときなど）は、そこにとどまり、次のターンに山脈の中を通って入口から出られる。部隊を近くに移すとき（`jumpToNearestValidPlot`）は、トンネルの中のタイルを選ばない。
- 説明文は施設の説明とペディアに 1 行（`TXT_KEY_IMPROVEMENT_TUNNEL`）。山岳のタイルの説明に、その山脈の入口の数（`TXT_KEY_PLOT_TUNNEL_ENTRANCES`・`TXT_KEY_PLOT_TUNNEL_ONE_ENTRANCE`）。
- AI の労働者は、入口が 2 つ未満の山脈に入口を作る（`CvUnitAI::AI_tunnelTerritory`。自国の山で、隣に自国の通れる陸地がある所。既存の入口や他の候補から 3 タイル以上離れた所を選び、遠いほど高く評価する）。AI のユニットはトンネルを経路探索で使う。
- キャッシュの形式: `CvImprovementInfo` `uiFlag=12`

### `BuildInfo/bFromAdjacentPlot`

- ファイル: `CIV4BuildInfos.xml`
- 2026-12-11。人間のプレイヤーは、作るタイルを選んでから作業する（パラシュート部隊のように）。ユニットのいるタイルか、隣の 8 タイル。パチャクティのトンネルのため。
- 作業のボタンは、ユニットのいるタイルか隣のタイルのどれかで作業できれば出る（人間のグループだけ。`CvSelectionGroup::canStartMission`）。押すとタイルを選ぶモード（`INTERFACEMODE_PYTHON_PICK_PLOT`）になり、作れるタイルが緑になる（`CvGame::updateColoredPlots`）。クリックすると、そのタイルの作業が始まる（`CvEventReporter::plotPicked` → `CvGame::handleBuildPlotPicked`）。右クリックなどでモードを抜けると取りやめ。
- 選んだタイルは `MISSION_BUILD` の `iData2`（タイルの番号。BtS では -1）で送るので、マルチプレイでも同期し、命令の列と一緒にセーブされる。ユニットは毎ターン、そのタイルの作業を進める（`CvSelectionGroup::groupBuild`・`CvUnit::build` の `pPlot`）。
- 人間の労働者は、この作業のために通れないタイル（山岳など）に入らなくなる（`bMakesPassable`・`bTunnel` の施設の作業。`CvUnit::canEnterImpassablePlot`）。
- 水上のタイルに `bMakesPassable` の施設（チナンパ）を作る作業にこのタグを付けると、人間の陸のユニットは水に入らず、隣のタイルから作れる（2026-12-26。`CvUnit::canBuildFromShore`）。
- AI（自動化した労働者も）は、これまでどおり自分のいるタイルで作業する。
- 作業のボタンの説明に 1 行（`TXT_KEY_ACTION_PICK_ADJACENT_PLOT`）。ボタンの説明の産出の予測は、ユニットのいるタイルのまま。
- `bForcedLabor` の昇進の即時完成は、選んだタイルの作業にも効く（2026-12-12）。
- 作業の残りターンの表示（ユニットの説明・作業の列・ボタンの説明）と `CvPlot::getBuildTurnsLeft` は、作るタイルと、そのタイルを選んでいる隣のユニットを数える（`CvUnit::getBuildPlot`。2026-12-12）。

### `ImprovementInfo/bMakesPassable`、`iPassageMoveCost`

- ファイル: `CIV4ImprovementInfos.xml`
- 山岳と水上のタイルには、道路と鉄道を建てられない（2026-12-26。トンネルやチナンパで労働者が入れても同じ。`CvPlot::canBuild`）。
- 山岳など通れないタイルに作れて、陸上ユニットがその上を通れるようになる施設（Civ6 のインカのトンネル）。
- 作れる地形は `TerrainMakesValids`（山岳は `TERRAIN_PEAK`）で書く。
- 通れる相手は国境のふつうのルールのとおり。
- `iPassageMoveCost` は追加の移動コスト（ユニットの移動力まで）。
- 道路を引けて、交易路や資源もつながる（`isTradeNetworkImpassable`）。
- `isImpassable()` は true のままなので、都市は建てられず、タイルの産出も 0 のまま。
- 作る前の山岳には、その施設を作れる労働者だけが入れる（`CvUnit::canEnterImpassablePlot`）。
- そのため、作れる範囲の山岳は労働者の経路にも使われる。
- 略奪されると通れなくなる（上にいるユニットは出られる）。
- 完成した施設の上では、昇進の `Movement/ImpassablePlotPassages` のダメージを受けず、移動コストも `iPassageMoveCost` だけになる。
- 説明文は `TXT_KEY_IMPROVEMENT_MAKES_PASSABLE`・`TXT_KEY_IMPROVEMENT_PASSAGE_MOVE_COST`。
- **水上の施設（`bWater` 1）にも使える**（Civ6 のオランダのポルダー）。
- 湖と沿岸は `TERRAIN_COAST`。
- 陸上ユニットがそのタイルを歩け、上陸のペナルティもない。
- 市民は `isWaterWork` なしで働け、封鎖の影響も受けない。
- 作る前の水上タイルには、作れる労働者が**陸から**か、完成した `bMakesPassable` の施設の上からだけ入れる（海を歩けないように）。施設の上からは 2026-12-25（湖の中ほどのタイルにも、岸から順に作れるように）。経路も同じで、施設のない水上タイルから施設のない水上タイルへは進めない（`CvUnit::isUnbuiltWaterStep`。`pathValid` が見る）。
- AI の労働者（自動化した労働者も）は、都市圏の水上タイルの作業も候補にする（2026-12-25。`CvUnitAI::AI_plotValid` は同じ陸塊のタイルしか候補にしなかったので、水上の施設を作らず、施設の上に立つと陸の仕事を見つけられなかった。`AI_isPassableWaterValid`）。水上に立つ AI の労働者は、偉人の任務で消費しない（`AI_workerSacrifice`）。
- 略奪されると、上の陸上ユニットは近くの陸へ移る（`verifyUnitValidPlot`）。
- タイルは水のままなので、船も通れる

### `ImprovementInfo/bRequiresLake`

- ファイル: `CIV4ImprovementInfos.xml`
- 2026-12-25。湖のタイルだけに作れる（`CvPlot::isLake`。`CvPlot::canHaveImprovement` で調べる）。湖と海の沿岸は同じ地形（`TERRAIN_COAST`）なので、`TerrainMakesValids` では分けられない。
- `bWater` 1 と、`TerrainMakesValids` の `TERRAIN_COAST` もいっしょに書く。陸上ユニットが上を歩けるようにするなら `bMakesPassable` も書く。
- 資源があるタイル（`BonusTypeStructs`）でも、湖でなければ作れない。
- 説明文は `TXT_KEY_IMPROVEMENT_REQUIRES_LAKE`。キャッシュの `uiFlag` 18。Python は `CvImprovementInfo.isRequiresLake()`

### `ImprovementInfo/iUniqueChance`、`PrereqOrTraits`、`bImpassable`

- ファイル: `CIV4ImprovementInfos.xml`
- 世界に 1 つだけの名所（FFH2 の旧所名跡、Civ5 の自然遺産）。
- `iUniqueChance` は地図の生成時に 1 つ置かれる確率 %（100 なら必ず）。
- FFH2 の `bUnique` は全施設で共通の確率だが、施設ごとに書ける形にした。
- `PrereqOrTraits`（2026-11-29）: どれかの志向を持つ文明・指導者がゲームにいるときだけ置く（資源の `PrereqOrTraits` と同じ判定 `CvGame::isTraitListInGame`。地図は文明より先に作られるので、プレイヤーの枠の文明と指導者で調べる。ランダムの枠は「いる」とみなす）。確率の判定のあとで調べるので、ほかの施設の地図の乱数は変わらない。検証用の名所が検証用文明のいないゲーム（better_trait_mod など）に出ないようにするため。キャッシュの `uiFlag` 8
- 配置は `CvMapGenerator::addUniqueImprovements`（`addGoodies` の直後なので再生成にも効く。シナリオの地図は通らない）。
- 候補は資源と施設がなく、隣接タイルにも施設がなく、`canHaveImprovement` が通るタイルで、そこからランダムに選ぶ。
- 置くと地形の特徴を消す。
- 地図には名前の看板を立てる（`CvEventManager.onImprovementBuilt` の `CyEngine().addSign`。FFH2 と同じで、`addLandmark` は日本語が化ける）。
- 山岳に置くなら `TerrainMakesValids` に `TERRAIN_PEAK`。
- 略奪や上書きを防ぐには BtS の `bPermanent` も書く。
- 都市は建てられない（`canFound`）。
- `bImpassable` はそのタイルを通れなくする（`CvPlot::isImpassable`。都市圏にあれば働ける）。
- タイルの産出は `YieldChanges`。
- 説明文は `TXT_KEY_IMPROVEMENT_UNIQUE`・`TXT_KEY_IMPROVEMENT_IMPASSABLE`

### `BuildInfo/PrereqOrTraits`・`ReplacedBuild`・`UnitsFromBuild`、`ImprovementInfo/ReplacedImprovement`

- ファイル: `CIV4BuildInfos.xml` / `CIV4ImprovementInfos.xml`
- 固有の施設（道路などの作業も同じ）。
- **新規**: 施設と作業を足し、作業に `PrereqOrTraits`（どれか 1 つの志向を持つプレイヤーだけ作業できる。`CvPlayer::canBuildByTraits`）を書く。
- **置換**: さらに作業に `ReplacedBuild`（例: `BUILD_FARM`）を書くと、その志向を持つプレイヤーには元の作業が出なくなる。
- 志向のない `ReplacedBuild` は全員の作業を置き換える。
- 先行スタートの施設の一覧にも、持っている作業の施設だけが出る（2026-12-28。`CvPlayer::canBuildImprovementByTraits`。`DisableTraits` と置換された元の施設も出ない）。
- 置き換える作業の前提技術が元より遅くても、元の作業は志向を持つ時点で消える（固有ユニットと同じ考え方）。
- `ReplacedBuild` と `UnitsFromBuild` は**そのファイルで先に書かれた作業**だけを書ける。
- `UnitsFromBuild`（例: `BUILD_FARM`）: その作業ができるユニットは、この作業もできる（`CvUnitInfo::read`。`ReplacedBuild` も同じ）。
- 労働者などの `Builds` を書き換えなくてよい。
- `ReplacedImprovement`（施設の側）: 元の施設への、社会制度と志向の `ImprovementYieldChanges`、建物の `ImprovementFreeSpecialists` を受ける（`CvPlot::calculateImprovementYieldChange`、`CvCity::getImprovementFreeSpecialists`）。
- イベントの `ImprovementsRequired` と建物の `CityPrereqs/OrImprovements` では元の施設として数える（`CvPlot::isImprovementOrReplacing`）。
- 施設自身の数値は引き継がないので、元の施設の項目を複製して書く（`TechYieldChanges` も施設の項目なので複製する）。
- 1 段だけで、連鎖はしない。
- **作業と施設の置換は別のタグ**（作業の置換だけ書くと元の施設の社会制度の効果は受けない）。
- すでにあるタイルはそのまま: 元の施設は残り（作業で上書きできる）、固有の施設を占領した相手も使える（作り直しはできない）。
- 志向を得た・失ったときも同じ。
- AI は `canBuild` で判定するので、作業できるものから選ぶ。
- 説明文: 志向に `TXT_KEY_TRAIT_UNIQUE_IMPROVEMENT` / `_REPLACES`、施設に `TXT_KEY_IMPROVEMENT_REPLACES` と前提の志向。
- ゲーム中の説明文（ユニット、技術、タイルの資源）と技術ツリーは、操作中のプレイヤーの作業だけを出す。
- 技術ツリーは志向の組み合わせが変わると開いたときに作り直す（`CvTechChooser.getTraitKey`）。
- キャッシュの形式: `CvImprovementInfo` `uiFlag=2`（`CvBuildInfo` にストリーム版はない）。
- Python は `CyPlayer.canBuildByTraits(iBuild)`、`CvBuildInfo.getNumPrereqOrTraits()` / `getPrereqOrTraits(i)` / `getReplacedBuild()` / `getUnitsFromBuild()`、`CvImprovementInfo.getReplacedImprovement()`

### `BuildInfo/RiverEdge`・`RiverFeature`・`iMaxPlotRiverEdges`

- ファイル: `CIV4BuildInfos.xml`
- 川（運河）を掘る作業。完成すると、労働者のいるタイルの `RiverEdge` の辺（`DIRECTION_NORTH`・`_EAST`・`_SOUTH`・`_WEST`）に川ができる（`CvPlot::digRiver`）。施設ではないので、農地などと両立する。
- 作業できる条件（`CvPlot::canDigRiver`。満たさない作業はボタンを出さない。前提技術がまだなら、ほかの作業と同じく灰色で出る）:
  - 辺の両側が陸のタイルで、まだ川がない
  - 両側とも作業するプレイヤーのチームの領土
  - 辺の両端（角）のどちらかが、既存の川の辺か湖に接している（海は数えない）
  - `iMaxPlotRiverEdges`（0 は制限なし）: 掘ったあとに、両側のどちらのタイルも川の辺がこの数を超えない（自然の川も数える）。3 にすると、どのタイルも 1 辺は渡河なしで攻められる（都市を堀で囲めない。空き地を囲んでから都市を建てることもできない）。もともと自然の川で囲まれたタイルはそのまま
- 流れの向き: 湖のある角、なければ川が流れ出る（か海に達する）角、なければ川のある角に向かう。両端とも同じなら北か西の角。
- `RiverFeature`（例: `FEATURE_FLOOD_PLAINS`）: 辺の両側のタイルのうち、そのチームの領土で、地形の特徴がなく、その特徴を置ける（`canHaveFeature`。氾濫原なら平地の砂漠）タイルに置く。施設が両立しなくなるタイルには置かない。
- 掘ったあと: 灌漑（`CvMap::updateIrrigated`）、近くの都市の真水の健康、交易網（`CvGame::updatePlotGroups`）を更新する。渡河の攻撃の不利、川の商業、川を上る船（`Movement/bRiverNavigation`）も自然の川と同じ。
- 4 方向は 4 つの作業として書く。労働者に持たせるには `UnitsFromBuild`（例: `BUILD_ROAD`）、使える文明を絞るには `PrereqOrTraits` を使う。
- ボタンの説明に「この辺に川を掘る」と `RiverFeature` の行を足した（`CvDLLWidgetData`。`TXT_KEY_ACTION_DIG_RIVER`・`_FEATURE`）。
- 志向の説明文は「固有の施設」ではなく、4 方向をまとめて「（技術）で、労働者が自国の領土で川を掘れる（川か湖から）」の 1 行（`CvGameTextMgrTrait.cpp`。`TXT_KEY_TRAIT_DIG_RIVER`・`_TECH`）。
- 作業の進み具合は辺ごとに 1 つ: 南・東の辺の作業は、隣のタイルの北・西の作業として保存する（`CvPlot::getRiverEdgeOtherBuild`。`RiverEdge` が反対向きで、`RiverFeature`・`iMaxPlotRiverEdges`・`iTime`・`PrereqTech` が同じ作業）。両側の労働者の作業が合算され、残りターン数にも両側の労働者が入る。強制労働もそのまま効く。既存のセーブで南・東の作業が途中だった分は 0 に戻る
- AI の労働者は都市の改善のあと、道より前に掘る（`CvUnitAI::AI_digRiverTerritory`）。価値は辺の両側の都市圏のタイルで、`RiverFeature` が置かれる（川があるものとして `canHaveFeature`）、真水で農場を作れるようになる平地、真水を得る都市、川の産出（重みは食料 3・生産 2・商業 1、働いているタイルは 2 倍）。川の商業だけの辺は掘らない。掘ると新しく掘れるようになる辺の価値の半分も足す（湖から伸ばす）
- キャッシュ: `CvBuildInfo` にストリーム版はない。
- Python は `CvBuildInfo.getRiverEdge()` / `getRiverFeature()` / `getMaxPlotRiverEdges()`、`CyPlot.isRiverEdge(iDirection)`

### `BuildInfo/DisableTraits`

- ファイル: `CIV4BuildInfos.xml`
- 2026-12-08（遊牧民の文明の「小屋・保安林を作れない」）。
- `<TraitType>` を何個でも書ける。どれかの志向を持つプレイヤーは、その作業をできない（`CvPlayer::canBuildByTraits`。`PrereqOrTraits` の後に判定）。
- 志向を得た・失ったときもそのつど判定する。すでにあるタイルの施設は残り、使える（征服した都市の小屋は育つ）。
- AI は `canBuild` で判定するので、できる作業から選ぶ。技術ツリーと技術の説明（その技術でできる作業）にも出なくなる。
- 説明文: 志向に `TXT_KEY_TRAIT_DISABLED_BUILDS`（「作れない施設: 小屋, 保安林」。作業の一覧から作る）、施設に `TXT_KEY_BUILD_DISABLE_TRAITS`（「次の志向を持つと作れない: 検証用志向（遊牧）」）。
- 志向は作業より先に読み込まれるので `read` で番号に変える。`CvBuildInfo` にストリーム版はない。
- Python は `CvBuildInfo.getNumDisableTraits()` / `getDisableTraits(i)`

### `ImprovementInfo/Transform`（`iTurns`・`NewImprovementType`・`bAbsorbBonus`・`PlotChanges`・`TerrainChanges`・`FeatureChanges`）

- ファイル: `CIV4ImprovementInfos.xml`
- 2026-12-08（遊牧民の文明の「荒廃」のために作った。土地を良くする施設にも使える）。
- 子のタグを `<Transform>` のノードにまとめて書く。`iTurns` と `NewImprovementType` は必須。
- 市民がそのタイルで働いたターン数の合計が `iTurns` に達すると、施設が変化する。
- 数えるのは働いたターンだけで、入れ替えても戻らない。施設が変わる（建て替え・略奪・変化）と 0 に戻る。
- 数えるのは `CvCity::doTurn` の働いているタイルの処理（小屋の成長と同じ所。暴動中は数えない）。
- `iTurns` はゲーム速度で伸び縮みする（小屋の成長と同じ `GameSpeedInfo` の `iImprovementPercent`、最低 1。`CvGame::getImprovementTransformTurns`）。
- 変化すると、書いたものがこの順に起きる:
  1. `bAbsorbBonus`: 施設が交易網に出している資源（見えていて陳腐化しておらず、交易の技術があり、施設がその資源を改善する）は地図から消え、そのタイルで働いていた都市が吸収する。
  2. `PlotChanges`（`PlotChange` の `PlotType` → `NewPlotType`）: 平地・丘陵が変わる。値は `PLOT_LAND`（平地）・`PLOT_HILLS`（丘陵）・`PLOT_PEAK`（山岳。変化前だけ）。水や山岳にはできない（ユニットを動かさなくてよいように）。
  3. `TerrainChanges`（`TerrainChange` の `TerrainType` → `NewTerrainType`）: 地形が変わる。陸の地形だけ（水と、丘陵・山岳の見た目用の地形は書けない）。
  4. 変わった土地に置けない森など（平原のジャングル、丘陵の氾濫原など）はなくなる。
  5. `FeatureChanges`（`FeatureChange` の `FeatureType` → `NewFeatureType`）: 森などが変わる。`NewFeatureType` が `NONE` ならなくなり、`FeatureType` が `NONE` なら森などのない土地に置く。置けないものは置かず、元のものを残す。
  6. `NewImprovementType`: 施設がこれになる。`NONE` ならなくなり、同じ施設なら残って 0 から数え直す（ループ）。変わった土地に作れない施設（`canHaveImprovement`。例: 森がなくなった製材所）はなくなる。作業の前提の志向や技術は見ない。
- 3 つの一覧は、それぞれ最初に合った組だけを使う（1 回の変化で 1 段階。草原 → 平原 → 砂漠なら 2 回で砂漠）。変化前と変化後が同じ組は読み飛ばす。名前の誤りは「XML Error」のメッセージボックス。
- `NewImprovementType` は同じファイルの後ろの施設も書けるよう、`readPass2` で読む。
- 吸収した資源（`CvCity::getAbsorbedBonus`）は都市の無償の資源（建物の `FreeBonus` と同じ `getFreeBonus`）に数える。
  - 都市の交易網で使え、交易にも出せる。
  - 都市の移動（`RelocateDirection`）で一緒に動く。
  - 占領・譲渡された都市では新しい持ち主が引き継ぐ（`CvPlayer::acquireCity`）。破壊されると失われる。
  - 都市のマウスオーバーに「吸収した資源: 小麦, 金 x2」（`TXT_KEY_CITY_BAR_ABSORBED_BONUSES`）。
- 施設の性質なので、ほかの文明がそのタイルで働いても変化する。
- 持ち主にメッセージ（何かが変わったときだけ）: 吸収したら「○○が焦畑から小麦を吸収しました。」（`TXT_KEY_MISC_IMPROVEMENT_TRANSFORM_ABSORB`）、そうでなければ「○○がなくなりました。」（`_REMOVED`）・「○○が△△に変わりました。」（`_CHANGED`）・「○○の土地が変わりました。」（`_LAND`）。
- タイルの説明に「(変化まで 3 ターン)」（`TXT_KEY_PLOT_IMP_TRANSFORM`）。
- 施設の説明に「市民が 10 ターン働くと変化する」（`TXT_KEY_IMPROVEMENT_TRANSFORM`）と、起きることを 1 つ 1 行。ゲームの前は XML の値、ゲーム中はゲーム速度で変えた値。
  - 吸収: `_ABSORB_BONUS`
  - 組ごとに「変化すると、草原が平原になる」（`_CHANGE`）・「森がなくなる」（`_REMOVE`）・「森などのない土地に森ができる」（`_ADD`）。平地・丘陵・山岳の名前は `TXT_KEY_TRANSFORM_PLOT_LAND`・`_HILLS`・`_PEAK`
  - 施設: 「施設はなくなる」（`_REMOVE_SELF`）・「施設は残り、また同じだけ働くと変化する」（`_REPEAT`）・「施設は△△になる」（`_NEW_IMPROVEMENT`）
- AI は変化を考えずに働き、施設を建て直す（自動で起きるので AI も使える。都市の移動の AI はタイルの産出で場所を選ぶので、荒れた土地から離れる）。
- セーブ: `CvPlot`（`uiFlag` 1）に働いたターン数、`CvCity`（`uiFlag` 10）に吸収した資源。キャッシュ: `CvImprovementInfo` の `uiFlag` 9。
- Python: `CvImprovementInfo.getTransformTurns()`・`getTransformImprovement()`（-1 は `NONE`）・`isTransformAbsorbBonus()`・`getNumTransformPlotChanges()` / `getTransformPlotChangeFrom(i)` / `getTransformPlotChangeTo(i)`（`Terrain`・`Feature` も同じ形。森などの -1 は `NONE`）、`CyGame.getImprovementTransformTurns(eImprovement)`、`CyPlot.getTransformProgress()`・`getTransformTurnsLeft()`、`CyCity.getAbsorbedBonus(eBonus)`
