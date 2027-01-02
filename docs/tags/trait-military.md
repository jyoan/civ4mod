# 志向のタグ（軍事）

ユニット・戦闘・征服・昇進・経験値・維持費。

## `TraitInfo/FreePromotionSets`

- ファイル: `CIV4TraitInfos.xml`
- `<FreePromotionSet>` を何個でも書ける。
- 各組は `<FreePromotions>`（省略不可）と、対象の指定を持つ。
- 対象は `<FreePromotionUnitCombats>`（既存と同じ書式の兵科）、`<FreePromotionUnitClasses>`（`UnitClassType` を何個でも。兵科のない労働者や開拓者も指定できる）、`<bFreePromotionNoUnitCombat>`（兵科のないユニットすべて: 労働者、開拓者、宣教師、幹部、偉人、スパイ、作業船など）のどれかに当てはまるユニットで、`<FreePromotionDomains>`（`DomainType` を何個でも）があれば、その領域のユニットだけに絞る（兵科やユニットクラスの指定にも効く）。
- 対象の指定はどれも省略可（`CvTraitInfo::isFreePromotionSetUnit`）。
- `<bFreePromotionAllUnitCombats>`（2026-11-28）: 兵科のあるユニットすべて（戦闘ユニット）。
  - `FreePromotionDomains` がなければ全領域（陸・海・空）、あれば その領域の戦闘ユニットだけ
  - ほかの対象の指定と併用でき、どれかに当てはまれば配る
  - 志向の説明文に `TXT_KEY_TRAIT_FREE_PROMOTION_ALL_UNIT_COMBATS`（「兵科のあるユニットすべて」）
  - 戦闘力の効果を志向から全戦闘ユニットに配るときに使う（ブーディカ・フリードリッヒ）
