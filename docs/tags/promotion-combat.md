# 昇進のタグ: 戦闘力

2026-11-28 に `docs/tags/promotion.md` から分けた。戦闘の相手・場所・状態による戦闘力の % のタグ。戦闘の結果（金・捕獲・経験値など）とそのほかの昇進のタグは `docs/tags/promotion.md`。

### `PromotionInfo/ConditionalCombat/iInBorders`

- ファイル: `CIV4PromotionInfos.xml`
- FFH2 と同じ名前（Civ5 のショショーニ）。
- 自国の領土（ユニットのいるタイルの持ち主が自分）にいるとき戦闘力 ○%。
- 攻撃でも防御でも、そのユニット自身のいるタイルで判定する（`CvUnit::getExtraCombatPercent` に足すので、ユニットの説明の「戦闘力 +○%」と戦闘の勝率の内訳にも含まれる）。
- ユニットごとの合計 `CvUnit::m_iCombatPercentInBorders` はセーブに保存せず、読み込み時に昇進から計算する。
- 説明文 `TXT_KEY_PROMOTION_COMBAT_PERCENT_IN_BORDERS`（「自国の領土で戦闘力+15%」）

### `PromotionInfo/ConditionalCombat/iOverseas`

- ファイル: `CIV4PromotionInfos.xml`
- 海外（ユニットのいるタイルが、持ち主の首都と別の地域）で戦闘力 %。
- `ConditionalCombat/iInBorders` と同じく、攻撃でも防御でも**ユニット自身のタイル**で判定する（`CvUnit::getExtraCombatPercent`）。
- 外洋はどの地域にも属さないので海外にならない。
- セーブしない値で、`updatePromotionCounts` で数え直す。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=13`

### `PromotionInfo/ConditionalCombat/iForeignTerritory`

- ファイル: `CIV4PromotionInfos.xml`
- 2026-12-22。マプチェのマロン襲撃隊のため（Civ6 から）。
- 他国の領土（ユニットのいるタイルの持ち主のチームがあり、自分のチームでない）にいるとき戦闘力 %。戦争中かどうかは問わない。属国・宗主国の領土も他国に数える。持ち主のないタイルでは効かない。
- `ConditionalCombat/iInBorders` と同じく、攻撃でも防御でも**ユニット自身のタイル**で判定する（`CvUnit::getExtraCombatPercent`）。
- セーブしない値で、`updatePromotionCounts` で数え直す。
- 説明文 `TXT_KEY_PROMOTION_COMBAT_PERCENT_FOREIGN_TERRITORY`（「他国の領土で戦闘力+20%」）
- Python は `CvPromotionInfo.getCombatPercentForeignTerritory()`
- キャッシュの形式: `CvPromotionInfo` `uiFlag=34`

### `PromotionInfo/ConditionalCombat/iCoastal`

- ファイル: `CIV4PromotionInfos.xml`（`iForeignTerritory` の次）
- 2026-12-24。北条時宗の「異国警固」のため（Civ6 の時宗の「神風」から）。
- 海に面した陸にいる陸のユニットと、近海にいる船の戦闘力 %。
  - 陸: 10 タイル以上の水域に面したタイル（`CvPlot::isCoastalLand`。港の都市も）。
  - 水上: 近海（`SHALLOW_WATER_TERRAIN`）で、同じ広さの水域。湖と外洋では効かない。都市に入っている船は、陸の判定になる。
- 攻撃でも防御でも**ユニット自身のタイル**で判定する（`iForeignTerritory` と同じ。`CvUnit::getCoastalCombatPercent`、`getExtraCombatPercent` から）。船から上陸して攻撃する陸のユニットは、近海の船の上なら効く。
- 領土は問わない（他国の海岸でも効く）。航空ユニットには効かない。
- セーブしない値で、`updatePromotionCounts` で数え直す。
- 説明文 `TXT_KEY_PROMOTION_COASTAL_COMBAT_PERCENT`
- Python は `CvPromotionInfo.getCoastalCombatPercent()`
- キャッシュの形式: `CvPromotionInfo` `uiFlag=42`
- 検証: `PROMOTION_TEST_COASTAL`

### `PromotionInfo/ConditionalCombat/iFlatland`

- ファイル: `CIV4PromotionInfos.xml`
- 2026-12-24。スー族の騎兵のため。
- 平地での戦闘で戦闘力 %。平地は、丘陵・山・水域でなく、防御ボーナスのある地形の特徴（森林・ジャングル）のないタイル（`CvPlot::isOpenFlatland`）。氾濫原・オアシスは平地に入る。**平地の都市も入る**（BtS の丘陵の補正が丘陵の都市に効くのと同じ）。
- 判定するのは**攻撃されたタイル**（防衛する側のいるタイル）。攻撃でも防御でも効く。`iInBorders` などの「ユニット自身のタイル」とは違い、BtS の `iHillsAttack`・`iHillsDefense` と同じ（`CvUnit::maxCombatStr`）。
- 丘陵を苦手にするには、BtS の `iHillsAttack`・`iHillsDefense` に負の値を書く。
- セーブしない値で、`updatePromotionCounts` で数え直す。
- 説明文 `TXT_KEY_PROMOTION_FLATLAND_COMBAT`、戦闘の勝率の説明 `TXT_KEY_COMBAT_PLOT_FLATLAND_MOD`（「平地: +20%」）。
- Python は `CvPromotionInfo.getFlatlandCombatPercent()`
- キャッシュの形式: `CvPromotionInfo` `uiFlag=38`

### `PromotionInfo/ConditionalCombat/iFlatlandWithdrawal`

- ファイル: `CIV4PromotionInfos.xml`
- 2026-12-24。スー族の「クーを数える」のため。戦闘力ではなく、撤退率（ゲーム内の表示は「退却のチャンス」）を変える。
- **攻撃するとき**だけ、攻撃されたタイルが平地（`iFlatland` と同じ `CvPlot::isOpenFlatland`。平地の都市も入る）なら、撤退率に足す %。BtS の `iWithdrawalChange` は地形を選べず、いつも足される。
- 足した合計は `MAX_WITHDRAWAL_PROBABILITY`（90）まで。元の撤退率も 90 で切り捨てる（2026-12-30）。負の値も書ける（0 で止まる）。
- 水上（船）から攻撃する陸のユニットは、BtS と同じく撤退できない。
- `CvUnit::getWithdrawalProbabilityAgainst(pAttackedPlot)` が `withdrawalProbability()` に足す。使うのは `resolveCombat`（撤退の判定と、側面攻撃の巻き添えの計算）、AI の `AI_attackOdds`（攻撃するかどうかの勝率）と `AI_sacrificeValue`（先に攻撃するユニット選び）、戦闘の勝率の説明の「退却」の行。
- ユニットの説明の「退却のチャンス」は、攻撃先が決まっていないので変わらない（昇進の説明に出る）。`isPromotionValid` の上限の判定にも入れない。
- 撤退したときに何かを起こすには、昇進の `Actions` の `OnWithdraw` を使う（経験値は `iExperience`。BtS の撤退の経験値 1 に足される）。
- セーブしない値で、`updatePromotionCounts` で数え直す。
- 説明文 `TXT_KEY_PROMOTION_FLATLAND_WITHDRAWAL`
- Python は `CvPromotionInfo.getFlatlandWithdrawal()`
- キャッシュの形式: `CvPromotionInfo` `uiFlag=40`

### `PromotionInfo/ConditionalCombat/iBarbarian`

- ファイル: `CIV4PromotionInfos.xml`
- 2026-12-24。チンギスの志向（草原の統一）の見直しから。
- 蛮族（動物も）との戦闘で戦闘力 %。攻撃でも防御でも効く（`CvUnit::getBarbarianCombatModifier` を `maxCombatStr` で足す）。難易度による蛮族へのボーナス（`iBarbarianCombatModifier`）とは別に足される。
- 国籍秘匿のユニット（私掠船など）は蛮族として扱わない（ユニットの持ち主で見る）。
- セーブしない値で、`updatePromotionCounts` で数え直す。
- 説明文 `TXT_KEY_PROMOTION_BARBARIAN_COMBAT`、戦闘の勝率の説明 `TXT_KEY_COMBAT_PLOT_BARBARIAN_MOD`（「対蛮族: +25%」）。
- Python は `CvPromotionInfo.getBarbarianCombatPercent()`
- キャッシュの形式: `CvPromotionInfo` `uiFlag=39`

### `PromotionInfo/ConditionalCombat/iOtherReligion`、`ConditionalCombat/iStateReligionCityAttack`

- ファイル: `CIV4PromotionInfos.xml`
- 異教徒との戦闘のボーナス。
- `ConditionalCombat/iOtherReligion`: 持ち主に国教があり、戦う相手の文明の国教がそれと違う（国教なしも違う扱いなので蛮族にも効く）ときの戦闘力 %。
- 攻撃でも防御でも効く（兵科ボーナスと同じく、両方のユニットがわかっている戦闘で `CvUnit::maxCombatStr` に足す）。
- `ConditionalCombat/iStateReligionCityAttack`: 持ち主の国教が広まっている都市を攻撃するときの都市攻撃 %（`iCityAttack` と同じ位置）。
- 持ち主に国教がなければどちらも効かない。
- 戦闘のオッズの説明に行を出す（BtS の `CombatDetails` は exe と共有の構造体なので変えていない）。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=14`

