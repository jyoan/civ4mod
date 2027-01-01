# 昇進のタグ

呪文のタグは `docs/tags/spell.md`、戦闘力のタグは `docs/tags/promotion-combat.md`。

## 昇進

### `PromotionInfo/Expire/iChance`、`Expire/bByCombat`、`CombatPromotions/Victory`、`CombatPromotions/iVictoryChance`

- ファイル: `CIV4PromotionInfos.xml`
- 状態の昇進と戦闘結果（第 1 段階。名前は FFH2 と同じ。`CombatPromotions/Victory` / `CombatPromotions/iVictoryChance` だけ新規）。
- `Expire/iChance`: 自分のターンの開始時に ○% で消える（`CvUnit::doTurnPromotions`）。
- `Expire/bByCombat`: 戦闘で生き残ると消える。
- `CombatPromotions/Victory`: 戦闘に勝利すると `CombatPromotions/iVictoryChance`%（省略時 100）でその昇進を得る。
- 戦闘の処理は `CvUnit::doCombatPromotions`（`updateCombat` の決着時、両ユニットがまだ存在するうちに呼ぶ）で、**戦闘中に持っていた昇進**で判定し、戦闘で消える昇進を外してから勝利の効果を与える（勝利で得た昇進はその戦闘では消えない）。
- 勝利は「相手が倒れて自分が生き残った」とき（自爆ユニットは除く。撤退は勝者なし）。
- 対象は通常の攻撃・防御だけで、空中戦・迎撃・爆撃・付随ダメージ・核は含まない。
- 昇進がその兵科で取れるかはチェックしない。
- 状態用の昇進は `UnitCombats` を空にしてレベルアップで選べないようにする。
- 乱数は `getSorenRandNum`。
- セーブデータは変わらない。
- `CombatPromotions/Victory` は昇進を参照するので `readPass2` で読む

### `PromotionInfo/Expire/bWhenHealed`、`CombatPromotions/Apply`、`CombatPromotions/iApplyChance`、`FreeXP/iPerTurn`、`FreeXP/iCap`

- ファイル: `CIV4PromotionInfos.xml`
- 第 2 段階（名前は FFH2 と同じ。`CombatPromotions/iApplyChance` / `FreeXP/iCap` だけ新規）。
- ターンの開始時（`doTurnPromotions`、回復の後）に、`FreeXP/iPerTurn` の経験値を足し（戦闘の経験値ではないので補正・大将軍ポイントなし。**ユニットの経験値が `FreeXP/iCap`（省略時 100）に達したらそれ以上増えない**）、`Expire/bWhenHealed` はダメージ 0 なら消える。
- `CombatPromotions/Apply`: 戦闘の後、生き残った相手に `CombatPromotions/iApplyChance`%（省略時 100）でその昇進を与える（与える側が倒れていても与える。戦闘で消える昇進を外した後、勝利の効果の前）。
- `CombatPromotions/Apply` も `readPass2` で読む
- `FreeXP/iTurns`（2027-01-01）: `iPerTurn` を、毎ターンではなくこのターン数ごとに足す（省略すると 1）。ユニットが作られたターンから数える。標準の速度のターン数で、ほかの速度では `iGrowthPercent` で伸び縮みする。

### `PromotionInfo/Presences`（`Presence`）

- ファイル: `CIV4PromotionInfos.xml`。コードは `CvPresences.cpp`
- 2027-01-01（スレイマンの宰相イブラヒムのため）。昇進を持つユニットが都市のタイルにいる間だけ働く効果。`Presence` を何個でも書ける。
- どの都市で働くか: `CityOwner` が `OWN`（自分のチームの都市）・`FOREIGN`（戦争していない他チームの都市）・`ENEMY`（戦争中のチームの都市）。`CityCondition` で都市を絞れる（`bCapital` など。都市の持ち主から見た条件）。蛮族の都市は `ENEMY`。
- 効果（複数のユニット・昇進の値は足す）:
  - `iMilitaryProductionModifier`: 都市の軍事ユニットの生産 %（`CvCity::getProductionModifier`）
  - `iCombatPercent`・`iRange`: 都市から `iRange` マス以内の、自分のチームのユニットの戦闘力 %（`getConditionalCombatPercent`。戦闘の内訳は `TXT_KEY_COMBAT_PLOT_PRESENCE_MOD`）。0 なら都市のタイルだけ
  - `iCityAttackPercent`: その都市を攻撃する自分のチームのユニットの戦闘力 %（都市攻撃と同じ場所。内訳は `TXT_KEY_COMBAT_PLOT_PRESENCE_CITY_MOD`）
  - `iAttitudeTurns`: このターン数ごとに、都市の持ち主の自分への態度が +1。`iMaxAttitude`: その上限（省略か -1 で上限なし）。`iAttitudeDecayTurns`: 去ったあと、このターン数ごとに 1 ずつ戻る（省略か 0 なら戻らない）。標準の速度のターン数
  - `bRevealWarPlans`・`bRevealHiddenAttitude`: 都市の持ち主の戦争計画・態度の隠れた部分が見える（志向の `Reveal`・パッシブの諜報任務と同じ場所。`canSeeWarPlans`・`canSeeHiddenAttitude`）
  - `bAlwaysTalks`: 都市の持ち主の AI が交渉を拒まない（`AI_isWillingToTalk`。宣戦の直後と、取引をやめさせられた直後）。条件を受けるかどうかは AI の判断のまま
- 態度は 1/10000 点単位で `CvPlayer` のブロックに貯める（`m_aiPresenceAttitude`・`m_aiPresenceAttitudeDecay`。`uiFlag` 22）。数えるのは都市の持ち主のターンの始め（`updatePresenceAttitudes`）。態度の内訳は `TXT_KEY_MISC_ATTITUDE_PRESENCE`。
- 戦争になっても、都市にいるユニットが追い出されるかどうかは BtS のまま（見えないユニット・敵の領土に入れるユニットは残る）。
- AI: 戦えないユニットがこの昇進を持つと、効果の価値が最も高い都市へ移動してとどまる（`AI_presenceMove`。`AI_update` の先頭で、ユニット AI の種類に関係なく働く）。昇進の価値は `AI_presencePromotionValue`（戦争の計画がない間は、`ENEMY` の駐在を 1/4 に見る）。戦えるユニットの動きは変わらない。
- 説明文: `TXT_KEY_PROMOTION_PRESENCE_*`。見出しの行（自国の都市に駐在中など）の下に効果を並べる。
- Python: `CvPromotionInfo.getNumPresences()`・`getFreeXPTurns()`、`CyUnit.getPresenceCombatPercent()`・`getPresenceCityAttackPercent(pCity)`、`CyCity.getPresenceMilitaryProductionModifier()`、`CyPlayer.getPresenceAttitude(ePlayer)`・`AI_isWillingToTalk(ePlayer)`

