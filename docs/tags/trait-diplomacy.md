# 志向のタグ（外交）

AI の態度・情報の公開・接触前の諜報・属国・取引・ユニットの贈与（レンドリース）・正戦。2026-11-26 に `trait-rules.md` から分けた。決議（`VoteInfo`）のタグは `vote.md`（2026-12-25 に分けた）。

## `TraitInfo/bHumanCanBeVassal`

- ファイル: `CIV4TraitInfos.xml`
- 人間のプレイヤーでも AI のプレイヤーの属国（平和的な属国・降伏）になれる。
- BtS は人間を人間の属国にしかしない（`CvPlayer::canTradeItem` の `TRADE_VASSAL` / `TRADE_SURRENDER`。属国になる側のプレイヤーの志向を見る）。
- AI の宗主国は、AI 同士のときと同じく、属国の戦争・和平を引き受けられるときだけ受け入れる（`CvPlayerAI::AI_considerOffer` で、人間の申し出の属国の項目に `getTradeDenial` = `CvTeamAI::AI_vassalTrade` / `AI_surrenderTrade` を見る。属国の側の意思の判定は人間なので素通り。それ以外は贈り物と同じく受け入れる）。
- 属国になったあとは BtS の人間どうしの属国と同じ（宗主国の戦争に加わる、単独で宣戦・和平できない、平和的な属国は `PEACE_TREATY_LENGTH` ターン後に解消でき、降伏は `canVassalRevolt` を満たすと解消できる、宗主国は解消できない）。
- AI の側から人間に属国化・降伏を求めることはない。
- `ConditionalFreeTraits` の `bVassal` と組み合わせる。
- 説明文 `TXT_KEY_TRAIT_HUMAN_CAN_BE_VASSAL`。
- Python: `CyPlayer.isHumanCanBeVassal()`、`CvTraitInfo.isHumanCanBeVassal()`。
- 三国志の Mod（The History of Three Kingdoms）にも同様の仕組みがあったはずとユーザーから聞いたが、DLL のソースが同梱されておらず、Python・XML にも見当たらなかった

## `TraitInfo/Reveal/bWonderProduction`・`Reveal/bWarPlans`

- ファイル: `CIV4TraitInfos.xml`
- 他の文明の内情が、右下の指導者名と指導者の顔（外交画面・外交顧問）のツールチップに出る。
- どれかの志向が持っていれば有効（`CvPlayer::isRevealWonderProduction`・`isRevealWarPlans`）。パッシブの諜報任務でも、ポイントが足りる相手の分が見える（`espionage.md` の `bSeeWonderProduction`・`bSeeWarPlans`）。
- **`Reveal/bWonderProduction`**: 相手の都市のうち、生産の先頭が世界遺産の都市ごとに「建造中「遺産名」：「都市名」」（`TXT_KEY_REVEALED_WONDER_PRODUCTION`）。
- 都市がこちらの地図で未確認なら都市名は「？？？」（`TXT_KEY_REVEALED_UNKNOWN`）。
- 人間の相手にも出る。
- **`Reveal/bWarPlans`**: 相手（AI だけ）のチームが戦争計画（準備中・自分から始めた戦争・応戦のすべて。`CvTeamAI::AI_getWarPlan` が `NO_WARPLAN` 以外）を持っていれば「戦争計画「文明名」・「都市名」」（`TXT_KEY_REVEALED_WAR_PLAN`）。
- 計画が複数あれば `CvTeamAI::AI_startWarVal` が最も大きいチーム。
- ただし表示では近さの項（`AI_teamCloseness`）を飛ばす（`bIgnoreCloseness`。都市の AI のキャッシュを書き換えるため、表示から呼ぶと同期がずれうる）。
- 都市はそのチームの全都市のうち、相手のプレイヤーから見た `CvPlayerAI::AI_targetCityValue`（乱数なし）が最も大きいもの。
- 文明名はその都市の持ち主（都市がなければチームのリーダー）。
- こちらが未接触の文明は「？？？」、未確認の都市も「？？？」。
- AI の文明の行は `CvGameTextMgr::getAttitudeString` の末尾で、態度の相手が操作中のプレイヤーのときだけ足す（外交顧問の AI 同士の関係には出ない）。
- 人間の文明の行は `CvDLLWidgetData::parseContactCivHelp` で足す。
- 本体は `CvGameTextMgr::getRevealedPlansString`（文言は `getRevealedWonderText`・`getRevealedWarPlanText`）。
- **アナウンス**: 志向を持つ人間のプレイヤー（相手のチームと接触済み・別のチーム）に、先頭に文明名を付けて同じ文言で知らせる（`TXT_KEY_REVEALED_ANNOUNCE`。例「モンゴル：建造中「ピラミッド」：「？？？」」）。
- 都市が見えていれば矢印でその場所を示す。
- 世界遺産は都市のターンの終わり（`CvCity::doTurn` の生産の後、`CvCity::doRevealedWonderAnnouncement`）に、生産の先頭の世界遺産が前回の判定から変わっていたら出す（AI は生産を選び直すときに予約を空にして積み直すので、先頭が変わるたびに判定すると一瞬だけ先頭に来た遺産も拾ってしまう）。
- 前回の遺産 `CvCity::m_eRevealedWonderProduction` はセーブせず、読み込み時に今の先頭の遺産を入れる（読み込み直後には出さない）。
- 遺産から別の遺産に切り替えるたび、また切り替えて戻ったときにも出る。
- 戦争計画は、AI のチームが計画なしから新しい計画を持ったとき（`CvTeamAI::AI_setWarPlan` から `AI_announceWarPlan`。準備中・戦争・応戦のどれでも。準備中から総力戦などへの切り替えでは出さない）。
- 都市はチームのリーダーから見て選ぶ。
- 説明文 `TXT_KEY_TRAIT_REVEAL_WONDER_PRODUCTION`・`TXT_KEY_TRAIT_REVEAL_WAR_PLANS`。
- Python は `CyPlayer.isRevealWonderProduction()`・`isRevealWarPlans()`、`CvTraitInfo.isRevealWonderProduction()`・`isRevealWarPlans()`。
- AI の隠れた挙動の全体は `docs/ai-hidden-behavior.md`

## `TraitInfo/Reveal/bHiddenAttitude`

- ファイル: `CIV4TraitInfos.xml`
- AI の態度のうち、BtS の外交のツールチップに出ない補正も、ほかの補正と同じく緑（プラス）・赤（マイナス）の行で出す（`CvGameTextMgr::getAttitudeString`）。
- 操作中のプレイヤーの志向で判定するので、外交顧問での AI 同士の態度にも出る。
- どれかの志向が持っていれば有効（`CvPlayer::isRevealHiddenAttitude`）。パッシブの諜報任務でも見える（`espionage.md` の `bSeeHiddenAttitude`）。
- 項目は `CvPlayerAI::AI_getHiddenAttitude`（`HiddenAttitudeTypes`）: 指導者の性格（`iBaseAttitude`）、難易度（相手の難易度の `iAttitudeChange`）、和平への姿勢の近さ（AI 同士だけ。`4 - |PeaceWeight の差|`）、好戦性への敬意（AI 同士だけ。`iWarmongerRespect` の小さい方）、チームの人数の差、順位の差（`iWorseRankDifferenceAttitudeChange`・`iBetterRankDifferenceAttitudeChange`）、ともに下位（+1）、戦争での劣勢（`iLostWarAttitudeChange`）。
- これらは `CvPlayerAI::AI_getAttitudeVal` から値を変えずに移したもので、態度の計算もこの関数を使う（表示と計算がずれない）。
- 表示される行の合計が態度の値になる（-100〜100 に収める前）。
- テキストは `TXT_KEY_MISC_ATTITUDE_HIDDEN_*`（`CIV4GameText_TraitWorkshop.xml`）。
- 説明文 `TXT_KEY_TRAIT_REVEAL_HIDDEN_ATTITUDE`。
- Python は `CyPlayer.isRevealHiddenAttitude()`、`CvTraitInfo.isRevealHiddenAttitude()`

## `TraitInfo/bStockEspionageBeforeContact`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-10。どの文明とも接触していない間の諜報（宮殿・建物などの商業と、志向の `ExplorationRewards`）を貯めておき、最初の接触の次の `doTurn` で、出会った文明に比重で分ける。志向がなければ BtS のまま、接触前の分は失われる。
- 最初は `GlobalDefinesAlt.xml` の全文明共通のルールとして作ったが、「共通のゲームの仕様は変えない」というユーザーの指示で志向のタグにした。
- `CvPlayer::receiveEspionage`（接触していて分けたか、貯めたら true）・`divideEspionage`（BtS の `doEspionagePoints` のループ）・`doEspionagePoints`。どれかの志向が持っていれば有効（`hasTraitFlag`）。
- 「出会った」は、生きている別のチームに 1 つでも会っていること（`isHasMet`）。会ったチームがすべて滅びると、また貯める。
- 貯めた後で志向を失っても、貯めた分は次の接触で配られる。
- 諜報のスライダーは、BtS のまま接触するまで動かせない（`CvPlayer::isCommerceFlexible`）。
- 金は国庫、研究は `changeOverflowResearch` に入るので、都市や接触がなくても元から失われない（志向は要らない）。
- 人間には、分けたときに `TXT_KEY_MISC_STOCKED_ESPIONAGE`。説明文 `TXT_KEY_TRAIT_STOCK_ESPIONAGE_BEFORE_CONTACT`。
- セーブは `CvPlayer::m_iStockedEspionage`（`uiFlag` 27）。
- Python: `CvTraitInfo.isStockEspionageBeforeContact()`、貯めている量は `CyPlayer.getStockedEspionage()`。
- 使う志向の予定（civ-design）: スターリンの志向と、接触が遅いハワイの志向

## `TraitInfo/Deals`（`bBuyCities`・`iCityValueModifier`・`iGoldLimitModifier`・`iGoldValueModifier`・`bReexport`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-24。
- AI との取引の条件。
- すべて省略可。
- `bBuyCities`: 平時でも AI がこのプレイヤーに都市を売る（`CvPlayerAI::AI_cityTrade` の `DENIAL_NEVER` を飛ばす。BtS の AI は戦争を終える取引でしか都市を出さない）。
- 首都・属国・「都市の排除」のオプションの制限は `canTradeItem` のまま。
- AI は都市の値段（下記）と釣り合えば売る。
- BtS の外交画面は、平時の人間と AI の取引で都市を都市としか組み合わせられない（`CvPlayer::updateTradeList`）。
- どちらかのプレイヤーが `bBuyCities` を持つときは、都市を毎ターンでない品物（金・技術など）と同じ取引に載せられる（毎ターンの品物とは BtS どおり組み合わせられない）。
- 都市の重要さ（聖都・遺産）は値段に入らない（BtS の値段の式のまま）。
- `iCityValueModifier`: このプレイヤーが取引で受け取る都市の値段 %（`AI_cityTradeVal` の最後。値段は受け取る側が計算するので、AI はこの値段を求める。-50 で半額）。
- 戦争を終える取引で都市を要求するときにも効く。
- このプレイヤーが AI に都市を渡すときは変わらない。
- `iGoldLimitModifier`: AI がこのプレイヤーに 1 回の取引で出す金の上限 %（一括 `AI_maxGoldTrade` と毎ターン `AI_maxGoldPerTurnTrade`。指導者の `iMaxGoldTradePercent` などの後に掛ける）。
- AI の所持金・研究の蓄え・収入による上限はそのまま。
- `iGoldValueModifier`: このプレイヤーが出す金（一括・毎ターン）を AI が評価する価値 %（`AI_goldTradeValuePercent(eGiver)`。BtS は金 1 = 価値 2、財政難なら 3。50 なら AI が求める金は 2/3）。
- `AI_dealVal`・逆提案（`AI_counterPropose`）・AI からの技術の取引の提案（`AI_doDiplo`）で使う。
- `bReexport`（2026-12-24。ヴェネツィアの中継貿易）: 取引で輸入した資源を、ほかの文明に輸出できる（BtS では、自分の産んだ資源だけ）。`CvPlayer::getNumTradeableBonuses` が輸入分を引かなくなる。
  - 1 つの輸入は 1 回しか使えない。輸出すると、自国ではその資源を使えなくなる（手元に残したければ 2 つ要る）。
  - 輸入の取引が消えて足りなくなると、輸出の取引も次の確認（`CvDeal::verify`）で消える。
  - AI は、BtS どおり 2 つ以上ある資源だけを出す。輸入で 2 つになった資源も数える。
