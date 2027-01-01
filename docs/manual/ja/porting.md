# この Mod の C++ をほかの Mod に組み込む

この章は、Trait Workshop を自分の CvGameCoreDLL に組み込みたい、ほかの DLL Mod の作者向けです。ほかの章は XML のタグと Python のフックを説明しています。この章はソースコードについて、Mod が足したもの、BtS のファイルで変えたもの、手で合わせる必要があるものを説明します。

必要なのは、この Mod のソース（GitHub の Mod のリポジトリ jyoan/Trait_Workshop の `CvGameCoreDLL` フォルダ）、自分の Mod のソース、BtS の SDK と同じコンパイラ（Visual C++ Toolkit 2003、MSVC 7.1）です。コードはこのコンパイラ向けの C++03 です。

## ソースの土台

ソースは、BtS 3.19 の SDK に **Unofficial 3.19 Patch 1.6**（jdog5000）を入れ、その上に Trait Workshop の変更を加えたものです。

- Unofficial Patch の変更は、`UNOFFICIAL_PATCH` で始まり `UNOFFICIAL_PATCH ... END` で終わるコメントの囲みの中にあります。
- Trait Workshop の変更には、「Trait Workshop」という語を含むコメントが付いています（例: `// added by Trait Workshop`、`(changed by Trait Workshop)`）。
- 自分の Mod にすでに Unofficial Patch が入っているなら、組み込むときに `UNOFFICIAL_PATCH` の囲みは飛ばしてください。入っていないなら残してください。Trait Workshop のコードの一部は、その上に書かれています。
- 変えた行のすべてにコメントがあるわけではありません。ファイルの変更をすべて見るには、BtS の SDK と Unofficial Patch の同じファイルと比べてください。

## Mod のファイル

Mod のコードの大部分は、Mod 自身のファイルにあります。自分のソースのフォルダにコピーし、すべての `.cpp` をビルドに加えてください（この Mod は nmake の `Makefile` を使い、オブジェクトの一覧 `OBJS` に並べています）。どの `.cpp` も、BtS のファイルと同じく最初に `CvGameCoreDLL.h` を読み込みます。