### `PromotionInfo/BarbarianExperience/bNoCap`、`BarbarianExperience/bGreatGeneral`

- ファイル: `CIV4PromotionInfos.xml`
- 2026-12-28。蛮族を倒しても経験値が常に通常に入る能力（大将軍ポイントは別に切り替える。ユーザーの指示）。
- どちらも蛮族と動物の両方が対象で、経験値を得る側のユニットの昇進で決まる。片方だけでも使える。
- `bNoCap`: 蛮族・動物との戦闘で経験値の上限（`BARBARIAN_MAX_XP_VALUE` 10・`ANIMAL_MAX_XP_VALUE` 5）がかからない。
- `bGreatGeneral`: 蛮族・動物との戦闘の経験値も大将軍のポイントに数える（BtS は数えない）。`bNoCap` がなければ、経験値が上限に達したユニットの戦いでもポイントは入る。
- 勝利・撤退・迎撃の経験値を渡す 8 か所で、`CvUnit::maxXPValueAgainst`・`isGreatGeneralCombatAgainst`（`CvUnitTags.cpp`）を使う。経験値の量（`MAX_EXPERIENCE_PER_COMBAT` など）は変えない。
- AI の判断は要らない（配られた昇進は自動で働く）。セーブデータは変わらない。
- 説明文 `TXT_KEY_PROMOTION_BARBARIAN_NO_XP_CAP`・`TXT_KEY_PROMOTION_BARBARIAN_GREAT_GENERAL`。
- Python は `CvPromotionInfo.isBarbarianNoXPCap()`・`isBarbarianGreatGeneral()`
- キャッシュの形式: `CvPromotionInfo` `uiFlag=45`

### `PromotionInfo/CombatSpoils/iGold`、`CombatSpoils/iCapturePercent`

- ファイル: `CIV4PromotionInfos.xml`
- 第 3 段階（名前は FFH2 と同じ）。
- どちらも勝者の（戦闘中に持っていた）昇進の値を**足し算**する。
- `CombatSpoils/iGold`: 勝利すると合計が正なら資金を得る（メッセージ `TXT_KEY_MISC_GOLD_FROM_COMBAT`）。
- `CombatSpoils/iCapturePercent`: 勝利すると合計 % で、倒したユニットと同じ種類のユニットを勝者のタイルに新しく作る（倒したユニットの昇進・経験値は引き継がない。新しいユニットと同じく志向の昇進の組などは付く。そのターンは動けない。メッセージは BtS の `TXT_KEY_MISC_YOU_CAPTURED_UNIT`）。
- 捕獲しないのは、倒したのが動物（領土に入れないため）、陸と海などドメインが違う、陸のユニットが水上から勝った（船からの上陸攻撃）、勝者が蛮族のとき

### `PromotionInfo/CombatSpoils/iBarbarianCapturePercent`、`CombatSpoils/CapturePrereqTech`

- ファイル: `CIV4PromotionInfos.xml`
- 2026-12-24。チンギスの志向（草原の統一）の見直しから。
- `iBarbarianCapturePercent`: 倒したのが蛮族のユニットのとき、`iCapturePercent` に足す %。動物は捕獲しない（`iCapturePercent` と同じ）。
- `CapturePrereqTech`: この昇進の `iCapturePercent` は、持ち主のチームがその技術を得てから働く。`iBarbarianCapturePercent` には関係しない（技術の前でも働く）。昇進ごとに見る。
- 2 つを合わせると「初めは蛮族だけを仲間にし、技術の後はほかの文明のユニットも」になる。
- 捕獲しない場合、作られるユニット、メッセージは `iCapturePercent` と同じ。合計は `CvUnit::getCapturePercent(ePromotion, pLoser)`。
- 説明文 `TXT_KEY_PROMOTION_BARBARIAN_CAPTURE`、`TXT_KEY_PROMOTION_COMBAT_CAPTURE_TECH`（「…の獲得後」）。
- 技術は昇進より先に読み込まれるので `read` で番号に変える。
- Python は `CvPromotionInfo.getBarbarianCapturePercent()`・`getCapturePrereqTech()`
- キャッシュの形式: `CvPromotionInfo` `uiFlag=39`

### `PromotionInfo/CombatSpoils/iHealPercent`、`Enslavement/iChance`、`Enslavement/EnslavedUnitClass`、`Enslavement/UnitClasses`、`CombatSpoils/iGoldStealPercent`、`CombatSpoils/iGoldStealMax`、`CombatPromotions/iStealChance`

- ファイル: `CIV4PromotionInfos.xml`
- 第 4 段階の戦闘結果（勝利の判定は第 1 段階と同じ。志向・建物から与えるときは、この昇進を与える）。
- `CombatSpoils/iHealPercent`（FFH2 と同じ名前）: 勝利するとダメージを ○ 回復（合計）。
- 奴隷化（FFH2 の `Enslavement/iChance` を昇進にしたもの。CGE の奴隷制）: 勝利すると、昇進ごとに順に `Enslavement/iChance`% で判定し、倒した相手を「`Enslavement/UnitClasses`（`<EnslavementUnitClass>` が倒した相手の `UnitClassType` + `Enslavement/EnslavedUnitClass`）で相手のユニットクラスに書いたもの、なければ `Enslavement/EnslavedUnitClass`」のユニットクラス（勝者の文明のユニット）として勝者のタイルに作る（そのターンは動けない）。
- 対応表で `Enslavement/EnslavedUnitClass` を `NONE` にすると、そのユニットクラスは捕らえない。
- 捕獲（`CombatSpoils/iCapturePercent`）が起きたときは奴隷化しない。
- 捕獲と同じく、動物・勝者が蛮族・倒した相手が消える召喚ユニットのときは不可。
- 作るユニットがいられないタイル（陸のユニットを海上に、など。勝者の都市・砦は可）と、ユニットクラスの数の上限も不可（`canInitUnitOnPlot`。召喚と共通）。
- `CombatSpoils/iGoldStealPercent` / `CombatSpoils/iGoldStealMax`（CGE の収奪）: 勝利すると、相手の持ち主の国庫の ○% を奪う（最大 ○。省略・-1・0 なら上限なし。どちらも合計で、-1 は 0 として読む）。
- `CombatPromotions/iStealChance`（CGE の武勇）: 勝利すると ○%（合計）で、相手が戦闘中に持っていて自分が持っていない昇進を 1 つ（ランダム）得る。
- 大将軍の昇進（`isLeader`）と状態の昇進（`UnitCombats` が空）は対象外。
- 奴隷化・国庫・昇進は両者にメッセージ。
- 処理の順は 勝利の昇進 → 資金 → 国庫 → 回復 → 捕獲 → 奴隷化 → 昇進の奪取（`CvUnit::doCombatPromotions`）

