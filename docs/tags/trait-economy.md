# 志向のタグ（経済）

産出・商業・幸福・健康・偉人・黄金時代・交易路。

## `TraitInfo/iFreeExperience`、`iMilitaryProductionModifier`、`iImprovementUpgradeRateModifier`、`iDistanceMaintenanceModifier`、`iNumCitiesMaintenanceModifier`、`iWarWearinessModifier`、`iFreeSpecialist`、`iTradeRoutes`、`iExpInBorderModifier`

- ファイル: `CIV4TraitInfos.xml`
- 社会制度の同名タグと同じ効果（新ユニットの経験値、軍事ユニット生産 %、小屋などの成長速度 %、距離／都市数による維持費 %、厭戦感情 %、全都市の無償の専門家、全都市の交易路、国境内の戦闘経験値 %）。
- 文明全体に 1 回だけ適用。
- `iFreeExperience` は社会制度と同じく**都市で生産したユニットだけ**に付く（ゲーム開始時に配られるユニットには付かない）

## `TraitInfo/iNonMilitaryProductionModifier`

- ファイル: `CIV4TraitInfos.xml`（`iMilitaryProductionModifier` の次）
- 2026-12-23。軍事ユニットでないユニット（`UnitInfo/bMilitaryProduction` が 0）の生産に %。`iMilitaryProductionModifier` の反対側。
- 対象（BtS のユニット）: 開拓者・労働者（固有の労働者も）・宣教師・企業の重役・スパイ。偉人と動物も 0 だが、生産しないので関係ない。
- 対象外: 作業船・斥候・探検家（BtS では `bMilitaryProduction` が 1 なので、`iMilitaryProductionModifier` のほう）。
- 開拓者・労働者の生産のうち、食料から回る分（`bFood`）には掛からない（BtS の生産の % と同じ）。
- 志向の合計を、そのつど `CvPlayer::getProductionModifier(UnitTypes)` で足す。セーブデータは変わらず、既存のセーブでもすぐに効く。
- AI には専用のコードはない（生産にかかるターン数の見積もりに入る）。
- 説明文 `TXT_KEY_TRAIT_NON_MILITARY_PRODUCTION`。生産の内訳は `TXT_KEY_MISC_HELP_PROD_NON_MILITARY`（`CvGameTextMgr::setNonMilitaryProductionHelp`）。
- Python: `CvTraitInfo.getNonMilitaryProductionModifier()`。`CyCity.getUnitProductionModifier(iUnit)` の値にも入る。
- 検証: `TRAIT_TEST_CIVILIAN`

## `TraitInfo/YieldModifiers`、`SpecialistExtraCommerces`

- ファイル: `CIV4TraitInfos.xml`
- 社会制度の同名タグと同じ効果（全都市の産出 %、専門家 1 人あたりの商業）。
- `<iYield>` は食料・生産・商業、`<iCommerce>` は金・研究・文化・諜報の順。
- 文明全体に 1 回だけ適用
- 首都の産出 %・商業 %（`CapitalYieldModifiers`・`CapitalCommerceModifiers`）は v2 で `CityEffects` に替え、v3 で削除した（`trait-cities.md`）

## `TraitInfo/SpecialistYieldChanges`、`SpecialistCommerceChanges`

- ファイル: `CIV4TraitInfos.xml`
- 専門家の**種類ごと**の産出・商業（三国志 Mod（The History of Three Kingdoms）の曹操の志向と同じ名前。`SpecialistExtraCommerces` は全専門家で共通）。
- `SpecialistYieldChanges` は建物の同名タグと同じ書式（`<SpecialistYieldChange>` が `SpecialistType` + `<YieldChanges>`）、`SpecialistCommerceChanges` は `<SpecialistCommerceChange>` が `SpecialistType` + `<CommerceChanges>`（金・研究・文化・諜報の順）。
- その種類の専門家と、都市に定住した偉人（無償の専門家。`getFreeSpecialistCount`）1 人につき足す。
- 産出は BtS の `CvPlayer::changeSpecialistExtraYield`（建物と同じ。セーブに入る）、商業はこの Mod の `CvPlayer::changeSpecialistTypeExtraCommerce`（種類 × 商業の配列。セーブに入る。`CvPlayer` の `uiFlag` 8）に、志向を得たとき・失ったとき（`processTrait`）に足し引きする。
- そのため既存のセーブには、ゲーム開始時からの志向の分が入らない（新しいゲームで確かめる）。
- 都市は基本の商業に足す（`CvCity::getSpecialistTypeExtraCommerce`。都市画面の商業の内訳と AI の見積もりにも足した）。
- 専門家の説明・AI の評価は `CvPlayer::specialistCommerce` に足した値を使う。
- 説明文は「科学者: +1[ICON_FOOD]」「科学者: +2[ICON_GOLD]」のように専門家ごとに 1 行（産出と商業は別の行）。
- Python は `CvTraitInfo.getSpecialistYieldChange(iSpecialist, iYield)` / `getSpecialistCommerceChange(iSpecialist, iCommerce)`、`CyPlayer.getSpecialistTypeExtraCommerce(eSpecialist, eCommerce)`

## `TraitInfo/TerrainYieldChanges`、`FeatureEffects/YieldChangeList`

- ファイル: `CIV4TraitInfos.xml`
- FFH2 の文明の同名タグと同じ書式（`<TerrainYieldChange>` / `<FeatureYieldChange>` が `TerrainType` / `FeatureType` + `<Yields>`（`<iYield>` は食料・生産・商業の順））。
- その文明の領土の、その地形・地形の特徴のタイルの産出に加算する（`CvPlot::calculateTraitYieldChange`。`calculateYield` で施設・道路と同じ段階に足すので、金融志向の閾値や黄金時代の判定にも効く）。
- 地形と特徴は重なる。
- **`TERRAIN_HILL` / `TERRAIN_PEAK` は丘陵・山岳のタイル**を指す（どちらも `bGraphicalOnly` で、タイルの地形としては使われないため。丘陵のタイルは元の地形の分と丘陵の分の両方）。
- 通行できないタイル（山岳・氷河）は BtS では産出 0 なので、山岳の分と、通行できなくしている特徴（氷河）の分だけが効き、下の地形の分は効かない。
- 産出があれば `CvCity::canWork` を通るので、**山岳・氷河も都市で働かせられる**。
- `CvPlayer::getTraitTerrainYieldChange()` / `getTraitFeatureYieldChange()` がそのつど合計するのでセーブデータは変わらないが、タイルの産出の値はセーブに保存されているので、既存のセーブではタイルが計算し直されるまで反映されない。
- 説明文は社会制度の `TXT_KEY_CIVIC_IMPROVEMENT_YIELD_CHANGE`（「次のものより[生産]+1: 雪原、ツンドラ」）を流用し、地形と特徴を産出ごとに 1 行にまとめる
- AI: 労働者が造る施設の評価（`CvCityAI::AI_bestPlotBuild`）では、志向の産出を、施設を造っても残るものとして数える（`CvCityAI::AI_lastingYieldChange`。2026-12-29。川・湖・資源の産出と、施設・建造物が隣や特徴に与える産出も同じ）。BtS の評価は「自然の産出 + 施設」を今の産出（志向の分も入る）と比べるので、志向の分だけ施設が損に見え、増加が施設の得と同じか大きいタイル（湖、川に 3 辺以上囲まれたタイル）には何も造らなかった

## `TraitInfo/TerrainYieldChangesPerEra`

- ファイル: `CIV4TraitInfos.xml`
- 時代が 1 つ進むごとの地形の産出（2026-11-19。インカの山岳の商業の案）。
- `TerrainYieldChanges` と同じ書式（`<TerrainYieldChangePerEra>` が `TerrainType` + `<Yields>`）で、値 × そのプレイヤーの今の時代（古代 0、古典 1 …）を同じタイルに足す（`CvPlot::calculateTraitYieldChange`。`TERRAIN_HILL` / `TERRAIN_PEAK` の扱いも同じ）。
- 時代が変わると領土のタイルの産出を計算し直す（`CvPlayer::setCurrentEra`）。
- 説明文は別の行（`TXT_KEY_TRAIT_YIELD_CHANGE_PER_ERA`「時代が 1 つ進むごとに、次のものより[商業]+1: 山岳」）。
- Python は `CvTraitInfo.getTerrainYieldChangePerEra(iTerrain, iYield)`

## `TraitInfo/ImprovementYieldChanges`、`RiverPlotYieldChanges`

- ファイル: `CIV4TraitInfos.xml`
- 社会制度の `ImprovementYieldChanges`（`ImprovementType` + `ImprovementYields`）、建物の `RiverPlotYieldChanges`（`<iYield>` の並び）と同じ名前・書式。
- 施設の分は `CvPlot::calculateImprovementYieldChange` で施設の持ち主の志向から足す（作業の説明「この施設で +○」にも反映される）。
- 川の分は `calculateTraitYieldChange` で、建物と同じく川沿いの通行できるタイルに足す。
- そのつど合計（`CvPlayer::getTraitImprovementYieldChange()` / `getTraitRiverPlotYieldChange()`）。
- 説明文は施設を地形・特徴と同じ行にまとめ、川は建物の `TXT_KEY_BUILDING_RIVER_PLOTS`（「河川スクエア: +1[食料]」）。
- **施設の XML は志向より後に読み込まれる**ので、`read()` では種類を文字列のまま持ち、施設の読み込み直後に `CvXMLLoadUtility::LoadPreMenuGlobals` から呼ぶ `CvTraitInfo::readPass3()` で番号に変える（名前の誤りは XML Error のメッセージで知らせる）

## `TraitInfo/Water/RiverEdgeYieldPercents`

- ファイル: `CIV4TraitInfos.xml`
- タイルの辺のうち川が流れている本数（0〜4。`CvPlot::getRiverEdgeCount`: 東西南北の 4 方向の川の渡り `isRiverCrossing`。陸のタイルどうしの辺だけ）に応じた産出（`<iYield>` は食料・生産・商業の順）。
- 値は川の辺 1 本につき産出の ○%で、本数を掛けて 100 で割り、切り捨てる（100 なら 1 本につき +1、34 なら 3 本で +1、50 なら 2 本で +1）。
- その文明の領土の、川沿いの通行できるタイルに足す（`RiverPlotYieldChanges` と同じ条件と段階。`CvPlot::calculateTraitYieldChange`）。
- そのつど合計（`CvPlayer::getTraitRiverEdgeYieldPercent`）。
- 志向が変わると `updateTraitDependents` が領土のタイルの産出を計算し直す。
- 説明文は本数ごとの値（`TXT_KEY_TRAIT_RIVER_EDGE_YIELD`「川の流れる辺が1・2・3・4本のタイル: 0・0・+1・+1[食料]」）。
- Python は `CyPlot.getRiverEdgeCount()`、`CyPlayer.getTraitRiverEdgeYieldPercent(eYield)`、`CvTraitInfo.getRiverEdgeYieldPercent(i)`

