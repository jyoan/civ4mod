# ユニットのタグ

### `UnitInfo/PrereqOrTraits`（`BuildingInfo`・`CivicInfo` にも同名タグ）

- ファイル: `CIV4UnitInfos.xml`、`CIV4BuildingInfos.xml`、`CIV4CivicInfos.xml`
- `<TraitType>` を何個でも書ける。
- **どれか 1 つの志向を持つ**プレイヤーだけが生産・建設・採用できる（`CvPlayer::hasPrereqOrTrait()`。指導者・文明どちらの志向でも可）。
- ユニット・建物は、志向を持たないプレイヤーの生産候補に出ない（`canTrain` / `canConstruct` の `bTestVisible` より前で判定）。
- 社会制度は採用できず（`canDoCivics`）、社会制度の画面の一覧にも出ない（`CvCivicsScreen.py`。技術の前提を外す建物の `CivicOption` でも志向の前提は外れない）。
- 止めるのは生産・建設・採用の判定だけで、無料で配られるもの（開始ユニット、文明の無料建物、技術の無料ユニット、不思議の無料建物、イベント）には効かない。
- アップグレード先と偉人による建設は生産の判定を通るので制限される。
- 説明文は「必要条件: A または B」（既存の `TXT_KEY_REQUIRES` / `TXT_KEY_OR`。志向名はリンク）で、ペディアでは常に、ゲーム中は条件を満たさないときだけ表示（`CvGameTextMgr::buildPrereqOrTraitsString`）。
- そのつど判定するので既存のセーブにも効く。
- Schema の位置はユニット・建物が `PrereqBonuses` の後、社会制度が `TechPrereq` の後。
- ユニットの Schema（`CIV4UnitSchema.xml`）はこのために Mod に追加した

### `UnitInfo/CityPrereqs/iPopulation`、`CityPrereqs/CultureLevel`、`CityPrereqs/OrTerrains`、`CityPrereqs/OrFeatures`、`CityPrereqs/RawVicinityBonuses`、`CityPrereqs/VicinityBonuses`、`CityPrereqs/OrImprovements`

- ファイル: `CIV4UnitInfos.xml`
- ユニットの都市の前提。
- 建物の同名タグ（建物の節）と同じ書式・同じ判定で、判定（`CvCity::hasPrereqOrTerrains` など）と説明文（`CvGameTextMgr::buildPrereqVicinityString`・`buildPrereqCityLevelString`）は建物と共通。
- 地形・地形の特徴・未開発の資源は満たさないと生産の一覧に出ない。
- 開発済みの資源・施設・文化レベル・人口は灰色で出る（`CvCity::hasCityPrereqs`。`canTrain` の `bTestVisible`）。
- 人口は生産の列に入れるときだけ確かめる（`bContinue`）。
- ほかは生産中も確かめ、満たさなくなると列から外れる。
- アップグレードも BtS と同じく、そのユニットを生産できる都市（`CvUnit::getUpgradeCity` の `canTrain`）が要るので、都市の中・近くでアップグレードするときは前提を満たす都市が要る。
- AI は `canTrain` を通るので前提を守る。
- そのつど判定するのでセーブデータは変わらない。
- 説明文は建物と同じキー（`TXT_KEY_BUILDING_PREREQ_VICINITY` など）で、ペディアでは常に、ゲーム中は満たしていない条件だけ。
- Python は `CvUnitInfo` の同名の関数（`getPrereqPopulation()`、`getNumPrereqOrTerrains()` / `getPrereqOrTerrain(i)` など）。
- キャッシュの形式: `CvUnitInfo` `uiFlag=2`

### `UnitInfo/iStationedAttitudeChange`

- ファイル: `CIV4UnitInfos.xml`
- 2026-11-24。諸子百家の張儀（縦横家）。
- そのユニットがほかのプレイヤーの都市のタイルにいる間、その都市の持ち主（AI）のユニットの持ち主への態度 +値（負なら悪化）。
- 都市ごと・ユニットごとに足し合わせる。見えないユニット（スパイと同じ `InvisibleType`）も数える（`CvPlayerAI::AI_getStationedUnitAttitude`。`AI_getAttitudeVal` に入る）。
- 外交画面の態度の内訳に `TXT_KEY_MISC_ATTITUDE_STATIONED_UNITS`（「+3: 都市に滞在する使節による印象」）。
- ユニットの説明（ペディア・生産の候補・マップ上のユニット）に `TXT_KEY_UNIT_STATIONED_ATTITUDE`（「ほかの文明の都市にいる間、その文明の態度+3」）。
- 都市の様子は既存の `bInvestigate`（旧スパイ）、強制和平は呪文（`reqInWarEnemyCity`・`spellForcePeaceWithCityOwner`。`docs/spells.md`）。
- `CvUnitInfo` の `uiFlag` を 5 にした。
- Python: `CvUnitInfo.getStationedAttitudeChange()`

### `UnitInfo/iUpgradeDiscount`

- ファイル: `CIV4UnitInfos.xml`
- 2026-11-26（シャルルマーニュの聖騎士の案）。
- そのユニットからアップグレードするときの費用の割引率 %（100 で無料。マイナスで割増）。
- 昇進の割引と志向・社会制度の `UnitCombatUpgradeDiscounts` に**足し算**して 1 回で引く（`CvUnit::upgradePrice`）。合計 100% 以上で無料。
- `UnitCombatUpgradeDiscounts` と違い、兵科のないユニット（偉人など）にも効く。
- Python の `getUpgradePriceOverride` が値を返したときは、そちらが優先される（BtS どおり）。
- ユニットの説明（ペディア・生産の候補・マップ上のユニット）に `TXT_KEY_UNIT_UPGRADE_COST_MODIFIER`（「アップグレードに必要な[ICON_GOLD] -100%」）。
- キャッシュの形式: `CvUnitInfo` `uiFlag=6`。
- Python: `CvUnitInfo.getUpgradeDiscount()`