### `PromotionInfo/CombatSpoils/CostCommercePercents`、`CombatSpoils/iExperiencePercent`、`CombatSpoils/bUpgradeToLoser`、`CombatPromotions/iStealCount`

- ファイル: `CIV4PromotionInfos.xml`
- 2026-12-22。マプチェのラウタロの志向のため（撃破で研究・経験値・昇進を奪い、倒した相手のユニットに変わる）。
- どれも勝者の（戦闘中に持っていた）昇進の値の合計で、攻撃でも防御でも勝てば働く。勝者が蛮族のときは働かない。`CvUnit::doCombatPromotions` の最後（昇進の奪取 `iStealChance` の後）に、この順で処理する。
- `CombatSpoils/CostCommercePercents`: `<iCommerce>` を金・研究・文化・諜報の順に並べる（BtS の `CommerceChanges` と同じ形。商業の Info は昇進より後に読み込まれるので、名前では書けない）。倒したユニットの種類の生産コスト（`CvUnitInfo::getProductionCost`。ゲームの速度の `iTrainPercent` をかける）のこの % を得る（`CvUnit::doCombatCostCommerces`）。
  - 金は国庫、研究は研究中の技術（ないときは捨てる）、文化は首都（ないときは捨てる）、諜報は倒したユニットのチームへの諜報ポイント（蛮族と動物が相手なら捨てる）。
  - 商業ごとにメッセージ `TXT_KEY_MISC_COMMERCE_FROM_COMBAT`。
  - 動物（`iCost` -1）など、作れないユニットからは得ない。
- 以下の 3 つは、倒したのが動物なら働かない。
- `CombatSpoils/iExperiencePercent`: 倒したユニットの経験値のこの % を足す（`changeExperience`）。
- `CombatPromotions/iStealCount`: 倒したユニットが戦闘中に持っていて、自分が持っていない昇進を、この個数まで奪う（`CvUnit::stealCombatPromotions`）。どれかの昇進が -1 なら全部。自分の兵科では選べない昇進も付く。大将軍の昇進（`isLeader`）と状態の昇進（`UnitCombats` が空）は除く（`iStealChance` と同じ）。
  - 系統の手前から順に奪う: 前提の昇進（`PrereqPromotion`、`PrereqOrPromotion1`・`2`）がまだ奪う候補に残っている昇進は後回し（OR の前提は、どちらかを自分が持っていれば待たない）。取れる候補の中からランダム（`getSorenRandNum`）。
  - 1 つごとに `iStealChance` と同じメッセージ（`TXT_KEY_MISC_PROMOTION_STOLEN`・`_BY`）。
- `CombatSpoils/bUpgradeToLoser`: 倒したユニットのユニットクラスが、自分のユニットのアップグレードの線の先（何段先でもよい。途中は自分の文明のそのクラスのユニットのアップグレード先をたどる）にあれば、そのクラスの自分の文明のユニットに変わる（`CvUnit::getCombatUpgradeType`）。相手の固有ユニットからは、自分の文明の同じクラスのユニットになる。
  - 変わるのは `updateCombat` の最後で、攻撃で勝ったときは前進の後（`CvUnit::upgradeFromCombat`）。`CvUnit::upgrade` と同じく新しいユニットを作って `convert` で引き継ぐ（昇進・経験値・ダメージ・残りの移動力。古いユニットは遅れて消える）。資金・前提の技術・資源・場所は問わず、ターンは終わらず、経験値の上限（`iMaxExperienceAfterUpgrade`）もかけない。
  - ユニットクラスの数の上限とタイル（陸のユニットを海上に、など）は `canInitUnitOnPlot` で調べる。
  - メッセージ `TXT_KEY_MISC_UNIT_UPGRADED_FROM_COMBAT`。`OnCreated`・`OnDeath` の出来事は起きない（`s_bReplacingUnit`）。
- AI: 志向から無料で配る昇進を想定し、昇進の選び方の価値（`AI_promotionValue`）には足していない。
- 説明文 `TXT_KEY_PROMOTION_COMBAT_COST_COMMERCE`・`TXT_KEY_PROMOTION_COMBAT_EXPERIENCE_PERCENT`・`TXT_KEY_PROMOTION_COMBAT_PROMOTION_STEAL_ALL`・`TXT_KEY_PROMOTION_COMBAT_PROMOTION_STEAL_COUNT`・`TXT_KEY_PROMOTION_UPGRADE_TO_LOSER`。
- Python は `CvPromotionInfo.getCombatCostCommercePercent(iCommerce)`・`getCombatExperiencePercent()`・`getCombatPromotionStealCount()`・`isUpgradeToLoser()`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=35`

### `PromotionInfo/bRivalTerritory`

- ファイル: `CIV4PromotionInfos.xml`
- ユニットの同名のタグの昇進版。
- 国境を開いていない他国の領土にも入れる（`CvUnit::isRivalTerritory`）。
- セーブしない値で、`updatePromotionCounts` で数え直す。
- RFC のオランダ「艦船が他国の領土に入れる」。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=15`

### `PromotionInfo/Movement/bRiverNavigation`

