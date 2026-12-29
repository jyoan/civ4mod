# 決議のタグ（`VoteInfo`）

バチカン宮殿・国連・国際会議の決議。2026-12-25 に `trait-diplomacy.md` から分けた。志向の `Excommunication`・`VoteSources` は `trait-diplomacy.md`。

## `VoteInfo/Excommunication`（`iAnarchyTurns`・`iUnhappiness`・`iAttitudeChange`・`iDecayTurns`・`bStopTrading`）

- ファイル: `CIV4VoteInfo.xml`（BtS からコピー。この Mod で足した決議 `VOTE_EXCOMMUNICATE`「加盟国を破門する」、使徒宮殿）
- 破門の決議（2026-12-06）。ノードがあれば破門の決議になる（`CvVoteInfo::isExcommunicate`）。
- 選択肢: 事務総長（使徒宮殿は教皇）のチームのプレイヤーが破門できる（`CvPlayer::canExcommunicate`。志向の `Excommunication`）正式加盟国ごとに 1 つ（`CvGame::addVoteSelection`・`isValidVoteSelection`・`getExcommunicationJudge`）。テキストは `TXT_KEY_POPUP_ELECTION_EXCOMMUNICATE`。
- 可決（`CvPlayer::excommunicate`）:
  - `iAnarchyTurns`: 無政府期間のターン数（ゲーム速度の `iAnarchyPercent` を掛けて切り上げ。2 なら迅速 2・通常 2・エピック 3・マラソン 4）。
  - `iUnhappiness`: 決議の宗教（`getVoteSourceReligion`）がある都市の不満（`CvCity::getExcommunicationUnhappiness`、都市の不満の説明に `TXT_KEY_ANGER_EXCOMMUNICATION`）。
  - `iAttitudeChange`: その宗教を国教にしている別のチームのプレイヤーの態度（負の値。`CvPlayer::getExcommunicatedAttitude`、態度の説明に `TXT_KEY_MISC_ATTITUDE_EXCOMMUNICATED`）。
  - `iDecayTurns`: ○ ターンごと（ゲーム速度の `iAnarchyPercent` を掛ける）に不満と態度が 1 ずつ 0 に戻る。0 なら戻らない。両方 0 になると破門は終わる（`CvPlayer::doExcommunicationDecay`）。破門が終わる方法はこれだけ。破門の間は、都市の不満の説明と態度の説明に残りのターン数が出る（`CvPlayer::getExcommunicationTurnsLeft`、`TXT_KEY_ANGER_EXCOMMUNICATION_TURNS`・`TXT_KEY_MISC_ATTITUDE_EXCOMMUNICATED_TURNS`。戻らないときは出さない）。
  - `bStopTrading`: 投票できる加盟国とその国のあいだの取引（相互通行条約・資源・資金など）をすべて破棄する。`bForceNoTrade` の `stopTradingWithTeam` と違い、結んでから `PEACE_TREATY_LENGTH` ターンたっていない取引も破棄する。和平の取引と、属国が破棄できない取引は残す。破門の間（2026-12-13）は、両者のあいだで新しい取引も結べない。戦争中の和平交渉は結べる（和平と一緒に渡す資金・都市なども）。人間も AI も同じ（`CvPlayer::canTradeItem` → `isExcommunicationTradeBanned`）。すでにある和平・属国の取引は残る（`CvDeal::verify` は `canTradeItem` を使わない）。
  - 票（2026-12-13）: 破門の間、その決議の機関（使徒宮殿）の決議で票が 0 になる（`CvPlayer::getVotes`。事務総長の選挙も）。加盟国からは外れない。別の機関（国連）の票は変わらない（`CvPlayer::isExcommunicated(eVoteSource)`）。
  - 事務総長のチームで志向を持つプレイヤーは、その国の「図々しい要求をした」（`MEMORY_MADE_DEMAND`）を忘れる。
  - 破門の間は再び破門の対象にならない（`CvPlayer::canExcommunicate`。2026-12-13 までは再び破門されると不満と態度を足していた）。セーブデータ（`CvPlayer` の `uiFlag` 24。可決した決議と機関は 29。28 以下のセーブで破門中の国は、取引の禁止と票の 0 がない）。