### `PromotionInfo/ConditionalCombat/BuildingCombatPercents`、`ConditionalCombat/iBuildingCombatMaxPercent`

- ファイル: `CIV4PromotionInfos.xml`
- 自国の建物の数に応じた戦闘力 %。
- `<BuildingCombatPercent>` を何個でも書け、各項目は `BuildingClassType` か `SpecialBuildingType` のどちらか（両方書けば建物クラス）+ `iCombatPercent`（建物 1 つあたり）+ `bStateReligion`（省略時 0）。
- 数えるのは持ち主の全都市の建物（`CvPlayer::getNumActiveBuildingsForCombat`）。
- 特殊建造物は、既定の建物（`DefaultBuilding`）がその特殊建造物に属する建物クラスをすべて合計する（`SPECIALBUILDING_TEMPLE` なら 7 宗教の寺院）。
- **陳腐化した建物は数えない**（`CvPlayer::getBuildingClassCount` が `processBuilding` で陳腐化した建物を除くため）。
- 陳腐化させない志向（`bIgnoreBuildingObsolescence`・`NoObsoleteBuildingClasses`・`NoObsoleteSpecialBuildings`）で残っている建物は数える。
- `bStateReligion`: 既定の建物の宗教（`ReligionType`、なければ `PrereqReligion`）が持ち主の国教と同じ建物クラスだけを数える。
- 国教がなければ 0、宗教のない建物クラスに付けると常に 0。
- `ConditionalCombat/iBuildingCombatMaxPercent`（省略時 -1 = 上限なし）: その昇進の項目の合計の上限。
- 複数の昇進を持てば、昇進ごとに上限をかけてから足す。
- 攻撃でも防御でも、場所を問わず効く（`CvUnit::getExtraCombatPercent` に足すので、ユニットの説明の「戦闘力 +○%」と戦闘の勝率の内訳に含まれる）。
- 数はそのつど数える（`CvUnit::getBuildingCombatPercent`）ので、建物が増減するとすぐ変わる。
- 持っている昇進の数（`m_iBuildingCombatCount`）はセーブせず、`updatePromotionCounts` で数え直す。
- 建物クラス・特殊建造物は昇進より後に読み込まれるので `readPass3` で番号に変える（昇進の `readPass3` を呼ぶ位置を、資源の後から建物クラスの後に移した）。
- 説明文 `TXT_KEY_PROMOTION_BUILDING_COMBAT`（「自国の兵舎 1つにつき戦闘力+5%」。建物クラスは既定の建物へのリンク、特殊建造物はリンクなし）・`_STATE_RELIGION`（「（国教のもの）」）・`_MAX`（「自国の建造物による戦闘力は最大+20%」）、ユニットのマウスオーバーの戦闘力の行に `TXT_KEY_UNIT_BUILDING_COMBAT_NOW`（「（うち建造物から+8%）」）。
- AI の評価は変えていない（戦闘力には含まれる）。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=19`。
- Python は `CvPromotionInfo.getNumBuildingCombatPercents()` / `getBuildingCombatBuildingClass(i)` / `SpecialBuilding(i)` / `Percent(i)` / `isBuildingCombatStateReligion(i)` / `getBuildingCombatMaxPercent()`、`CyUnit.getBuildingCombatPercent()`

### `PromotionInfo/ConditionalCombat/Encirclement`（`iSidePercent`・`iRearPercent`・`iMaxUnitsPerPlot`）

- ファイル: `CIV4PromotionInfos.xml`
- 2026-11-26。包囲と支援（Civ6 の側面攻撃・支援ボーナスを Civ4 向けにしたもの）。シャカの「牛の角の陣」用。
- 中心のタイルの周囲 8 タイルのうち、攻撃側のいるタイルを除く 7 タイルにいる、自分と同じチームのユニットを数える。中心は、攻撃するときは守る側のタイル、守るときは自分のタイル。
- 攻撃側のいるタイルから見て中心の向こう側の 3 タイル（135° と 180°）が背後で、1 体につき `iRearPercent`。残りの 4 タイルが横で、1 体につき `iSidePercent`。
- 1 タイルで数えるのは `iMaxUnitsPerPlot` 体まで（省略時 -1 = 上限なし）。全体の上限はない（1・2・10 なら横 4 × 10% + 背後 3 × 20% で最大 +100%）。
- 数えるユニット: 戦闘力が 1 以上（`canFight`）、自分と同じ種類（`DomainType`。陸なら陸、海なら海。航空は数えない）、輸送中でない（`isCargo`）。移動を終えたユニット、要塞化・負傷したユニットも数える。同盟国・属国のユニットは数えない。
- 攻撃でも防御でも同じ値が効く。攻撃側の値は `CvUnit::maxCombatStr` の攻撃側の補正（未知の守備側への見積もりにも入る）、守る側の値は既知の攻撃側に対する補正に足す。都市への攻撃、都市での防御にも効く。
- 複数の昇進を持てば % は合計し、1 タイルの体数の上限は最も大きいもの（どれかが -1 なら上限なし）。
- 数はそのつど数える（`CvUnit::getEncirclementPercent`）。持っている昇進の数（`m_iEncirclementCount`）はセーブせず、`updatePromotionCounts` で数え直す。
- 戦闘の勝率の内訳に `TXT_KEY_COMBAT_PLOT_ENCIRCLEMENT_MOD`（攻撃側「包囲 +30%（横 10%、後 20%）」）・`TXT_KEY_COMBAT_PLOT_SUPPORT_MOD`（守る側「支援 …」）。昇進の説明文 `TXT_KEY_PROMOTION_ENCIRCLEMENT`・`_MAX`。
- BtS の `FlankingStrikes`（騎乗ユニットの側面攻撃）とは別物なので、名前を `ConditionalCombat/Encirclement` にした。
- AI の評価は変えていない（勝率の計算には含まれる）。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=20`。
- Python は `CvPromotionInfo.getEncirclementSidePercent()` / `getEncirclementRearPercent()` / `getEncirclementMaxUnitsPerPlot()`、`CyUnit.getEncirclementPercent(pCenter, pFront)`（中心のタイルと攻撃側のタイル）

