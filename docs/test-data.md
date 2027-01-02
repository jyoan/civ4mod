# 検証用データ（文明・指導者・志向）

社会制度・建物・技術・施設・ユニット・昇進・呪文などは `docs/test-data-other.md`。1 つの見出しが 1 つの検証用の項目（見出しは Type と名前、`- 複製元: ` は複製した既存の Info）。新しい項目は該当するファイルの末尾に足す。

## `CIVILIZATION_TEST`（検証用文明）

- 複製元: 日本
- プレイ可・**AI は選ばない**（`bAIPlayable=0`）。
- 色 `PLAYERCOLOR_GOLD_AND_BLACK`。
- 固有ユニットは検証用労働者（`UNITCLASS_WORKER`。2026-11-28）、固有建物なし。
- 開始ユニットに労働者 2 体（強制労働のスタックの確認用）。
- 開始時の技術: 複製元の漁業・車輪と `TECH_TEST_DIPLOMACY` に加えて、農業・採鉱（2026-12-08。施設の確認用）。
- 文明の志向 `TRAIT_TEST`、首都に `BUILDING_TEST` が無料、開始ユニットに `UNIT_TEST_A`。
- 初期の社会制度は他の文明と同じ（専制政治など）で、`CIVIC_TEST` は革命で採用する（無政府 1 ターン）。
- 開始位置の好み: 沿岸 +200%（`iStartBiasCoastal`）、都市圏の湖 1 タイルごとに +20%（`iStartBiasLake`。2026-12-25）、南半球 +200%（`StartBiasLatitudes`。2026-12-31）
- 南が上の地図（`Assets\Python\CvSouthUp.py`。2026-12-31）の確認用に、`SOUTH_UP_CIVILIZATIONS` に入れてある（首都を南半球に建てると地図が 180 度回る。回ったときはメッセージが出る。Ctrl＋←／→ で 45 度ずつ回せる）。

## `LEADER_TEST`（検証用指導者）

- 複製元: 徳川
- **指導者の志向なし**（検証の邪魔をしないため）

## `LEADER_TEST_RAZER`（検証用指導者（破壊））

- 複製元: チンギス・ハン
- 指導者の志向なし。
- `iRazeCityProb` 1000（チンギス・ハンは 75。BtS の最大）。
- AI が占領した都市を破壊するかの判定（`CvPlayerAI::AI_conquerCity`）で、近さや国教による減点を打ち消して必ず破壊させる。
- ほかの性格はチンギス・ハンのまま（好戦的）。
- `CIVILIZATION_TEST` の指導者に入れてあるが、AI に検証用志向を持たせないように、ゲームオプション「指導者制限なし」（`GAMEOPTION_LEAD_ANY_CIV`）で普通の文明（モンゴルなど）の指導者として AI に使わせる。
- 検証用志向の征服の文化（`Conquest/iCulturePercent`）を AI が持つと、破壊した都市で文化が最も多いのが AI になり、パルチザンが起きないため。
- AI が都市の破壊を考えるのは、ゲーム開始から 21 ターン目以降で、AI の都市が 5 つ以上、破壊する都市と同じ大陸に AI の都市があり、聖地でも世界遺産のある都市でもないときだけ。
- 検証用文明でプレイするときは、指導者に `LEADER_TEST` を選ぶ

## `CIVILIZATION_TEST_AI`（検証用 AI 文明）

- 複製元: アステカ
- 外交の確認で AI に割り当てる文明。
- 開始バイアス: 南半球 +200%（`StartBiasLatitudes`。2026-12-31）。開始地点を探す自動テスト（`startBiasLatitude`）に使う。`CIVILIZATION_TEST` は志向 `TRAIT_TEST` の都市圏が半径 4 なので、高さ 14 のテスト地図では開始地点が見つからない
- プレイ可・**AI は選ばない**（`bAIPlayable=0`。カスタムゲームで AI の枠に指定する）。
- 色 `PLAYERCOLOR_RED_AND_GOLD`。
- 固有ユニット・固有建物なし。
- 文明の志向 `TRAIT_TEST_AI`、指導者は `LEADER_TEST_DEMANDER` と `LEADER_TEST_NORMAL`（2026-12-07）。
- 開始ユニットに弓兵 3 体（要求の条件「相手の防衛力 < 自分の軍事力」を満たしやすくする）。
- 初期技術・社会制度・都市名はアステカと同じ

## `LEADER_TEST_DEMANDER`（検証用指導者（要求））

- 複製元: モンテスマ
- 指導者の志向なし。
- **ほぼ毎ターン人間に貢ぎ物（資金・技術・地図・資源）を要求する**: `CONTACT_DEMAND_TRIBUTE` の `iContactRand` 1（モンテスマ 25）。
- 援助の依頼・援助の申し出・改宗の要求も `iContactRand` 1（`CONTACT_ASK_FOR_HELP`・`CONTACT_GIVE_HELP`・`CONTACT_RELIGION_PRESSURE`）。
- 改宗の要求は、AI に国教があり、その宗教がこちらの都市にあり、こちらが国教を変えられる（無政府でない・変更の待ち時間がない・前の国教と違う）ときだけ。
- すべての `iContactDelay` を 1（AI_doCounter がターンの初めに 1 減らすので、0 と同じく毎ターン接触できる）。
- `iBaseAttitude` -12（モンテスマ -1）で、どの難易度でも怒りから始まる（難易度の補正は開拓者 +2 〜 貴族以上 -1。怒りは -10 以下）。
- 記憶: 態度を下げるもの（拒否・宣戦など）は `iMemoryAttitudePercent` を 2 倍にして忘れない（`iMemoryRand` 0）、態度を上げるもの（受け入れ・援助など）は次のターンに 1 つ忘れる（`iMemoryRand` 1。`MEMORY_LIBERATED_CITIES` は減衰を追加）。
- 態度に関係しない記憶（`MEMORY_MADE_DEMAND_RECENT` など）はモンテスマのまま。
- 奇襲・宣戦しない（`iDemandRebukedSneakProb`・`iDemandRebukedWarProb` 0、`NoWarAttitudeProbs` をすべての態度で 100）。
- 取引を態度で断らない（`*RefuseAttitudeThreshold` 15 個を `NONE`）。
- 要求の条件（`CvPlayerAI::AI_doDiplo`）: 相手が人間・宣戦できる（**平和条約中は不可**）・相手のチームの防衛力 < 自分の軍事力・自分の相手への態度が**相手の指導者の** `DemandTributeAttitudeThreshold` 以下（`LEADER_TEST` は警戒）。
- 資金は「相手の資金 - 50」と相手の `AI_goldTarget()` の小さい方が 50 を超えるとき（`AI_goldTarget` は **40 ターン目より前で相手の都市が 3 つ以下なら 0** なので、序盤は資金を要求しない。その後も都市数×3 + 人口/3 + 経過ターン/2 にゲーム速度を掛けた程度。要求される側の値なので指導者の XML では変えられない）、地図は AI が見ていなくて相手が見ているタイルの価値（陸 5・水 1 の合計 ÷10）が 100 を超えるとき（陸なら 200 タイル以上。固定値）、技術は 2 チーム以上が知っていて自分が持たないもの、地図は価値が 100 を超えるとき、資源は相手が 2 つ以上持つもの。
- **要求を受け入れると平和条約（`PEACE_TREATY_LENGTH` 10 ターン）になり、その間は要求しない**（`DIPLOEVENT_ACCEPT_DEMAND` の `forcePeace`。XML の値では変えられない）。
- 断れば次のターンにまた要求する。
- 同じターンにほかの用件で接触したターンは要求しない（判定の順は 改宗 → 社会制度 → 参戦 → 禁輸 → 援助の申し出 → 援助の依頼 → 要求（資金 → 地図 → 技術 → 資源）。改宗の要求の条件を満たすと毎ターン改宗の要求になる。援助の依頼も要求より先なので、こちらの資産が AI の半分を超え、AI に渡せる技術があると、要求の代わりに援助の依頼が来る）

## `LEADER_TEST_SEA`（検証用指導者（海））

- 複製元: 徳川
- 検証用指導者の複製で、指導者の志向 `TRAIT_TEST_SEA` と海洋志向 `TRAIT_MARITIME`（2026-12-10）。
- `CIVILIZATION_TEST` の指導者に入れてある。
- 人間で選ぶと海で開始する。
- AI の追加ユニット（神で 9 体・ガレオン船 3 隻）は、カスタムゲームで AI の枠に検証用文明・この指導者を指定して確かめる

## `TRAIT_TEST`（検証用志向）

- 説明文が長く、足した行や数値を見分けられない。新しいタグは、なるべくここに足さず、専用の小さな検証用志向と、それを配る検証用社会制度に分ける（例: `TRAIT_TEST_CITY_EFFECTS`。2026-12-10）。
- 志向のタグをすべて持つ:
  - 労働者速度 +50%
  - 社会制度風の数値 9 個と配列 2 個（新ユニット経験値 +2、軍事生産 +10% など。首都の産出・商業 % は 2026-12-10 に `TRAIT_TEST_CITY_EFFECTS` に移した）
  - 白兵戦に経験値 +2・生産 +25%・アップグレード割引 50%・領土外アップグレード（敵国でも可）
  - 昇進の組（白兵戦 → `PROMOTION_TEST`、海洋 → 航海術Ⅰ、弓兵 → `PROMOTION_TEST_COMBAT`、偵察 → `PROMOTION_TEST_CHOOSE_GOODY`、騎乗 → `PROMOTION_TEST_BUILDING`、兵科のあるユニットすべての陸上・海洋（`bFreePromotionAllUnitCombats` と `FreePromotionDomains`。2026-11-28 に兵科を並べた書き方から替えた） → `PROMOTION_TEST_ENCIRCLE`、兵科のない陸上ユニット → 森林Ⅱ、作業船（ユニットクラス） → 航海術Ⅰ）
  - タイルの産出（砂漠・ツンドラ・雪原に生産 +1、丘陵に食料 +1、山岳に生産 +2、氷河に食料 +1・商業 +1、森に商業 +1、農場に生産 +1、鉱山に商業 +1、川沿いに食料 +1）
  - 都市圏の半径 +2（文化レベル未熟以上の都市。半径 4）
  - 同じ資源の幸福・衛生を 2 個まで重ねて数える（`iBonusStackLimit` 2。2026-12-05）
  - 召喚したユニットが消えるまで +1 ターン
  - 新しい都市の人口 +1・新しい都市に国教・占領した都市の反乱期間 -50%
  - 施設を作っても森・ジャングルが残る
  - 自国の領土の森・ジャングルを道路として扱う `FeatureEffects/Routes` は書いていない（交易網の確認の邪魔になるため 2026-11-19 に外した）。2026-12-03 から、別の検証用志向 `TRAIT_TEST_FEATURE_ROUTES`（森・ジャングル → `ROUTE_ROAD`）を、検証用社会制度（森の道）`CIVIC_TEST_FEATURE_ROUTES`（削除済み） の採用中だけ得る
  - 黄金時代の期間 +50%・黄金時代の偉人ポイント +50%
  - 首都にある建物の生産 +25%
  - 略奪と都市の征服で得る資金 +200%
  - 石材・馬・鉄のタイルに生産 +1
  - 新しい都市は文化レベル未熟から
  - 城・大図書館・僧院が陳腐化しない（`NoObsolescence/BuildingClasses` / `NoObsolescence/SpecialBuildings`。`NoObsolescence/bAllBuildings` は書いていない。確かめるときは一時的に `1` にする）。
- 2026-11-30 の分:
  - 紫禁城を 3 つまで建設できる（`NationalWonderMaxChanges` +2）
  - 征服した都市を解放すると、首都に大将軍 1 人、受け取った文明の態度 +2（`Liberation`）
- Python フック（説明は `Help` の `TXT_KEY_TRAIT_TEST_HELP`）:
  - ゲーム開始時に資金 +100（開始時代が 1 つ後になるごとに +50。ゲーム速度で変わる: `scaleBySpeed(..., 'Train')`。普通 100、エピック 150）
  - ゲーム開始時にゲームオプション「征服後の寝返り」を有効にする（`forceGameOption`。「都市の寝返りなし」が有効なら矛盾の通知だけ。すでに有効なら「すでに有効」の通知）。「部族の村なし」も試す（開始後は効かないので「効かない」の通知だけ）
  - 5 ターンごとに首都に戦士
  - 建設した都市に城壁と 3 ターンの検証用志向（期間）と、陸路 6 タイル以内なら首都への道路（`buildRouteToCapital`。道を敷いたタイル数をイベントログに出す。経路がなければ -1）
  - 獲得した都市に兵舎
  - 都市を占領されるとその近くにパルチザン（人口 + 2）体（`PyOnCityLost` の `createPartisans`。占領される前の人口と文化レベル）
  - 穀物庫か検証用建物を生産で完成した都市の人口 +1（`PyOnBuildingBuilt` の `isBuildingClassIn`）
  - 宗教を創始すると聖都にその宗教の宣教師 +2 体（`PyOnReligionFounded` の `createMissionaries`。BtS の 1 体と合わせて 3 体）。
- 都市数の上限（`iMaxCities` / `iMaxCitiesPercent`）は書いていない（ほかの確認で都市を増やせなくなるため。2026-11-03 に確認済み）。
- 確かめるときは一時的に `<iMaxCities>1</iMaxCities>`・`<iMaxCitiesPercent>40</iMaxCitiesPercent>` を書く（建設できる都市は「1 + マップの目標都市数の 40%」まで。デュエル・小 2、やや小・標準・大・特大 3）。
- ユニットの生産コスト -20%・建造物の生産コスト -50%（例: 普通の速度で戦士 15 → 12、兵舎 50 → 25）。
- 条件つきの志向（`ConditionalFreeTraits`）: 戦時は攻撃志向、平時は哲学志向、仏教が国教なら宗教志向、国教なしなら創造志向、古典～中世なら拡張志向、平時に検証用社会制度を採用していれば組織志向、敵ユニットを累計 2 体倒すとカリスマ志向、都市を累計 1 個占領すると帝国志向、好きな社会制度（検証用指導者は重商主義）を採用中は金融志向。
- 検証用社会制度を採用中は検証用志向（蛮族）。
- 自国の領土では他国のユニットが略奪できない（`Borders/bNoPillage`）。
- 都市の最低距離 -2（隣接して建てられる。`iMinCityRangeChange`）、他国の文化圏にも都市を建てられる（`bFoundInForeignTerritory`）。
- 自国の文化圏は地球温暖化の被害を受けない（`Borders/bNoGlobalWarming`）。
- 宣教師の布教と幹部の企業の進出が必ず成功する（`iReligionSpreadChange`・`iCorporationSpreadChange` 100）。
- 黄金期の間、陸上ユニットの移動力 +1・艦船の移動力 +2（`GoldenAge/iLandMovesChange`・`GoldenAge/iSeaMovesChange`）。
- 艦船が水に接していない要塞や都市にも入れる（`bInlandCanals`）。
- 丘陵のタイルが領土になると道路を敷く（`TerritoryRoutes`。2026-11-28）。`bInlandCanals` は 2026-11-28 から、入れる他国の領土の要塞にも入れる。
- 毛皮と象牙が陳腐化しない（`NoObsolescence/Bonuses`。鯨は本体どおり）。
- 開始位置の好み: 川沿い +50%、都市圏の湖 1 タイルごとに +30%（`iLake`。2026-12-25）、南緯 20〜45 度 +100%（`Latitudes`。2026-12-31。文明の分と合わせて +300%）、都市圏の砂漠 1 タイルごとに +40%、森とジャングル 1 タイルごとに +20%、馬 1 つごとに +100%。
- `CityFoundedUnits` は書いていない（確認済み。ほかの確認の邪魔になるため 2026-11-23 に外した。確かめるときは検証用社会制度（都市の条件の追加）を採用する。下の `TRAIT_TEST_CITY_CONDITIONS`）。
- 奴隷解放とカースト制に変えても無政府状態にならない（`NoAnarchyCivics`）。
- 国庫の利子 3%（最大 25）。
- 湖のタイルに生産 +1（`Water/LakeYieldChanges`）。
- 平和の不満: 毎ターン 5%・戦争中は毎ターン -10%・上限 20%（`PeaceAnger` の `iPerTurn` 50、`iDecayPerTurn` 100、`iMax` 200）。
- 怒っている市民 1 人につき研究 +1（`AngryCommerceChanges`）、不衛生 1 につき食料 +1（`UnhealthyYieldChanges`）。
- 文化圏の広がり +2（`iCultureRangeChange`。半径 4 の 4 周目を国境に入れるため）。
- 固有ユニット: 戦士→検証用戦士、大将軍→検証用大将軍、大科学者→検証用大科学者、スパイ→検証用スパイ。
- 固有建造物: 穀物庫→検証用穀物庫（`UniqueUnits`・`UniqueBuildings`）。
- 占領した都市: 他の文明の文化の 50% を自分の文化にする（`Conquest/iCulturePercent`）、建物が残る確率 +100%（`Conquest/iBuildingSurviveModifier`）、人口が減らない（`Conquest/bNoPopulationLoss`）、育っていない都市も自動で破壊されない（`Conquest/bNoAutoRaze`）、征服した相手の文明の固有ユニット・固有建造物を学ぶ（`Conquest/bLearnUniqueUnits`・`Conquest/bLearnUniqueBuildings`。戦士と穀物庫の種類は検証用志向自身の固有があるので学ばない）。
- 国教の広まった都市の幸福 +1・衛生 +1（`iStateReligionHappiness`・`iStateReligionHealth`）、大技術者の偉人ポイント +100%（`GreatPeopleClassRateModifiers`）、自国の領土で交戦中の敵の陸上ユニットの移動コスト +1（`Borders/iEnemyMoveCost`）、僧院の生産 +100%（`SpecialBuildingProductionModifiers`）、その技術を持つ既知の文明 1 つにつき研究費 -10%（-75% まで。`KnownTechCost`）、都市を征服すると全ユニットが全回復（`Conquest/bHeal`）。
- 都市の文化による防御と建造物の防御を合計（`bStackCityDefense`）。
- 他の文明が建造中の世界遺産と戦争計画が指導者のツールチップとアナウンスに出る（`Reveal/bWonderProduction`・`Reveal/bWarPlans`）。
- AI の態度の隠れた補正が見える（`Reveal/bHiddenAttitude`）。
- 文化圏の施設が市民を配置しなくても成長する（`bImprovementUpgradeUnworked`）。
- 外国の都市は自国の文化による 1 回目の反乱で寝返り（`CultureFlip/bInstantFlip`）、その反乱の確率が 2 倍（`CultureFlip/iRevoltChance` 100）。
- 地形の特徴: 伐採の生産力 森 +10・ジャングル +30（`FeatureEffects/ProductionChanges`）、領土内で森・ジャングルが広がる確率 隣接 1 つにつき +2%（`FeatureEffects/GrowthChanges` 200）、衛生 ジャングル +25（0 になる）・氾濫原 +40（0 になる）（`FeatureEffects/HealthChanges`）。
- 専門家: 科学者 +1 食料（`SpecialistYieldChanges`）・+2 金、大預言者（定住）+3 文化（`SpecialistCommerceChanges`）。
- 地域: 新世界に建てた都市の人口 +2（`Regions/iNewWorldCityPopulation`）、海外に建てた都市の人口 +1（`Regions/iOverseasCityPopulation`）、海外の都市の維持費 -50%（`Regions/iOverseasMaintenanceModifier`）、遠く離れた都市との交易路の収入 +100%（`Regions/iDistantTradeRouteModifier`）。
- 自国の領土の交戦中の敵ユニットは毎ターン HP 10% を失う（HP 50% まで。`Borders/EnemyAttrition` の `iPercent` 10・`iLimit` 50）。
- 社会制度・宗教の変更による無政府期間が終わると、その長さの 200% の黄金期（`GoldenAge/iAnarchyPercent`。黄金期の期間 +50% もかかるので、無政府 2 ターンなら 4 × 1.5 = 6 ターン）。
- 技術の研究コスト -40%（`iTechCostModifier`）、ほかの文明からの態度 +3（`iAttitudeChange`）。
- 青銅器を発見すると勤労志向（`ConditionalFreeTraits` の `PrereqTech`。2026-12-08 に採鉱から変更。検証用文明が採鉱を最初から持つため）。
- 自国の領土の道路の移動コスト -50%（`Borders/iRouteMovementModifier`）、占領した都市に国教と、建設の条件を満たす寺院・大聖堂（修道院は書いていない。`Conquest/bStateReligion`・`Conquest/ReligionBuildings`）、カースト制度・組織化された宗教・奴隷解放を技術なしで採用できる（`NoTechCivics`。奴隷解放はパルチザンの確認用）。
- 国家遺産の上限は 1 都市に 4、1 つの都市でチャレンジでは無制限（`iMaxNationalWondersPerCity` 4・`iMaxNationalWondersPerCityForOCC` -1）。
- 人間のプレイヤーでも AI の属国になれる（`bHumanCanBeVassal`）。
- `ConditionalFreeTraits` の 2026-11-14 に足した条件は、下の検証用条件の志向 10 個で確かめる。
- 新しい都市の人口 +1 と合わせて、建てた都市の人口は本国 2、海外の旧世界 3、新世界 5。
- 遺産は奴隷制なしで人口による緊急生産ができ、遺産の緊急生産に追加の費用がかからない（`Hurrys` の `bWondersOnly`・`bIgnoreCostModifier`）。
- 都市の宗教 1 つにつき幸福 +1・文化 +1、敵の厭戦感情 +50%、企業を設立すると本社にその企業の幹部 3 体（`PyOnCorporationFounded`）、都市の世界遺産 1 つにつき文化 +3・持っている世界遺産 1 つにつき全都市の研究 +1、タイルの川の辺 1 本につき商業 +1・3 本で食料 +1（`Water/RiverEdgeYieldPercents` 食料 34・商業 100）。
- 2026-11-18 の分:
  - アップグレードしても経験値がすべて残る（`iMaxExperienceAfterUpgrade` -1）
  - 自国の領土の外での戦闘の経験値 +1（`iExpOutsideBordersChange`）
  - 条件を満たす都市は必ず国王感謝祭（`iWeLoveTheKingChance` 100）
  - 全都市で技術者の枠 +1・聖職者は無制限（`SpecialistSlotChanges`。カースト制が無制限にする科学者・商人・芸術家と重ならないように）
  - ユニットは普通選挙なしで資金による緊急生産ができ、その費用 -25%
  - 資金で緊急生産したユニットは経験値 +3（`Hurrys` の `bUnitsOnly`・`iCostModifier`・`iExperience`）
  - 銅の鉱山に商業 +3・トウモロコシの農場に食料 +1（`ImprovedBonusYieldChanges`）
  - 余剰の幸福 1 につき金 +1（`HappyCommercePercents` 100）
  - 余剰の衛生 2 につき食料 +1（`HealthyYieldPercents` 50）。
- 2026-11-19 の分:
  - 石油・ウランが技術なしで見える（`Reveal/Bonuses`）
  - アルファベット・通貨なしで研究・富を選べる（`NoTechProcesses`）
  - 徴兵したユニットの経験値が半分にならない（`Conscription` の `bNoExperiencePenalty`）
  - ゲーム開始時に車輪・陶器（`FreeTechs`）
  - 全都市の生産 +1（`YieldChanges`）
  - 都市の宗教 1 つにつき衛生 +1・食料 +1（`Religion/iHealth`・`Religion/Yields`）
  - 都市圏の森 1 つにつき幸福 +1（`FeatureHappinessChanges`）
  - 都市の世界遺産 1 つにつき生産 +2・持っている世界遺産 1 つにつき全都市の食料 +1（`WorldWonderYieldChanges`・`GlobalWorldWonderYieldChanges`）
  - 全専門家の生産 +1（`SpecialistExtraYields`）
  - 国教以外の宗教 1 つにつき幸福 +1（`iNonStateReligionHappiness`）
  - 穀物庫（検証用穀物庫にも）の幸福 +1・兵舎の衛生 +1（`BuildingHappinessChanges`・`BuildingHealthChanges`）
  - トウモロコシで幸福 +1・石材で衛生 +1（`BonusHappinessChanges`・`BonusHealthChanges`）
  - 国教の都市の偉人ポイント +25%・ユニットの生産 +25%・建物の生産 +25%・ユニットの経験値 +2（`iStateReligionGreatPeopleRateModifier`・`iStateReligionUnitProductionModifier`・`iStateReligionBuildingProductionModifier`・`iStateReligionFreeExperience`）
  - 沿岸の都市の交易路 +1・交易路の収入 +25%・外国との交易路の収入 +50%・都市の防御 +25%・砲撃による防御の減少 -50%・諜報への防御 +50%（`iCoastalTradeRoutes`・`iTradeRouteModifier`・`iForeignTradeRouteModifier`・`iAllCityDefense`・`iBombardDefense`・`iEspionageDefense`）
  - 最大の都市の幸福 +1・都市の軍事ユニット 1 つにつき幸福 +1・成長後に食料を 25% 残す（`iLargestCityHappiness`・`iHappyPerMilitaryUnit`・`iFoodKept`。`bNoUnhealthyPopulation`・`bBuildingOnlyHealthy` は検証用志向（蛮族））
  - 社会制度なしで毎ターン 1 体（マップの大きさの補正あり）を徴兵できる（`Conscription` の `iMaxConscript`）。