- どれも志向の合計（`bBuyCities` はどれかが持っていれば有効）。
- AI どうしの取引には効かない（そのプレイヤーが AI でも、相手の AI がこのプレイヤーと取引するときは効く）。
- Python: `CyPlayer.isBuyCities()`・`getDealCityValueModifier()`・`getDealGoldLimitModifier()`・`getDealGoldValueModifier()`・`isReexport()`。
- 説明文 `TXT_KEY_TRAIT_DEAL_BUY_CITIES`・`_CITY_VALUE_MODIFIER`・`_GOLD_LIMIT_MODIFIER`・`_GOLD_VALUE_MODIFIER`・`_REEXPORT`。
- 外交画面で AI の都市にカーソルを乗せると「値段の目安: [金]N（価値 V）」が出る（志向に関係なく、相手が AI の都市すべて。`CvDLLWidgetData::parseTradeItem`、`TXT_KEY_TRADE_CITY_PRICE`）。
- V は受け取る側の `AI_cityTradeVal`、N は V を AI がこちらの金につける価値（`AI_goldTradeValuePercent(eGiver)`）で割って切り上げた額で、`AI_considerOffer` と同じ計算。
- 平時は金 N だけで取引が成立する。
- 戦争中は戦争を終える価値が取引に加わるので目安にならない

## `TraitInfo/LendLease`（`bLendLease`・`iResearchPercent`・`iGoldPercent`・`iAttitudeChange`・`iAttitudeLimit`・`bOpenBordersOnly`・`bMilitaryOnly`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-26。
- レンドリース: 自国の都市にいるユニットを、平和な文明の首都に送ってその文明のものにする。
- すべて省略可。
- `bLendLease`: 自国の都市にいるユニットに行動ボタン「レンドリース」（`COMMAND_LEND_LEASE`。絵は「贈る」と同じ）が出る。都市の外では出ない。
- ボタンは、送れる文明が 1 つもなければ無効になる。
- ボタンを押すと送り先を選ぶポップアップが出る（`CvPlayer::launchLendLeasePopup`。BtS の「積み込む」と同じく、押しただけではネットメッセージを送らない）。
- 一覧に出る文明（`CvPlayer::canLendLeaseTo`）: 生きていて、出会っていて、戦争中でなく、首都がある。チームメイト・属国も含む。蛮族は含まない。
- 送れる文明はボタン: 指導者名（文明名）・その文明が戦争中の相手（こちらが出会っている文明）・態度（AI だけ）・研究と金の見込み。
- 一部のユニットだけ送れるときは、ボタンに「N 体中 M 体」と出る。
- 1 体も送れない文明は、本文に灰色の文字で理由と一緒に並ぶ（最初に送れなかったユニットの理由）。
- ユニットごとの条件（`CvUnit::getLendLeaseDenial`。BtS の `canGift` のうち場所によらないもの）:
  - 自国の都市にいる
  - 企業の幹部でない
  - 艦船は、相手の首都が沿岸（`MIN_WATER_SIZE_FOR_OCEAN` 以上の水域に接する）
  - 相手のユニットクラスの数の上限（チーム・プレイヤー）に達していない
  - 相手の AI が受け取る（`AI_acceptUnit`。財政難の AI は、必要な労働者・作業船・宣教師しか受け取らない）
  - `bOpenBordersOnly` のとき、相手と相互通行条約がある（下）
  - `bMilitaryOnly` のとき、軍事ユニットである（下）
- 文明を選ぶと、選択中のユニットを（移動の命令と同じく）1 つのグループにまとめてから、ModNetMessage `-20261128`（`MOD_NET_MESSAGE_LEND_LEASE`）で全マシンに送る。
- 送るのはそのグループのユニットとその積み荷のうち、条件を満たすもの（`CvPlayer::lendLease`）。
- ユニットは相手の首都に現れる。積み荷は降ろした状態で現れる。送れない積み荷は元の都市に降ろされる。
- 経験値・昇進・ダメージ・残りの移動力は引き継ぐ（BtS の `gift` と同じ `convert`）。
- UnitAI は、そのユニットの既定の UnitAI（`DefaultUnitAI`）になる（BtS の `gift` は贈った側の UnitAI を引き継ぐ）。
- Python のイベント `unitGifted` はユニットごとに出る。ユニットの `PyOnCreated` / `PyOnDeath` は呼ばれない。
- BtS の `gift` が足す「援助してくれた」の値（生産コストの 1/5）は足さない（下の `iAttitudeChange` で決める）。
- `iResearchPercent` / `iGoldPercent`: 送ったユニット（積み荷を含む）の生産コストの合計の ○% を研究・金として得る。
- 生産コストは贈る側の `getProductionNeeded`（ゲーム速度・時代などの補正込み）。送る前にまとめて計算し、合計に 1 回だけ割合を掛ける。
- 研究は研究中の技術に入る。研究中の技術がなければ繰り越し（overflow）に入る（`CvPlayer::receiveResearch`。探検の報酬と共通）。
- `iAttitudeChange`: 1 回送るごと（何体でも 1 回）に、相手の「取引」の態度（`AI_getTradeAttitude`）をちょうど ○ 上げるだけの値を `AI_changePeacetimeGrantValue` で足す（`CvPlayer::changeLendLeaseAttitude`）。
- 「取引」の態度は BtS の「(援助の値 + 貿易の値の差) / ((出会ってからのターン数 + 1) × 5)」で 0〜4。普通の取引で上がった分と上限を共有する。
- 値は減らないが割る数が毎ターン増えるので、時間で薄れる（BtS どおり）。
- BtS どおり、受け取った文明と戦争中の文明からの態度が下がることがある（`AI_getRivalTradeAttitude`）。
- `iAttitudeLimit`: `iAttitudeChange` で上げる上限。省略（0）か 5 以上なら 4（BtS の上限）。
- `bOpenBordersOnly`（2026-12-13）: 相互通行条約（`CvTeam::isOpenBorders`）を結んだ文明にだけ送れる。チームメイトと自分の属国には条約なしで送れる。自分の宗主国には条約が要る。
  - 条約のない文明もポップアップの一覧には出て、灰色の文字で理由「相互通行条約を結んでいない」と並ぶ（判定は `CvUnit::getLendLeaseDenial` の初め。ほかのユニットごとの条件より先に出る）。
- `bMilitaryOnly`（2026-12-13）: 軍事ユニットだけを送れる。軍事かどうかはユニットの `bMilitaryProduction`（軍事ユニットの生産の補正と同じ判定）。
  - 非軍事（0）: 開拓者・労働者・スパイ・幹部・宣教師・偉人など。軍事（1）: 戦闘ユニット・ミサイル・核。作業船も BtS では 1 なので送れる。
  - 戦闘力や兵科のあるなしでは分けない（核が非軍事になる、作業船・ミサイル・核が非軍事になる）。
  - 送れないユニットは、ボタンの「N 体中 M 体」に数えられ、元の都市に残る。理由は「非軍事ユニットは送れない」。
- `bOpenBordersOnly`・`bMilitaryOnly` は、どれかの志向が持っていれば効く。省略したら制限なし（v1.0 の動きのまま）。
- どれも志向の合計（`bLendLease` はどれかが持っていれば有効）。
- AI（2026-12-14。`CvPlayerAI::AI_doLendLease`、ターンの始め）: 自分のチームに戦争も戦争の準備もないとき、守備に余る軍事の陸上ユニットを、1 ターンに 1 体送る。
  - 送り先は、相互通行条約を結んでいて、戦争中で、態度が満足以上の文明（複数あれば態度の値が一番高い文明）。志向に `bOpenBordersOnly` がなくても、条約のある相手にだけ送る。
  - 守備に余るユニット: 都市ごとに、生産コストの高いほうから `AI_neededDefenders` の数を残した残り。その中で一番高いものを送る。大将軍のユニット・開拓者の護衛・数に上限のあるユニットは送らない。艦船と航空機は送らない。
- 大量に送って相手を財政難にすることは防いでいない（ユーザーの判断）。
- Python: `CyPlayer.isLendLease()`・`getLendLeaseResearchPercent()`・`getLendLeaseGoldPercent()`・`getLendLeaseAttitudeChange()`・`getLendLeaseAttitudeLimit()`・`isLendLeaseOpenBordersOnly()`・`isLendLeaseMilitaryOnly()`・`canLendLeaseTo(ePlayer)`、`CommandTypes.COMMAND_LEND_LEASE`。`CvTraitInfo` にも同じ名前の getter。
- 説明文 `TXT_KEY_TRAIT_LEND_LEASE`・`_RESEARCH_PERCENT`・`_GOLD_PERCENT`・`_ATTITUDE`・`_OPEN_BORDERS_ONLY`・`_MILITARY_ONLY`。断る理由 `TXT_KEY_LEND_LEASE_DENIAL_OPEN_BORDERS`・`_NOT_MILITARY`。