### `PromotionInfo/ConditionalCombat/Facing`（`iFrontPercent`・`iSidePercent`・`iRearPercent`）と `COMMAND_TURN`

- ファイル: `CIV4PromotionInfos.xml`（`Encirclement` の次）
- 2026-12-25（フィリッポス2世のサリッサ。検証用の昇進の名前は「正面戦士」）。守るとき、攻撃してきた相手のいる方向で戦闘力が変わる。
- 正面の 3 タイル（向いている方向とその両隣）から攻撃されると `iFrontPercent`、真横の 2 タイルなら `iSidePercent`、背後の 3 タイルなら `iRearPercent`。どれも省略すると 0 で、負の値も書ける。
- 効くのは守るときだけ。都市の中と、隣でないタイルからの攻撃では効かない。砦では効く。
- 向きは BtS がユニットごとに持っている値（`CvUnit::m_eFacingDirection`。BtS のデータとしてセーブされる）で、BtS では `bLineOfSight` のユニットの視界にしか使われていない。
  - 動くと、動いた方向を向く。作られたばかりのユニットは南を向く。
  - 攻撃したユニットは相手の方を向く。
  - この昇進を持つユニットが攻撃されると、**戦闘のあとで**相手の方を向く（`CvUnit::turnToAttacker`）。ほかのユニットは BtS のとおり戦闘の前に向き直る。だから、片側から攻撃して振り向かせ、反対側から背後を突ける。