- 2026-11-23 の分（`Conscription`）:
  - 徴兵で失う人口の計算のコスト -50%（`iPopulationModifier`。機関銃兵 125 → 1 人）
  - 必要な人口 -3（`iMinCityPopulationChange`。人口 2 + 失う人口から）
  - 必要な文化 -10%（`iMinCulturePercentChange`。0% になり、占領直後の都市でも徴兵できる）
  - 1 回の不満 -2 人（`iPopAngerChange`。3 → 1 人）
  - 不満の期間 -50%（`iAngerLengthPercent`。普通の速度で 10 → 5 ターン）
  - 都市でのユニットの回復 +10%（`iHealRateChange`）
  - 艦船の経験値 +2・生産 +25%（`DomainFreeExperiences`・`DomainProductionModifiers`。`bMilitaryFoodProduction` は検証用志向（蛮族））
  - 無料で維持できるユニット +3・軍事ユニット +2・総人口の 10% ずつ（`iBaseFreeUnits`・`iBaseFreeMilitaryUnits`・`iFreeUnitsPopulationPercent`・`iFreeMilitaryUnitsPopulationPercent`）
  - ユニット 1 体の維持費 -1・軍事ユニット 1 体の維持費 +1（`iGoldPerUnit`・`iGoldPerMilitaryUnit`）
  - 企業の維持費 -50%（`iCorporationMaintenanceModifier`）
  - 都市の維持費 -20%（`iMaintenanceModifier`）
  - ワイン 1 つ（`FreeBonuses`）
  - 銅を使える都市の生産 +10%・石材を使える都市の世界遺産の生産 +50%（`BonusProductionModifiers`。石材は `bWorldWondersOnly`）
  - 金の配分 10% につき幸福 +1・文化の配分 10% につき衛生 +1（`CommerceHappinesses`・`CommerceHealths`）
  - 山岳が交易網をつなぐ（`TerrainTrades`。2026-11-19 に追加。通行不能でも交易網を止めない。砂漠は交易網の確認の邪魔になるので同じ日に外した）
  - 時代が 1 つ進むごとにツンドラの商業 +1（`TerrainYieldChangesPerEra`）
  - 自国の領土の山岳にユニットが入れる（`Borders/PassableTerrains`。ダメージなし）
  - 森にいるユニットの回復 +20%（`FeatureEffects/HealChanges`）
  - 時代が 1 つ進むごとに湖の商業 +1（`Water/LakeYieldChangesPerEra`）
- 2026-11-21 の分: 戦争で首都を占領すると相手の基本志向を 1 つ、相手を滅ぼすと基本志向をすべて得る（`TraitGain/bOnCapitalCapture`・`TraitGain/bOnElimination`）。
- 2026-11-22 の分: AI の指導者が親密になると、その指導者の基本志向を 1 つランダムに得る（`TraitGain/OnFriendly` の `bAll` 0。すべてのモードを確かめるときは一時的に `1` にする。ほかの文明からの態度 +3 があるので親密になりやすい）。
- 検証用世襲統治を採用中は検証用志向（狂気）。
- 2026-11-22 の分（諜報任務の `PrereqOrTraits`・`DisableTraits`）: 水源への毒混入と不満を煽るが、値を 8 → 12 にした検証用の任務（`ESPIONAGEMISSION_TEST_CITY_POISON_WATER`・`ESPIONAGEMISSION_TEST_CITY_UNHAPPINESS`。`PrereqOrTraits` が検証用志向）に置き換わる（元の任務は `DisableTraits` が検証用志向）。
- 2026-12-24 の分（諜報任務の `SmuggleBonuses`）: 任務「資源の密輸（検証用）」（`ESPIONAGEMISSION_TEST_SMUGGLE_BONUS`。費用 75、`iDifficultyMod` -50、技術なし。`PrereqOrTraits` は `TRAIT_TEST` と `TRAIT_TEST_AI`）を使える。対象はバナナ・染料・香料・絹・香辛料・砂糖。
  - 説明文: 「使える諜報任務」に「資源の密輸（検証用）（バナナ, 染料, …）」と資源の一覧が付く。
  - 確認（人間）: ワールドビルダーで、AI の領土のタイルに絹（自分の領土にない資源）を、その上に自分のスパイを置く。スパイの諜報のボタンの一覧に「資源の密輸（検証用）」と費用が出て、カーソルを合わせると「絹を（首都）へ密輸します」。諜報ポイントが費用に足りないと一覧に出ない（BtS と同じ）。
  - 行うと「スパイが絹を（首都）へ密輸しました！」と出て、首都の資源に絹が増える。タイルの絹と施設はそのまま。相手には「敵スパイが我が国から絹を密輸しました！」。
  - もう一度絹のタイルに行くと、任務が一覧に出ない。取引で受け取っているだけの資源なら出る。
  - 遷都するか首都を落とされると、絹が新しい首都に移る。セーブして読み込んでも残る。
  - 確認（AI）: AI の文明（`TRAIT_TEST_AI`）のスパイは、10 ターン以内で着く対象のタイルへ向かい、着いた次のターンに行う。
- 生産の種類の `PrereqOrTraits`: 技術なしで生産「諜報（検証用）」（`PROCESS_TEST_ESPIONAGE`。ハンマーを諜報ポイントに）を選べる。
- 2026-11-22 の分（社会制度の枠）: 法律の社会制度を同時に 2 つ採用できる（`CivicOptionExtraSlots` の `CIVICOPTION_LEGAL` 1）。
  - 社会制度の画面の確認（2026-12-13）: 法律の区分で 2 つ選ぶと、下の枠に大きいアイコンが 2 つ並び、説明に 2 つの名前・維持費・効果が順に出る（見出しは「法律」）。1 つだけのときは今までどおり。
  - 1 つだけ選んだ状態で、採用していない法律に乗せると「クリックすると 2 つ目に加わる」、2 つ選んだ状態では「クリックすると「（2 つ目の名前）」と入れ替わる」が先頭に出て、その社会制度の説明だけになる。採用中の法律に乗せると「クリックすると「（その名前）」を外す」が出る（1 つだけのときは出ない）。
  - 枠が 1 つの区分（政治など）は今までどおり。説明が長いと枠の中でスクロールできる。
- 探検の報酬（`ExplorationRewards`）: 水タイル 10 枚ごとに金 +1（10）、本国の陸地 2 枚ごとに首都の文化 +1（50）と 4 枚ごとに金 +1（25。同じ種類に 2 行）、海外の旧世界の陸地 1 枚ごとに諸報 +1（100）、海外の新世界の陸地 1 枚ごとに研究 +2.5（250）。`bOverseasByLandmass`（2026-12-26）: 群島で、沿岸でつながる別の島を見つけると、海外の旧世界の報酬（諜報）になる。首都の島は本国の報酬のまま。
- 2026-11-23 の分（フック）: 技術を最初に得ると資金 +25、技術を 3 つ得るごとに首都に斥候（`PyOnTechAcquired`・`countEvery`）。
- 偉人が生まれると検証用志向（期間）を 5 ターン、生まれた都市の文化 +100（`PyOnGreatPersonBorn`）。
- 黄金時代が始まると資金 +100、終わると検証用志向（期間）を 3 ターン（`PyOnGoldenAgeStart` / `End`）。
- 宣戦すると資金 +50、宣戦されると首都と人口 3 以上の都市に徴兵ユニット（`PyOnWarDeclared`）。
- 講和すると資金 +30（`PyOnPeaceMade`）。
- 新しい時代に入ると首都に大技術者（`PyOnEraChanged`）。
- 2026-11-23 の分（フック 2 回目）: 他の文明と出会うと資金 +20（`PyOnFirstContact`）。
- 都市がプロジェクトを完成すると資金 +100（`PyOnProjectBuilt`）。
- 属国を得ると資金 +100、降伏による属国なら +200（`PyOnVassalGained`）。
- 自国の都市に宗教が広まると資金 +10（`PyOnReligionSpread`）。
- 社会制度を変えると検証用志向（期間）を 2 ターン（`PyOnCivicChanged`）。
- 世界一周を 1 番目に達成すると黄金期、2 番目以降なら船の移動力 +1（`PyOnCircumnavigated`。順位をイベントログに出す）。
- 2026-11-23 に足したフック 12 個は、効果に加えてイベントログに「[検証] フック名: 引数」を出す（`showMessage` と `TXT_KEY_CLAUDE_TEST_HOOK_LOG`。例: 技術の名前・bFirst・カウンター、相手のチーム名、都市と宗教、前と後の社会制度）。
- 2026-12-03 に足したフック 22 個（`PyOnUnitBuilt`・`PyOnUnitKilled`・`PyOnUnitLost`・`PyOnUnitPromoted`・`PyOnPillage`・`PyOnPillaged`・`PyOnCombatWon`・`PyOnCombatLost`・`PyOnCityRazed`・`PyOnCityGrowth`・`PyOnCultureExpansion`・`PyOnCityHurry`・`PyOnVassalLost`・`PyOnBecameVassal`・`PyOnFreedFromMaster`・`PyOnStateReligionChanged`・`PyOnAnarchyStart`・`PyOnAnarchyEnd`・`PyOnEndTurn`・`PyOnGoodyReceived`・`PyOnOtherWonderBuilt`・`PyOnCorporationSpread`）は、効果なしでイベントログに「[検証] フック名: 引数」を出すだけ（`PyOnEndTurn` は 5 ターンに 1 回）。
- ランダムイベントのタグ `Events/bIgnore`・`Events/iChanceChange`・`Events/bNoFirstDelay` は書いていない（確認済み。ほかの確認の邪魔になるため 2026-11-23 に外した。確かめるときは一時的に `1`・`100`・`1` を書く。開始直後から毎ターンイベントが来て、画面に「このイベントを無視する」が出る）。
- 2026-11-24 の分（`Deals`）: 平時でも AI から首都以外の都市を買える（`bBuyCities`）、取引で得る都市の値段 -50%（`iCityValueModifier`）、AI が出す金の上限 +100%（`iGoldLimitModifier`）、こちらが出す金の AI から見た価値 +50%（`iGoldValueModifier`。AI が求める金は 2/3）
- 2026-11-26 の分（`LendLease`）: 自国の都市のユニットに行動ボタン「レンドリース」（`bLendLease`）、生産コストの 50% を研究（`iResearchPercent`）・25% を金（`iGoldPercent`）、送るたびに相手の取引の態度 +1（`iAttitudeChange`。上限は省略して 4）。
- 2026-11-26 の分（ペルシャの案）: 大将軍も黄金期を起こせる（`GoldenAge/UnitClasses`）、黄金期に必要な偉人 -1（`GoldenAge/iUnitsChange`。1・1・2 人）、インフレ率 -50%（`iInflationModifier`）。
- 都市を占領すると通常の半分の黄金期（`PyOnCityAcquired` の `startGoldenAge(pPlayer, 50)`。蛮族の都市でも起きる）、最後の都市を占領した文明が滅亡すると通常の黄金期（`PyOnPlayerEliminated`）。どちらもイベントログに「[検証] フック名: 都市名か文明名, golden age turns N」。
- 2026-11-26 の分（`GreatPeopleHurry`）: 偉人バーのクリックで足りない偉人ポイントを 1 ポイントあたり 3 ゴールドで購入し、その場で偉大な芸術家が生まれる（`iGoldPerPoint` 3・`UnitClassType` `UNITCLASS_ARTIST`）。種類を指定しない版は `TRAIT_TEST_AI`。
- 2026-11-26 の分（`bClaimLastReligion`）: 他の文明が最後から 2 番目の宗教を創始すると、最後の宗教の技術を得て創始する。創始すると聖地に大預言者を出し、イベントログに「[検証] PyOnLastReligionClaimed: 都市名, 宗教名」（`PyOnLastReligionClaimed`）。
- 2026-11-28 の分（インド・ザラ・ヤコブ・スレイマンの案）: 都市の宗教 1 つにつき研究 +5%（`Religion/CommercePercents`）・生産 +5%（`Religion/YieldPercents`。2026-12-27。内訳の「志向」）・その都市で作ったユニットの経験値 +1（`Religion/iExperience`）・偉人率 +10%（`Religion/iGreatPeopleRate`）、僧院なしで宣教師を作れる（`SpecialBuildingNotRequireds`）、ほかの文明が宗教を創始すると首都に広まる（`bOtherReligionsToCapital`）、他国の文化による不満なし（`bNoForeignCultureAnger`）。ほかの文明が宗教を創始すると、イベントログに「[検証] PyOnOtherReligionFounded: 聖地の都市名, 宗教名, 創始した文明」（`PyOnOtherReligionFounded`）。
- 2026-11-28 の分（エチオピア・クメール・ヴィクトリア・ルイ14世の案）: 都市圏の丘陵 1 つにつき宗教建築の生産 +10%、森 1 つにつき世界遺産の生産 +5%（`CityPlotBuildingProductionModifiers`。自国の領土で、都市のタイルは数えない）。世界遺産を生産で建てると、その都市に遺産の偉人ポイント 10 ターン分（`iWonderGreatPeopleTurns`）と、生産コストの 50% の文化（`iWonderProductionCulturePercent`）。企業の `PrereqOrTraits` は穀物製粉所（`CORPORATION_1`）で確かめたが、既存の Info なので 2026-11-29 に外した（今は civ-design の東インド会社だけが使う）。
- 2026-11-28 の分（クメールの案）: 自国の領土の森が毎ターン 5% でジャングルになる（`FeatureEffects/Conversions`。ジャングルを置ける草原だけ）。
- 確かめ方: 中世の時代で始めると、古代と古典時代の技術の宗教 5 つは 5 ターン経過後にまとめて創始され（`CvGame::doHolyCity`）、キリスト教（神学 500）とイスラム教（神授王権 1200）が残る。自分では両方を研究しない。
- 都市の条件ごとの効果（`CityEffects`）と `NearbyCityCommerce` はここにはない（2026-12-10 に `TRAIT_TEST_CITY_EFFECTS` に移した。首都に固定の旧タグは `TRAIT_TEST_OLD_CITY_TAGS` に移し、v3 で削除した）。

## `TRAIT_TEST_TEMPORARY`（検証用志向（期間））

- 幸福 +1。
- 得ると資金 +10、失うと資金 +20（`PyOnGained`・`PyOnLost`）。
- 検証用志向の `PyOnCityFounded` で、都市を建設するたびに 3 ターン得る（`gainTraitForTurns`。期間中に建設すると 3 ターンに戻る）

## `TRAIT_TEST_BARBARIAN`（検証用志向（蛮族））

- 複製元: 海洋志向
- `Barbarian/bAlly` 1、`Barbarian/bVision` 1、`bNoUnhealthyPopulation` 1、`bBuildingOnlyHealthy` 1、`bMilitaryFoodProduction` 1、労働の社会制度を同時に 2 つ採用できる（`CivicOptionExtraSlots` の `CIVICOPTION_LABOR` 1。検証用社会制度をやめると失うので、枠を失ったときの確認用）。
- 検証用志向の `ConditionalFreeTraits` で、検証用社会制度を採用している間だけ付く（蛮族や不衛生を使うほかの確認に影響しないように）

## `TRAIT_TEST_COND_*`（検証用条件（…）、11 個）

- 効果なし（`_ANARCHY` の全ユニットの戦闘力 +25% は、2026-11-29 に検証用昇進の `ConditionalCombat/iAnarchy` に移した）。
- 検証用志向の `ConditionalFreeTraits` で、条件を満たす間だけ付く。
- 外交顧問（F4）で自分の指導者アイコンにカーソルを置くと出る志向の一覧で、どの条件を満たしているかがわかる: `_GOLDEN_AGE`（`bGoldenAge`）、`_ANARCHY`（`bAnarchy`）、`_NORMAL`（`bNoGoldenAge` + `bNoAnarchy`）、`_CITIES`（`iMinCities` 3 + `iMaxCities` 4）、`_BONUS`（`PrereqBonus` 馬）、`_BUILDING`（`PrereqBuildingClass` 兵舎）、`_VASSAL`（`bVassal`）、`_MASTER`（`bHasVassal`）、`_RANK`（`iMinScoreRank` 2）、`_PYTHON`（`PyCondition` `pPlayer.getGold() >= 200`、説明は `PyConditionText` の `TXT_KEY_CONDITION_TEST_GOLD`「資金が200以上」）、`_DEFENSIVE_WAR`（`bDefensiveWar`。2026-11-28）。
- 略称はすべて `TXT_KEY_TRAIT_TEST_COND_SHORT`（TC）

## `TRAIT_TEST_INSANE`（検証用志向（狂気））

- 3 ターンごと（ゲーム速度で変わる）に基本志向を 3 個ランダムに得る（`TraitGain/RandomBasic` の `iTurns` 3・`iCount` 3）。
- 検証用志向の `ConditionalFreeTraits` で、検証用世襲統治（`CIVIC_TEST_HEREDITARY_RULE`）を採用している間だけ付く（ランダムな志向がほかの確認の邪魔をしないように）

## `TRAIT_TEST_AI`（検証用志向（AI））

- 検証用 AI 文明の文明の志向。
- 無政府期間 -100%（`BuildingEffects/iAnarchyModifier`。2026-12-12）。社会制度と国教を毎ターン変えられる（検証用社会制度の切り替えのため）。
- ゲーム開始時に `TECH_TEST_DIPLOMACY` を得る（`FreeTechs`）。
- 都市は文化で寝返らない（反乱は起きる。`CultureFlip/bNoFlip`）。
- この文明に宣戦して交戦中のチームへの、ほかの文明の態度 -2（`iDenounceAttitudeChange`。2026-11-28）。
- 基本志向を 1 つランダムに得て、入れ替えない（`TraitGain/RandomBasic` の `iTurns` 0・`iCount` 1。2026-11-28。検証用志向（属国）で参加したときの確認用）。
- 反乱も止める確認は一時的に `CultureFlip/bNoRevoltAndNoFlip` に替える
- 偉人バーのクリックで足りない偉人ポイントを 1 ポイントあたり 2 ゴールドで購入し、都市の偉人ポイントの割合で選ばれる偉人がその場で生まれる（`GreatPeopleHurry/iGoldPerPoint` 2、`UnitClassType` なし。2026-11-26）。確かめるときは検証用 AI 文明（指導者は検証用指導者（要求）。人間が操作するので要求は来ない）でプレイする

## `TRAIT_TEST_SEA`（検証用志向（海））

- 海で開始し、初期ユニットがガレオン船に乗っている（`StartBias/SeaStart` の `ShipUnitClass` `UNITCLASS_GALLEON`）。陸から 3〜6 タイル（`iMinLandDistance`・`iMaxLandDistance`）の外洋で始まる。
- 検証用指導者（海）の志向。
- 探検の報酬（`ExplorationRewards`。2026-12-10）: ターン中に明らかにした水タイル 1 枚につき研究 +1、2 枚につき諜報 +1、4 枚につき文化 +1。最初の都市の前の報酬が失われないことの確認用。
- ほかの文明と接触する前の諜報が貯まる（`bStockEspionageBeforeContact`。2026-12-10）。ほかの検証用指導者では、BtS と同じく失われる。
- 確認: 検証用文明・検証用指導者（海）で始め、都市を建てずに 2〜3 ターン航海する。「探検の報酬」に研究の蓄えが出る。都市を建てると、研究に蓄えが入り、首都に文化が入る。ほかの文明と接触した次のターンに、蓄えた諜報のメッセージが出て、諜報の画面の値が増える。
- 乗れない船を確かめるときは一時的に `UNITCLASS_CARAVEL`（斥候だけ乗り、開拓者は海上に残る）や `NONE` にする

## `TRAIT_TEST_FOUNDING_VASSAL`（検証用志向（属国））・`LEADER_TEST_VASSAL`（検証用指導者（属国））

- 複製元: 検証用志向（海）・検証用指導者（海）
- 最初の都市を建てると、5 タイル以内に検証用 AI 文明かケルト（ランダム。指導者はその文明の指導者からランダム）が AI の初期ユニット（貴族・古代なら開拓者と戦士か斥候）を連れて参加し、永久同盟でチームに入る。
- AI 補正はゲームの難易度（`FoundingVassal` の `iRange` 5、`CivilizationTypes` に `CIVILIZATION_TEST_AI`・`CIVILIZATION_CELT`。2026-11-28 に `CIVILIZATION_CELT`・`LEADER_GANDHI`・`HANDICAP_NOBLE` の指定から替えた）。
- 検証用 AI 文明が参加すると、検証用志向（AI）の `TraitGain/RandomBasic` で基本志向を 1 つ得て、そのまま変わらない。
- 指導者は `CIVILIZATION_TEST` の指導者に入れてある。
- 候補がどちらもゲームにいると自動で選ぶ
- `bTechCostMember` 1（2026-12-03）: 参加した AI も研究コストのメンバー数に数える（参加の後、技術の研究コストが 1.5 倍）

## `TRAIT_TEST_VASSAL_STATE`（検証用志向（参加する属国））・`LEADER_TEST_VASSAL_STATE`（検証用指導者（参加する属国））

- 2026-12-24（複製元なし / 検証用指導者（属国））。`FoundingVassal/bVassalState` の確認用。`iRange` 6、`HandicapType` は貴族、候補は検証用 AI 文明とケルト。指導者は `CIVILIZATION_TEST` に入れてある。
- 確認（参加）: 最初の都市を建てると「～が、～の属国としてゲームに参加」と出て、6 タイル以内に AI が参加する。スコアの一覧では別のチームで、自分の属国として出る。チームの永久同盟にはならない。
- 確認（技術）: 参加した AI の技術は、自分の技術ではなく、その文明の初期技術。
- 確認（属国）: 外交で資源を要求できる。自分の都市の幸福 +1（属国 1 つにつき）。外交顧問に、取り消せない属国の取引が出る。
- 確認（離反）: 20 ターン（`PEACE_TREATY_LENGTH` 10 の 2 倍。ゲーム速度では変わらない）が過ぎても、国力の差だけでは離れない。
- 確認（説明文）: 「AI の補正は貴族」の行が出て、研究コストの行は出ない。
- 確認（オプション）: 「属国なし」で始めると、何も起きない。

## `TRAIT_TEST_PERSONAL_UNION`（検証用志向（同君連合））・`LEADER_TEST_PERSONAL_UNION`（検証用指導者（同君連合））

- 2026-12-24（複製元なし / 検証用指導者（参加する属国））。`PersonalUnion` の確認用。相手は神聖ローマのシャルルマーニュ、`iRange` 7、`iMinRange` 4、`bPlayBoth`・`bShareGold`・`bShareBonuses` は 1。指導者は `CIVILIZATION_TEST` に入れてある。
- 確認（参加）: 最初の都市を建てると「～が、～との同君連合としてゲームに参加」と出て、4～7 タイル離れた所に神聖ローマが現れる。同じチーム。
- 確認（2 つの手番）: 自分のターンを終えると「シャルルマーニュ（神聖ローマ）の手番」と出て、カメラがそこへ動き、開拓者を動かせる。そのターンを終えると、ほかの文明が動いて、次のターンは自分の文明から。都市の生産・研究・社会制度・ユニットの命令・都市画面を、両方の手番で試す。
- 確認（会話）: AI からの会話は自分の文明の画面で開き、神聖ローマの手番には来ない。神聖ローマの手番に AI へ話しかけて取引できる。
- 確認（ポップアップ）: 神聖ローマの都市の生産の選択やイベントは、神聖ローマの手番に出る。
- 確認（セーブ）: それぞれの手番でセーブして読み込み、同じ手番が続く。オートセーブからも続けられる。
- 確認（国庫）: 首都同士を道か川でつなぐとメッセージが出て、ゴールドの表示が 2 つの合計になる。自分の分より高い緊急生産もできる。切ると元に戻る。
- 確認（資源）: つながっている間、相手だけが持つ資源が次の手番から使える。首都の画面の資源の数が、両方で同じ。
- 確認（滅亡）: どちらか一方の都市とユニットをすべて失っても、もう一方で続けられる（ワールドビルダーで消して試す）。
- 確認（ほか）: ホットシートのゲームでは相手を AI が動かす。

## `TRAIT_TEST_CALENDAR`（検証用志向（暦））

- 検証用文明と検証用 AI 文明の文明の志向（2 つ目）。
- 暦による偉人: `PyOnBeginTurn` に `chooseGreatPeopleByCalendar(pPlayer, eTrait, 'TECH_MYSTICISM', 394, 2012, 'TRAIT_TEST_LONG_COUNT')`（神秘主義の後、394 年の周期が終わるたびに偉人を 1 人選んで首都に出す。2026-11-23 に外し、2026-11-26 に `szTechTrait` の確認のため戻した）。
- `bLongCountCalendar` は子の `TRAIT_TEST_LONG_COUNT`（検証用志向（長期暦））に移した（2026-11-26）。神秘主義を得た次のターンの初めにその志向を得て、右上の日付が長期暦になる。
- `UnsettleSpecialists` に検証用学派A・B（定住）（都市画面でクリックするとユニットに戻る。検証用定住偉人などほかの偉人は戻せない）。2026-11-24 に `bUnsettleGreatPeople` 1 から替えた（`bUnsettleGreatPeople` を確かめるときは一時的に戻す）。
- `StackPromotions`: 検証用学派Bと同じタイルにいる白兵戦・騎乗ユニットに検証用随行（`bStackUnitsToo` 1 で学派B 自身にも付く。2026-11-26）、検証用学派Aと同じタイルにいる兵科のあるユニットすべてに検証用随行

## `TRAIT_TEST_TREATY`（検証用志向（条約））・`PROJECT_TEST_TREATY`（検証用プロジェクト（条約））

- 複製元: — / インターネット
- 2026-11-24。
- 検証用文明と検証用 AI 文明の文明の志向（3 つ目）。
- プロジェクトは筆記か乗馬で作れ（`PrereqOrTechs`）、この志向が必要（`PrereqOrTraits`）、コスト 30、チームに 1 回。
- 完成すると優先地域を選ぶ（`chooseTreatyZone`）。
- AI は最初の都市で自動で選ぶ（`PyOnCityFounded` の `pPlayer.isHuman() or chooseTreatyZone(...)`）。
- 毎ターン、優先地域の他文明の都市 1 つにつき金 +1（イベントログに「検証用プロジェクト（条約）より[金]N を取得。」）。
- 他文明が優先地域に都市を建てると、建てた側が 50 ゴールド（ゲーム速度で変わる）・技術 1 つ・その都市に検証用建造物（`BUILDINGCLASS_TEST`）から選ぶ（`offerTreatyTerms`。イベントログに「[検証] PyOnOtherCityFounded: 都市名, offerTreatyTerms True/False」）。
- 人間が建てた側になる確認は、カスタムゲームで AI の枠に検証用 AI 文明を入れ、その優先地域に都市を建てる

## `TRAIT_TEST_LONG_COUNT`（検証用志向（長期暦））

- `bLongCountCalendar` 1 だけ。検証用志向（暦）の `chooseGreatPeopleByCalendar` が、神秘主義を得た後に `szTechTrait` で与える（2026-11-26）。