## `TraitInfo/FoundingVassal`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-23。
- 最初の都市を建てると、AI の文明がその近くでゲームに参加し、永久同盟としてチームに加わる（`bVassalState` 1 なら属国になる）。
- `<FoundingVassal>` に `CivilizationType`・`LeaderType`・`HandicapType`・`iRange`・`CivilizationTypes`・`bTechCostMember`・`bVassalState` を書く（すべて省略可。タグを書けば有効）。
- **発動**: `CvPlayer::found` の最後（`PyOnCityFounded`・`CityFoundedUnits` の後）の `doFoundingVassal`。
- 1 プレイヤーにつき 1 回だけ（`m_bFoundingVassalDone`。都市をすべて失って建て直しても発動しない。何も起きなかったときも済みになる）。
- 複数の志向が持つときは番号の小さい志向。
- 蛮族・小文明は対象外。
- 上級スタートでは、最初の都市を置いた時点で発動する（都市を売り戻しても AI は残る）。
- **プレイヤーの枠**: 一度も参加していない枠 → 滅んだプレイヤーの枠（チームも滅んでいるもの）の順（植民地の分離と同じ）。
- 空きがなければ何も起きない。
- **文明と指導者**: タグの値（組み合わせは自由）。
- すでに参加した（`isEverAlive`）プレイヤーが使っている、蛮族、`NONE`、省略のときは自動。
- **候補の文明** `CivilizationTypes`（`CivilizationType` を並べる。2026-11-28、神聖ローマの諸侯用）: `CivilizationType` が使えないか省略のとき、候補のうち使われていない文明からランダムに選ぶ（`bAIPlayable` は見ないので、選べない文明も候補にできる）。候補がすべて使われていれば自動。説明文は「A, B のどれか（ランダム）」（`TXT_KEY_TRAIT_FOUNDING_VASSAL_ONE_OF`）。Python は `CvTraitInfo.getNumFoundingVassalCivilizations()`・`getFoundingVassalCivilizations(i)`。
- 参加した AI の指導者が `TraitGain/RandomBasic` の志向を持てば、参加したときにすぐ基本志向を得る（`iTurns` 0 で「1 つだけランダムに得て入れ替えない」。神聖ローマの諸侯の指導者用）。
- 文明の自動は植民地の分離と同じ（`getSplitEmpireLeaders`: 自分以外の、未使用で AI がプレイできる文明。`DerivativeCiv` を優先し、あとは乱数）。
- 指導者の自動は、その文明の指導者 → 予約された指導者以外の全指導者、の順に未使用のものから乱数（2026-11-29 から「どの指導者でも全文明を指導できる」オプションでも文明の指導者を先に選ぶ。諸侯が自分の指導者になるように）。
- **予約された指導者**（`CvPlayer::isReservedLeader`）: `bPlayable`・`bAIPlayable` がどちらも 0 の文明にしかいない指導者（参加する文明の指導者、蛮族の指導者）。「どの指導者でも全文明を指導できる」オプションでも、ほかの文明には付かない。ゲーム開始時に exe が AI に付けたものは `CvPlayer::init` の冒頭の `replaceReservedLeader` が未使用の指導者（その文明の指導者を優先）に替え、植民地の分離（`getSplitEmpireLeaders`）でも選ばない。人間が選んだものはそのまま。
- **場所**: 最初の都市から `iRange`（省略時 5、最小 1）タイル以内で 3 タイル以上（`iRange` が 3 未満ならその値以上）離れた、同じ大陸の陸地。
- 通行可能、誰の領土でもない、ユニットがいない、部族集落がないタイル。
- その中で、新しい AI の開始位置としての価値（`AI_foundValue` の `bStartingLoc`）が最大のタイル。
- 価値がどれも 0 なら最も近いタイル。
- 候補がなければ何も起きない（プレイヤーを足す前に調べる）。
- **参加の処理**: `CvGame::addPlayer`（植民地の分離と同じ）→ 開始時の資金（`initFreeState`）→ 開始位置 → `CvTeam::addTeam`（永久同盟の合流と同じ。技術・地図・接触・戦争をチームで共有）→ ユニット。
- AI 自身の難易度は `STANDARD_HANDICAP`（貴族）。
- **ユニット**: その難易度の AI がゲーム開始時に持つ初期ユニットすべて（`CvPlayer::addStartingUnits`。上級スタートなしの `initFreeUnits` から切り出した）。
- 文明の初期ユニット × （時代の `iStartingUnitMultiplier` + `HandicapType` の `iAIStartingUnitMultiplier`）、防衛ユニット・労働者・探索ユニットを それぞれ 時代の値 + 自分の難易度の値 + `HandicapType` の `iAI〜` 体。
- 種類はチームの技術で決まる（`addFreeUnitAI`）。
- 貴族・古代なら開拓者 1 体と探索ユニット（戦士か斥候）1 体。
- 上級スタートのゲームでも、開始ポイントではなくユニットを出す。
- **AI の補正**: `HandicapType` を書くと、この AI の AI 補正（`iAITrainPercent`・`iAIGrowthPercent`・`iAIUnitCostPercent` など）は、ゲームの難易度ではなくその難易度のものになる（`CvPlayer::getAIHandicapType`）。
- `NONE` または省略ならゲームの難易度（他の AI と同じ）。
- AI 補正を読む CvPlayer・CvPlayerAI・CvUnit の 34 か所を `getAIHandicapType()` に変えた（チーム単位の `iAIDeclareWarProb` はゲームの難易度のまま）。
- 研究はチームで共有するので、研究コストには効かない。
- **チームへの影響**: 参加した AI（`CvPlayer::isFoundingVassal`）は、研究コストのメンバー数の補正（`TECH_COST_EXTRA_TEAM_MEMBER_MODIFIER`）と、チームの難易度の平均（`CvTeam::getHandicapType`。研究コストに使う）に数えない（参加した AI しか生きていなければ数える）。
- **`bTechCostMember`**（2026-12-03、神聖ローマが 1 ターン目から研究 2 倍になるため）: 1 にすると、参加した AI も研究コストのメンバー数の補正に数える（通常の永久同盟と同じ。チームの難易度の平均には今までどおり数えない）。チームの参加していないメンバーのだれかが、この値が 1 の `FoundingVassal` を持つ志向を持てば、チームの参加した AI すべてを数える。説明文の行 `TXT_KEY_TRAIT_FOUNDING_VASSAL_TECH_COST`（`%d1` は `TECH_COST_EXTRA_TEAM_MEMBER_MODIFIER`）。Python は `CvTraitInfo.isFoundingVassalTechCostMember`。
- **`bVassalState`**（2026-12-24、神聖ローマの諸侯をチームから属国に替えるため）: 1 にすると、参加した AI は自分のチームのまま、この志向を持つプレイヤーの自発的な属国になる（降伏ではない）。0（省略時）は今までどおり永久同盟。
  - 規則は BtS の植民地の独立（`CvPlayer::splitEmpire`）と同じ: `CvPlayer::setParent` で志向を持つプレイヤーを「親」にし、`CvTeam::assignVassal` で属国の取引を作る。`doFoundingOverlord` と同じ作り方。
  - **宗主国が AI のとき**: 親なので、属国の AI は国力の差・勝利の近さ・距離・「最悪の敵」では離れない（`CvTeamAI::AI_surrenderTrade` の `isParent`）。離れるのは、取引から `PEACE_TREATY_LENGTH` の 2 倍のターンが過ぎたあと、態度が指導者の `VassalRefuseAttitudeThreshold` 以下か「激怒」のとき。
  - **宗主国が人間のとき**: 態度が悪くても、自分からは離れない。`CvPlayerAI::AI_doDiplo` は人間との取引を `AI_considerOffer` で見直すが、属国の取引の価値は 0（`CvTeamAI::AI_vassalTradeVal`）なので、いつも続ける（BtS のまま。どの属国でも同じ）。離れるのは、資源の貢物の要求を断って戦争になったときなど。断ることがあるのは、態度が `VassalRefuseAttitudeThreshold` 以下で、属国が戦争中でなく、宗主国に防衛協定がないとき。
  - どちらの場合も、離れにくくするには、その指導者の `VassalRefuseAttitudeThreshold` を `ATTITUDE_FURIOUS` にする。
  - 親への態度に、指導者の `iFreedomAppreciation` が付く（BtS の「我々の独立を認めてくれた」）。宗主国がその AI のいる大陸の都市を解放する相手にもなる（`CvCity::getLiberationPlayer`）。
  - 技術・地図・視界は共有しない。参加した AI には、自分の開始時の技術（難易度・開始時代・文明。`giveStartingTechs`）を与える。AI の無料の技術は `HandicapType` の難易度のもの。
  - 研究は別々なので、`HandicapType` は研究のコスト以外の AI 補正に効く。`bTechCostMember` は意味がない（説明文にも出ない）。
  - `CvPlayer::isFoundingVassal` は false（チームに加わった AI だけの印なので）。
  - ゲームオプション「属国なし」のとき、自分のチームがだれかの属国のときは、何も起きない。
  - 説明文は `TXT_KEY_TRAIT_FOUNDING_VASSAL_STATE`、メッセージは `TXT_KEY_MISC_FOUNDING_VASSAL_JOINED_STATE`。Python は `CvTraitInfo.isFoundingVassalState`。
  - 検証: `TRAIT_TEST_VASSAL_STATE`
- そのほかはチーム戦の仕様どおり（AI の指導者の志向のうちチームで効くもの、諜報任務のコストがメンバー数倍など）。
- 参加した AI の志向に `FoundingVassal` があっても発動しない。
- ゲーム開始時の志向のフック（`PyOnGameStart`）は、参加した AI では呼ばれない。
- **メッセージ**: 「（文明）の（指導者）が（自分）と永久同盟を結び、ゲームに参加」（`TXT_KEY_MISC_FOUNDING_VASSAL_JOINED`）を、そのチームを知るプレイヤーに出し、リプレイにも残す。
- セーブは `CvPlayer` の `uiFlag=18`（`m_bFoundingVassalDone`・`m_bFoundingVassal`・`m_eAIHandicap`）。
- 説明文: `TXT_KEY_TRAIT_FOUNDING_VASSAL`（文明・指導者は `_ANY_CIV`・`_LED_BY`、難易度は `_HANDICAP`）。
- Python: `CvTraitInfo.isFoundingVassal`・`getFoundingVassalCivilization`・`getFoundingVassalLeader`・`getFoundingVassalHandicap`・`getFoundingVassalRange`、`CyPlayer.getAIHandicapType`・`isFoundingVassal`

## `TraitInfo/iDenounceAttitudeChange`（と宣戦した側の記録）

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-28。ガンディーの非難用。
- この志向を持つプレイヤーに宣戦したチームのプレイヤーへの、ほかのプレイヤー（AI）の態度が ○ 変わる（負の値で下がる）。その戦争が続く間だけ（講和で消える。記憶ではない）。
- 数えないもの: その志向を持つプレイヤーのチーム自身（BtS の「宣戦された」の記憶があるため）、宣戦したチーム自身、その志向を持つチームと出会っていないチーム。
- 複数のチームに宣戦していれば、その分を合計する（`CvPlayerAI::AI_getDenounceAttitude`。`AI_getAttitudeVal` に足す）。
- 外交の態度の内訳に「-2: 宣戦した戦争への非難」（`TXT_KEY_MISC_ATTITUDE_DENOUNCED`）を出す。
- 説明文: `TXT_KEY_TRAIT_DENOUNCE_ATTITUDE`。
- Python: `CvTraitInfo.getDenounceAttitudeChange()`、`CyPlayer.getDenounceAttitudeChange()`。
- **宣戦した側の記録**: チームごとに「今の戦争を自分が宣戦したか」を持つ（`CvTeam::m_abWarDeclaredOn`、`isWarDeclaredOn(eTeam)`。セーブに保存、`CvTeam` の `uiFlag=2`。古いセーブの戦争はどちらも宣戦していない扱い）。
  - `CvTeam::declareWar` で宣戦した側を記録（`setAtWar` の前なので、`ConditionalFreeTraits` の更新に間に合う）。講和（`setAtWar` が false）で消える。
  - 防衛協定で参戦したチームは宣戦した側にしない（そこから続けて起きる参戦も同じ）。
  - 宣戦した側の属国が付き合って宣戦した場合は、属国も宣戦した側。宣戦された側の属国・宗主国に宣戦した場合も、宣戦した側。
  - 戦争中に加わったチーム（永久同盟の合流 `addTeam`、属国になった・属国を得た `setVassal`）は、加わった先のチームの記録を写す（`CvTeam::setWarDeclaration`）。
  - ゲーム開始時からの戦争（蛮族、シナリオ）は、どちらも宣戦した側ではない。
  - `CvTeam::isAtDefensiveWar`: 自分のチームに宣戦した、蛮族・小文明以外のチームと交戦中（`ConditionalFreeTraits` の `bDefensiveWar`）。
  - Python: `CyTeam.isWarDeclaredOn(eTeam)`・`isAtDefensiveWar()`。

## `TraitInfo/FoundingOverlord`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-28（アメリカの植民地からの独立）。
- 最初の都市を建てると、AI の文明が遠くでゲームに参加し、このプレイヤーはその属国になる（取引の属国。`TRADE_VASSAL`）。
- `<FoundingOverlord>` に `CivilizationType`・`LeaderType`・`HandicapType`・`CivilizationTypes`（意味は `FoundingVassal` と同じ）と、黄金期の `iPeaceGoldenAgePercent`・`iCityGoldenAgePercent`・`iEliminateGoldenAgePercent`、別の大陸とみなす大きさ `iMinAreaPlots`（陸のタイル数。省略時 20）を書く（すべて省略可。タグを書けば有効）。
- **発動**: `CvPlayer::found` の最後、`doFoundingVassal` の次の `doFoundingOverlord`（`CvFoundingVassal.cpp`）。1 プレイヤーにつき 1 回（`m_bFoundingOverlordDone`）。複数の志向が持つときは番号の小さい志向。
- 何も起きないとき: 属国なしのオプション、すでに誰かの属国、空きの枠がない、文明か指導者が残っていない、置ける場所がない。
- **枠・文明・指導者・AI の補正**: `FoundingVassal` と同じ処理（`findJoiningPlayerSlot`・`chooseJoiningCivAndLeader`・`initJoiningPlayer` に分けて共有）。
- **技術**: ゲーム開始時と同じ無料の技術（難易度の `FreeTechs`・`AIFreeTechs`、開始時代より前の時代の技術、文明の `FreeTechs`）。プレイヤーの技術は受け継がない。
- **場所**（`findFoundingOverlordPlot`）: 陸、通行可能、誰の領土でもない、ユニットがいない、部族集落がないタイル。
  - 最初の都市と別の大陸で、陸のタイルが `iMinAreaPlots`（省略時 20）以上ある大陸に候補があれば、そちらだけにする（小島を外す）
  - その中でいちばん遠い候補の距離の半分以上離れたタイルに絞り、開始位置としての価値（`AI_foundValue` の `bStartingLoc`）が最も高いタイル
  - 2026-11-28 の確認で、最初の案（価値が最高値の半分以上のうち、いちばん遠いタイル）が北の極地の小島を選んだので、遠さより土地の良さを優先する形に変えた