- `COMMAND_TURN`（「向きを変える」のボタン。`CIV4CommandInfos.xml`）:
  - 昇進を持つユニットを選ぶと出る。押してからタイルを選ぶと、その方向を向く。遠くのタイルでもよい。選んでいるユニットのうち、昇進を持つもの全部に効く。
  - 残りの移動力をすべて使う（動いた扱いなので、そのターンは回復も要塞化も進まない）。都市の中・輸送中・移動力がないときはできない。
  - タイルを選ぶ仕組みは `INTERFACEMODE_PYTHON_PICK_PLOT`（施設の `bFromAdjacentPlot` と同じ。`CvGame::handleTurnPlotPicked`）。
- 表示:
  - 昇進を持つユニットを選ぶと、正面の 3 タイルが緑、背後の 3 タイルが赤になる。向きを選んでいるあいだは周りの 8 タイルが白くなる。
  - ユニットの説明に「正面: 北東」（見えているユニットなら敵のものも）。
  - 勝率の内訳に「正面への攻撃: +50%」「真横への攻撃: …」「背後への攻撃: −50%」。
- 守り手を選ぶとき（`isBetterDefenderThan`）も、この補正を含めて比べる。向きの違うユニットを重ねておくと、攻撃される側を向いたものが守る。
- AI:
  - ターンの終わり（`CvGame::updateMoves` から `CvPlayerAI::AI_turnUnits`）に、まだ動けるユニットを 2 タイル以内の敵の方へ向ける。得が戦闘力の 25%（もう動いたユニットは 10%）に満たなければ向けない。同じタイルに昇進を持つユニットが重なっていれば、別々の方向を受け持つ。
  - 攻撃では、勝率の計算を通して背後を突く。囮で振り向かせることは考えない。
  - 昇進を選ぶときの価値は付けていない（`iAIWeight` を使う）。
- 昇進が複数あれば値を合計する。合計はセーブせず、`updatePromotionCounts` で数え直す。
- コード: `CvFacing.cpp`。キャッシュの形式: `CvPromotionInfo` `uiFlag=44`。
- 説明文: `TXT_KEY_PROMOTION_FACING_*`・`TXT_KEY_COMBAT_PLOT_FACING_*_MOD`・`TXT_KEY_UNIT_FACING`・`TXT_KEY_COMMAND_TURN*`。方向の名前は `TXT_KEY_RELOCATE_DIRECTION_*`。
- Python: `CvPromotionInfo.getFacingFrontPercent()`・`getFacingSidePercent()`・`getFacingRearPercent()`、`CyUnit.isFacingCombat()`・`getFacingCombatPercent(pFrom)`（`pFrom` は攻撃してくる側のタイル）・`turnTo(eDirection)`（移動力をすべて使う）
- 検証: `PROMOTION_TEST_FACING`・`TRAIT_TEST_FACING`

### `PromotionInfo/ConditionalCombat/iGoldenAgeAdvantage`

- ファイル: `CIV4PromotionInfos.xml`
- 2026-11-26（ペルシャの案）。
- ユニットの持ち主が黄金期で、戦闘の相手のプレイヤーが黄金期でないときの戦闘力 %（`CvUnit::getGoldenAgeAdvantageCombatModifier`。`ConditionalCombat/iOtherReligion` と同じく、攻撃・防御の両方で `maxCombatStr` に入る）。
- 蛮族は黄金期にならないので、自分が黄金期なら常に対象。
- 戦闘のたびに昇進の合計を数える（ユニットに値を持たせず、セーブしない）。
- 戦闘の内訳に「黄金期でない相手（自国は黄金期）: +N%」（`TXT_KEY_COMBAT_PLOT_GOLDEN_AGE_ADVANTAGE_MOD`）。
- 説明文 `TXT_KEY_PROMOTION_GOLDEN_AGE_ADVANTAGE_COMBAT`。
- 昇進のキャッシュの `uiFlag` 21。
- Python: `CvPromotionInfo.getGoldenAgeAdvantageCombatPercent()`