## `TRAIT_TEST_GREAT_LEAP`（検証用志向（大躍進））

- 検証用社会制度（`CIVIC_TEST`）を採用している間だけ持つ（`FreeTraits`）。
- 工房を固定する（`LockedImprovements`）。
- 施設が変わるたびに「[検証] PyOnImprovementChanged: (x, y) 古い施設 -> 新しい施設, gold 金, hammers 生産」を出す（`PyOnImprovementChanged`）。
- 工房に置き換えたときの金: 大商人の交易任務（交易の利益 5）の 4 分の 1 を町 100%・村 40%・集落 15%・小屋 5% で（通常の速度で 375・150・56・18）。
- 農地を工房に置き換えたときの生産: `scaleBySpeed(30, 'Train')`（通常の速度で 30）を、そのタイルの都市に（`gainImprovementProduction`。都市画面の生産の内訳に「施設の転換により」の行）

## `TRAIT_TEST_OVERLORD`（検証用志向（宗主国））・`LEADER_TEST_COLONY`（検証用指導者（植民地））

- 複製元: 検証用志向（属国）・検証用指導者（属国）（2026-11-28）
- 最初の都市を建てると、検証用 AI 文明が遠く（できれば別の大陸）に参加し、その属国になる（`FoundingOverlord` の `CivilizationType` に `CIVILIZATION_TEST_AI`。`HandicapType` は省略でゲームの難易度）。`iMinAreaPlots` 30: 陸のタイルが 30 以上ある別の大陸を優先する。
- 黄金期の % は省略（100・200・300）。
- `iTributeDemandTurns` 5（標準の速度で 5 ターンに 1 回まで）。
- 指導者は `CIVILIZATION_TEST` の指導者に入れてある
## `TRAIT_TEST_ABILITIES`（検証用志向（能力））

- 2026-12-03。`Abilities` の確認用（複製元なし）。検証用社会制度 `CIVIC_TEST` を採用している間だけ持つ（`FreeTraits`。やめると全部元に戻る）。
- 真偽の 13 個をすべて 1（`bOpenBordersTrading`・`bDefensivePactTrading`・`bPermanentAllianceTrading`・`bVassalStateTrading`・`bMapTrading`・`bTechTrading`・`bGoldTrading`・`bBridgeBuilding`・`bIrrigation`・`bIgnoreIrrigation`・`bWaterWork`・`bExtraWaterSeeFrom`・`bRiverTrade`）。
- `iFeatureProductionModifier` 50、`DomainExtraMoves` に海 +1、`CommerceFlexible` は文化だけ 1。
- 確認: 説明文に各行が出る、外交画面で取引の項目が増える、海の移動力 +1、文化のスライダーを動かせる、森の伐採の生産 +50%、`CIVIC_TEST` をやめると消える。
- 取引の項目は検証用技術（外交）（`TECH_TEST_DIPLOMACY`）が開始時に両文明にあるため、確認の前にコンソールで `import ct`・`ct.untech(0)`・`ct.untech(1)`（両文明から外す）を実行する

## `TRAIT_TEST_CIVIC_RULES`（検証用志向（社会制度の規則））

- 2026-12-03。`CivicRules` の確認用（複製元なし）。検証用社会制度（宗教の規則）`CIVIC_TEST_RELIGION_RULES` を採用している間だけ持つ（`FreeTraits`。やめると消える）。コンソールは使わない。
- 真偽の 5 個をすべて 1（`bNoForeignTrade`・`bNoCorporations`・`bNoForeignCorporations`・`bNoNonStateReligionSpread`・`bStateReligion`）。
- 確認: 志向の説明文に 5 行が出る、外国との交易路が作れなくなる（都市の交易路の一覧）、企業の効果が止まる、国教以外の宗教が広まらなくなる、社会制度自体は国教を許さない（`bStateReligion` 0）のに国教を選べる、別の宗教の社会制度に変えると全部戻る。
- 社会制度 `CIVIC_TEST_RELIGION_RULES` は確認後の 2026-12-12 に削除した（`docs/test-data-other.md` の「削除した検証用社会制度」）。

## `TRAIT_TEST_BUILDING_EFFECTS`（検証用志向（建物の効果））

- 2026-12-03。`BuildingEffects` の確認用（複製元なし）。検証用社会制度 `CIVIC_TEST` を採用している間だけ持つ（`FreeTraits`）。
- `iAnarchyModifier` -50、`iHurryAngerModifier` -50、`iAirUnitCapacity` 4、`iAirlift` 1、`bAllowsNukes` 1、`bNukeImmuneBuildings` 1、`GlobalSeaPlotYieldChanges` は食料 +1・商業 +1。
- 確認: 説明文に各行が出る、無政府期間が半分になる（別の社会制度に変える）、緊急生産の怒りの持続が半分になる、空軍基地のない都市にも空軍ユニットが 4 つ置ける（標準は 4 に足して 8）、空輸が空港のない都市から空港のない都市へできる（1 ターンに 1 ユニット）、核が最初から作れる（技術は必要）、核攻撃を受けても建物が壊れない、海タイルの食料と商業が全都市で +1、`CIVIC_TEST` をやめると消える。

## `TRAIT_TEST_FEATURE_ROUTES`（検証用志向（森の道））

- 2026-12-03。`FeatureEffects/Routes` の確認用（複製元なし）。検証用社会制度（森の道）`CIVIC_TEST_FEATURE_ROUTES` を採用している間だけ持つ（`FreeTraits`。法律の区分）。
- 森とジャングルを `ROUTE_ROAD` として扱う。
- 確認: 領土の森で道の移動力、森の中の資源（鹿など）が道路なしで交易網につながる、領土の外では効かない、`CIVIC_TEST_FEATURE_ROUTES` をやめると戻る。ほかの交易網の確認をするときは採用しない。
- 社会制度 `CIVIC_TEST_FEATURE_ROUTES` は確認後の 2026-12-12 に削除した（`docs/test-data-other.md` の「削除した検証用社会制度」）。

## `TRAIT_TEST_ONE_CITY`（検証用志向（1都市））

- 2026-12-05。`bOneCityChallenge` の確認用（複製元なし）。検証用社会制度（1都市）`CIVIC_TEST_ONE_CITY` を採用している間だけ持つ（`FreeTraits`。労働の区分）。
- 確認: 採用中は開拓者が生産の一覧から消え、残っている開拓者で都市を建設できない、占領した都市が自動で破壊される。やめると戻る。
- 社会制度 `CIVIC_TEST_ONE_CITY` は確認後の 2026-12-12 に削除した（`docs/test-data-other.md` の「削除した検証用社会制度」）。

## `TRAIT_TEST_EXCOMMUNICATION`（検証用志向（破門））

- 2026-12-06。`Excommunication` の確認用（複製元なし）。検証用社会制度（破門）`CIVIC_TEST_EXCOMMUNICATION` を採用している間だけ持つ（`FreeTraits`。労働の区分）。
- `AttitudeThreshold` `ATTITUDE_ANNOYED`。`VoteSources`: 使徒宮殿で常に事務総長、追加の票 20%、決議の間隔 −50%。
- 確認: 検証用 AI 文明（要求の指導者 `LEADER_TEST_DEMANDER`）を相手にし、双方を同じ国教にする。AI へのマウスオーバーに「（破門の判定）」の行が出る。AI の要求に返答すると態度が下がり（`LEADER_TEST` は要求 1 回で −2）、苛立ち以下で赤い「破門の対象」になる。
- 社会制度 `CIVIC_TEST_EXCOMMUNICATION` は確認後の 2026-12-12 に削除し、破門の第 4 段階の確認のため 2026-12-13 に `cf255a6` から戻した（労働の区分のまま）。
- 確認（第 4 段階、2026-12-13）: 破門された AI と、使徒宮殿の投票できる加盟国のあいだで、外交の画面の取引（相互通行・資源・資金・技術）が出せない。戦争中なら和平の取引は結べる。破門された AI の票が使徒宮殿の決議で 0（国連は変わらない）。破門の選択肢にその AI が出ない。都市の不満と態度の説明に「あと ○ ターン」。

## `TRAIT_TEST_NOMAD`（検証用志向（遊牧））・`CIVIC_TEST_NOMAD`（検証用社会制度（遊牧））・`PROJECT_TEST_RELOCATE_*`（検証用移動（北）など 8 個）

- 2026-12-07。`ProjectInfo/RelocateDirection` の確認用（複製元なし / 検証用社会制度（破門） / 検証用プロジェクト（条約））。
- 志向は検証用社会制度（遊牧）を採用している間だけ持つ（`FreeTraits`。労働の区分。ボタンは部族制）。志向自体の効果はない。
- プロジェクトは 8 方向に 1 つずつ。この志向か、検証用 AI 文明の志向 `TRAIT_TEST_AI` が必要（`PrereqOrTraits`。AI の確認用）、技術なし、コスト 10、何度でも作れる。ボタンは開拓者。
- 確認:
  - 移れる方向だけが生産の一覧に出る（海・山岳・他国の領土・ほかの都市から 2 タイル以内の方向は出ない）。
  - マウスオーバーに「都市を北へ 1 タイル移す」、移転先の地形、失われる森・施設が出る。
  - 完成すると都市が移り、人口・蓄積した食料・偉人ポイント・文化・建造物・定住偉人がそのまま残る。
  - 廃墟が残らず、都市名も変わらず、首都なら宮殿も一緒に移る。全プレイヤーへの完成の通知とムービーは出ない。
  - 都市にいたユニットが一緒に移る（内陸へ移ると、船は近くの海へ出る）。国境の中心と働くタイルが新しい位置に移る。
- AI の確認: カスタムゲームで AI の枠に検証用 AI 文明・検証用指導者（普通）`LEADER_TEST_NORMAL` を入れる。AI の都市が、隣のタイルのほうが明らかに良いときに移る。
  - AI は都市を良い場所に建てるので、そのままではまず移らない。ワールドビルダーで AI の都市を悪い場所（川や海の 1 タイル隣など）に置くと確かめやすい。
  - 見えていれば「〜の都市 X が北へ移動しました。」が出る。
  - 同じ都市が行ったり来たりしない。
- 2026-12-08 の分（施設の変化 `Transform`、作業・社会制度・技術の `DisableTraits`）:
  - この志向で、農場・鉱山・製材所の建設が検証用施設（焼畑・露天掘り・皆伐）の建設に置き換わる（`test-data-other.md` の `IMPROVEMENT_TEST_NOMAD_*`。検証用志向も持つときは検証用施設（強化農場）の建設も出る）。
  - 検証用施設（棚田）の建設ができなくなり、検証用社会制度（鎖国）を採用できなくなる（`DisableTraits`）。志向の説明に「作れない施設: 検証用施設（棚田）」「採用できない社会制度: 検証用社会制度（鎖国）」。
  - 確認（変化）: 市民を置いた検証用施設が 3 ターン（標準の速度）で変化し、タイルの説明の「(変化まで N ターン)」が減っていく。
    - 焼畑: 小麦などの上なら資源が消えて都市の資源になる（メッセージ、都市のマウスオーバーの「吸収した資源」）。施設は残り、草原は平原になる。もう 3 ターンで砂漠になり、淡水のない砂漠なら焦畑はなくなる。
    - 露天掘り: 施設がなくなり、丘陵が平地になり、地形も劣化する。資源の上なら吸収する。
    - 皆伐: 森がなくなり、平地が丘陵になり、地形が劣化して、露天掘りに変わる（メッセージ「皆伐が露天掘りに変わりました。」）。続けて働くと 3 ターン後に上の露天掘りと同じになる。
    - 吸収した資源は都市を移動しても残り、セーブとロードの後も残る。都市を占領した側に移る。
  - 確認（禁止）: 鎖国を採用した状態で検証用社会制度（遊牧）を採用すると、次のターンの初めに鎖国が別の経済の社会制度に戻る（無政府なし）。
  - 確認（技術）: 検証用技術（定住）は研究できず、AI が持っていても取引の画面に出ず、諜報の技術の窃盗の対象にもならない。検証用技術（定住の次）は定住なしで研究できる（ほかの文明では定住が前提のまま）。志向の説明に「存在しない技術: 検証用技術（定住）」。

## `TRAIT_TEST_CITY_EFFECTS`（検証用志向（都市の条件））・`TRAIT_TEST_OLD_CITY_TAGS`（検証用志向（都市の旧タグ））

- 2026-12-10。`CityEffects` と、それに読み替える v1.0 の旧タグの確認用（複製元なし）。検証用社会制度（都市の条件）`CIVIC_TEST_CITY_EFFECTS`・（都市の旧タグ）`CIVIC_TEST_OLD_CITY_TAGS` を採用している間だけ持つ（`FreeTraits`。法律の区分なので、どちらか片方）。
- 数値は項目ごとに変えてあり、どの条件の分かを数字で見分けられる。
- `TRAIT_TEST_CITY_EFFECTS`:
  - 条件なし: 兵舎の生産 +22%
  - 首都: 生産 +33%、都市圏の草原 1 タイルにつき食料 +0.5・商業 +1、3 タイル以内にある自分のほかの都市 1 つにつき研究 +2
  - 海に面した都市: 金 +44%
  - 淡水のある都市: 研究 +55%
  - 川沿いの都市: 文化 +66%
  - 首都で、淡水がある（条件 2 つ）: 諜報 +77%
  - 他国の首都だった都市: 兵舎の生産 +88%
- `TRAIT_TEST_OLD_CITY_TAGS`: 中身なし。v1.0 の旧タグ 7 つ（首都の産出・商業・地形、他国の首都だった都市の建物、`NearbyCityCommerce` の `bDoubleInCapital`、`CityFoundedUnits` の `bCoastalOnly`、`ForbiddenCivics`）を確かめる志向だったが、v3 で旧タグを削除したので空にした（2026-12-17）。後ろの志向の番号を変えないために残す（セーブを読めるように）。
- 確認: 検証用 AI 文明・検証用指導者（普通）でプレイする（検証用志向がないので、内訳にほかの検証用の値が混ざらない）。検証用文明でも採用できる。採用の前と後で都市の内訳を比べる。
- 確認（川を掘る）: 運河を掘れるのは検証用文明だけ（`TRAIT_TEST`）。検証用社会制度（都市の条件）を採用し、淡水のない都市の隣に川を掘ると、ターンを終えなくても研究 +55% と文化 +66% が付く。
- 社会制度 `CIVIC_TEST_CITY_EFFECTS`・`CIVIC_TEST_OLD_CITY_TAGS` は確認後の 2026-12-12 に削除した（`docs/test-data-other.md` の「削除した検証用社会制度」）。

## `TRAIT_TEST_CITY_CONDITIONS`（検証用志向（都市の条件の追加））

- 2026-12-10。`CityCondition` に足した 5 つの条件と、`CityFoundedUnits` の `CityCondition` の確認用（複製元なし）。検証用社会制度（都市の条件の追加）`CIVIC_TEST_CITY_CONDITIONS` を採用している間だけ持つ（法律の区分なので、上の 2 つとは同時に採用できない）。
- 全都市: 金・研究・文化・諜報を 10 ずつ（`CommerceChanges`。% の効果を数字で見るためと、失った都市の分が収入に残らないことの確認のため）
- 丘陵の都市: 生産 +15%
- 国教を持つ都市: 金 +25%
- 人口 3 以上の都市: 研究 +35%
- 海外の都市: 文化 +45%
- 占領した都市: 諜報 +65%
- 国教を持ち、人口 3 以上（条件 2 つ）: 兵舎の生産 +75%
- 都市を建てるたびに戦士 1 体、丘陵ならさらに斥候 2 体
- 確認: 上と同じく検証用 AI 文明・検証用指導者（普通）でプレイする（開拓者が 2 体ある中世から始めるとよい）。都市の人口・宗教はワールドビルダーで変えられる。占領は実際に攻め落とす。建てたときのユニットは開拓者で建てて確かめる（ワールドビルダーで置いた都市では出ない）。
- 確認（失った都市）: 財務担当相の「税金」を控えてから、ワールドビルダーで首都でない都市を 1 つ消す。税金が、残った都市の金の合計と合う（都市ごとの端数の切り捨てで、都市の数より小さい差は出る）。修正前は、消した都市の +10 の分が税金に残っていた。
- 社会制度 `CIVIC_TEST_CITY_CONDITIONS` は確認後の 2026-12-12 に削除した（`docs/test-data-other.md` の「削除した検証用社会制度」）。

## `TRAIT_TEST_MORE_CITY_EFFECTS`（検証用志向（都市の効果の追加））

- 2026-12-10。`CityEffect` に足した 8 つの効果の確認用（複製元なし）。検証用社会制度（都市の効果の追加）`CIVIC_TEST_MORE_CITY_EFFECTS` を採用している間だけ持つ（法律の区分なので、上の 3 つとは同時に採用できない）。
- 全都市: 幸福 +4、人口 1 につき研究 +0.75
- 首都: 衛生 +5、無償の専門家 +2、交易路 +3、生産 +6、人口 1 につき食料 +0.5・商業 +1
- 人口 3 以上の都市: 幸福 -7、衛生 -9、無償の専門家 -1、文化 +8
- 合計した値（内訳に出る数）:

| | 首都（人口 2 以下） | 首都（人口 3 以上） | ほかの都市（人口 2 以下） | ほかの都市（人口 3 以上） |
|---|---|---|---|---|
| 都市の条件の幸福・不満 | 幸福 +4 | 不満 +3 | 幸福 +4 | 不満 +3 |
| 都市の条件の衛生・不衛生 | 衛生 +5 | 不衛生 +4 | なし | 不衛生 +9 |
| 無償の専門家 | 2 人 | 1 人 | なし | なし（マイナスにならない） |
| 文化（固定値） | なし | +8 | なし | +8 |

- 人口 1 につきの値は、人口 3 の首都で食料 +1（1.5 を切り捨て）・商業 +3・研究 +2.25。
- 確認: 上と同じく検証用 AI 文明・検証用指導者（普通）でプレイし、採用の前と後で都市の内訳を比べる。人口はワールドビルダーで変えられる。交易路の数を見るには、首都と道路などでつながった自分の都市が 5 つほど要る（ワールドビルダーで置く）。
- 社会制度 `CIVIC_TEST_MORE_CITY_EFFECTS` は確認後の 2026-12-12 に削除した（`docs/test-data-other.md` の「削除した検証用社会制度」）。

## `TRAIT_TEST_FIELD_FORT`（検証用志向（築城））・`TRAIT_TEST_MARCH`（検証用志向（行軍））

- 2026-12-10。昇進の `Construction`、施設の `bEnemyTerritory`、志向の `iLandMovesChange`・`iSeaMovesChange` の確認用（複製元なし）。検証用社会制度（築城）`CIVIC_TEST_FIELD_FORT` を採用している間だけ持つ（法律の区分）。
- 白兵のユニットに `PROMOTION_TEST_CONSTRUCTION`（道路と検証用の陣城を造れる、作業速度 +150）。生成のときに付くので、採用の前からいるユニットには付かない。
- 戦争が始まると（`PyOnWarDeclared`。宣戦した側でもされた側でも）、4 ターン（黄金期の長さの補正）`TRAIT_TEST_MARCH` を持つ: 陸上ユニットの移動力 +2、艦船 +3。メッセージにターン数を出す。
- 確認: 検証用 AI 文明・検証用指導者（普通）で、検証用社会制度（築城）を採用してから、ワールドビルダーで自国と敵の領土に戦士などを置く。
- 社会制度 `CIVIC_TEST_FIELD_FORT` は確認後の 2026-12-12 に削除した（`docs/test-data-other.md` の「削除した検証用社会制度」）。

## `TRAIT_TEST_AQUEDUCT`（検証用志向（長い水道））

- 2026-12-10。`Water/LongAqueduct` の確認用（複製元なし）。検証用社会制度（長い水道）`CIVIC_TEST_AQUEDUCT` を採用している間だけ持つ（法律の区分）。
- 水道橋（`BUILDINGCLASS_AQUEDUCT`）、距離 4、淡水あり、距離 1 タイルにつき衛生 +1、水道が通るタイルと水源のタイルに商業 +1。
- 確認: 検証用 AI 文明・検証用指導者（普通）でプレイし、採用の前と後で、水道橋のある都市の絵・衛生の内訳・タイルの産出を比べる。開拓者を選ぶとレンズが出る。
- 社会制度 `CIVIC_TEST_AQUEDUCT` は確認後の 2026-12-12 に削除した（`docs/test-data-other.md` の「削除した検証用社会制度」）。

## `TRAIT_TEST_TECH_GAP`（検証用志向（技術の差））

- 2026-12-11。`ConditionalCombat/TechGap` の確認用（複製元なし）。検証用社会制度（技術の差）`CIVIC_TEST_TECH_GAP` を採用している間だけ持つ（法律の区分）。
- 白兵のユニットに `PROMOTION_TEST_TECH_GAP`（技術 1 個の差につき +4%、最大 +40%）、弓兵に `PROMOTION_TEST_TECH_GAP_COST`（平均的な技術 1 個分の費用の差につき +6%、上限なし）。生成のときに付くので、採用の前からいるユニットには付かない。
- 平均的な技術 1 個の費用は、基本の XML で約 2340（全技術 96 個の合計 225000。検証用の技術を含む）。全部の差は平均的な技術約 96 個分なので、費用のほうの値は大きく出る。
- 確認: 検証用 AI 文明・検証用指導者（普通）でプレイし、検証用社会制度（技術の差）を採用してから、ワールドビルダーで白兵と弓兵を作る。
  - 相手（他の文明・蛮族）の技術をワールドビルダーで増やし、戦闘の勝率の内訳「技術の差: +N%」を見る。白兵は技術 1 個の差ごとに +4% で、10 個の差から +40% で止まる。
  - 自国のほうが進んでいるとき、同じ技術のときは内訳の行が出ない。
  - 昇進の説明に「技術が相手より遅れているとき、遅れている技術 1 個につき +4%」（2026-12-22 に文を直した）と「最大 +40%」が出る。
- 社会制度 `CIVIC_TEST_TECH_GAP` は確認後の 2026-12-12 に削除した（`docs/test-data-other.md` の「削除した検証用社会制度」）。

## `TRAIT_TEST_SPACE`（検証用志向（宇宙船））

- 2026-12-11。`BuildingEffects/iGlobalSpaceProductionModifier` と `Spaceship` の確認用（複製元なし）。検証用社会制度（宇宙船）`CIVIC_TEST_SPACE` を採用している間だけ持つ（法律の区分）。
- 宇宙船の部品の生産 +100%（全都市）、到着までのターン数 -50%、成功率 +40。
- 早く確かめるため、毎ターンの始めに首都へ生産力 3000 を足す（`PyOnBeginTurn`。作っているものがあれば足りるだけ進む）。
- 確認: 検証用 AI 文明・検証用指導者（普通）でプレイし、ワールドビルダーで技術（ロケット工学・光ファイバー・生態学・遺伝学・人工衛星・核融合・複合素材・超伝導）を与える。宇宙開発の勝利条件が有効なこと。
  - 志向の説明文に「宇宙船の部品の生産 +100%（全都市）」「宇宙船が到達するまでの期間 -50%」「宇宙船の成功率 +40%」の 3 行が出る。
  - 採用の前と後で、都市の生産の内訳に出る宇宙船の補正を比べる（アポロ計画のあとの宇宙船の部品。+100%）。
  - 首都の生産力のおかげで、毎ターン 1 つずつ部品が完成する（アポロ計画 → コックピット・生命維持装置・冬眠室・ドッキングベイ・エンジン 1 個・ケーシング 1 個・スラスター 1 個）。
  - 打ち上げの確認画面の到着予定日が、採用の前と後で変わる（部品が足りないぶんの遅れ込みで、採用の後はおよそ半分）。宇宙船の画面の成功率は、ケーシング 1 個だけで 20%、採用すると 60%。
  - 採用を外した状態で打ち上げ、到着までのターン数が打ち上げのときの値のままであることも確かめられる。
- 社会制度 `CIVIC_TEST_SPACE` は確認後の 2026-12-12 に削除した（`docs/test-data-other.md` の「削除した検証用社会制度」）。

## `TRAIT_TEST_UPGRADE`（検証用志向（アップグレード））

- 2026-12-12。`bUpgradeKeepMoves`・`bUpgradeWithoutMoves` の確認用（複製元なし）。検証用社会制度（アップグレード）`CIVIC_TEST_UPGRADE` を採用している間だけ持つ（法律の区分）。
- アップグレードしても移動力が残る。移動力を使い切ったユニットもアップグレードできる。
- 確認: 検証用 AI 文明・検証用指導者（普通）でプレイし、検証用社会制度（アップグレード）を採用する。ワールドビルダーで資金と技術（青銅器・機械・官僚制）を与え、戦士と斧兵を作る。
  - 志向の説明文に「アップグレードしても移動力が残る」「移動力を使い切ったユニットもアップグレードできる」の 2 行が出る。
  - 動いていない戦士をアップグレードすると、移動力が残り、そのまま動ける。同じターンにもう 1 段アップグレードできる。
  - 移動力を使い切った斧兵にアップグレードのボタンが出て、アップグレードできる。
  - 採用を外すと本体どおり（アップグレードで移動力を使い切る、使い切ったユニットはアップグレードできない）。
- 社会制度 `CIVIC_TEST_UPGRADE` は確認後の 2026-12-12 に削除した（`docs/test-data-other.md` の「削除した検証用社会制度」）。

## `TRAIT_TEST_BARBARIAN_PACT`（検証用志向（蛮族同盟））・`TRAIT_TEST_BARBARIAN_PEACE`（検証用志向（蛮族の平和））

- 2026-12-12。`Barbarian/bPermanentAlliance`・`bNoAIBonus`・`bNoCityFlip`・`bHeal`・`bHandOverCities`・`bCityView`・`bUnitsJoin`・`iGatherRange`（8）・`bShareMilitaryTech`・`bTrade`・`bUseBonuses`・`bSpawnInSight` の確認用（複製元なし。`bAlly`・`bVision` も持つ）。検証用社会制度（蛮族同盟）`CIVIC_TEST_BARBARIAN_PACT` を採用している間だけ持つ（法律の区分）。
- 毎ターンの始めに、蛮族の都市 1 つにつき金 7 を得る（`PyOnBeginTurn` の `barbarianTribute`。説明文は `Help` の 1 行）。
  - 段階 1 の確認で使った表示（`testBarbarianPact`: 宣戦できるか・蛮族の戦闘力・反乱の確率）は、2026-12-12 に蛮族同盟から外した（蛮族の平和には残る）。下の項目の 200 / 160 などはその表示の値。