- **ユニット**: `FoundingVassal` と同じく、AI の初期ユニットすべて（`addStartingUnits`）。指導者の `TraitGain/RandomBasic` もすぐ得る。
- **属国**: 接触させてから、植民地と同じ `CvTeam::assignVassal` で属国にする（属国の状態と、保存される取引）。人間でも取引の一覧に出て、`PEACE_TREATY_LENGTH` のあと解消できる（宗主国はできない）。`bHumanCanBeVassal` は要らない。
- `implementDeal` で `TRADE_VASSAL` を渡すと、BtS が内部で作る解消用の取引（`startTeamTrade`）が取引の可否の判定（人間は AI の属国になれない）で作られず、属国の状態だけが残って解消できなくなる（2026-11-28 の確認で判明）。
- **独立戦争の始まり**: どの形で属国を抜けても宗主国と戦争になる。
  - 取引を解消したら、取引が消えたあとに宗主国が宣戦する（`CvDeal::kill` の最後の `checkIndependenceWar`。`declareWar` が取引を消している間は呼ばない: `CvTeam::isCancellingWarDeals`）
  - 要求を拒否したときは BtS どおり宗主国が宣戦する
  - 属国のまま宗主国に宣戦することもできる（属国の取引を解消できる時期から。`PEACE_TREATY_LENGTH` のあと）。`CvTeam::canChangeWarPeace` の「属国は宣戦・和平を変えられない」に、`canDeclareIndependenceWar`（宗主国に対してだけ）の例外を足した。外交の会話の宣戦、領土に入るときの宣戦の確認、ほかの文明からの宣戦の依頼（`TRADE_WAR`）が使える（2026-11-28、ユーザーの要望）
  - そのほかの抜け方（宗主国がほかの国の属国になったなど）は、ターンの始めの `checkIndependenceWar` で宣戦する
  - 宗主国との戦争が始まると独立戦争になり（`CvTeam::declareWar` → `startIndependenceWar`）、始まったターンを記録する。メッセージ `TXT_KEY_MISC_INDEPENDENCE_WAR_BEGINS`
- **独立戦争の終わり**（1 回きり。`endIndependenceWar`）:
  - 講和せずに宗主国を滅ぼした（戦争中に宗主国が滅んだ。`CvPlayer::setAlive`）: `iEliminateGoldenAgePercent`（省略時 300）
  - 講和の時点で、この戦争で宗主国から奪った都市（自分のチームが建てた都市は除く）を持っている: `iCityGoldenAgePercent`（省略時 200）
  - 講和の時点で、こちらの戦果（`CvTeamAI::AI_getWarSuccess`。ユニットを倒す・都市を占領すると増え、宣戦で 0 に戻る）が宗主国より多い: `iPeaceGoldenAgePercent`（省略時 100）
  - それ以外の講和: 黄金期なし
  - 講和の判定は `CvTeam::makePeace` で戦果が 0 に戻る前に行う
  - 黄金期は通常の長さ（`getGoldenAgeLength`）の %。結果のメッセージ `TXT_KEY_MISC_INDEPENDENCE_*`
  - 独立戦争の前に宗主国が滅んだら、それで終わり（黄金期なし）
- セーブは `CvPlayer` の `uiFlag=21`（`m_bFoundingOverlordDone`・`m_eFoundingOverlord`・`m_iIndependenceState`・`m_iIndependenceWarTurn`・`m_iLastTributeDemandTurn`）。
- 説明文: `TXT_KEY_TRAIT_FOUNDING_OVERLORD`（文明は `FoundingVassal` と同じ部品）、難易度 `TXT_KEY_TRAIT_FOUNDING_VASSAL_HANDICAP`、`TXT_KEY_TRAIT_INDEPENDENCE_WAR` と 3 つの結果の行。
- Python: `CvTraitInfo.isFoundingOverlord`・`getFoundingOverlordCivilization`・`getFoundingOverlordLeader`・`getFoundingOverlordHandicap`・`getNumFoundingOverlordCivilizations`・`getFoundingOverlordCivilizations`・`getIndependence〜GoldenAgePercent`、`CyPlayer.getFoundingOverlord`・`getIndependenceState`（0 なし、1 属国、2 独立戦争、3 終わり）。
- Python から（2026-12-17。V3 の段階 B）: `CyPlayer.setIndependenceMaster(eMaster, iPeacePercent, iCityPercent, iEliminatePercent)` で、どの属国も今の宗主国を独立戦争の相手にできる（状態 1。上の仕組みがそのまま働く）。黄金期の 3 つの % はプレイヤーに保存し（v3 の保存ブロックの `CvPlayer` の 2）、-1 なら `FoundingOverlord` を持つ志向の値（`endIndependenceWar`）。`declareIndependence()` はすぐ独立戦争を宣言する（`canDeclareWar` の時期の制限を通らない）。共通関数 `setIndependenceMaster(pPlayer, ...)`（`docs/tags/trait-hooks.md`）。
- AI のアメリカは要求にいつも応じ、自分から属国を抜けない（AI の段階で判断コードが要る）。

## `TraitInfo/PersonalUnion`（`CivilizationType`・`LeaderType`・`iRange`・`iMinRange`・`bPlayBoth`・`bShareGold`・`bShareBonuses`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-24（カルロス1世＝カール5世の同君連合用）。
- 最初の都市を建てると、別の文明がその近くでゲームに参加し、同じチームになる。`bPlayBoth` 1 なら、人間はその文明の手番も自分で動かす。
- すべて省略可（ノードを書けば有効）。`iRange` は省略時 5、`iMinRange` は省略時 3。
- **発動**: `CvPlayer::found` の最後、`doFoundingOverlord` の次の `doPersonalUnion`（`CvPersonalUnion.cpp`）。1 プレイヤーにつき 1 回（`m_bPersonalUnionDone`）。複数の志向が持つときは番号の小さい志向。志向を持つ側を「主」（`isUnionHead`）、参加した側を「相手」と呼ぶ。
- 何も起きないとき: 空きの枠がない、指導者が残っていない、`iRange` 以内に置ける場所がない。
- **文明と指導者**: `FoundingVassal` と同じ `chooseJoiningCivAndLeader`。ただし `CivilizationType` の文明は、すでにゲームにいても参加する（`bAllowUsedCiv`。シャルルマーニュの神聖ローマがいても、カール5世の神聖ローマが加わる）。指導者は、ゲームにいなければ `LeaderType`。
- **場所**: `FoundingVassal` と同じ（`findFoundingVassalPlot`）。最初の都市から `iMinRange` 以上離れたタイルを選び、なければ 3 以上に緩める。
- **相手の文明の能力**: 減らさない。相手の `FoundingVassal`・`FoundingOverlord` も働く（ほかの参加した AI では働かない）。相手の `PersonalUnion` だけは働かない。
- **技術と研究**: 開始時の無料の技術を与えてから（`addStartingTechs`）、チームに加える（`CvTeam::addTeam`）。普通のチームと同じく、研究は共同で、技術のコストは +`TECH_COST_EXTRA_TEAM_MEMBER_MODIFIER`%。`FoundingVassal` のように数から外すことはしない。
- **2 つの手番**（`bPlayBoth`、`m_bUnionHuman`）: 人間のシングルプレイだけ。ホットシート・ネットワークのゲームと、AI が志向を持つときは、相手を AI が動かす。
  - 相手は DLL では人間（`CvPlayer::updateHuman`）。枠（`SlotStatus`）は AI のままなので、exe から見た人間は 1 人。難易度は人間と同じ。
  - 手番の順は、主 → 相手 → ほかの文明（`getNextTurnPlayer`、`CvGame::doTurn` の `isUnionSecondTurn`）。
  - 画面の `ActivePlayer` は、相手の手番だけ相手に替わり、ほかの文明の手番の間は主に戻る（`CvGame::updateUnionActivePlayer`）。切り替えは BtS の `CvGame::setActivePlayer(eNew, true)`（ホットシートと同じ処理。パスワードは聞かない）。
  - 手番の始めに、カメラを首都へ動かし、「～（文明）の手番」と出す。
  - 相手の手番でセーブしたゲームを読むと、`CvGame::read` は枠が人間の側（主）を選ぶので、`CvGame::update` が相手に切り替える。
  - AI からの会話は、そのとき画面にいる側にだけ開く（`canContact` の `isUnionWaiting`）。AI は自分の手番で話しかけるので、ふつうは主に来る。相手の側から AI に話しかけることはできる。主と相手は会話しない。
  - どちらかが滅ぶと、残ったほうだけで続く（`setAlive` の `endPersonalUnion`。主が滅んだら、相手の枠を人間にする）。
  - AI 観戦モードを始めると、相手は AI になる（`endUnionHuman`）。
- **接続**（`isUnionLinked`）: 主の首都と相手の首都が交易網でつながっている（`CvPlot::isConnectedTo`）。つながった・切れたときは、手番の始めにメッセージ。
- **`bShareGold`**: 国庫は 2 つのまま。つながっている間、`CvPlayer::getGold` は 2 つの合計を返す。支払いは自分の国庫が先で、足りない分を相手の国庫から出す（`setGold` の `payFromUnionGold`）。収入は自分の国庫に入る。
- **`bShareBonuses`**: つながっている間、2 つの首都の交易網の資源の数が、どちらも 2 つの合計になる。輸入と同じように首都の交易網に足す（`m_paiUnionBonus`、`CvPlot::updatePlotGroupBonus`）。2 人のそれぞれの手番の始めに数え直すので、途中で増えた・減った資源は次の手番から。資源を取引に出すと、合計から減る。
- セーブは `CvPlayer` のブロックの `uiFlag=10`。
- 説明文は `TXT_KEY_TRAIT_PERSONAL_UNION`・`_PLAY_BOTH`・`_SHARE_GOLD`・`_SHARE_BONUSES`・`_RESEARCH`、メッセージは `TXT_KEY_MISC_PERSONAL_UNION_*`。
- Python: `CvTraitInfo.isPersonalUnion()`・`getPersonalUnionCivilization()`・`getPersonalUnionLeader()`・`getPersonalUnionRange()`・`getPersonalUnionMinRange()`・`isPersonalUnionPlayBoth()`・`isPersonalUnionShareGold()`・`isPersonalUnionShareBonuses()`、`CyPlayer.getUnionPlayer()`・`isUnionHead()`・`isUnionHuman()`・`isUnionLinked()`・`getUnionBonus(eBonus)`
- AI: 2 つの文明を AI が 1 つずつ動かす（永久同盟と同じ）。
- 検証: `TRAIT_TEST_PERSONAL_UNION`

## `TraitInfo/SplitEmpire`（`bSameArea`・`bColonyArea`・`iRange`・`iMinCities`・`iMaxColonies`・`CivilizationTypes`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-25。植民地の分離（`CvPlayer::splitEmpire`）の条件を変える。コードは `CvSplitEmpire.cpp`。使う指導者（`civ-design`）: 周公旦。
- BtS の条件: 首都と別の大陸（陸のタイルが斜めも含めてつながった範囲。`CvArea`）だけを、大陸ごとに分離する。都市が 2 つ以上あり、自分の植民地の首都がまだない大陸に限る。自分がだれかの属国のとき、「属国なし」のオプション、決議 `bNoNewVassals` では、志向があっても分離できない。
- `bSameArea`: 首都以外の都市を 1 つ選んで分離できる。首都と同じ大陸でもよい。選んだ都市が新しい文明の首都になる。大陸ごとの分離も残る。
  - `iRange`（省略時 0）: 選んだ都市から N タイル以内の自分の都市も一緒に移る（`getSplitCities`）。首都と、選んだ都市までより首都までのほうが近いか同じ距離の都市は残る。海をまたいで数えるので、群島でも使える。0 なら 1 都市だけ。
  - 移るタイル（`isSplitPlot`）: 移る都市が働くタイルと、働く都市がない自分のタイル（自分の文化があるタイルも）のうち、いちばん近い自分の都市が移る都市のもの。同じ距離なら残る。