| ファイル | 内容 |
|---|---|
| `CvTraitInfo.cpp`、`CvPlayerTraits.cpp`、`CvGameTextMgrTrait.cpp` | 志向: 志向の Info クラス（`CIV4TraitInfos.xml` のタグ）、志向のためのプレイヤーの関数（ゲーム中に得る・失う志向、志向のタグの合計とフラグ、フック）、志向の説明文。 |
| `CvActions.h`、`CvActions.cpp` | `Actions`: XML に書く出来事・条件・効果と、その検査と説明文。 |
| `CvInfoEvents.h`、`CvInfoEvents.cpp` | 建造物・技術・社会制度・宗教・企業・プロジェクト・施設の出来事（建物が完成した、都市を手に入れた、技術を得た、社会制度を採用した、宗教が広まった、施設を作った・略奪したなど）: `Actions` と Python のフック。BtS の関数からは `CvCity::doBuildingEvent`・`CvPlayer::doTechEvent` などを 1 行で呼びます。 |
| `CvUnitEvents.h`、`CvUnitEvents.cpp` | ユニットの出来事（生まれた、動いた、戦闘に勝ったなど）: ユニットの種類と昇進の `Actions` と Python のフック。BtS の関数からは `CvUnit::doUnitEvent` などを 1 行で呼びます。 |
| `CvSpellInfo.cpp`、`CvSpells.cpp` | 呪文（FFH2 の仕組み）: Info クラスと呪文の働き。`spell.md` を参照。 |
| `CvAIControl.cpp`、`CvAqueduct.cpp`、`CvBarbarianAllies.cpp`、`CvBorderFollow.cpp`、`CvBuyCity.cpp`、`CvCityRelocate.cpp`、`CvCivicSlots.cpp`、`CvCommander.cpp`、`CvConquestKnowledge.cpp`、`CvCultureVictory.cpp`、`CvExcommunication.cpp`、`CvFacing.cpp`、`CvFoodSharing.cpp`、`CvFoundingVassal.cpp`、`CvGreatPeople.cpp`、`CvJustWar.cpp`、`CvLabyrinth.cpp`、`CvLaws.cpp`、`CvLeaderChange.cpp`、`CvLendLease.cpp`、`CvLiberation.cpp`、`CvMapWrap.cpp`、`CvMarriage.cpp`、`CvMultipleMasters.cpp`、`CvOccupation.cpp`、`CvOutposts.cpp`、`CvPersonalUnion.cpp`、`CvPresences.cpp`、`CvProductionTransfer.cpp`、`CvRegions.cpp`、`CvReligionSpread.cpp`、`CvRevealedPlans.cpp`、`CvRivers.cpp`、`CvRuleChanges.cpp`、`CvSeaCities.cpp`、`CvSeaStart.cpp`、`CvSiege.cpp`、`CvSmuggling.cpp`、`CvSplitEmpire.cpp`、`CvTimeZones.cpp`、`CvTradeRoutes.cpp`、`CvTraitBonuses.cpp`、`CvTribute.cpp`、`CvTunnels.cpp`、`CvWarDiplomacy.cpp`、`CvWonderReplica.cpp` | 仕組みごとに 1 ファイル（AI が動かすユニットと嵐、長い水道橋、蛮族との同盟、移動する都市、1 つの制度分野に複数の社会制度、破門と十字軍、最初の都市で生まれる属国と宗主国、偉人、迷宮と国境の壁、指導者の交代、ユニットの貸与、つながる地図の端、地域、相手の計画の公開、川を掘る、外洋の都市、海からの開始、資源を密輸する諜報任務、国の分割と離れない属国、志向の資源、トンネル、不可侵条約・開戦の挑発・雇った戦争・開戦前の降伏、世界遺産の複製、敵の土地の占領、都市の包囲、征服した都市の技術と研究、文明ごとの定数の変更（`RuleChanges`）、婚姻、同君連合、都市のある時間帯の数、食料の分配、貢ぎ物、都市の買収、ユニットの正面と背後、正戦、法、地形の特徴や道に沿って伸びる国境、指揮官、文化勝利の条件、都市の解放、複数の宗主国、都市圏の外の前哨地、宗教の自然な伝播、交易路と中継交易、昇進を持つユニットの都市での駐在）。各ファイルの先頭のコメントに、中身と、それを動かす関数が書いてあります。 |
| `CvCityTags.cpp`、`CvCityAITags.cpp`、`CvGameTags.cpp`、`CvGameTextMgrTags.cpp`、`CvInfoTags.cpp`、`CvPlayerTags.cpp`、`CvPlayerAITags.cpp`、`CvPlotTags.cpp`、`CvTeamTags.cpp`、`CvUnitTags.cpp`、`CvUnitAITags.cpp` | Mod が BtS のクラスに足したそのほかの関数。クラスごとに 1 ファイル（タグの getter、効果、説明文、AI の評価値）。 |
| `CvStartBias.h`、`CvStartBias.cpp` | 文明と志向の開始位置の偏り。`CvPlayer::findStartingPlot` が使います。 |
| `CvInterfaceTags.cpp` | 画面の部分: ウィジェットのクリックとヘルプ（`CvDLLWidgetData`）、ポップアップ（`CvDLLButtonPopup`）、コンピューターの間のメッセージ（`CvNetModNetMessage`）、作業のタイル選び（`CvGame`）。 |
| `CvInfosReadUtils.h`、`CvGameTextMgrUtils.h` | 複数のファイルで共有する補助関数: XML とキャッシュからタグの一覧を読む関数、説明文の部品。 |
| `CvSpeed.cpp` | AI のターンの短縮。FastBtS(Mikado_ex) の改善を取り込んだもの（[misc.md](misc.md) の「AI のターンの短縮」）。`pathValidFrom`（`CvGameCoreUtils.cpp`）は、`pathValid` のうち出発するタイルだけで決まる部分です。進む先のタイルに関する条件は `pathValid` に足してください。 |
| `CvInfoBlocks.cpp` | Info のクラスの Mod のタグ: 初期値、デストラクタで解放する配列、XML とキャッシュからの読み込み（下の「Info」を参照）。 |
| `CvSaveBlocks.cpp` | ゲームのクラスにある Mod のデータ: その初期化と、セーブの中のブロック（下の「ゲームのクラスのメンバー」と「セーブ」を参照）。 |
| `CvSaveLegacy.cpp` | 3.0 より前の Trait Workshop のセーブの読み込み。**組み込みません**（「セーブ」を参照）。 |
| `CyTraitWorkshop.cpp` | Mod が `CyPlayer`・`CyCity`・`CyUnit`・`CyPlot`・`CyMap`・`CyTeam`・`CyGame`・`CyGameTextMgr` に足した関数の本体。 |
| `CyCityInterface2.cpp`、`CyPlayerInterface3.cpp`、`CyInfoInterface4.cpp` | `CyCity`・`CyPlayer`・Info クラスの追加の Python 関数（下の「Python」を参照）。 |