### `PromotionInfo/ConditionalCombat/AttackFromTerrains`、`ConditionalCombat/AttackFromFeatures`

- ファイル: `CIV4PromotionInfos.xml`
- 攻撃する側のいるタイルの地形・地形の特徴による攻撃の戦闘力 %（2026-11-28。ハンニバル）。
- 書式は `<AttackFromTerrain>` が `TerrainType` + `iAttackFromTerrain`、`<AttackFromFeature>` が `FeatureType` + `iAttackFromFeature`。
- 山岳は `TERRAIN_PEAK` で書く（その下の地形は数えない）。
- 丘陵は下の地形と `TERRAIN_HILL` の両方を数える。地形の特徴の分も足す。
- 持っている昇進の合計（`CvUnit::getAttackFromPlotPercent`。昇進の数は `m_iAttackFromPlotCount` で覚え、セーブしない）。
- 戦闘力の計算（`CvUnit::maxCombatStr` の攻撃する側の補正）に入るので、AI の勝率にも入る。
- 勝率の内訳に `TXT_KEY_COMBAT_PLOT_ATTACK_FROM_MOD`、昇進の説明に `TXT_KEY_PROMOTION_ATTACK_FROM`。
- Python は `CvPromotionInfo.getAttackFromTerrainPercent(i)` / `getAttackFromFeaturePercent(i)`、`CyUnit.getAttackFromPlotPercent(pPlot)`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=22`

### `PromotionInfo/ConditionalCombat/BonusCombatPercents`、`ConditionalCombat/iBonusCombatMaxPercent`

- ファイル: `CIV4PromotionInfos.xml`
- 持ち主がその資源を持つ数 1 つにつき戦闘力 %（2026-11-28。モンゴル）。
- 書式は `<BonusCombatPercent>` が `BonusType` + `iCombatPercent`。
- 数は `BonusAffinities` と同じく首都の交易網の中の数（`CvPlayer::getNumAvailableBonuses`。輸入も含む）。
- `ConditionalCombat/iBonusCombatMaxPercent` は昇進ごとの合計の上限（省略・-1・0 なら上限なし）。昇進が複数あれば、それぞれの値を足す。
- 追加の戦闘力（`CvUnit::getExtraCombatPercent`）に含めるので、そのつど計算され、資源の数が変わるとすぐに変わる。
- ユニットのマウスオーバーに `TXT_KEY_UNIT_BONUS_COMBAT_NOW`（「（うち資源から +N%）」）。
- 昇進の説明に `TXT_KEY_PROMOTION_BONUS_COMBAT`・`TXT_KEY_PROMOTION_BONUS_COMBAT_MAX`。
- 資源は昇進より後に読み込まれるので、`CvPromotionInfo::readPass3` で番号に変える。
- Python は `CvPromotionInfo.getBonusCombatPercent(i)` / `getBonusCombatMaxPercent()`、`CyUnit.getBonusCombatPercent()`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=22`

### `PromotionInfo/ConditionalCombat/iWarWeariness`、`ConditionalCombat/iWarWearinessMax`

- ファイル: `CIV4PromotionInfos.xml`
- その相手との厭戦感情による戦闘力 %（2026-11-28。ブーディカ。最初は志向のタグにしたが、コミット前に昇進に移した）。
- 厭戦感情（`CvTeam::getWarWeariness`）を、それが生むはずの不満の割合（%）にする（`CvPlayer::getWarWearinessAngerPercentAgainst`）:
  - `updateWarWearinessPercentAnger` と同じ計算だが、相手のチームだけ
  - 相手の `iEnemyWarWearinessModifier` は入れない
  - 自分の志向・社会制度・建物の `iWarWearinessModifier` をかける前（-100% でも数える）
  - 厭戦感情は不満が 0 でも数え続け、戦争中は少しずつ減り、和平で 99% 減る
- その割合 × `ConditionalCombat/iWarWeariness` / 100 が戦闘力 %。`ConditionalCombat/iWarWearinessMax` が上限（省略・-1・0 なら上限なし。昇進が複数あれば足すので、-1 は 0 として読む）。
- どちらも持っている昇進の合計（`CvUnit::getWarWearinessCombatModifier`。セーブせず読み込み時に数え直す）。
- 攻撃・防御のどちらでも効き、勝率の内訳に `TXT_KEY_COMBAT_PLOT_WAR_WEARINESS_MOD`。
- 昇進の説明に `TXT_KEY_PROMOTION_WAR_WEARINESS_COMBAT`・`_MAX`。
- Python は `CvPromotionInfo` の getter、`CyUnit.getWarWearinessCombatModifier(ePlayer)`、`CyPlayer.getWarWearinessAngerPercentAgainst(ePlayer)`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=22`

### `PromotionInfo/ConditionalCombat/iStrongerEnemy`

- ファイル: `CIV4PromotionInfos.xml`
- 軍事力が持ち主より上の文明との戦闘力 %（2026-11-28。フリードリッヒ。最初は志向のタグにしたが、コミット前に昇進に移した）。
- 軍事力は `CvPlayer::getPower`（ゲーム情報の画面の軍事力）。蛮族と同じチームは対象外。
- 持っている昇進の合計（`CvUnit::getStrongerEnemyCombatModifier`）。攻撃・防御のどちらでも効く。
- 勝率の内訳に `TXT_KEY_COMBAT_PLOT_STRONGER_ENEMY_MOD`、昇進の説明に `TXT_KEY_PROMOTION_STRONGER_ENEMY_COMBAT`。
- Python は `CvPromotionInfo.getStrongerEnemyCombatPercent()`、`CyUnit.getStrongerEnemyCombatModifier(ePlayer)`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=22`