- 否決: 何もしない。
- 拒否（defy）できない（`CvPlayer::canDefyResolution`）。
- AI の投票（`CvPlayerAI::AI_diploVote`）: 対象は必ず反対（事務総長と友好的でも）。ほかは破門できるか、対象への態度が用心以下なら賛成。AI の事務総長は、自分のチームが賛成する破門の選択肢を優先して選ぶ（`VoteSources` の項）。
- `VOTE_EXCOMMUNICATE` の値: 無政府 2・不満 3・態度 −4・10 ターンごとに戻る・交易停止。`iMinVoters` 3（正式加盟国が 3 未満では出ない）。
- Python は `CyPlayer.getExcommunicationReligion()`・`getExcommunicationUnhappiness()`・`getExcommunicatedAttitude(eFromPlayer)`・`isExcommunicated(eVoteSource)`・`isExcommunicationTradeBanned(ePlayer)`・`getExcommunicationTurnsLeft()`（`CvVoteInfo` のタグは Python に出していない）。投票なしで破門する `excommunicate(eVote, eVoteSource)` と、破門を解く `liftExcommunication()`（2026-12-17）は `docs/tags/trait-hooks.md` の「Python から仕組みを動かす関数」。

## `VoteInfo/Crusade`（`bNoStateReligion`・`iTurns`・`bNoPeace`・`PromotionType`・`iAttitudeChange`・`AttitudeThreshold`・`iDefyMemoryCount`・`bSecretaryGeneralNoWar`・`iCooldownTurns`・`CrusaderTraits`・`TargetTraits`・`bEndOnConversion`）

- ファイル: `CIV4VoteInfo.xml`（この Mod で足した決議「十字軍を呼びかける」、使徒宮殿。master の `VOTE_TEST_CRUSADE` は検証用で、配布物には入らない。インノケンティウス 3 世の決議は civ-design の `VOTE_CRUSADE`）
- 十字軍の決議（2026-12-06。インノケンティウス 3 世）。ノードがあれば十字軍の決議になる（`CvVoteInfo::isCrusade`）。BtS の宣戦の決議（`bForceWar`）と違い、戦争中でない異教徒にも出せる。
- 選択肢: 異教徒ごとに 1 つ（`CvGame::addVoteSelection`・`isValidVoteSelection`）。異教徒は、正式加盟国でない、属国でない、国教が決議の宗教以外（国教なしは `bNoStateReligion` のときだけ）、その国への十字軍がまだない、別のチームの正式加盟国が出会っていて戦争中か宣戦できる文明。宗教のない決議の機関（国連）では出ない。テキストは `TXT_KEY_POPUP_ELECTION_CRUSADE`。
- 可決（`CvPlayer::startCrusade`）: 背かなかった投票できる加盟国が宣戦する（和平条約の期間中など、宣戦できない国は加わらない）。その国と戦争中の国が十字軍の参加国（`CvPlayer::isCrusader`）。
  - `iTurns`: 十字軍のターン数（ゲーム速度の `iAnarchyPercent` を掛ける）。0 なら宣戦だけで、下の効果はない。期間が終わるか異教徒が滅ぶと、参加国と異教徒に `TXT_KEY_MISC_CRUSADE_OVER`（`CvPlayer::doCrusade`・`endCrusade`。毎ターン `CvGame::doDiploVote` から）。戦争そのものは続く。
  - `bNoPeace`: 期間中、参加国と異教徒は和平できない（`CvTeam::canChangeWarPeace`。外交の画面も開けない: `CvPlayer::canContact`）。
  - `PromotionType`: 期間中、参加国のユニット（`UnitCombat` があるもの）が持つ。期間中に作ったユニットも（`CvUnit::init` → `CvPlayer::applyCrusadePromotions`）。期間が終わるか、異教徒と戦争中でなくなった参加国からは外す（同じ昇進を与える別の十字軍に参加していれば残す）。
  - `iAttitudeChange`: 期間中、参加国の異教徒への態度（`CvPlayer::getCrusadeAttitude`、態度の説明に `TXT_KEY_MISC_ATTITUDE_CRUSADE`）。
  - `CrusaderTraits`（2026-12-17。V3 の段階 B）: 期間中、参加国が持つ志向の一覧（`CvPlayer::changeFreeTraitCount`。数えるので、同じ志向を社会制度などでも持っていれば、十字軍が終わっても残る）。期間が終わるか、異教徒と戦争中でなくなった参加国からは外す（`changeCrusadeTraits`）。志向の `PyOnGained`・`PyOnLost` が、参加と離脱・終了のフックになる。志向は決議より先に読み込まれるので、`readPass3` は要らない。
  - `TargetTraits`（同）: 期間中、異教徒が持つ志向の一覧。
  - `bEndOnConversion`（同）: 異教徒が十字軍の宗教を国教にしたら、期間の途中でも終わる（`CvPlayer::doCrusade` → `endCrusade`。参加国の離脱を処理した後）。十字軍の宗教は異教徒の側の `CvPlayer::getCrusadeReligion`（決議では使徒宮殿の宗教、Python では引数）。宗教のない十字軍は終わらない。
  - セーブデータ（`CvPlayer` の `uiFlag` 25。異教徒の側に決議・残りターン・参加国を持つ。十字軍の宗教は v3 の保存ブロック（`CvSaveBlocks.cpp`）の `CvPlayer` の 2）。志向は `m_paiFreeTraitCount` として保存される。
