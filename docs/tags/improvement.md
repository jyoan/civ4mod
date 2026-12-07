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

### `ImprovementInfo/bMakesPassable`、`iPassageMoveCost`

- ファイル: `CIV4ImprovementInfos.xml`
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
- 作る前の水上タイルには、作れる労働者が**陸から**だけ入れる（海を歩けないように）。
- 略奪されると、上の陸上ユニットは近くの陸へ移る（`verifyUnitValidPlot`）。
- タイルは水のままなので、船も通れる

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