これらのファイルの関数は、BtS のクラス（`CvPlayer`、`CvCity`、`CvUnit` など）のメンバーです。宣言とクラスの新しいメンバーは BtS のヘッダーにあるので、これらのファイルはヘッダーの変更と合わせて初めて動きます。

確かめてあるのは、Mod 全体を組み込む方法です。仕組みを 1 つ外すには、そのファイル、BtS のファイルの中のその呼び出し、そのタグを取り除いてください。足りないものはコンパイラとリンカーが教えてくれます。

## BtS のファイルの変更

この Mod は BtS のファイルを 75 個変えています。3.0 からは、BtS のファイルにはほかに置けないものだけを残しています。

- **ヘッダー:** 新しいメンバーと新しい関数の宣言。多くはクラスの末尾か、関係するメンバーの隣にまとめてあります。
- **コンストラクタ、`reset()`、デストラクタ:** 新しいメンバーとその配列の初期化。ほとんどのクラスでは呼び出しの 1 行です（「ゲームのクラスのメンバー」と「Info」を参照）。
- **呼び出し:** BtS のコードが Mod のコードを呼ぶ箇所（都市の建設、ターンの開始、戦闘、タイルの産出など）。
- **BtS の関数の中の行:** BtS の関数に足した条件や項。多くは AI（`CvPlayerAI.cpp`、`CvCityAI.cpp`、`CvUnitAI.cpp`）と説明文（`CvGameTextMgr.cpp`）にあります。これは手で合わせてください。
- **セーブ:** `read` と `write` の末尾の呼び出し 1 行（「セーブ」を参照）。
- **引数が増えた BtS の関数。** 増えた引数にはすべて既定値があるので、自分の Mod の呼び出しはそのままコンパイルできます: `CvCity::hurryCost`、`getHurryCost`、`getHurryCostModifier`（`eHurry`）、`CvCity::getRevoltTestProbability`（`eCulturalOwner`）、`CvPlayer::getEspionageSpending`（`iTotalPoints`）、`CvPlayer::canForceCivics`、`canForceReligion`（`bAnyCivic`、`bAnyReligion`）、`CvPlayerAI::AI_goldPerTurnTradeVal`、`AI_goldTradeValuePercent`（`eGiver`）、`CvPlayerAI::AI_espionageVal`（`bIgnoreCost`）、`CvPlot::canHaveFeature`（`bAsRiver`）、`CvSelectionGroup::groupBuild`（`iPlotIndex`）、`CvTeamAI::AI_startWarVal`（`bIgnoreCloseness`）、`CvUnit::build`（`pPlot`）。

3 行を超える処理の多くは、Mod のファイルの関数にして、BtS の関数からは 1 行で呼びます。どの呼び出しにも「Trait Workshop」のコメントが付いています。まとまった処理を呼ぶものは次のとおりです。