- 確認: 検証用 AI 文明・検証用指導者（普通）でプレイし、ワールドビルダーで蛮族の戦士を自分のユニットの隣に置き、蛮族の都市を 1 つ作る。
  - 比較のために、同じ区分の検証用社会制度（蛮族の平和）`CIVIC_TEST_BARBARIAN_PEACE` がある。`TRAIT_TEST_BARBARIAN_PEACE`（`bAlly`・`bVision` と同じ表示だけ）を得る。2 つを切り替えて比べる。
  - 志向の説明文: 蛮族同盟は、同盟・視界・永久同盟・AI の補正・寝返り・回復・引き渡し・閲覧・帰順・寄ってくる距離・軍事技術・交易・資源・出現の 14 行と、貢納の 1 行。蛮族の平和は、同盟・視界の 2 行。
- 引き渡しと閲覧の確認（蛮族同盟を採用）:
  - AI に宣戦し、人口 2 以上になったことのある都市を占領する（ワールドビルダーで強いユニットを隣に置く）。ポップアップに「蛮族に引き渡す」が出る。
  - 選ぶと、都市が蛮族の都市になり、守備の蛮族が置かれ、メッセージが出る。自分のユニットは残る。
  - その蛮族の都市をダブルクリックすると、都市の画面が開く。生産の変更や専門家の操作はできない。
  - 蛮族の平和に切り替えると、蛮族の都市の画面は開かず、占領のポップアップに「蛮族に引き渡す」も出ない。
- 帰順の確認（蛮族同盟を採用）:
  - ワールドビルダーで自分の領土に蛮族の戦士を置いてターンを終える。次のターンの始めに自分の戦士になり、メッセージが出る。
  - 自分の都市から 6 マスほど（領土の外で、蛮族の都市や敵の近くでない場所）に蛮族の戦士を置いてターンを進める。都市に向かって歩いてきて、領土に入ると配下になる。
  - 蛮族の平和に切り替えると、領土に置いた蛮族は蛮族のままで、寄ってもこない。
  - 宣戦: 蛮族同盟は 0 で、自分のユニットを蛮族の戦士のタイルへ動かそうとしても宣戦の確認が出ない。蛮族の平和は 1 で、確認が出る。
  - 蛮族の戦士の戦闘力（AI の戦士に攻撃されたとき）: 蛮族同盟は 200、蛮族の平和は 160（基本はどちらも 200）。
  - 蛮族の都市の反乱の確率: 蛮族同盟は 0、蛮族の平和は 10。
  - 回復: ワールドビルダーで自分の戦士の耐久を半分にして蛮族の領土に置き、1 ターン待つ。蛮族同盟は +15%（強さ 1.0 → 1.3）、蛮族の平和は +10%（1.0 → 1.2）。
- 社会制度 `CIVIC_TEST_BARBARIAN_PEACE` は確認後の 2026-12-12 に削除した（`docs/test-data-other.md` の「削除した検証用社会制度」）。
- 連携の確認（蛮族同盟を採用）:
  - 貢納: 蛮族の都市があると、ターンの始めに「蛮族の都市からの貢納」と資金（都市の数 × 7）が出る。
  - 軍事技術: ワールドビルダーで自分に鉄器などを与えてターンを終える。「蛮族が鉄器を覚えました」と出る（蛮族が持っていない軍事技術がまとめて出る）。
  - 交易: ワールドビルダーで首都から蛮族の都市まで道を引く（同じ川でもよい）。次のターンに、首都の都市画面の交易路に蛮族の都市が出る。重商主義にすると、次のターンに消える。
  - 資源: 蛮族の都市の隣（蛮族の領土）に、改善なしで鉄などを置く（使う技術を持っていること）。次のターンに首都の資源に出る。道を消すと、次のターンに消える。
  - 出現: 蛮族は、全文明の都市の数が文明の数の 1.5 倍以上になるまで現れない（それまでは動物だけ）。そのあと、ワールドビルダーで蛮族のユニットを消し、自分の周りに戦士を散らして視界を広げ、数ターン進める。視界の中（自分の領土の中や戦士の隣）にも蛮族が現れる。領土の中に現れたものは、次の自分のターンの始めに配下になる。

## `TRAIT_TEST_UNIT_UPKEEP`（検証用志向（維持費））

- 2026-12-12。`iUnitUpkeepModifier`（-50）・`iUnitSupplyModifier`（-100）の確認用（複製元なし）。検証用社会制度（維持費）`CIVIC_TEST_UNIT_UPKEEP` を採用している間だけ持つ（法律の区分）。
- 確認: 検証用 AI 文明・検証用指導者（普通）でプレイし、ワールドビルダーで戦士を多めに置いて（国外にも数体）、財務の画面のユニット費と補給費を採用の前後で比べる（ユニット費は半分、補給費は 0 になる）。

## `TRAIT_TEST_EVENT_TEXTS`（検証用志向（イベントの文言））

- 2026-12-12（ハールーン・アッ＝ラシードの案）。`Events/iChancePercent`（400）・`IgnoreButton`・`IgnoreMessages`（2 つ）の確認用（複製元なし）。確かめやすいように `bIgnore`（1）・`iChanceChange`（9）・`bNoFirstDelay`（1）も書いた。検証用社会制度（イベントの文言）`CIVIC_TEST_EVENT_TEXTS` で配っていたが、確認後の 2026-12-12 にその社会制度を削除した（`bedd1c6` から戻せる）。
- 発生率: 古代は (1 + 9) × 5 = 50%。だいたい 2 ターンに 1 回イベントが来る。
- 確認: 検証用 AI 文明・検証用指導者（普通）でプレイし、1 ターン目にこの社会制度を採用する。
  - 志向の説明に「毎ターンのランダムイベントの発生率に 9% を足す」と「毎ターンのランダムイベントの発生率 +400%」が出る。
  - イベントの画面の最後の選択肢が「[検証] 無視の選択肢の文言（何も起きない）」（黄色）になる。
  - それを選ぶと、何も起きずに「[検証] イベントを無視した後の文言 1」か「… 2」の小さな画面が出る。何度か無視すると両方出る。
  - 社会制度を戻すと、イベントがほとんど来なくなる（古代は 1%）。

## `TRAIT_TEST_STORY_EVENTS`（検証用志向（連続イベント））

- 2026-12-12（ハールーン・アッ＝ラシードの物語のイベントのため）。トリガーの `bNoIgnore`、`Events/bAvoidBad`、連続イベント（つなぎ・`canDoUnchosen`・`createBarbarianUnits`）の確認用（複製元なし）。検証用社会制度（連続イベント）`CIVIC_TEST_STORY_EVENTS` で配る。
- `Events`: `bIgnore` 1（無視の選択肢がふつうのイベントには出て、連続イベントには出ないことを見る）、`bAvoidBad` 1、`iChanceChange` 30、`bNoFirstDelay` 1。
- 使うイベント: 検証用の連続イベントと検証用の悪いイベント（`docs/test-data-other.md`）。
- 確認: 検証用 AI 文明・検証用指導者（普通）でプレイし、1 ターン目にこの社会制度を採用する。
  - 志向の説明に「悪いランダムイベントが起きにくい（蛮族の来襲は防げない）」が出る。
  - 数ターンのうちに「[検証] 連続イベントの 1 段目」が出る。「このイベントを無視する」の選択肢がない。
  - 選んでから 3 ターン後に 2 段目が出る。1 段目で選んだ願いが灰色で選べない。資金は +2x。
  - さらに 3 ターン後に 3 段目が出る。残りの願いだけが選べる。選ぶと資金 +3x、都市の近くに蛮族の戦士 2 体と「[検証] applyTestChainThieves: 蛮族のユニット 2 体」。
  - 「[検証] 悪いイベント」は最後まで出ない。ほかの BtS のイベントは来て、その画面には「このイベントを無視する」が出る。

## `TRAIT_TEST_UNKNOWN_TECH`（検証用志向（未知の技術））

- 2026-12-13（ケネディの「ニューフロンティア」のため）。`KnownTechCost/iUnknownModifier` の確認用（複製元なし）。検証用社会制度（未知の技術）`CIVIC_TEST_UNKNOWN_TECH` を採用している間だけ持つ（法律の区分）。
- 出会った文明がまだ誰も持っていない技術の研究費 -30%（ケネディの -15% と違う値）。
- 確認: 検証用 AI 文明・検証用指導者（普通）でプレイする。
  - 志向の説明に「既知の文明がまだ誰も持っていない技術の研究費 -30%」が出る。
  - 誰とも出会う前に、技術の画面で研究費（例: 陶器）を見てから、この社会制度を採用する。研究費が 7 割になる（すべての技術）。
  - ワールドビルダーで AI に陶器を与える。出会う前なので、陶器の研究費は 7 割のまま。
  - 自分の戦士を AI の都市の近くに置いて出会う。陶器（AI が持っている）は元の研究費に戻り、AI が持っていない技術は 7 割のまま。
  - 採用を外すと、すべて元の研究費に戻る。

## `TRAIT_TEST_SHIPWRECK`（検証用志向（漂着））

- 2026-12-13（ヴァイキングの漂着のため）。`PromotionInfo/Shipwreck` の確認用（複製元なし）。検証用社会制度（漂着）`CIVIC_TEST_SHIPWRECK` を採用している間だけ持つ（法律の区分）。
- 全部の船（兵科のある船と作業船）に `PROMOTION_TEST_SHIPWRECK`（2 タイル以内、体力 50%、外洋では死ぬ。ヴァイキングの 3 タイル・無傷と違う値）を配る。生成のときに付くので、採用の前からいる船には付かない。
- 確認: 検証用文明でプレイし、この社会制度を採用してから、ワールドビルダーで船とユニットを置く。
  - 志向の説明に昇進の名前が出る。船の昇進の説明に「船が沈むと、乗っているユニットが 2 タイル以内の陸に漂着する（航空機は都市に移る）」「（外洋の地形の名前）で沈んだときは漂着しない」「漂着したユニットの体力は今の 50% になる」が出る。
  - 海沿いの都市にガレー船と戦士・労働者を置き、2 体を乗せて、陸の隣の近海へ出す。船を解散する。2 体が一番近い陸に移り、戦士の体力が半分になり、このターンは動けない。「ガレー船が沈み、乗っていたユニット 2 体が漂着しました」が出て、矢印が漂着したタイルを示す。
  - 2 体を乗せたガレー船を都市の中で解散する。2 体は都市に残る（船から降りるだけ）。
  - 外洋に出られる船（キャラベル船など）に乗せて外洋のタイルで解散する。乗っていたユニットは死に、メッセージは出ない。
  - 戦争中の相手の船の隣で、乗せたガレー船で攻撃して負ける。乗っていたユニットが漂着する（自分のターンなので動けない）。
  - 採用を外してから作った船には昇進が付かず、解散すると乗っていたユニットは BtS どおり死ぬ。

## `TRAIT_TEST_LEND_LEASE_RULES`（検証用志向（レンドリースの条件））

- 2026-12-13（ルーズベルトのレンドリースの条件のため）。`LendLease/bOpenBordersOnly`・`bMilitaryOnly` の確認用（複製元なし）。検証用社会制度（レンドリースの条件）`CIVIC_TEST_LEND_LEASE_RULES` を採用している間だけ持つ（法律の区分）。
- 2 つのフラグだけを持つ。レンドリースのボタンと研究・金・態度は `TRAIT_TEST` の `LendLease`（50%・25%・+1）のまま。
- 確認: 検証用文明でプレイし、ほかの文明と 2 つ以上出会う。1 つとは外交で相互通行条約を結び、もう 1 つとは結ばない。この社会制度を採用する。
  - 志向の説明に「相互通行条約を結んだ文明にだけ送れる（チームメイトと自分の属国には条約なしで送れる）」「軍事ユニットだけを送れる」が出る。
  - 自国の都市で戦士と労働者を選び、レンドリースを押す。条約を結んだ文明のボタンに「2 体中 1 体」が出る。条約のない文明は灰色の文字で「相互通行条約を結んでいない」と並ぶ。
  - 条約を結んだ文明に送る。戦士だけが相手の首都に移り、労働者は元の都市に残る。
  - 労働者だけを選ぶと、レンドリースのボタンが押せない（送れる文明がない）。
  - 作業船は BtS で軍事ユニットの扱いなので、条約を結んだ文明（首都が沿岸）に送れる。
  - 採用を外すと、条約のない文明にも、労働者も送れる（今までの動き）。
  - 属国・チームメイトは用意できたときだけ確かめる（条約なしでもボタンが出る）。

## `TRAIT_TEST_IGNORE_TECH_PREREQS`（検証用志向（前提技術なし））

- 2026-12-13（フリードリヒ2世の「世界の驚異」のため）。`IgnoreTechPrereqs/iEras` の確認用（複製元なし）。検証用社会制度（前提技術なし）`CIVIC_TEST_IGNORE_TECH_PREREQS` を採用している間だけ持つ（法律の区分）。
- `iEras` 2（フリードリヒ2世の 1 と違う値）: 今の時代から 2 つ先の時代までの技術を、前提なしで研究できる。
- 確認: 検証用文明で、古代から始めてこの社会制度を採用する。
  - 志向の説明に「前提技術がなくても、今の時代の 2 つ先の時代までの技術を研究できる」が出る。
  - 技術の画面で、古典・中世の技術を前提なしで選べる。選ぶと、前提を予約に入れずにその技術だけを研究する。ルネサンスより先の技術を選ぶと、前提（古典・中世のものは、そのさらに前提を飛ばして）が予約に入る。
  - 中世の技術を 1 つ得ると今の時代が中世になり、ルネサンス・産業の技術も前提なしで選べる（時代のはしご）。
  - ワールドビルダーで大科学者を置いて技術を発見すると、前提のない先の技術が選ばれることがある。
  - AI から技術をもらう取引では、前提のない技術は一覧に出ない（受け取れない）。
  - 採用を外すと、前提が要る今までの動きに戻る。

## `TRAIT_TEST_TECH_SECRET`（検証用志向（秘伝の技術））・`CIVIC_TEST_TECH_SECRET`（検証用社会制度（秘伝の技術））

- 2026-12-23（複製元なし / 検証用社会制度（維持費））。`IgnoreTechPrereqs/Techs` と `RivalTechCosts` の確認用。
- 人間は、社会制度（労働の区分）を採用している間だけ持つ。AI では、検証用指導者（普通）`LEADER_TEST_NORMAL` がはじめから持つ。
- 値: `Techs` は羅針盤と哲学。`RivalTechCosts` は羅針盤 +150%、畜産 +40%。
- `IgnoreTechPrereqs/Techs`（人間が社会制度を採用）:
  - 技術の画面で、古代から羅針盤と哲学を選べる。前提は予約に入らない。ほかの先の技術は、今までどおり前提が予約に入る。
  - ワールドビルダーで AI に羅針盤とアルファベットを渡すと、前提がなくても、AI から羅針盤をもらう取引ができる。
  - 採用を外すと、前提が要る今までの動きに戻る。
- `RivalTechCosts`（AI の枠に検証用 AI 文明と検証用指導者（普通））:
  - 出会う前から、技術の画面の羅針盤のマウスオーバーに「研究費 +150%（未知の文明がこの技術を得るまで）」。出会うと文明の名前になる。研究費の数字も 2.5 倍。
  - 畜産は +40%。AI が畜産を得ると、行が消えて元の研究費に戻る。
  - ワールドビルダーで AI に羅針盤を渡すか、AI を滅ぼしても、行が消えて元に戻る。
  - 人間がこの社会制度を採用しても、自分の研究費は変わらない（AI の分の割り増しはそのまま）。

## `TRAIT_TEST_LABYRINTH`（検証用志向（迷宮））

- 検証用社会制度 `CIVIC_TEST_LABYRINTH` は、動作確認の後に削除した（2026-12-26）。志向は残すので、下の社会制度を使う手順は、同じように `FreeTraits` で志向を与える社会制度を作れば再現できる。
- 2026-12-13（ミノア文明の案）。共通関数 `raiseLabyrinth` の確認用（複製元なし）。
- `PyOnWarDeclared`: `raiseLabyrinth(pPlayer, bAggressor, 25, 6)`（内側の辺の 25% を開ける、外周の 6 本に 1 本が門）と、ログ（`[検証] PyOnWarDeclared: チーム名, bAggressor, labyrinth`）。`Help` に手書きの説明。
- 確認: （シナリオ `Claude_Test_Labyrinth` は削除した。以下はその内容と手順）壁は標準では橙の線、配置先の ini を `ModularLoading = 1` にしてキャッシュを消すと万里の長城の絵になる（2026-12-16、`docs/manual/ja/labyrinth-walls.md`）。AI の国土に、農場・小屋・鉱山（丘陵、鉄の上を含む）、改良済みの資源（小麦の農場・牛と羊の牧草地）、改良していない資源（豚・トウモロコシ）がある（壁と施設の絵が両方出るか、改良済みの資源で施設の絵だけが壁に替わるかを見る）。検証用 AI 文明（`LEADER_TEST_NORMAL`）がこの社会制度を採用し、山脈の西と東に 1 都市ずつ持つ。プレイヤーは中国で、沿岸の都市にガレー船と斧兵、両国の間の陸にユニットの束がある。
  - 外交画面で AI に宣戦する。「（文明名）の国土が迷宮になりました」が出て、AI の国土のタイルの辺に線が引かれる。
  - 国境の門（外周で線のない辺）からだけ国土に入れる。壁のある辺をまたぐ移動・攻撃はできず、経路の表示は壁を回り込む。斜めでも壁の線を越えられない。
  - 山脈の東の都市には陸から行けず、ガレー船で海側の門から上陸できる。湖の周りにも壁がある。
  - 都市を占領すると、占領した都市の周りのタイルは壁がなくなる。AI と和平すると壁がすべて消える。
  - 戦争中に AI がこの社会制度をやめても壁は残る（壁は志向に依存しない）。

## `LEADER_TEST_NORMAL`（検証用指導者（普通））

- 複製元: ガンジー
- 2026-12-07。性格はガンジーのまま（平和的）。指導者の志向は `TRAIT_TEST_TECH_SECRET` だけ（2026-12-23。それまではなし）。
- 検証用 AI 文明の指導者に入れてある。要求の指導者（`LEADER_TEST_DEMANDER`）が毎ターン接触して邪魔になる確認（都市の移動の AI など）で、AI の枠に指定する。
- 好き嫌い（2026-12-23。`docs/tags/building-civ.md`）:
  - 嫌いな社会制度: 検証用社会制度（維持費）`CIVIC_TEST_UNIT_UPKEEP`（態度 -3、価値 0%）
  - 嫌いな宗教: 仏教（態度 -4、価値 25%）
  - 嫌いな資源: 小麦（態度 -5、価値 50%）。好きな資源: トウモロコシ（態度 +6、価値 200%）
- `Agendas`（2026-12-31）: 解放した都市 1 つごとに態度 +2（最大 +3）、占領している都市 1 つごとに -3（最大 -4）。`LiberateAttitudeThreshold` は `ATTITUDE_PLEASED`。
- 確認（AI の枠に検証用 AI 文明とこの指導者。人間は検証用文明。出会ってから）:
  - ペディアの指導者のページの、志向の下に「好き嫌い（AI が操作するとき）」と 6 行。
  - 人間が検証用社会制度（維持費）を採用すると、この AI の態度の内訳に「-3: 嫌いな社会制度（検証用社会制度（維持費））を採用している」。やめると消える。
  - ワールドビルダーで、人間の首都のタイルに小麦を置く（検証用文明は農業を持つので、首都がすぐに使える）と「-5: 嫌いな資源（小麦）を持っている」。トウモロコシに替えると「+6: 好きな資源（トウモロコシ）を持っている」。
  - 仏教を人間の国教にすると「-4: 嫌いな宗教（仏教）を国教にしている」。AI の国教も仏教なら出ない。
  - 価値はチートで見る: AI の領土の、都市でないタイルに Ctrl を押しながらマウスを乗せると、社会制度の評価値の一覧が出る。検証用社会制度（維持費）は 0 以下（指導者を替えると正の値）。

## `TRAIT_TEST_CIVILIAN`（検証用志向（市民））・`CIVIC_TEST_CIVILIAN`（検証用社会制度（市民））

- 2026-12-23（複製元なし / 検証用社会制度（維持費））。v3 で足した、都市の人と仕事に関するタグの確認用。
- 社会制度（法律の区分）を採用している間だけ、この志向を持つ。`TRAIT_TEST` か `TRAIT_TEST_AI` があれば採用できる。
- `iNonMilitaryProductionModifier` 44:
  - 労働者を生産中に、生産のバーのマウスオーバーの内訳に「軍事以外のユニット建設のために +44%」。スパイ・宣教師でも出る。
  - 戦士・斥候・作業船では出ない。
- `ImprovementSpecialistThresholds`: 農場 3 か所ごと、鉱山 2 か所ごと:
  - ワールドビルダーで都市圏に農場を 3 つ置くと、都市画面の専門家が 1 人増える（市民は減らない）。2 つに減らすと消える。
  - 鉱山 2 つでさらに +1、4 つで +2。
  - 都市圏の外の農場や、ほかの都市が使うタイルの農場は数えない。
- `SpecialistGreatPeoplePoints`: 大科学者（定住）→ 大科学者 5、大軍事教官 → 大将軍 7、普通の技術者 → 大技術者 2:
  - 大科学者を定住させる → 都市画面の偉人のバーが動き始め、基本の値が +5。2 人目で +10。確率の一覧に大科学者。
  - 大将軍を軍事教官にすると +7（確率の一覧に大将軍）。
  - 技術者を 1 人置くと +5（BtS の 3 + 志向の 2）。
  - 定住した大科学者のアイコンのマウスオーバーに「大科学者の偉人ポイント+5（検証用志向（市民））」。
  - 社会制度をやめると、定住した大科学者の分（1 人につき 5）が消える。もう一度採用すると戻る。
  - 首都のほかに都市を取った・失ったときも、専門家の数 × 値になっている。

## `TRAIT_TEST_DEBT`（検証用志向（借金））・`CIVIC_TEST_DEBT`（検証用社会制度（借金））

- 2026-12-26: 確認が終わったので社会制度は削除した（志向は残す。`docs/test-data-other.md`）。下の確認の手順は記録として残す。
- 2026-12-23（複製元なし / 検証用社会制度（維持費））。`iDebtTurns` の確認用。
- 社会制度（経済の区分）を採用している間だけ、この志向を持つ。`TRAIT_TEST` か `TRAIT_TEST_AI` があれば採用できる。
- 値: `iDebtTurns` 3。すぐ赤字になるように `iBaseFreeUnits` -30（ユニット 30 体分の維持費が増える）。
- 確認:
  - 財務担当相の国庫の行に「（借金の限度額: N）」。N は、経費のうちユニット費・ユニット補給費・都市の維持・社会制度の維持管理費・インフレの合計 × 3。
  - 研究 100% のままターンを進める → 国庫がマイナスになり、左上に赤で「-20/-65」のように出る。ストライキの表示は出ない。
  - 限度額に届くと、金の割合が自動で上がる。金 100% でも赤字なら、国庫は -N で止まり「ストライキ」が出て、次のターンからユニットが解散する。
  - マイナスの間は、金の緊急生産・アップグレード・取引で金を渡すことができない。奴隷制の人口の緊急生産はできる。
  - 黒字にすると、借金が毎ターン減る。
  - マイナスのまま社会制度をやめる → 国庫はマイナスのまま（0 に戻らない）、「/-65」の表示が消える。黒字なら減っていき、赤字なら金の割合が自動で上がる。
  - マイナスのままセーブしてロードしても、同じように続く。

## `TRAIT_TEST_WAR_DIPLOMACY`（検証用志向（開戦の外交））・`CIVIC_TEST_WAR_DIPLOMACY`（検証用社会制度（開戦の外交））

- 2026-12-24（複製元なし / 検証用社会制度（借金））。`iNonAggressionTurns` と `ProvokeWar` の確認用。
- 社会制度（宗教の区分）を採用している間だけ、この志向を持つ。`TRAIT_TEST` か `TRAIT_TEST_AI` があれば採用できる。
- 値: `iNonAggressionTurns` 7。`ProvokeWar` は選択肢「検証用の電報を送る。（相手から開戦）」と、メッセージ「（プレイヤー）が検証用の電報を送り、（相手）が宣戦を布告しました！」。
- 確認（条約）:
  - 出会ったばかりの AI との取引の画面に、見出し「条約」と「相互不可侵条約（7 ターン）」が出る（標準の速度）。クリックすると両方の側に置かれる。マウスオーバーに説明。
  - 結ぶと、メッセージ「〜と〜が相互不可侵条約を結びました（7 ターン）」。「現在の取引」に出て、破棄できない。
  - 指導者名のマウスオーバーに「宣戦布告はできません」と「相互不可侵条約: あと 7 ターン」。会話に「（開戦）」と「検証用の電報を送る」が出ない。
  - 7 ターンで消え、もう一度結べる。資源と一緒に取引したときは、条約が消えても資源の取引は続く。
  - 不満の AI は断る（こちらの軍事力が上なら受ける）。激怒の AI と戦争中の相手には出ない・断られる。
  - セーブしてロードしても、残りのターン数が同じ。
- 確認（挑発）:
  - 条約のない AI に「話題を変えよう...」→「検証用の電報を送る。（相手から開戦）」。AI が怒って宣戦の台詞を言い、メッセージが出て、戦争になる。宣戦したのは相手（態度の説明、防衛協定の相手の参戦で分かる）。
  - 講和した直後（和平条約の 10 ターン）は、選択肢が出ない。
  - 属国の AI との会話には出ない。

## `TRAIT_TEST_FRESH_WATER`（検証用志向（淡水））・`CIVIC_TEST_FRESH_WATER`（検証用社会制度（淡水））