- ファイル: `CIV4PromotionInfos.xml`
- 艦船が川を進める（ヴァイキングの「川の遡上」）。
- 川に面した陸のタイル（`CvPlot::isRiver`。都市を除く）に入れる（`CvUnit::canSailOnRiver`、`canMoveInto` の `DOMAIN_SEA`）。
- どのタイルから入れるかは経路探索（`pathValid`）で確かめる（`CvPlot::isRiverPassage`）: 水のタイルからはどの川のタイルにも入れる（河口）。
- 陸のタイルどうしでは、川に沿うとき（交易網と同じ `isRiverConnection`）か、川をはさんで向かい合うとき（`isRiverCrossing`）だけ進める。
- 都市は BtS のまま（味方の都市だけ。運河）。
- 川のタイルの移動コストは、地形・地形の特徴によらず 1 で、道路は使わない（`CvPlot::movementCost`）。
- 川のタイルは船が行動できる場所になる（`isValidDomainForAction`）ので、攻撃されると自分で守る（地形の防御も受ける）。
- 船から陸のユニットへの攻撃と、陸の施設の略奪はできない（BtS と同じ。`canMoveInto`・`canPillage`）。攻撃は `Movement/bRiverAttack` の昇進があればできる（2026-11-28）。
- 運んでいる陸上ユニットは、タイルが陸なので普通の移動で降りられ、そこから攻撃しても上陸の不利はない。
- 全員が川を進めるグループを川のタイルへ動かすと、積んだユニットを上陸させずに船ごと進む。
- 敵のユニットがいるときは従来どおり上陸攻撃になる（`CvSelectionGroup::isAmphibPlot`）。
- 他国の領土に入る条件は変えない。
- AI: 経路探索は同じものを使うので、AI の船も川を通る。`CvUnitAI::AI_plotValid` で川のタイルも行き先・攻撃の相手の候補になる（2026-11-29）。川を使う計画までは立てない（立地に左右され活躍が限られるので見送り）
- セーブしない値で、`updatePromotionCounts` で数え直す。
- 説明文 `TXT_KEY_PROMOTION_RIVER_NAVIGATION`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=17`。
- Python は `CvPromotionInfo.isRiverNavigation()`、`CyUnit.isRiverNavigation()`

### `PromotionInfo/Movement/bFreeEmbark`

- ファイル: `CIV4PromotionInfos.xml`
- 陸上ユニットが海上の船に乗るときは移動力を使わず（最小の 1/60）、海上の船から陸へ降りるときは普通の移動と同じ（降りた先の地形のコスト）になる。
- BtS では、乗るのに 1（`CvPlot::movementCost`）を使ったうえ、船に積まれた時点で残りの移動力もすべて捨て（`CvUnit::setTransportUnit` の `finishMoves`。都市での積み込みも同じ）、降りるのに残りの移動力すべてを使う（`movementCost`。経路探索も同じ）。
- このタグを持つユニットは、積まれても移動力を捨てない。
- 上陸攻撃の不利（水陸両用の役目）は変えない。
- 都市や川のタイルにいる船（陸のタイル）との乗り降りは、もともと普通の移動。
- セーブしない値で、`updatePromotionCounts` で数え直す。
- 説明文 `TXT_KEY_PROMOTION_FREE_EMBARK`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=17`。
- Python は `CvPromotionInfo.isFreeEmbark()`、`CyUnit.isFreeEmbark()`

### `PromotionInfo/Pillage/bNoMoveCost`、`Pillage/iHealPercent`

- ファイル: `CIV4PromotionInfos.xml`
- 略奪（`CvUnit::pillage`）の効果。
- `Pillage/bNoMoveCost`: 略奪で移動力を使わない（BtS は 1 使う）。
- 略奪を始めるのに移動力が残っている必要があるのは BtS と同じ。
- 同じタイルの施設と道路を続けて略奪し、そのまま進める。
- `Pillage/iHealPercent`: 略奪するたびに最大 HP の ○% を回復（昇進の値の合計）。
- どちらも略奪するときに昇進を調べる（セーブしない）。
- 説明文 `TXT_KEY_PROMOTION_PILLAGE_NO_MOVE_COST`・`TXT_KEY_PROMOTION_PILLAGE_HEAL`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=17`。
- Python は `CvPromotionInfo.isPillageNoMoveCost()`・`getPillageHealPercent()`

### `PromotionInfo/Pillage/iExperience`

- ファイル: `CIV4PromotionInfos.xml`
- DoC のタタールの UP から。
- 施設を略奪するたびに経験値 +N（昇進の値の合計。`CvUnit::pillage`）。
- 自分のチームの領土の略奪では得ない（2026-11-28 から。自分の施設を壊して稼ぐのを防ぐ）。
- 道路の略奪では得ない。
- 戦闘の経験値ではないので、大将軍のポイントにならず、指揮官（Leadership）の % もかからない。
- 昇進を選べるようになるかはすぐ判定する。
- 説明文 `TXT_KEY_PROMOTION_PILLAGE_EXPERIENCE`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=18`。
- Python は `CvPromotionInfo.getPillageExperience()`

### `PromotionInfo/Movement/ImpassablePlotPassages`

- ファイル: `CIV4PromotionInfos.xml`
- 通行不可タイルに入る昇進。
- `<ImpassablePlotPassage>`（`TerrainType` か `FeatureType` のどちらか + `iDamagePercent`）を何個でも。
- 書いた通行不可タイルに入れ（`CvUnit::canMoveInto`。経路探索も同じ判定）、そこで自分のターンの開始時を迎えると最大 HP の ○% のダメージを受ける（`CvUnit::doTurn`。BtS の地形の特徴のダメージの直後、回復の前。0 で無傷。**死ぬことがある**。輸送中は受けない）。
- `TERRAIN_PEAK` は山岳のタイルを指す。
- 判定は `CvPlot::isImpassable` と同じ順（山岳 → 地形の特徴 → 地形）で、同じタイルに複数の昇進があれば最も少ないダメージ（`CvUnit::getImpassablePlotPassageDamage`）。
- ユニットの `bCanMoveImpassable` はそのままで、ダメージなし。
- **陸上ユニットは氷河の上も歩ける**: BtS の氷河は水上にしかないので、書いてあれば「陸上ユニットは水上に入れない」も外す（`canMoveInto`、`CvPlot::isValidDomainForAction`、`shouldLoadOnMove`）。
- 氷河にいる陸上ユニットは海からの攻撃の扱いを受けない（上陸のペナルティなし、砲兵も攻撃可、撤退可。`CvUnit::maxCombatStr`、`canAttack`、`withdrawalProbability`、戦闘の説明文）。
- 船が陸に入れない規則は変えないので、`TERRAIN_PEAK` を書いても船は山岳に入れない（氷河には入れる）。
- ユニットの `TerrainImpassables` も変えないので、ガレー船のように外洋に入れない船は、外洋の上の氷河にも入れない（自国の文化圏内なら入れるのは BtS の外洋と同じ）。
- **攻撃は BtS のまま**: 昇進のないユニットは、通行不可タイルのユニットを近接攻撃できない（砲撃・空爆は可）。
- 昇進を失ったときはそのタイルに留まり、出ることはできるが（BtS の無効な場所からの移動と同じく移動力をすべて使う）、ダメージは受けなくなる。
- AI の判断は変えていない（AI も通行不可タイルを経路に使う）。
- そのつど判定するのでセーブデータは変わらない。
- 説明文は `TXT_KEY_PROMOTION_IMPASSABLE_PASSAGE`（「通行できる: 氷河」）/ `_DAMAGE`（「通行できる: 山岳（そこでターンを迎えると最大HPの34%のダメージ）」）。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=6`。
- Python は `CvPromotionInfo.getNumImpassablePlotPassages()` / `getImpassablePlotPassageTerrain(i)` / `Feature` / `Damage`

### `ImpassablePlotPassage` の `iExtraMoveCost`・`bRemoveFeature`、`PromotionInfo/Movement/iRiverCrossingDamagePercent`

- ファイル: `CIV4PromotionInfos.xml`
- 砕氷船と吸血鬼のためのもの。
- `iExtraMoveCost`（省略時 0）: そのタイルに入る追加の移動コスト。
- ユニットの移動力が上限で、同じタイルに複数の昇進があれば最も少ないもの（`CvPlot::movementCost`・`CvUnit::getImpassablePlotPassageMoveCost`）。
- `bRemoveFeature`（省略時 0）: そのタイルに入ると地形の特徴が消える（`CvUnit::move`。移動コストは消える前の分を払う）。
- 水上の特徴を消すのは船だけで、氷河を歩く陸上ユニットは消さない。
- 氷河の上に陸上ユニットがいれば、最寄りの有効なタイルへ移る（`CvPlot::verifyUnitValidPlot`）。
- `Movement/iRiverCrossingDamagePercent`: 川を渡るたびに最大 HP の ○% のダメージ（昇進の合計。`CvUnit::move`）。
- グループの移動の途中なので死なせず、HP 1 で止める。
- 水陸両用や橋梁建設があっても受ける。
- AI は避けない。
- 説明文は `TXT_KEY_PROMOTION_IMPASSABLE_PASSAGE_MOVE_COST`（「（移動コスト+1）」）・`TXT_KEY_PROMOTION_IMPASSABLE_PASSAGE_REMOVE`（「（入ると消える）」）・`TXT_KEY_PROMOTION_RIVER_CROSSING_DAMAGE`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=7`