| BtS の関数 | 呼び出す Mod の関数 |
|---|---|
| `CvPlayer::acquireCity` | `getPassedOnCityValues`、`setPassedOnCityValues`、`takeConquestCulture`、`doCityAcquiredTraits` |
| `CvPlayer::doTurn` | `doTurnTraitWorkshop` |
| `CvPlayer::doTurnUnits` | `doDelayedSpells` |
| `CvPlayer::found` | `doCityFoundedTraits` |
| `CvPlayer::foundReligion` | `doReligionFoundedTraits` |
| `CvPlayer::setAlive` | `doEliminationTraits` |
| `CvPlayer::setCurrentEra` | `doEraChangedTraits` |
| `CvPlayer::changeAnarchyTurns` | `doAnarchyGoldenAge` |
| `CvPlayer::verifyCivics` | `adoptReplacingCivic`、`moveCivicToFirstSlot`、`verifyOtherCivicSlots` |
| `CvPlayer::canRevolution` | `canAdoptCivicEntries`、`hasNoForcedCivics` |
| `CvPlayer::canCreate` | `hasProjectPrereqs` |
| `CvPlayer::getProductionNeeded` | `getGrownUnitCost` |
| `CvPlayer::calculateUnitCost` | `addFreeSummonedUnits` |
| `CvPlayer::handleDiploEvent` | `rememberDemand` |
| `CvTeam::declareWar` | `startWarTraits` |
| `CvTeam::makePeace` | `endWarTraits` |
| `CvTeam::setAtWar` | `updateWarTraits` |
| `CvTeam::setVassal` | `updateVassalTraits`、`doVassalHooks` |
| `CvTeam::makeHasMet` | `doFirstContactHooks` |
| `CvTeam::setHasTech` | `doTechAcquiredEvents` |
| `CvTeam::getResearchCost` | `getTechCostMembers`、`getTraitTechCost` |
| `CvGame::setInitialItems` | `startTraits` |
| `CvGame::isValidVoteSelection` | `isValidReligiousVote` |
| `CvGame::addVoteSelection` | `addReligiousVoteOptions` |
| `CvGame::doVoteSelection` | `applyVoteIntervalPercent` |
| `CvCity::doTurn` | `doTurnTraitWorkshop` |
| `CvCity::processBonus` | `processBonusTraitWorkshop` |
| `CvCity::processBuilding` | `updateBuildingEffects` |
| `CvCity::goodHealth` | `getTraitWorkshopGoodHealth` |
| `CvCity::badHealth` | `getTraitBadHealth` |
| `CvCity::popOrder` | `applyHurryExperience`、`doBuildingBuiltTraits` |
| `CvPlot::movementCost` | `getExtraMoveCost` |
| `CvPlot::setImprovementType` | `doImprovementChanged` |
| `CvPlot::setRevealed` | `doExplored` |
| `CvPlot::doFeature` | `doFeatureConversion` |
| `CvUnit::move` | `doMoveEffects` |
| `CvUnit::pillage` | `doPillagePromotions`、`doPillageEvents` |
| `CvUnit::baseMoves` | `getTraitMoves` |
| `CvUnit::maxCombatStr` | `getAttackedCombatModifier` |
| `CvUnit::getExtraCombatPercent` | `getConditionalCombatPercent` |
| `CvUnit::setHasPromotion` | `processPromotionTraitWorkshop` |

変更がいちばん大きいのは、`CvInfos.h`（Info のタグのメンバーと getter）、`CvGameTextMgr.cpp`、`CvPlayer.cpp`、`CvCity.cpp`、`CvPlayerAI.cpp`、`CvUnit.cpp` です。

exe が使うクラスには、仮想関数を足しておらず、仮想関数の順序も変えていません。足したのはメンバーと仮想でない関数だけなので、DLL は BtS の exe でそのまま動きます。

## 自分のコードに影響する変更

### 都市圏の半径

都市ごとに半径があり（`CvCity::getPlotRadius`）、既定の 2 から `CITY_PLOTS_MAX_RADIUS`（4）までです。定数 `NUM_CITY_PLOTS`、`CITY_PLOTS_RADIUS`、`CITY_PLOTS_DIAMETER` は、すべての使い方を見直すために**消してあります**。自分の Mod のコードがこれらを使っていると、直すまでコンパイルできません。

- 都市のタイルのループは `pCity->getNumCityPlots()`（または `CvGameCoreUtils.h` の `calculateNumCityPlots(iRadius)`）まで回します。
- 都市のタイルの配列は `NUM_MAX_CITY_PLOTS` 個（57）です。
- 都市のタイルの番号は輪ごとに並びます（0、1〜8、9〜20、21〜36、37〜56）。最初の 21 個（`NUM_DEFAULT_CITY_PLOTS`）は BtS と同じです。
- そのゲームの XML で許される最大の半径は `GC.getMaxCityPlotRadius()` です。