- 2026-12-24（複製元なし / 検証用社会制度（開戦の外交））。`CityEffects` の `bFreshWater`・`bAddsFreshWater` の確認用。
- 社会制度（宗教の区分）を採用している間だけ、この志向を持つ。`TRAIT_TEST` か `TRAIT_TEST_AI` があれば採用できる。
- 値: 首都に `bFreshWater`。人口 3 以上の都市に `bAddsFreshWater`。淡水のある都市（`CityCondition/bFreshWater`）に幸福 +2。
- 確認（川・湖・オアシスの隣でない都市で見る）:
  - 採用すると、人口 1〜2 の首都の衛生が +2（内訳に「きれいな水により」）、幸福が +2。首都のタイルの説明に「きれいな水」が出て、隣のタイルには出ない。
  - 人口が 3 になると、隣の 8 タイルにも「きれいな水」が出て、官吏の前でも農場を作れる。人口が 2 に減ると、タイルの表示と農場の灌漑が消える。
  - 首都でない都市は、人口 3 になるまで衛生も幸福も増えない。3 になると両方 +2。
  - 官吏のあと: 平地の首都から、上下左右の隣の農場に灌漑が広がる。丘陵の首都からは広がらない。
  - 遷都すると、人口 2 以下の前の首都の淡水が消え、新しい首都に付く。
  - 社会制度をやめる、都市を奪われる・なくなる、都市を動かす（検証用社会制度（遊牧）など）と、元のタイルの「きれいな水」が消える。
  - セーブしてロードしても同じ。

## `TRAIT_TEST_FREE_CITIZEN`（検証用志向（無償の市民））・`CIVIC_TEST_FREE_CITIZEN`（検証用社会制度（無償の市民））

- 2026-12-24（複製元なし / 検証用社会制度（技術の秘匿））。`CityEffects` の `iFreeCitizen`・`FreeCitizenPlots` の確認用。
- 社会制度（労働の区分）を採用している間だけ、この志向を持つ。`TRAIT_TEST` か `TRAIT_TEST_AI` があれば採用できる。
- 値: 全都市に 2 人（施設のないタイルと農場）、人口 4 以上の都市にもう 1 人（小屋）。人口 4 以上の都市では、3 人が、施設のないタイル・農場・小屋のどれでも働ける。
- 確認:
  - 採用すると、人口 1 の都市で働くタイルが 1 から 3 に増える。食料の消費・不満・不衛生は変わらない。
  - 都市画面で、施設のないタイルと農場の説明に「無償の市民が働けるタイル（2人のうち2人が作業中）」。鉱山などには出ない。
  - 自動の割り当てで、人口の市民は小屋や鉱山、無償の市民は農場や施設のないタイルに行く。
  - 手動: 無償の市民のタイルをクリックすると、専門家は増えず、タイルだけが空く。ほかの施設のないタイルをクリックすると、そこで働く。鉱山をクリックすると、人口の市民が移る。専門家を増やすと、人口の市民が専門家になる。
  - 無償の市民が働く施設のないタイルに鉱山を建てると、無償の市民は別のタイルへ移る。働けるタイルがなければ、余ったままになる（専門家にはならない）。
  - 人口が 4 になると 3 人、3 に減ると 2 人に戻る。
  - 人口がすべて不満で働けない都市でも、無償の市民は働く。
  - 社会制度をやめると、余った市民が外れて、働くタイルの数が人口と同じに戻る。
  - セーブしてロードしても同じ。AI の都市でも働く。

## `TRAIT_TEST_BUILDING_ERA`（検証用志向（建造物と時代））・`CIVIC_TEST_BUILDING_ERA`（検証用社会制度（建造物と時代））

- 2026-12-24（複製元なし / 検証用社会制度（無償の市民））。志向の `BuildingEraChanges` の確認用。社会制度は労働の区分で、`TRAIT_TEST` か `TRAIT_TEST_AI` があれば採用でき、採用している間だけこの志向を持つ。
- 建ててから時代が進むごとに、図書館 生産 +2・研究 +3、宮殿 金銭 +5・文化 +7。
- 確認:
  - 古代に始めて首都を建て、この社会制度を採用する。古代のうちは宮殿の値は変わらない。古典に入ると、都市画面の宮殿の値が金銭 +5・文化 +7 増え、中世で金銭 +10・文化 +14 になる。
  - 古典に建てた図書館は、古典の間は 0、中世で研究 +3、ルネサンスで +6。中世に建てた図書館は、ルネサンスで +3。
  - 図書館の +25% は、足した研究にも掛かる。
  - 社会制度をやめるとすぐに消え、採用し直すとすぐに戻る（やめている間に入った時代も数える）。
  - ほかの文明の図書館のある都市を奪うと、図書館が残っていれば、建ててから自分が入った時代の数だけ研究が増える。
  - 都市画面と生産の一覧で、図書館の説明に「建てたあとに時代が進むごとに（志向の名前）: +3 研究」。志向を持たない間は出ない。
  - セーブしてロードしても同じ。2026-12-24 より前のセーブを開くと 0 から始まり、次の時代で +1 回分。

## `TRAIT_TEST_BUILDING_COSTS`（検証用志向（建設費と再輸出））

- 検証用社会制度 `CIVIC_TEST_BUILDING_COSTS` は、動作確認の後に削除した（2026-12-26）。志向は残すので、下の社会制度を使う手順は、同じように `FreeTraits` で志向を与える社会制度を作れば再現できる。
- 2026-12-24（複製元なし / 検証用社会制度（建造物と時代））。志向の `BuildingCosts`・`Deals/bReexport`・`bNoCorporationCompetition`（2026-12-28 に追加）の確認用。社会制度は経済の区分で、`TRAIT_TEST` か `TRAIT_TEST_AI` があれば採用でき、採用している間だけこの志向を持つ。
- 値: `BUILDING_CORPORATION_1`・`BUILDING_CORPORATION_2` 37、`BUILDING_ACADEMY` 41、`BUILDING_GRANARY` 43（元は 60）。
- 確認（値段）:
  - 採用すると、生産の一覧にアカデミーが 41 で出て、穀物庫が 43 になる（標準の速度・人間）。やめると、アカデミーは消え、穀物庫は 60 に戻る。
  - 冷凍技術（`BUILDING_CORPORATION_1`）か医学（`BUILDING_CORPORATION_2`）があり、都市にその企業の資源があると、本社が遺産の欄に 37 で出る。できると企業が設立され、本社の動画と通知が出る。もう一度は建てられない。
  - 資源がない都市、企業を禁じる社会制度（重商主義など）では出ない。競合する本社がある都市では、`bNoCorporationCompetition` があるので出る。
  - 大商人・大科学者で設立・建設する方法も、そのまま使える。
  - 志向の説明に「生産力 37 で建設できる: …」「41 …」「43 …」の 3 行。アカデミーと本社のペディアに「検証用志向（建設費と再輸出）: 生産力 41 で建設できる」。
- 確認（企業の競合。`BUILDING_CORPORATION_1` と `_2` は米を共有する）:
  - 同じ都市に両方の本社を建てられる。両方の企業のアイコンと本社の印が残り、産出が両方出る。
  - 片方がある自国の都市に、もう片方の重役で進出できる。マウスオーバーに「追い出す」の行と費用の割り増しがなく、進出した後も両方残る。
  - 他国の都市に進出するときは、元のとおり「追い出す」の行が出て、前の企業が消える。
  - 志向を持たない文明が、本社が 2 つある都市を征服しても、両方の企業と本社が残る。
  - 志向の説明に「自国の都市では、同じ資源を使う企業どうしも競合しない」。
- 確認（再輸出）:
  - AI から資源を 1 つ輸入すると、その資源がほかの AI との取引の画面に出る（1 個）。輸出すると、自国の都市からはその資源が消える。
  - 輸入の取引をやめると、次のターンに輸出の取引も消える。
  - 社会制度をやめると、輸出中の取引が次のターンに消える（手元の数が足りなくなるとき）。

## `TRAIT_TEST_HIRE_WAR`（検証用志向（雇った戦争））

- 検証用社会制度 `CIVIC_TEST_HIRE_WAR` は、動作確認の後に削除した（2026-12-26）。志向は残すので、下の社会制度を使う手順は、同じように `FreeTraits` で志向を与える社会制度を作れば再現できる。
- 2026-12-24（複製元なし / 検証用社会制度（建造物と時代））。志向の `HireWar` の確認用。社会制度は宗教の区分で、採用の条件は上と同じ。
- 値: `bIgnoreAttitude` 1、`iPriceModifier` -90、`iMaxCities` 2、`iGarrison` 3、`iTurns` 25、`bTotalWar` 1。`CityCondition` は付けないので、内陸の都市も受け取る（条件付きは `civ-design` のエンリコ・ダンドロ）。
- 確認:
  - 態度が激怒・不満の AI との取引の画面でも、宣戦布告の相手が選べる（戦力が足りない・戦争の計画があるときは赤い字で断る）。項目のマウスオーバーに「値段の目安: N」と「相手から最初に奪った都市 2 つが、こちらのものになる」。N の金を出すと受ける。
  - 雇った相手の指導者名のマウスオーバーに「契約（〜との戦争）: 最初に奪った都市 2 つが、こちらのものになる」。
  - 雇った AI が都市を占領すると、次のこちらのターンの始めにその都市が渡り、守備のユニットが 3 体いる。メッセージ「〜が、契約どおりに〜を〜へ引き渡しました！」。2 つめで契約が終わる。
  - 速く見るには、ワールドビルダーで、雇った AI の強い部隊を相手の都市の隣に置く。
  - 都市が渡る前に 2 つの文明が講和すると「〜に〜を攻めさせる契約が終わりました」。25 ターン（標準の速度）でも同じ。
  - 契約の途中でセーブしてロードしても、契約と残りの都市の数が同じ。
  - AI（検証用 AI 文明でこの社会制度を採用させる）: 嫌いな文明を、陸でつながったほかの AI に攻めさせる。

## `TRAIT_TEST_MARRIAGE`（検証用志向（婚姻））

- 検証用社会制度 `CIVIC_TEST_MARRIAGE` は、動作確認の後に削除した（2026-12-26）。志向は残すので、下の社会制度を使う手順は、同じように `FreeTraits` で志向を与える社会制度を作れば再現できる。
- 2026-12-24（複製元なし / 検証用社会制度（雇った戦争））。志向の `Marriage` の確認用。社会制度は労働の区分で、採用の条件は上と同じ。
- 値: `iTurns` 7、`AttitudeThreshold` 用心（`ATTITUDE_CAUTIOUS`）、`iAttitudeChange` 4、`iMinCities` 3、`iMaxCities` 2、`bExtinction` 1、`iGarrison` 3。
- 確認（取引）:
  - 都市が 3 つ以上の AI との取引の画面に、見出し「条約」と「婚姻（7 ターン）」が出る。選ぶと両方の側に置かれる。態度が不満・激怒の AI では赤い字で断る。都市が 2 つ以下の AI では出ない。
  - 項目のマウスオーバーに「満期になると、（こちら）がまず（都市）を継承する（今の見込み）」と断絶の行。
  - 結ぶと「〜と〜が婚姻を結びました！」。同じ AI との取引の画面から項目が消える。指導者名のマウスオーバーに「婚姻: あと 7 ターン」、態度の内訳に「+4: 我々の家は、婚姻で結ばれている」。
- 確認（満期）: 7 ターン後のこちらのターンの始めに、首都に近い順に相手の都市 2 つ（首都は除く）が渡り、それぞれに守備のユニットが 3 体いる。態度の +4 は消える。
- 確認（断絶）: 婚姻中の AI の首都を、ワールドビルダーで強い部隊を置いたほかの AI に占領させる。次のこちらのターンの始めに「〜の王家が断絶しました！」と、残りの都市がすべて渡る。相手の文明は滅びる。
- 確認（戦争）: 婚姻中の相手に宣戦すると「戦争により、〜と〜の婚姻が終わりました」。講和しても、もう結べない。
- 確認（セーブ）: 婚姻の途中でセーブしてロードしても、残りのターンが同じ。
- 確認（AI）: 検証用 AI 文明でこの社会制度を採用させると、金を付けて「婚姻」を持ちかけてくる。受けると、7 ターン後にこちらの都市が 2 つ渡る（首都は渡らない）。

## `TRAIT_TEST_VOYAGE`（検証用志向（最遠の航海））

- 検証用社会制度 `CIVIC_TEST_VOYAGE` は、動作確認の後に削除した（2026-12-26）。志向は残すので、下の社会制度を使う手順は、同じように `FreeTraits` で志向を与える社会制度を作れば再現できる。
- 2026-12-24（複製元なし / 検証用社会制度（婚姻））。志向の出来事 `OnFarthestVoyage` と `If/iVoyagePercent` の確認用。社会制度は経済の区分で、採用の条件は上と同じ。
- 値: 記録が伸びるたびに研究 +2、5% で資金 +11、10% で海洋志向、15% でその船に経験値 +7。`PyOnFarthestVoyage` はイベントログに船の名前と「前の記録 -> 今の記録」を出す。
- 確認（説明文）: 志向の説明に「自分の船が初めて、首都から地図の最大距離の 5%（N タイル）離れた所に届いたとき（今の記録は 0%）: 資金 +11」。文明選択の画面とメニューのペディアでは、タイル数と記録が出ない。
- 確認（記録）: 社会制度を採用してから船を首都から離すと、記録が伸びた歩だけ「[検証] PyOnFarthestVoyage」が出る。同じ距離を回っても、戻っても出ない。陸のユニットと、船に乗せたユニットでは出ない。
- 確認（段階）: 5%・10%・15% で 1 回ずつ起き、説明が「達成済み」になる。海洋志向を得ると、沿岸の都市の交易路が 1 つ増える。
- 確認（あとから得る）: 遠くに船を置いてから採用し、その船を 1 歩動かすと、届いている段階がまとめて起きる。
- 確認（セーブ）: ロードしても記録が続き、達成した段階は二度と起きない。

## `TRAIT_TEST_TIME_ZONES`（検証用志向（時間帯））・`CIVIC_TEST_TIME_ZONES`（検証用社会制度（時間帯））

- 2026-12-24（複製元なし / 検証用社会制度（最遠の航海））。`TimeZones`、志向の出来事 `OnTimeZones`、`If/iTimeZones` の確認用。社会制度は労働の区分で、採用の条件は上と同じ。
- 値: `iNumZones` 6、時間帯 1 つにつき首都の生産 +7%・商業 +11%、研究 +3%（`CommerceModifiers`。2026-12-27。研究の内訳の、この志向の名前の行に出る）。過去最多になるたびに研究 +3、2 つで資金 +13、6 つで黄金時代。`PyOnTimeZones` はイベントログに「前の記録 -> 今の記録」を出す。
- 確認（説明文）: 志向の説明に「地図を東西に6の時間帯に分ける（今、自分の都市がある時間帯は1）」「+7%[生産], +11%[商業]（首都で、自分の都市がある時間帯1つにつき）」。文明選択の画面とメニューのペディアでは「今」の部分が出ない。
- 確認（縞模様）: 開拓者を選ぶと、探索済みのタイルに 6 本の縞が出る。自分の都市がある縞は緑、ない縞は黄で、1 つおきに濃い。ほかのユニットを選ぶと消える。開拓者を乗せた船を選んでも出る。濃さは見やすいか、下の地形・資源と、都市の候補地の青い丸が見えるか。
- 確認（タイルの説明）: タイルにマウスを乗せると「時間帯3（まだ自分の都市がない）」。番号が縞と合う。
- 確認（首都）: 隣の時間帯に都市を建てると、首都の生産・商業の内訳の「志向」が +7%・+11% から +14%・+22% になる。同じ時間帯の 2 つ目の都市では変わらない。都市を失うと減る。首都を移すと新しい首都に付く。
- 確認（出来事）: 社会制度を採用した次のターンに「[検証] PyOnTimeZones: 0 -> 1」。2 つ目の時間帯に建てると、すぐに資金 +13。征服した都市は、次のターンに数える。
- 確認（全部）: ワールドビルダーで残りの時間帯に都市を置くと、次のターンに黄金時代が始まり、説明が「達成済み」になる。陸のない時間帯がある地図では、陸のある時間帯すべてで始まる。
- 確認（セーブ）: ロードしても首都の % が同じで、達成した段階は二度と起きない。
- 確認（AI）: 検証用 AI 文明で採用させると、都市のない時間帯の候補地を少し優先する。

## `TRAIT_TEST_FOOD_SHARING`（検証用志向（食料の分配））

- 検証用社会制度 `CIVIC_TEST_FOOD_SHARING` は、動作確認の後に削除した（2026-12-26）。志向は残すので、下の社会制度を使う手順は、同じように `FreeTraits` で志向を与える社会制度を作れば再現できる。
- 2026-12-24（複製元なし / 検証用社会制度（時間帯））。志向の `FoodSharing` の確認用。社会制度は経済の区分で、採用の条件は上と同じ。
- 値: `FoodSharing`（`iPercent` 40、`iFullCityPercent` 90、`iDeliveryBonus` 50）。
- 確認（説明文）: 「毎ターン、交易網でつながった都市の余った食料の40%を、飢えている都市へ、残りを成長できる都市へ小さい順に送る」と「次の市民が怒る都市からは90%を送る」。
- 確認（分配）: 道でつながった都市 3 つで、幸福に余裕のある大きい 2 つの余りの合計が +10 なら、いちばん小さい都市に +4 が来る。大きい都市の人口のバーのマウスオーバーに「ほかの都市へ: -2」など、小さい都市に「ほかの都市から: +4」。全都市の増減を足すと 0 になる。
- 確認（限界の都市）: 都市の幸福の余裕を 0 にすると、その都市の余り +10 のうち 9 が出ていく。
- 確認（成長）: ターンを終えると、都市の食料の貯まり方がその数字のとおり。いちばん小さい都市が受け取るのは、そのターンに成長する分まで。残りは次に小さい都市が受け取る。
- 確認（飢え）: 都市の市民を専門家にして食料をマイナスにすると、先にその分が埋まる。幸福の余裕が 0 の都市では、貯めた食料がなくなってから埋まる。
- 確認（成長できない都市）: いちばん小さい都市で「成長を避ける」を選ぶか、開拓者を作らせると、次に小さい都市が受け取る。
- 確認（つながり）: 道と港でつながっていない都市は、出しも受け取りもしない。
- 確認（市民の自動配置）: 市民の自動配置を入れた都市が幸福の限界に達したとき、成長できる都市がほかにあれば、農場から市民が離れない。どの都市も限界なら、BtS と同じように鉱山や専門家に移る。
- 確認（重さ）: 都市が 20 以上あるゲームで、都市の名札の表示とターンの終わりが遅くならない。

## `TRAIT_TEST_PEACE_TRIBUTE`（検証用志向（貢ぎ物））

- 検証用社会制度 `CIVIC_TEST_PEACE_TRIBUTE` は、動作確認の後に削除した（2026-12-26）。志向は残すので、下の社会制度を使う手順は、同じように `FreeTraits` で志向を与える社会制度を作れば再現できる。
- 2026-12-24（複製元なし / 検証用社会制度（時間帯））。志向の `PeaceTribute` の確認用。社会制度は労働の区分で、採用の条件は上と同じ。
- 値: `iTurns` 3、`iPayments` 2、`iPopulation` 2、`iMinWarSuccess` 4。
- 確認（説明文）: 「優勢のまま講和すると、相手が貢ぎ物を納める。相手のいちばん大きい都市の人口2が、こちらの首都に移る」と、「次のターンから3ターンごとに、合わせて2回」「お互いが戦争になると終わる」の 2 行。
- 確認（戦争中）: AI と戦争になると、指導者名のマウスオーバーに「貢ぎ物を得るには、戦勝点があと4必要」。攻撃で 1 回勝つと「今講和すれば、貢ぎ物を得られる」に変わる。
- 確認（講和）: 講和すると「講和の条件として、〜が〜に貢ぎ物を納めます（2回）！」。次のこちらのターンの始めに、相手のいちばん大きい都市の人口が 2 減り、こちらの首都が 2 増える。3 ターン後にもう 1 回で終わる。間のマウスオーバーは「貢ぎ物を受け取る: あと1回（次は3ターン後）」。
- 確認（劣勢）: 戦勝点が足りないまま講和すると、何も起きない。
- 確認（戦争）: 1 回目のあとで宣戦すると「戦争により、〜から〜への貢ぎ物は終わりました」。
- 確認（セーブ）: 途中でセーブしてロードしても、残りの回数とターンが同じ。
- 確認（AI）: 検証用 AI 文明で採用させ、こちらが負けたまま講和すると、こちらの都市の人口が減り、マウスオーバーに「貢ぎ物を納める: 〜」。

## `TRAIT_TEST_SEA_CITIES`（検証用志向（海の都市））・`CIVIC_TEST_SEA_CITIES`（検証用社会制度（海の都市））

- 2026-12-26: 確認が終わったので社会制度は削除した（志向は残す。`docs/test-data-other.md`）。下の確認の手順は記録として残す。
- 2026-12-24（複製元なし / 検証用社会制度（時間帯））。志向の `SeaCities` と、共通関数 `addCityBonuses` の確認用。社会制度は経済の区分で、採用の条件は上と同じ。
- 値: `bFoundInOcean`、`IslandTerrain` は砂漠（丘陵なし）、`bNoInlandCities`。都市を建てると、魚・蟹・貝から 4 つ（2 つは漁船つき）。
- 確認（説明文）: 「船に乗った開拓者で、外洋に都市を建てられる（タイルは砂漠の島になり、周りの外洋は近海に変わる）」と「海に面していない陸には、都市を建てられない」。
- 確認（外洋に建てる）: 開拓者とほかのユニットを船に乗せて外洋へ出て、開拓者を選ぶと、都市の建設のボタンが出る。説明に「ここに島が浮かび上がり、都市が建ちます」。建てると、タイルが砂漠の陸になり、周りの 8 タイルが近海になる。船とほかのユニットは都市の中に残り、次のターンに動かせる。
- 確認（見た目）: 島の地面と海岸線が欠けていない。港の船が地面に埋まっていない。最小地図にも陸が出る。セーブしてロードしても同じ。
- 確認（都市）: 船・灯台・港を作れる。ほかの都市との交易路ができる。
- 確認（ボタンが出ない場所）: 近海、湖、氷のある外洋。ほかの都市（他国の都市も）から 2 タイル以内の外洋では灰色になり、理由が出る。
- 確認（内陸）: 海に面していない陸で開拓者を選ぶと、ボタンが灰色で、説明に「志向により、海に面していない陸には都市を建てられません」。
- 確認（資源）: 「〜の周りに、新しい資源が現れました: 蟹, 魚, 貝, 蟹」のようなメッセージ。3 種類が 1 回ずつ出てから、4 つ目が出る。隣の海のタイルに出て、2 つに漁船がある。沿岸の陸に建てたときも海に出る。
- 確認（他国の船）: 平和な他国の船がいる外洋のタイルに建てると、その船は隣のタイルに移るか、相互通行があれば都市に残る。
- 確認（AI）: 検証用 AI 文明で採用させると、近くに良い沿岸がなくなったあと、開拓者の船で外洋に建てる。内陸には建てない。

## `TRAIT_TEST_STORM`（検証用志向（嵐））・`CIVIC_TEST_STORM`（検証用社会制度（嵐））

- 2026-12-24（複製元なし / 検証用社会制度（国境の壁））。フック `PyOnTurnStart` と共通関数 `summonAtEnemyFleet`、昇進の `bAIControl` と `iCoastal` の確認用。社会制度は労働の区分で、採用の条件は上と同じ。
- 値: 全戦闘ユニットに `PROMOTION_TEST_COASTAL`（+20%）。敵の船が 1 隻でもいれば「検証用の嵐」（`UNIT_TEST_STORM`）を出す。2 ターン、1 つの戦争で 3 回まで。呪文のダメージは平均 20。
- 確認（出る）: ほかの文明に宣戦させ（自分から宣戦した戦争では出ない）、敵の船が自分の領海に入った次のターンの初めに、「〜の艦隊のそばに、検証用の嵐が現れました！」のメッセージと、船の隣に嵐（潜水艦の絵）。
- 確認（動き）: 選んでも行動のボタンが出ず、右クリックでも動かない。「次のユニット」で止まらない。敵の船を追って動き、ターンを終えると、隣の敵の船と陸のユニットがダメージを受ける。自分のユニットは受けない。
- 確認（消える）: 2 ターンで消え、次の初めに敵がまだいればまた出る。3 回で終わる。和平を結び、もう一度宣戦されると、また 3 回まで出る。
- 確認（倒せない）: 敵の船は嵐のタイルに入れない。攻撃はできるが、嵐の戦闘力は 100 なので、帆船の勝率は 0。
- 確認（沿岸の戦闘力）: 海に面した陸と近海の船で、ユニットの説明の戦闘力が +20%。内陸・外洋・湖では付かない。
- 確認（AI）: 検証用 AI 文明で採用させて、こちらから宣戦し、船を領海に入れると、嵐が出て追ってくる。

## `TRAIT_TEST_BORDER_WALL`（検証用志向（国境の壁））

- 検証用社会制度 `CIVIC_TEST_BORDER_WALL` は、動作確認の後に削除した（2026-12-26）。志向は残すので、下の社会制度を使う手順は、同じように `FreeTraits` で志向を与える社会制度を作れば再現できる。
- 2026-12-24（複製元なし / 検証用社会制度（時間帯））。`Borders/Wall` と `CityCondition` の `iMaxPopulation` の確認用。社会制度は労働の区分で、採用の条件は上と同じ。
- 値: 門は辺 3 本に 1 本。人口 2 以下の都市は食料 +3。
- 確認（説明文）: 「陸の国境に壁が立つ（辺3本に1本は門）。…」と「+3[食料]（人口2以下の都市）」。
- 確認（壁）: 社会制度を採用した次のターンに「国境に壁が築かれました」と出て、陸の国境の辺に線が出る。海岸・山岳には出ない。ところどころが開いている。タイルにマウスを乗せると「辺に壁がある」。
- 確認（国境が動く）: 文化で国境が広がると、壁が新しい国境に移る。ほかの場所の門は動かない。
- 確認（効果）: 蛮族と交戦中の文明のユニットは、門からしか入れない（攻撃も）。平和な文明のユニットは、相互通行があればどこからでも通れる。自分のユニットもどこからでも通れる。
- 確認（残る壁）: 社会制度をやめると、その時の壁が残り、国境が広がっても動かない。和平を結んでも消えない。
- 確認（人口）: 人口 2 の都市は食料 +3、3 になると消える。
- 確認（セーブ）: ロードしても壁と門が同じ。