### `UnitInfo/iGreatWorkOccupationTurns`

- ファイル: `CIV4UnitInfos.xml`
- 2026-11-28（アステカの労働者の生贄）。
- 偉人の傑作（`iGreatWorkCulture`）を作ったときの、都市の反乱（占領）の期間の扱い。
- 0（省略時）は BtS どおり反乱を終わらせる。N（1 以上）なら反乱の期間を N ターン短くするだけ（`CvUnit::greatWork`）。
- 傑作の文化の量と文化の更新のタイマーは BtS のまま。
- ユニットの説明（ペディア・生産の候補）の傑作の行の下に `TXT_KEY_UNIT_GREAT_WORK_OCCUPATION`（「大作は反乱を終わらせず、反乱の期間を N ターン短くする」）。
- 偉人の 3 つの任務（`iBaseHurry`・`iBaseTrade`・`iGreatWorkCulture`）は BtS でも偉人かどうかを見ないので、値を書けば労働者など偉人でないユニットも使える（新しいコードは不要）。

### `UnitInfo/iCostGrowthPercent`・`UnitInfo/CostGrowthUnitClasses`

- ファイル: `CIV4UnitInfos.xml`
- 2026-12-03（中国の諸子百家の 7 人）。
- `CostGrowthUnitClasses` に書いたユニットクラスのユニットを都市で完成させるたびに、このユニットの生産コストが `iCostGrowthPercent`% ずつ**複利**で増える（50 なら 60、90、135…）。`CvPlayer::getProductionNeeded(UnitTypes)`。
- 数えるのはプレイヤーごとの「都市で完成させた数」（`CvPlayer::m_paiUnitClassTrained`、`CvCity::popOrder`）。死んだり定住したりしても減らない。イベント・呪文・買収などで得たユニットは数えない。
- 世界ユニット（`iMaxGlobalInstances` 1）のようにクラスごとに 1 体しか作れないユニットを、まとめて 1 つの系列として数えるためのタグ（`iInstanceCostModifier` は今いる数なのでこの用途に使えない）。
- ユニットの説明（ペディア・生産の候補）に `TXT_KEY_UNIT_COST_GROWTH`（「作るたびにコストが 50% ずつ増える（複利）」）。
- セーブ: `CvPlayer` `uiFlag=23`。キャッシュ: `CvUnitInfo` `uiFlag=8`。
- Python: `CvUnitInfo.getCostGrowthPercent()`

## AI: 交易任務を持つ船

- 2026-12-25。自動テストで確認（2026-12-29、`civ-design` の `tributeShip`）。BtS の AI は、交易任務（`iBaseTrade`・`iTradeMultiplier`）を陸の偉人でしか使わない。探索用の船（`UNITAI_EXPLORE_SEA`）が交易任務を持つときは、探索するものがなくなると、いちばん高く売れる外国の港へ行って任務を行う（`CvUnitAI::AI_shipTrade`。`CvMultipleMasters.cpp`）。得る金がユニットの生産コストより少なければ行わない。
- 使うユニット（`civ-design`）: 進貢船（琉球）。

### `UnitInfo/EraCombats`・`bAttackOnlyInOwnBorders`・`RefugeImprovements`

- 2026-12-26（ストラティオティス）。自動テストで確認（2026-12-29、`civ-design` の `themata`）。コードは `CvUnit.cpp`・`CvUnitAITags.cpp`。
- `EraCombats`（`EraCombat` の一覧: `EraType`・`iCombat`）: 持ち主の今の時代の値が戦闘力になる。書いていない時代は `iCombat`。`iCombat` は 0 にしない。
- `bAttackOnlyInOwnBorders`: 自分の領土の外のタイルは攻撃できない（敵の都市・ユニットのいるタイルに入れない）。自分の領土の中では攻撃できる。
- `RefugeImprovements`: AI（と自動化）の労働者は、2 タイル以内に敵が来ると、6 タイル以内の自分の領土のこの施設へ行ってこもる。なければ都市へ戻る（`CvUnitAI::AI_workerRefuge`）。手で動かすユニットには効かない。
- セーブ（キャッシュ）: `CvUnitInfo` `uiFlag=13`。
- 戦闘力のある労働者は、`iCombatLimit` を 100 にする（労働者の 0 のままだと一度も攻撃できない。2026-12-29 に直した）。`NotUnitAIs` には `UNITAI_WORKER` 以外を書く。`NotUnitAIs` を書かないと、AI の役割の判定が戦闘・探索の役にも使い（開始時の無料ユニットなど）、その個体には自動化と「道を敷いて移動」が出ない（2026-12-26）。
- 検証: `UNIT_TEST_GUARD_WORKER`

### `UnitInfo/bNoGrantedExperience`

- 2027-01-02（イブラヒムのため。大将軍 1 人と同じタイルに置くと、経験値 20 をすべて受け取れてしまう）。コードは `CvUnit::canBeGivenExperience`（`CvUnitTags.cpp`）。
- 大将軍の経験値の分け前（`canGiveExperience`・`giveExperience`。数にも入らない）と、部族の村の経験値（`canReceiveGoody`）を受け取らない。BtS の `canAcquirePromotionAny` の代わりにこの関数を呼ぶ。
- 戦闘・`FreeXP`・`Actions`・Python・イベントの経験値はそのまま。
- 説明文 `TXT_KEY_UNIT_NO_GRANTED_EXPERIENCE`。キャッシュ: `CvUnitInfo` `uiFlag=17`。
- 検証: `UNIT_TEST_COMMANDER`（自動テスト `noGrantedExperience`）