### 列挙型

この Mod は `CvEnums.h` のいくつかの列挙型の末尾に値を足し、`CyEnumsInterface.cpp` で Python に公開しています。その一部は、XML ファイルや Python の一覧と合っている必要があります。

| 列挙型 | 足した値 | 合わせるもの |
|---|---|---|
| `GameOptionTypes` | `GAMEOPTION_MULTIPLE_PRODUCTION`、`GAMEOPTION_ALWAYS_WAR_AI`、`GAMEOPTION_NO_CIV_TRAITS`、`GAMEOPTION_NO_LEADER_TRAITS` | `CIV4GameOptionInfos.xml` の順序 |
| `CommandTypes` | `COMMAND_CAST`、`COMMAND_LEND_LEASE`、`COMMAND_TURN` | `CIV4CommandInfos.xml` の順序 |
| `TradeableItems` | `TRADE_NON_AGGRESSION`、`TRADE_MARRIAGE` | |
| `DiploEventTypes` | `DIPLOEVENT_PROVOKE_WAR` | |
| `CivilopediaPageTypes` | `CIVILOPEDIA_PAGE_TRAIT`、`CIVILOPEDIA_PAGE_SPELL` | `CvPediaMain.py` のページの一覧 |
| `WidgetTypes` | `WIDGET_PEDIA_JUMP_TO_TRAIT`、`WIDGET_PEDIA_JUMP_TO_SPELL` | |
| `FeatTypes` | `FEAT_GLOBAL_SPELL` | |
| `ActionSubTypes` | `ACTIONSUBTYPE_SPELL` | |
| `GlobeLayerTypes` | `GLOBE_LAYER_REGION` | |

新しい列挙型: `SpellTypes`、`JustWarTypes`、`FacingSideTypes`、`ExplorePlotTypes`、`ImprovementLimitTypes`、`GlobeLayerRegionOptionTypes`、志向のフック・能力・社会制度のルールの一覧（`TRAIT_PYHOOK_LIST`、`TRAIT_ABILITY_LIST`、`TRAIT_CIVIC_RULE_LIST`）。

自分の Mod も同じ列挙型に値を足しているなら、両方を 1 つの順序に並べ、XML と Python をそれに合わせてください。ゲームオプションの数は `CvInitCore` が、偉業の数は `CvPlayer` がセーブに書きます。この数が変わると、変わる前のセーブは読めなくなります。この Mod の `CvInitCore::read` のように、`read` の関数で古い数を扱えば読めます。

## ゲームのクラスのメンバー

Mod のメンバーを持つゲームのクラスは、コンストラクタ、デストラクタ、`reset()`、`uninit()` に BtS の文をそのまま残しています。これらの関数は `CvSaveBlocks.cpp` の関数を 1 つずつ呼びます。その関数が、Mod のメンバーに値を入れ、配列を作り、解放します。

| クラス | コンストラクタ | デストラクタ | `reset()` | `uninit()` |
|---|---|---|---|---|
| `CvPlayer`、`CvCity` | `reset` の呼び出しの前に `constructTraitWorkshop();` | 最後に `destructTraitWorkshop();` | BtS の配列（`if (!bConstructorCall)` のブロック）の後に `resetTraitWorkshop(bConstructorCall);` | 最初に `uninitTraitWorkshop();` |
| `CvUnit` | | | `m_pUnitInfo` と `m_iBaseCombat` の後に `resetTraitWorkshop();`（ユニットの種類を使います） | |
| `CvPlot` | | | `resetTraitWorkshop();` | |
| `CvMap` | | | 地図の端のつながり（`m_bWrapX`、`m_bWrapY`）が決まった後に `resetTraitWorkshop();` | |

自分の Mod の関数にも同じ呼び出しを足してください。`CvMap::reset` は、端のつながりを決める `else` の側の最後（地図スクリプトの後）で `applyTraitMapWrap();`（`CvMapWrap.cpp`）も呼びます。新しい地図のときに、プレイヤーが最初から持つ志向に合わせて地図の端をつなぐか切ります。`CvGame::update` は `getTurnSlice() == 0` のときに `addNoWrapMessages` を呼び、`CvCity::calculateDistanceMaintenanceTimes100` は `plotDistance` の代わりに `CvMap::getUnitsPlotDistance` を使います。