## `LEADER_TEST_SUCCESSION_1`（検証用指導者（初代））・`LEADER_TEST_SUCCESSION_2`（検証用指導者（二代目））

- 2026-12-24。指導者の交代（`Actions` の `LeaderType`）と `StartLeader` の確認用。初代は検証用文明の指導者で、二代目はどの文明の `Leaders` にもない（複製元: `LEADER_TEST_PERSONAL_UNION`。二代目の絵はガンディー）。
- 志向: 初代は組織と `TRAIT_TEST_SUCCESSION_1`（首都の生産 +17%）。二代目は組織・拡張と `TRAIT_TEST_SUCCESSION_2`（首都の商業 +19%）。
- 交代は `PROJECT_TEST_SUCCESSION`（`docs/test-data-other.md`。費用 10）を完成させる。
- 確認（交代）: 「…の指導者が、…に替わりました」と「[検証] PyOnGained: TRAIT_TEST_SUCCESSION_2」「[検証] PyOnLost: TRAIT_TEST_SUCCESSION_1」。首都の生産 +17% が消え、商業 +19% が付く。拡張の衛生が付く（1 回だけ適用される効果）。組織の維持費は変わらない。
- 確認（画面）: 得点表の名前、外交の画面（別の文明から見た顔と名前）、情報の画面、ペディア。色と都市の名前は変わらない。
- 確認（名前）: ゲームの始まりに自分で名前を入力していれば、交代しても残る。
- 確認（ペディア）: 二代目が指導者の一覧と検証用文明のページに出る。
- 確認（自由な組み合わせ）: ゲームオプションを付けて二代目を選ぶと、初代で始まる。
- 確認（セーブ）: ロードしても二代目のまま、志向の値が同じ。
- 二代目の `Agendas`（2026-12-31）: 解放者に -1（上限なし）、占領者に +1（専用の文 `TXT_KEY_TEST_AGENDA_ATTITUDE`・`_PEDIA`）。自動テスト `agenda` が、別の指導者の性格をこの指導者に差し替えて使う。

## `TRAIT_TEST_JUST_WAR`（検証用志向（正戦））・`CIVIC_TEST_JUST_WAR`（検証用社会制度（正戦））

- 2026-12-25（複製元なし / 検証用社会制度（国境の壁））。志向の `JustWar` と昇進の `iJustWar` の確認用。社会制度は労働の区分で、採用の条件は上と同じ。
- この社会制度と、下の国際会議・都市買収・正面戦士の社会制度は区分が別なので、4 つを同時に採用できる。
- 値: `JustWar` の 5 つのタグがすべて 1。全戦闘ユニットに `PROMOTION_TEST_JUST_WAR`（大義 1 つごとに +7%）。
- 確認（防衛）: AI に宣戦させる（ワールドビルダーの外交）と「〜との戦争は正戦です（戦闘力 +7%）: 防衛（宣戦された）」。勝率の内訳に「正戦: +7%」。
- 確認（回復）: その相手に都市を取られると、「回復（〜を奪われている）」が加わって +14%。取り返すと +7% に戻る。
- 確認（懲罰）: 出会っている AI がほかの AI に宣戦すると、宣戦した側のスコアの文明名のマウスオーバーに「正戦（戦闘力 +7%）: 懲罰（〜に宣戦した）」。された側は「正戦ではない」。講和すると、どちらも「正戦ではない」。
- 確認（宣戦の前）: 宣戦の確認の窓と、外交の会話の宣戦の選択肢にも同じ表示が出る。AI に参戦を頼まれたときも、受ける選択肢の後ろに出る。
- 確認（態度）: 大義のある相手に宣戦しても、その友好国の態度の内訳に「我々の友好国に宣戦した」が増えない。大義のない相手なら増える。
- 確認（厭戦感情）: 正戦の相手と戦い続けても、都市の厭戦感情による不幸が増えない。「〜との戦争は、正戦ではなくなりました」のあと（都市を取り返すなど）は出る。
- 確認（譲った都市）: 取引で AI に渡した都市は、回復の大義にならない。
- 確認（属国）: 敵の属国が都市を取ったときも、宗主国と属国の両方に大義が付き、メッセージは 1 つ。
- 確認（セーブ）: 正戦の途中でセーブしてロードしても、勝率の内訳が同じ。
- 確認（AI）: 検証用 AI 文明で採用させると、大義のある相手への宣戦が増える。

## `TRAIT_TEST_CONGRESS`（検証用志向（国際会議））・`CIVIC_TEST_CONGRESS`（検証用社会制度（国際会議））

- 2026-12-25（複製元なし / 検証用社会制度（国境の壁））。決議の `Law`・機関 `DIPLOVOTE_CONGRESS`・建物の `bPrereqMetAllCivs` の確認用。社会制度は宗教の区分で、採用の条件は上と同じ。
- 値: 国際会議の間隔 −70%（`VoteSources/IntervalPercents`。10 ターン → 3 ターン）。会議の建物は `BUILDING_TEST_CONGRESS`（`docs/test-data-other.md`）。
- 確認（建てる条件）: 出会っていない文明があるあいだ、生産の一覧で「検証用世界遺産（国際会議）」が灰色で、説明に「まだ出会っていない文明がある」。全部に出会うと建てられる。志向がなければ一覧に出ない。
- 確認（提案）: 完成すると選挙なしで議長になり、3 ターンごとに提案の窓が出る。「法を定める: 〜」のボタン 9 つと「なし」が 1 ページ目に並び、それぞれの効果はその下（窓を下へ送る）。このゲームで何も変えない法は出ない（例: ゲームオプションで都市の破壊なしにしたときの「都市を焼くな」）。
- 確認（投票）: 全文明が投票し、結果の窓に名前が出る。投票の窓には効果が出て、拒否の選択肢はない。不戦条約だけ 75% の票が要る。
- 確認（廃止）: 有効な法は「法を廃止する: 〜」になり、一覧に「〜（実施中）」。可決すると効果が消える。
- 確認（法ごとの効果）:
  - 海洋の自由: 相互通行条約のない AI の領海に船で入れ、その都市との交易路ができる。廃止すると船が外へ出される。
  - 都市を焼くな: 占領した都市を破壊する選択肢が出ない。
  - 発明の保護: もらった技術をほかの文明に渡せない。法の前にもらったものは渡せる。
  - 領土の保全: 他国の文化が強い都市で反乱は起きるが、持ち主は変わらない。
  - 不戦条約: スコアの文明名を Alt を押しながら選んでも宣戦できず、「国際会議の法「不戦条約」が禁じています」。今の戦争は続く。AI の宣戦もない。
  - 集団安全保障: ファシズムか共産主義があれば、永久同盟を取引できる。
  - 属国の禁止: AI が降伏して属国になることがなく、植民地も独立させられない。
  - 諜報の禁止: スパイの任務のボタンが灰色で、どの法かが出る。
  - 国籍秘匿の禁止: 私掠船の持ち主が見え、戦争中でない相手を攻撃できない。
- 確認（占領）: 建物のある都市を AI に取られると、その文明が議長になる。
- 確認（失効）: 建物のある都市が破壊されると、次のターンに「〜がなくなり、法「〜」は効力を失いました」がすべての法について出る。
- 確認（勝利の画面）: 決議の欄に国際会議の議長・票・有効な法が出る。この志向がだれにもなければ、国際会議の行は出ない。
- 確認（セーブ）: 法が有効なままセーブしてロードしても、効果が続く。
- 確認（AI）: 検証用 AI 文明で採用させると、自分に得な法のうち通りそうなものを提案する。

## `TRAIT_TEST_BUY_CITY`（検証用志向（都市買収））・`CIVIC_TEST_BUY_CITY`（検証用社会制度（都市買収））

- 2026-12-25（複製元なし / 検証用社会制度（国境の壁））。諜報任務の `BuyCity` と、共通関数 `gainEspionagePoints` の確認用。社会制度は経済の区分で、採用の条件は上と同じ。
- 値: 毎ターン、出会っている文明それぞれへの諜報ポイント +300（`PyOnBeginTurn`）。
- 任務「都市買収（検証用）」（`ESPIONAGEMISSION_TEST_BUY_CITY`）: 標準の速度で 300 ポイント。首都は不可、隣に軍隊が必要、人口 1 ごとに +10%、守備 1 体ごとに +25%。使えるのはこの志向と `TRAIT_TEST_AI`。
- 名前に `TEST` を入れてあるのは、配布物から任務ごと外すため（志向だけが外れると、どの文明でも使えてしまう）。`civ-design` には `ESPIONAGEMISSION_BUY_CITY` が別にある。
- 確認（条件）: 戦争中の相手の都市にスパイを入れる。軍隊が隣にいなければ、任務の一覧に出ない。軍隊を隣に置くと出る。首都では出ない。平和な相手では出ない。
- 確認（値段）: 任務の説明に「（ユニット）が入城し、守備隊は都市の外へ出されます」、「人口により」「守備ユニット〜体により」の %。守備が増えると高くなる。
- 確認（成功）: 隣のいちばん強いユニットが都市に入り、移動力がなくなる。守備隊と港の船は外のタイルに出る。人口と建物は減らず、反乱もない。「〜の城門が開きました！」のメッセージ。
- 確認（相手側）: 奪われた側に「敵スパイに買収された者が城門を開き、〜を奪われました！」。
- 確認（失敗）: 見つかると BtS と同じくスパイを失い、都市はそのまま。
- 確認（AI）: 検証用 AI 文明に宣戦し、その軍隊が都市に近づくと、スパイが都市に入って買収する。

## `TRAIT_TEST_FACING`（検証用志向（正面戦士））・`CIVIC_TEST_FACING`（検証用社会制度（正面戦士））

- 2026-12-25（複製元なし / 検証用社会制度（国境の壁））。昇進の `Facing` と、向きを変えるコマンド `COMMAND_TURN` の確認用。社会制度は法律の区分で、採用の条件は上と同じ。
- 値: 全戦闘ユニットに `PROMOTION_TEST_FACING`「正面戦士」（正面 +53%・真横 +7%・背後 −47%）。
- 確認（表示）: ユニットを選ぶと、最後に動いた方向の 3 タイルが緑、反対側の 3 タイルが赤。ユニットの説明に「正面: 北東」。都市の中では出ない。
- 確認（守り）: 正面のタイルから攻撃されると勝率の内訳に「正面への攻撃: +53%」、真横なら +7%、背後なら −47%。都市の中では出ない。砦では出る。
- 確認（囮）: 自分のユニット 2 体で、昇進を持つ敵を両側から攻撃する。1 体目の攻撃を守り切ると、敵がそちらを向き、反対側の 2 体目の勝率が上がる。
- 確認（向きを変える）: ボタン「向きを変える」（4 方向の矢印）を押すと周りの 8 タイルが白くなり、タイルを選ぶとその方向を向く。残りの移動力はなくなる。Esc か右クリックで取り消せる。
- 確認（ボタンが灰色）: 都市の中、輸送中、移動力がないとき。昇進のないユニットには出ない。
- 確認（まとめて）: 重ねたユニットを全部選んで向きを変えると、全部が同じ方向を向く。
- 確認（見た目）: ユニットのモデルが向いた方向に回るか（コードでは回るはずだが、未確認）。
- 確認（セーブ）: セーブしてロードしても、向きが同じ。
- 確認（AI）: 検証用 AI 文明で採用させると、ターンの終わりに、近くのこちらの軍隊の方を向く。

## `TRAIT_TEST_LAST_STAND`（検証用志向（劣勢と侵入））・`CIVIC_TEST_LAST_STAND`（検証用社会制度（劣勢・蛮族））

- 2026-12-24（複製元なし / 検証用社会制度（建造物と時代））。`ConditionalFreeTraits` の `bOutmatched`・`bInvaded` と、昇進の蛮族のタグの確認用。社会制度は `TRAIT_TEST` か `TRAIT_TEST_AI` があれば採用でき、採用している間だけこの志向を持つ。
- 交戦中の敵の軍事力の合計が自国より上なら `TRAIT_TEST_COND_OUTMATCHED`（全都市の生産力 +20%）、敵の陸のユニットが領土にいれば `TRAIT_TEST_COND_INVADED`（+30%）を得る。
- 全戦闘ユニットに `PROMOTION_TEST_BARBARIAN`、白兵ユニットに `PROMOTION_TEST_BARBARIAN_GENERAL`（`docs/test-data-other.md`）を配る。
- 確認:
  - 経験値 10 以上の戦士（どの兵科でも）が蛮族を倒すと、経験値が増える。動物を倒すと、経験値 5 以上でも増える。社会制度をやめると増えない。
  - 斧兵（白兵）が蛮族や動物を倒すと、大将軍のポイントのバーが伸びる。弓兵が倒しても伸びない。
  - 昇進の説明に「蛮族・動物との戦闘で得る経験値に上限なし」、白兵には「蛮族・動物との戦闘でも大将軍ポイントを得る」も出る。
  - 騎乗の技術の前に確かめると、ほかの文明のユニットは捕獲されない（蛮族は 80% で捕獲する）。
  - 軍事力が自国より上の文明に宣戦すると、すぐに生産力 +20%。和平すると消える。弱い文明との戦争では付かない。
  - 弱い文明 2 つと同時に戦争して、合計が自国を上回ると付く。
  - 敵の戦士が自国の領土に入ると、次のターンの初めに +30%。倒すか追い出すと、次のターンに消える。
  - 敵の労働者や、沖の船に乗った部隊、蛮族では付かない。
  - 外交顧問の志向の一覧と社会制度の説明に「合計の軍事力が自国より上の敵と交戦中」「敵の陸上部隊が領土に侵入中」。
  - 社会制度をやめると、劣勢のときに得た志向は消える。今いるユニットの昇進は残り、新しいユニットには付かない。

## `TRAIT_TEST_WITHDRAWAL`（検証用志向（退却））・`CIVIC_TEST_WITHDRAWAL`（検証用社会制度（退却））

- 2026-12-24（複製元なし / 検証用社会制度（劣勢・蛮族））。昇進の `iFlatlandWithdrawal` の確認用。社会制度は労働の区分で、`TRAIT_TEST` か `TRAIT_TEST_AI` があれば採用でき、採用している間だけこの志向を持つ。
- 全戦闘ユニットに `PROMOTION_TEST_WITHDRAWAL`（`docs/test-data-other.md`）を配る。
- 確認:
  - 戦士を選んで、平地にいる敵にカーソルを合わせると、勝率の説明に退却の確率が出る（負ける確率の 60%）。丘陵・森林・ジャングルの敵では出ない。
  - 平地の強い敵を何度か攻撃すると、およそ 6 割は負けずに撤退し、経験値が 5 増える（蛮族が相手でも増える）。
  - 昇進の説明に「平地の敵を攻撃するとき退却のチャンス+60%」と、撤退で経験値 +4 の行が出る。
  - 自分が攻撃されたときと、船から上陸攻撃したときは撤退しない。
  - 昇進は、採用したあとに作ったユニットだけに付く。社会制度をやめると、今いるユニットの昇進は残り、新しいユニットには付かない。セーブしてロードしても同じ値。

## `TRAIT_TEST_FOOD_PRODUCTION`（検証用志向（食料による生産））・`CIVIC_TEST_FOOD_PRODUCTION`（検証用社会制度（食料による生産））・`CIVIC_TEST_FOOD_BUILDINGS`（検証用社会制度（食料による建造））

- 2026-12-24（複製元なし / 検証用社会制度（無償の市民））。志向と社会制度の `FoodProduction` の確認用。どちらの社会制度も労働の区分で、`TRAIT_TEST` か `TRAIT_TEST_AI` があれば採用できる。
- 食料による生産: 採用している間だけ、この志向（`bUnits`・`bWorldWonders`）を持つ。社会制度そのものに `bNationalWonders`・`bProjects`。普通の建造物だけが入らない。
- 食料による建造: 社会制度そのものに `bBuildings` だけ。建造物（遺産も）だけが入り、ユニットとプロジェクトは入らない。
- 確認:
  - 「食料による生産」を採用して、世界遺産・国家遺産・プロジェクト・戦士や宣教師のどれを選んでも、都市画面の生産の欄が「食料 + 生産力」になり、人口の欄から成長のターン数が消える。完成までのターン数が、採用する前より短い。
  - 生産のバーの内訳に「（食料の記号）+N により（生産力の記号）+N」。食料の分に % は掛からない。
  - 次のターンに、生産が「生産力 + 余った食料」だけ増え、貯めた食料は変わらない。
  - 兵舎などの普通の建造物に変えると、すぐに成長に戻る。市民も割り当て直される。
  - 「食料による建造」に変えると、逆に兵舎と世界遺産で食料を使い、ユニットでは成長する。
  - 社会制度の画面とペディアに「余った（食料の記号）もユニット, 世界遺産の（生産力の記号）になる（その間、都市は成長しない）」。
  - 社会制度をやめると、世界遺産を作っている途中でも普通の生産に戻る。
  - セーブしてロードしても同じ。
  - AI（検証用 AI 文明。世界遺産を好む指導者）: 人口 4 未満で育つ都市は世界遺産を始めず、小さい都市でも守備のユニットは作る。

## `TRAIT_TEST_SEA_NOMAD`（検証用志向（海の遊牧））・`CIVIC_TEST_SEA_NOMAD`（検証用社会制度（海の遊牧））

- 2026-12-15。`RelocateWaterRanges` と `BonusCountYields` の確認用（複製元なし / 検証用社会制度（迷宮））。
- 社会制度（法律の区分）を採用している間だけ、この志向と検証用志向（遊牧）の 2 つを持つ（移動のプロジェクトと、資源を吸収する施設も使える）。
- `RelocateWaterRanges`: 帆走 1、光学 2、天文学 3。
- `BonusCountYields`（使える資源 1 個につき）: 食料系（小麦・トウモロコシ・米・牛・豚・羊・鹿・魚・蟹・貝）食料 +1.5、鉱山系（金・銀・宝石・銅・鉄・石炭・アルミニウム・ウラン・石・大理石・石油・馬）生産力 +3、そのほか（バナナ・香辛料・砂糖・絹・染料・香料・ワイン・毛皮・象牙・鯨）商業 +7。
- 確認:
  - 帆走の前は、水を越える方向が生産の一覧に出ない。帆走で 1、光学で 2、天文学で 3 タイルの水を越える方向が出る。
  - 移動を生産中の都市を選ぶと、移転先が緑で塗られ、都市圏が緑の枠で囲まれる。
  - 完成すると別の島へ移る（守備兵も一緒）。
  - 使える資源があると、都市の産出の内訳に「資源の個数」が出る（食料は端数を切り上げ。1 個で +2、2 個で +3）。
  - 吸収した資源（検証用施設（焼畑・露天掘り））も数に入り、移動しても残る。

## `TRAIT_TEST_WRAP`（検証用志向（端のループ））・`LEADER_TEST_WRAP`（検証用指導者（端のループ））・`CIVIC_TEST_WRAP`（検証用社会制度（端のループ））

- 2026-12-15。`MapWrap`（`bWrapX` 1・`bWrapY` 1・`bMeltIce` 1）の確認用（複製元なし / 検証用指導者（普通））。指導者の志向はこの志向だけ（性格はガンジーのまま）。
- `CIVILIZATION_TEST` の指導者に入れてある。
- 検証用社会制度（端のループ）: 2026-12-15。複製元: 検証用社会制度（迷宮）（法律の区分）。ボタンは `CIVIC_NATIONHOOD` と同じ。採用している間は `FreeTraits` で `TRAIT_TEST_WRAP` を得る（ゲームの途中の切り替えの確認用）。
- 確認: 検証用文明・検証用指導者（端のループ）で**新しいゲーム**を始める（地図スクリプトは大陸など。既存のセーブには効かない）。
  - 志向の説明文に「マップの東西の端がつながる」「マップの南北の端がつながる」が出る。
  - 地図の北端・南端のユニットが反対側へ進める。ミニマップと画面のスクロールも端でつながる。南北がつながる地図には氷河が置かれず、北の雪原と南の雪原が隣り合う。
  - 検証用指導者など、この志向を持たない指導者だけのゲームでは、BtS どおり南北はつながらない。
  - ゲームオプション「指導者制限なし」で AI の枠にこの指導者を指定すれば、人間の指導者が志向を持たなくても地図がつながる（全員に効く）。
- 確認（ゲームの途中の切り替え）: 検証用文明・**検証用指導者**（志向なし）で、地図スクリプトの端のつながりを「なし」にした新しいゲーム（大陸など。東西の端に氷がない）。
  - 検証用社会制度（端のループ）を採用すると「地図の東西の端がつながりました」「地図の南北の端がつながりました」が出る。東の端の先へ画面をスクロールできるか、継ぎ目の地形、ミニマップ、端をまたぐユニットの移動と経路の表示を見る。
  - 別の法律の社会制度に戻すと「つながりがなくなりました」が出て、端で止まるようになる。
  - 端の近くの都市は、市民が付け直される。国境は、つなぐとターンの終わりに継ぎ目の向こうへ広がり、つながりを切るとすぐに消える。
  - 氷（`bMeltIce`）: 採用すると「地図の氷が解けました」も出て、北端と南端の近くの氷（地図スクリプトが置いたもの）がすべて消える。元に戻すと「地図の氷が戻りました」が出て、同じ場所に氷が戻る。
- 確認（シナリオ）: シナリオ `Claude_Test_Wrap`（`tools\make_wrap_test_map.py`。シングルプレイ → シナリオをプレイ）。2026-12-15。
  - 地図: 24×16、端のつながりなし。東端の 2 列は平原、南端の 2 行はツンドラ（継ぎ目の向こうのタイルを見分けるため）。x 3〜11 の北端と南端の 3 行ずつは海（沿岸。北の海と南の海）で、端の行は氷（南北がつながらない地図の地図スクリプトと同じ）。北の海は x 5〜7 の氷で東西に仕切られ、(6,14) の 1 タイルの水だけを氷が囲む（すき間。Northgate から西へ 6 タイル）。南の海は (6,1) も氷。
  - プレイヤー: 検証用 AI 文明（`LEADER_TEST_NORMAL`。社会制度を毎ターン変えられる。資金 1000：研究 100% だと毎ターン赤字になり、資金 0 ではストライキでユニットが解散させられるため）。西端の隣に首都 Westgate（文化圏 3）、東端の隣に Eastgate（文化圏 2。Westgate とは継ぎ目をまたぐ道だけでつながる）、北端の隣に Northgate（文化圏 3。北の海の東側に面する）。斧兵 2 体と、西端と北端に斥候。北の海の東側にガレー船 2 隻（Northgate から西へ 2 タイルと 4 タイル）。
  - インド（`LEADER_TEST_WRAP`。この志向を持つ）は戦士 1 体だけで、斧兵の東隣にいる。
  - 開始時: インドが生きているので「地図の東西の端がつながりました」「南北の…」「地図の氷が解けました」が出る（ゲームの開始時の計算。画面に出なければイベントログ（Ctrl+Tab）を見る）。北の海と南の海の氷がすべて消え、2 つの海が継ぎ目でつながる。Westgate の都市圏に東端の平原、Northgate の都市圏に南端のツンドラが入る。Westgate と Eastgate の間に交易路がある。
  - ガレー船を動かす: Northgate から 4 タイルの船を西へ 2 タイル進めて、すき間に入れる。2 タイルの船は北端の行へ進め、継ぎ目をまたいで南の海の南端の行へ入れる。
  - 1 ターン進める: Westgate と Northgate の国境が継ぎ目の向こうへ広がる。
  - インドに宣戦し、斧兵で戦士を倒す: インドが滅び、「つながりがなくなりました」が出る。継ぎ目の向こうの国境がすぐに消え、都市圏から継ぎ目の向こうのタイルが外れ、交易路がなくなる。「地図の氷が戻りました」も出て、氷が元の場所に戻る。すき間の船は北の海の東側へ、南端の行の船は南の海の内側へ移り、それぞれ「ガレー船は氷に閉じ込められないよう移動しました」が出る（ユニットは消えない）。
  - 検証用社会制度（端のループ）を採用する: 「つながりました」が出て、継ぎ目の向こうの国境がすぐに戻る（タイルの文化が残っている）。交易路も戻る。氷がまた解ける。
  - 次のターンに元の法律の社会制度に戻す: 「つながりがなくなりました」「地図の氷が戻りました」が出る。氷の上や氷に囲まれた水にいる船は外の海へ移る。

## `TRAIT_TEST_EDGE`（検証用志向（端を越えるユニット））