## `TraitInfo/Water/LakeYieldChanges`

- ファイル: `CIV4TraitInfos.xml`
- 自国の領土の湖のタイルの産出に加算（`<iYield>` は食料・生産・商業の順。東方叙事詩の特定の志向の直書きを汎用のタグにしたもの）。
- `CvPlot::calculateTraitYieldChange` で足す。
- 湖は BtS の `CvPlot::isLake`（小さな水域。`LAKE_MAX_AREA_SIZE` 以下）。
- そのつど合計（`CvPlayer::getTraitLakePlotYieldChange()`）。
- 説明文は `TXT_KEY_TRAIT_LAKE_PLOTS`（「湖スクエア: +1[生産]」）

## `TraitInfo/Water/LakeYieldChangesPerEra`

- ファイル: `CIV4TraitInfos.xml`
- 時代が 1 つ進むごとの湖のタイルの産出（2026-11-19。アステカの案）。
- `Water/LakeYieldChanges` と同じ書式で、値 × 今の時代を足す（`TerrainYieldChangesPerEra` と同じく、時代が変わると領土の産出を計算し直す）。
- 説明文「時代が 1 つ進むごとに湖スクエア: +1[商業]」（`TXT_KEY_TRAIT_LAKE_PLOTS_PER_ERA`）。
- Python は `CvTraitInfo.getLakePlotYieldChangePerEra(iYield)`

## `TraitInfo/Water/LongAqueduct`

- ファイル: `CIV4TraitInfos.xml`。グラフィックの設定は `Assets/XML/Misc/CIV4DetailManager.xml`（BtS のコピー）
- 2026-12-10。都市の水道橋が、離れた水源まで届く。書式:

```xml
<Water>
	<LongAqueduct>
		<BuildingClassType>BUILDINGCLASS_AQUEDUCT</BuildingClassType>
		<iRange>4</iRange>
		<bFreshWater>1</bFreshWater>
		<iHealthPerPlot>1</iHealthPerPlot>
		<PlotYieldChanges>
			<iYield>0</iYield>
			<iYield>0</iYield>
			<iYield>1</iYield>
		</PlotYieldChanges>
	</LongAqueduct>
</Water>
```

- `BuildingClassType`: この種類の建物が都市にあって、陳腐化していない間だけ効く。グラフィックが出るのは BtS の水道橋だけなので、ほかの建物にすると絵は付かない。
- `iRange`: 水源を探す距離（`plotDistance`）。**最大 4**（`MAX_LONG_AQUEDUCT_RANGE`。それより大きい値は 4 になる）。
- 水源は範囲の中で**一番遠い**山岳・湖・オアシス（`bAddsFreshWater` の地形の特徴）。同じ距離なら、まっすぐなほう。間に海（湖でない水域）があるものは選ばない。
- 範囲に山岳・湖・オアシスがなければ、**隣の丘陵**を長さ 1 の水源にする（衛生 1 タイル分と、丘陵のタイルの産出。2026-12-10 のユーザーの要望）。2 タイル以上離れた丘陵は水源にならない。隣の丘陵もなければ何も起きない。
- 「水道」は、都市と水源を結ぶ直線のタイル（両端を除く）。隣の水源なら水道のタイルはなく、淡水も増えない。
- `bFreshWater`: 水道のタイルとその隣のタイルが淡水になる（`CvPlot::isFreshWater`）。農場、灌漑、都市の淡水の衛生、`CityCondition/bFreshWater` に効く。**長さ 2 以上なら都市自身も水道の隣なので、淡水の衛生も付く**。タイルの持ち主は問わない（他国の農場にも効く）。
- `iHealthPerPlot`: 水源までの距離 1 タイルにつき、都市の衛生（長さ 1〜4）。マイナスも書ける。
- `PlotYieldChanges`: 自分の都市の水道が通る自国のタイルと、終点の水源のタイルの産出（丘陵・湖・オアシス）。水道が何本通っても 1 回。通行できないタイル（山岳）には付かない。
- 複数の志向にあるときは、`iRange` は最大、衛生と産出は合計、`bFreshWater` はどれか 1 つ。
- 処理は `CvAqueduct.cpp`。都市が水源の座標を、タイルが通る水道の数（終点も含む。淡水の数は終点を含まない）を保存する（`CvCity` の `uiFlag` 11、`CvPlot` の `uiFlag` 2）。`CvCity::updateAqueduct` が、建物の増減・志向の増減・都市の移動・毎ターンの都市の処理（地形が変わったとき）で引き直す。
- レンズ: 志向を持つプレイヤーが開拓者を選ぶと、マウスの下のタイルに都市を建てたときの水道（水色）と水源（的）が出る。隣の丘陵もなければ、短い水道橋の向きを灰色の枠で示す（効果はない）。自分の都市を選んだときも出る。探索していないタイルは数えないので、未探索の水源があれば、建てた後の水道と違うことがある。タイルの説明にも水源までの距離が出る。
- AI: 都市の場所の評価（距離 1 タイルにつき +30。`CvPlayerAI::AI_foundValue`）と、水道橋の評価（衛生の見込み。`CvCityAI::AI_buildingValue`）に入る。
- グラフィック: exe は `CvPlot::getAqueductSourceWeight` が 0 でないタイルへ水道橋を描くが、どの都市のための質問かを渡さない。質問の順番（都市ごとに x・y の昇順）から都市を割り出し、その都市の水源だけに重みを返す。順番は `AQUEDUCT_PLOT_SEARCH_DIST` で決まるので、**`MAX_LONG_AQUEDUCT_RANGE` と同じ数にする**。
- `CIV4DetailManager.xml` の変更は全文明に効く: `AQUEDUCT_SOURCE_MAX_DIST` 256 → 1100、`AQUEDUCT_PLOT_SEARCH_DIST` 2 → 4、`AQUEDUCT_SPLIT_NOISE_NORMAL`（曲がり方）を小さくした。志向のない都市は、今までどおり隣のタイルへの短い水道橋。
- 説明文は `TXT_KEY_TRAIT_LONG_AQUEDUCT` と `_HEALTH`・`_FRESH_WATER`・`_PLOTS`。都市の衛生の内訳は `TXT_KEY_MISC_GOOD_HEALTH_FROM_AQUEDUCT`（「水道の長さ（志向）による」）。
- Python は `CvTraitInfo.getLongAqueductRange()`・`getLongAqueductBuildingClass()`・`getLongAqueductHealthPerPlot()`・`isLongAqueductFreshWater()`・`getLongAqueductPlotYieldChange(iYield)`、`CyCity.getAqueductLength()`、`CyPlot.isAqueduct()`

## `TraitInfo/GoldInterest`

- ファイル: `CIV4TraitInfos.xml`
- `<GoldInterest>` に `iPercent`（必須）と `iMax`（省略可）を書く。
- 2026-11-21 に親タグにまとめた。
- 国庫の利子（ex 氏の CivGoldEmpires の提携志向「国庫の 3%（最大 25）」）。
- 毎ターン、国庫（その時点の資金）の ○%（切り捨て）を得る。
- `iMax` は 1 ターンの上限（省略・-1・0 で上限なし）。
- 複数の志向があれば志向ごとに計算して足す。
- 国庫が 0 以下なら 0。
- `CvPlayer::calculateGoldRate` に足す（`CvPlayer::getGoldInterest()`）ので、ターンの資金の処理（`doGold`）、画面上部の 1 ターンの資金、AI の資金の見積もりに含まれる。
- 財務担当相（`Screens\CvFinanceAdvisor.py`。Warlords(J) のコピー）の収入に「利子」の行（`TXT_KEY_FINANCIAL_ADVISOR_INTEREST`）を足した。
- 説明文は `TXT_KEY_TRAIT_GOLD_INTEREST_MAX`（「毎ターン国庫の3%の[金]を得る（最大25）」）/ `TXT_KEY_TRAIT_GOLD_INTEREST`

## `TraitInfo/iDebtTurns`

- ファイル: `CIV4TraitInfos.xml`（`GoldInterest` の次）
- 2026-12-23。借金。ターンの終わりの赤字で国庫がマイナスになっても、限度額まではストライキにならない。
- 値は「支出の何ターン分か」。限度額 = 毎ターンの支出（`CvPlayer::calculateInflatedCosts`。都市・ユニット・社会制度の維持費とインフレ）× ターン数（`CvPlayer::getDebtLimit`）。税率では変わらず、国の大きさと時代で増える。
- 複数の志向の値は足す。利子はない。社会制度のタグは作らない（社会制度の `FreeTraits` で志向を付ければ変えられる）。
- 限度額を超えたら、国庫は −限度額で止まり、BtS と同じストライキになる（2 ターン目から解散。`CvPlayer::doGold`）。借金は消えない。
- 支出が減って限度額が借金より小さくなったとき、無政府状態（支出 0）のときは、借金はそのまま残り、赤字のターンだけがストライキになる（`CvPlayer::getMinGold`）。
- 志向を失っても、借金は残る。`CvPlayer::m_bDebt`（借金中か）をセーブするので、BtS のように 0 に戻らない。返し終わると BtS の規則に戻る。
- 志向を一度も持たなければ BtS のまま（マイナスなら 0 に戻してストライキ）。
- 借りた分では買い物できない。BtS の「資金が足りるか」の判定のまま。金のかからないもの（人口の緊急生産・無料のアップグレード・無料の企業の拡大）は、マイナスでもできるように判定を直した（`CvCity::canHurry`・`canHurryUnit`・`canHurryBuilding`、`CvUnit::canUpgrade`・`canSpreadCorporation`）。
- 税率の自動調整（`CvPlayer::verifyGoldCommercePercent`）も、人間のプレイヤーでは −限度額までは働かない。
- AI には特別なことはしない。わざと借金をせず（税率の自動調整は 0 のまま）、赤字の間ストライキにならないだけ。
- 表示: 画面左上の金が赤で「-240/-300」（借金/限度額。`CvGameTextMgr::setGoldStr`。マイナスのときの BtS の書式は、最後の `SETCOLR` に渡す値がなく、後ろの文字の色がでたらめになるので、`ENDCOLR` に直した）、財務担当相の国庫の行に「（借金の限度額: 300）」（`CvFinanceAdvisor.py`、`TXT_KEY_FINANCIAL_ADVISOR_DEBT_LIMIT`）。
- イベントの大恐慌（全員の国庫の 1/4）は、借金を減らさない（`CvRandomEventInterface.py`）。
- 説明文: `TXT_KEY_TRAIT_DEBT`
- Python: `CvTraitInfo.getDebtTurns()`、`CyPlayer.getDebtLimit()`
- 検証: `TRAIT_TEST_DEBT`

## `TraitInfo/iStateReligionHappiness`、`iStateReligionHealth`