`CvMap` の `isWrapX`・`isWrapY`・`isWrap`・`plot`・`pointToPlot` は、ゲーム本体（exe）の画面のためのものになりました。志向の `MapWrap/bOwnerWrapX`・`bOwnerWrapY` があると、見ているプレイヤーによって答えが変わります。DLL のコードでは `isWrapXINLINE`・`isWrapYINLINE`・`plotINLINE` を使ってください。そうしないと、マルチプレイの同期が外れます。

BtS の関数に残っている行もいくつかあります。`CvTeam`（`m_abWarDeclaredOn`、`m_abFormerMaster`、`m_iCircumnavigatedOrder`）、`CvGame::reset`（`m_bObserveMode`、`m_bObserveContinuous`）、`CvPlayer::reset` の `m_paeCivics` の長さ（`getNumCivicEntries()`。1 つの制度分野に複数の社会制度）、`CvCity::reset` と `CvCityAI::AI_reset` の都市圏のタイルの配列の長さ（`NUM_MAX_CITY_PLOTS`。「都市圏の半径」を参照）です。

## セーブ

保存される各クラス（`CvPlayer`、`CvCity`、`CvCityAI`、`CvUnit`、`CvPlot`、`CvTeam`、`CvGame`、`CvMap`）は、BtS のデータを BtS とまったく同じ形で書きます。そのあとに、Mod のデータを 1 つのブロックとして、ブロック自身の版番号を付けて書きます（`CvSaveBlocks.cpp`）。各ブロックは版番号で始まります。Mod の後の版はブロックの末尾にデータを足してそのブロックの番号を上げるので、クラスの番号は変わりません。

自分の Mod では次のようにします。

1. `write` の末尾、自分の Mod のデータのあとで `writeTraitWorkshop(pStream)`（`CvCityAI` では `AI_writeTraitWorkshop`）を呼びます。`read` の末尾でも同じ順で `readTraitWorkshop(pStream)`（`AI_readTraitWorkshop`）を呼びます。`CvMap::read` では `setup()` の前に呼びます。
2. `CvSaveLegacy.cpp`、関数 `readLegacy` と `AI_readLegacy`、各 `read` の先頭の分岐 `if (uiFlag < SAVE_FLAG_TRAIT_WORKSHOP_BLOCK)` は組み込みません。これらは 3.0 より前の Trait Workshop のセーブを読むためのもので、自分の Mod のセーブがその形だったことはありません。クラスの版番号（`uiFlag`）は自分の Mod のものをそのまま使ってください。定数 `SAVE_FLAG_TRAIT_WORKSHOP_BLOCK`（`CvDefines.h`）は Info が使うので残します（「Info」を参照）。
3. Trait Workshop を組み込む前に自分の Mod で作ったセーブも読めるようにするには、各クラスの自分の `uiFlag` を上げ、番号がそれより大きいときだけ `readTraitWorkshop` を呼びます（`if (uiFlag > N)`）。古いセーブにはブロックがないので、Mod のデータは `reset()` の値のままになります。
4. 都市のタイルの配列（`CvCity` の `m_pabWorkingPlot`、`CvCityAI` の `m_aiBestBuildValue` と `m_aeBestBuild`）は `NUM_MAX_CITY_PLOTS` 個あります。BtS の 21 個（`NUM_DEFAULT_CITY_PLOTS`）は BtS と同じ位置に書き、残りと都市の半径はブロックに入れます。

## Info

Mod のタグがある Info のクラス（`CvInfos.h` の 17 個: 技術、専門家、昇進、ユニット、社会制度、建物、文明、指導者、作業、施設、資源、宗教、企業、投票、プロジェクト、イベントのトリガー、諜報任務）は、`CvInfos.cpp` では BtS の文のままです。それぞれの関数が `CvInfoBlocks.cpp` の関数を 1 つ呼びます。