- 背く（defy）: 異教徒と戦争中でない加盟国は背ける（`CvPlayer::canDefyResolution`。教皇のチームと異教徒は背けない）。BtS の決議と違い、背いても十字軍は可決のまま進み、背いた国だけが加わらない（`CvGame::doVoteResults`）。BtS どおり都市に不満が付くが、正式加盟国からは外れない（破門の対象になれるように。`CvPlayer::setDefiedResolution`）。
  - `bSecretaryGeneralNoWar`: 事務総長のチームは宣戦しない（可決のときすでに異教徒と戦争中なら参加国になる）。選択肢の条件の「出会っていて戦争中か宣戦できる正式加盟国」にも事務総長のチームを数えない（`CvGame::isValidVoteSelection`）。
  - `iCooldownTurns`: 十字軍が終わってから、同じ文明への十字軍を選択肢に出さないターン数（ゲーム速度の `iAnarchyPercent` を掛ける。異教徒の側に持つ `CvPlayer::getCrusadeCooldown`、セーブは `CvPlayer` の `uiFlag` 26。`CvPlayer::endCrusade` で設定、`doCrusade` で減らす）。戦争が続いていても、すぐに次の十字軍を重ねないため。
  - `iDefyMemoryCount`: ほかの投票できる加盟国（人間も）が、背いた国を「戦争への協力を拒否した」（`MEMORY_DENIED_JOIN_WAR`）としてこの回数覚える。BtS の指導者はこの記憶 1 回で態度 −1（「図々しい要求をした」と同じ）なので、2 なら恐喝 2 回分。人間の教皇の破門の判定（`CvPlayer::getExcommunicationJudgeAttitude`）にも入る。