- ファイル: `CIV4TraitInfos.xml`
- `iStateReligionHappiness`: 社会制度の同名タグと同じ（国教の広まった都市の幸福。`CvPlayer::processTrait` で `changeStateReligionHappiness`。説明文は社会制度のキー `TXT_KEY_CIVIC_RELIGION_HAPPINESS`）。
- `iStateReligionHealth`: 国教の広まった都市の衛生（マイナスなら不衛生）。
- そのつど計算する（`CvCity::getStateReligionTraitHealth`、`goodHealth` / `badHealth`）。
- 衛生の内訳に「国教（志向）により」の行（`TXT_KEY_MISC_GOOD_HEALTH_FROM_STATE_RELIGION_TRAIT` / `TXT_KEY_MISC_HEALTH_FROM_STATE_RELIGION_TRAIT`）。
- 説明文は `TXT_KEY_TRAIT_STATE_RELIGION_HEALTH`

## `TraitInfo/GreatPeopleClassRateModifiers`

- ファイル: `CIV4TraitInfos.xml`
- 偉人の種類（ユニットクラス）ごとの偉人ポイント %。
- `<GreatPeopleClassRateModifier>` が `UnitClassType` + `iGreatPeopleRateModifier`。
- 都市の専門家・建物が出すその偉人のポイント（`getGreatPeopleUnitRate`）に % を掛けたもの（`CvCity::getGreatPeopleUnitRateWithTraits`）を、その偉人が出る確率の重み（`doGreatPeople` の `changeGreatPeopleUnitProgress`）と、都市の偉人ポイントの合計（`getGreatPeopleRate` に `getTraitGreatPeopleRateExtra` を足す）の両方に使う。
- 偉人ポイントの内訳に「専門家ごとの補正（志向）」の行（`TXT_KEY_MISC_HELP_GREATPEOPLE_TRAIT_CLASS`）。
- 説明文は `TXT_KEY_TRAIT_GREAT_PEOPLE_CLASS_RATE`

## `TraitInfo/SpecialBuildingProductionModifiers`

- ファイル: `CIV4TraitInfos.xml`
- 特殊建造物（`SPECIALBUILDING_TEMPLE` など）ごとの生産 %。
- `<SpecialBuildingProductionModifier>` が `SpecialBuildingType` + `iProductionModifier`。
- BtS の特殊建造物の `ProductionTraits`（宗教志向の寺院・大聖堂 +100% など）を志向の側に書くもの。
- `CvPlayer::getProductionModifier(BuildingTypes)` で `ProductionTraits` と一緒に足し、生産の内訳と志向の説明文も同じ行に出る（「生産速度 2 倍」など）。
- 特殊建造物は志向より後に読み込まれるので `readPass3` で番号に変える

## `TraitInfo/iGoldenAgeModifier`、`GoldenAge/iGreatPeopleRateModifier`、`iCapitalBuildingProductionModifier`、`iPillageGoldModifier`、`Conquest/iGoldModifier`

- ファイル: `CIV4TraitInfos.xml`
- Civ5 の文明の能力（ペルシャ・ブラジル・ローマ・ソンガイ）。
- `iGoldenAgeModifier`: 黄金時代の期間 ○%（建物の同名タグと同じ。`CvPlayer::init` で 1 回だけ適用するので、既存のセーブには効かない。説明文は建物の `TXT_KEY_BUILDING_GOLDENAGE_MOD`）。
- `GoldenAge/iGreatPeopleRateModifier`: 黄金時代の間、全都市の偉人ポイント ○%（BtS の黄金時代の +100% に足す。`CvCity::getGreatPeopleRateModifier`。偉人ポイントの内訳では「黄金時代のため」の行に含める）。
- `iCapitalBuildingProductionModifier`: 首都にある建物を首都以外の都市で建てるとき生産 ○%（`CvCity::getCapitalBuildingProductionModifier`。首都にその種類の建物があるかで判定。生産の内訳 `TXT_KEY_MISC_HELP_PROD_CAPITAL_BUILDING`）。
- `iPillageGoldModifier`: 施設の略奪で得る資金 ○%（`CvUnit::pillage`）。
- `iGoldModifier`（2026-11-23 に `<Conquest>` の子に移し、名前を `iCityCaptureGoldModifier` から変えた（getter と Python の名前は元のまま）。）: 都市を征服したときの資金 ○%（`CvPlayer::acquireCity`）。
- 資金はどちらも Python（`doPillageGold` / `doCityCaptureGold`）の結果に掛け、-100 以下で 0。
- `iGoldenAgeModifier` 以外はそのつど合計（`CvPlayer::getGoldenAgeGreatPeopleRateModifier()` など）するので、既存のセーブにも効く

## `TraitInfo/BonusYieldChanges`

- ファイル: `CIV4TraitInfos.xml`
- Civ5 のロシア。
- `TerrainYieldChanges` と同じ書式（`<BonusYieldChange>` が `BonusType` + `<Yields>`）。
- その文明の領土の、その資源のタイルの産出に加算する（`CvPlot::calculateTraitYieldChange`）。
- 資源はタイルの持ち主から見えているもの（公開の技術を持つ）だけで、資源を使えるか（施設・技術）は問わない。
- そのつど合計（`CvPlayer::getTraitBonusYieldChange()`）。
- 資源は志向より後に読み込まれるので、`readPass3()` で番号に変える。
- 説明文は地形・地形の特徴・施設と同じ行にまとめる

## `TraitInfo/BonusCountYields`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-15（フン族の群島対策の案）。企業のように、都市が使える資源の個数に応じて都市の基礎産出が増える。
- `<BonusCountYield>`（`BonusType` + `YieldsProduced`）を何個でも。`YieldsProduced` の `<iYield>` は食料・生産・商業で、値は企業と同じ 1/100（50 = 0.5）。
- 個数は `CvCity::getNumBonuses`: 開発した資源、交易網でつながった資源と輸入、施設の変化（`Transform` の `bAbsorbBonus`）で吸収した資源、企業が作る資源。
- 産出ごとに全部の資源を合計してから切り上げる（`CvCity::updateBonusCountYields`）。維持費はかからない。
- 基礎産出に入る（建物などの % が掛かる）。都市画面の産出の内訳は「資源の個数」（`TXT_KEY_MISC_HELP_YIELD_BONUS_COUNT`）。
- 数え直すのは、資源の個数が変わるとき（`changeNumBonuses`・`updateCorporationBonus`）と、ゲーム中に志向を得る・失うとき（`updateTraitDependents`）。
- 値はセーブする（`CvCity` の `uiFlag` 12）。
- 資源は志向より後に読み込まれるので、`readPass3()` で番号に変える。
- 説明文は産出と値ごとに 1 行（`TXT_KEY_TRAIT_BONUS_COUNT_YIELD`）。Python は `CvTraitInfo.getBonusCountYield(iBonus, iYield)`

## `TraitInfo/WorldWonderCommerceChanges`、`GlobalWorldWonderCommerceChanges`

- ファイル: `CIV4TraitInfos.xml`
- 建物の同名タグの志向版（`<iCommerce>` は金・研究・文化・諜報の順）。
- `WorldWonderCommerceChanges`: そのプレイヤーの各都市で、その都市にある世界遺産 1 つにつき商業を足す。
- `GlobalWorldWonderCommerceChanges`: 全都市で、そのプレイヤーが持つ世界遺産 1 つにつき足す。
- 世界遺産は陳腐化したものも数える（建物のタグと同じ `getNumWorldWonders`）。
- 都市の基本の商業に足す（`CvCity::getTraitWorldWonderCommerce`、`getBaseCommerceRateTimes100`）。
- 建物の商業とは別の要素で、商業の内訳に「世界遺産（志向）により」の行（`TXT_KEY_MISC_HELP_TRAIT_WONDER_COMMERCE`）。
- 世界遺産の数が変わると `CvPlayer::updateWorldWonderEffects` が、志向が変わると `updateTraitDependents` が全都市の商業を計算し直す。
- 志向の値の合計（`CvPlayer::getTraitWorldWonderCommerce` / `getTraitGlobalWorldWonderCommerce`）。
- セーブデータは変わらない。
- ルイ14世の案。
- 説明文 `TXT_KEY_TRAIT_PER_CITY_WORLD_WONDER`・`TXT_KEY_TRAIT_PER_WORLD_WONDER`。
- Python は `CyPlayer` / `CvTraitInfo` の同名の関数

## `TraitInfo/BuildingEraChanges`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-24。バビロニアの志向（天文日誌）の見直しから。BtS の世界遺産の文化が 1000 年で 2 倍になるのと同じく、建物ができた年を使う。年数ではなく、持ち主が越えた時代の数で数える。
- `<BuildingEraChange>`（`BuildingClassType` と、`YieldChanges`・`CommerceChanges` の片方か両方。`<iYield>` は食料・生産・商業、`<iCommerce>` は金・研究・文化・諜報の順）のリスト。2026-12-27 に産出を足し、`BuildingEraCommerceChanges` から名前を変えた。
- その建物クラスの建物 1 つにつき、**建ててから持ち主が入った時代 1 つごとに**産出と商業を足す。古代に建てた図書館は、古典で 1 倍、中世で 2 倍、ルネサンスで 3 倍。中世に建てたものは、ルネサンスで初めて 1 倍になる。今の時代の番号を掛ける `…PerEra` のタグとは別。
- 都市の建物の商業の一部になる（`CvCity::getBuildingCommerceByBuilding` → `getBuildingEraCommerce`）ので、都市の商業の % が掛かり、陳腐化した建物では止まる。都市画面の建物の一覧の値にも入る。産出は建物の動く産出（`CvCity::getDynamicBuildingYieldByBuilding` → `getBuildingEraYield`）の一部で、都市の産出の % が掛かる。
- 建てた年は BtS の `getBuildingOriginalTime`。都市が征服・譲渡されても残るので、奪った古い図書館にも効く。数えるのは、今の持ち主がそのあとに入った時代。壊れて建て直すと 0 から。無償で与えられただけの建物（`FreeBuilding` の建物）には年がないので効かない。
- 時代に入った年は `CvPlayer::m_paiEraYear`（全プレイヤーが記録する。`setCurrentEra` → `recordEraYears`）。技術で時代を飛ばしたら、飛ばした時代も同じ年で数える。セーブに保存（`CvPlayer` のブロックの `uiFlag=6`）。それより前のセーブは記録がないので、ロードした後に入った時代だけを数える。
- 同じ年に建物と時代の両方があれば数えない（年の比較は「より後」）。
- 時代が変わったときと、志向が変わったとき（`updateTraitDependents`）に、全都市の建物の商業と産出を計算し直す。
- AI: 建物の価値に、あと 2 つの時代（残りが少なければその数）を越えるものとして足す（`CvCityAI::AI_buildingEraCommerceValue`・`AI_buildingEraYieldValue`）。
- 説明文: 志向は `TXT_KEY_TRAIT_BUILDING_ERA_CHANGE`（「図書館（建てたあとに時代が進むごとに）: +2 研究」）、建物は `TXT_KEY_BUILDING_ERA_CHANGE`（操作中のプレイヤーが志向を持っているときだけ）。
- Python: `CvTraitInfo.getBuildingEraCommerceChange(iBuildingClass, iCommerce)`・`getBuildingEraYieldChange(iBuildingClass, iYield)`、`CyCity.getNumErasSinceBuilt(iBuilding)`