| BtS の関数 | 呼び出し |
|---|---|
| コンストラクタ | 最後に `initTraitWorkshop();` |
| デストラクタ | 最後に `uninitTraitWorkshop();` |
| `read(CvXMLLoadUtility*)` | `return true;` の前に `readTraitWorkshop(pXML);` |
| `readPass2`（昇進、施設） | `return true;` の前に `readPass2TraitWorkshop(pXML);` |
| `read(FDataStreamBase*)` | 最後に `readTraitWorkshop(stream);` |
| `write(FDataStreamBase*)` | 最後に `writeTraitWorkshop(stream);` |

自分の Mod の関数にも同じ呼び出しを足してください。キャッシュの関数（`FDataStreamBase*` の `read` と `write`。`cache` フォルダの `*.dat` のためのもの）では、自分の Mod のデータの後に、同じ順序で呼びます。`readTraitWorkshop(stream)` には 2 つ目の値を渡しません。この Mod がそこにクラスの版番号を渡すのは、BtS と 3.0 より前の Trait Workshop のキャッシュを読むためだけです。Civ4 は Mod では Info のキャッシュを使わないようです（`cache` フォルダにはファイルの一覧しかありません）。また、ファイルが変わるとキャッシュを作り直すので、古いキャッシュを読めるようにする必要はありません。

`CvInfos.cpp` のほかの関数には、Mod の行がまだ少し残っています: `CvActionInfo` の関数の呪文と、`CvProcessInfo` と `CvCorporationInfo` の `read` の `PrereqOrTraits` です。

## XML