- AI の投票（`CvPlayerAI::AI_diploVote`）: 異教徒は反対。異教徒と未接触なら棄権（宣戦できないので）。異教徒と戦争中なら賛成。決議の宗教を国教にしていて、異教徒への態度が `AttitudeThreshold`（省略時は用心）以下なら賛成。異教徒への態度が満足以上で、戦争中でなく、教皇と友好的でない AI は背く。AI の教皇は、破門の次に十字軍を優先して選ぶ（`CvTeamAI::AI_chooseElection`）。
- `VOTE_TEST_CRUSADE` の値（検証用）: 国教なしも異教徒・20 ターン・和平不可・`PROMOTION_TEST_CRUSADE`・態度 −2・閾値 用心・背いた記憶 2・事務総長は宣戦しない・終了後 5 ターンは出ない。`iPopulationThreshold` 62、`iMinVoters` 3。`PrereqOrTraits` は `TRAIT_TEST_EXCOMMUNICATION`（BtS の使徒宮殿に十字軍を足さない）。2026-12-10 までは `VOTE_CRUSADE` という名前で、配布物では検証用の志向だけが外れて前提が空になり、どの使徒宮殿でも十字軍を提案できた。
- `VOTE_TEST_HOLY_WAR` の値（検証用、2026-12-17）: Python から始める十字軍と破門の確認用。`DiploVotes` が空なので、どの機関も提案しない。10 ターン・和平不可・`PROMOTION_TEST_CRUSADE`・終了後 3 ターン・参加国に `TRAIT_TEST_HOLY_WAR_CRUSADER`・異教徒に `TRAIT_TEST_HOLY_WAR_TARGET`・改宗で終わる。`Excommunication` も持つ（不満 1・態度 −1。無政府期間・戻り・取引の停止なし）。
- Python は `CyPlayer.getCrusadeVote()`・`getCrusadeTurns()`・`getCrusadeCooldown()`・`getCrusadeReligion()`・`isCrusader(ePlayer)`・`getCrusadeAttitude(eFromPlayer)`（異教徒の側で呼ぶ）
- 投票なしで始める（2026-12-17。V3 の段階 B）: `CyPlayer.startCrusade(eVote, eLeader, eVoteSource, eReligion, bAtWar, bDeclareWar, iTurns, bCheckCooldown, szMessageKey)`、共通関数 `startCrusade(pTarget, 'VOTE_X', ...)`（`docs/tags/trait-hooks.md` の「Python から仕組みを動かす関数」）。決議の可決（`CvPlayer::startCrusade(kData)`）も、同じ `CvPlayer::beginCrusade` に候補の一覧を渡す。

## `VoteInfo/PrereqOrTraits`

- ファイル: `CIV4VoteInfo.xml`
- 事務総長のチームのプレイヤーがどれかの志向を持つときだけ、その決議を選べる（`CvGame::isVoteTraitValid`。`addVoteSelection`）。空なら制限なし。`VOTE_EXCOMMUNICATE` には書いていない（志向の `Excommunication` がなければ選択肢が出ない）。

## `VoteInfo/Law`（`iRepealThreshold`・`GameOptions`・`bFreeSeas`・`bNoNewWars`・`bNoNewVassals`・`bNoSpyMissions`・`bNoHiddenNationality`）と `VoteInfo/Help`

- ファイル: `CIV4VoteInfo.xml`（`Crusade` の次。`Help` は `Description` の次）
- 2026-12-25（グロティウスの平和宮）。可決すると、廃止されるまですべての文明に効き続ける決議（法）。`Law` のノードがあれば法になる。中のタグはすべて省略できる。
- 法は、議長を含むすべての文明に効く。拒否はできない（`CvPlayer::canDefyResolution`）。
- 議長（その機関の事務総長）は、まだない法を定めるか、今ある法を廃止するかを 1 つ選ぶ（`CvGame::setLawSelection`。「法を定める: 海洋の自由」「法を廃止する: 海洋の自由」）。
- 必要な票: 定めるときは `iPopulationThreshold`、廃止するときは `iRepealThreshold`（%。省略すると 51）。
- `GameOptions`（`GameOptionType` の一覧）: 法のあいだ、そのゲームオプションが有効になる（`CvGame::isOption`）。
  - もとから有効なオプションと、ゲームの設定と矛盾するオプション（`CvLaws.cpp` の `isLawOptionValid`）は変わらない。ほかの効果もなければ、その法は選択肢に出ない。