- `bColonyArea`: 自分の植民地の首都がある大陸でも分離できる。都市の「解放」（`getLiberationPlayer`）の相手は、その大陸に首都がある植民地のうち、首都がいちばん近いもの（`bSameArea` か `bColonyArea` があるとき。`CvCity::getNearestColony`）。
- `iMinCities`: 分離に必要な都市の数。省略時は、大陸ごとなら BtS の 2、選んだ都市なら 1。書けば両方に効く。
- `iMaxColonies`: 同時に持てる植民地の数。省略時と -1 は制限なし。0 なら分離できない。数えるのは、生きていて今も自分の属国の、自分から生まれた文明（`getNumColonies`。`FoundingVassal/bVassalState` の諸侯も含む）。独立した植民地は数えない。
- `CivilizationTypes`（中に `CivilizationType` を並べる）: 分離した国がなる文明（`getSplitCivLeaders`）。一覧のうち、このゲームでまだ使われていない文明と、その文明の未使用の指導者から乱数で選ぶ。全部使ったあとと、書かないときは、BtS の選び方（`getSplitEmpireLeaders`）。
  - 文明は `bPlayable`・`bAIPlayable` がどちらも 0 でもよい。その文明にしかいない指導者は、ほかの文明に付かない（上の `FoundingVassal` の「予約された指導者」。`isReservedLeader`）。
  - 滅んだ国の文明は、使われたままなので選ばない（BtS と同じ）。
  - 文明は志向のあとに読み込まれるので、`readFoundingVassalTypes` で番号に変える。
- 複数の志向: フラグはどれかが持てば有効、`iRange` は最大、`iMinCities` は最小、`iMaxColonies` はいちばん緩いもの、`CivilizationTypes` は全部の一覧。
- 分離のあとは BtS と同じ（自分の技術をすべて持つ自発的な属国、守備兵 2、プレイヤーの枠を 1 つ使う）。メッセージは `TXT_KEY_MISC_EMPIRE_SPLIT_CITY`。属国 1 つにつき自分の全都市の幸福 +1（`VASSAL_HAPPINESS`）なので、制限なしにするときは注意。
- 操作: 内政アドバイザーの分離のボタン → ポップアップに、独立させられる都市の組ごとのボタン（一緒に移る都市の名前を並べる。`addSplitCityButtons`。ボタンの値は首都になる都市の ID に `SPLIT_CITY_FLAG` を立てたもの）。同じ組になる都市が複数あるときは 1 つにまとめ、人口がいちばん多い都市（同じなら一覧で先の都市）を首都にする。大陸ごとのボタンと同じ組は出さない（2026-12-28）。2026-12-26 までは「独立させる都市を選ぶ...」で 2 つ目のポップアップを開いていたが、ゲームで開かなかった。ネットワークのメッセージは BtS の `sendEmpireSplit` のままで、大陸の ID（正）の代わりに都市の ID を負で送る（`splitEmpire(-都市の ID)`）。
- 都市アドバイザーの「植民地に解放しては」の提案は、`bSameArea` があるとき、首都と同じ大陸の都市には出さない（`CvAdvisorUtils.py`）。
- AI: 大陸ごとの分離は BtS のまま（`AI_doSplit`。植民地の維持費で赤字の大陸）。選ぶ分離は `AI_doSplitCities`。戦争中でないとき、（金 + 研究 + 生産力）- 維持費 × 3 の合計がいちばん低くマイナスの組を手放す。都市が 4 つ以上残り、組が全都市の 1/3 以下、どの都市も得てから 30 ターン以上（ゲームの速度で調整）で、聖都・世界遺産・反乱中の都市を含まないときだけ。AI は植民地が 3 つになるとやめる。
- 説明文: `TXT_KEY_TRAIT_SPLIT_*`
- Python: `CvTraitInfo.isSplitEmpire()`・`isSplitSameArea()`・`isSplitColonyArea()`・`getSplitRange()`・`getSplitMinCities()`・`getSplitMaxColonies()`・`getNumSplitCivilizations()`・`getSplitCivilization(i)`、`CyPlayer.isSplitSameArea()`・`isSplitColonyArea()`・`getSplitMaxColonies()`・`getNumColonies()`・`canSplitCity(pCity)`・`splitEmpireCity(pCity)`
- セーブに足したものはない（植民地の親 `m_eParent` は BtS のもの）。
- 検証: `TRAIT_TEST_SPLIT_EMPIRE`

## `TraitInfo/VassalLoyalty`（`bAllVassals`・`bNoIndependence`・`iAttitude`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-25。宗主国の志向。属国が自分から離れるのを抑える。コードは `CvSplitEmpire.cpp`。使う指導者（`civ-design`）: 周公旦。
- `bAllVassals`: 1 ならすべての属国（降伏・自発的・植民地）、0（省略時）なら自分から生まれた文明（植民地と `FoundingVassal/bVassalState` の諸侯。`CvTeam::isParent`）だけに効く。
- `bNoIndependence`: 属国の側から属国の取引を解消できない（`CvDeal::isUncancelableVassalDeal`。人間の属国にも効く）。降伏した属国が領土と人口で条件を満たしても同じ。AI の属国は、資源の貢物の要求を断らない（`AI_considerOffer`）。
  - 取引の画面とスコアの説明に `TXT_KEY_MISC_VASSAL_NO_INDEPENDENCE` が出る（`setVassalRevoltHelp`）。
  - それでも離れる場合: 宗主国がほかの国の属国になった、人間の属国が貢物を断って宗主国に宣戦された、宗主国がこの志向を失ったあと。
  - 独立戦争の相手（`FoundingOverlord`・`setIndependenceMaster`）には効かない。
- `iAttitude`: 属国の AI の、宗主国への態度（説明の行 `TXT_KEY_MISC_ATTITUDE_VASSAL_LOYALTY`・`_DISLOYALTY`）。`bNoIndependence` なしで書けば、離れにくくするだけになる。複数の志向では合計。
  - 人間が宗主国のとき、AI の属国は態度が悪くても自分からは離れない（上の `bVassalState`）ので、効くのは貢物を断りにくくなることだけ。AI が宗主国のときは、離れるかどうかに効く。
- AI: 受け身の効果なので、そのまま効く。
- Python: `CvTraitInfo.isVassalLoyaltyAll()`・`isVassalNoIndependence()`・`getVassalLoyaltyAttitude()`、`CyTeam.isVassalNoIndependence(eMaster)`
- 検証: `TRAIT_TEST_VASSAL_LOYALTY`

## `TraitInfo/MultipleMasters`（`iMaxMasters`・`TechType`・`iTradeCommercePercent`・`bNoUnhappiness`・`iHappiness`・`iHealth`・`iMaxBonusMasters`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-25。同時に複数の国の自発的な属国（`TRADE_VASSAL`）になれる。属国になる側の志向。コードは `CvMultipleMasters.cpp`。使う文明（`civ-design`）: 琉球。
- 人間が AI の属国になるには、`bHumanCanBeVassal` も要る。
- `iMaxMasters`: 宗主国の数の上限。-1（省略時）は制限なし。複数の志向では、いちばん緩いもの。
- `TechType`: 自分がこの技術を持てば、宗主国が封建制（`bVassalStateTrading`）を知らなくても属国になれる（`CvTeam::isVassalByOwnTech`）。省略すると BtS と同じ。属国なしのゲームオプションと、決議の法 `bNoNewVassals` には従う。
- 数の制限を外したのは取引の判定（`CvPlayer::canTradeItem`・`CvTeam::canTakeMaster`）。BtS の `CvTeam::m_abVassal` は、もとから宗主国ごとの配列なので、セーブに足したものはない。
- 降伏（`TRADE_SURRENDER`）は、どこの属国でもないときだけ。降伏した属国は、2 か国目の属国になれない。
- 戦争:
  - 宗主国どうしの戦争と、宗主国とほかの宗主国の属国の戦争には加わらない。両方の属国のままでいる（`CvTeam::isVassalNeutral`）。
  - それ以外の宗主国の戦争には、BtS と同じく加わる。ほかの宗主国は巻き込まない（`spreadWarToVassals`・`declareWarOfMaster`）。
  - 自分が宣戦されたときと、貢物を断って宗主国と戦争になったときは、（残りの）宗主国が全部参戦する。防衛協定があっても、宗主国が自分の属国に宣戦することはない。
  - 宗主国の 1 つが講和しても、ほかの宗主国が戦争中なら続ける。どの宗主国も戦っていない戦争は終わる（宗主国をやめたときも。`leaveMasterWars`）。
  - 宗主国と戦争中の国の属国にはなれない（自分もその国と戦争中なので）。
  - 自分の属国には宣戦できない（BtS）ので、宗主国が増えるほど攻められにくくなる。
- `iTradeCommercePercent`: 各宗主国の都市が、ほかのチームの都市との交易路から得る商業の合計の N% を、首都の基本の商業に足す（`CvPlayer::getMasterTradeCommerce`）。宗主国の商業は減らない。首都の商業の補正（図書館など）が掛かる。ターンの始めと、宗主国・首都・志向が変わったときに数え直す。
- `bNoUnhappiness`: 属国であることによる不満（`VASSAL_HAPPINESS`。宗主国 1 つにつき 1）をなくす。
- `iHappiness`・`iHealth`（0 以上）: 宗主国 1 つにつき、全都市の幸福と衛生。
- `iMaxBonusMasters`: 上の 3 つで数える宗主国の数の上限。-1（省略時）は制限なし。商業は、多い宗主国から数える。
- AI:
  - 持ち主の AI は、軍事力が自分以上で、最大の敵ではなく、態度が指導者の `VassalRefuseAttitudeThreshold` より良い相手なら、遠くても、すでにどこかの属国でも、属国になることを申し出る（`CvTeamAI::AI_multipleMastersTrade`・`AI_doDiplo`）。加わりたくない戦争をしている相手には申し出ない。
  - 受ける側の AI の判断は BtS と同じ（`AI_vassalTrade`）。ほかの宗主国の戦争は数えない。
- 説明文: `TXT_KEY_TRAIT_MASTERS_〜`。都市の画面の内訳は `TXT_KEY_HAPPY_MASTERS`・`TXT_KEY_MISC_GOOD_HEALTH_FROM_MASTERS`・`TXT_KEY_MISC_HELP_YIELD_TRAIT_MASTERS`
- Python: `CvTraitInfo.isMultipleMasters()`・`getMaxMasters()`・`getMastersTech()`・`getMasterTradePercent()`・`isNoMasterUnhappiness()`・`getMasterHappiness()`・`getMasterHealth()`・`getMaxBonusMasters()`、`CyTeam.isMultipleMasters()`・`getNumMasters()`・`getMaxMasters()`・`canTakeMaster(eMaster)`・`isVassalNeutral(eTeam)`、`CyPlayer.getMasterHappiness()`・`getMasterHealth()`・`getMasterTradeCommerce()`
- 検証: `TRAIT_TEST_MULTIPLE_MASTERS`