- 検証用社会制度 `CIVIC_TEST_EDGE` は、動作確認の後に削除した（2026-12-26）。志向は残すので、下の社会制度を使う手順は、同じように `FreeTraits` で志向を与える社会制度を作れば再現できる。
- 2026-12-25。`MapWrap/bOwnerWrapX`・`bOwnerWrapY` の確認用（複製元なし / 検証用社会制度（端のループ））。艦船に、氷に入れる昇進 `PROMOTION_TEST_PASSAGE` を配る。社会制度（法律の区分）を採用している間だけ持つ（`FreeTraits`）。
- 2026-12-27: `bNoWrapX`・`bNoWrapY` を足した。下の手順の「端のつながりなし」の地図では違いは出ない。円筒の地図で社会制度を採用すると、全員の東西の端が切れ、戻しても切れたままになる。開始時の確認（地図の生成と通知）は、civ-design のジウスドラで行った（2026-12-29）。
- 確認（シナリオ）: シナリオ `Claude_Test_Edge` は削除した。以下はその内容と手順。
  - 地図は `Claude_Test_Wrap` と同じ（24×16、端のつながりなし、北端と南端に氷のある海）。人間は検証用 AI 文明で、都市も同じ（Westgate・Eastgate・Northgate）。インド（志向なし）は、南端の近くの (18,2) に都市 Southgate、南端の (16,0) に戦士。
  - 採用する前: 斥候（(0,12) と (14,15)）は端で止まる。画面も端で止まる。
  - 採用する: 画面が東西と南北の端の先へスクロールし、継ぎ目の地形がつながる。志向の説明文に「自分のユニットだけが、マップの東西の端を…」「南北の端を…」が出る。
  - 斥候が端を越えて反対側へ動く。移動先を端の向こうに指定したとき、経路の表示が端を越える近い方になる。端の近くにいるユニットは、端の向こうのタイルの霧を晴らす。
  - 北端の (16,15) の斧兵で、南端の (16,0) の戦士を攻撃できる（先に宣戦する）。勝つと南端へ進む。
  - ガレー船（(10,14)）が端の行の氷を通り、南の海へ抜ける。Northgate の開拓者と斧兵を乗せて、南の海から上陸できる。
  - 国境: 採用すると、東西の継ぎ目にあった国境の線が消える。次のターンに、Northgate の国境が北端を越えて南の海に出る。インドの国境は端で止まったまま。
  - 都市圏: Westgate の都市画面で、継ぎ目の向こうの列（東の端の列）のタイルに市民を置ける。Northgate は南の端の行にも置ける。産出が都市に入る。
  - 交易網: 採用するとすぐに、継ぎ目をまたぐ道で Westgate と Eastgate がつながり、都市画面に交易路が出る。インドの交易網は端を越えない。
  - 数ターン進めても、インドのユニットは端を越えてこない。
  - セーブして読み込んでも同じ（画面のつながり、端の向こうの視界）。
  - 元の法律の社会制度に戻す: 画面が端で切れ、端の向こうの視界・国境・市民の配置が消える。ユニットはその場に残る。

## `TRAIT_TEST_STACK`（検証用志向（固有を並べる））・`CIVIC_TEST_STACK`

- 2026-12-25。`Conquest/bLearnFromVassals`・`bStackUniques` の確認用（`bLearnUniqueUnits`・`bLearnUniqueBuildings` も持つ）。社会制度（法律の区分）を採用している間だけ持つ（`FreeTraits`）。
- 確認:
  - 固有のない種類: 学んだユニットと建物が普通のものと替わり、既存の建物は建て替わる（`bStackUniques` なしと同じ）。
  - 自国の固有がある種類の固有を持つ文明の都市を占領するか、属国にする: 「…固有のユニット・建造物を学んだ」が出て、都市画面の生産の一覧に両方が並ぶ。同じ都市に両方建てられ、両方の効果が都市の値に出る。ボタンの説明と、生産の完了時に出る選択肢も、正しい名前になる。
  - 属国が独立しても、学んだものは残る。
  - 都市を取られると、並んだ建物は相手の 1 つになる。
  - 元の法律の社会制度に戻すと、並べた固有は一覧から消え、採用し直すと戻る。セーブして読み込んでも同じ。

## `TRAIT_TEST_AIRLIFT`（検証用志向（空輸の制限））

- 検証用社会制度 `CIVIC_TEST_AIRLIFT` は、動作確認の後に削除した（2026-12-26）。志向は残すので、下の社会制度を使う手順は、同じように `FreeTraits` で志向を与える社会制度を作れば再現できる。
- 2026-12-25。`BuildingEffects/iAirlift` 1 と、`Airlift` の `iRange` 10・`CityCondition/bCoastal`・`bNoOcean`・`OceanTech`（天文学）の確認用。
- 確認: 沿岸の都市の陸上ユニットに空輸のボタンが出て、10 マス以内の沿岸の都市へ飛べる。内陸の都市、11 マス以上先、外洋の向こうの都市へは飛べない。天文学を得ると、外洋の向こうへも飛べる（10 マス以内）。都市ごとに 1 ターン 1 体。空港のある都市からは制限なし。

## `TRAIT_TEST_FOUNDED_TERRAIN`（検証用志向（建設で変わる地形））

- 検証用社会制度 `CIVIC_TEST_FOUNDED_TERRAIN` は、動作確認の後に削除した（2026-12-26）。志向は残すので、下の社会制度を使う手順は、同じように `FreeTraits` で志向を与える社会制度を作れば再現できる。
- 2026-12-25。`CityFoundedTerrains`（草原 → 砂漠、平原 → 草原。周囲 1 マス）と、共通関数 `grantNextBonus`（海外の都市か、首都から 5 マス以上の沿岸の都市に、香・香辛料を 2 つずつ）・`addRandomPromotion`（生産したユニットに、戦闘 I・掩護・衝撃のどれか）の確認用。
- 確認: 都市を建てると、都市と周囲 8 マスの地形が変わり、丘・森・資源は残る。山と他国の領土は変わらない。2 つ目と 3 つ目の都市で資源のメッセージが出て、交易網に 2 つずつ入る。ユニットを生産すると、昇進が 1 つ付いてメッセージが出る。

## `TRAIT_TEST_ERASE_RELIGION`（検証用志向（宗教を消す））・`CIVIC_TEST_ERASE_RELIGION`・`PROJECT_TEST_ERASE_RELIGION`

- 2026-12-25。`Religion/bNoStateReligion`、`ProjectInfo/bPrereqHolyCity`、共通関数 `offerReligionErasure`・`eraseHolyCityReligions`（建物 1 つに金 10、無政府 1 ターン、態度 -3）の確認用。社会制度（法律の区分）を採用している間だけ持つ（`FreeTraits`）。プロジェクトは費用 10・何度でも。
- 確認:
  - 採用すると国教がなくなり、宗教の画面で改宗できない。元の法律の社会制度に戻すと、前の国教に戻る。
  - 「検証用プロジェクト（宗教を消す）」は、聖都の生産の一覧にだけ出る。
  - 作ると、その聖都の宗教が全都市から消え、寺院・僧院・大聖堂・聖堂・宣教師がなくなり、壊した数 × 10 の金が入る。国教にしていた文明は 1 ターン無政府状態になり、態度に -3 の行が出る。使徒宮殿がその宗教のものなら、なくなる。
  - ほかの文明の聖都を占領すると、消すかを聞かれる。「見逃す」なら何も起きない。「焼き払え」のあと、都市を破壊しても維持してもよい。
  - 消えた宗教は、その技術を次に得た文明がいても創始されない。

## `TRAIT_TEST_STOP_WORLD`（検証用志向（世界を止める））・`CIVIC_TEST_STOP_WORLD`・`PROJECT_TEST_STOP_WORLD`

- 2026-12-25。`ProjectInfo/iStockPerEra`（1）・`iCostGrowthPercent`（50）と共通関数 `stopTheWorld`（1 ターン）の確認用。志向は効果を持たず、プロジェクトの条件（`PrereqOrTraits`）にだけ使う。社会制度（法律の区分）を採用している間だけ持つ（`FreeTraits`）。プロジェクトは費用 10。
- 確認:
  - 古代に作らずに古典時代に入ると「残り2回」になり、2 つの都市で同時に作れる。残りがなくなると、どの都市の一覧からも消え、次の時代に入るとまた出る。セーブとロードのあとも同じ。
  - コストが 10、15、22 と上がる。
  - 2 つの都市で同じターンに完成させると、ほかの文明が 2 ターン止まる。
  - 完成した次の自分の番までに、ほかの文明と蛮族のユニットが動かない。次のターンには動く。相手の都市は 1 ターン無政府状態になる。
  - 属国と同じチームの文明は、ふつうに動く。
  - 戦争中に完成すると、メッセージ「敵の軍勢も動けません。攻めるなら今です！」も出る。
  - AI がこの志向を持つ場合（`TRAIT_TEST_AI`）、戦争中にだけ作る。
  - 説明文に「1つの時代につき1回分たまり、使わなかった分は持ち越す」「作るたびに生産コストが 50% ずつ増える（複利）」と「このプロジェクトが完成したとき: 〜」の行が出る（戦争中の Action の行は出ない）。

## `TRAIT_TEST_SPLIT_EMPIRE`（検証用志向（国を分ける））

- 検証用社会制度 `CIVIC_TEST_SPLIT_EMPIRE` は、動作確認の後に削除した（2026-12-26）。志向は残すので、下の社会制度を使う手順は、同じように `FreeTraits` で志向を与える社会制度を作れば再現できる。
- 2026-12-25。`SplitEmpire` の確認用（`bSameArea`・`bColonyArea`・`iRange` 4・`iMaxColonies` 3・`CivilizationTypes` に `CIVILIZATION_TEST_AI`）。社会制度（法律の区分）を採用している間だけ持つ（`FreeTraits`）。
- 確認:
  - 首都と同じ大陸に 2 つ以上の都市を持つと、内政アドバイザーに分離のボタンが出る。ボタンを押すと都市ごとの一覧が出て、最初の名前が選んだ都市、続く名前が一緒に移る都市。
  - 選ぶと新しい文明が属国として現れ、選んだ都市が首都になる。4 タイル以内の都市も移り、自分の首都のほうが近い都市は残る。都市のまわりのタイルの色も変わる。
  - 1 つ目の植民地は検証用 AI 文明になる（その文明がゲームにいないとき）。2 つ目からは BtS と同じく、未使用の文明から選ばれる。
  - 同じ大陸でもう一度分離できる。残った都市の「解放」の相手は、首都がいちばん近い植民地になる。
  - 植民地が 3 つになると分離できなくなる。1 つが滅ぶか離れると、またできる。
  - 1 都市だけの島も分離できる。
  - セーブとロードのあとも同じ。社会制度をやめると BtS の条件に戻る。

## `TRAIT_TEST_VASSAL_LOYALTY`（検証用志向（離れない属国））・`CIVIC_TEST_VASSAL_LOYALTY`

- 2026-12-25。`VassalLoyalty` の確認用（`bAllVassals` 1・`bNoIndependence` 1・`iAttitude` 3）。社会制度（労働の区分）を採用している間だけ持つ（`FreeTraits`）。
- 確認:
  - 属国の指導者の名前の説明に「宗主国の志向により、自分からは独立できない」と、態度 +3 の行が出る。
  - 態度の悪い属国に資源を要求しても断られない。
  - 社会制度をやめると、どちらの行も消える。

## `TRAIT_TEST_WONDER_REPLICA`（検証用志向（遺産の複製））

- 検証用社会制度 `CIVIC_TEST_WONDER_REPLICA` は、動作確認の後に削除した（2026-12-26）。志向は残すので、下の社会制度を使う手順は、同じように `FreeTraits` で志向を与える社会制度を作れば再現できる。
- 2026-12-25。`WonderReplica` の確認用（`iCostModifier` 50）。社会制度（法律の区分）を採用している間だけ持つ（`FreeTraits`）。
- 確認:
  - ほかの文明が建てた世界遺産が、その都市を見つけると都市の生産の一覧に戻る。説明に「世界遺産の複製: 生産コスト +50%」と出て、コストが 1.5 倍になっている。
  - 生産中の遺産をほかの文明が先に完成させても、（その都市を見つけていれば）ゴールドにならずに生産が続く。
  - 1 つの都市で複製を作っている間は、ほかの都市の一覧に出ない。完成すると、どの都市の一覧からも消える。
  - 使徒座聖堂と国連は出ない。
  - 社会制度をやめると、作りかけの複製はゴールドになる。

## `TRAIT_TEST_SUBMISSION`（検証用志向（降伏の勧告））・`CIVIC_TEST_SUBMISSION`

- 2026-12-25。`Submission` の確認用（`bBeforeWar` 1・`iPowerModifier` 100・`Abilities/bVassalStateTrading` 1）。社会制度（労働の区分）を採用している間だけ持つ（`FreeTraits`）。
- 確認:
  - 平和なときに AI との取引の画面を開くと、相手の側に「降伏」と「属国」が出る。断る相手は赤く、カーソルを合わせると理由が出る。
  - 軍事力が自分よりずっと低い相手は、態度が悪くても降伏に応じる。属国になり、指導者の名前の説明は戦争で降伏した属国と同じ。
  - 社会制度をやめると、平和なときの「降伏」が消える。
  - `TRAIT_TEST_AI` を持つ AI は、戦争を計画した相手に宣戦の前に降伏を求める（AI 観戦で見る）。

## `TRAIT_TEST_GREAT_PEOPLE_POOL`（検証用志向（首都に集まる偉人ポイント））・`CIVIC_TEST_GREAT_PEOPLE_POOL`

- 2026-12-25。`iGreatPeopleToCapitalPercent`（100）の確認用。社会制度（経済の区分）を採用している間だけ持つ（`FreeTraits`）。
- 確認:
  - 首都以外の都市で専門家を働かせると、ターンのたびに首都の偉人のバーが伸びる。
  - 首都以外の都市のバーは首都と同じ中身で、マウスオーバーに「この都市の偉人ポイントは、首都の〜に集まる」と出る。
  - 首都のマウスオーバーに「ほかの都市から、毎ターン +N」と出て、ターン数もその分を入れて減る。内政アドバイザーの偉人の列も同じ。
  - 偉人が、画面のターン数どおりに首都で生まれる。種類の割合に、ほかの都市の専門家の種類も入る。
  - 社会制度をやめると、都市ごとにたまる元の動きに戻る。

## `TRAIT_TEST_TECH_SHARE`（検証用志向（技術の共有））・`CIVIC_TEST_TECH_SHARE`

- 2026-12-25。`TechShare`（`iTeams` 2）の確認用。社会制度（宗教の区分）を採用している間だけ持つ（`FreeTraits`）。
- 確認:
  - 採用したとき、出会った文明のうち 2 つが持つ技術をすべて得る。
  - そのあとも、2 つ目の文明が得た技術や、新しく出会った文明で 2 つ目になる技術を、すぐに得る。
  - 社会制度をやめても、得た技術は残る。

## `TRAIT_TEST_TECH_SHARE_FRIENDS`（検証用志向（友好国の技術））・`CIVIC_TEST_TECH_SHARE_FRIENDS`

- 2026-12-25。`TechShare`（`iTeams` 1・`AttitudeThreshold` `ATTITUDE_CAUTIOUS`・`iMaxPerTurn` 1）の確認用。社会制度（宗教の区分）を採用している間だけ持つ（`FreeTraits`）。
- 確認:
  - ターンの始めに、態度が「用心している」（`ATTITUDE_CAUTIOUS`）以上の AI が知っている技術を、研究費の安いものから 1 つ得る。メッセージが出る。
  - 態度がそれより悪い文明だけが持つ技術は得ない。
  - 次のターンに、また 1 つ得る。

## `TRAIT_TEST_MULTIPLE_MASTERS`（検証用志向（複数の宗主国））・`CIVIC_TEST_MULTIPLE_MASTERS`

- 2026-12-25。`MultipleMasters`（`iMaxMasters` 3・`TechType` 神秘主義・`iTradeCommercePercent` 50・`bNoUnhappiness` 1・`iHappiness` 1・`iHealth` 2・`iMaxBonusMasters` 2）と、`bHumanCanBeVassal`・`iTributeDemandTurns` 10 の確認用。社会制度（労働の区分）を採用している間だけ持つ（`FreeTraits`）。
- 確認:
  - 神秘主義があれば、封建制を知らない AI との取引にも「属国になる」が出る。1 か国目の属国になったあとも、ほかの AI との取引に出る。3 か国の属国になると出なくなる。
  - 1 か国目で全都市の幸福 +1・衛生 +2、2 か国目で +2・+4、3 か国目では増えない。「他国の影響を減らさなければ」の不満は出ない。
  - 首都の商業の内訳に「宗主国の外国交易（志向）」が出る。宗主国と交易路がつながると増える。
  - 宗主国どうしが戦争になっても、どちらとも戦争にならず、取引の一覧に両方の属国の取引が残る。
  - 宗主国がほかの国と戦争になると、自分も加わる。もう片方の宗主国は加わらない。その宗主国との取引を解消すると、その国との戦争が終わる（もう片方がその国と戦争していなければ）。
  - 貢物の要求を断ると、その宗主国と戦争になり、残りの宗主国が味方で参戦する。

## `TRAIT_TEST_CAPITAL_BUILDING`（検証用志向（首都への建造物の効果））・`CIVIC_TEST_CAPITAL_BUILDING`

- 2026-12-25。`CapitalBuildingEffects`（兵舎: `iFreeSpecialist` 1・`iHappiness` 1・`iHealth` 2・生産 +2・文化 +3）の確認用。社会制度（宗教の区分）を採用している間だけ持つ（`FreeTraits`）。
- 確認:
  - 首都以外の都市に兵舎を 1 つ建てると、首都の無償の専門家が 1 人、幸福が 1、衛生が 2、生産が 2（内訳の「志向」）、文化が 3（内訳の「ほかの都市の建造物（志向）により」）増える。首都の兵舎は数えない。
  - 兵舎のある都市を失うと、その分が減る。
  - 遷都すると、新しい首都に移る。

## `TRAIT_TEST_RULE_CHANGES`（検証用志向（定数の変更））・`CIVIC_TEST_RULE_CHANGES`

- 2026-12-25。`RuleChanges` の確認用。30 個の定数をすべて変える。社会制度（経済の区分）を採用している間だけ持つ（`FreeTraits`）。
- 値: `CITY_HEAL_RATE` 20→50、`FRIENDLY_HEAL_RATE` 15→30、`NEUTRAL_HEAL_RATE` 10→20、`ENEMY_HEAL_RATE` 5→20、`MAX_FORTIFY_TURNS` 5→8、`FORTIFY_MODIFIER_PER_TURN` 5→10、`RIVER_ATTACK_MODIFIER` -25→0、`AMPHIB_ATTACK_MODIFIER` -50→0、`MAX_WITHDRAWAL_PROBABILITY` 90→100、`MAX_EXPERIENCE_PER_COMBAT` 10→20、`WARLORD_EXTRA_EXPERIENCE_PER_UNIT_PERCENT` 0→10、`SHIP_BLOCKADE_RANGE` 3→5、`MAX_CITY_DEFENSE_DAMAGE` 100→50、`CITY_DEFENSE_DAMAGE_HEAL_RATE` 5→10、`GREAT_PEOPLE_THRESHOLD_INCREASE` 50→25、`GREAT_GENERALS_THRESHOLD` 30→20、`GREAT_GENERALS_THRESHOLD_INCREASE` 50→25、`GOLDEN_AGE_UNITS_MULTIPLIER` 1→0、`FOOD_CONSUMPTION_PER_POPULATION` 2→1、`CITY_GROWTH_MULTIPLIER` 2→1、`HURRY_POP_ANGER` 1→0、`HURRY_ANGER_DIVISOR` 10→5、`MAXED_BUILDING_GOLD_PERCENT` 100→200、`UNIT_UPGRADE_COST_PER_PRODUCTION` 3→2、`OVERSEAS_TRADE_MODIFIER` 100→200、`TECH_COST_KNOWN_PREREQ_MODIFIER` 20→40、`MIN_REVOLUTION_TURNS` 5→1、`MIN_CONVERSION_TURNS` 5→1、`VASSAL_HAPPINESS` 1→2、`ESPIONAGE_EACH_TURN_UNIT_COST_DECREASE` 10→15。
- 確認:
  - 志向のペディアに 30 行出て、それぞれの値と「通常」の値が上と合っている。
  - 採用すると、都市画面の食料の消費が人口 × 1 に、成長に必要な食料が減る。
  - ユニットの回復のターン数が短くなる。守りを固めると 1 ターンに 10% ずつ、8 ターンまで増える。
  - 川越しと上陸の攻撃で、戦闘の予測にペナルティの行が出ない。敵が川越しに攻めてくるときは、−25% のまま。
  - 船の海上封鎖の範囲が 5 マスになる。封鎖したまま社会制度をやめると、範囲が 3 マスに戻り、外れた都市の交易路が戻る。
  - 自国の都市は、砲撃されても防御が半分までしか減らない。半分になると、敵の砲撃の対象にならない。
  - 人口を使う緊急生産のあと、不満が出ない。
  - 社会制度と国教を、変えた次のターンにまた変えられる。

## `TRAIT_TEST_OCCUPATION`（検証用志向（軍事占領））

- 検証用社会制度 `CIVIC_TEST_OCCUPATION` は、動作確認の後に削除した（2026-12-26）。志向は残すので、下の社会制度を使う手順は、同じように `FreeTraits` で志向を与える社会制度を作れば再現できる。
- 2026-12-25。`Borders/Occupation` の確認用（`iTurnsAfterPeace` 3、`iTurnsWithoutUnit` 5、`bRetakeOnEnter` 1）。社会制度（法律の区分）を採用している間だけ持つ（`FreeTraits`）。
- 確認:
  - 戦争中、敵の領土でターンを終えた戦闘ユニットのタイルが、次のターンに自国の色になる。「〜の土地を N タイル占領しました」が 1 行出る。都市・水・無主の土地は変わらない。
  - ユニットが離れても残るが、いないまま 5 回ターンが終わると返る。タイルの説明に残りのターン数。戻ってきて立てば数え直し。
  - 敵の戦闘ユニットが占領地に入ると（通り抜けるだけでも）、すぐに元の持ち主の色に戻り、「取り返しました」のメッセージが出る。
  - 離れている間も、タイルの説明に「占領地（元は〜の土地）」。敵の都市はそのタイルで働けない。
  - 資源のあるタイルを占領して、道が自国の都市につながると、資源が手に入る。
  - 占領地に敵の戦闘ユニットだけがいてターンが終わると、元の持ち主に戻る。
  - 講和すると、タイルの説明に「あと N ターンで返る」が出て、3 ターン後に返る。
  - 社会制度をやめると、次のターンに返る。
  - セーブとロードのあとも同じ。
  - AI: 社会制度を採用した AI 文明（または `TRAIT_TEST_AI` に一時的に `Borders/Occupation` を足した検証用 AI 文明）が、戦争中に 1 部隊ずつ敵の土地に広がる。土地を取られた AI が取り返しに来る。

## `TRAIT_TEST_SIEGE`（検証用志向（包囲））・`CIVIC_TEST_SIEGE`

- 2026-12-25。`Siege` の確認用（`iMaxOpenPlots` 1・`iSurrenderTurns` 3・`iGarrisonDamage` 20・`iGarrisonDamageLimit` 50）。社会制度（労働の区分）を採用している間だけ持つ（`FreeTraits`）。
- 確認:
  - 戦争中の敵の都市の説明に「周囲で続けて空いているタイル」が出る。内陸の都市の周囲に、1 つおきに 4 部隊を置くと 1 になる。
  - ターンを終えると包囲のメッセージが出る。都市の説明に、包囲している文明と開城までのターン数が出る。
  - 都市は都市のタイルでしか働かず、食料が減っていく。中のユニットは回復しない。
  - 食料が尽きると、人口が毎ターン 1 減り、守備隊の HP が 20% ずつ、50% まで減る。3 ターン後に開城し、残った人口と建造物のまま手に入る。一番強いユニットが入城する。
  - 途中で 2 タイル続けて空けると、包囲が解け、ターン数が 0 に戻る。
  - 沿岸の都市では、海のタイルに船を置くか海上封鎖をしないと、周囲がふさがらない。
  - 自分の都市が囲まれたとき、囲む部隊を 1 つ倒して 2 タイル空けると、ターンの終わりの前に食料が入るようになる。
  - AI: 志向を持つ AI の軍が、強攻できない都市の周囲に散らばって待つ。囲まれた AI の守備隊が打って出る。

## `TRAIT_TEST_KNOWLEDGE`（検証用志向（征服の知識））

- 検証用社会制度 `CIVIC_TEST_KNOWLEDGE` は、動作確認の後に削除した（2026-12-26）。志向は残すので、下の社会制度を使う手順は、同じように `FreeTraits` で志向を与える社会制度を作れば再現できる。
- 2026-12-25。`Conquest/Knowledge` の確認用（`bTech` 1・`iResearchPerPopulation` 10・`iResearchBuildingCostPercent` 50・`iResearchCulturePercent` 20）。社会制度（法律の区分）を採用している間だけ持つ（`FreeTraits`）。
- 確認:
  - 他国の都市の説明に「征服すると技術を 1 つ得る（候補 N）」が出る。自分が一度でも持った都市には出ない。
  - 征服すると、技術を選ぶ画面が出る（破壊するか残すかの画面とは別）。選んだ技術を得て、メッセージが出る。候補が 1 つなら、画面なしで得る。
  - 相手の技術をすべて知っているとき、または蛮族の都市では、研究を得る。量は 人口×10 + 建造物の費用の 50% + 文化の 20%（標準の速度）。
  - 取り返された都市をもう一度征服しても、何も得ない。
  - 都市を焼き払っても得る。
  - AI: 社会制度を採用した AI が都市を征服すると、画面なしで技術を得る。

## `TRAIT_TEST_PYTHON_API`（検証用志向（Python の関数））・`CIVIC_TEST_PYTHON_API`（検証用社会制度（Python の関数））

- 2026-12-17。Python から仕組みを動かす関数 12 個の確認用（複製元なし / 検証用社会制度（端のループ））。社会制度（経済の区分）を採用している間だけ持つ（`FreeTraits`）。
- `LendLease/bLendLease` を持つ（`lendLease` に要る）。`Help` に手書きの説明。
- `PyOnGained`（得たとき 1 回）: `testPythonApiGained`。最初に出会った平和な AI について、ログ（`[検証] 関数名: 結果`）を出しながら次を呼ぶ。
  - `lendLease`: 首都の最初の自分のユニットを送る（`sent True`）。
  - `changeLiberationAttitude`: その AI の自分への態度 +3（`0 -> 3`）。
  - `gainBasicTraitsOf`: その AI の基本の志向を 1 つ得る（`traits 4 -> 5` などと、志向を得たメッセージ）。
  - `joinPlayer`: その AI の都市の外の陸のユニット 1 体が自分のユニットになる（位置と新しい持ち主）。
  - `excommunicate`: その AI を `VOTE_EXCOMMUNICATE` と使徒宮殿で破門する（無政府期間 2、宗教があれば不満 3 と残りターン）。
  - 段階 B（2026-12-17）: 自分を `VOTE_TEST_HOLY_WAR` で破門する（共通関数 `excommunicate`。不満 1・態度 −1、無政府期間なし。メッセージ「〜から破門された」）。
  - 段階 B: 自分の国教で、その AI への十字軍を始める（共通関数 `startCrusade`。自分が宣戦する。`startCrusade: True, turns 10` と、参加国の自分に `TRAIT_TEST_HOLY_WAR_CRUSADER`、その AI に `TRAIT_TEST_HOLY_WAR_TARGET` のログ）。
  - 段階 B: その AI が、首都にある国教以外の宗教で自分への十字軍を始める（`bDeclareWar` なし。すでに戦争中なので参加国になる）。その宗教を国教にすると終わる（`bEndOnConversion`）。首都に国教以外の宗教がなければ、ログだけ。