- 組の中の全昇進を対象に付与する。
- `<bFreePromotionExistingUnits>`（2026-12-30）: ゲームの途中でその志向を得たとき、**今いるユニット**にも組の昇進を付ける（`CvPlayer::applyTraitPromotionsToUnits`。志向の説明文に「（すでにいるユニットにも）」）。書かなければ、これから生産するユニットだけ。志向を失っても外さない。指揮官の戦術の普及のために足した（[Commander](#traitinfocommander)）。
- 既存の `FreePromotions` / `FreePromotionUnitCombats` と併用可。
- 付与はユニット生成時（既存のセーブでも新しいユニットには効く）。
- その兵科が本来取れる昇進かはチェックしない

## `TraitInfo/UnitCombatFreeExperiences`、`UnitCombatProductionModifiers`（`CivicInfo` にも同名タグ）

- ファイル: `CIV4TraitInfos.xml`、`CIV4CivicInfos.xml`
- 兵科ごとの新ユニットの経験値（建物の同名タグと同じ書式: `UnitCombatType` + `iExperience`）と、兵科ごとのユニット生産 %（`UnitCombatType` + `iProductionModifier`）。
- 既存の `iFreeExperience` / `iMilitaryProductionModifier` に上乗せされる。
- `CvPlayer::getUnitCombatFreeExperience()` / `getUnitCombatProductionModifier()` が「持っている志向 + 今の社会制度」を**そのつど合計**するので、セーブデータは変わらず、社会制度の切り替えも既存のセーブもそのまま反映される。
- 経験値は都市で生産したユニットだけ。
- 生産の内訳では、志向の分は既存の志向の行に含め、社会制度の分は `TXT_KEY_MISC_HELP_PROD_CIVIC_UNITCOMBAT` の行で表示

## `ExtraTrainedUnits`（`ExtraTrainedUnit`）（`TraitInfo`・`BuildingInfo`）

- ファイル: `CIV4TraitInfos.xml`、`CIV4BuildingInfos.xml`。コードは `CvExtraTrainedUnits.cpp`
- 2027-01-02（スキタイの「義兄弟の杯」のため。元は Civ6 のスキタイと、FFH2 の Warrens の `iDuplicateUnit`）。都市がユニットを生産で完成させると、同じ型のユニットがさらに付いてくる。志向なら持ち主の全都市、建物ならその都市（陳腐化していない間）で効く。
- 対象の絞り込み（どれも省略できる）:
  - `UnitCombats`（兵科）・`UnitClasses`（ユニットの種類）・`UnitTypes`（ユニットそのもの。固有ユニットだけを指せる）: **どれか 1 つに当てはまれば対象**。3 つとも省略すれば全ユニット
  - `Domains`: 上に加えて、この領域のユニットだけに絞る
  - 世界・チーム・国家ユニット（`isLimitedUnitClass`。宣教師も）は、書いてあっても対象にならない
- 値:
  - `iExtraUnits`: 付いてくる数（**省略すると 1**）
  - `iEveryTimes`: N 体生産するごとに 1 回（0・1・省略は毎回）。回数は志向ならプレイヤー全体、建物なら都市ごとに数える。`Actions` の回数の控え（`CvActionRecordList`）に、`Actions` が使わない負の番号（-1 から）で入れるので、セーブの形式は変わらない
  - `iCostPercent`: 対象のユニットの生産コスト ○%（`iEveryTimes` で付いてこない回も同じ）。志向の分は `iUnitCostModifier` と足し算（`CvPlayer::getProductionNeeded`）、建物の分はそのあとに掛ける（`CvCity::getProductionNeeded`）
  - `iExperiencePercent`: 付いてくるユニットが受け取る、都市の経験値の割合 %（省略すると 0）。緊急生産の経験値（`Hurrys/iExperience`）は入らない。都市の無償の昇進は割合に関係なく付く
- 付いてくるユニットは、生産したユニットと同じ役割（`UnitAI`）で、集合地点に向かい、次のターンから動ける。生産の出来事（`PyOnUnitBuilt`・`OnUnitBuilt`）と `iCostGrowthPercent` の数には入らない。徴兵・イベント・`Actions` で作ったユニットには付かない。
- **別の型**のユニットを付けたいときは、`Actions` の `OnUnitBuilt` と `Do/UnitClasses` を使う（経験値は付かない）。
- AI: ユニットを選ぶとき、コストあたりの数が増える分の半分だけ価値を上げる（2 倍なら ×1.5。`AI_extraTrainedUnitsValue`）。建物は、その都市で作れる軍事ユニットのうち対象になる割合（すべて 2 倍なら +100）を足す（`AI_extraTrainedUnitsBuildingValue`）。
- 説明文: `TXT_KEY_EXTRA_TRAINED_UNITS`（`_EVERY`・`_ANY`・`_EXPERIENCE`・`_COST`）。都市画面のユニットの説明に「完成すると、同じユニットをもう○体得る」（`TXT_KEY_UNIT_EXTRA_TRAINED_UNITS`。次の 1 体で付いてくるときだけ）、完成したときに人間へのメッセージ（`TXT_KEY_MISC_EXTRA_TRAINED_UNITS`）。
- `UnitTypes` はユニットが志向・建物より後に読み込まれるので、文字列で持ち、`resolveTraitWorkshopTypes` で番号に変える（知らない名前はエラーの窓が出る）。キャッシュの形式: `CvBuildingInfo` `uiFlag=30`
- Python: `CvTraitInfo`・`CvBuildingInfo` の `getExtraTrainedUnitsPercent(eUnit)`（100 体につき何体付くか）・`getExtraTrainedUnitsCostPercent(eUnit)`、`CyCity.getExtraTrainedUnitsPercent(eUnit)`・`getNextExtraTrainedUnits(eUnit)`

## `TraitInfo/UnitCombatUpgradeDiscounts`（`CivicInfo` にも同名タグ）

- ファイル: `CIV4TraitInfos.xml`、`CIV4CivicInfos.xml`
- 兵科ごとのアップグレード費用の割引率 %（`UnitCombatType` + `iUpgradeDiscount`。マイナスで割増）。
- **アップグレード元**のユニットの兵科で判定する。
- ユニットの昇進による割引と、志向・社会制度の割引を**足し算**して 1 回で引く（`CvUnit::upgradePrice`）。
- 合計 100% 以上で無料。
- 上と同じくそのつど合計（`CvPlayer::getUnitCombatUpgradeDiscount()`）。
- 説明文では費用の増減として「-50%」のように表示（`TXT_KEY_UNITCOMBAT_UPGRADE_COST_MODIFIER`）

## `TraitInfo/UpgradeAnywhereUnitCombats`（`CivicInfo`・`BuildingInfo` にも同名タグ）

- ファイル: `CIV4TraitInfos.xml`、`CIV4CivicInfos.xml`、`CIV4BuildingInfos.xml`
- 各 `<UpgradeAnywhereUnitCombat>` は `UnitCombatType` + `bUpgradeAnywhere` + 省略可の `bExcludeEnemyTerritory`（既定 0）。
- その兵科（アップグレード元）は**自チームの領土外でもアップグレードできる**。
- `bExcludeEnemyTerritory=1` なら交戦中のチームの領土では不可。
- 有効になるのは「その志向を持つ」「その社会制度を採用中」「その建物を（陳腐化していない状態で）どこかの都市に持つ」のいずれか。
- 複数が許可している場合、1 つでも「敵国でも可」なら敵国でも可。
- 緩めるのは「領土内にいること」（`CvUnit::isReadyForUpgrade`）と「最寄りの都市が同じ大陸・水域にあること」（`CvUnit::getUpgradeCity` の非探索時）の 2 点だけで、移動力・費用・最寄りの自チーム都市でアップグレード先を生産できること（海洋は沿岸都市）は従来どおり必要。
- 読み込みは 3 つの値を持つので、共通関数 `readUpgradeAnywhereUnitCombats()`（`CvInfos.cpp`）を使う

## `TraitInfo/iUnitCostModifier`、`iBuildingCostModifier`

- ファイル: `CIV4TraitInfos.xml`
- すべてのユニット・すべての建物（不思議を含む）の生産コスト ○%（ex 氏の CivGoldEmpires の丘陵志向・森林志向・卸売商。CGE は Python の `getUnitCostMod` / `getBuildingCostMod` で処理している）。
- `CvPlayer::getProductionNeeded` で、BtS の補正（ゲーム速度・開始時代・AI の難易度、ユニットは開拓者などの追加コストも）の後に掛ける（-100 以下で 0、コストは最低 1）。
- 生産コストから計算するアップグレードの費用・資金での購入の費用も変わる。
- 生産の速さ（`iMilitaryProductionModifier` など）とは別の値。
- 持っている志向の値の合計で、そのつど合計する（`CvPlayer::getUnitCostModifier()` / `getBuildingCostModifier()`）。
- 説明文は `TXT_KEY_TRAIT_UNIT_COST_MODIFIER`（「ユニットの生産コスト-20%」）・`TXT_KEY_TRAIT_BUILDING_COST_MODIFIER`

## `TraitInfo/BuildingCosts`

- ファイル: `CIV4TraitInfos.xml`（`iBuildingCostModifier` の次）
- 2026-12-24。ヴェネツィアの「リアルト」（大商人なしで企業の本社を建てる）のために作った。FFH2 の「志向が前提の、生産力で建てられる士官学校」と同じ考え方だが、建物を別に足さず、志向の側で値段を付ける。
- `<BuildingCost>`（`BuildingType` と `iCost`）のリスト。志向を持つプレイヤーには、その建物の生産コストが `iCost`（標準の速度の値。1 以上）になる。
- 自分のコストがない建物（`iCost` -1。企業の本社、聖廟、アカデミー、士官学校など、偉人が建てるもの）も、生産の一覧に出て建設できるようになる。偉人で建てる方法もそのまま使える。
- 変わるのは値段だけ。前提の技術・資源・宗教、世界で 1 つなどの条件は元のまま（企業の本社なら、技術、都市に資源があること、まだ設立されていないこと、競合する本社がないこと（`bNoCorporationCompetition` があれば問わない）、企業を禁じる社会制度でないこと）。
- 元からコストのある建物に書くと、その値段に置き換わる（高くも安くもできる）。複数の志向にあるときは、いちばん安い値。
- ゲーム速度・時代・難易度の補正と `iBuildingCostModifier` は、そのあとに掛かる。遺産の扱いの建物（企業の本社は世界遺産の扱い）には、遺産の生産の % も効く。資金や大技術者での緊急生産もできる。
- `BuildingType` で指定するので、固有の建物には、その建物の名前を書く。
- `CvPlayer::getBuildingProductionCost(eBuilding)`（`canConstruct` と `getProductionNeeded` が使う）。持っている志向をそのつど見るので、志向を得る・失うとすぐに変わる。志向を失うと、コストのない建物は生産の注文から消える（投じた生産力は BtS どおりに残り、減っていく）。
- AI は、BtS の企業の本社の評価（`AI_corporationValue`）で建てるかを決める。コストのない建物はスパイに壊されない（BtS のまま）。
- 説明文: 志向は `TXT_KEY_TRAIT_BUILDING_COSTS`（「生産力 600 で建設できる: …」。値段ごとに 1 行）、コストのない建物の説明に `TXT_KEY_BUILDING_TRAIT_COST`（「（志向の名前）: 生産力 600 で建設できる」）
- Python: `CvTraitInfo.getBuildingProductionCost(iBuilding)`（なければ 0）、`CyPlayer.getBuildingProductionCost(iBuilding)`（建設できなければ -1）
- 検証: `TRAIT_TEST_BUILDING_COSTS`

## `TraitInfo/iLandMovesChange`・`iSeaMovesChange`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-10（豊臣秀吉の中国大返し）。そのプレイヤーの陸上ユニット・艦船（非戦闘ユニットも含む）の移動力に足す。下の `GoldenAge` の同じ名前のタグと違い、いつも効く。
- 志向の合計。マイナスも書けるが、1 より下にはならない。移動力が 0 のユニットと航空ユニットは対象外。
- 「戦争が始まってから数ターン」のような期間つきの効果は、このタグを持つ志向を作り、フックから `gainTraitForTurns` で与える（例: `PyOnWarDeclared` で `gainTraitForTurns(pPlayer, 'TRAIT_TEST_MARCH', scaleBySpeed(4, 'GoldenAge'))`）。
- Civ4 は使った移動力を数えるので、志向を得たターンの途中から増える。
- `CvUnit::baseMoves`・`CvPlayer::getTraitMovesChange`。経路の計算で何度も呼ばれるので、タグを持つ志向だけを見る。
- 説明文 `TXT_KEY_TRAIT_LAND_MOVES` / `TXT_KEY_TRAIT_SEA_MOVES`。
- Python は `CvTraitInfo.getLandMovesChange()`・`getSeaMovesChange()`

## `TraitInfo/GoldenAge/iLandMovesChange`・`GoldenAge/iSeaMovesChange`

- ファイル: `CIV4TraitInfos.xml`
- 黄金期の間、そのプレイヤーの陸上ユニット・艦船（非戦闘ユニットも含む）の移動力に足す（Civ5 のペルシャ）。
- 志向の合計。
- `CvUnit::baseMoves` で、持ち主が黄金期のときだけ足す（`CvPlayer::getGoldenAgeMovesChange`）。
- Civ4 は使った移動力を数えるので、黄金期が始まった直後のターンの途中から増え、終わると戻る。
- 移動力が 0 のユニットと航空ユニット（行動範囲で動く）は対象外。
- ユニットの説明の移動力にも出る。
- 説明文 `TXT_KEY_TRAIT_GOLDEN_AGE_LAND_MOVES` / `_SEA_MOVES`。
- Python は `CyPlayer.getGoldenAgeMovesChange(eDomain)`

## `TraitInfo/Conquest`（`iCulturePercent`・`iBuildingSurviveModifier`・`bNoPopulationLoss`・`bNoAutoRaze`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-23 に `<Conquest>` の子に移し、名前を `iConquestCulturePercent`・`iConquestBuildingSurviveModifier`・`bNoConquestPopulationLoss` から変えた（getter と Python の名前は元のまま）。
- `<Conquest>` には下の項目と `trait-territory.md`・`trait-economy.md` の征服のタグも書く。
- 都市を占領したとき（`CvPlayer::acquireCity` の `bConquest`。取引・文化による転向には効かない）。
- 三国志 Mod（The History of Three Kingdoms）の劉備の仁徳（`bBenevolent`）を数値のタグに分けたもの（反乱なしは `iOccupationTimeModifier` -100）。
- `iCulturePercent`: 都市の他の全プレイヤーの文化の ○% と、都市の文化圏（`getCultureRange`）のタイルの旧持ち主の文化の ○% を、征服した側の文化に移す（志向の合計、0〜100）。
- 反乱期間の計算（自チームの文化の割合）より前なので、反乱も短くなる。
- `iBuildingSurviveModifier`: 建物が残る確率（BtS の `iConquestProbability`）に ○% の補正（志向の合計。`確率 × (100 + ○) ÷ 100`、0〜100 に収める。マイナスで壊れやすくなる。確率 0 の建物（宮殿など）と `bNeverCapture` は変わらない。奪還では BtS と同じくすべて残る）。
- 三国志 Mod は条件が逆で、仁徳を持たない側の確率が上がる不具合がある。
- `bNoPopulationLoss`: 占領しても人口が 1 減らない（BtS は奪還以外で 1 減る。人口 1 のまま大きくなったことのない都市が自動で破壊される規則は `bNoAutoRaze` で外す）。
- `bNoAutoRaze`: 占領した都市が一度も人口 2 以上になったことがなくても（最大人口 `getHighestPopulation` が 1。元の持ち主の記録を引き継ぐ）、自動で破壊しない（`CvCity::isAutoRaze`。新しい持ち主＝征服した側の志向で判定）。
- 人間には普通の都市と同じく破壊するか残すかのポップアップが出て、AI は自分で決める。
- 都市の除去数の上限があるゲームと、一都市チャレンジの人間のプレイヤーの自動破壊は BtS のまま。
- そのつど判定するのでセーブデータは変わらない。
- 説明文は `TXT_KEY_TRAIT_CONQUEST_CULTURE`・`TXT_KEY_TRAIT_CONQUEST_BUILDING_SURVIVE`・`TXT_KEY_TRAIT_NO_CONQUEST_POPULATION_LOSS`・`TXT_KEY_TRAIT_NO_AUTO_RAZE`。
- Python は `CyPlayer.getConquestCulturePercent()`・`getConquestBuildingSurviveModifier()`・`isNoConquestPopulationLoss()`・`isNoAutoRaze()` と `CvTraitInfo` の同名の関数

## `TraitInfo/Conquest/bLearnUniqueUnits`、`bLearnUniqueBuildings`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-23 に `<Conquest>` の子に移し、名前を `bConquestLearnUniqueUnits`・`bConquestLearnUniqueBuildings` から変えた（getter と Python の名前は元のまま）。
- 都市を征服すると（`CvPlayer::acquireCity` の `bConquest`。割譲・文化による寝返り・蛮族からは学ばない）、奪った相手の文明の固有ユニット・固有建造物（文明の XML。相手の志向の固有は含まない）を学ぶ（`CvPlayer::learnConquestUniques`）。
- 自分に固有がない種類だけ: `CvPlayer::getCivilizationUnit` / `getCivilizationBuilding` は、志向の `UniqueUnits` / `UniqueBuildings` → 文明の固有 → 学んだもの → 普通のもの、の順に決める（志向と文明の分は `getNativeCivilizationUnit` / `getNativeCivilizationBuilding`）。
- 同じ種類は後に学んだものに替わる（中国の楼閣のあとビザンチンを征服すると、劇場の枠はヒッポドローム）。
- 学んだものはプレイヤーごとにセーブする（`CvPlayer` の uiFlag 10）。
- 志向を持っている間だけ使われる。
- 学んだとき、今いるユニットはそのまま。
- 自分の全都市で、その種類の建物（`getNumRealBuilding`）を学んだものに建て替える（建てた人と時期は引き継ぐ。沿岸専用などの立地の条件は見ない）。
- 無償の建物（`setNumFreeBuilding`）はそのまま。
- 生産キューの元のユニット・建物は学んだものに置き換わり、それまでの生産量も移る。
- 占領した都市そのものの建物は、学んだあとに渡すので学んだものになる。
- 学ぶとメッセージ `TXT_KEY_MISC_LEARNED_CONQUEST_UNIQUES`。
- 説明文は `TXT_KEY_TRAIT_CONQUEST_LEARN_UNIQUE_UNITS` / `_BUILDINGS`。
- Python は `CyPlayer.isConquestLearnUniqueUnits` / `isConquestLearnUniqueBuildings` / `getLearnedUnit(iUnitClass)` / `getLearnedBuilding(iBuildingClass)`（なければ -1）

## `TraitInfo/Conquest/bLearnFromVassals`、`bStackUniques`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-25。どちらも `bLearnUniqueUnits`・`bLearnUniqueBuildings` に足して使う（単独では何も起きない）。
- `bLearnFromVassals`: ほかのチームが属国になった時点で（降伏・平和的な属国化・自分が独立させた植民地。`CvTeam::setVassal` → `CvTeam::teachVassalUniques`）、そのチームの文明の固有を征服と同じように学ぶ（`CvPlayer::learnConquestUniques`）。属国が離れても失わない。
- `bStackUniques`: 固有を並べて使う。
  - 自国の固有がある種類と、すでに学んだ種類では、新しく学んだ固有を、置き換えずに追加する（`CvPlayer::m_aiStackedUnits`・`m_aiStackedBuildings`。`CvPlayer` のブロックの `uiFlag` 14）。固有のない種類で最初に学んだものは、これまでどおり普通のものと替わる（建て替えも同じ）。
  - 世界遺産・チーム遺産・国家遺産の種類（`isLimitedWonderClass`）は並べない（これまでどおり、自国の固有がなければ替わる）。
  - 同じ都市に、同じ種類の建物が並んで建つ（オデオンと球技場）。効果はそれぞれが足される。
  - 前提の数（大聖堂に寺院 3 つなど）と都市内の前提では、その種類を**都市ごとに 1** と数える（`CvCity::processBuilding` の `hasOtherBuildingOfClass`、`hasBuildingOfClass`）。
  - 種類ごとの幸福・衛生（社会制度・建物の `BuildingHappinessChanges` など）は、その種類の本来の 1 つにだけ付く。
  - ほかの文明に都市を取られると、BtS の仕組みで、並んだ建物は相手の 1 つにまとまる。自分が占領した都市の、学んだ固有はそのまま残る。
  - 志向を失うと、並べた固有は作れなくなる（建った建物とユニットは残る。志向が戻れば、また作れる）。
- 仕組み: 「種類 → 1 つ」の `getCivilizationUnit`・`getCivilizationBuilding` はそのままで、作れるものを回るところだけが `getNumTrainableUnits`・`getTrainableUnit(i)`、`getNumConstructableBuildings`・`getConstructableBuilding(i)` を使う（番号は種類の数までが種類、その先が並べた固有。都市画面・生産の選択・`WIDGET_TRAIN`・`WIDGET_CONSTRUCT` の番号も同じ）。作れるかは `isCivilizationUnit`・`isCivilizationBuilding`。
- AI は、生産するユニットと建物を選ぶときに、並べた固有も比べる（`AI_bestUnitAI`・`AI_bestBuildingThreshold`）。アップグレードの資金の見積もりは、種類ごとの 1 つだけで計算する。
- 説明文: `bStackUniques` があると `TXT_KEY_TRAIT_STACK_UNIQUE_UNITS` / `_BUILDINGS`、`bLearnFromVassals` は `TXT_KEY_TRAIT_LEARN_FROM_VASSALS`。メッセージは征服と同じ。
- Python は `CyPlayer.isLearnFromVassals()`・`isStackUniques()`・`getNumTrainableUnits()`・`getTrainableUnit(i)`・`getNumConstructableBuildings()`・`getConstructableBuilding(i)` と、`CvTraitInfo.isLearnFromVassals()`・`isStackUniques()`

## `TraitInfo/Conquest/Knowledge`（`bTech`・`bTechFromBarbarians`・`iResearchPerPopulation`・`iResearchBuildingCostPercent`・`iResearchCulturePercent`）

- ファイル: `CIV4TraitInfos.xml`（`Conquest` の最後）
- 2026-12-25。コードは `CvConquestKnowledge.cpp`。使う文明: アッシリア（`civ-design`）。
- 都市を征服すると、都市を失った文明の技術を 1 つ得る。得られる技術がなければ、研究を得る。どちらも、都市につき 1 回。
- 1 回の判定: 征服の前に、その都市を一度も持ったことがない（BtS の `CvCity::isEverOwned`。新しい保存データはない）。自分が建てた都市や、一度征服した都市を取り返しても、何も得ない。取引・文化による寝返りで先に手に入れた都市も、持ったことがある扱い。
- `bTech`（省略時 1）: 相手のチームが知っていて、自分が今すぐ研究できる技術（`CvPlayer::canResearch`。何度も研究できる技術を除く）から 1 つ。人間は 2 つ以上あれば画面で選ぶ。AI は残りの研究が一番多いもの。
- `bTechFromBarbarians`（省略時 0）: 蛮族の都市からも技術を得る。0 なら、蛮族の都市は研究だけ。
- 研究: 次の合計を、研究中の技術に入れる（`CvPlayer::receiveResearch`。なければ余剰の研究になる）。
  - `iResearchPerPopulation`（省略時 20）: 征服する前の人口 1 につき。ゲーム速度（`iResearchPercent`）で伸縮する。
  - `iResearchBuildingCostPercent`（省略時 20）: 征服のあとに残った建造物の `iCost` の合計の %。ゲーム速度で伸縮する。無償の建造物は数えない。
  - `iResearchCulturePercent`（省略時 10）: 都市にある全プレイヤーの文化の合計の %。
- いつ: `CvPlayer::acquireCity` の、フックの前。都市を焼き払う前なので、焼き払っても得る（自動の破壊も同じ）。包囲（`Siege`）の開城でも得る。
- 技術は `setHasTech`（最初に得た扱い）で、研究と同じく、そのターンは取引に出せない。
- 画面: `BUTTONPOPUP_PYTHON` に印（`claudeConquestTech`）を付けて、開くときに候補を並べ直す（`CvPlayer::launchConquestTechPopup`）。選択は `MOD_NET_MESSAGE_CONQUEST_TECH` で全員に送る。もう得られない技術なら、残りの研究が一番多いもの、それもなければ研究になる。
- 複数の志向: 真偽はどれか 1 つで有効、数値は足し算。
- 表示: 都市の説明に「征服すると技術を 1 つ得る（候補 N）」。技術がなく、都市の中が見えていれば（諜報など）研究の量（`CvGameTextMgr::setCityHelpConquestKnowledge`）。
- 説明文: `TXT_KEY_TRAIT_CONQUEST_TECH`、`_RESEARCH_INSTEAD`（`bTech` 0 なら `_RESEARCH`）、`_NO_TECH_BARBARIANS`・`_TECH_BARBARIANS`（`CvGameTextMgr::parseTraitConquestKnowledge`）
- AI: 狙う都市を選ぶとき（`AI_targetCityValue`）に、自分の研究で何ターン分になるかを 10 まで足す（`CvPlayerAI::AI_conquestKnowledgeValue`）。
- Python: `CvTraitInfo.isConquestKnowledge()`・`isConquestTech()`・`isConquestTechFromBarbarians()`・`getConquestResearchPerPopulation()`・`getConquestResearchBuildingCostPercent()`・`getConquestResearchCulturePercent()`
- 検証: `TRAIT_TEST_KNOWLEDGE`

## `TraitInfo/Siege`（`iMaxOpenPlots`・`iFoodPercent`・`iSurrenderTurns`・`iGarrisonDamage`・`iGarrisonDamageLimit`）

- ファイル: `CIV4TraitInfos.xml`（`Borders` の後）
- 2026-12-25。コードは `CvSiege.cpp`。使う指導者: アッシュールバニパル（`civ-design`）。
- 包囲の条件: 敵の都市の周囲 8 タイルで、ふさがれていないタイルが続けて `iMaxOpenPlots` 以下で、志向を持つプレイヤーの陸の戦闘ユニット（`CvUnit::canOccupyLand`）が 1 体以上そこにいる。平地の内陸の都市なら、省略時の 1 で最少 4 タイル。
- ふさがれたタイル（`CvCity::getSiegeClosedPlots`）:
  - 都市の持ち主と交戦中のユニットがいる（どの文明でもよい。海のタイルは船）。守れないユニット・姿の見えないユニットは数えない（`CvUnit::canSiege`）。
  - 船が海上封鎖している水のタイル。
  - 通行不能（山など）、湖、地図の端。
- 何人かが包囲しているときは、志向を持つ中で、周囲の陸の戦闘ユニットが一番多いプレイヤーのもの。
- 包囲された都市:
  - 都市のタイルでしか働けない（`CvCity::canWork`）。残りの市民は専門家になる。
  - 入る食料は `iFoodPercent` %（省略時 0。`CvCity::getFoodIncome`）。`FoodSharing` の分配からも外れる。反乱や無政府の間も食料を食べる。
  - 中のユニットは回復しない（`CvUnit::healRate`）。
  - 食料が尽きると、BtS と同じく人口が毎ターン 1 減る（1 まで）。加えて、守備隊が毎ターン最大 HP の `iGarrisonDamage` %（省略時 10）を失う。`iGarrisonDamageLimit` %（省略時 90）を超えるダメージにはならない。100 なら死ぬこともある。
  - 食料が尽きたまま `iSurrenderTurns` ターン（省略時 5。ゲーム速度の `iGrowthPercent` で伸縮）たつと開城する。0 なら開城しない。
- 開城（`CvPlayer::takeSurrenderedCity`）: 中の敵の戦闘ユニットは解散、労働者などは捕獲。都市は征服として手に入る（`Conquest` のタグ・Python のフック・`Actions` の征服も動く）が、人口は減らず、建造物は全部残る（征服で残らない宮殿などの `bNeverCapture` を除く）。周囲で一番強いユニットが入城する。反乱の期間と、略奪した金は征服と同じ。
- 判定は 1 ターンに 2 回。都市の持ち主のターンの終わり（成長の前。`CvCity::doTurn`）と、全員が動いたあと（`CvGame::doSieges`。開城はここだけ）。持ち主は自分のターンに囲みを破れば間に合い、囲む側は自分のターンに離れると解ける。
- 囲みが解けると、ターン数は 0 に戻る。
- 複数の志向: 一番早く開城する志向の値を、まとめて使う（`CvPlayer::getSiegeTrait`）。
- データ: `CvCity::m_eBesieger`・`m_iSiegeTurns`（`CvCity` のブロックの `uiFlag` 7）。
- 表示: 包囲の始まりと終わり、食料が尽きてからの残りターン数、開城のメッセージ（`TXT_KEY_MISC_SIEGE_〜`）。都市の説明に、包囲している文明と開城までのターン数。志向を持つプレイヤーには、戦争中の敵の都市に「周囲で続けて空いているタイル」（`CvGameTextMgr::setCityHelpSiege`）。
- 説明文: `TXT_KEY_TRAIT_SIEGE`（`iMaxOpenPlots` 0 は `_FULL`）、`_NO_FOOD`（`iFoodPercent` があれば `_FOOD`）、`_GARRISON_DAMAGE`、`_SURRENDER`（`CvGameTextMgr::parseTraitSiege`）
- AI（`CvUnitAI::AI_siegeMove`。`AI_update` から、ユニットの役割ごとの行動の前に呼ぶ）:
  - 囲む側: 敵の都市の隣に着いた軍が、強攻できるほど強くなく（戦力の比が 250 未満）、守備隊の 1.5 倍以上の数がいるとき、足りないタイルへ兵を分ける。タイルの数が一番少なく、防御の高い組み合わせを選ぶ。囲んだ軍は、開城するか囲みが崩れるまで動かない。
  - 囲まれた側: 都市の守備隊が隣の敵を攻撃する。勝率の基準は 55%、食料が尽きると 40%、最後のターンは問わない。最後のターンの前は、1 部隊は残る。
- Python: `CvTraitInfo.isSiege()`・`getSiegeMaxGap()`・`getSiegeFoodPercent()`・`getSiegeSurrenderTurns()`・`getSiegeGarrisonDamage()`・`getSiegeGarrisonDamageLimit()`、`CyCity.getBesieger()`（なければ -1）・`getSiegeTurns()`・`getSiegeTurnsLeft()`（開城しないなら -1）・`getSiegeGap()`
- 検証: `TRAIT_TEST_SIEGE`

## `TraitInfo/Borders/iEnemyMoveCost`

- ファイル: `CIV4TraitInfos.xml`
- その志向を持つプレイヤーの領土のタイルに入る、交戦中のチームの陸上ユニットの移動コスト +○（`CvPlot::movementCost`。地形のコストに足し、ユニットの移動力全部まで。川を渡るコストと同じ扱い）。
- 敵は相手の領土の道路を使えないので、道路では避けられない（敵の道路を使えるユニットは道路の方が安ければそちら）。
- 経路探索も同じ。
- 説明文は `TXT_KEY_TRAIT_ENEMY_MOVE_COST_IN_BORDERS`

## `TraitInfo/Conquest/bHeal`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-23 に `<Conquest>` の子に移し、名前を `bConquestHeal` から変えた（getter と Python の名前は元のまま）。
- 都市を征服すると、そのプレイヤーの全ユニットが全回復する（`CvUnit::setXY` で `acquireCity` の直後。征服したユニットの持ち主の志向で判定）。
- 説明文は `TXT_KEY_TRAIT_CONQUEST_HEAL`

## `TraitInfo/Borders/EnemyAttrition`

- ファイル: `CIV4TraitInfos.xml`
- `<Borders/EnemyAttrition>` に `iPercent`（必須）と `iLimit`（省略可）を書く。
- 2026-11-21 に親タグにまとめた。
- 自国の領土の敵ユニットの損耗（RFC のロシアの UP を汎用にしたもの。RFC は Python で文明・時期・範囲を決め打ち）。
- そのプレイヤーのターンのはじめ（`PyOnBeginTurn` の後）に、自国の領土にいる**交戦中**のチーム（蛮族を含む）のユニットが、最大 HP の `iPercent`% を失う（陸・海・空すべて。`CvPlayer::doEnemyAttrition`）。
- `iLimit`（省略時 100）を超えるダメージにはならない（50 なら HP 50% で止まる）。
- 100 なら HP が尽きたユニットは死に、損耗を与えたプレイヤーが倒したことになる。
- 複数の志向: 損耗は合計、上限は損耗を持つ志向のうち最大

## `TraitInfo/iSummonDuration`

- ファイル: `CIV4TraitInfos.xml`
- 呪文で召喚したユニットが消えるまでのターン +○（FFH2 と同じ名前）。
- そのつど合計（`CvPlayer::getSummonDuration`）。
- 説明文は `TXT_KEY_TRAIT_SUMMON_DURATION`

## `TraitInfo/iEnemyWarWearinessModifier`

- ファイル: `CIV4TraitInfos.xml`
- ガンジーの「非暴力不服従」。
- 防衛時の戦闘力（旧 `iDefenseCombatPercent`）は 2026-11-29 に昇進の `ConditionalCombat/iDefense` に移した。
- `iEnemyWarWearinessModifier`（建物の同名タグと同じ。ゼウス像）: そのプレイヤーのチームと交戦中のチームが、このチームとの戦争で受ける厭戦感情 ○%。
- BtS のチームの値（`CvTeam::changeEnemyWarWearinessModifier`。セーブに入る）に `processTrait` で足し引きする。
- 永久同盟でチームが変わるときは、志向の分も新しいチームへ移す（`CvPlayer::setTeam`）。
- 説明文は建物の `TXT_KEY_BUILDING_ENEMY_WAR_WEAR`。

## `TraitInfo/iMaxExperienceAfterUpgrade`、`iExpOutsideBordersChange`

- ファイル: `CIV4TraitInfos.xml`
- DoC（Dawn of Civilization）のドイツ・ラージプートの UP から。
- `iMaxExperienceAfterUpgrade`: アップグレードしたあとに残る経験値の上限。
- BtS は `MAX_EXPERIENCE_AFTER_UPGRADE`（`GlobalDefines.xml`、10）で切り詰める（`CvUnit::upgrade`。大将軍が加わったユニットは BtS どおり切り詰めない）。
- この値で置き換える。
- `-1` で切り詰めない（全部残る）、`0`（省略時）は define のまま。
- 複数の志向: `-1` が最優先、ほかは最大値（`CvPlayer::getMaxExperienceAfterUpgrade`）。
- `iExpOutsideBordersChange`: 戦闘の経験値に足す（志向の合計）。
- 戦ったタイル（防御側のタイル）が自分の領土でないとき。
- BtS の `iExpInBorderModifier`（領土内の %）と同じく `CvUnit::changeExperience` で足すので、勝ったとき・撤退したとき・迎撃など、戦闘の経験値すべてに効き、指揮官（Leadership）の % もかかる。
- 蛮族からの経験値の上限は BtS どおり。
- 大将軍のポイントには数えない。
- そのつど合計するのでセーブデータは変わらない。
- 説明文 `TXT_KEY_TRAIT_KEEP_UPGRADE_EXPERIENCE` / `TXT_KEY_TRAIT_MAX_UPGRADE_EXPERIENCE`・`TXT_KEY_TRAIT_EXP_OUTSIDE_BORDERS`。
- Python は `CyPlayer` / `CvTraitInfo` の同名の関数

## `TraitInfo/Conscription/bNoExperiencePenalty`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-23 に `<Conscription>` の子に移し、名前を `bNoConscriptExperiencePenalty` から変えた（getter の名前は元のまま）。
- 徴兵したユニットも、都市の経験値（兵舎など）を半分にせず全部得る（`CvCity::addProductionExperience` の `bConscript`）。
- 説明文 `TXT_KEY_TRAIT_NO_CONSCRIPT_EXPERIENCE_PENALTY`。
- Python は `CyPlayer.isNoConscriptExperiencePenalty()`、`CvTraitInfo.isNoConscriptExperiencePenalty()`

## `TraitInfo/Conscription/iMaxConscript`、`bMilitaryFoodProduction`、`iHealRateChange`、`DomainFreeExperiences`、`DomainProductionModifiers`

- ファイル: `CIV4TraitInfos.xml`
- 社会制度・建物の同名のタグの志向版（2026-11-19）。
- `iMaxConscript`（2026-11-23 に `<Conscription>` の子に移した。毎ターン徴兵できる数。社会制度と同じくマップの大きさの `iMaxConscriptModifier` で補正。国家主義などの社会制度なしでも徴兵できるようになる）と `bMilitaryFoodProduction`（余剰の食料を軍事ユニットの生産に回す）は `CvPlayer::processTrait` で社会制度と同じ `changeMaxConscript` / `changeMilitaryFoodProductionCount` に足す（ゲーム開始時の `init` で適用するので、既存のセーブの指導者・文明に足しても反映されない）。
- `iHealRateChange`（都市にいるユニットの回復 +%）、`DomainFreeExperiences`（`DomainType` + `iExperience`。その種類のユニットの経験値 +N）、`DomainProductionModifiers`（`DomainType` + `iProductionModifier`。その種類のユニットの生産 %）は建物と同じ書式で、全都市に効く（`CvCity::getHealRate` / `getDomainFreeExperience` / `getDomainProductionModifier` にそのつど志向の合計を足す。生産の内訳は BtS の「○○ユニット」の行に合算）。
- 説明文は社会制度の `TXT_KEY_CIVIC_CONSCRIPTION`・`TXT_KEY_CIVIC_MILITARY_FOOD`、建物の `TXT_KEY_BUILDING_HEAL_MOD`・`TXT_KEY_BUILDING_FREE_XP`・`TXT_KEY_BUILDING_BUILDS_FASTER_DOMAIN`。
- 余った食料を軍事ユニット以外（ほかのユニット・建造物・世界遺産・プロジェクト）にも回すのは `FoodProduction`（`docs/tags/trait-rules.md`。2026-12-24）。AI がいつ軍事ユニットを後回しにするかも、そこに書いてある。
- Python は `CvTraitInfo` の同名の getter

## `TraitInfo/iBaseFreeUnits`、`iBaseFreeMilitaryUnits`、`iFreeUnitsPopulationPercent`、`iFreeMilitaryUnitsPopulationPercent`、`iGoldPerUnit`、`iGoldPerMilitaryUnit`、`iCorporationMaintenanceModifier`、`iMaintenanceModifier`

- ファイル: `CIV4TraitInfos.xml`
- 社会制度・建物の同名のタグの志向版（2026-11-19）。
- ユニットの扶養（無料で維持できるユニット・軍事ユニットの数、総人口の % 分の無料ユニット、無料の数を超えたユニット・軍事ユニット 1 体あたりの維持費。値は整数の金で、難易度の `iUnitCostPercent` がかかる）と企業の維持費 % は `CvPlayer::processTrait` で社会制度と同じ `change…()` に足す（ゲーム開始時の `init` で適用するので、既存のセーブの指導者・文明に足しても反映されない）。
- `iMaintenanceModifier`（都市の維持費 %。全都市）は `CvCity::getMaintenanceModifier` にそのつど志向の合計を足す（志向が変わると `updateTraitDependents` が維持費を計算し直す）。
- 説明文は社会制度の `TXT_KEY_CIVIC_FREE_UNITS`・`TXT_KEY_CIVIC_FREE_MILITARY_UNITS`・`TXT_KEY_CIVIC_SUPPORT_COSTS`・`TXT_KEY_CIVIC_MILITARY_SUPPORT_COSTS`（社会制度の説明は値でなく真偽値を渡しているが、志向では値を渡す）・`TXT_KEY_CIVIC_NO_MAINT_CORPORATION`（-100 以下）/ `_MOD`、建物の `TXT_KEY_BUILDING_MAINT_MOD`、人口の % は `TXT_KEY_TRAIT_FREE_UNITS_POPULATION` / `TXT_KEY_TRAIT_FREE_MILITARY_UNITS_POPULATION`。
- Python は `CvTraitInfo` の同名の getter

## `TraitInfo/iUnitUpkeepModifier`・`iUnitSupplyModifier`

- ファイル: `CIV4TraitInfos.xml`
- ユニット費の %（`iUnitUpkeepModifier`）と、国外の補給費の %（`iUnitSupplyModifier`）。2026-12-12。ヴァンダルの指導者志向の案。負の値で安くなる（-50 で半分。-100 以下で無料）。
- `iUnitUpkeepModifier` は、無料の数を超えた分・軍事ユニットの分・追加分にかける（`CvPlayer::calculateUnitCost`）。内訳の各項目にかけるので、財務の画面の内訳と合計が合う。
- `iUnitSupplyModifier` は `CvPlayer::calculateUnitSupply` にかける。
- 複数の志向は合計。そのつど計算する（志向の変更はすぐ反映され、セーブは変わらない）。
- 説明文 `TXT_KEY_TRAIT_UNIT_UPKEEP`・`TXT_KEY_TRAIT_UNIT_SUPPLY`。Python は `CvTraitInfo.getUnitUpkeepModifier()`・`getUnitSupplyModifier()`。

## `TraitInfo/bStackCityDefense`

- ファイル: `CIV4TraitInfos.xml`
- 都市の防御で、文化による防御（文化レベルの `iCityDefenseModifier`）と建造物の防御（城壁など）の大きい方ではなく、両方を足す（`CvCity::getTotalDefense`。BtS は `std::max`）。
- プレイヤー全体の都市の防御（チチェン・イッツァなど。`CvPlayer::getCityDefenseModifier`）はこれまでどおりさらに足す。
- 建造物の防御を無視するユニット（火薬以降）への防御は文化による防御だけで BtS と同じ。
- 都市の防御が上がるので、砲撃で 0 にするのにかかる回数も増える。
- そのつど判定するのでセーブデータは変わらない。
- どれかの志向が持っていれば有効（`CvPlayer::isStackCityDefense`）。
- AI は防御の建物の価値を文化による防御で減らさない（`CvCityAI::AI_buildingValueThreshold`）。
- 説明文 `TXT_KEY_TRAIT_STACK_CITY_DEFENSE`。
- Python は `CyPlayer.isStackCityDefense()`、`CvTraitInfo.isStackCityDefense()`

## `TraitInfo/bBasicTrait`、`TraitGain/bOnCapitalCapture`、`TraitGain/bOnElimination`

- ファイル: `CIV4TraitInfos.xml`
- `bBasicTrait`: 基本志向の印。
- BtS の指導者の志向 11 個（攻撃・防衛・カリスマ・帝国主義・金融・組織・創造・勤労・哲学・拡張・宗教）と、海洋志向（2026-12-10）に `1` を書いた。
- 文明固有・指導者固有の志向には書かない。
- `TraitGain/bOnCapitalCapture`: 戦争で相手の首都を占領すると（`acquireCity` の `bConquest`。占領した時点で首都だった都市。その場で破壊しても数える）、相手の基本志向のうち自分が持っていないものから 1 つをランダム（`getSorenRandNum`）に得る。
- `TraitGain/bOnElimination`: 相手が滅びると（`CvPlayer::setAlive(false)`）、相手の最後の都市を占領したプレイヤー（`CvPlayer::m_eLastConqueror`。都市を占領するたびに書き換える。セーブに保存、`CvPlayer` の `uiFlag=13`）が、相手の基本志向のうち持っていないものをすべて得る。
- 滅亡の判定は BtS のまま（完全抹殺のオプションでは、最後のユニットが倒されたときに、最後の都市を占領したプレイヤーが得る）。
- 候補は相手の指導者と文明の志向（`hasBaseTrait`。相手がゲーム中に得た志向は含まない）。
- 候補がなければ何も得ない。
- 得た志向は失わない（`changeFreeTraitCount` で 1。`CvPlayer::gainBasicTraitsOf`）。
- 首都が最後の都市なら、首都の 1 つを得たあと、滅亡で残りを得る。
- 本人にメッセージ `TXT_KEY_MISC_TRAIT_GAINED_BY_CAPITAL` / `_BY_ELIMINATION`（「徳川家康の首都を陥落させ、攻撃志向を得ました！」）。
- 説明文 `TXT_KEY_TRAIT_GAIN_TRAIT_ON_CAPITAL_CAPTURE` / `TXT_KEY_TRAIT_GAIN_TRAITS_ON_ELIMINATION`（基本志向そのものの説明文には何も出さない）。
- Python は `CvTraitInfo.isBasicTrait()` / `isGainTraitOnCapitalCapture()` / `isGainTraitsOnElimination()`

## `TraitInfo/TraitGain/RandomBasic`

- ファイル: `CIV4TraitInfos.xml`
- FFH2 の狂気志向から。
- `<TraitGain/RandomBasic>` に `iTurns`（間隔）と `iCount`（数）を書く（両方必須。要素があればオン）。
- `iCount` が 1 以上の志向を持つ間、ターンの初め（`CvPlayer::doTurn`。`ConditionalFreeTraits` と期間つきの志向の後、`PyOnBeginTurn` の前）とゲーム開始時（`CvGame::setInitialItems`）に、前回の変化から `iTurns` ターン（ゲーム速度で変わる: × `iGrowthPercent` / 100、最低 1。普通 3 → エピック 4・マラソン 9・迅速 2）が過ぎていれば、前回得た志向の代わりに基本志向（`bBasicTrait`）を `iCount` 個ランダムに（`getSorenRandNum`、重複なし）得る。
- 初回（ゲーム開始時、またはゲーム中にこの志向を得た次のターンの初め）はすぐに得る。
- `iTurns` 0: 初回に得たあと入れ替えない（2026-11-28。神聖ローマの諸侯の指導者に基本志向を 1 つランダムに与える用）。複数の志向が持つ場合、間隔は 1 以上の値の最短で、すべて 0 なら入れ替えない。説明文は `TXT_KEY_TRAIT_RANDOM_BASIC_TRAITS_ONCE`（「基本志向を 1 個ランダムに得る（入れ替わらない）」）。
- 候補は、ほかの経路（指導者・文明・条件・社会制度など）で持っていない基本志向で、前回得た志向も候補に戻る。
- 候補が足りなければある分だけ。
- 前回と同じ志向が選ばれたら外さずに残す（効果と `PyOnLost` / `PyOnGained` は動かない）。
- この志向を失うと、次のターンの初めに得た志向をすべて外す。
- 複数の志向が持つ場合、個数は合計、間隔は最短。
- 得た志向は `CvPlayer::m_paiRandomBasicTrait`、前回の変化のターンは `m_iRandomBasicTraitTurn`（セーブに保存、`CvPlayer` の `uiFlag=14`。`changeFreeTraitCount` で 1 ずつ足し引き。`CvPlayer::doRandomBasicTraits`）。
- 得たときに本人にメッセージ `TXT_KEY_MISC_RANDOM_BASIC_TRAITS`（「検証用志向（狂気）により、次の志向が付与されました。攻撃志向, 金融志向, 宗教志向」）。
- 説明文 `TXT_KEY_TRAIT_RANDOM_BASIC_TRAITS`（「3 ターンごとに、基本志向を 3 個ランダムに得る（前回得た志向と入れ替わる）」。ターン数はゲーム速度を反映）。
- Python は `CvTraitInfo.isRandomBasicTraits()` / `getRandomBasicTraitTurns()`（`iTurns`、速度の補正前） / `getRandomBasicTraitCount()`（`iCount`）、`CyPlayer.isRandomBasicTrait(eTrait)` / `getRandomBasicTraitTurn()`

## `TraitInfo/TraitGain/OnFriendly`

- ファイル: `CIV4TraitInfos.xml`
- `<TraitGain/OnFriendly>` を書くとオン。
- 子の `bAll`（省略可、既定 `0`）: `0` = 1 つをランダム（`getSorenRandNum`）、`1` = すべて。
- この志向を持つ間、自分のターンの初め（`CvPlayer::doTurn`。`TraitGain/RandomBasic` の後、`PyOnBeginTurn` の前）に、出会っている AI のプレイヤー（生存・人間でない・蛮族でない）のうち、自分への本当の態度（`AI_getAttitude(ePlayer, false)`。同じチーム・属国の自動の「親密」は含まない）が親密のものから、その指導者と文明の基本志向（`bBasicTrait`・`hasBaseTrait`）のうち自分が持っていないものを得る（`CvPlayer::gainBasicTraitsOf`。得た志向は失わない）。
- **1 人の AI につき 1 回だけ**: 親密になった時点で印を付け（`CvPlayer::m_abFriendlyTraitGainedFrom`。セーブに保存、`CvPlayer` の `uiFlag=15`）、いったん親密でなくなって再び親密になっても、もう得ない。
- 候補がすべて重複していて何も得なかったときも印を付ける。
- すでに親密な AI がいる状態でこの志向を得ると、次のターンの初めに得る。
- 複数の志向が持つ場合、どれかが `bAll` 1 ならすべて。
- 本人にメッセージ `TXT_KEY_MISC_TRAIT_GAINED_BY_FRIENDLY`（「徳川家康と親密になり、攻撃志向を得ました！」）。
- 説明文 `TXT_KEY_TRAIT_GAIN_TRAIT_ON_FRIENDLY` / `TXT_KEY_TRAIT_GAIN_TRAITS_ON_FRIENDLY_ALL`。
- Python は `CvTraitInfo.isGainTraitsOnFriendly()` / `isGainTraitsOnFriendlyAll()`（`bAll`）、`CyPlayer.isFriendlyTraitGainedFrom(ePlayer)`

## `TraitInfo/Conscription`（`iPopulationModifier`・`iMinCityPopulationChange`・`iMinCulturePercentChange`・`iPopAngerChange`・`iAngerLengthPercent`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-23。
- 徴兵の条件を GlobalDefines から加減する（複数の志向は合計）。
- `<Conscription>` には `iMaxConscript`・`bNoExperiencePenalty`（上の項目）も書く。
- `iPopulationModifier`: 失う人口の計算でユニットの生産コストを ±%（`CONSCRIPT_POPULATION_PER_COST` 60 で割る。最低 1 人は変わらない。`CvCity::getConscriptPopulation`）。
- `iMinCityPopulationChange`: 必要な人口の基本値 `CONSCRIPT_MIN_CITY_POPULATION`（5）に足す（0 未満にしない。これに失う人口を足したものが必要な人口。`conscriptMinCityPopulation`）。
- `iMinCulturePercentChange`: 都市のタイルで必要な自国の文化の % `CONSCRIPT_MIN_CULTURE_PERCENT`（10）に足す（0〜100。`CvCity::conscriptMinCulturePercent`）。
- `iPopAngerChange`: 1 回の徴兵の不満の人数 `CONSCRIPT_POP_ANGER`（3）に足す（0 未満にしない。0 なら不満なし。`CvCity::conscriptPopAnger`・`getConscriptPercentAnger`）。
- `iAngerLengthPercent`: 不満の期間 `CONSCRIPT_ANGER_DIVISOR`（10 ターン × ゲーム速度）を ±%（最低 1 ターン。`flatConscriptAngerLength`）。
- 徴兵ボタンの説明（`CvDLLWidgetData`）と AI の判断（`CvCityAI` の不満の計算）も同じ値を使う。
- 説明文 `TXT_KEY_TRAIT_CONSCRIPT_POPULATION`・`_MIN_POPULATION`・`_MIN_CULTURE`・`_ANGER`・`_ANGER_LENGTH`。
- Python は `CvTraitInfo.getConscriptPopulationModifier()`・`getConscriptMinCityPopulationChange()`・`getConscriptMinCulturePercentChange()`・`getConscriptPopAngerChange()`・`getConscriptAngerLengthPercent()`

## `TraitInfo/StackPromotions`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-24。随行（諸子百家の孫武・墨子）。
- `<StackPromotion>`（組）を何個でも書ける。各組は次の 3 つ:
  - `<StackUnitClasses>`（省略不可）: `UnitClassType` を何個でも。どれか 1 つの自分のユニットが同じタイルにいれば有効。
  - `<StackPromotionTypes>`（省略不可）: `PromotionType` を何個でも。組の昇進をすべて付ける。
  - `<StackUnitCombats>`（省略可）: `UnitCombatType` を何個でも。付ける対象の兵科。省略すると兵科のあるユニットすべて。
  - `<bStackUnitsToo>`（省略可。2026-11-26）: `1` なら、組のユニットクラスのユニット自身も、同じタイルに対象のユニット（自分以外の自分のユニット）がいる間、組の昇進を持つ（兵科のない大将軍にも付く。大陸軍で大将軍と部隊の足並みを揃えるため）。説明文の行の後ろに `TXT_KEY_TRAIT_STACK_PROMOTION_UNITS_TOO`（「（大将軍にも付く）」）。Python は `CvTraitInfo.isStackPromotionSetStackUnitsToo(i)`。
- 対象のユニットは、同じタイルに組のユニットクラスの自分のユニット（自分自身を除く）がいる間その昇進を持ち、いなくなると失う（`CvPlayer::updateStackPromotions`）。
- 同じ昇進が複数の組にあるときは、どれか 1 つの組が当てはまれば持つ。
- ユニットがタイルに出入りするたびに、元のタイルと先のタイルを計算し直す（`CvUnit::setXY`。生成・死亡も含む）。志向を得た・失ったときは全ユニットを計算し直す（`CvPlayer::processTrait`）。
- スタックで動くとき（`CvSelectionGroup::groupMove`）は、全員が動き終わってから元のタイルと先のタイルを計算し直す（`CvPlayer::setStackPromotionsDeferred`。2026-11-26）。ユニットは 1 体ずつ動くので、組のユニット（大将軍など）が先に動くと、残った仲間が昇進を失い、昇進の移動力で動いていたユニットが「動けない」とされてスタックから外れていたため。
- 移動のコストは移る前に引くので、組のユニットのタイルから出る 1 歩は昇進の効果（移動力・`bEnemyRoute`・`iMoveDiscountChange`）が効き、着いた時点で外れる。組のユニットのタイルに入る 1 歩は効かず、着いてから付く。
- 昇進はどう得たかを見ずに外すので、この用途だけの状態の昇進（`UnitCombats` が空）を使う。ただし、持っている志向がそのユニットに常に配る昇進（`FreePromotions`・`FreePromotionSets`）は外さない（2026-12-30）。
  - `<bStackHeldOnly>`（省略可。2026-12-30）: `1` なら、組のユニットクラスのユニットが**自分で持っている昇進だけ**を同じタイルのユニットに付け、組のユニットクラスのユニット自身の昇進は変えない（レベルアップで取った昇進がそのまま効く）。説明文の行の後ろに `TXT_KEY_TRAIT_STACK_PROMOTION_HELD_ONLY`（「（指揮官が持つものだけ）」）。そのユニットの昇進が増減すると、そのタイルを計算し直す（`CvUnit::doStackSourcePromotion`）。Python は `CvTraitInfo` に公開していない。
- 説明文は組ごとに 1 行 `TXT_KEY_TRAIT_STACK_PROMOTION`（「検証用学派Bと同じタイルにいる白兵戦ユニット: 検証用随行」。ユニットクラスは `TXT_KEY_OR` でつなぐ。兵科の省略時は `TXT_KEY_TRAIT_STACK_PROMOTION_UNITS`「ユニット」）。
- Python: `CvTraitInfo.getNumStackPromotionSets()`、`getStackPromotionSetNumUnitClasses(i)`・`getStackPromotionSetUnitClass(i, j)`、`getStackPromotionSetNumPromotions(i)`・`getStackPromotionSetPromotion(i, j)`、`getStackPromotionSetNumUnitCombats(i)`・`getStackPromotionSetUnitCombat(i, j)`
- **AI の同行**（2026-12-30。`CvUnitAITags.cpp` の `AI_joinArmy`・`AI_followArmy`）: 組のユニットクラスのうち、戦わない大将軍・指揮官（`UNITAI_GENERAL`）は、クラスごとに一番古い 1 体を、使い切らずに主力の攻撃部隊に同行させる。2 体目以降は BtS どおり。学者系などほかの `UNITAI` の供給元は対象外。
  - ターン開始時（`CvPlayerAI::AI_doTurnUnitsPre`）: 同じタイルの部隊に加わる。移動力の昇進は組のユニットのタイルを出た時点で外れるので、一緒に歩くために部隊に入る。
  - ターン終了時（`CvGame::updateMoves`、全ユニットが動いたあと）: 本隊（タイルごとの攻撃系ユニットの重みの合計 ÷ 距離で選ぶ。都市の守備兵は数えない）と違うタイルにいれば部隊を抜け、そこへ向かう。AI は組み直すたびに部隊の先頭だけを抜くので、置いていかれても追いつける。本隊のタイル以外では、敵の領土にも敵の 2 タイル以内にも止まらない。
  - BtS の経路探索は AI の非戦闘ユニットを敵の近いタイルに入れないので、`MOVE_IGNORE_DANGER` を付ける。

## `TraitInfo/bUpgradeKeepMoves`、`bUpgradeWithoutMoves`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-12。ハンニバルのイタリア遠征のために足した。
- `bUpgradeKeepMoves`: アップグレードしても移動力が残る。
- BtS は `CvUnit::upgrade` で新しいユニットの移動力を使い切らせる（`finishMoves`）。これを飛ばす。
- 新しいユニットは `convert` で古いユニットの使った移動力を引き継ぐので、残りの移動力はアップグレードの前と同じ。
- 移動力が残るので、同じターンに何段も続けてアップグレードできる（費用はそのたびにかかる）。制限はしない（2026-12-12 にユーザーが決めた）。
- `bUpgradeWithoutMoves`: 移動力を使い切ったユニットもアップグレードできる（`CvUnit::isReadyForUpgrade` の `canMove` の条件を外す）。
- 領土・費用・アップグレード先を作れる都市の条件は BtS どおり（`UpgradeAnywhereUnitCombats` と組み合わせられる）。
- どちらも、どれかの志向が持っていれば有効（`CvPlayer::isUpgradeKeepMoves`・`isUpgradeWithoutMoves`）。そのつど調べるのでセーブデータは変わらない。
- AI のアップグレード（`CvUnitAI::AI_upgrade`）も同じ判定を通るので効く。
- 説明文 `TXT_KEY_TRAIT_UPGRADE_KEEP_MOVES`・`TXT_KEY_TRAIT_UPGRADE_WITHOUT_MOVES`。
- Python: `CvTraitInfo.isUpgradeKeepMoves()`・`isUpgradeWithoutMoves()`

## `TraitInfo/Commander`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-30。指揮官（徴姉妹の徴弐のための試作。実在の文明はまだ使わない）。
- 大将軍の代わりに、指揮官が習得した戦術を全軍に普及する。指揮官は `UnitClassType` のユニットで、戦術はレベルアップで取る昇進。
  - `<UnitClassType>`（省略不可）: 指揮官のユニットクラス
  - `<iMaxExperiencePerCombat>`: 指揮官と同じタイルの自分の陸上ユニットが戦闘で経験値を得たとき、指揮官もその分を得る。ここは 1 回の戦闘で得る上限。**省略か `-1` で上限なし**、`0` で得ない。
  - `<TacticTraits>`（省略不可）: `TraitType` を何個でも。1 つの戦術 = 1 つの「普及の志向」で、その志向の `FreePromotionSets` の昇進が戦術の昇進。
- **指揮下（近くにいる間だけ）**: 同じ志向の `StackPromotions` に、組のユニットクラス = 指揮官、昇進 = 戦術の昇進、`bStackHeldOnly` を書く。指揮官が取った昇進が、同じタイルにいる間だけ付く。
- **普及（永続）**: 普及の志向の `FreePromotionSets` で同じ昇進を配り、`bFreePromotionExistingUnits` を付ける。指揮下と普及は同じ昇進なので、重ならない。
- **習得**: 指揮官のユニットが、普及の志向の `FreePromotionSets` の昇進をすべて持っていること。指揮官しか取れないようにするには、指揮官だけの兵科（`UnitCombatType`）を作り、昇進の `UnitCombats` をその兵科にする。
- **大将軍**: 大将軍が生まれる場面（`CvPlayer::createGreatPeople` の、指揮ユニット = `iLeaderExperience` か `LeaderPromotion` のあるユニット）で、まだ普及していない戦術の数が持っている「普及の権利」より多いあいだは、大将軍の代わりに権利が 1 つ増える（必要な戦闘経験値は大将軍と同じように上がる）。普及できる戦術がなくなったら、大将軍は通常どおり生まれる。そのあとの大将軍を戦闘力に変えるには `CombatLevel` の `bGreatGenerals` と `bAfterTactics`。
- **普及**: 権利があり、習得した未普及の戦術があるとき、人間は選択画面（「あとで決める」もできる。軍事アドバイザー（F5）の戦闘経験のバーの隣のボタンから、いつでも開き直せる）、AI は `TacticTraits` の先頭からすぐに普及する。普及は志向の付与（`changeFreeTraitCount`）で、セーブに増えるのは権利の数だけ（`CvPlayer` のブロックの `uiFlag` 17）。
- **AI の指揮官**: 戦闘経験を受けてレベルアップできるようになったら、`TacticTraits` の先頭から取れる戦術を取る（`CvUnit::takeTactic`）。指揮官は主力の攻撃部隊に同行する（`StackPromotions` の「AI の同行」）。
- 指揮官のユニットは自分で作る（`iCombat` 0、`iCost -1`、指揮ユニットにしない）。与え方は志向の `Actions`（`OnGained` の `Units`）など。死亡すると戻らない（復活はまだない）。
- 撤退率は、昇進を自分で選ばずに得た場合も上限（`MAX_WITHDRAWAL_PROBABILITY`）を超えないようにした（全ユニット共通。`CvUnit::withdrawalProbability`）。
- 実装: `CvCommander.cpp`。選択の送信は ModNetMessage `-20261230`。説明文 `TXT_KEY_TRAIT_COMMANDER`・`_COMMANDER_EXPERIENCE`・`_COMMANDER_EXPERIENCE_CAP`。Python は `CyPlayer.isCommanderPlayer()`・`getCommanderRights()`・`countCommanderTacticsLeft()`・`countCommanderTacticsReady()`・`showCommanderPopup()`

## `TraitInfo/CombatLevel`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-30。文明の戦闘レベルにつき、全ユニットの戦闘力が上がる（FFH2 の「文明の戦闘レベル」が元）。レベルを上げるのは、大将軍（`bGreatGenerals`）と `Actions` の `iCombatLevel`（2026-12-31 のレビューで、大将軍だけの仕組みから分けた）。指揮官（`Commander`）がなくても使える。実在の文明はまだ使わない。
  - `<iCombatPercent>`（省略不可）: レベル 1 につき全ユニットの戦闘力 +X%。
  - `<iMaxLevel>`: レベルの上限。省略か `-1` で上限なし。上限に達したあとの大将軍は、このタグがないのと同じように生まれる。
  - `<bGreatGenerals>`: `1` なら、大将軍が生まれるたびにレベルが 1 上がる。次の 2 つは、これと一緒に使う。
  - `<bNoGreatGeneralUnit>`: `1` なら、レベルが上がるときは大将軍が現れない（必要な戦闘経験値は大将軍と同じように上がる）。
  - `<bAfterTactics>`: `1` なら、指揮官の「普及の権利」にならなかった大将軍だけを数える（戦術を配り終えたあと）。指揮官がなければすべて数える。
- レベルは `CvPlayer` に 2 つ持つ（数えた大将軍の数と、そのうち権利にならなかった数。ブロックの `uiFlag` 18）。`iCombatLevel` の分は別に 1 つ持つ（`m_iActionCombatLevel`。`uiFlag` 20。すべての志向に共通で、大将軍の数を足しても 0 を下回らない値で止める）。複数の志向が持っていれば、それぞれの条件と上限で計算して % を合計する。
- 戦闘力は `CvUnit::getExtraCombatPercent` に足す（陸・海・空のすべてのユニット。防御も含む）。閾値は BtS のまま（30、60、90…）。
- 表示: ユニットのマウスオーバー、戦闘の予測、軍事アドバイザー（F5）の戦闘経験のバーの隣。説明文 `TXT_KEY_TRAIT_COMBAT_LEVEL`（`bGreatGenerals` があれば `_GENERALS`）・`_AFTER_TACTICS`・`_NO_UNIT`・`_MAX`。
- Python: `CyPlayer.getCombatLevel()`・`getCombatLevelPercent()`、`CvTraitInfo.getCombatLevelPercent()`・`getMaxCombatLevel()`・`isCombatLevelGreatGenerals()`・`isCombatLevelNoGreatGeneralUnit()`・`isCombatLevelAfterTactics()`