- **Schema。** DLL が新しいタグを読むので、Schema にもそのタグが必要です。この Mod の Schema は `Assets\XML\` にあります（`Buildings`、`Civilizations`、`Events`、`GameInfo`、`Technologies`、`Terrain`、`Units` と、新しい `Units\CIV4SpellSchema.xml`）。足した要素には印がありません。見つけるには、各 Schema を BtS の同じ名前の Schema と比べてください。新しいタグはすべて `minOccurs="0"` なので、自分の XML ファイルはそのタグがなくても正しいままです。
- **新しいファイル。** `Units\CIV4SpellInfos.xml`（呪文）。読み込みの順序が少し変わります（`CvXMLLoadUtilitySet.cpp`）: 呪文は昇進・ユニット・技術・文明のあとに読みます。生産の種類（`ProcessInfo`）と諜報任務は、志向の説明文に出すので BtS より早く読みます。いくつかの Info には、あとで読む Info を参照するタグのための `readPass3` があります。
- **なければならない項目。** `CIV4GameOptionInfos.xml` の新しいゲームオプションと、`CIV4CommandInfos.xml` の新しいコマンド（「列挙型」を参照）。
- **定数。** DLL は `GlobalDefinesAlt.xml` の次の定数を読みます: `CAMERA_CITY_ZOOM_IN_DISTANCE_RADIUS_3`、`CAMERA_CITY_ZOOM_IN_DISTANCE_RADIUS_4`、`RIVER_CROSSING_MOVE_COST`、`REGION_MIN_LAND_PLOTS`、`REGION_DISTANT_PERCENT`、`NUM_CORPORATION_PREREQ_BONUSES`。`misc.md` を参照。
- **テキスト。** DLL の説明文は、`Text\CIV4GameText_TraitWorkshop.xml`、`CIV4GameText_TraitWorkshop_Traits.xml`、`CIV4GameText_TraitWorkshop_Promotions.xml`、`CIV4GameText_TraitWorkshop_Spells.xml`、`CIV4GameText_TraitWorkshop_Actions.xml` のキーを使います。これらのファイルをコピーしてください。
- **長い水道橋。** `Misc\CIV4DetailManager.xml` の `AQUEDUCT_PLOT_SEARCH_DIST` は、`CvDefines.h` の `MAX_LONG_AQUEDUCT_RANGE` と同じ数にします。
- **そのほか**の Mod の XML（志向、文明、指導者、ユニット、建物など）は中身です。使いたいものだけを取ってください。ソースのリポジトリには、タグを確かめるための項目も入っています。配布物には入っておらず、組み込む必要はありません。

## Python

- **DLL が呼ぶモジュール。** コピーしてください: `EntryPoints\CvTraitInterface.py`（志向のフック）、`EntryPoints\CvHookInterface.py`（ほかの Info のフックと条件）、`EntryPoints\CvSpellInterface.py`（呪文）、`CvHookUtils.py` と `CvHookErrors.py`（式を評価し、間違いを知らせる）・`CvHookGameOptions.py`・`CvHookCalendar.py`・`CvHookTreaty.py`・`CvHookReligion.py`（XML の式が使う共通の関数）。DLL は `EntryPoints\CvScreensInterface.py` の `pediaJumpToTrait` と `pediaJumpToSpell` も呼びます。
- **新しい画面。** `Screens\CvPediaTrait.py`、`Screens\CvPediaSpell.py`、`Screens\CvPediaTextWrap.py`。そのページを足す `Screens\CvPediaMain.py` と `Screens\CvScreenEnums.py` の変更も必要です。
- **Mod が変えた BtS のファイル。** 自分の Mod のものと手で合わせてください。多くの変更には「Trait Workshop」のコメントがあります。すべてを見るには、各ファイルを BtS のファイルと比べてください: `CvEventManager.py`（AI 観戦、式の検査）、`CvGameUtils.py`（優先地域の色）、`CvDiplomacy.py`（指導者との会話の選択肢、正戦の表示）、`Screens\CvMainInterface.py`、`Screens\CvCivicsScreen.py`（社会制度の枠）、`Screens\CvTechChooser.py`、`Screens\CvCorporationScreen.py`、`Screens\CvFinanceAdvisor.py`、`Screens\CvVictoryScreen.py`（ゲーム中にプレイヤーが持つ志向）、`Screens\CvWorldBuilderScreen.py`、`Screens\CvPediaCivilization.py`、`Screens\CvPediaLeader.py`、`Screens\CvDomesticAdvisor.py`（偉人までのターン数）、`CvAdvisorUtils.py`（植民地の解放の提案）。`EntryPoints\CvRandomEventInterface.py`、`CvMapGeneratorUtil.py`、`pyHelper\Popup.py` にあるのは Unofficial Patch の修正だけです。
- **DLL の Python インターフェース**（`Cy*.cpp`）。BtS のファイルのうち 3 つは MSVC 7.1 の上限に達しているので、この Mod は新しい関数を別のファイルに書いています: `CyPlayerInterface1.cpp` と `CyCityInterface1.cpp`（エラー C1067）の分は `CyPlayerInterface2.cpp` と `CyCityInterface2.cpp` に（`CyPlayerInterface2.cpp` も同じ上限に達したので、その後の分は `CyPlayerInterface3.cpp` に）、`CyInfoInterface3.cpp`（エラー C1204。関数を分けても出ます）の分は `CyInfoInterface4.cpp` にあります。自分の Mod もそこに関数を足していると、同じ上限に達することがあります。
- `ct.py` は開発中に Python コンソールで使う補助です。組み込みません。

## 絵

- `Assets\Modules\EdgeWalls` は任意です。迷宮と国境の壁を万里の長城の絵にします。`labyrinth-walls.md` を参照。
- `Buildings\CIV4PlotLSystem.xml` と `Art\CIV4ArtDefines_Unit.xml` には、この Mod の施設とユニットの絵があります。取り込む中身の分だけ取ってください。

## ビルド

- ソースは MSVC 7.1 の警告レベル `/W3` で、警告なしにコンパイルできます。
- この Mod はサイバーフロント版の日本語版向けなので、その版の SDK と同じく、既定のビルドで `CYBERFRONT` を定義しています。英語版の exe（と Steam 版）には `CYBERFRONT` **なし**でビルドしてください（この Mod のソースでは `build.bat en`）。`FINAL_RELEASE` は SDK と同じく定義します。

## 確かめ方

1. ゲームを起動していないときに、ゲームのキャッシュ（ローカルのアプリケーションデータの `My Games\Beyond the Sword` の下の `cache` フォルダにある `*.dat`）を消します。
2. 新しいゲームを始めて数ターン進め、保存し、そのセーブを読み込んで、さらに数ターン進めます。
3. ログを見ます（`My Games\Beyond the Sword\Logs`。`CivilizationIV.ini` でログを有効にします）。XML の読み込みは `xml.log`、Python のエラーは `PythonErr.log` です。