## `TraitInfo/iWeLoveTheKingChance`、`SpecialistSlotChanges`

- ファイル: `CIV4TraitInfos.xml`
- DoC のブラジル・朝鮮の UP から。
- `iWeLoveTheKingChance`: 国王感謝祭の確率 %。
- 国王感謝祭は毎ターン決め直す。
- BtS の条件（反乱中でない、怒っている市民がいない、不衛生でない、人口 `WE_LOVE_THE_KING_POPULATION_MIN_POPULATION`（8）以上）を満たす都市は、先にこの % で判定し、外れたら BtS の判定（人口 / `WE_LOVE_THE_KING_RAND` = 1000）をする（`CvCity::isTraitWeLoveTheKing`）。
- 100 なら必ず開く（乱数を使わない）。
- 志向の合計（0〜100）。
- `SpecialistSlotChanges`: `<SpecialistSlotChange>`（`SpecialistType` + `iSlots`）を何個でも。
- 全都市で、その専門家の枠を足す（建物の `SpecialistCounts` の枠に足す。`CvCity::getMaxSpecialistCount`。都市画面・AI・Python もこれを使う）。
- `-1`（マイナスの値）で無制限（カースト制の `SpecialistValids` と同じ。`CvPlayer::isSpecialistValid`）。
- 志向の合計で、どれかの志向が `-1` なら無制限（`CvPlayer::getTraitSpecialistSlotChange`）。
- 志向を失って枠を超えたときは BtS の仕組みで市民に戻る。
- DoC の朝鮮（首都だけ 2 倍）のような首都だけの指定はない。
- どちらもそのつど判定するのでセーブデータは変わらない。
- 説明文 `TXT_KEY_TRAIT_WE_LOVE_THE_KING_ALWAYS` / `_CHANCE`、`TXT_KEY_TRAIT_SPECIALIST_SLOTS` / `_UNLIMITED`。
- Python は `CyPlayer.getWeLoveTheKingChance()`・`getTraitSpecialistSlotChange(eSpecialist)`、`CvTraitInfo.getWeLoveTheKingChance()`・`getSpecialistSlotChange(i)`

## `TraitInfo/SpecialistGreatPeoplePoints`

- ファイル: `CIV4TraitInfos.xml`（`SpecialistSlotChanges` の次）
- 2026-12-23。定住した偉人からも偉人ポイントを出すための志向のタグ。
- `<SpecialistGreatPeoplePoint>`（`SpecialistType` + `UnitClassType` + `iGreatPeoplePoints`）を何個でも。
- その専門家 1 人につき、都市に、その偉人のポイントを毎ターン足す。BtS の普通の専門家は 3。
- 定住した偉人（`SPECIALIST_GREAT_SCIENTIST` など）は、BtS ではポイントも偉人の種類も持たないので、種類（`UnitClassType`）も書く。
- 大軍事教官（`SPECIALIST_GREAT_GENERAL`、`UNITCLASS_GREAT_GENERAL`）と大スパイ（`SPECIALIST_GREAT_SPY`、`UNITCLASS_GREAT_SPY`）も同じ。大将軍も都市の偉人として生まれる。
- 普通の専門家にも書ける（BtS のポイントに足される。種類が違えば、両方のポイントが入る）。
- ユニットは、その文明のもの（`CvPlayer::getCivilizationUnit`）。
- BtS のポイントと同じ所に足すので、偉人率の %（建物・社会制度・志向・黄金期）と `GreatPeopleClassRateModifiers` も掛かる。
- 専門家が増減したとき（`CvCity::processSpecialist` から `processTraitGreatPeoplePoints`）と、志向を得た・失ったとき（`CvPlayer::processTrait` の最初の `processTraitGreatPeoplePoints`。全都市の専門家を数え直す）に足し引きする。
- 値は BtS の `m_iBaseGreatPeopleRate`・`m_paiGreatPeopleUnitRate` に入るので、セーブの形式は変わらない。すでに持っている志向の XML を途中で変えると、進行中のセーブの値は合わなくなる。
- AI: 専門家と、偉人を定住させる都市の価値に、1 ポイントにつき 4（偉人を重視する都市では 20）を足す（`CvCityAI::AI_traitGreatPeopleValue`）。
- 説明文: 志向に `TXT_KEY_TRAIT_SETTLED_SPECIALIST_POINTS`（「定住した大科学者: 大科学者の偉人ポイント+3」。普通の専門家は `TXT_KEY_TRAIT_SPECIALIST_POINTS`）、専門家の説明に `TXT_KEY_SPECIALIST_TRAIT_BIRTH_RATE`（`CvGameTextMgr::parseSpecialistTraitPointsHelp`）。
- 都市画面の偉人のバーの「基本」の値に入る（別の行は出ない）。
- Python: `CvTraitInfo.getNumSpecialistGreatPeoplePoints()`・`getSpecialistGreatPeopleSpecialist(i)`・`getSpecialistGreatPeopleUnitClass(i)`・`getSpecialistGreatPeoplePoints(i)`
- 検証: `TRAIT_TEST_CIVILIAN`

## `TraitInfo/ImprovementSpecialistThresholds`

- ファイル: `CIV4TraitInfos.xml`（`SpecialistSlotChanges` の次）
- 2026-12-23。Chronicles of Mankind の `ImprovementInfo/iFreeSpecialistThreshold` の案を、志向のタグにしたもの。
- `<ImprovementSpecialistThreshold>`（`ImprovementType` + `iThreshold`）を何個でも。
- 都市圏のその施設 `iThreshold` か所ごとに、その都市に無償の専門家 +1（端数は切り捨て。農場 3 か所ごとなら、2 か所で 0、3 か所で 1、7 か所で 2）。
- 数えるのは、その都市が使うタイル（`getWorkingCity`）の施設。市民が働いていなくても数える（BtS の `BuildingInfo/ImprovementFreeSpecialists` と同じ）。
- `ReplacedImprovement` で置き換えた固有の施設も、元の施設として数える（`CvCity::countImprovementPlots`）。
- 成長する施設（小屋→村落→村→町）は、段階ごとに別の施設。
- 項目ごとに別々に数えて足す。複数の志向が同じ施設を書いていれば、それぞれ数える。
- 1 つの志向に同じ施設を 2 回書かないこと（値が足される）。0 以下は効かない。
- `CvCity::totalFreeSpecialists` でそのつど数える（`getTraitImprovementSpecialists`）。セーブデータは変わらず、既存のセーブでもすぐに効く。
- 施設が変わると、その都市の市民の割り当てをやり直す（`CvPlot::setImprovementType`）。
- AI の労働者は、その施設の価値に 2000 / `iThreshold` を足す（`CvCityAI::AI_improvementSpecialistValue`。BtS は建物の `ImprovementFreeSpecialists` の施設に 2000）。
- 施設は志向のあとに読み込まれるので、`readPass3()` で番号に変える。
- 説明文 `TXT_KEY_TRAIT_IMPROVEMENT_SPECIALISTS`。
- Python: `CvTraitInfo.getImprovementSpecialistThreshold(iImprovement)`（なければ 0）
- 検証: `TRAIT_TEST_CIVILIAN`

## `TraitInfo/ImprovedBonusYieldChanges`

- ファイル: `CIV4TraitInfos.xml`
- DoC のオーストラリア・満洲の UP から。
- `BonusYieldChanges` と同じ書式（`<ImprovedBonusYieldChange>` が `BonusType` + `<Yields>`）。
- その資源のタイルに、その資源を使える施設（`isImprovementBonusTrade`。金なら鉱山、小麦なら農場）があるとき、施設の産出に足す（`CvPlot::calculateImprovementYieldChange`。施設の持ち主の志向。作業の説明「この施設で +○」にも出る）。
- 資源は持ち主から見えているもの（BtS の施設の資源の産出と同じ）。
- `BonusYieldChanges` は施設を問わない。
- 満洲の「平和なとき」は `ConditionalFreeTraits` の `bAtPeace` で書く（「怒っている市民のいない都市」の条件はない）。
- そのつど合計（`CvPlayer::getTraitImprovedBonusYieldChange`）。
- 志向が変わると `updateTraitDependents` が領土のタイルを計算し直す。
- 資源は志向より後に読み込まれるので `readPass3()` で番号に変える。
- 説明文 `TXT_KEY_TRAIT_IMPROVED_BONUS_YIELD_CHANGE`（「開発済みの次の資源より[商業]+3: 銅, …」。産出と値ごとに 1 行）。
- Python は `CvTraitInfo.getImprovedBonusYieldChange(iBonus, iYield)`

## `TraitInfo/HappyYieldPercents`、`HappyCommercePercents`、`HealthyYieldPercents`、`HealthyCommercePercents`

- ファイル: `CIV4TraitInfos.xml`
- DoC のハラッパーの UP（余剰の衛生が食料になる）から。
- 余剰の幸福（幸福 − 不満、正のとき）・余剰の衛生（衛生 − 不衛生、正のとき）1 につき、都市の産出（`<iYield>` は食料・生産・商業の順）・商業（`<iCommerce>` は金・研究・文化・諜報の順）を足す。
- 値は 1/100 単位（100 で 1 につき +1、50 で 2 につき +1）。
- 志向の値を合計してから、余剰の数を掛けて 100 で割り、切り捨てる。
- `AngryYieldChanges` などの逆で、同じ仕組み（`CvCity::updateMiseryChanges`。都市のターンの初めと、人間のプレイヤーの都市の作業が変わったとき。志向が変わったときは `updateTraitDependents`）。
- 怒りと余剰の幸福、不衛生と余剰の衛生は同時に起きないので、保存している値（`m_aiAngryYield` など）を共用し、セーブの形式は変わらない。
- 都市の産出・商業の内訳の行は、怒っている市民がいれば「怒り」、いなければ「余剰の幸福」（`TXT_KEY_MISC_HELP_YIELD_HAPPY`・`TXT_KEY_MISC_HELP_HAPPY_COMMERCE`。衛生も同じく `_HEALTHY`）。
- 志向だけ（建物・社会制度にはない）。
- ハラッパーの「古代だけ」は `ConditionalFreeTraits` の `EraMax`。
- 説明文 `TXT_KEY_TRAIT_HAPPY_PERCENT` / `TXT_KEY_TRAIT_HEALTHY_PERCENT`（「余剰の[幸福] 1 につき[金]+1」「…[食料]+0.50」）。
- Python は `CvTraitInfo` の同名の関数（`getHappyYieldPercent(i)` など）