### `PromotionInfo/bNoDamagePenalty`

- ファイル: `CIV4PromotionInfos.xml`
- 傷を負っても戦闘力が下がらない（Civ5 の日本の武士道）。
- `CvUnit::currCombatStr` が最大戦闘力をそのまま返すので、`currFirepower` も下がらず、戦闘の勝率とダメージは無傷と同じになる。
- **HP はそのまま**なので、耐えられる攻撃の回数は減り、0 になれば死ぬ。
- 航空ユニットには効かない（`CvUnit::isNoDamagePenalty`。迎撃率と爆撃率も HP のまま）。
- ユニットの表示（ホバー、スタックの一覧、選択中のパネル）も合わせてある。
- 軍事顧問の地図の戦力の合計（`CvPlayer` の `SHOW_*`）は HP の分を引いたまま。
- セーブには保存せず、ロード時に昇進から数え直す（`m_iNoDamagePenaltyCount`）。
- 志向から配るときは `FreePromotionSets` を使う

### `PromotionInfo/bChooseGoody`

- ファイル: `CIV4PromotionInfos.xml`
- 部族集落の報酬を選べる（Civ5 のショショーニのパスファインダー）。
- その昇進を持つユニットが部族集落に入ると、人間のプレイヤーには報酬を選ぶ画面が出る（`CvPlayer::launchChooseGoodyPopup`）。
- 選択肢は難易度の報酬の一覧（`HandicapInfo/Goodies`）のうち、そこで受け取れる（`canReceiveGoody`）もので、悪い報酬（`bBad`。敵対的な蛮族）は除く。
- ボタンの文字は報酬の内容から作る（`TXT_KEY_CHOOSE_GOODY_*`。金額はゲーム速度の補正込みの範囲）。
- 選択肢が 1 つならそのまま受け取り、0 なら本体どおりランダム。
- 部族集落は入った時点で消える。
- 選んだ結果は `ModNetMessage`（`MOD_NET_MESSAGE_CHOOSE_GOODY`。`CvNetModNetMessage::Execute` が DLL で処理し、Python には渡さない）で全員のパソコンに送るので、マルチプレイでも同期する（`BUTTONPOPUP_PYTHON` の画面を使うが Python は呼ばない）。
- 受け取る時点でユニットが死んでいるなどで受け取れなければ、本体どおりランダム。
- AI は本体どおりランダム。
- 画面を開いたままセーブして読み込むと、報酬は失われる。
- Python の `doGoody`（`CvGameUtils`）が処理した場合は本体どおり。
- ランダムに選ぶ部分は `CvPlayer::doRandomGoody` に分けた。
- 固有ユニットの初期昇進（`UnitInfo/FreePromotions`）や志向の `FreePromotionSets` で配る。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=9`

### `PromotionInfo/bAIControl`

- ファイル: `CIV4PromotionInfos.xml`（`bChooseGoody` の次）
- 2026-12-24。北条時宗の台風のため。FFH2 の同名のタグから。コードは `CvAIControl.cpp`。
- その昇進を持つユニットは、人間のプレイヤーのものでも AI が動かす。選んで見ることはできるが、命令はできない。
  - `CvSelectionGroup::isAutomated` が真になる（人間のユニットだけ）ので、BtS の自動化した労働者と同じところ（`CvPlayerAI::AI_unitUpdate`）で動き、ターンの終了も待たせない。
  - 命令の禁止: ボタンは `CvGame::canHandleAction`、右クリックの移動などは `CvGame::selectionListGameNetMessage`。
  - ほかのユニットとグループを組めない（`CvUnit::canJoinGroup`）。グループの中で昇進を得たら、そこから抜ける。
- 動き（`CvUnitAI::AI_controlledMove`）:
  - 人間のもの: 3 ターン先、次に 10 ターン先までの、勝率 20% 以上の敵を攻撃する。いなければ見回る。
  - **嵐**: `bOnlyDefensive` のユニットで、自分のユニット・ユニットの分類・昇進を条件にした、周りにダメージを与える呪文（`iDamage` と `iRange`）を持つもの。AI のものも同じ動きをする。このターンに届く範囲で、呪文が一番多くの敵に当たる水のタイル（陸のユニットなら陸）へ動く。船は 10 点、積み荷 1 つにつき +10 点、陸のユニットは 5 点。届くところに敵がいなければ、3 ターン先までの一番近い敵へ向かう。
  - AI のもの（嵐でない）: ふつうのユニット AI のまま。
- 呪文: `CvPlayerAI::AI_doSpells` が、人間のものでもこのユニットだけは唱えさせる（`bAllowAI` の呪文。ターンの終わり、動いたあと）。
- セーブしない値で、`updatePromotionCounts` で数え直す。
- 説明文 `TXT_KEY_PROMOTION_AI_CONTROL`
- Python は `CvPromotionInfo.isAIControl()`・`CyUnit.isAIControl()`
- 嵐を呼ぶ共通関数は `summonAtEnemyFleet`（`trait-hooks.md`）。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=42`
- 検証: `PROMOTION_TEST_AI_CONTROL`・`UNIT_TEST_STORM`