## `TraitInfo/Submission`（`bBeforeWar`・`iPowerModifier`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-25。AI の降伏の条件（`CvTeamAI::AI_surrenderTrade`）を変える。コードは `CvWarDiplomacy.cpp`。使う指導者（`civ-design`）: チンギス・ハーン。
- BtS の条件: 降伏（`TRADE_SURRENDER`）は戦争中だけで、封建制度（`bVassalStateTrading`）が要る。戦争の成果も見る。平和なときの属国化（`TRADE_VASSAL`）は、相手の態度で決まる。
- `bBeforeWar`: 平和なときも、外交の取引に「降伏」が出る（`CvPlayer::canTradeItem`・`buildTradeTable`・`updateTradeList`）。
  - 相手の態度と「最大の敵」かどうかは見ない。戦争と同じ目安で、自分の軍事力 × 1.4 が全文明の平均以下、かつ、相手の軍事力の 3 分の 2 以下なら応じる（指導者の `iVassalPowerModifier` で変わる）。
  - 陸でつながる目標でない相手（`AI_isLandTarget`）の軍事力は、BtS と同じく半分に数える。遠すぎる（`DENIAL_TOO_FAR`）、ほかの国との戦争や講和の都合、征服勝利が近い場合も、BtS と同じく断る（`AI_vassalTrade` を通る）。
  - 結果は、戦争で降伏した属国（`isCapitulated`）と同じ。独立の条件も同じ。
- `iPowerModifier`: AI が降伏するか属国になるかを決めるとき、自分（宗主国の側）の軍事力をこの % だけ高く数える。戦争中の降伏と、平和なときの `TRADE_VASSAL` にも効く。全文明の平均との比較は変わらない。複数の志向・同じチームのプレイヤーの値は合計。
- 封建制度の前から使うには、`Abilities/bVassalStateTrading` を一緒に書く。
- AI: 戦争の計画を立てた AI の相手に、宣戦の前に降伏を求める（`CvTeamAI::AI_doSubmission`。`AI_doWar` の始め）。応じれば計画をやめる。人間には求めない。
- 説明文: `TXT_KEY_TRAIT_SUBMISSION_BEFORE_WAR`・`TXT_KEY_TRAIT_SUBMISSION_POWER`
- Python: `CvTraitInfo.isSubmissionBeforeWar()`・`getSubmissionPowerModifier()`、`CyTeam.isSubmissionBeforeWar()`
- 検証: `TRAIT_TEST_SUBMISSION`

## `TraitInfo/iTributeDemandTurns`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-28（アメリカ）。
- AI の宗主国がこのプレイヤーに資源を要求するのは、N ターンに 1 回まで（ゲームの速度の `iGrowthPercent` で調整）。
- BtS の AI の宗主国は、属国が取引できて自分にない資源があれば毎ターンでも要求する（`CvPlayerAI::AI_doDiplo`）。どの宗主国にも効く。
- 最後に要求されたターンをセーブする（`m_iLastTributeDemandTurn`）。要求の内容と、拒否したときの宣戦は BtS どおり。
- 説明文 `TXT_KEY_TRAIT_TRIBUTE_DEMAND_TURNS`。
- Python: `CvTraitInfo.getTributeDemandTurns`、`CyPlayer.getTributeDemandTurns`（調整後）・`isTributeDemandWaiting`。

## `TraitInfo/iNonAggressionTurns`

- ファイル: `CIV4TraitInfos.xml`（`iTributeDemandTurns` の次）
- 2026-12-24（ビスマルク）。相互不可侵条約。外交の取引の画面に見出し「条約」と「相互不可侵条約（N ターン）」が増え、結ぶと N ターンの間、どちらの側も宣戦布告できない。
- 値はターン数（標準の速度。ゲームの速度の `iGrowthPercent` で調整）。1 人の複数の志向の値は足す。片方が志向を持てば結べ、両方が持つときは長い方（`CvPlayer::getNonAggressionTurns(ePlayer)`）。
- 技術は要らず、出会ったときから結べる（`canTradeWith` にも足したので、ほかに取引できるものがなくても取引の画面が開ける）。
- 結べないとき（`CvPlayer::canSignNonAggression`）: 戦争中、すでに条約がある、どちらかが属国、同じチーム、開戦も和平も変えられないオプション。
- 仕組み（`CvWarDiplomacy.cpp`）:
  - 新しい取引の品目 `TRADE_NON_AGGRESSION`（`TradeableItems` の末尾）。相互通行条約と同じく、両方の側に同時に置かれる（`CvDeal::isDual`）。
  - 和平条約と同じ「強制和平」（`CvTeam::setForcePeace`）を使う。`canDeclareWar` を通るものすべてに効く: AI の宣戦、参戦の依頼（`TRADE_WAR`）、イベント、十字軍、挑発（`ProvokeWar`）。
  - 防衛協定の相手が攻撃されても、攻撃した側と条約があれば参戦しない（`CvTeam::declareWar`）。
  - ほかの品目と一緒に取引しても、条約だけは別の取引（`CvDeal`）になる（`startNonAggression`）。期限が来ると和平条約と同じく自動で消え（`isPeaceDeal`・`verify`）、ほかの品目の取引は残る。
  - 期限までは、どちらからも破棄できない（`turnsToCancel`）。通商停止（`TRADE_EMBARGO`）や破門の取引の停止でも消えない。
  - 和平条約と条約が重なったときは、片方が終わっても、もう片方が終わるまで強制和平が続く（`isOtherForcedPeace`）。
  - どちらかが属国になると消える（`CvTeam::setVassal`）。BtS が `canDeclareWar` を見ずに起こす戦争（宗主国の戦争、決議の戦争など）では、戦争と一緒に消える。
- セーブ: 取引の中に残る（ターン数は `TradeData::m_iData`）。足したメンバーはない。
- AI:
  - 受けるか（`CvTeamAI::AI_nonAggressionTrade`）: 戦争を計画している相手と最大の敵は断る。激怒は断る。不満は、相手の軍事力が自分の 110% 以上なら受ける。用心は、自分の軍事力が相手の 150% を超えるなら断る。満足以上は受ける。計画があるときと、用心で断るときの返事は同じにした（返事から計画が分からないように）。
  - 取引の価値（`AI_nonAggressionTradeVal`）: 両方の都市の数の合計 × 2。両方の側で同じなので、条約だけなら見返りは要らない。「取引で得た・与えた価値」（態度の「公平な取引」）には数えない。
  - 自分から持ちかける（`CvPlayerAI::AI_doNonAggressionDiplo`。`AI_doDiplo` の防衛協定の次）: 条約を結べる相手に、1 ターンに 1/20 の確率で。どこかと戦争をしているか計画している、態度が満足以上、相手の軍事力が自分の 110% 以上のどれか。人間には BtS の「取引の提案」の画面で、間隔は防衛協定の `ContactDelay`。
- 表示: 取引の画面（見出し `TXT_KEY_TRADE_TREATIES`、マウスオーバー `TXT_KEY_TRADE_NON_AGGRESSION`）、取引の一覧、指導者名のツールチップの「あと N ターン」（`CvGameTextMgr::setNonAggressionHelp`）、両方を知るプレイヤーへのメッセージとリプレイ（`TXT_KEY_MISC_NON_AGGRESSION_SIGNED`）。
- 説明文: `TXT_KEY_TRAIT_NON_AGGRESSION_TURNS`
- Python: `CvTraitInfo.getNonAggressionTurns()`、`CyPlayer.getNonAggressionTurns(ePlayer)`、`CyTeam.getNonAggressionTurnsLeft(eTeam)`・`isNonAggressionPact(eTeam)`、`TradeableItems.TRADE_NON_AGGRESSION`
- 検証: `TRAIT_TEST_WAR_DIPLOMACY`

## `TraitInfo/ProvokeWar`（`OptionText`・`MessageText`）

- ファイル: `CIV4TraitInfos.xml`（`iNonAggressionTurns` の次）
- 2026-12-24（ビスマルクのエムス電報）。AI の指導者との会話で「話題を変えよう...」の中に選択肢が出て、選ぶとその文明がこちらに宣戦布告する。
- ノードがあれば有効（3.0 の `bProvokeWar` は不要になった。今も読み、0 なら無効）。`OptionText`: 選択肢のテキストキー（省略時 `TXT_KEY_USER_DIPLO_PROVOKE_WAR_DEFAULT`）。`MessageText`: 全員に出すメッセージのテキストキー（`%s1` がこのプレイヤー、`%s2` が相手。省略時 `TXT_KEY_MISC_PROVOKED_WAR`）。複数の志向にあるときは、キーを書いた最初の志向のものを使う。
- 使える相手（`CvPlayer::canProvokeWar`）: 出会っている別のチームの AI。相手が今こちらに宣戦布告できること（`canDeclareWar`）が条件なので、和平条約・貢ぎ物の後の和平・相互不可侵条約の間、戦争中、開戦できないオプションでは選択肢が出ない。人間、属国、蛮族、小文明は不可。自分が属国の間も使えない。
- 費用も、回数や間隔の制限もない。宣戦の計画は `WARPLAN_LIMITED`（BtS の「要求を断られて宣戦」と同じ）。
- 宣戦したのは相手なので、BtS の規則がそのまま働く: こちらの防衛協定の相手が参戦し、相手の防衛協定は消え、宣戦した側への態度の悪化（`iDenounceAttitudeChange` も）は相手に付く。相手の属国も参戦する。
- AI: 志向を持つ AI は、戦争の計画ができて兵が国境を越えるとき、自分から宣戦する代わりにこれを使う（`CvTeamAI::AI_provokeWar`。`CvSelectionGroup::groupDeclareWar` から）。計画の種類（全面戦争など）は残る。使えない相手（人間など）にはふつうに宣戦する。
- 会話: `CvDiplomacy.py`（BtS のコピーに追記）と `CIV4DiplomacyInfos.xml` の `USER_DIPLOCOMMENT_PROVOKE_WAR`・`AI_DIPLOCOMMENT_PROVOKED_WAR`（相手の台詞 3 つ）。`DIPLOEVENT_PROVOKE_WAR` で全員のマシンに伝わり、`CvPlayer::provokeWar` がもう一度条件を確かめる。
- 説明文: `TXT_KEY_TRAIT_PROVOKE_WAR`（`%s1` が選択肢の文）
- Python: `CvTraitInfo.isProvokeWar()`・`getProvokeWarOptionText()`・`getProvokeWarMessageText()`、`CyPlayer.canProvokeWar(eTarget)`・`provokeWar(eTarget)`・`getProvokeWarOptionKey()`
- 検証: `TRAIT_TEST_WAR_DIPLOMACY`

## `TraitInfo/HireWar`（`bIgnoreAttitude`・`iPriceModifier`・`iMaxCities`・`CityCondition`・`iGarrison`・`iTurns`・`bTotalWar`）

- ファイル: `CIV4TraitInfos.xml`（`ProvokeWar` の次）
- 2026-12-24（エンリコ・ダンドロの第四回十字軍）。AI に取引で宣戦布告させる BtS の仕組み（`TRADE_WAR`）を、「雇って攻めさせ、奪った都市を受け取る」契約にする。すべて省略可。
- `bIgnoreAttitude`: AI が、こちらへの態度（`iDeclareWarRefuseAttitudeThreshold`）と、相手への態度（`…ThemRefuse…`）を理由に断らない（`CvTeamAI::AI_declareWarTrade`）。戦力が足りない、すでに戦争や戦争の計画がある、相手がこちらの属国か防衛協定の相手、自分が戦争中でないのに相手が核を持つ、のときは BtS どおり断る。
- `iPriceModifier`: 宣戦布告の値段 %（`CvTeamAI::AI_declareWarTradeVal` の最後。志向の合計で、チームの指導者のもの）。-50 で半額。値段そのものは BtS の式で、相手と仲が良いほど、相手が強いほど、陸でつながっていないほど高い。
- `iMaxCities`: 雇った AI がその戦争で相手から奪った都市のうち、先に奪ったものから何都市をこのプレイヤーが受け取るか。0（既定）なら受け取らない、-1 ですべて。複数の志向にあるときは、いちばん多い志向の条件を使う。
- `CityCondition`: 受け取る都市の条件（`trait-cities.md` の `CityEffects` と同じ。当てはまらない都市は、奪った AI のもの）。奪った AI が持っている間に調べるので、`bCapital`・`bStateReligion`・`bOverseas` はその AI から見た条件になる。場所の条件（`bCoastal` など）・人口・`bFormerCapital` を使う。2026-12-27 に `bCoastalOnly` から変えた。
- `iGarrison`: 受け取った都市に付く守備のユニットの数（徴兵と同じ種類。人口は減らない）。
- `iTurns`: 契約の長さ（標準の速度のターン数。成長の % で変わる）。0（既定）なら、その戦争が終わるまで。
- `bTotalWar`: 雇った AI が全面戦争（`WARPLAN_TOTAL`）をする。0 なら BtS どおり、限定戦争か尻馬に乗った戦争。都市を奪いやすくなる代わりに、雇われた側の負担も増える。
- 契約（`CvHireWar`。`CvPlayer::startHireWar`）は、取引が成立したときに雇った側に記録する。人間を雇ったとき（マルチプレイ）は記録しない。同時にいくつでも持てる。
- 都市の引き渡し（`CvPlayer::doHireWars`）は、雇った側のターンの始め。都市が「占領で得た・前の持ち主が相手のチーム・契約のあとに得た」のどれも満たすとき、取引と同じ形で受け取る（建物は残り、反乱の期間もない）。
  - それまでに相手が取り返した都市は渡らない（契約は続く）。雇われた側の最後の 1 都市は渡らない。このプレイヤーが都市を増やせないとき（都市 1 つの挑戦など）も渡らない。
  - 相手のすべての都市が奪われて滅びたときも、先に都市を受け取ってから契約が終わる。
  - 雇われた AI は、渡すことになる都市を破壊しない（`CvPlayerAI::AI_conquerCity` の `isPromisedCity`）。人口 1 の都市が占領で消えるのは BtS どおり。