## `TraitInfo/YieldChanges`、`WorldWonderYieldChanges`、`GlobalWorldWonderYieldChanges`、`Religion/iHealth`、`Religion/Yields`

- ファイル: `CIV4TraitInfos.xml`
- 片方しかなかったタグの対（2026-11-19）。
- `YieldChanges`（`<iYield>` の並び）: 全都市の食料・生産・商業 +N（`CommerceChanges` の産出版。建物の `YieldChanges` と同じ）。
- `WorldWonderYieldChanges` / `GlobalWorldWonderYieldChanges`: 商業版と同じく、その都市の世界遺産 1 つにつき / 持っている世界遺産 1 つにつき全都市の産出 +N。
- `Religion/Yields`: 都市の宗教 1 つにつき産出 +N。
- この 4 つは `CvCity::getTraitYield` で合計し、建物の動的な産出（`calculateDynamicBuildingYield`、セーブ済みの `m_aiDynamicBuildingYield`）に含めて基本産出に足すので、セーブ形式は変わらない。
- 更新は都市の建設、宗教の伝播・消滅（`setHasReligion`）、世界遺産の数の変化（`updateWorldWonderEffects`）、志向の変化（`updateTraitDependents`）とターンの初め。
- 産出の内訳では建造物と分け、由来ごとに「都市の宗教（志向）」「世界遺産（志向）」「志向」（`YieldChanges`）の行に出す（`TXT_KEY_MISC_HELP_YIELD_TRAIT_RELIGIONS`・`_TRAIT_WONDERS`・`TXT_KEY_MISC_HELP_YIELD_TRAITS`）。
- 都市画面の宗教のアイコンの説明には宗教ごとの値（`Religion/Yields`・`Religion/iHealth`、既存の `Religion/Commerces`・`Religion/iHappiness` も。`CvGameTextMgr::setReligionHelpCity`）、建造物の欄の各世界遺産には遺産ごとの値（`WorldWonderYieldChanges`・既存の `WorldWonderCommerceChanges`。陳腐化した遺産も数える。`CvMainInterface.py`）を出す。
- 持っている遺産の数による値（`Global…`）は全都市に効くので内訳の行だけ。
- Python は `CyPlayer.getYieldPerReligion(eYield)`・`getHealthPerReligion()`・`getTraitYieldChange(eYield)`・`getTraitWorldWonderYield(eYield)`・`getTraitGlobalWorldWonderYield(eYield)` も。
- `Religion/iHealth`: 都市の宗教 1 つにつき衛生 +N（`CvCity::getTraitReligionHealth`、そのつど計算。衛生の内訳 `TXT_KEY_MISC_GOOD_HEALTH_FROM_TRAIT_RELIGIONS` / `TXT_KEY_MISC_HEALTH_FROM_TRAIT_RELIGIONS`）。
- 説明文は `TXT_KEY_CIVIC_IN_ALL_CITIES`、商業版のキー（`TXT_KEY_TRAIT_COMMERCE_PER_RELIGION`・`TXT_KEY_TRAIT_PER_CITY_WORLD_WONDER`・`TXT_KEY_TRAIT_PER_WORLD_WONDER`）に産出のアイコンを渡す、`TXT_KEY_TRAIT_HEALTH_PER_RELIGION`。
- Python は `CvTraitInfo.getYieldChange(i)` などの同名の getter

## `TraitInfo/SpecialistExtraYields`、`iNonStateReligionHappiness`、`FeatureHappinessChanges`

- ファイル: `CIV4TraitInfos.xml`
- 片方しかなかったタグの対（2026-11-19）。
- `SpecialistExtraYields`（`<iYield>` の並び）: 全種類の専門家の産出 +N（`SpecialistExtraCommerces` の産出版。`processTrait` で専門家ごとの `changeSpecialistExtraYield` に足す。説明文 `TXT_KEY_CIVIC_PER_SPECIALIST`）。
- `iNonStateReligionHappiness`: 社会制度と同じく、国教以外の宗教 1 つにつき幸福 +N（`CvPlayer::getNonStateReligionHappiness` に志向の合計を足す。説明文は社会制度の `TXT_KEY_CIVIC_NON_STATE_REL_HAPPINESS_WITH_STATE`）。
- `FeatureHappinessChanges`: 社会制度と同じ書式（`<FeatureHappinessChange>` が `FeatureType` + `iHappinessChange`）。
- 都市圏のその地形の特徴 1 つにつき幸福 +N（`CvPlayer::getFeatureHappiness` に志向の合計を足す。説明文は社会制度の `TXT_KEY_CIVIC_FEATURE_HAPPINESS`）。
- 志向が変わると `updateTraitDependents` が全都市の宗教の幸福・地形の特徴の幸福を計算し直す

## `TraitInfo/BuildingHappinessChanges`、`BuildingHealthChanges`

- ファイル: `CIV4TraitInfos.xml`
- 社会制度の同名のタグの志向版（2026-11-19）。
- `<BuildingHappinessChange>` が `BuildingClassType` + `iHappinessChange`（衛生は `<BuildingHealthChange>` の `iHealthChange`）。
- その建物クラスの建物に幸福・衛生 +N。
- 社会制度と違い建物クラスで引くので、固有建造物や、学んだ・占領した他の文明の建物にも効く（`CvPlayer::getExtraBuildingHappiness` / `getExtraBuildingHealth` に志向の合計を足す）。
- 建物クラスは志向より後に読み込まれるので `readPass3()` で番号に変える。
- 説明文は社会制度の `TXT_KEY_CIVIC_BUILDING_HAPPINESS`（衛生も同じキーにアイコンを渡す）

## `TraitInfo/BonusHappinessChanges`、`BonusHealthChanges`

- ファイル: `CIV4TraitInfos.xml`
- 建物の同名のタグの志向版（2026-11-19）。
- `<BonusHappinessChange>` が `BonusType` + `iHappinessChange`（衛生は `<BonusHealthChange>` の `iHealthChange`）。
- その資源を持つ全都市に幸福・衛生 +N（`CvCity::getTraitBonusHappiness` / `getTraitBonusHealth`、そのつど計算するのでセーブは変わらない。資源ごとに正の値は幸福、負の値は不満として数える）。
- 幸福・衛生の内訳に「資源（志向）により」の行（`TXT_KEY_HAPPY_TRAIT_BONUSES`・`TXT_KEY_ANGER_TRAIT_BONUSES`・`TXT_KEY_MISC_GOOD_HEALTH_FROM_TRAIT_BONUSES`・`TXT_KEY_MISC_HEALTH_FROM_TRAIT_BONUSES`）。
- 都市画面の資源の欄の値（`CvCity::getBonusHappiness` / `getBonusHealth`）にも含める。
- 資源は志向より後に読み込まれるので `readPass3()` で番号に変える。
- 説明文は建物の `TXT_KEY_BUILDING_HEALTH_HAPPINESS_CHANGE`

## `TraitInfo/iBonusStackLimit`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-05（バチカンの案）。同じ資源を複数持つ都市で、その資源の幸福・衛生を持っている数だけ重ねて数える。値はその上限の数（2 なら 2 個分まで）。-1 で上限なし、0 は指定なし（BtS どおり 1 個分）。
- 2 個目以降も 1 個分の値をまるごと数える: 資源そのもの、建物の `BonusHappinessChanges` / `BonusHealthChanges`、志向の `BonusHappinessChanges` / `BonusHealthChanges`（`CvCity::getBonusHappiness` / `getBonusHealth`）。
- 数は都市が使える数（`getNumBonuses`。交易網の中の数、輸入・企業の分も含む）。
- `bModifierPerBonus` の資源は対象外（もともと 1 個ごとに数える）。
- 重ねた分は志向の `BonusHappinessChanges` の合計（`CvCity::getTraitBonusHappiness` / `getTraitBonusHealth`）に入れ、幸福・衛生の内訳の「資源（志向）により」の行に出る。そのつど計算するのでセーブは変わらない。
- 複数の志向が持つときは最も緩いもの（-1 が優先。`CvPlayer::getBonusStackLimit()`）。
- AI と資源の取引（2026-12-14。`CvPlayerAI`）: 重ねた分が実際に要るか（幸福・衛生の余裕。1 人増えた場合で見る）で判断する。余っていれば、BtS どおり余りとして売る。
  - 重ねた分の価値（`AI_bonusStackPoints`）: 上限（-1 はなし）までの 2 個目以降について、都市が足りていない幸福・衛生の点だけを数える。`AI_bonusVal` に、全都市で 1 点足りないとき 10 として足す。
  - 売らない: 1 個失うと、4 分の 1 以上の都市（4 都市以下なら 1 都市でも）で幸福か衛生が足りなくなるとき（`AI_bonusTrade`。「冗談でしょう」）。属国の宗主国・チームメイト・戦争相手には、BtS どおり渡す。
  - 買う: すでに持つ資源でも、重ねて数える相手には売る（`AI_isBonusStackWanted`）。人間は上限に空きがあれば、AI は幸福か衛生が足りないときだけ。幸福も衛生もない資源は BtS どおり。
  - 打ち切り: 人間への輸出で資源の見返りがなく、返してもらえば足りない分が埋まるとき、取引を打ち切る（BtS と同じく、結んで 20 ターン（`PEACE_TREATY_LENGTH` の 2 倍）後から）。AI どうしの取引は BtS どおり見直される。
- 説明文は `TXT_KEY_TRAIT_BONUS_STACK_LIMIT`（「同じ資源の[幸福]と[衛生]を 2 個まで重ねて数える」）、-1 は `TXT_KEY_TRAIT_BONUS_STACK_NO_LIMIT`
- Python は `CyPlayer.getBonusStackLimit()`

## `TraitInfo/iStateReligionGreatPeopleRateModifier`、`iStateReligionUnitProductionModifier`、`iStateReligionBuildingProductionModifier`、`iStateReligionFreeExperience`

- ファイル: `CIV4TraitInfos.xml`
- 社会制度（神権政治・神聖政治など）の同名のタグの志向版（2026-11-19）。
- 国教が広まった都市の偉人ポイント %、ユニットの生産 %、建物の生産 %、作ったユニットの経験値 +N。
- `CvPlayer::processTrait` で社会制度と同じ `changeStateReligion…()` に足すので、社会制度の値と合算され、都市の判定・表示も BtS のまま（宗教のアイコンの説明にも出る）。
- ゲーム開始時の `CvPlayer::init` で適用する値なので、既存のセーブの指導者・文明に足しても反映されない（ゲーム中に得た志向は `changeFreeTraitCount` で反映）。
- 説明文は社会制度の `TXT_KEY_CIVIC_GREAT_PEOPLE_MOD_STATE_RELIGION`・`TXT_KEY_CIVIC_STATE_REL_TRAIN_BONUS`・`TXT_KEY_CIVIC_STATE_REL_BUILDING_BONUS`・`TXT_KEY_CIVIC_STATE_REL_FREE_XP`。
- Python は `CvTraitInfo` の同名の getter