### `PromotionInfo/FeatureSpreads`

- ファイル: `CIV4PromotionInfos.xml`
- ターン終了時に地形の特徴をまく。
- `<FeatureSpread>` を何個でも書ける。
- 各項目は `FeatureType`、`iSpreadChance`（タイルごとの確率 %）、`iSpreadRange`（省略時 0 = いるタイルだけ。N = 周囲 N マスの正方形）、`bNotOwnPlot`（いるタイルを除く）、`bForce`。
- ユニットのターンの処理（`CvUnit::doTurn`、回復や昇進の処理の後）で、範囲の各タイルについて、置けるなら確率で置く（`CvUnit::doFeatureSpreads`）。
- 置ける条件（`canSpreadFeatureToPlot`）: 通常は森が自然に広がるときと同じ（`canHaveFeature`。地形の特徴も施設もなく、資源があればその資源がその地形の特徴を許す）。
- `bForce` は核の死の灰と同じ（陸、通行可、都市以外、核に耐える地形の特徴は置き換えない）で、既存の地形の特徴を置き換え、施設を消す。
- ただし恒久的な施設（`bPermanent`）と名所（`iUniqueChance`）のあるタイルは飛ばす。
- 死の灰（`FEATURE_FALLOUT`）は置ける地形がないので `bForce` が必要。
- 持ち主に関係なく他国の領土にも置く。
- 乱数は置けるタイルでだけ引く。
- 説明文 `TXT_KEY_PROMOTION_FEATURE_SPREAD_PLOT` / `_AROUND` / `_AREA`、`_FORCE`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=10`

### `PromotionInfo/bHiddenNationality`

- ファイル: `CIV4PromotionInfos.xml`
- 国籍秘匿（FFH2 と同じ名前・動き）。
- BtS のユニットの `bHiddenNationality`（私掠船）の判定を、ユニット単位の `CvUnit::isHiddenNationality()`（ユニットの種類か昇進）に置き換えた。
- 国籍を隠したユニットは、他のチームには蛮族に見え（`getVisualOwner`。自国の都市の中では見える）、ツールチップに持ち主が出ない。
- 常に敵対（`isAlwaysHostile`。宣戦せずに攻撃でき、攻撃もされる。自国の都市の中では普通）、どの国の領土にも入れる（`canEnterTerritory`）、厭戦感情と戦果に数えない。
- 昇進で国籍を隠したユニットは捕獲しない（`isNoCapture`。ユニットも都市も。私掠船は本体どおり）。
- 輸送船が国籍を隠していなければ、乗っているユニットも隠れない。
- 国籍を隠したユニットと隠していないユニットは同じスタックにできない（本体は片方向だけだった）。
- 昇進の付け外しで状態が変わると、封鎖をやめ、スタックから外れる。
- 数はセーブに保存せず、読み込み時に昇進から数え直す（`m_iHiddenNationalityCount`）。
- 説明文 `TXT_KEY_PROMOTION_HIDDEN_NATIONALITY`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=11`

### `UnitInfo/BonusAffinities`（`PromotionInfo` にも同名タグ）

- ファイル: `CIV4UnitInfos.xml`、`CIV4PromotionInfos.xml`
- FFH2 と同じ名前・書式（`<BonusAffinity>` が `BonusType` + `iAffinity`）。
- 持ち主がその資源を持つ数 1 つにつき、戦闘力（基本の戦闘力）+○（マイナスも可）。
- 数は首都の交易網の中の数（`CvPlayer::getNumAvailableBonuses`。輸入も含む。首都がなければ 0）。
- ユニットの種類と持っている昇進の値の合計（`CvUnit::getBonusAffinity`。セーブせず、`setHasPromotion` で足し引きし、読み込み時に `updatePromotionCounts` で数え直す）。
- 戦闘力はそのつど計算する（`CvUnit::baseCombatStr`）ので、資源の数が変わるとすぐに変わる。
- 基本の戦闘力が 0 のユニット（労働者など）には効かず、効くユニットの戦闘力は 1 未満にならない。
- FFH2 の属性ダメージ（`DamageType`）はないので、すべて基本の戦闘力に足す。
- AI の評価は変えていない。
- 昇進は資源より先に読み込まれるので、資源の名前は `CvPromotionInfo::readPass3`（資源の読み込みの直後に呼ぶ）で番号に変える。
- 説明文はユニット・昇進の説明に `TXT_KEY_BONUS_AFFINITY`（「持っている銀 1つにつき戦闘力+1」）、ユニットのマウスオーバーに `TXT_KEY_UNIT_BONUS_AFFINITY_NOW`（「（今+3）」）。
- キャッシュの形式: `CvUnitInfo` `uiFlag=3`、`CvPromotionInfo` `uiFlag=12`。
- Python は `CvUnitInfo` / `CvPromotionInfo` の `getBonusAffinity(iBonus)`

### `PromotionInfo/PyOnCombatWin`、`PyOnCombatLoss`、`PyOnBeginTurn` など 11 個

- ファイル: `CIV4PromotionInfos.xml`
- 昇進の Python フック。2026-12-20 に 11 個に増え、ユニットの種類と共通になった。出来事の一覧・作りと、Python なしの `Actions` は `docs/tags/actions.md`。
- `PyOnCombatWin` / `PyOnCombatLoss`: その昇進を持つユニットが通常の戦闘（`CvUnit::updateCombat`。空爆・砲撃・迎撃は含まない）に勝った / 負けた（直後に消える）とき。
- 撤退はどちらでもない。
- 昇進は戦闘に持っていたもので判定する（`doCombatPromotions` の前に集めるので、戦闘で外れる昇進も呼ぶ。`CvUnit::doCombatEvents`）。
- 戦闘のフックでは `pUnit`・`pOpponent` を消したり回復させたりしない。
- `PyOnBeginTurn`: その昇進を持つユニットの毎ターン、回復の後（`CvUnit::doTurn` の最後。2026-12-20 までは `FreeXP/iPerTurn` などの前だった）。
- 使える名前は `pUnit`・`pPlayer`（持ち主）・`ePromotion`、戦闘では `pOpponent`・`bAttacker` も。
- ユニットを消すときは遅延の `pUnit.kill(True, -1)`。
- 式は `EntryPoints\CvHookInterface.py` が `eval` する（ファイルの先頭に、フックごとの呼ばれる時点・使える名前・サンプル・決まりをまとめてある）。
- 共通の関数は `CvHookUtils.py`（`gainGold`・`createUnits`・`addPromotion`・`healUnit`・`addCulture`・`isOnFeature` など。志向・呪文の Python からも使える）。
- ワールドビルダーでは呼ばない。
- キャッシュには文字列で書く。
- 説明文にはフックの効果を出さないので、`Help` に書く