- 契約が終わるとき: 決めた数の都市を受け取った、雇った側と雇われた側が戦争になった（それ以後の都市は渡らない）、2 つの文明が講和した、どちらかが滅びた、`iTurns` が過ぎた。都市を受け取り終わる前に終わると、メッセージが出る。
- 相手の文明は、BtS どおり「戦争に引き込んだ」（`MEMORY_HIRED_WAR_ALLY`）を根に持つ。こちらは相手と戦争にならない。
- AI: 志向を持つ AI（`iMaxCities` があるもの）は、嫌いな文明（態度が用心以下）の、知っている都市を狙い、陸でつながっていて戦力も勝る AI を、金（足りなければ技術 1 つを足す）で雇う（`CvPlayerAI::AI_doHireWarDiplo`。`AI_doDiplo` から）。確率と間隔は指導者の `CONTACT_JOIN_WAR`。一度に 1 つの契約だけ。
- 画面: 取引の画面の宣戦布告の項目に「値段の目安」と、受け取る都市の説明が出る（`HireWar` を持つときだけ。`CvGameTextMgr::setHireWarTradeHelp`）。雇った相手の指導者名のマウスオーバーに、契約の内容が出る（`setHireWarHelp`）。
- コード: `CvWarDiplomacy.cpp`。セーブ: `CvPlayer` のブロックの `uiFlag=7`。
- 説明文: `TXT_KEY_TRAIT_HIRE_WAR_*`・`TXT_KEY_HIRE_WAR_*`。
- Python: `CvTraitInfo.isHireWarIgnoreAttitude()`・`getHireWarPriceModifier()`・`getHireWarMaxCities()`・`isHireWarCoastalOnly()`・`getHireWarGarrison()`・`getHireWarTurns()`・`isHireWarTotal()`、`CyPlayer.getHireWarPriceModifier()`・`getHireWarCitiesLeft(eHiredTeam, eTargetTeam)`
- 検証: `TRAIT_TEST_HIRE_WAR`

## `TraitInfo/Marriage`（`iTurns`・`AttitudeThreshold`・`iAttitudeChange`・`iMinCities`・`iMaxCities`・`bExtinction`・`iGarrison`）

- ファイル: `CIV4TraitInfos.xml`（`HireWar` の次）
- 2026-12-24（オーストリアの「汝は結婚せよ」）。Civ5 のオーストリアの、都市国家を金で併合する結婚外交を、「時間と友好で都市を継ぐ」形にした。外交の取引の画面の見出し「条約」に「婚姻（N ターン）」が増える。`iTurns` のほかはすべて省略可。
- `iTurns`: 婚姻の長さ（標準の速度のターン数。成長の % で変わる）。1 以上でこの仕組みが有効になる。
- `AttitudeThreshold`: AI がこちらとの婚姻に応じる態度（これ以上）。省略すると、激怒でなければ応じる。
- `iAttitudeChange`: 婚姻中、お互いの態度に足す値。
- `iMinCities`: 相手の都市がこの数以上のときだけ、婚姻と継承ができる（最低 2）。
- `iMaxCities`: 満期に継承する都市の数。こちらの首都に近いものから。相手の首都は渡らない。0（既定）ならなし、-1 なら首都を除くすべて。
- `bExtinction`: 断絶。婚姻中に相手の首都がほかの勢力（蛮族も）に征服されると、次のこちらのターンの始めに、相手の残りの都市をすべて継承する。相手が人間なら起きない（ゲームに負けてしまうため）。
- `iGarrison`: 継承した都市ごとに付く守備のユニットの数（徴兵と同じ種類。人口は減らない）。
- 婚姻は、志向を持つ側（継承する側）に記録する（`CvMarriage`・`CvPlayer::m_aMarriages`）。両方が志向を持てば、両方に記録され、お互いに継承する。
- 1 つの文明とは 1 回だけ。戦争や継承で終わったあとも、もう結べない（終わった記録も残す）。同時にいくつでも結べる。
- 結べないとき（`CvPlayer::canMarry`）: 戦争中、同じチーム、2 回目、相手の都市が足りない、都市 1 つの挑戦。技術は要らず、出会ったときから結べる（`canTradeWith` にも足した）。早すぎると感じたら、志向の `PrereqTech` か `ConditionalFreeTraits` で、技術のあとに持たせる。
- 終わるとき（`doMarriages`。継承する側のターンの始め）: 満期、断絶、戦争（`CvTeam::declareWar` から `endMarriages`。継承なし）、永久同盟で同じチームになった、相手が滅びた。
- 継承は取引の都市と同じ形で受け取る（建物は残り、反乱の期間はない。都市と周りの 8 タイルの相手の文化は消える）。断絶では首都を最後に受け取る（宮殿が何度も移らないように）。
- 婚姻中も宣戦布告はできる（不可侵条約とは違う）。
- AI:
  - 応じるか（`CvPlayerAI::AI_marriageTrade`）: 戦争を計画している相手、最大の敵、激怒の相手は断る。相手が継承する側なら `AttitudeThreshold` も見る。見返りの金は求めない（取引の価値は 0）。
  - 志向を持つ AI にとっての価値は、継承する見込みの都市の値段の半分（`AI_marriageTradeVal`）。人間はその分の金などを求められる。
  - 志向を持つ AI は、1 ターンに 1/10 の確率で、結べる相手に持ちかける（`AI_doMarriageDiplo`。`AI_doDiplo` から）。人間には、取引できる範囲の金（持参金）を付けて「取引の提案」の画面で。間隔は防衛協定の `ContactDelay`。
  - 志向を持つ AI は、婚姻中の相手に戦争を仕掛けない（`AI_startWarVal` が 0）。
- 画面: 取引の項目のマウスオーバーに、いま継承する見込みの都市と断絶の説明（`setMarriageCityHelp`。知らない都市の名前は出さない）。指導者名のマウスオーバーに「婚姻: あと N ターン」（`setMarriageHelp`）、態度の内訳に「我々の家は、婚姻で結ばれている」。婚姻・継承・断絶・破談は、両方を知るプレイヤーへのメッセージとリプレイ。
- 取引の品目は `TRADE_MARRIAGE`（`TRADE_NON_AGGRESSION` の次）。取引（`CvDeal`）には何も残らない。金や技術と一緒に取引できる。
- コード: `CvMarriage.cpp`。セーブ: `CvPlayer` のブロックの `uiFlag=8`。
- 説明文: `TXT_KEY_TRAIT_MARRIAGE*`・`TXT_KEY_TRADE_MARRIAGE*`・`TXT_KEY_MISC_MARRIAGE_*`・`TXT_KEY_MISC_ATTITUDE_MARRIAGE`。
- Python: `CvTraitInfo.getMarriageTurns()`・`getMarriageAttitudeThreshold()`・`getMarriageAttitudeChange()`・`getMarriageMinCities()`・`getMarriageMaxCities()`・`isMarriageExtinction()`・`getMarriageGarrison()`、`CyPlayer.canMarry(ePlayer)`・`isMarried(ePlayer)`・`getMarriageTurns(ePlayer)`、`TradeableItems.TRADE_MARRIAGE`
- 検証: `TRAIT_TEST_MARRIAGE`

## `TraitInfo/PeaceTribute`（`iTurns`・`iPayments`・`iPopulation`・`iMinWarSuccess`）

- ファイル: `CIV4TraitInfos.xml`（`Marriage` の次）
- 2026-12-24（ミノスの「迷宮と貢ぎ物」）。戦争を優勢のまま講和で終えると、相手が市民を貢ぎ物として納める。
- `iTurns`: 納める間隔（標準の速度のターン数。成長の % で変わる）。必須。
- `iPayments`: 納める回数（省略時 1）。
- `iPopulation`: 1 回に納める人口（省略時 1）。
- `iMinWarSuccess`: 戦勝点で相手をいくつ上回れば得られるか（省略時 1）。戦勝点は BtS が数えている値で、攻撃に勝つと 4、防衛に勝つと 3、ユニットの捕獲で 1、都市の占領で 10（`GlobalDefines.xml` の `WAR_SUCCESS_*`）。戦争ごとに 0 から数える。
- 判定は `CvTeam::makePeace` の、戦勝点が消える前（`startTributes`）。宣戦したのがどちらでもよい。相手のチームに複数のプレイヤーがいれば、全員が納める。相手の属国とは、属国どうしの戦勝点で別に決まる。
- 納める時（`doTributes`。受け取る側のターンの始め）: 最初は講和の次のターン。相手のいちばん人口の多い都市から人口が減り、こちらの首都に加わる。都市には人口が 1 残る。どの都市も人口 1 なら何も来ないが、1 回と数える。こちらに首都がない間は待つ。
- 終わるとき: 回数を納めきる、お互いが戦争になる（`CvTeam::declareWar` から `endTributes`）、相手が滅びる、同じチームになる。もう一度戦って優勢のまま講和すると、新しい貢ぎ物が始まる。
- 志向を失っても、決まった貢ぎ物は続く。
- 画面: 指導者名のマウスオーバーに、受け取る側なら「貢ぎ物を受け取る: あと 2 回（次は 9 ターン後）」、納める側なら「貢ぎ物を納める: 〜」（`setTributeHelp`）。志向を持つプレイヤーが戦争中の相手には「今講和すれば、貢ぎ物を得られる」か「貢ぎ物を得るには、戦勝点があと 6 必要」。始まり・納入・終わりは、両方のプレイヤーへのメッセージ。始まりはリプレイにも残る。
- AI: 志向を持つ AI も自動で受け取る。AI の講和の判断には入れていない。
- コード: `CvTribute.cpp`。セーブ: `CvPlayer` のブロックの `uiFlag=12`（`CvPlayer::m_aTributes`）。
- 説明文: `TXT_KEY_TRAIT_PEACE_TRIBUTE*`・`TXT_KEY_MISC_TRIBUTE_*`
- Python: `CvTraitInfo.getPeaceTributeTurns()`・`getPeaceTributePayments()`・`getPeaceTributePopulation()`・`getPeaceTributeMinWarSuccess()`、`CyPlayer.getTributePaymentsLeft(ePayer)`・`getTributeTurnsLeft(ePayer)`・`getTributeWarSuccessLeft(eTeam)`（0 = 足りている、-1 = 戦争中でないか志向がない）
- `iTributeDemandTurns`（AI に貢ぎ物を要求できる間隔）とは別の仕組み。
- 検証: `TRAIT_TEST_PEACE_TRIBUTE`