## `TraitInfo/iCoastalTradeRoutes`、`iTradeRouteModifier`、`iForeignTradeRouteModifier`、`iAllCityDefense`、`iBombardDefense`、`iEspionageDefense`

- ファイル: `CIV4TraitInfos.xml`
- 建物の同名のタグの志向版（2026-11-19）。
- 全都市（`iCoastalTradeRoutes` は沿岸の全都市）に効く。
- `iCoastalTradeRoutes`（交易路 +N）と `iAllCityDefense`（都市の防御 %）は `CvPlayer::processTrait` で建物と同じ `changeCoastalTradeRoutes` / `changeCityDefenseModifier` に足す（ゲーム開始時の `init` で適用するので、既存のセーブの指導者・文明に足しても反映されない）。
- `iTradeRouteModifier`（交易路の収入 %）は `CvCity::totalTradeModifier` に足し、交易路の説明に「志向により」の行（`TXT_KEY_TRADE_ROUTE_MOD_TRAIT`）。
- `iForeignTradeRouteModifier`（外国との交易路の収入 %）は `CvCity::getForeignTradeRouteModifier` に、`iBombardDefense`（砲撃による防御の減少 -%。BtS と同じく火薬ユニットの砲撃には効かない）は `getBuildingBombardDefense` に、`iEspionageDefense`（諜報への防御 %）は `getEspionageDefenseModifier` に、そのつど志向の合計を足す（セーブは変わらない。志向が変わると `updateTraitDependents` が交易路を計算し直す）。
- 説明文は建物の `TXT_KEY_BUILDING_COASTAL_TRADE_ROUTES`・`TXT_KEY_BUILDING_TRADE_ROUTE_MOD`・`TXT_KEY_BUILDING_FOREIGN_TRADE_ROUTE_MOD`・`TXT_KEY_BUILDING_DEFENSE_MOD_ALL_CITIES`・`TXT_KEY_BUILDING_BOMBARD_DEFENSE_MOD`・`TXT_KEY_BUILDING_ESPIONAGE_DEFENSE_MOD`。
- Python は `CvTraitInfo` の同名の getter、`CyPlayer` は未公開

## `TraitInfo/iTradeRouteCulturePercent`

- ファイル: `CIV4TraitInfos.xml`。コードは `CvTradeRoutes.cpp`
- 2026-12-31。都市が毎ターン生む文化のこの % が、交易路の相手の外国都市（チームの仲間・属国も含む）にも、自分の文化として入る。元の都市の文化は減らない。
- 都市に入る量は 1/100 単位で貯まる（`CvCity::receiveTradeCulture`）。整数で増えた分だけ、相手の都市の周りのタイルにも足す。範囲は、その都市での自分の文化の文化レベルまで（1 ポイントあれば隣のタイルまで）。BtS の `doPlotCulture` がタイルに足す無料の文化は付けない。
- 他国の文化による不満・反乱・タイルの所有は BtS のまま、これで貯まった文化で決まる。
- 交易路の説明（都市画面）に、相手に入る量の行（`TXT_KEY_TRADE_ROUTE_CULTURE`）。説明文 `TXT_KEY_TRAIT_TRADE_ROUTE_CULTURE`。
- Python: `CvTraitInfo.getTradeRouteCulturePercent()`

## `TraitInfo/iTradeRouteCultureToCapitalPercent`

- ファイル: `CIV4TraitInfos.xml`。コードは `CvTradeRoutes.cpp`
- 2026-12-31（コジモ・デ・メディチのため）。全都市の交易路の相手の外国都市が毎ターン生む文化のこの % が、自分の首都にも入る（`CvCity::getTradeRouteCultureIncomeTimes100`）。相手の文化は減らない。
- 首都の文化の産出（`getCommerceRate`）には含めない。建物や志向の倍率は掛からず、この志向を持つ 2 人が互いに増やし合うこともない。首都の文化と、文化圏のタイルの文化に足す。
- 1 つの外国都市が 1 人のプレイヤーの交易路に 2 回入ることはないので（BtS）、同じ都市の文化は 1 回だけ数える。
- 都市画面: 文化の産出の数字とバー（`CyCity.getCultureIncomeTimes100`）、文化の説明（`TXT_KEY_TRADE_ROUTE_CULTURE_INCOME`）、交易路の説明（`TXT_KEY_TRADE_ROUTE_CULTURE_TO_CAPITAL`）に出る。説明文 `TXT_KEY_TRAIT_TRADE_ROUTE_CULTURE_TO_CAPITAL`。
- Python: `CvTraitInfo.getTradeRouteCultureToCapitalPercent()`

## `TraitInfo/bKeepTradeRoutesDuringWar`

- ファイル: `CIV4TraitInfos.xml`。コードは `CvTradeRoutes.cpp`
- 2026-12-31。戦争で、外国都市との交易路が切れない。残るのは志向を持つ側の交易路だけで、相手側の交易路は BtS どおり切れる。
- 宣戦の始め（取引を破棄する前。`CvTeam::declareWar`）に、交易路の相手だった敵の都市を記録する（`CvPlayer::noteWarTradeCities`）。その都市だけは、国境開放と交易網がなくても交易路の候補になる（`CvCity::isTradeRoutePossible`）。記録のない敵の都市とは、戦争中に新しく始まらない。
- 記録は志向のないプレイヤーも持つ（戦争で得る `ConditionalFreeTraits` の志向でも効く）。`CvPlayer` のブロックに保存する（`uiFlag` 21）。
- 講和しても国境開放はないので、記録は残る。国境開放（または自由貿易の決議）で普通の交易が戻ると、次のターンに消える（`dropWarTradeCities`）。そのあとに国境開放を破棄すれば、BtS どおり切れる。
- 交易路の選び方は BtS のまま: 収入の大きい順なので、もっとよい国内の交易路があれば替わる（戦争で平和の補正はなくなる）。港の封鎖・無秩序・どちらかの `bNoForeignTrade`（重商主義）の間は止まる。都市の持ち主が変わると終わる。
- 説明文 `TXT_KEY_TRAIT_KEEP_TRADE_ROUTES_DURING_WAR`。Python: `CvTraitInfo.isKeepTradeRoutesDuringWar()`

## `TraitInfo/TransitTrade`（`iTradeRoutePercent`・`iMaxGold`・`bSupplyBonuses`・`iMaxBonuses`）

- ファイル: `CIV4TraitInfos.xml`。コードは `CvTradeRoutes.cpp`
- 2027-01-01（エチオピアの「エリュトゥラー海案内記」のため）。自分が両方と交易できる（`canHaveTradeRoutesWith`: 国境開放があり、どちらも `bNoForeignTrade` でない）2 つの他チームの、互いの交易から利益を得る。2 国は何も失わない。蛮族・自分のチームは数えない。
  - `iTradeRoutePercent`: 2 国の間の交易路が毎ターン生む商業（両方向の合計）のこの % を、金銭で得る。`iMaxGold`: 1 ターンの上限（省略か -1 で上限なし）
  - `bSupplyBonuses`: 2 国が取引で渡し合っている資源が、自分の首都にも届く。`iMaxBonuses`: 1 種類につき何個まで（省略か -1 で上限なし）
- 届いた資源は他国に売れない（`getNumTradeableBonuses` から引く）。この志向を持つ 2 人が互いに増やし合うこともない（数えるのは取引だけ）。
- 数え直すのは、自分のターンの始め（`setTurnActive`）、取引が始まったとき・終わったとき（`CvDeal`。国境開放・属国・講和も取引で、宣戦は取引を終わらせる）、志向が変わったとき。値は `CvPlayer` のブロックに保存する（`uiFlag` 22）。
- 複数の志向: 金銭は志向ごとに上限をかけて足す。資源は最も大きい `iMaxBonuses`。
- 首都に資源を足す処理は、同君連合（`setUnionBonuses`）と共通の `CvPlayer::setCapitalBonuses`。
- 財務担当相の収入に「中継交易」の行（`TXT_KEY_FINANCIAL_ADVISOR_TRANSIT_TRADE`）。説明文 `TXT_KEY_TRAIT_TRANSIT_TRADE_GOLD`・`_MAX_GOLD`・`_BONUSES`・`_MAX_BONUSES`。
- Python: `CvTraitInfo.isTransitTrade()`・`getTransitTradeRoutePercent()`・`getTransitTradeMaxGold()`・`isTransitTradeSupplyBonuses()`・`getTransitTradeMaxBonuses()`、`CyPlayer.getTransitTradeGold()`・`getTransitBonus(eBonus)`

## `TraitInfo/IncomingTradeRoutes`（`bPreferred`・`iTradeRoutePercent`・`iMaxGold`）

- ファイル: `CIV4TraitInfos.xml`。コードは `CvTradeRoutes.cpp`
- 2027-01-02（クロムウェルの「航海法」のため）。ほかのチームの都市から自分の都市への交易路に効く。BtS では交易路の収入は選んだ側の都市だけに入るので、`bPreferred` だけでは持ち主の得にならない。2 つの働きは別々に使える。
  - `bPreferred`: 自分と交易できる文明の都市は、ほかの外国の都市に向けた交易路を、空いている自分の都市に向け直す（`CvCity::preferTradeCities`。`updateTradeRoutes` が収入の順に選んだあと）。収入の少ない交易路から替える。国内（同じチーム）の交易路と、ほかの `bPreferred` の持ち主との交易路はそのまま
  - `iTradeRoutePercent`: ほかの文明が、自分の都市への交易路から毎ターン得る商業のこの % を、金銭で得る。相手は失わない。`iMaxGold`: 1 ターンの上限（省略か -1 で上限なし）
- 1 つの都市が、同じ相手プレイヤーの交易路に 2 回入ることはない（BtS）ので、1 人の相手から向く交易路は自分の都市の数まで。
- 交易できる（`canHaveTradeRoutesWith`）のは、国境開放か自由貿易の決議があり、どちらも `bNoForeignTrade` でない間。蛮族は数えない。
- 志向を得たとき・失ったときに、全プレイヤーの交易路を選び直す（`changeFreeTraitCount`）。金銭は `TransitTrade` と同じときに数え直す（`updateTransitTrade`）。値は `CvPlayer` のブロックに保存する（`uiFlag` 23）。
- 複数の志向: 志向ごとに上限をかけて足す。
- AI: 外国との交易路が作れない社会制度（`bNoForeignTrade`。重商主義）の価値から、今の金銭の 2 倍を引く（`AI_civicValue`。`TransitTrade` の金銭も同じ）。国境開放の判断は変えないので、AI の指導者に持たせるときは `OpenBordersRefuseAttitudeThreshold` も見る。
- 選ぶ側の都市画面の交易路の説明に、理由の行（`TXT_KEY_TRADE_ROUTE_PREFERRED`）。財務担当相の収入に「外国からの交易路」の行（`TXT_KEY_FINANCIAL_ADVISOR_INCOMING_TRADE`）。説明文 `TXT_KEY_TRAIT_INCOMING_TRADE_ROUTES_PREFERRED`・`_GOLD`、上限は `TXT_KEY_TRAIT_TRANSIT_TRADE_MAX_GOLD`。
- Python: `CvTraitInfo.isIncomingTradeRoutesPreferred()`・`getIncomingTradeRoutePercent()`・`getIncomingTradeMaxGold()`、`CyPlayer.getIncomingTradeGold()`