### `PromotionInfo/CombatSpoils/iGoldPerStrength`

- ファイル: `CIV4PromotionInfos.xml`
- 勝つたびに、倒したユニットの種類の基本の戦闘力（`CvUnitInfo::getCombat`）の N% の金（2026-11-28。ブレヌスの戦利品）。
- 攻撃・防御のどちらで勝っても、蛮族・動物に勝っても得る。
- ゲームの速度の `iTrainPercent` をかける（標準 100、マラソン 300）。
- 勝った側の昇進の値の合計。`CombatSpoils/iGold` と合わせて 1 つのメッセージ（`TXT_KEY_MISC_GOLD_FROM_COMBAT`）。
- 説明文 `TXT_KEY_PROMOTION_COMBAT_GOLD_PER_STRENGTH`。
- Python は `CvPromotionInfo.getCombatGoldPerStrength()`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=23`

### `PromotionInfo/Movement/bRiverAttack`

- ファイル: `CIV4PromotionInfos.xml`
- `Movement/bRiverNavigation` で川の陸のタイルに入れる船が、そこにいる陸のユニットを攻撃・捕獲できる（2026-11-28。ヴァイキング）。
- `CvUnit::canMoveInto` の `DOMAIN_SEA` で、川のタイルへの攻撃を許す。捕獲は BtS と同じく、攻撃としての移動で起きる。
- 勝った船はそのタイルに移る。海から攻撃すると、BtS の上陸攻撃の不利（`AMPHIB_ATTACK_MODIFIER`）がかかる。
- セーブしない値で、`updatePromotionCounts` で数え直す。
- 説明文 `TXT_KEY_PROMOTION_RIVER_ATTACK`。
- Python は `CvPromotionInfo.isRiverAttack()`、`CyUnit.isRiverAttack()`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=23`

### `PromotionInfo/bForcedLabor`

- ファイル: `CIV4PromotionInfos.xml`
- 2026-11-28（アステカの強制労働）。
- この昇進を持つユニットが作業（施設・道・森の伐採など、すべての作業）をすると、その作業はすぐに終わる（`CvUnit::forcedLaborBuild`）。
- 同じタイルで同じ作業をしている、同じ持ち主の `bForcedLabor` のユニット（動けないものを除く）の作業量の合計から、本来かかったターン数 T を出す。
- 作業したユニットはこのターンの移動を終え、タイマーに T を入れる（BtS の移動できないタイマー。自分のターンの終わりに 1 減る）。完成が早いだけで、再び動けるのは強制労働なしと同じターン（前借り）。例: 2 ターンの小屋は 1 ターン目に完成し、2 ターン目は動けず、3 ターン目から動ける。
- スタックなら全員が同じターン数になる（均等に分ける）。ユニットのマウスオーバーに残りターンが出る。
- 隣のタイルを選んで作る作業（`BuildInfo/bFromAdjacentPlot`）にも効く（2026-12-12）。同じタイルを選んでいるユニットは、離れて立っていても作業量を合算し、同じターン数だけ動けなくなる。別のグループの完成した作業の命令は取り消す。
- 作業の費用（金）は BtS どおり。
- 兵科のない労働者には、ユニットの `FreePromotions` か、志向の `FreePromotionSets`（`FreePromotionUnitClasses`）で配る。昇進の選択の画面には出ない（兵科がないので取れない）。
- 昇進の説明に `TXT_KEY_PROMOTION_FORCED_LABOR`。
- セーブしない数（`CvUnit::m_iForcedLaborCount`。`updatePromotionCounts` で数え直す）。

### `PromotionInfo/Construction`（`BuildTypes`・`iWorkRate`）

- ファイル: `CIV4PromotionInfos.xml`
- 2026-12-10（豊臣秀吉の一夜城）。この昇進を持つユニットは、ユニットの種類の `Builds` に加えて `BuildTypes` に書いた作業（`BuildType` を何個でも）もできる。兵科のあるユニットに道路や砦を造らせるのに使う。
- 書いた作業を `ReplacedBuild`・`UnitsFromBuild` に持つ作業（固有の作業）もできる（ユニットの `Builds` と同じ扱い）。
- `iWorkRate` はユニットの作業速度に足す（労働者は 100。兵科のあるユニットは 0 なので、書かないと作業が進まない）。昇進の合計。
- 前提技術・領土・労働者速度の補正（志向・難易度）は労働者と同じ。
- `CvUnit::hasBuild`（`canBuild`・`canBuildRoute`・`canEnterImpassablePlot` が使う）・`CvUnit::workRate`。「道路を敷きながら移動」も使える（`CvSelectionGroup::canDoInterfaceMode`）。労働者の自動化のボタンは出ない。
- 昇進はアップグレードしても残るので、配った兵科でなくなったユニットも作業できる。
- AI は、労働者の役割（`UNITAI_WORKER`）にはしない（攻撃や防衛に加わらなくなるため）。軍の AI に 2 つの行動を足した。
  - `CvUnitAI::AI_soldierRoute`: どことも交戦していないとき、1 体だけの攻撃・予備の役割のユニットが、3 ターン以内で行ける自国のタイルのうち、都市か道路の隣に道路を敷く。資源の施設、ほかの施設、何もないタイルの順（2026-12-15。宣戦前の戦争の準備中も敷く。それまでは準備中も敷かず、ほとんど敷かれなかった）
  - `CvUnitAI::AI_soldierFort`: 都市を攻める部隊が敵の都市の隣にいて、`bEnemyTerritory` の施設を 2 ターン以内に造れるなら、攻める前に造る（完成まで部隊は待つ）。砲撃するユニットがいれば、砲撃と同じターンに造る（2026-12-15。それまでは、すぐには攻め落とせないときだけで、ほとんど建たなかった）