## `TraitInfo/JustWar`（`bDefense`・`bRecovery`・`bPunishment`・`bNoWarWeariness`・`bNoAttitudePenalty`）

- ファイル: `CIV4TraitInfos.xml`（`PeaceTribute` の次）
- 2026-12-25（グロティウスの「戦争と平和の法」）。戦争の相手ごとに「大義」があるかを判定し、大義のある戦争（正戦）に利点を与える。`b...` を書いた大義だけを数える。
- 大義:
  - `bDefense`（防衛）: 相手が自分のチームに宣戦した（宣戦した側の記録 `CvTeam::isWarDeclaredOn`）。
  - `bRecovery`（回復）: 相手が、自分のチームのプレイヤーがかつて持っていた都市を持っている。自分から渡した都市（取引・贈与・植民地の独立・婚姻）は数えない（`CvCity::isCededBy`）。スパイの買収や決議で失った都市は数える。
  - `bPunishment`（懲罰）: 相手がほかの文明に宣戦し、その戦争が続いている。数える被害者は、自分が出会っていて、自分と戦争中でなく、自分や相手の陣営でもなく、自分から始めた戦争を続けていない文明。
  - 宗主国と属国は 1 つの陣営とみなす。陣営のどれかへの大義は、陣営の全員に効く。
  - 蛮族と小文明には大義がない。
- 正戦の利点:
  - 戦闘力: 昇進の `ConditionalCombat/iJustWar`（`promotion-combat.md`）。大義 1 つごとの %。志向の無償の昇進で配る。
  - `bNoWarWeariness`: その相手との厭戦感情が不幸を生まない。厭戦感情そのものは溜まり続け、正戦でなくなると出る。
  - `bNoAttitudePenalty`: 大義のある相手への宣戦では、相手の友好国に「友好国への宣戦」の記憶が残らない。宣戦された本人の態度は BtS のまま。
- 大義の控え:
  - 続いている戦争の大義は `CvPlayer::m_aiJustWarCauses` に持ち、セーブする（`CvPlayer` のブロックの `uiFlag=13`）。
  - `CvGame::updateJustWars` が、大義を変えうる出来事（開戦・講和・永久同盟・属国・都市の持ち主の変化と破壊・志向の増減・プレイヤーのターンの始め）のたびに調べ直す。戦闘のたびには計算しない。
  - 自分から渡した都市の記録は `CvCity::m_abCededBy`（`CvCity` のブロックの `uiFlag=6`）。
  - 宣戦の前の表示と AI は、そのときの状況から計算する（`CvPlayer::calculateJustWarCauses`）。
- 表示（志向を持つプレイヤーだけに出る）:
  - 「正戦（戦闘力 +20%）: 防衛（宣戦された）、回復（ハーグを奪われている）」か「正戦ではない」の行が、宣戦の確認の窓、スコアの文明名のマウスオーバー、戦争を求める決議の投票の窓に付く。
  - 外交の会話では、こちらから宣戦する選択肢と、AI に参戦を頼まれたときに受ける選択肢の後ろに付く（`CvDiplomacy.py` の `addWarUserComment`）。
  - 戦争中に大義が変わると「〜との戦争は正戦です（戦闘力 +10%）: …」「〜との戦争は、正戦ではなくなりました」のメッセージ。宗主国と属国は 1 つにまとめる。
- AI:
  - 戦争の相手選び（`CvTeamAI::AI_justWarValue`。`AI_startWarVal` の最後）: 大義がなければ半分、あれば「1 + 大義の数」倍。
  - 参戦の値段（`AI_justWarPrice`。`AI_declareWarTradeVal`）: 大義がなければ 1.5 倍、あれば「2 ÷（2 + 大義の数）」倍。
- コード: `CvJustWar.cpp`。
- 説明文: `TXT_KEY_TRAIT_JUST_WAR*`・`TXT_KEY_JUST_WAR*`・`TXT_KEY_MISC_JUST_WAR*`・`TXT_KEY_DIPLO_JUST_WAR*`。
- Python: `CyPlayer.hasJustWarTrait()`・`getJustWarCauses(eTeam)`（今の大義の合計。1 防衛・2 回復・4 懲罰。戦争の前でもよい）・`isJustWar(eTeam)`（続いている戦争）・`getJustWarCombatPercent(eTeam)`・`getJustWarCausesText(eTeam)`、`CyCity.isCededBy(ePlayer)`、`CvTraitInfo.isJustWar()`・`isJustWarDefense()`・`isJustWarRecovery()`・`isJustWarPunishment()`・`isJustWarNoWarWeariness()`・`isJustWarNoAttitudePenalty()`
- 検証: `TRAIT_TEST_JUST_WAR`

## `TraitInfo/Liberation`（`iGreatGenerals`・`iAttitudeChange`）

- ファイル: `CIV4TraitInfos.xml`
- 征服した都市を解放したときの見返り（2026-11-30。ド・ゴールの解放者）。
- 解放は BtS の `CvCity::liberate`: 外交画面で都市を解放先の文明に渡す（取引の「解放」）か、都市を占領したときのポップアップで解放を選ぶ。
- 対象は、今の持ち主が征服で得た都市だけ（`CvCity::isAcquiredByConquest`。`acquireCity` の `bConquest` を記録する）:
  - 取引・贈与・文化による寝返りで得た都市は入らない。
  - 解放された都市は取引で渡るので、取り返して解放し直しても何も起きない（同じ都市で何度も得られない）。
  - セーブデータ（`CvCity` の `uiFlag` 8）。それより前のセーブの都市は、征服で得たものでも入らない。
- `iGreatGenerals`: 解放した側の首都に大将軍が生まれる（`CvPlayer::doLiberationTraits`）:
  - ユニットは、指導者の昇進を持つ最初のユニットの、その文明のユニット（固有の大将軍に置き換わる文明はそれ）。
  - 無償。大将軍の閾値は上がらない（`createGreatPeople` の `bIncrementExperience` なし）。首都がなければ生まれない。
- `iAttitudeChange`: 都市を受け取った文明の、解放した側への態度が 1 都市ごとにずっと ○ 上がる（減らない）:
  - 受け取った側に記録する（`CvPlayer::getLiberationAttitude`。セーブデータ、`CvPlayer` の `uiFlag` 22）。
  - `CvPlayerAI::AI_getAttitudeVal` に足す。外交の態度の説明に `TXT_KEY_MISC_ATTITUDE_LIBERATOR`（「我々の都市を解放してくれた」）。
  - BtS の「都市を解放してくれた」の記憶（`MEMORY_LIBERATED_CITIES`。少しずつ減る）はこれまでどおり別に付く。
- どちらも志向の合計。志向の説明文に `TXT_KEY_TRAIT_LIBERATION_GREAT_GENERALS`・`TXT_KEY_TRAIT_LIBERATION_ATTITUDE`。
- AI は解放をあまり行わないので、主にプレイヤー向け。
- Python は `CyPlayer.getLiberationAttitude(ePlayer)`・`CyCity.isAcquiredByConquest()`、`CvTraitInfo.getLiberationGreatGenerals()`・`getLiberationAttitudeChange()`

## `TraitInfo/Excommunication`（`AttitudeThreshold`）

- ファイル: `CIV4TraitInfos.xml`
- 破門の条件（2026-12-06。インノケンティウス 3 世。破門の決議は次の段階）。値は `ATTITUDE_FURIOUS`〜`ATTITUDE_FRIENDLY`。書かなければ破門できない。
- 志向を持つプレイヤーの、相手への態度（`CvPlayer::getExcommunicationJudgeAttitude`）がこの値以下なら、その相手を破門の対象にできる（`CvPlayer::canExcommunicate`）。
  - ほかの条件: 相手が生きている別のチームの文明（蛮族・小文明でない）、出会っている、双方に国教があって同じ。
  - 態度: AI はふだんの態度（`CvPlayerAI::AI_getAttitude`）。人間は記憶の部分だけ（`AI_getMemoryAttitude` の合計。値は人間の指導者の `MemoryAttitudePercents`、自然減も同じ）なので、どの文明にも用心から始まり、相手のしたことだけで動く。
- 志向を持つ人間が AI から貢ぎ物・援助（地図・技術・資源）・改宗・社会制度・参戦・通商停止を要求されると、受け入れても断っても、その AI に `MEMORY_MADE_DEMAND`（「図々しい要求をした」）を 1 記憶する（`CvPlayer::handleDiploEvent`。BtS は AI 側にしか記録しない）。宣戦・都市の破壊・聖都の破壊・核攻撃・スパイの発覚（国籍が判明したとき）・交易の停止・決議の投票などの記憶は、BtS が人間にも記録している。下がる量は人間の指導者の `MemoryAttitudePercents`。AI どうしは要求をしないので、AI が志向を持つ場合は宣戦・スパイ・投票などの記憶と、ほかの態度の部品だけで決まる。
- 志向が複数あれば、いちばん甘い値（`std::max`）。志向の説明文に `TXT_KEY_TRAIT_EXCOMMUNICATION`（態度の名前）・`TXT_KEY_TRAIT_EXCOMMUNICATION_DEMAND`。
- 外交の態度の説明（スコアボードなど）で、見ている側が志向を持つとき、相手への自分の態度を `TXT_KEY_MISC_EXCOMMUNICATION_ATTITUDE` で出す。破門の対象なら赤で `TXT_KEY_MISC_EXCOMMUNICATION_TARGET`、態度は条件を満たすが国教が違うなら `TXT_KEY_MISC_EXCOMMUNICATION_OTHER_RELIGION`。
- Python は `CyPlayer.getExcommunicationAttitude()`・`canExcommunicate(eTarget)`・`getExcommunicationJudgeAttitude(eTarget)`、`CvTraitInfo.getExcommunicationAttitude()`

## `TraitInfo/VoteSources`（`AlwaysSecretaryGeneral`・`ExtraVotes`・`IntervalPercents`）

- ファイル: `CIV4TraitInfos.xml`
- 決議の機関（`DIPLOVOTE_POPE`・`DIPLOVOTE_UN`）ごとの効果（2026-12-06。インノケンティウス 3 世）。
- `AlwaysSecretaryGeneral`（`DiploVoteType` の一覧）: その機関が活動していて、志向を持つプレイヤーが正式加盟国なら、そのチームが常に事務総長（`CvGame::getAlwaysSecretaryGeneral`・`getSecretaryGeneral`）。そのあいだ事務総長の選挙は行わない（`CvGame::doVoteSelection`）。国教を変えるなどで正式加盟国でなくなれば、BtS どおりに戻る。
- `ExtraVotes`（`ExtraVote` に `DiploVoteType`・`iPercent`）: その機関の決議で、票があるとき（加盟国）、全プレイヤーの元の票（`CvPlayer::getBaseVotes`）の合計の ○% を追加の票として持つ（`CvPlayer::getVotes`）。勝利の決議（`bVictory`。宗教勝利・外交勝利）には効かない。人口の少ない 1 都市の文明でも効くように、自分の票ではなく全体の票に対する %。
- `IntervalPercents`（`IntervalPercent` に `DiploVoteType`・`iPercent`）: 志向を持つプレイヤーのチームが事務総長のとき、その機関の決議の間隔に ○%（−50 で半分。`CvGame::doVoteSelection` でタイマーを設定するとき）。
- どれも志向の合計（`AlwaysSecretaryGeneral` はどれかが持てば有効）。志向の説明文に `TXT_KEY_TRAIT_ALWAYS_SECRETARY_GENERAL`・`TXT_KEY_TRAIT_VOTE_SOURCE_EXTRA_VOTES`・`TXT_KEY_TRAIT_VOTE_SOURCE_INTERVAL`。
- AI の事務総長は、破門の選択肢があれば必ずそれを選ぶ（`CvTeamAI::AI_chooseElection`。選択肢が複数なら無作為）。
- Python は `CyPlayer.isAlwaysSecretaryGeneral(eVoteSource)`・`getVoteSourceExtraVotesPercent(eVoteSource)`・`getVoteSourceIntervalPercent(eVoteSource)`、`CvTraitInfo` の同名の関数