### `PromotionInfo/ConditionalCombat/iFormerMaster`

- ファイル: `CIV4PromotionInfos.xml`
- 持ち主のチームの、現在とかつての宗主国のユニットとの戦闘力 %（2026-11-28。ワシントン。志向が `FreePromotionSets` の `bFreePromotionAllUnitCombats` で全戦闘ユニットに配る）。
- 属国は宗主国と戦争できないので、実際に効くのはかつての宗主国。
- かつての宗主国の記録: チームごとに、属国の状態が終わったとき（独立、降伏の解消、解放）にその宗主国を記録し、ずっと残す（`CvTeam::m_abFormerMaster`、`isFormerMaster`・`isMasterOrFormerMaster`。セーブに保存、`CvTeam` の `uiFlag=3`。古いセーブは記録なし）。
- 持っている昇進の合計（`CvUnit::getFormerMasterCombatModifier`）。攻撃・防御のどちらでも効く。
- 勝率の内訳に `TXT_KEY_COMBAT_PLOT_FORMER_MASTER_MOD`、昇進の説明に `TXT_KEY_PROMOTION_FORMER_MASTER_COMBAT`。
- Python は `CvPromotionInfo.getFormerMasterCombatPercent()`、`CyUnit.getFormerMasterCombatModifier(ePlayer)`、`CyTeam.isFormerMaster(eTeam)`・`isMasterOrFormerMaster(eTeam)`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=24`

### `PromotionInfo/ConditionalCombat/iRevenge`

- ファイル: `CIV4PromotionInfos.xml`
- 持ち主の都市を一度でも征服したことのあるプレイヤーのユニットとの戦闘力 %（2026-11-29 に志向の `iRevengeCombatPercent` から移した。ブーディカ）。
- 征服（`acquireCity` の `bConquest`）で都市を失ったとき、失った側の `CvPlayer` に奪った相手を記録する（`m_abCityConqueredBy`、`isCityConqueredBy`。セーブする、`CvPlayer` の uiFlag 11。取り返しても消えない）。
- 持っている昇進の合計（`CvUnit::getRevengeCombatModifier`）。攻撃・防御のどちらでも効く。
- 勝率の内訳に `TXT_KEY_COMBAT_PLOT_REVENGE_MOD`（「復讐」）、昇進の説明に `TXT_KEY_PROMOTION_REVENGE_COMBAT`。
- Python は `CvPromotionInfo.getRevengeCombatPercent()`、`CyUnit.getRevengeCombatModifier(ePlayer)`、`CyPlayer.isCityConqueredBy(ePlayer)`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=26`

### `PromotionInfo/ConditionalCombat/iJustWar`

- ファイル: `CIV4PromotionInfos.xml`（`iRevenge` の次）
- 2026-12-25（グロティウス）。正戦（志向の `JustWar`。`trait-diplomacy.md`）の相手のユニットとの戦闘力 %。大義 1 つごとに足すので、10 なら最大 +30%。
- 大義は、ユニットの持ち主が今の戦争で持っているもの（`CvPlayer::getJustWarCauses`）。持ち主に `JustWar` の志向がなければ効かない。攻撃・防御のどちらでも効く。
- 国籍を隠したユニットは蛮族として扱われるので、その相手には効かない。
- 勝率の内訳に `TXT_KEY_COMBAT_PLOT_JUST_WAR_MOD`（「正戦: +20%」）、昇進の説明に `TXT_KEY_PROMOTION_JUST_WAR_COMBAT`。
- Python は `CvPromotionInfo.getJustWarCombatPercent()`、`CyUnit.getJustWarCombatModifier(ePlayer)`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=43`
- 検証: `PROMOTION_TEST_JUST_WAR`

### `PromotionInfo/ConditionalCombat/CivicCombatPercents`（`CivicType`・`iCombatPercent`・`bNotOwnCivic`）

- ファイル: `CIV4PromotionInfos.xml`（`iBonusCombatMaxPercent` の次）
- 2027-01-02（クロムウェル。v4）。その社会制度を採用しているプレイヤーのユニットとの戦闘力 %。攻撃・防御のどちらでも効く。
- `<CivicCombatPercent>` を何個でも書ける。当てはまる項目（区分が違う社会制度、複数の昇進）は足す。上限はない。
- `bNotOwnCivic`（省略時 0）: 1 なら、持ち主も同じ社会制度を採用している間は効かない。
- `ReplacedCivic` で置き換えた社会制度も、元の社会制度と同じに数える（相手も持ち主も。`CvPlayer::isCivicOrReplacing`）。
- 戦闘のたびに調べる（`CvUnit::getCivicCombatModifier`）ので、革命のとたんに変わる。AI の勝率の計算も同じ関数を通る。
- 蛮族には効かない。国籍を隠したユニットは蛮族として扱われるので、その相手にも効かない（`getCombatOwner`）。
- 指導者の `DislikedCivics`（AI の態度と採用のしやすさ。`building-civ.md`）とは別。両方ほしければ両方に書く。
- 社会制度は昇進の `readPass3()` より後に読み込まれるので、名前は文字列のまま持ち（キャッシュにも文字列で書く）、`readCivicCombatTypes()` で番号に変える。見つからない社会制度の項目は捨てる。
- 勝率の内訳に `TXT_KEY_COMBAT_PLOT_CIVIC_MOD`（「相手の社会制度: +20%」）、昇進の説明に `TXT_KEY_PROMOTION_CIVIC_COMBAT`・`TXT_KEY_PROMOTION_CIVIC_COMBAT_NOT_OWN`。
- Python は `CvPromotionInfo.getNumCivicCombats()`・`getCivicCombatCivic(i)`・`getCivicCombatPercent(i)`・`isCivicCombatNotOwnCivic(i)`、`CyUnit.getCivicCombatModifier(ePlayer)`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=50`
- 検証: `PROMOTION_TEST_CIVIC_COMBAT`（自動テスト `civicCombat`・`textsCivicCombat`）