- `bFreeSeas`: どの文明の船も、相互通行条約なしで他国の領海に入れる。他国の港には入れないまま。
- `bNoNewWars`: ほかの文明に宣戦できない（蛮族とは戦える）。今の戦争は続く。AI は準備中の戦争をやめ、戦争を求める決議と、植民地の独立戦争も起きない。
- `bNoNewVassals`: 新しく属国になることも、植民地を独立させることもできない。今の属国はそのまま。
- `bNoSpyMissions`: スパイは任務を行えない。偉大なスパイの潜入と、諜報ポイントで見える情報は変わらない。AI はスパイを作らなくなる。
- `bNoHiddenNationality`: 国籍を隠せない。私掠船のような `bHiddenNationality` のユニットと、昇進の `bHiddenNationality` を持つユニットの国籍が分かり、戦争中の相手しか攻撃できない。その昇進を付ける呪文も使えない。
- BtS の決議のタグのうち、`bFreeTrade`（相互通行条約なしの交易路）・`iTradeRoutes`・`bNoNukes`・`ForceCivics` も法と一緒に書ける。廃止すると効果が消える。
- `Help`: 自動の説明の後に付ける補足のテキストキー（省略可。法でない決議では使わない）。
- 効力を失うとき: その機関の建物が世界に 1 つもなくなると、法はすべて失効する（`CvGame::checkLaws`。1 ターンに 1 回調べる）。
- セーブするものはない。法が有効かどうかは BtS の決議の結果（`CvGame::isVotePassed`）から分かり、効果の控えは `CvGame::updateLaws` が作り直す。
- AI:
  - 投票（`CvPlayerAI::AI_lawVote`）: 議長に友好的なら賛成（BtS と同じ）。そうでなければ自分の利害 `AI_lawValue`（軍事力・技術・文化・諜報の順位、海沿いの都市、戦争の計画、指導者の性格）で決め、どちらでもなければ棄権する。
  - 提案（`CvTeamAI::AI_lawProposalValue`）: 自分の利害の大きいものを、通りそうなものから選ぶ。人間の票は半分だけ賛成とみなす。
- 表示: 議長の選択の窓に、法ごとの効果（`setLawSelectionHelp`）。9 つで 2 ページ分になるので、ボタンの下に置く（2026-12-29）。投票の窓にも効果が出る。建物の説明に「持ち主が議長になり、法を提案できる: …」。勝利の画面（決議の欄）に、有効な法の一覧。禁止された行動には、どの法が禁じているかが出る（`setLawReason`）。ペディアの用語に `CONCEPT_LAWS`（国際法）。
- 機関 `DIPLOVOTE_CONGRESS`（国際会議。`CIV4VoteSourceInfos.xml`。10 ターンごと）: 事務総長を選ぶ決議がないので、建物の持ち主がそのまま議長になる（BtS のコードのまま）。建物は `civ-design` の平和宮。`master` の配布物にはこの機関の建物がないので、法は使われない。
- `master` の 9 つの法（`VOTE_LAW_*`。どれも `iMinVoters` 2、`iPopulationThreshold` 51、`iRepealThreshold` 51。不戦条約だけ定めるのに 75）:
  - `FREE_SEAS`（海洋の自由）: `bFreeSeas` と `bFreeTrade`
  - `NO_RAZING`（都市を焼くな）: `GAMEOPTION_NO_CITY_RAZING`
  - `NO_TECH_BROKERING`（発明の保護）: `GAMEOPTION_NO_TECH_BROKERING`。法の前に得た技術は取引できる
  - `NO_CITY_FLIPPING`（領土の保全）: `GAMEOPTION_NO_CITY_FLIPPING`
  - `NO_NEW_WARS`（不戦条約）: `bNoNewWars`
  - `PERMANENT_ALLIANCES`（集団安全保障）: `GAMEOPTION_PERMANENT_ALLIANCES`
  - `NO_NEW_VASSALS`（属国の禁止）: `bNoNewVassals`
  - `NO_SPY_MISSIONS`（諜報の禁止）: `bNoSpyMissions`
  - `NO_HIDDEN_NATIONALITY`（国籍秘匿の禁止）: `bNoHiddenNationality`
- BtS の誤りの修正: AI の事務総長は、もう可決された決議かどうかを、選択肢の並びの番号で調べていた（`CvTeamAI::AI_chooseElection`。正しくは決議の番号）。
- コード: `CvLaws.cpp`。説明文: `TXT_KEY_LAW_*`・`TXT_KEY_VOTE_LAW_*`・`TXT_KEY_POPUP_ELECTION_LAW`・`TXT_KEY_POPUP_ELECTION_REPEAL_LAW`。
- Python: `CyGame.isLaw(eVote)`・`getLawHelp(eVote)`・`isFreeSeas()`・`isNoNewWars()`・`isNoNewVassals()`・`isNoSpyMissions()`・`isNoHiddenNationality()`・`isVoteSourceInGame(eVoteSource)`・`isBuildingInGame(eBuilding)`。有効かどうかは `CyGame.isVotePassed(eVote)`。`CvVoteInfo` の関数はない（`CyInfoInterface3.cpp` がコンパイラの上限のため）
- 検証: `TRAIT_TEST_CONGRESS`