## `TraitInfo/iLargestCityHappiness`、`iHappyPerMilitaryUnit`、`bNoUnhealthyPopulation`、`bBuildingOnlyHealthy`、`iFoodKept`

- ファイル: `CIV4TraitInfos.xml`
- 社会制度・建物の同名のタグの志向版（2026-11-19）。
- `iLargestCityHappiness`（人口の多い順にマップの目標都市数までの都市の幸福 +N）、`iHappyPerMilitaryUnit`（都市にいる軍事ユニット 1 つにつき幸福 +N）、`bNoUnhealthyPopulation`（人口による不衛生なし）、`bBuildingOnlyHealthy`（建物による不衛生なし）は `CvPlayer::processTrait` で社会制度と同じ `change…()` に足す（ゲーム開始時の `init` で適用するので、既存のセーブの指導者・文明に足しても反映されない）。
- `iFoodKept`（成長後に食料を % 残す。全都市）は `CvCity::getMaxFoodKeptPercent` にそのつど志向の合計を足す（建物の分と合わせて 100 まで）。
- 説明文は社会制度の `TXT_KEY_CIVIC_LARGEST_CITIES_HAPPINESS`・`TXT_KEY_CIVIC_UNIT_HAPPINESS`・`TXT_KEY_CIVIC_NO_POP_UNHEALTHY`・`TXT_KEY_CIVIC_NO_BUILDING_UNHEALTHY`、建物の `TXT_KEY_BUILDING_STORES_FOOD`。
- Python は `CvTraitInfo` の同名の getter

## `TraitInfo/FreeBonuses`、`BonusProductionModifiers`、`CommerceHappinesses`、`CommerceHealths`

- ファイル: `CIV4TraitInfos.xml`
- 建物のタグの志向版（2026-11-19）。
- `FreeBonuses`（`<FreeBonus>` が `BonusType` + `iNumBonuses`）: その資源を N 個持つ。
- 輸入した資源と同じく首都の交易網に数える（`CvPlot::updatePlotGroupBonus` の首都の部分）ので、遷都しても新しい首都に移り、交易にも出せる。
- 志向が変わると `updateTraitBonusPlots` が首都の交易網を足し引きし直す。
- `BonusProductionModifiers`（`<BonusProductionModifier>` が `BonusType` + `iProductionModifier` + 省略可の `bWorldWondersOnly`）: その資源を使える都市の生産 %。
- `bWorldWondersOnly` なしならユニット・建物・プロジェクトのすべて、ありなら世界遺産だけ（建物の「大理石で遺産の生産」のような使い方）。
- 生産の内訳に「○○を使えるため（志向）」の行（`TXT_KEY_MISC_HELP_PROD_TRAIT_BONUS`）。
- `CommerceHappinesses`（`<iCommerce>` の並び。建物と同じく配分 100% あたりの幸福。10 なら配分 10% につき +1）: `CvCity::getCommerceHappinessPer` に志向の合計を足すので、幸福の内訳は BtS の行に合算。
- `CommerceHealths`: その衛生版（新規。`CvCity::getTraitCommerceHealth`、衛生の内訳に「商業の配分（志向）により」の行 `TXT_KEY_MISC_GOOD_HEALTH_FROM_TRAIT_COMMERCE` / `TXT_KEY_MISC_HEALTH_FROM_TRAIT_COMMERCE`。都市画面の配分の欄にも衛生を出す（`CvMainInterface.py`、`CyPlayer.getTraitCommerceHealth(eCommerce)`）。なお文化の配分の欄の幸福は BtS 本来のもの（`CIV4CommerceInfo` の文化の `iInitialHappiness` 10）。どれもそのつど計算（`FreeBonuses` は交易網の数）でセーブは変わらない。資源は志向より後に読み込まれるので `readPass3()` で番号に変える。説明文は建物の `TXT_KEY_BUILDING_PROVIDES`・`TXT_KEY_BUILDING_PER_LEVEL`（衛生も同じキーにアイコンを渡す）、`TXT_KEY_TRAIT_BONUS_PRODUCTION` / `TXT_KEY_TRAIT_BONUS_WONDER_PRODUCTION`。Python は `CvTraitInfo.getFreeBonus(i)`・`getBonusProductionModifier(i)`・`getBonusWonderProductionModifier(i)`・`getCommerceHappiness(i)`・`getCommerceHealth(i)`

## `TraitInfo/bUnsettleGreatPeople`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-23。
- その志向を持つプレイヤーは、都市に定住した偉人をユニットに戻せる。
- 都市画面の右下の定住専門家のアイコン（`WIDGET_FREE_CITIZEN`。BtS ではクリックしても何も起きなかった）をクリックすると確認の画面（`BUTTONPOPUP_PYTHON`。Python は呼ばない。文 `TXT_KEY_POPUP_UNSETTLE_GREAT_PERSON`）が出て、「はい」で無料の専門家が 1 人減り、その都市に偉人ユニットが出る（`CvCity::unsettleGreatPerson`）。
- ユニットは偉人の誘拐と同じ `CvPlayer::getGreatPersonUnit`（文明の固有ユニット）。
- 出たユニットはそのターンから動け、技術・黄金時代・別の都市への定住など何にでも使える（制限なし）。
- 戻せる数は `getAddedFreeSpecialistCount`（建物の無料の専門家を除いた数。イベントなどで得た無料の専門家も含む）。
- 結果は `ModNetMessage`（`MOD_NET_MESSAGE_UNSETTLE_GREAT_PERSON` = -20261125。`CvNetModNetMessage::Execute` が DLL で処理し、Python には渡さない）で全員のコンピューターに送るので、マルチプレイでも同期する。
- 戻せるアイコンのマウスオーバーに `TXT_KEY_UNSETTLE_GREAT_PERSON_CLICK`。
- AI は使わない。
- 説明文 `TXT_KEY_TRAIT_UNSETTLE_GREAT_PEOPLE`。
- Python: `CvTraitInfo.isUnsettleGreatPeople()`、`CyPlayer.isUnsettleGreatPeople()`、`CyCity.canUnsettleGreatPerson(eSpecialist)`・`unsettleGreatPerson(eSpecialist)`（後者は全員のコンピューターで呼ぶこと）

## `TraitInfo/UnsettleSpecialists`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-24。
- 書式は `<UnsettleSpecialists><SpecialistType>SPECIALIST_...</SpecialistType></UnsettleSpecialists>`。
- `bUnsettleGreatPeople` と同じく定住した偉人をユニットに戻せるが、書いた専門家として定住した偉人だけ（`CvPlayer::canUnsettleSpecialist`）。
- `bUnsettleGreatPeople` はすべての偉人で、どちらかがあれば戻せる。
- 戻す操作・同期・ユニットの決め方は `bUnsettleGreatPeople` と同じ。
- 世界ユニット（`iMaxGlobalInstances`）でも戻せる。BtS の上限は「作った数」で数え、減らないので、定住しても作り直せず、戻しても数が増えるだけ。
- 説明文 `TXT_KEY_TRAIT_UNSETTLE_SPECIALISTS`（「ユニットに戻せる定住偉人（都市画面でクリック）: 検証用学派A（定住）, …」。`bUnsettleGreatPeople` があるときは出さない）。
- Python: `CvTraitInfo.isUnsettleSpecialist(iSpecialist)`、`CyPlayer.canUnsettleSpecialist(eSpecialist)`

## `TraitInfo/GreatPeopleHurry`（`iGoldPerPoint`・`UnitClassType`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-26。
- 書式は `<GreatPeopleHurry><iGoldPerPoint>3</iGoldPerPoint><UnitClassType>UNITCLASS_ARTIST</UnitClassType></GreatPeopleHurry>`（`UnitClassType` は省略可）。
- 都市画面の偉人のプログレスバー（`CvMainInterface.py` の `GreatPeopleBar`。`WIDGET_HELP_GREAT_PEOPLE`。BtS ではクリックしても何も起きなかった）をクリックすると、確認の画面（`BUTTONPOPUP_PYTHON`。Python は呼ばない。文 `TXT_KEY_POPUP_HURRY_GREAT_PEOPLE`）が出る。
- 「はい」で、足りない偉人ポイント（閾値 − 今のポイント）を金で買い、**その場で偉人が生まれる**（`CvCity::hurryGreatPeople`）。
- 値段 = 足りないポイント × `iGoldPerPoint`。必要なポイントは偉人が生まれるたびに増えるので、値段も上がる。ゲーム速度は閾値に入っている。
- `UnitClassType` を書くと、買ったポイントはすべてそのクラスの文明のユニット（`getCivilizationUnits`。固有の偉人に対応）に入り、必ずその偉人が生まれる。ほかの種類の溜まっていたポイントは、ふだんの誕生と同じく消える。
- 省略すると（または文明にそのクラスのユニットがないと）、今の種類ごとのポイントの割合で配り（端数は最も多い種類へ）、BtS と同じ抽選（`CvCity::chooseGreatPeopleUnit`。`doGreatPeople` から切り出した）で決まる。
- 誕生は `CvCity::createGreatPeopleFromProgress`（閾値ぶんを引き、種類ごとのポイントを 0 に戻して `createGreatPeople`。`doGreatPeople` と共通）。
- 使えないとき（`CvCity::getGreatPeopleHurryDenial`）:
  - 種類ごとのポイントの合計が 0（割合を計算できない）: `TXT_KEY_GREAT_PEOPLE_HURRY_DENIAL_NO_POINTS`
  - 金が足りない: `TXT_KEY_GREAT_PEOPLE_HURRY_DENIAL_GOLD`