### `PromotionInfo/ConditionalCombat/TechGap`（`iPerTech`・`iPerTechCost`・`iMax`）

- ファイル: `CIV4PromotionInfos.xml`
- 2026-12-11（マプチェの案。ユーザー）。相手のチームが持つ技術が持ち主のチームより多いほど、戦闘力が増える。
- 相手のほうが進んでいるときだけ効く。持ち主が進んでいるときは 0（遅れた側の底上げ）。
- `iPerTech`: 技術の個数の差 1 個につきの戦闘力 %。
- `iPerTechCost`: 持っている技術の費用の合計の差が、平均的な技術 1 個分につきの戦闘力 %。
  - 費用は XML の基本値（`CvTechInfo::getResearchCost`）。`CvTeam::getResearchCost` は難易度・都市の数・ゲーム速度で変わるので使わない。
  - 平均的な技術 1 個の費用 = 全技術の費用の合計 ÷ 技術の数（費用が 0 以下の技術は数えない）。
  - 差は 1/100 個分まで数える（切り捨て）。後ろの時代の技術の差ほど大きく効く。
- `iMax`: ユニットの合計の上限（省略・-1・0 なら上限なし。-1 は 0 として読む）。昇進が複数あれば、3 つとも足す。
- `iPerTech` と `iPerTechCost` の両方があれば、足してから上限をかける。
- 蛮族のチームも相手として数える（動物も蛮族のチーム）。持ち主と同じチームは対象外。
- 昇進を持つユニットだけ、戦闘のたびに全技術を数える（`CvUnit::getTechGapCombatModifier`）。攻撃・防御のどちらでも効き、AI の勝率の計算も同じ関数を通る。
- 持っている昇進の合計は `CvUnit::updatePromotionCounts` で数える（セーブしない）。
- 勝率の内訳に `TXT_KEY_COMBAT_PLOT_TECH_GAP_MOD`（「技術の差」）。
- 昇進の説明に `TXT_KEY_PROMOTION_TECH_GAP_PER_TECH_COMBAT`・`TXT_KEY_PROMOTION_TECH_GAP_PER_COST_COMBAT`・`TXT_KEY_PROMOTION_TECH_GAP_MAX`。
- Python は `CvPromotionInfo.getTechGapPerTech()`・`getTechGapPerTechCost()`・`getTechGapMaxPercent()`、`CyUnit.getTechGapCombatModifier(ePlayer)`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=31`

### `PromotionInfo/ConditionalCombat/iDefense`

- ファイル: `CIV4PromotionInfos.xml`
- そのユニットが防衛するときの戦闘力 %（2026-11-29 に志向の `iDefenseCombatPercent` から移した）。
- 持っている昇進の合計（`CvUnit::getDefenseCombatPercent`）。`CvUnit::maxCombatStr` の防衛側の補正。
- 勝率の内訳の防衛側に `TXT_KEY_COMBAT_PLOT_DEFENSE_COMBAT_MOD`（「防衛」）、昇進の説明に `TXT_KEY_PROMOTION_DEFENSE_COMBAT`。
- Python は `CvPromotionInfo.getDefenseCombatPercent()`、`CyUnit.getDefenseCombatPercent()`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=26`

### `PromotionInfo/ConditionalCombat/AttitudeCombatPercents`