- `PyOnLost`（失ったとき）: わざと誤った式 `gainGold(pPlayer, 1 / 0)`（2026-12-20）。社会制度をやめると、赤い文字で「XML の式の誤り: TRAIT_TEST_PYTHON_API の PyOnLost: ZeroDivisionError: …」が 1 回だけ出る。
- `PyOnBeginTurn`（毎ターン）: `testPythonApiTurn`。
  - 首都のタイルの壁をゲームのターン数で 4 段階に変える: 北と東を置く（`walls 3`）→ タイルの壁を消す（`clearLabyrinthWalls`、0）→ 南と西を置く（12）→ プレイヤーの壁を消す（`clearLabyrinth`、0）。
  - 自分のタイルの変化する施設（検証用施設（焼畑など））をすべて変化させる（`transformImprovement`、施設の前後と True）。
  - 十字軍の状態を出す（`crusade: 名前: turns, religion, crusaders`）。ゲームのターン数を 4 で割った余りが 3 のターンに、自分以外への十字軍を終える（`endCrusade`。段階 A では毎ターン終えていた）。
  - 余りが 1 のターンに、自分の破門を解く（`liftExcommunication`。メッセージ「〜の破門が解かれた」）。
- 確認: 検証用文明・検証用指導者で、志向を持つ普通の AI（日本など）と出会ってから、社会制度を採用する。段階 B の十字軍と破門を見るには、国教を持ち、首都に別の宗教も入れておく。

## `TRAIT_TEST_HOLY_WAR_CRUSADER`（検証用志向（聖戦の十字軍））・`TRAIT_TEST_HOLY_WAR_TARGET`（検証用志向（聖戦の標的））・`VOTE_TEST_HOLY_WAR`（検証用の聖戦）

- 2026-12-17。V3 の段階 B の `VoteInfo/Crusade` の `CrusaderTraits`・`TargetTraits`・`bEndOnConversion` と、Python から始める十字軍・破門の確認用（複製元なし）。
- 決議 `VOTE_TEST_HOLY_WAR`: `VOTE_TEST_CRUSADE` の複製。`DiploVotes` が空なので提案されない（`TRAIT_TEST_PYTHON_API` が Python から使う）。値は `docs/tags/vote.md` の `VoteInfo/Crusade`。
- `TRAIT_TEST_HOLY_WAR_CRUSADER`: 参加国が持つ。大将軍の出現率 +100%。`PyOnGained`・`PyOnLost` で、人間のプレイヤー全員にログ（`[検証] PyOnGained: 志向: 名前`）。
- `TRAIT_TEST_HOLY_WAR_TARGET`: 異教徒が持つ。国内の大将軍の出現率 +100%。ログは同じ。
- `Help` に手書きの説明。

## `TRAIT_TEST_PYTHON_WRAP`（検証用志向（Python の端のループ））・`CIVIC_TEST_PYTHON_WRAP`（検証用社会制度（Python の端のループ））

- 2026-12-17。V3 の段階 B の `CyMap.setExtraWrap`（共通関数 `setMapWrap`）の確認用（複製元なし / 検証用社会制度（Python の関数））。社会制度（法の区分。`CIVIC_TEST_WRAP` と同じ区分なので、志向の `MapWrap` とは同時に持てない）を採用している間だけ持つ。
- `PyOnBeginTurn`（毎ターン）: `testPythonWrapTurn`。ゲームのターン数を 4 で割った余りで、0 東西をつなぐ → 1 南北をつなぐ → 2 氷だけ解かす → 3 どれもなし（ログに引数と `CyMap.isWrapX`・`isWrapY`）。
- `PyOnLost`: `testPythonWrapLost`。どれもなしに戻す。
- `Help` に手書きの説明。

## `TRAIT_TEST_PYTHON_INDEPENDENCE`（検証用志向（Python の独立戦争））・`CIVIC_TEST_PYTHON_INDEPENDENCE`（検証用社会制度（Python の独立戦争））

- 2026-12-17。V3 の段階 B の `CyPlayer.setIndependenceMaster`（共通関数 `setIndependenceMaster`）と `declareIndependence` の確認用（複製元なし / 検証用社会制度（Python の関数））。社会制度（労働の区分）を採用している間だけ持つ。
- `PyOnGained`・`PyOnBeginTurn`: `testPythonIndependence`。属国で、独立戦争の相手がいない（状態 0 か 3）なら、宗主国を独立戦争の相手にする（黄金期は 100・150・200%。ログ `setIndependenceMaster: True, master, state 1`）。状態 1 なら、すぐ独立戦争を宣言する（ログ `declareIndependence: True, state 2`）。属国になるのと社会制度の採用はどちらが先でもよい。
- 確認: 検証用文明（`TRAIT_TEST` の `bHumanCanBeVassal`）で、AI に外交で属国にしてもらう。
- `Help` に手書きの説明。

## `TRAIT_TEST_ACTIONS`（検証用志向（Actions））・`CIVIC_TEST_ACTIONS`（検証用社会制度（Actions））

- 2026-12-20。V3 のトリガーの段階 A の `Actions` の確認用（複製元なし / 検証用社会制度（Python の端のループ））。社会制度（法の区分。検証用文明だけが使える）を採用している間だけ持つ。
- Action は 15 個。数値がすべて違うので、メッセージの数でどれが動いたか分かる:
  - `OnGained`: 資金 +11（`iMaxTimes` 1 なので、採用し直しても 1 回だけ）
  - `OnLost`: 資金 +12
  - `OnBeginTurn`: 資金 +13（`iEveryTurns` 3）／平和のとき 50% で資金 +14（`bAtPeace`・`iChance`）
  - `OnCityFounded`: 防壁・灯台（海沿いだけ）・労働者 1 体。`Message` に手書きの文（`[検証] Message: …`）
  - `OnCityGrowth`: 2 回に 1 回（`iEveryTimes`）、食料 +5 と 4 ターンの幸福
  - `OnBuildingBuilt`: 兵舎・穀物庫で人口 +1 と文化 +15
  - `OnUnitBuilt`: 首都で戦士を訓練すると斥候 2 体（1 ターンに 1 回）
  - `OnImprovementChanged`: 海沿いのすべての都市に生産 +7（`Target` と `Do/CityCondition`）
  - `OnTechAcquired`: 研究 +16 と偉人ポイント +17（大預言者）。`SpeedScale` が `Research`（偉人ポイントも同じ倍率）
  - `OnUnitKilled`: 蛮族以外を倒すと半分の長さの黄金時代と、大将軍の経験ポイント +2（`bBarbarian` 0）
  - `OnWarDeclared`: 自分からの宣戦で、相手の資金 -18 と首都の人口 -1（`OPPONENT`）／どちらからの宣戦でも、攻撃志向を 5 ターン
  - `OnCivicChanged`: `PyCondition` と `Do/Python`（ログ `[検証] Do/Python: 前の制度 → 新しい制度`）。`Message` は `NONE`
  - `OnUnitPromoted`: 資金 +19（`bHidden` なので説明文に出ない）
- 説明文は自動（`Help` なし）。

## `TRAIT_TEST_EVENTS`（検証用志向（ユニットの Actions））・`CIVIC_TEST_EVENTS`（検証用社会制度（ユニットの Actions））

- 2026-12-20。V3 のトリガーの段階 B の、ユニットと昇進の `Actions` の確認用（複製元なし / 検証用社会制度（Actions））。社会制度（法の区分。検証用文明だけが使える）を採用している間だけ持つ。
- Action は 2 個:
  - `OnGained`: 首都に `UNIT_TEST_EVENTS` を 3 体（1 回だけ）
  - `OnCombatWon`: レベル 2 以上の白兵戦ユニットが勝つと、そのユニットに経験値 +4 と衛生兵Ⅰ（志向からユニットへの効果。`UnitCondition`）
- `UNIT_TEST_EVENTS` の前提の志向（採用している間だけ生産できる）。ユニットと昇進の側は `docs/test-data-other.md`。
- 社会制度の `Actions`（段階 C1。2026-12-20）: `OnAdopt` 資金 +41／`OnRevoke` 資金 +42／`OnBeginTurn` 3 ターンごとに資金 +43。Python のフック `PyOnAdopt`・`PyOnRevoke`・`PyOnBeginTurn`（5 ターンごと）は `[検証] …` と出る。
- `BUILDING_TEST_EVENTS` の前提の志向（採用している間だけ建てられる。`docs/test-data-other.md`）。
- 説明文は自動（`Help` なし）。

## `TRAIT_TEST_SPOILS`（検証用志向（戦利品））・`CIVIC_TEST_SPOILS`（検証用社会制度（戦利品））

- 2026-12-22。昇進の `CombatSpoils/CostCommercePercents`・`iExperiencePercent`・`bUpgradeToLoser`、`CombatPromotions/iStealCount` の確認用（複製元なし）。検証用社会制度（戦利品）`CIVIC_TEST_SPOILS`（法律の区分。`CIVIC_TEST_EVENTS` の複製で、フックと `Actions` なし。検証用志向・検証用 AI 志向で採用できる）を採用している間だけ持つ。
- 白兵のユニットに `PROMOTION_TEST_SPOILS`、弓兵に `PROMOTION_TEST_SPOILS_ONE`（`docs/test-data-other.md`）。生成のときに付くので、採用の前からいるユニットには付かない。
- 確認: 社会制度を採用してから、ワールドビルダーで自分の戦士・剣士・弓兵と、昇進を何段か付けた相手の斧兵・剣士・メイスマン（剣士のアップグレード先）などを置いて戦う。
  - アップグレードの先（ペディアの「アップグレード先」を何段たどってもよい）の種類を倒すと、その種類に変わる。例: 剣士がメイスマンを倒すとメイスマンに変わる。アップグレードの先にない種類（弓兵など）を倒しても変わらない。
  - 勝つと「倒した相手から N（商業の記号）を得た」が 4 つ出る（金・研究・文化・諜報）。白兵が剣士（標準の速度でコスト 40）を倒すと、金 4・研究 20・文化 8・諜報 12。
  - 相手の経験値がそのまま足され、昇進が全部付く（戦闘術Ⅰ → Ⅱ → Ⅲ の順のメッセージ）。弓兵は 1 個だけ（系統の一番手前）。
  - 昇進の説明に 4 種類の行が出る。

## `TRAIT_TEST_FOLLOW_BORDERS`（検証用志向（国境の伸び））・`TRAIT_TEST_FOLLOW_RANGE`・`CIVIC_TEST_FOLLOW_BORDERS`

- 2026-12-30。`Borders/ExtendAlong` の確認用。`TRAIT_TEST_FOLLOW_BORDERS` は森林・道路・鉄道、長さは文化圏と同じ。`TRAIT_TEST_FOLLOW_RANGE` はジャングル、`iRange` 4（社会制度なし。自動テストだけで使う）。`CIVIC_TEST_FOLLOW_BORDERS`（労働の区分）は、手で確かめるために前者を与える。
- 自動テスト: `followBorders`（伸び・切断・ロード・インドとの取り合い・都市の破壊・志向を失う）と `textsFollowBorders`（説明文）。
- 手で見るとき: 社会制度を採用 → 首都から森林か道路を文化圏の外まで並べる → 次のターンに国境が伸びる。森を切ると、その先がすぐ戻る。

## シナリオ `Claude_Test_V3`（2026-12-22〜24 に足した機能をまとめて確認）

- `tools\make_v3_test_map.py` が書く。シングルプレイ → シナリオをプレイ。1 つの地図・10 ターン足らずで、次の機能を見る: `iAIWeight`・`iAIValue`・指導者の好き嫌い・`iNonMilitaryProductionModifier`・`ImprovementSpecialistThresholds`・`SpecialistGreatPeoplePoints`・`IgnoreTechPrereqs/Techs`・`RivalTechCosts`・`SmuggleBonuses`。それぞれの細かい確認は各項目を見る。
- 地図: 26×14、蛮族とランダムイベントなし。看板の数字は下の手順の番号。
- 人間: 検証用 AI 文明・徳川家康。仏教が国教で、検証用社会制度（維持費）を採用中。資金 10。首都 Testburg は労働者を生産中で、小麦とトウモロコシの農場、普通の農場、鉱山 2 つがある。大科学者と労働者が 1 体ずつ。
- インド: `LEADER_TEST_NORMAL`（好き嫌いと秘伝の技術）。絹（農園あり）と染料（施設なし）の上に、人間のスパイが 1 体ずついる。
- 検証用 AI 文明・マンサ・ムサ: 羅針盤を知っている。スパイ 2 体が、人間の香辛料（2 タイル）と香料（8 タイル）へ向かう。
- 手順（社会制度を変えるのは 2 回だけ。無政府状態はない）:
  1. 好き嫌い: 右下の得点表のインドにカーソルを合わせる → 「-3: 嫌いな社会制度（検証用社会制度（維持費））を採用している」「-4: 嫌いな宗教（仏教）を国教にしている」「-5: 嫌いな資源（小麦）を持っている」「+6: 好きな資源（トウモロコシ）を持っている」。
  2. 研究費の割り増し: 技術の画面で、羅針盤に「研究費 +150%（インドがこの技術を得るまで）」、畜産に「研究費 +40%（…）」。
  3. 密輸: 絹の上のスパイを選んで諜報のボタン → 「資源の密輸（検証用）」。カーソルを合わせると「絹をTestburgへ密輸します」。行うと首都の資源に絹が増え、絹のタイルと農園は残る。染料のスパイも同じ。
  4. 社会制度の画面で、法制度を「検証用社会制度（市民）」、労働制度を「検証用社会制度（秘伝の技術）」に、一度に変える。首都の画面で:
     - 生産のバーの内訳に「軍事以外のユニット建設のために +44%」。
     - 専門家が 2 人増える（農場 3 か所で 1 人、鉱山 2 か所で 1 人。市民は減らない）。
     - 大科学者を定住させると、偉人のバーが動き始める（毎ターン +5）。
  5. 前提技術なし: 技術の画面で、羅針盤と哲学をすぐに選べる（前提が予約に入らない）。マンサ・ムサとの取引の画面に羅針盤が出る（断られて赤い字のこともある）。
  6. AI の密輸: ターンを進めると、3 ターンほどで「敵スパイが我が国から香辛料を密輸しました！」、9 ターンほどで香料も。スパイが途中で捕まると出ない（1 回につき 1 割ほど）。
  7. セーブ: ここでセーブしてロードし、首都の絹・染料が残ることを見る（借金の確認は 2026-12-26 に済んだので、手順から外した）。
  8. 重み: 法制度を「検証用社会制度（ユニットの Actions）」に変える。4 で増えた専門家 2 人と、偉人のポイント +5 が消える。労働者をオートにする（A キー）→ 都市の北の草原に「検証用施設（Actions）」を作る（1 つできるごとに資金 +76 と +80。農場を置き換えることもある）。南の平原には作らない。
- 期待と違った番号だけを教えてもらえばよい。

## `TRAIT_TEST_COMMANDER`（検証用：指揮官）・`TRAIT_TEST_TACTIC_CITY`・`TRAIT_TEST_TACTIC_HOME`・`CIVIC_TEST_COMMANDER`

- 2026-12-30。`Commander` の確認用。`CIVIC_TEST_COMMANDER`（労働の区分）が指揮官の志向を与える。
- 指揮官の志向: `OnGained` で「検証用指揮官」を首都に 1 体（1 ゲームに 1 回）。戦闘経験は 1 回の戦闘につき 1 まで。指揮下の昇進は 2 つの戦術の昇進（陸の兵科。`bStackHeldOnly`）。
- 普及の志向: 戦術の昇進を陸の兵科に配る（`bFreePromotionExistingUnits`）。城攻め = 都市攻撃 +20%、郷土防衛 = 自国の領土で +20%（値は仮）。
- 指揮官の志向の `CombatLevel`: 戦術を配り終えたあと、大将軍の代わりにレベルが上がる（+5%。大将軍は現れない）。
- 自動テスト: `commander`・`textsCommander`、写真は `screenCommander`。

## `TRAIT_TEST_COMBAT_LEVEL`（検証用：戦闘レベル）・`CIVIC_TEST_COMBAT_LEVEL`

- 2026-12-30。`CombatLevel` と AI の同行の確認用。`CIVIC_TEST_COMBAT_LEVEL`（労働の区分）が志向を与える。
- `CombatLevel`: +10%、2 回まで（大将軍は現れる）。`StackPromotions`: 大将軍と同じタイルの陸の兵科に検証用随行（移動力 +1・戦闘力 +25%）。
- 自動テスト: `combatLevel`、AI の同行は `escort`（指揮官の志向も与え、戦争で行軍させる）。

## `TRAIT_TEST_COMBAT_LEVEL_ACTIONS`（検証用：戦闘レベル（Actions））

- 2026-12-31。`bGreatGenerals` のない `CombatLevel`（+3%、レベル 4 まで）と、`Actions` の `iCombatLevel`: 志向を得ると +3、技術を得るたびに -2。社会制度は作らない。
- 自動テスト: `combatLevelActions`（大将軍を数えない・セーブとロード・0 で止まる）、説明文は `textsCommander`。

## `TRAIT_TEST_OLD_NAMES`（検証用：旧名のタグ）

- 2026-12-31。3.0 の名前のままのタグ（`docs/xml-tags.md` の「3.0 のあとで変えた名前」）を今も読めるかの確認用。**新しい名前に直さない**。値はタグごとに違い、`ProvokeWar` は `bProvokeWar` 0（無効）。だれにも与えない。
- 自動テスト: `oldNames`（読み込んだ値を Python の getter で見る）。

## `TRAIT_TEST_OUTPOST`（検証用：アウトバック）・`CIVIC_TEST_OUTPOST`

- 2026-12-31。`ImprovementInfo/bClaimsPlot`・`Outpost` の確認用。志向に効果はなく、`BUILD_TEST_OUTPOST` と `BUILD_TEST_CLAIM` の `PrereqOrTraits` に名前があるだけ。`CIVIC_TEST_OUTPOST`（労働の区分）が志向を与える。
- 自動テスト: `outpost`、制限のない `bClaimsPlot` は `claimsPlot`、AI が建ててつなぐかは `outpostAI`。

## `TRAIT_TEST_GOLD_RUSH`（検証用：ゴールドラッシュ）・`TRAIT_TEST_RALLY`（検証用：結束）・`TRAIT_TEST_WAR_EFFORT`（検証用：戦時体制）

- 2026-12-31。社会制度は作らず、自動テストが志向を直接与える。
- `TRAIT_TEST_GOLD_RUSH`: `Actions` の `OnImprovementChanged`（検証用アウトバック）→ `attractImmigrants(pPlayer, pPlot, 1, 1, …)`（メッセージはゴールドラッシュの文に替えてある）。自動テスト `attractImmigrants`。
- `TRAIT_TEST_RALLY`: `Actions` で、宣戦されたら（防衛協定による参戦は除く）6 ターン、征服した都市を解放したら 10 ターン、`TRAIT_TEST_WAR_EFFORT`（生産力 +44%）を得る。自動テスト `warEffort`、AI が解放するかは `liberateAI`。
- 指導者の性格: `LEADER_TEST_NORMAL` と `LEADER_TEST_SUCCESSION_2` の `Agendas`。自動テスト `agenda`。

## `TRAIT_TEST_TRADE_CULTURE`（検証用：交易路の文化）・`TRAIT_TEST_NATURAL_SPREAD`（検証用：宗教の自然な伝播）・`TRAIT_TEST_STATE_RELIGION_SPREAD`（検証用：国教の自然な伝播）・`CIVIC_TEST_TRADE_CULTURE`

- 2026-12-31。`CIVIC_TEST_TRADE_CULTURE`（労働の区分）が 3 つの志向を与える。
- `TRAIT_TEST_TRADE_CULTURE`: `iTradeRouteCulturePercent` 50、`bKeepTradeRoutesDuringWar`。
- `TRAIT_TEST_NATURAL_SPREAD`: `Religion/NaturalSpread` の `bIntoOwnCities`、宗教は 2 つまで。`TRAIT_TEST_STATE_RELIGION_SPREAD`: `bStateReligion`。どちらも `iChancePercent` 99900 で、つながっていれば次のターンに広まる。
- 自動テスト: `tradeCulture`・`keepTradeRoutes`・`naturalSpread`、説明文は `textsTradeAndReligion`。

## `TRAIT_TEST_TRANSIT_TRADE`（検証用：中継交易）・`TRAIT_TEST_TRANSIT_TRADE_LIMITS`（検証用：中継交易の上限）・`CIVIC_TEST_TRANSIT_TRADE`

- 2027-01-01。`CIVIC_TEST_TRANSIT_TRADE`（労働の区分）が `TRAIT_TEST_TRANSIT_TRADE` を与える。
- `TRAIT_TEST_TRANSIT_TRADE`: `TransitTrade` の `iTradeRoutePercent` 50、`bSupplyBonuses`、`iMaxBonuses` 1。
- `TRAIT_TEST_TRANSIT_TRADE_LIMITS`: 100%、`iMaxGold` 1、`bSupplyBonuses` なし。`iMaxCities` -1（上限なしになることの確認）。
- 自動テスト: `transitTrade`、説明文は `textsTradeAndReligion`（取引は `CyGame.implementDeal` で作る）。

## `TRAIT_TEST_INCOMING_TRADE`（検証用：交易の優先）・`TRAIT_TEST_INCOMING_TRADE_LIMIT`（検証用：外国からの交易路の上限）・`CIVIC_TEST_INCOMING_TRADE`

- 2027-01-02。`CIVIC_TEST_INCOMING_TRADE`（労働の区分）が `TRAIT_TEST_INCOMING_TRADE` を与える。
- `TRAIT_TEST_INCOMING_TRADE`: `IncomingTradeRoutes` の `bPreferred`、`iTradeRoutePercent` 50。
- `TRAIT_TEST_INCOMING_TRADE_LIMIT`: 100%、`iMaxGold` 1、`bPreferred` なし。
- 自動テスト: `incomingTradeRoutes`、説明文は `textsTradeAndReligion`。

## `TRAIT_TEST_CULTURE_VICTORY`（検証用：1都市の文化勝利）・`TRAIT_TEST_CULTURE_BANK`（検証用：首都に入る文化）・`TRAIT_TEST_LABORS`（検証用：功業）・`CIVIC_TEST_CULTURE_VICTORY`

- 2026-12-31。`CIVIC_TEST_CULTURE_VICTORY`（労働の区分）が 3 つの志向を与える。
- `TRAIT_TEST_CULTURE_VICTORY`: `CultureVictory`（1 都市、200%）、`iVictoryLandPercentChange` -10、`ExtraCultureLevels` 140% と 170%。自動テスト `cultureVictory`。
- `TRAIT_TEST_CULTURE_BANK`: `iTradeRouteCultureToCapitalPercent` 50。自動テスト `cultureBank`。
- `TRAIT_TEST_LABORS`: `Actions` の目標が 6 つ（3 つ目の技術で資金 10、鹿のキャンプ 2 つで農耕志向、宗教が 2 つある都市で騎馬志向、レベル 3 のユニット（昇進か 4 回の勝利）、90% の航海、両方の志向で資金 1000）と、両方の志向で海洋志向を得る `ConditionalFreeTraits`。`bActionProgressScreen` 1。自動テスト `labors`、画面は `screenActionProgress`。
- 説明文は `textsCultureVictory`、画面は `screenCultureVictory`（`-Cases SCREENS`）。
- 基本志向の `TRAIT_AGRICULTURAL`・`TRAIT_EQUESTRIAN` は自動テスト `newBasicTraits`。

## `TRAIT_TEST_PASSIVE_ESPIONAGE`（検証用：常時の諜報）・`CIVIC_TEST_PASSIVE_ESPIONAGE`

- 2027-01-01。`CIVIC_TEST_PASSIVE_ESPIONAGE`（労働の区分）が志向を与える。
- 値: 毎ターン、出会っている文明それぞれへの諜報ポイント +50（`PyOnBeginTurn`）。
- この志向だけが使えるパッシブの任務が 3 つ: `ESPIONAGEMISSION_TEST_SEE_HIDDEN_ATTITUDE`（50）・`_WONDER_PRODUCTION`（75）・`_WAR_PLANS`（150）。
- `TRAIT_TEST` は `Reveal` を持つので、この確認には使わない（ポイントがなくても見える）。
- 自動テスト `textsPassiveEspionage`、画面は `screenPassiveEspionage`（`-Cases SCREENS`）。

## `TRAIT_TEST_EXTRA_TRAINED`（検証用：追加のユニット）・`TRAIT_TEST_EXTRA_TRAINED_ALL`（検証用：追加のユニット・全種類）・`CIVIC_TEST_EXTRA_TRAINED`

- 2027-01-02。`ExtraTrainedUnits` の確認用。`CIVIC_TEST_EXTRA_TRAINED`（労働の区分）が `TRAIT_TEST_EXTRA_TRAINED` を与える。
- `TRAIT_TEST_EXTRA_TRAINED`: 騎乗ユニット（兵科）は 1 体付き、経験値 50%。戦士（ユニットの種類）は 3 体ごとに 2 体付き、コスト +50%、経験値なし。侍（`UnitTypes`。メイス兵には付かない）は 1 体付き、経験値 100%。
- `TRAIT_TEST_EXTRA_TRAINED_ALL`: 一覧なし（全ユニット）で 2 体ごとに 1 体と、`Domains` だけ（海）で毎回 1 体。
- 自動テスト: `extraTrainedUnits`、説明文は `textsExtraTrainedUnits`。