- 買うとバーが 0 になるので、次のターンの初めにポイントが入るまで使えない（1 都市につき 1 ターンに 1 回）。セーブには何も足していない。
- 暴動中の都市でも買える（BtS の誕生は暴動中に止まる）。
- 偉人バーのマウスオーバーに、値段の行 `TXT_KEY_GREAT_PEOPLE_HURRY_CLICK` か使えない理由を足す。志向を持たない文明では何も出ず、クリックしても何も起きない。
- 買うとイベントログに `TXT_KEY_GREAT_PEOPLE_HURRY_BOUGHT`（都市・金・ポイント）。
- 結果は `ModNetMessage`（`MOD_NET_MESSAGE_HURRY_GREAT_PEOPLE` = -20261129。`CvNetModNetMessage::Execute` が DLL で処理）で全員のコンピューターに送るので、マルチプレイでも同期する。
- `iGoldPerPoint` は志向の合計（0 以下なら使えない）。種類は `iGoldPerPoint` が正でクラスを書いた最初の志向のもの（`CvPlayer::getGreatPeopleHurryUnit`）。
- AI は使わない。
- 説明文 `TXT_KEY_TRAIT_GREAT_PEOPLE_HURRY`（1 ポイントあたりの金と、クラスのリンクか `TXT_KEY_GREAT_PEOPLE_HURRY_BY_SHARES`）。
- Python:
  - `CvTraitInfo.getGreatPeopleHurryGold()`・`getGreatPeopleHurryUnitClass()`
  - `CyPlayer.getGreatPeopleHurryGold()`・`getGreatPeopleHurryUnit()`（-1 は割合）
  - `CyCity.getTotalGreatPeopleUnitProgress()`・`getGreatPeopleHurryPoints()`・`getGreatPeopleHurryCost()`・`canHurryGreatPeople()`・`hurryGreatPeople()`（最後は全員のコンピューターで呼ぶこと）

## `TraitInfo/iGreatPeopleToCapitalPercent`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-25。首都以外の都市の偉人ポイントの N% が、首都の偉人のバーに集まる。BtS では都市ごとに別々にたまる。コードは `CvGreatPeople.cpp`。使う指導者（`civ-design`）: ルイ14世（ヴェルサイユの宮廷）。
- 毎ターン、首都以外の都市は自分のバーに足す代わりに、首都のバーに足す（`CvCity::doGreatPeoplePool`。`doGreatPeople` から）。偉人の種類ごとのポイントも同じ割合で移るので、生まれる偉人の抽選は全国の専門家と遺産で決まる。
- その都市にすでにたまっていたポイントも、次のターンに移る。100 未満のときの残りは消える。
- 都市ごとの偉人率（国家叙事詩など）は、その都市のポイントにだけかかる。
- 首都のバーは、全都市のポイントが届いたあとに 1 回だけ見る（`CvPlayer::doTurn` の都市の処理のあとの `CvPlayer::doGreatPeoplePoolBirth`）ので、画面のターン数どおりに生まれる（2026-12-29。それまでは、首都の処理のあとに届いたポイントで満タンになると、1 ターン遅れた）。首都が暴動中なら、たまるだけで生まれない。暴動中の都市からは届かない。
- 首都がない間は、BtS と同じく都市ごとにたまる。遷都すると、新しい首都に集まる（前の首都のバーのポイントも移る）。
- `iWonderGreatPeopleTurns` など都市に直接足したポイントも、次のターンに首都に移る。`GreatPeopleHurry` は首都でだけ意味がある。
- 複数の志向は合計。
- 画面: 偉人のバーは、首都のバーの中身を表示する（`CvCity::getGreatPeoplePoolProgress`）。首都の伸びとターン数と、バーの文字（「+N/ターン」。2026-12-29。`CvMainInterface.py`）は、ほかの都市の分も入れる（`getGreatPeopleBarRate`）。バーのマウスオーバーに `TXT_KEY_MISC_GREAT_PEOPLE_POOL_CITY`・`_CAPITAL`。内政アドバイザーのターン数も同じ（`CvDomesticAdvisor.py`）。
- AI: 専門家の価値で、首都のバーの中身を見る（`AI_specialistValue`）。
- 説明文: `TXT_KEY_TRAIT_GREAT_PEOPLE_POOL`
- Python: `CvTraitInfo.getGreatPeoplePoolPercent()`、`CyCity.getGreatPeoplePoolProgress()`・`getGreatPeopleBarRate()`
- セーブに足したものはない。
- 検証: `TRAIT_TEST_GREAT_PEOPLE_POOL`

## `TraitInfo/GoldenAge/UnitClasses`、`GoldenAge/iUnitsChange`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-26（ペルシャの案）。
- 偉人を消費して起こす黄金期の条件。
- どちらも省略可。
- `GoldenAge/UnitClasses`（`UnitClassType` の並び）: その志向を持つプレイヤーの、このクラスのユニットも偉人と同じく黄金期を起こせる（`CvUnit::isGoldenAge` が真になる。行動ボタン・必要な人数の判定・一緒に消費する偉人の選び方は BtS のまま）。
- 違う種類を揃える判定はユニットの型で数えるので、大将軍（`UNIT_GREAT_GENERAL`）は大科学者などと別の 1 種類になる（大将軍 2 人では 2 種類にならない）。
- 志向を持つプレイヤーのユニットだけで、どれかの志向が持っていれば有効（`hasTraitFlag`）。
- AI はこのタグを考えない（大将軍を黄金期に使うとは限らない）。
- `GoldenAge/iUnitsChange`: 黄金期に必要な偉人の数（`CvPlayer::unitsRequiredForGoldenAge`。BtS は `BASE_GOLDEN_AGE_UNITS` 1 + 起こした回数 × `GOLDEN_AGE_UNITS_MULTIPLIER` 1）に志向の合計を足す。最低 1 人。
- -1 なら 1・1・2・3… 人。
- 必要な人数は毎回計算するので、既存のセーブでも効く。
- 偉人を消費しない黄金期（建物・イベント・`startGoldenAge`）は回数に数えない（BtS どおり）。
- 説明文 `TXT_KEY_TRAIT_GOLDEN_AGE_UNIT_CLASSES`（クラス名をリンクで並べる）・`TXT_KEY_TRAIT_GOLDEN_AGE_UNITS_CHANGE`。
- Python: `CvTraitInfo.getNumGoldenAgeUnitClasses()`・`getGoldenAgeUnitClass(i)`・`isGoldenAgeUnitClass(iUnitClass)`・`getGoldenAgeUnitsChange()`

## `TraitInfo/NearbyCityCommerce`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-26（パカル2世の案）。
- 子要素: `iRange`（タイルの範囲）、`CommerceChanges`（`<iCommerce>` は金・研究・文化・諜報の順）。
- 自分の各都市に、`iRange` タイル以内にある自分のほかの都市 1 つにつき、商業 +N。
- 距離は `plotDistance`（都市圏と同じ形。範囲 3 なら 37 タイル）。
- 別の大陸・海の向こうの都市も数える。自分自身は数えない。
- v2 から `CityEffects/CityEffect` の中にも書ける。そのときは `CityCondition` を満たす都市だけが受け取る（数える相手の都市には条件をかけない）。志向の直下に書いたものは条件なしの項目として読む（`trait-cities.md` の `CityEffects`）。
- v1.0 の `bDoubleInCapital`（首都では 2 倍）は、v2 では同じ `NearbyCityCommerce` を持つ `CityCondition/bCapital` の項目をもう 1 つ足すのと同じに読み替え、v3 で削除した（2026-12-17）。
- 複数の志向・項目があるときは、項目ごとにその範囲で数えて足す（`sumTraitValues` ではなく項目のループ）。
- AI: 都市を建てる場所の評価に足す（`CvPlayerAI::AI_nearbyCityFoundValue`。新しい都市が条件を満たす項目は近くの都市の数だけ、近くの都市のうち条件を満たすものの数だけ）。持っていれば都市の間隔を詰める（`AI_foundValue` の `bDenseCities`）。
- 保存しない。商業の計算のたびに数え直す（`CvPlayer::getNearbyCityCommerce`。`CvCity::getBaseCommerceRateTimes100` で足す）。
- 都市が増減したら持ち主の全都市の商業を計算し直す（`CvCity::init` と `CvCity::kill` の `CvPlayer::updateNearbyCityCommerce`。占領・譲渡は kill と init なので両方の持ち主）。
- 遷都は `setCapitalCity` が新旧の首都の商業を計算し直す。志向の変化は `updateTraitDependents`。
- 既存のセーブでも効く。
- 都市の商業の内訳の行は「近隣の都市（志向）」（`TXT_KEY_MISC_HELP_NEARBY_CITY_COMMERCE`）。
- 説明文 `TXT_KEY_TRAIT_CITY_NEARBY_CITY_COMMERCE`（行末に条件。「（全都市で）」など。v2 で `TXT_KEY_TRAIT_NEARBY_CITY_COMMERCE`・`_CAPITAL` から替えた）。XML の値だけを使う。
- Python: なし（v2 で `CvTraitInfo.getNearbyCityRange()`・`getNearbyCityCommerce(i)`・`isNearbyCityDoubleInCapital()` を削除。項目の数は `getNumCityEffects()`）

## `TraitInfo/CapitalBuildingEffects`（`CapitalBuildingEffect`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-25。首都以外の都市にある `BuildingClassType` の建造物 1 つごとに、首都が無償の専門家 `iFreeSpecialist`・幸福 `iHappiness`・衛生 `iHealth`（どれも 0 以上）と、産出 `YieldChanges`・商業 `CommerceChanges`（2026-12-27）を得る。コードは `CvMultipleMasters.cpp`。使う指導者（`civ-design`）: 尚真王。
- 固有建造物も同じクラスとして数える。陳腐化した建造物と、首都の建造物は数えない（`CvPlayer::getBuildingClassCount`）。
- 計算のたびに現在の首都を見るので、遷都すると新しい首都に移る。建造物の数が変わると、首都の産出と商業を数え直し、市民の配置をやり直す（`CvPlayer::updateCapitalBuildingEffects`）。産出は `CvCity::getTraitYield`、商業は `getTraitCommerceTimes100` の一部。
- 建物クラスは志向のあとに読み込まれるので、`readPass3` で番号に変える。
- AI: 首都以外の都市で、その建造物の価値に、専門家 16・幸福 8・衛生 4・産出 6・商業 4 ずつを足す（`CvCityAI::AI_capitalBuildingValue`）。
- 説明文: `TXT_KEY_TRAIT_CAPITAL_BUILDING`・`_SPECIALIST`。都市の画面の内訳は `TXT_KEY_HAPPY_CAPITAL_BUILDINGS`・`TXT_KEY_MISC_GOOD_HEALTH_FROM_CAPITAL_BUILDINGS`・`TXT_KEY_MISC_HELP_CAPITAL_BUILDING_COMMERCE`（産出は「志向」の行）
- Python: `CvTraitInfo.getNumCapitalBuildingEffects()`・`getCapitalBuildingEffectClass(i)`・`getCapitalBuildingEffectSpecialist(i)`・`getCapitalBuildingEffectHappiness(i)`・`getCapitalBuildingEffectHealth(i)`・`getCapitalBuildingEffectYield(i, iYield)`・`getCapitalBuildingEffectCommerce(i, iCommerce)`
- 検証: `TRAIT_TEST_CAPITAL_BUILDING`