- ファイル: `CIV4PromotionInfos.xml`
- 2026-11-26 に志向のタグとして作り（ナポレオンの「対仏大同盟」。嫌われるほど強い）、2026-11-29 に昇進へ移した。
- `<AttitudeCombatPercent>`（`AttitudeType`・`iCombatPercent`）を何個でも書き、最後に `<iMaxPercent>`（省略可。省略すると -1 = 上限なし）を書く。
- 持ち主に、その態度を持つ AI の文明 1 つにつき戦闘力 ○%（マイナスも可）。攻撃でも防御でも効く。
- 数えるのは、生きていて出会っている AI の文明。人間・蛮族・自分のチームのメンバーは数えない。態度は外交画面に出るもの（`AI_getAttitude` の既定。属国は友好的になる）。
- 昇進ごとに合計してから `iMaxPercent` で頭打ちにし、昇進どうしを足す（`CvUnit::getAttitudeCombatPercent`）。
- 戦闘のたびに数えると重いので、態度ごとの文明の数を `CvPlayer::m_aiAttitudeCombatCount` に持つ（`CvPlayer::updateAttitudeCombatCounts`。蛮族以外の全プレイヤーの分）。数え直すのは次のとき:
  - そのプレイヤーのターンの初め（`CvPlayer::doTurn`）
  - 宣戦と講和のあと、全プレイヤー（`CvTeam::declareWar`・`makePeace`。宣戦は「宣戦された」の記憶が付いたあとなので、宣戦した直後の攻撃から効く）
  - それ以外の態度の変化（要求を断る、宗教・社会制度を変える、新しい文明と出会うなど）は次のターンの初めまで待つ
- 数はセーブに入る（`CvPlayer` の `uiFlag` 20）。ロードのときに数え直すと、ターンの途中のセーブの前後で戦闘力が変わるため。
- `CvUnit::getExtraCombatPercent` に足す。ユニットの説明の「戦闘力 +X%」に「（うち AI の態度から+X%）」（`TXT_KEY_UNIT_ATTITUDE_COMBAT_NOW`）。
- 戦闘の勝率の内訳では「戦闘力により」の行から除き、態度ごとに 1 行「「いらだっている」の文明より: +10%」（`TXT_KEY_COMBAT_PLOT_ATTITUDE_STRENGTH`）。上限で削られた分は「上限を超えた分: -X%」（`TXT_KEY_COMBAT_PLOT_ATTITUDE_CAP`）。
- 昇進の説明は態度ごとに `TXT_KEY_PROMOTION_ATTITUDE_COMBAT`（「激怒している AI の文明 1 つにつき戦闘力+20%」）、上限は `TXT_KEY_PROMOTION_ATTITUDE_COMBAT_MAX`（「AI の態度による戦闘力は最大+60%」）。
- Python: `CvPromotionInfo.getAttitudeCombatPercent(eAttitude)`・`getAttitudeCombatMaxPercent()`、`CyUnit.getAttitudeCombatPercent()`、`CyPlayer.getAttitudeCombatCount(eAttitude)`
- キャッシュの形式: `CvPromotionInfo` `uiFlag=27`

### `PromotionInfo/ConditionalCombat/iAnarchy`、`iGoldenAge`

- ファイル: `CIV4PromotionInfos.xml`
- 2026-11-29。持ち主が無政府期間中（`iAnarchy`）・黄金期中（`iGoldenAge`）の間だけの戦闘力 %。攻撃でも防御でも効く。
- 志向の `iCombatPercent` を `ConditionalFreeTraits` の `bAnarchy`・`bGoldenAge` で付け外ししていた形（フランスの革命・黄金帝国）の代わり。昇進はいつも付いたままで、効果だけがその間に出る。
- 持っている昇進の合計を `CvUnit::getExtraCombatPercent` に足し、そのつど `CvPlayer::isAnarchy`・`isGoldenAge` を見るので、今いるユニットにもすぐ効く（`CvUnit::getAnarchyCombatModifier`・`getGoldenAgeCombatModifier`）。ユニットの説明の戦闘力に含まれる。
- 戦闘の勝率の内訳では「戦闘力により」の行から除き、「無政府状態: +X%」（`TXT_KEY_COMBAT_PLOT_ANARCHY_MOD`）・「黄金期: +X%」（`TXT_KEY_COMBAT_PLOT_GOLDEN_AGE_MOD`）の行に出す。
- 昇進の説明に `TXT_KEY_PROMOTION_ANARCHY_COMBAT`・`TXT_KEY_PROMOTION_GOLDEN_AGE_COMBAT`。
- 黄金期でない相手に対してだけ効く `iGoldenAgeAdvantage` とは別のタグ。
- Python は `CvPromotionInfo.getAnarchyCombatPercent()`・`getGoldenAgeCombatPercent()`、`CyUnit.getAnarchyCombatModifier()`・`getGoldenAgeCombatModifier()`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=28`

### `PromotionInfo/ConditionalCombat/iConqueredCityAttack`

- ファイル: `CIV4PromotionInfos.xml`
- 元の持ち主（建設した文明）と今の持ち主が違う都市を攻撃するときの都市攻撃 %（2026-11-30。ド・ゴールの解放者）。
- 自分が建設して奪われた都市にも、ほかの文明どうしの戦争で奪われた都市にも効く。
- `iCityAttack`・`iStateReligionCityAttack` と同じ位置（`CvUnit::maxCombatStr`）なので、AI の勝率の予測にも入る。
- 戦闘のオッズの説明に `TXT_KEY_COMBAT_PLOT_CONQUERED_CITY_MOD`、昇進の説明に `TXT_KEY_PROMOTION_CONQUERED_CITY_ATTACK`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=29`
- Python は `CvPromotionInfo.getConqueredCityAttack()`