- 作業は昇進よりずっと後に読み込まれるので、`BuildTypes` は文字列のまま持ち、作業の読み込みの直後に番号に変える（`CvPromotionInfo::readConstructionBuilds`。`CvXMLLoadUtilitySet.cpp`）。
- 説明文 `TXT_KEY_PROMOTION_CONSTRUCTION_BUILDS`・`TXT_KEY_PROMOTION_CONSTRUCTION_WORK_RATE`。
- セーブしない値（`CvUnit::m_iConstructionCount`・`m_iConstructionWorkRate`。`updatePromotionCounts` で数え直す）。
- Python は `CvPromotionInfo.isConstruction()`・`getConstructionWorkRate()`・`getNumConstructionBuilds()`・`getConstructionBuild(i)`・`isConstructionBuild(iBuild)`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=30`

### `PromotionInfo/Shipwreck`（`iRange`・`iHealthPercent`・`DeadlyTerrains`）

- ファイル: `CIV4PromotionInfos.xml`
- 2026-12-13（ヴァイキングの漂着）。この昇進を持つ船が消えると、乗っているユニットは死なずに、船のタイルから `iRange` タイル以内（縦横斜めの歩数。3 なら 7×7 の範囲）の一番近いタイルへ移る（`CvUnit::shipwreckCargo`。`CvUnit::kill` が積み荷を殺す前に呼ぶ）。`iRange` が 1 以上で有効。
- 船の消え方は問わない（戦闘・航空攻撃・核・解散・資金不足の解散・イベント・押し出される先がないとき）。持ち主が滅びるとき（もう生きていない）とワールドビルダーでの削除は除く。アップグレードと譲渡では、積み荷はそれより前に新しい船に移る。
- `DeadlyTerrains`（`TerrainType` を何個でも）: 船がこの地形のタイルで消えたときは、BtS どおり全員死ぬ。書いていない地形（川や都市の陸のタイルを含む）では助かる。
- 移る先（`CvUnit::canShipwreckInto`）:
  - 陸のユニット（非戦闘ユニットも）: 陸のタイルで、ふだんの移動で入れるところ（`canMoveInto`。通行条約のない平時の相手の領土・通れない地形は不可。戦争中の相手の領土は可）。トンネルでしか通れないタイルは不可。
  - 航空機（ミサイルも）: 基地にできる自分か味方の都市・砦（ふだんの基地の移動と同じ。空きがない都市は不可）。
  - どちらも、敵の都市と、見えている敵のユニットがいるタイルには移らない。
  - 船のタイルそのもの（川の陸のタイルや都市）が一番近い。そこでは船から降りるだけ。
  - 選ぶ順: 歩数の少ないもの、同じなら戦争中の相手の領土でないもの、それでも同じならループの順（乱数は使わない）。ユニットごとに選ぶので、ふつうは全員が同じタイルに移る。
  - 移る先がなければ、そのユニットは BtS どおり死ぬ。
- 移ったユニットは、今の体力に `iHealthPercent` を掛けた体力になる（1 より下げない）。0（未指定）と 100 以上なら今のまま。そのターンは動けない（`finishMoves`。相手のターンに沈んだときは、自分のターンに普通に動ける）。
- 持ち主に「〜が沈み、乗っていたユニット N 体が漂着しました」（`TXT_KEY_MISC_SHIPWRECK_SURVIVORS`。最初に移ったユニットのタイルを示す）。
- 昇進が複数あれば、`iRange` が一番長い昇進の値をすべて使う（`CvUnit::getShipwreckPromotion`）。
- 効くかどうかは船の昇進で決まり、乗っているユニットの持ち主は見ない。志向から配るときは `FreePromotionSets` で `bFreePromotionAllUnitCombats` と `bFreePromotionNoUnitCombat` に `FreePromotionDomains` の `DOMAIN_SEA` を付ける（全部の船）。
- あわせて直した BtS の動き: 敵がタイルに入るとき（`CvUnit::setXY`）、そのタイルのユニットを順に押し出すか捕獲するが、先に船が押し出されるか沈んでタイルを離れた積み荷まで、移った先で捕獲していた。タイルにもういないユニットは飛ばす。
- 説明文 `TXT_KEY_PROMOTION_SHIPWRECK`・`TXT_KEY_PROMOTION_SHIPWRECK_DEADLY`（地形の名前を並べる）・`TXT_KEY_PROMOTION_SHIPWRECK_HEALTH`（1〜99 のとき）。
- Python は `CvPromotionInfo.getShipwreckRange()`・`getShipwreckHealthPercent()`・`getNumShipwreckDeadlyTerrains()`・`getShipwreckDeadlyTerrain(i)`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=32`

### `PromotionInfo/iAIWeight`、`ImprovementInfo/iAIWeight`、`ProjectInfo/iAIWeight`、`ReligionInfo/iAIWeight`、`CorporationInfo/iAIWeight`

- ファイル: `CIV4PromotionInfos.xml`・`CIV4ImprovementInfos.xml`・`CIV4ProjectInfo.xml`・`CIV4ReligionInfo.xml`・`CIV4CorporationInfo.xml`（どれも要素の最後）
- 2026-12-22（v3）。技術・ユニット・社会制度・建物の `iAIWeight` と同じく、AI の評価の値に足す数（負も可）。`Actions` や Python のフックで書いた効果を AI は数えないので、その分を手で補う。
- 足す先:
  - 昇進: `CvUnitAI::AI_promotionValue`（乱数 0〜14 を足す前。ふつうの昇進は 10〜50 ほど）
  - 施設: `CvCityAI::AI_bestPlotBuild`（指導者の `ImprovementWeightModifiers` を掛ける前。オートの労働者にも効く。0 の施設でも正なら作る）
    - 育つ施設（小屋→町）では、`ImprovementWeightModifiers` と同じく**最後の段階**（町）の値だけを使う。最初の段階の値を使うと、育った後に価値が消えて、AI が別の施設に作り直すため
  - プロジェクト: `CvCityAI::AI_projectValue`
  - 宗教: `CvPlayerAI::AI_religionValue`（国教を選ぶとき）
  - 企業: `CvPlayerAI::AI_corporationValue`（重役を広める先と、都市の企業の比較。資源の値を 3 倍した後に足す）
- 説明文には出さない。
- 条件付きで足す `Actions` の `iAIValue` もある（`docs/tags/actions.md`）。
- Python はどれも `getAIWeight()`。
- キャッシュの形式: `CvPromotionInfo` `uiFlag=36`、`CvImprovementInfo` `uiFlag=14`（宗教・企業・プロジェクトはキャッシュに書かないクラス）
