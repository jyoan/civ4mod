# 志向のタグ（都市・文化圏）

2026-11-28 に `docs/tags/trait-territory.md` から分けた。

## `TraitInfo/iCityRadiusChange`

- ファイル: `CIV4TraitInfos.xml`
- 都市圏の半径 +○（既定 2、最大 4）。
- FFH2 の `bSprawling` から都市圏の部分だけを取り出したもの（都市数の上限は `iMaxCities` / `iMaxCitiesPercent`）。
- 仕組みは `docs/city-radius.md`。
- 説明文は `TXT_KEY_TRAIT_CITY_RADIUS_CHANGE`（「都市圏の半径+1（最大4）」）。
- `CityRadiusCultureLevel`（文化レベル）を書くと、その文化レベル以上の都市だけに効く（説明文 `TXT_KEY_TRAIT_CITY_RADIUS_CHANGE_CULTURE`）

## `TraitInfo/iMaxCities`、`iMaxCitiesPercent`

- ファイル: `CIV4TraitInfos.xml`
- 建設できる都市の数の上限（FFH2 の `bSprawling` の都市数の部分）。
- 上限は「`iMaxCities` + マップサイズの `iTargetNumCities`（`CIV4WorldInfo.xml`。デュエル・小 4、やや小・標準 5、大・特大 6）の `iMaxCitiesPercent`%」（切り捨て、最低 1）。
- どちらも省略・-1・0 なら上限なし。
- 複数の志向が上限を持つときは最も小さいもの（`CvPlayer::getMaxCities()`、そのつど判定。`CvTraitInfo::getMaxCitiesLimit`）。
- 都市の数（征服した都市も含む）が上限に達すると、BtS の一都市チャレンジと同じ場所で止める: 都市の建設（`canFound`。AI の候補地にもならない）、開拓者（`bFound` のユニット）の生産（`canTrain`。生産の一覧から消える）、小屋の開拓者（`canReceiveGoody`）、開始時の開拓者（`addFreeUnit`。都市と開拓者の合計が上限まで）。
- 征服・取引・文化の寝返りでは上限を超えて都市を得てよく、超えている間は建設できない。
- 上限に達する前に作った開拓者は残る（建設はできない）。
- 説明文は `TXT_KEY_TRAIT_MAX_CITIES`（「建設できる都市は 3 都市まで」）、`iMaxCitiesPercent` があれば `TXT_KEY_TRAIT_MAX_CITIES_MAP`（「…（マップの大きさで変わる）」）で、数はそのゲームのマップサイズで計算する。
- Python は `CyPlayer.getMaxCities()`（-1 で上限なし）/ `isMaxCitiesReached()`

## `TraitInfo/bOneCityChallenge`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-05（バチカンの案）。志向を持つプレイヤーは、ゲームオプション「1つの都市でチャレンジ」を選んだのと同じになる。**AI にも効き**、ほかのプレイヤーには効かない（オプションはゲーム全体に 1 つで、人間にしか効かないので、`forceGameOption` では代えられない）。
- `CvPlayer::isOneCityChallenge()`（オプションが有効で人間、またはこの志向を持つ）で、BtS の「オプションが有効で人間」の判定をすべて置き換えた: 都市の建設（`canFound`）、開拓者の生産（`canTrain`）、小屋の開拓者（`canReceiveGoody`）、開始時の開拓者は 1 体まで（`addFreeUnit`）、取引で都市を受け取れない（`canReceiveTradeCity`）、占領した都市は自動で破壊（`CvCity::isAutoRaze`）、文化の寝返りでは都市が消える（`CvPlot`）、都市を割り当てる投票の対象外（`CvGame`）、国家遺産の前提の建物の数は 1 まで（`getBuildingClassPrereqBuilding`）、世界遺産・チーム遺産・建物の都市ごとの上限なし、国家遺産の上限は `MAX_NATIONAL_WONDERS_PER_CITY_FOR_OCC`（志向の `iMaxNationalWondersPerCityForOCC` で置き換え可）。
- ランダムイベントの OCC の判定（`CvRandomEventInterface.py` の 10 か所）も `CyPlayer.isOneCityChallenge()` に替えた。
- 判定はそのつど行うので、ゲーム中に得た・失った志向にもすぐ効く（すでに持っている都市はそのまま）。
- 説明文は `TXT_KEY_TRAIT_ONE_CITY_CHALLENGE`（「1つの都市でチャレンジ（AI も）: 2 つ目の都市を建設・譲受できず、占領した都市は破壊される」）
- Python は `CyPlayer.isOneCityChallenge()`

## `TraitInfo/iMinCityRangeChange`・`bFoundInForeignTerritory`

- ファイル: `CIV4TraitInfos.xml`
- 都市を建てる条件（`CvPlayer::canFound`）。
- `iMinCityRangeChange`: 都市どうしの最低距離 `MIN_CITY_RANGE`（`GlobalDefines.xml`、本体は 2 で、間に 2 マス必要）に足す。
- 志向の合計で、0 未満にはならない（`CvPlayer::getMinCityRange`）。
- -1 で間に 1 マス、-2 で隣接も可。
- 正の値で厳しくもできる。
- 範囲内に都市があると建てられないこと（同じ大陸の都市だけ数える）は本体と同じ。
- 建設のボタンの説明（「○マス以内に都市がある」）も志向の値を使う。
- `bFoundInForeignTerritory`: 他国の文化圏にも都市を建てられる（平時も。ユニットが入れる領土なら。平時は開放国境が必要）。
- 都市のタイルは自分の領土になり、周りのタイルは本体どおり文化の強い方のもの。
- 文化による離反も本体どおり起こりうる。
- AI はこれらを狙って都市を建てるわけではない。
- 説明文: `TXT_KEY_TRAIT_MIN_CITY_RANGE`（その志向の値だけで計算した距離）・`_ZERO`、`TXT_KEY_TRAIT_FOUND_IN_FOREIGN_TERRITORY`。
- Python は `CyPlayer.getMinCityRange()` / `isFoundInForeignTerritory()`、`CvTraitInfo.getMinCityRangeChange()` / `isFoundInForeignTerritory()`

## `TraitInfo/iCultureRangeChange`

- ファイル: `CIV4TraitInfos.xml`
- 全都市の文化圏（国境）の広がり +○（マイナスも可）。
- BtS では文化レベルの番号がそのまま広がりで、これに足す。
- ただし文化を持つ都市は隣のタイルを失わない（文化レベル 1 以上なら広がり 1 以上）。
- プラスのときは、文化がまだない都市（建設した直後）も文化レベル 1 として数え、建設したときに広がりの内側のタイル（隣のタイルより外）に隣のタイルと同じ初期の文化（`FREE_CITY_ADJACENT_CULTURE`）を置くので、建設したその場で国境が広がる（2026-11-22。それまでは次のターンに都市が文化を得てから広がった。`CvCity::init`・`updateCultureRange`）。
- 文化レベルの閾値や、都市圏の半径（`iCityRadiusChange`）は変えない。
- 上の文化レベルの範囲を先取りするので、タイルへの文化の加算（`CITY_FREE_CULTURE_GROWTH_FACTOR` 分）も増える。
- 他のプレイヤーの文化がそのタイルへ広がる範囲は変えない（持ち主の分だけ）。
- 範囲は `CvCity::updateCultureRange()` で更新し（文化レベルの変化、志向の変化、`doTurn`）、セーブに入る（`CvCity` の `uiFlag` 5）。
- 範囲が広がったタイルは、次のターンに文化が加わってから領土になる。
- Python は `CyCity.getCultureRange()`・`CyPlayer.getCultureRangeChange()`。
- 説明文は `TXT_KEY_TRAIT_CULTURE_RANGE_CHANGE`

## `TraitInfo/CultureVictory`（`iNumCities`・`iCulturePercent`）・`iVictoryLandPercentChange`

- ファイル: `CIV4TraitInfos.xml`。コードは `CvCultureVictory.cpp`
- 2026-12-31（フィレンツェ共和国のため）。勝利条件を持ち主だけ変える。
- `CultureVictory`: 文化勝利（`iNumCultureCities` のある勝利条件）に要る都市の数 `iNumCities` と、1 都市に要る文化 `iCulturePercent`（勝利条件の文化レベルの閾値に対する %）。省略した子は元のまま。元の条件に**代わる**（足すのではない）。
  - 複数の志向が持つときは、都市の数 × 文化が最も小さいもの（`CvPlayer::applyCultureVictoryRule`）。
  - チームは、メンバーの誰かの条件を、チーム全員の都市で満たせば勝つ（`CvTeam::hasCultureVictoryCities`。`CvGame::testVictory` から）。
- `iVictoryLandPercentChange`: 制覇勝利に要る陸地の割合に足す（ポイント）。1〜100% に収める。チームではメンバーの中で最も小さい変化を使う（`CvTeam::getVictoryLandPercent`）。人口の条件は変えない。
- AI: 文化勝利の都市数と文化の目標を、持ち主の値で見る（`CvPlayer::getNumCultureVictoryCities`・`getCultureVictoryGoal`）。元より楽な条件（合計の文化が少ない）なら、文化勝利を狙う評価に 10 足すので、必ず候補になる（`AI_getCultureVictoryStage`）。首都を失った、開始時代が遅いなどの BtS の除外はそのまま。
- 勝利画面（`CvVictoryScreen.py`）: 自分の条件を出し、相手は達成の割合が最も高い文明を出す。相手の条件が違うときは「文化 / 必要な文化」と書く。
- 説明文 `TXT_KEY_TRAIT_CULTURE_VICTORY`（ゲーム中は文化の量、開始前は %）・`TXT_KEY_TRAIT_VICTORY_LAND_PERCENT`。
- Python: `CyPlayer.getCultureVictoryCities(eVictory)`・`getCultureVictoryThreshold(eVictory)`・`hasCultureVictoryCities(eVictory)`・`getVictoryLandPercent(eVictory)`、`CvTraitInfo.getCultureVictoryCities()`・`getCultureVictoryPercent()`・`getVictoryLandPercentChange()`

## `TraitInfo/ExtraCultureLevels`（`ExtraCultureLevel/iCulturePercent`）

- ファイル: `CIV4TraitInfos.xml`。コードは `CvCultureVictory.cpp`
- 2026-12-31（フィレンツェ共和国のため）。最後の文化レベル（全盛）の上に段階を足す。1 項目が 1 段階で、`iCulturePercent` は最後の文化レベルの閾値に対する %（100 以下の項目は読み捨てる）。1 段階ごとに文化圏の広がり +1。
- `CIV4CultureLevelInfo.xml` には足さない。`getCultureLevel()` は最後のレベルのままで、段階は文化から毎回数える（`CvCity::getExtraCultureLevel`。セーブしない）ので、ほかの文明・都市の防御・文化レベルを見るほかのタグには影響しない。
- 名前は「全盛 Lv2」「全盛 Lv3」（`CvCity::getCultureLevelName`、`TXT_KEY_CULTURE_LEVEL_EXTRA`）。都市画面・都市バーに出る。次の段階の文化が「次の目標」（`CvCity::getCultureThreshold`）になり、段階が終わると文化勝利の文化が目標になる。
- 段階が上がると、BtS の全盛と同じメッセージが全員に出る。`PyOnCultureExpansion` は呼ばない。
- 説明文 `TXT_KEY_TRAIT_EXTRA_CULTURE_LEVELS`。
- Python: `CyCity.getExtraCultureLevel()`・`getCultureLevelName()`、`CvTraitInfo.getNumExtraCultureLevels()`・`getExtraCultureLevelPercent(i)`

## `TraitInfo/iNewCityPopulation`、`bNewCityStateReligion`、`iOccupationTimeModifier`（`BuildingInfo` にも同名タグ）

- ファイル: `CIV4TraitInfos.xml`、`CIV4BuildingInfos.xml`
- 新しい都市と占領した都市（ex 氏の CivGoldEmpires の農耕志向・伝道志向・法隆寺・大衆志向・桃源郷を参考にした）。
- `iNewCityPopulation`: 建設した都市（開拓者などで建てたもの。占領した都市は含まない）の人口 +○（`CvPlayer::found`。人口は 1 未満にしない。アドバンスドスタートでは、この分の人口は売れない）。
- `bNewCityStateReligion`: 建設した都市に国教が広まる（国教があれば。メッセージあり）。
- `iOccupationTimeModifier`: 占領した都市の反乱期間 ○%（征服した側の値。BtS の反乱期間「(3 + 人口の 50%) × (100 − 自チームの文化の割合)%」に掛ける。`CvPlayer::acquireCity`。-100 以下で反乱なし）。
- 占領した都市がすでに反乱中だった場合（奪い合いの最中など）、引き継いだ残りのターンにも同じ % を掛ける（三国志 Mod の仁徳の「反乱なし」を -100 で再現できるように。奪還（`bRecapture`）では BtS と同じく引き継がない。取引・文化による転向ではそのまま引き継ぐ）。
- 有効になるのは「その志向を持つ」か「その建物（陳腐化していないもの）をどこかの都市に持つ」とき。
- 建物は種類ごとに 1 回分（何都市にあっても同じ）。
- 値は足し算（国教はどれか 1 つで有効）。
- `CvPlayer::getNewCityPopulation()` / `isNewCityStateReligion()` / `getOccupationTimeModifier()` がそのつど合計するので、セーブデータは変わらず、既存のセーブにも効く。
- 説明文は `TXT_KEY_NEW_CITY_POPULATION`（「新しい都市の人口+1」）・`TXT_KEY_NEW_CITY_STATE_RELIGION`・`TXT_KEY_OCCUPATION_TIME_MODIFIER`（「占領した都市の反乱期間-50%」）で、志向と建物で共通

## `BuildingInfo/iOccupationTimeModifierPerCity`

- ファイル: `CIV4BuildingInfos.xml`（`iOccupationTimeModifier` の後）
- 2026-12-25。使う建造物: アッシリアのエカル・マシャルティ（`civ-design`）。
- 占領した都市の反乱期間 ○%。`iOccupationTimeModifier` と違い、その建造物（陳腐化していないもの）のある自国の都市の数だけ足す。効くのは文明全体（建てた都市でなく、占領した都市）。
- `iOccupationTimeModifier` と一緒に合計し、-100 以下で反乱なし（`CvPlayer::getOccupationTimeModifier`）。上限はないので、普通の建造物に付けるときは、都市の数で反乱がなくなる値になる（-10 なら 10 都市）。
- 説明文: `TXT_KEY_OCCUPATION_TIME_MODIFIER_PER_CITY`
- Python: `CvBuildingInfo.getOccupationTimeModifierPerCity()`。合計は `CyPlayer.getOccupationTimeModifier()`
- 検証: `BUILDING_TEST_CITY`（-25）

## `TraitInfo/NewCityCultureLevel`（`BuildingInfo` にも同名タグ）

- ファイル: `CIV4TraitInfos.xml`、`CIV4BuildingInfos.xml`
- Civ5 のショショーニ。
- 建設した都市（占領した都市は含まない）の文化を、その文化レベルの閾値（ゲーム速度ごと）まで増やす（`CvPlayer::found`。すでに多ければそのまま）。
- 国境もその文化レベルの範囲に広がり、文化レベルの条件のある都市圏の広がり（`CityRadiusCultureLevel` など）も最初から効く。
- 有効になるのは志向と、建物（陳腐化していないものをどこかの都市に持つ）で、その中で最も高い文化レベル（`CvPlayer::getNewCityCultureLevel()`。そのつど判定）。
- 志向の分は `readPass3()` で番号に変える。
- 説明文は `TXT_KEY_NEW_CITY_CULTURE_LEVEL`（「新しい都市は文化レベル未熟から始まる」）で、志向と建物で共通

## `TraitInfo/BuildingEffects/Airlift`（`Text`・`Help`・`Button`）

- `Airlift/Text`（空輸の名前）・`Airlift/Help`（名前の下の説明文）はテキストキー、`Airlift/Button` は画像のパス（アトラスの書式も可）。2026-12-27 に `AirliftText` などから変えた。空輸の制限のタグは `trait-rules.md` の `BuildingEffects`。
- 志向の `iAirlift` で空輸する都市で、空輸のボタンに出す名前とアイコンを変える。空港のある都市は通常の空輸のまま。

## `TraitInfo/iDistantCityPlotHelp`

- 型: int（首都からのマス数）。建設できるユニットを選んでタイルにマウスを乗せると、そこに建てた都市が「遠方の都市」（首都と別の陸地か、沿岸で首都からこのマス数以上。`CvHookUtils.isDistantCity` と同じ条件）になるかを表示する。表示だけで、効果はない。`grantNextBonus` などに渡すマス数と同じ値を書く。0（省略）は表示なし。
- 例: 検証用志向 `TRAIT_TEST_FOUNDED_TERRAIN` の 5。

## `TraitInfo/CityFoundedTerrains`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-25。都市を建設すると、都市のタイルと周囲 `iRange` マス（省略すると 1）の地形が変わる。`<CityFoundedTerrain>` の `TerrainType` が `NewTerrainType` になる。地形は地形の特徴ではない（`TERRAIN_TUNDRA` など）。
- 丘・地形の特徴・資源・施設は残る。山と、ほかのプレイヤーの領土のタイルは変わらない。陸と水を入れ替える組は読み込みで捨てる。変わった地形は、志向や都市を失っても戻らない。占領・取引で得た都市では起きない。
- `CvPlayer::found` → `CvPlayer::changeFoundedTerrains`（判定は `getFoundedTerrain`）。`PyOnCityFounded` より前。
- AI は、都市の場所を選ぶとき、変わった後の産出で計算する（`AI_foundValue` の `AI_foundedTerrainYieldChange`。ゲーム開始の位置を決めるときは含まない）。
- 説明文は `TXT_KEY_TRAIT_CITY_FOUNDED_TERRAIN`（組ごとに 1 行）。セーブデータは変わらない。
- Python: `CvTraitInfo.getCityFoundedTerrainRange()`・`getNumCityFoundedTerrains()`・`getCityFoundedTerrainFrom(i)`・`getCityFoundedTerrainTo(i)`

## `TraitInfo/CityFoundedUnits`

- ファイル: `CIV4TraitInfos.xml`
- 都市を建設するたびにユニットを得る。
- `<CityFoundedUnit>` を何個でも書ける。
- 各項目は `UnitClassType`（そのプレイヤーの文明のユニット。志向の固有ユニットも含む `getCivilizationUnit`）、`iNumUnits`（省略時 1）、`CityCondition`（2026-12-10。建設した都市が満たす条件。書き方は `CityEffects` と同じ。省略時はどの都市でも）。
- 条件は、新しい都市の人口・国教・文化レベル（`iNewCityPopulation`・`bNewCityStateReligion` など）が付いた後に判定する。建設した都市なので `bFormerCapital`・`bConquered` には当てはまらない。
- 艦船は条件がなくても沿岸の都市のときだけ（内陸の都市では動けないため）。
- 沿岸は海（`MIN_WATER_SIZE_FOR_OCEAN` 以上の水域）に面していること（`CityCondition/bCoastal` と同じ判定）。
- 最初の都市も含む。
- 占領や取引で得た都市には付かない。
- `PyOnCityFounded` の後に、建設した都市に作る（`CvPlayer::found`）。
- 旧タグ `bCoastalOnly`（v1.0。沿岸の都市のときだけ）: v2 では `CityCondition/bCoastal` と読み替え、v3 で削除した（2026-12-17。`CityEffects` の旧タグと同じ）。
- 説明文 `TXT_KEY_TRAIT_CITY_FOUNDED_UNIT`（行末に条件。`CityEffects` と同じ `getCityConditionText`。条件がなければ何も付けず、艦船には「（海に面した都市で）」を必ず付ける。ユニット名は `SeaStart` の船と同じ決め方（`trait-territory.md`））
- Python: `CvTraitInfo.getNumCityFoundedUnits()`・`getCityFoundedUnitClass(i)`・`getCityFoundedUnitNum(i)`。v2 で `isCityFoundedUnitCoastalOnly(i)` を削除

## `TraitInfo/CultureFlip`（`bNoFlip`・`bNoRevoltAndNoFlip`・`bInstantFlip`・`iRevoltChance`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-23。
- 同じ日に `<CultureFlip>` の子に移し、名前を `bNoCultureFlip`・`bNoRevoltAndNoCultureFlip`・`bInstantCultureFlip`・`iCultureRevoltChance` から変えた（getter と Python の名前は元のまま）。
- 文化による反乱と寝返り（`CvPlot::doCulture`）。
- BtS の流れ: 文化で上回られた（`calculateCulturalOwner` が別チーム）占拠中でない都市で、毎ターン `getRevoltTestProbability`（`REVOLT_TEST_PROB` × (100 - ユニットの反乱防止)%）の確率で判定し、`rand(cultureStrength) > cultureGarrison` なら反乱（守備ユニットの HP 半分）。
- 寝返りの条件は「都市の寝返りなし」オプションが無効・相手が元の持ち主でない（「征服後の寝返り」で無視）・相手の文化による反乱が `NUM_WARNING_REVOLTS`（1）回以上で、満たさなければ反乱回数 +1 と占拠。
- **`bNoFlip`**（都市の持ち主の志向）: 寝返りの条件を満たさなくする。
- 反乱・占拠・ダメージは起きる。
- **`bNoRevoltAndNoFlip`**（都市の持ち主）: 反乱の確率を 0 にする（`CvCity::getRevoltTestProbability`）ので反乱も寝返りも起きない。
- `CvPlayer::isNoCultureFlip` はこちらでも真。
- **`bInstantFlip`**（文化で上回っている側）: 反乱回数の条件だけを外し、1 回目の反乱で寝返る。
- オプションと元の持ち主の条件は残る。
- **`iRevoltChance`**（文化で上回っている側、合計）: `REVOLT_TEST_PROB` を (100 + 値)% にする（ユニットの反乱防止の前。0 未満にはならない）。
- 都市画面の文化のマウスオーバーの「反乱の確率」にも反映（`getRevoltTestProbability` に文化の持ち主を渡す）。
- 蛮族の都市は BtS どおり常に寝返る。
- 説明文 `TXT_KEY_TRAIT_NO_CULTURE_FLIP`・`_NO_REVOLT_AND_NO_CULTURE_FLIP`（両方あればこちらだけ）・`_INSTANT_CULTURE_FLIP`・`_CULTURE_REVOLT_CHANCE`。
- Python: `CvTraitInfo.isNoCultureFlip`・`isNoRevoltAndNoCultureFlip`・`isInstantCultureFlip`・`getCultureRevoltChance`、`CyPlayer` の同名の関数

## `TraitInfo/CityPlotBuildingProductionModifiers`

- ファイル: `CIV4TraitInfos.xml`
- 都市圏の地形・地形の特徴 1 つにつき、対象の建物の生産 %（2026-11-28。エチオピアの宗教建築、クメールの世界遺産）。
- `<CityPlotBuildingProductionModifier>` を何個でも書ける。各項目は:
  - タイルの条件: `TerrainType`・`FeatureType`（どちらかか両方。両方なら両方に当てはまるタイル）
  - 対象: `BuildingClassType`・`SpecialBuildingType`・`bReligiousBuildings`（宗教の建物すべて。寺院・僧院・大聖堂など）・`bWorldWonders`（世界遺産すべて）のどれか
  - `iProductionModifier`
- 数えるタイルは、都市圏のうち自国の領土のもの。都市のタイルは数えない。働いているかは問わない（`CvCity::countCityPlots`）。
- 丘陵は `TERRAIN_HILL` と下の地形の両方、山岳は `TERRAIN_PEAK` として数える。施設の下に残る地形の特徴（`FeatureEffects/Maintain`）も数える。
- `CvCity::getProductionModifier(BuildingTypes)` に足す。その都度数えるので、タイルが変わるとすぐに変わる。
- 生産の内訳に `TXT_KEY_MISC_HELP_PROD_CITY_PLOTS`、志向の説明文に `TXT_KEY_TRAIT_CITY_PLOT_BUILDING_PRODUCTION`。
- 建物クラスと特別な建物は志向より後に読み込まれるので、`readPass3()` で番号に変える。
- Python は `CyCity.countCityPlots(eTerrain, eFeature)`・`getCityPlotBuildingProductionModifier(eBuilding)`、`CvTraitInfo` の `getCityPlotBuildingProduction...(i)`

## `TraitInfo/iWonderGreatPeopleTurns`、`iWonderProductionCulturePercent`

- ファイル: `CIV4TraitInfos.xml`
- 世界遺産を生産で完成させたとき（`CvCity::popOrder` の `doWonderCompletedTraits`。2026-11-28。ヴィクトリア・ルイ14世）:
  - `iWonderGreatPeopleTurns`: その遺産の偉人ポイント（`iGreatPeopleRateChange`）× N ターン分を、その都市の偉人ポイントと、その偉人の種類の分の両方に足す。補正なし、ゲームの速度の `iGreatPeoplePercent` をかける
  - `iWonderProductionCulturePercent`: その遺産の生産コスト（`getProductionNeeded`。ゲームの速度に合う）の N% を、その都市の文化に足す
- 征服で得た遺産、大預言者が建てる聖地、設立で置かれる企業の本社は、生産で完成しないので対象外。
- どちらもイベントログにメッセージ（`TXT_KEY_MISC_WONDER_GREAT_PEOPLE`。偉人の種類も出す。`TXT_KEY_MISC_WONDER_CULTURE`）。
- 説明文 `TXT_KEY_TRAIT_WONDER_GREAT_PEOPLE_TURNS`・`TXT_KEY_TRAIT_WONDER_PRODUCTION_CULTURE`。
- Python は `CvTraitInfo` の同名の getter

## `TraitInfo/NationalWonderMaxChanges`

- ファイル: `CIV4TraitInfos.xml`
- 国家遺産を建てられる数を増やす（2026-11-30。王建の三京制で紫禁城を 3 つ）。
- `<NationalWonderMaxChange>` を何個でも書ける。各項目は `BuildingClassType` と `iMaxChange`（足す数。負なら減る。0 未満にはならない）。
- 建物クラスの `iMaxPlayerInstances` に足す（`CvPlayer::getMaxPlayerBuildingClassInstances`）。上限のない建物（-1）には効かない。
- 判定は `CvPlayer::isBuildingClassMaxedOut`。AI も同じ判定で建てる（紫禁城の価値は BtS の `AI_buildingValue` のまま）。
- 建物の説明の「あと N 個建設できます」も増えた数で出す。ゲーム開始前（プレイヤーなし）の説明は BtS の数のまま。
- 志向を失って上限より多く持っている場合、建物は残る（新しく建てられないだけ）。
- 紫禁城（`bGovernmentCenter`）が複数あると、遠い都市の維持費はいちばん近い政府の中心からの距離で決まる（BtS の計算のまま）。
- 志向の説明文に `TXT_KEY_TRAIT_NATIONAL_WONDER_MAX`（「紫禁城を 3 つまで建設できる」）。
- 建物クラスは志向より後に読み込まれるので、`readPass3()` で番号に変える。
- Python は `CyPlayer.getMaxPlayerBuildingClassInstances(eBuildingClass)`、`CvTraitInfo.getNationalWonderMaxChange(iBuildingClass)`

## `TraitInfo/WonderReplica`（`iCostModifier`・`bDefeatedOnly`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-25。ほかの文明の都市にある世界遺産を、自国にも 1 つ建てられる。コードは `CvWonderReplica.cpp`。使う指導者（`civ-design`）: 始皇帝（破った国の宮殿を写して咸陽に建てさせた）。
- 条件（`CvPlayer::canReplicateWonder`）: 原本がほかの生きている文明の都市にあり、その都市を自分のチームが見つけている。自国に同じ建物クラスがない。技術・地形・1 都市の遺産の数など、ほかの条件は BtS のまま。
  - 原本がなくなった（都市が破壊された）遺産は写せない。
  - 使徒座聖堂と国連（`VoteSourceType` のある建物）は写せない。
  - 同時に作れるのは、チームの 1 都市だけ。
- `iCostModifier`: 複製の生産コスト %（省略時は同じコスト）。複数の志向は合計。
- `bDefeatedOnly`: 破った文明の遺産だけ。破った文明は、自国の属国か、その文明の都市（最初か直前の持ち主がその文明）を自国が持っている相手（`hasDefeatedPlayer`）。`WonderReplica` を持つ志向のどれかが 0 なら、制限はない。
- 遺産競争に負けても、志向があれば生産はゴールドにならず、上がったコストで複製として続けられる（見つけている都市で完成したとき）。
- 複製は原本と同じ建物。効果・文化・偉人ポイントのほか、完成したときの効果（無料技術・黄金時代・人口など）も起きる。
- 世界遺産の上限の判定は `CvPlayer::isWorldWonderMaxedOut`（`CvGame::isBuildingClassMaxedOut` の代わり）。複製は、ゲームの「作られた数」には数えない（`CvGame::incrementBuildingClassCreatedCount`）。
- 建物の説明の「残り N 個」は「世界遺産の複製: 生産コスト +N%」に変わる（`TXT_KEY_BUILDING_WONDER_REPLICA`）。
- AI: `canConstruct` を使うので、そのまま建てる。コストも見る。
- 説明文: `TXT_KEY_TRAIT_WONDER_REPLICA`・`_DEFEATED`・`_COST`
- Python: `CvTraitInfo.isWonderReplica()`・`getWonderReplicaCostModifier()`・`isWonderReplicaDefeatedOnly()`、`CyPlayer.canReplicateWonder(eBuildingClass)`・`isWonderReplica(eBuilding)`
- セーブに足したものはない。
- 検証: `TRAIT_TEST_WONDER_REPLICA`

## `TraitInfo/RelocateWaterRanges`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-15（フン族の群島対策の案）。都市の移動（`ProjectInfo/RelocateDirection`。`civic.md`）が、技術に応じて水タイルを越えられる。
- `<RelocateWaterRange>`（`TechType` + `iWaterPlots`）を何個でも。持っている技術の中で最も大きい値（複数の志向があるときも最大）。
- 移動する方向の隣が水なら、その直線上で `iWaterPlots` 以下の水を越えた最初の陸が移転先（`CvCity::getRelocatePlot`）。隣が陸なら今までどおり 1 タイル。
- 水を越える移転先は、自分のチームに見えたことがある（`isRevealed`）タイルに限る。ほかの条件は 1 タイルの移動と同じ。
- 別の大陸に移るときは、大陸ごとの集計（都市数・人口・建物の大陸への効果・生産中のユニットの AI の数など）を移し替える（`CvCity::changeAreaCounts`。`CvPlot::processArea` も同じ関数を使う）。
- 首都と別の大陸の都市には、BtS の植民地の維持費がかかる。
- 説明文は技術ごとに 1 行（`TXT_KEY_TRAIT_RELOCATE_WATER`）。プロジェクトの説明は「水タイル N つを越えて」（`TXT_KEY_PROJECT_RELOCATE_ACROSS`）。
- Python は `CvTraitInfo.getRelocateWaterPlots(iTech)`

## `TraitInfo/CityEffects`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-09（v2 の都市系のタグの整理の段階 1）。都市の条件ごとの効果。2026-12-10 に条件を 5 つ（段階 2a。`bHills` から下）と、効果を 8 つ（段階 2b。`iHappiness` から `PopulationCommercePercents` まで）足した。2026-12-24 に淡水の効果（`bFreshWater`・`bAddsFreshWater`）と無償の市民（`iFreeCitizen`）、人口の上限の条件（`iMaxPopulation`）を足した。
- `<CityEffect>` を何個でも書ける。各項目は `CityCondition`（条件）と効果のタグ。条件を満たす都市にだけ、その項目の効果が出る。
- `CityCondition` の子要素（`iMinPopulation`・`iMaxPopulation` のほかは真偽。書いたものをすべて満たす都市。書かなければ全都市。`CityFoundedUnits` でも使う）:
  - `bCapital`: 首都
  - `bCoastal`: 海に面した都市（港と同じ判定。`MIN_WATER_SIZE_FOR_OCEAN` より小さい湖は入らない）
  - `bFreshWater`: 淡水のある都市（川・湖・オアシスと、志向の `Water/LongAqueduct` の水道、下の効果の `bFreshWater`・`bAddsFreshWater`。`CvPlot::isFreshWater`）
  - `bRiver`: 川沿いの都市
  - `bFormerCapital`: 他の文明の首都だった都市（下の「旧首都の記録」）
  - `bHills`: 丘陵の都市（都市のタイル。`CvPlot::isHills`）
  - `bOverseas`: 海外の都市（首都と別の地域。`CvPlot::isOverseas`、地域は `misc.md` の「タグのない機能」）。遷都すると、どの都市が海外かも変わる
  - `bConquered`: 占領した都市（今の持ち主が征服で得た都市で、建てたのはほかのプレイヤー。蛮族が建てた都市も入る。`CvCity::isConqueredForeignCity`）。取引・贈与・文化による寝返りで得た都市と、自分が建てた都市を取り返したときは入らない。征服の記録は `Liberation` と同じ `isAcquiredByConquest`（`CvCity` の `uiFlag` 8）なので、それより前のセーブで占領した都市は入らない
  - `bStateReligion`: 持ち主の国教が広まっている都市。国教がなければどの都市も入らない
  - `iMinPopulation`: 人口が N 以上の都市（0 は条件なし）
  - `iMaxPopulation`: 人口が N 以下の都市（0 は条件なし。2026-12-24、五賢帝のネルウァ）
  - `iMinReligions`: 宗教が N 個以上ある都市（0 は条件なし。2026-12-31、ヘラクレスの功業）
  - `bCapital` は建物の Schema の BtS のタグ（宮殿の印）と同じ名前だが、別の Schema なので衝突しない（意味も違う）
- 効果のタグ（社会制度・建物と同じ名前のタグも、`CityEffect` の中にだけは置く。ノードに入れない規則の例外）。どれも、条件を満たす項目の値を合計してから使う（+4 と -7 なら -3）:
  - `iHappiness`・`iHealth`: 都市の幸福・衛生。合計がマイナスなら不満・不衛生（`happyLevel`・`unhappyLevel`・`goodHealth`・`badHealth`）
  - `iFreeSpecialist`: 無償の専門家（種類は自由）。`CvCity::totalFreeSpecialists` に足す。マイナスはほかの無償の専門家を減らすだけで、合計は 0 より下がらない（市民は減らない）
  - `iTradeRoutes`: 交易路の数。`CvCity::getTradeRoutes` に足す（0 以上、`MAX_TRADE_ROUTES` 以下）
  - `bFreshWater`・`bAddsFreshWater`（真偽。2026-12-24）: 淡水。`bFreshWater` は都市のタイルだけ、`bAddsFreshWater` は隣の 8 タイルも淡水になる（BtS のオアシスの同名タグと同じ広さ）
    - `CvPlot::isFreshWater` が見るので、淡水の衛生（`FRESH_WATER_HEALTH_CHANGE` の +2）、農場の建設と灌漑、砂漠での都市の建設に効く。都市のタイルは、官吏（`bIrrigation`）のあと灌漑の源にもなる（丘陵の都市はならない。BtS の規則）。川にはならない（`isRiver` は変わらない）
    - `CityCondition/bFreshWater` を持つ項目では、読み込みのときに 2 つとも消す（自分の淡水が条件を満たし続けてしまうため）。だから、ある都市の淡水がほかの都市の淡水を増減させることはない
    - ほかの効果と違い、都市が覚える（`CvCity::m_iFreshWaterEffect`。0 = なし、1 = 都市のタイル、2 = 隣も。`CvCity` のブロックの `uiFlag` 3 で保存）。タイルの判定が軽くなり、変わったときに周りを更新できる。`CvCity::updateFreshWaterEffect` が数え直し、変わったら `CvPlot::updateFreshWater`（`CvAqueduct.cpp`。長い水道橋と共用）で、灌漑・産出・そこにある都市の淡水の衛生と `CityEffects` を更新する。呼ぶのは `updateCityEffects` の最初、`updateTraitDependents`、都市が動くとき（`relocate`・`beginMapWrapChange` は `bRemove` で消し、着いてから数え直す）。都市がなくなるときは `setPopulation(0)` で消える
    - AI: 都市を建てる場所の評価（`AI_foundValue`）で、自分の淡水を持つことになる都市（`CvPlayerAI::AI_isNewCityFreshWater`）は、どこでも淡水のある場所と同じに数える（川を探して回らない）。最初の都市は首都として見る。都市の移動の評価（`AI_relocateSiteValue`）も同じ
  - `iFreeCitizen`（整数）・`FreeCitizenPlots`（2026-12-24）: 無償の市民。人口に含まれない市民で、タイルで働くだけ。食料を消費せず、不満や不衛生の原因にもならず、人口を数えるもの（スコア・徴兵・緊急生産・人口 1 につきの産出など）にも入らない。専門家にはならない。合計が 0 より小さければ 0
    - `FreeCitizenPlots` は働けるタイル: `bUnimproved`（施設のないタイル。水域も入る。道は施設ではない）と `Improvements`（`<ImprovementType>` のリスト。それを置き換える施設 `ReplacedImprovement` も入る）のどちらかに当てはまるもの。書かなければ、どのタイルでも。施設は志向より後に読み込まれるので `readPass3()` で番号に変える
    - 当てはまる項目がいくつもある都市では、人数は合計し、働けるタイルはどれかの項目が許すもの（人数とタイルの組は区別しない）
    - 仕組み: 保存しない。都市は「どのタイルに誰がいるか」を持たず、**働けるタイルのうち、無償の市民の人数までを無償の市民が働いているものとみなす**（`CvCity::getWorkingFreeCitizens`）。`visiblePopulation` がその分を人口に数えないので、残りの判定（`extraPopulation` など）は BtS のまま。施設・志向・条件が変わると、すぐに数が変わる。人口の市民も、その人数を超えて同じタイルで働ける
    - 割り当て: `AI_assignWorkingPlots` が人口の市民を置いたあと、残っている無償の市民を、働けるタイルのうち一番良いところに置く（`AI_addBestCitizen` は、残りが無償の市民だけのとき、そのタイルだけを見て、専門家を選ばない）。`AI_removeWorstCitizen` は、無償の市民だけが働いているタイルを外さない（外しても人口の手が空かない）。`AI_juggleCitizens` は、無償の市民のタイルを 1 回ずつ試して先へ進む。タイルの施設が変わると割り当て直す（`CvPlot::setImprovementType`）
    - 都市画面のクリック（`alterWorkingPlot`）: 働いているタイルを外すと、無償の市民なら専門家にならず、手が空く（次の割り当てで、また一番良いタイルに行く）。空いている無償の市民がいれば、働けるタイルのクリックでそこへ行く。いなければ、人口の市民を 1 人移し、移せる人がいないときは無償の市民を移す（`removeFreeCitizen`）
    - 都市画面でタイルにマウスを乗せると、「無償の市民が働けるタイル（1人のうち1人が作業中）」と出る（`setPlotHelpFreeCitizen`、`TXT_KEY_PLOT_FREE_CITIZEN`）
    - BtS の `WIDGET_FREE_CITIZEN`（都市画面の無償の専門家のアイコン）とは関係ない
  - `YieldChanges`・`CommerceChanges`: 都市の産出・商業に足す固定値。志向の直下の同名タグ（全都市）と同じ扱いで、建物などの % が掛かる
  - `PopulationYieldPercents`（`<iYield>`）・`PopulationCommercePercents`（`<iCommerce>`）: その都市の人口 1 につき足す産出・商業。値は 1/100。怒っている市民も数える。産出は合計してから切り捨て、商業は端数のまま足す（BtS も商業を 1/100 単位で持つ）。% は固定値と同じく掛かる
  - `YieldModifiers`: 産出 %（`<iYield>` は食料・生産・商業）。`CvCity::getBaseYieldRateModifier` に足す
  - `CommerceModifiers`: 商業 %（金・研究・文化・諜報）。`CvCity::getTotalCommerceRateModifier` に足す
  - `TerrainYieldPercents`: `<TerrainYieldPercent>` が `TerrainType` + `<Yields>`（値は 1/100）。都市圏にあるその地形のタイル（自国の領土だけ。都市のタイルも数える）1 つにつき都市の産出に足す（合計してから切り捨て。タイルそのものの産出は変わらない）。都市の動的な産出に含めるので、更新はターンの初めと、志向や都市の条件が変わったとき（下の `updateCityEffects`）
  - `BuildingProductionModifiers`: `<BuildingProductionModifier>` が `BuildingClassType` + `iProductionModifier`。建物クラスの生産 %（`CvCity::getProductionModifier(BuildingTypes)`）。建物クラスは志向より後に読み込まれるので `readPass3()` で番号に変える
  - `NearbyCityCommerce`: 志向の直下の同名タグと同じ書き方（`trait-economy.md`）。条件を満たす都市だけが受け取る
- 条件の判定は `CvCity::isCityConditionMet`。そのうち都市のタイルの条件（海・淡水・川・丘陵・海外）は `isCityPlotConditionMet` に分けてあり、都市を建てる前の AI の評価 `isNewCityConditionMet` も使う（首都・旧首都・占領・国教の条件は満たさないものとし、人口は見ない。都市は育つため）。値の合計は `CvPlayer::sumCityEffectValues(pCity, &CityEffect::getFoo, ...)`（引数 0〜2 個。ループは `sumCityEffects` の 1 つ）。幸福・専門家は AI が何度も数えるので、条件を調べるのはその値を持つ項目だけ。
- 保存しない（淡水だけは都市が覚える）。使うたびに数えるので、遷都・都市の獲得・人口や宗教の変化にすぐに従う。都市が覚えている値（産出の順位・商業・動的な産出・交易路）は `CvCity::updateCityEffects` で数え直し、市民の割り当ても見直させる（`AI_setAssignWorkDirty`。幸福・衛生・無償の専門家のため）。交易路を選び直すのは `iTradeRoutes` を持つ志向があるときだけで、全都市のときは最後に 1 回（`CvPlayer::updateTradeRoutes`）。呼ぶのは条件が変わるところ:
  - 都市 1 つ: 人口（`setPopulation`）、宗教（`setHasReligion`）、都市の獲得（`CvPlayer::acquireCity`）、都市の移動（`relocate`）、隣に川を掘る（`CvPlot::digRiver`。段階 1 では漏れていた）
  - 全都市（`CvPlayer::updateCityEffects`）: 遷都（`setCapitalCity`）、国教（`setLastStateReligion`・`changeStateReligionCount`）
  - ほかの変化（都市の隣にオアシスができるなど）はターンの初め（`doTurn`）に追いつく。志向の変化は `updateTraitDependents`
  - **条件を足すときは、それが変わるところから `updateCityEffects` を呼ぶ**
  - **効果を足すときは**、`CityEffect` のメンバと getter、`CityEffect::isEmpty`（漏れると、その効果だけの項目が捨てられる）、`readCityEffects`、Schema、`parseTraitCityEffects`、都市の内訳。都市が覚える値なら `updateCityEffects` にも足す
- 旧首都の記録（`bFormerCapital`。2026-11-30 の `FormerCapitalBuildingProductionModifiers` から）:
  - 都市は最後にその都市を首都にしたプレイヤーを覚える（`CvCity::getFormerCapitalOwner`）。`CvPlayer::setCapitalCity` で記録し、`CvPlayer::acquireCity` で新しい持ち主に引き継ぐ（征服・取引・文化による寝返り・解放のどれでも）。
  - 対象は、その記録が今の持ち主以外の都市（`CvCity::isFormerForeignCapital`）。占領した首都も、相手が遷都する前の古い首都も入る。自分が遷都で離れた首都、自分の首都を奪われて取り返したときは入らない。
  - セーブデータ（`CvCity` の `uiFlag` 8）。それより前のセーブでは、読み込んだあとに首都が変わった都市しか記録がない。
- 説明文: 効果ごとに 1 行で、行末に条件（「（首都で）」「（全都市で）」。2 つ以上なら「（次のすべてに当てはまる都市で: 海に面した都市、川沿いの都市）」。`getCityConditionText`・`CvGameTextMgr::parseTraitCityEffects`）。産出・商業（固定値と %）は社会制度と同じ書き方（`setYieldChangeHelp`）。ほかは `TXT_KEY_TRAIT_CITY_*`（`HAPPINESS`・`HEALTH`・`FREE_SPECIALIST`・`TRADE_ROUTES`・`FRESH_WATER`・`ADDS_FRESH_WATER`・`FREE_CITIZEN`・`PER_POPULATION`・`TERRAIN_YIELD`・`BUILDING_PRODUCTION`・`NEARBY_CITY_COMMERCE`）、条件の名前は `TXT_KEY_CITY_CONDITION_*`。無償の市民は 2 行目に説明と働けるタイル（`TXT_KEY_TRAIT_FREE_CITIZEN_PLOTS`・`_ANY`・`_UNIMPROVED`）。XML の値だけを使う。
- 内訳:
  - 幸福・不満・衛生・不衛生・商業の固定値・建物の生産: 「都市の条件（志向）」（`TXT_KEY_HAPPY_CITY_EFFECTS`・`TXT_KEY_ANGER_CITY_EFFECTS`・`TXT_KEY_MISC_GOOD_HEALTH_FROM_CITY_EFFECTS`・`TXT_KEY_MISC_HEALTH_FROM_CITY_EFFECTS`・`TXT_KEY_MISC_HELP_CITY_EFFECT_COMMERCE`・`TXT_KEY_MISC_HELP_PROD_CITY_EFFECTS`）
  - 人口 1 につきの産出・商業: 「都市の人口（志向）」（`TXT_KEY_MISC_HELP_YIELD_TRAIT_POPULATION`・`TXT_KEY_MISC_HELP_POPULATION_COMMERCE`）
  - 産出の固定値: 「志向」の行（`TXT_KEY_MISC_HELP_YIELD_TRAITS`。志向の直下の `YieldChanges` と合わせた数）
  - 産出 % は「志向」の行（`TXT_KEY_MISC_HELP_YIELD_TRAIT_MODIFIER`）、商業 % は志向ごとの行、地形の産出は「都市圏の地形（志向）」（`TXT_KEY_MISC_HELP_YIELD_TRAIT_CITY_TERRAIN`）
  - 交易路と無償の専門家の数には、BtS にも内訳がない
  - 淡水の衛生は BtS の行（「きれいな水により」）。タイルの説明にも「きれいな水」と出る
- 旧タグ（v1.0。`CityFoundedUnits` の `bCoastalOnly` と合わせて 6 つ）: v2 では非推奨として `CityEffects` の項目に読み替え（2026-12-08 の方針 B）、v3 で削除した（2026-12-17。Schema からも消したので、残っている XML は読み込みで失敗する）。書き換え先:
  - `CapitalYieldModifiers`・`CapitalCommerceModifiers`・`CapitalTerrainYieldPercents` → `CityCondition/bCapital` の項目の `YieldModifiers`・`CommerceModifiers`・`TerrainYieldPercents`（3 つで 1 項目）
  - `FormerCapitalBuildingProductionModifiers` → `CityCondition/bFormerCapital` の項目の `BuildingProductionModifiers`
  - `NearbyCityCommerce/bDoubleInCapital` → 同じ `NearbyCityCommerce` を持つ `CityCondition/bCapital` の項目をもう 1 つ（志向の直下の `NearbyCityCommerce` 自体は残す。条件なしの項目になる）
- 既存のセーブ: v1.0 の `CapitalYieldModifiers`・`CapitalCommerceModifiers` は、プレイヤーの首都の補正（`changeCapitalYieldRateModifier` など。保存される）に足していた。v2 からは足さないので、それを持つ志向で始めた v1.0 のセーブでは、`CityEffects` に書き直すと首都の分が二重になる（使っていたのは検証用の志向だけ）。
- Python: `CvTraitInfo.getNumCityEffects()`、`CyCity.getCityEffectBuildingProductionModifier(eBuilding)`・`isFreshWaterCity(bAround)`・`getFreeCitizens()`・`getWorkingFreeCitizens()`・`isFreeCitizenPlot(pPlot)`・`getFormerCapitalOwner()`・`isFormerForeignCapital()`。v2 で削除: `CvTraitInfo.getCapitalYieldModifier(i)`・`getCapitalCommerceModifier(i)`・`getCapitalTerrainYieldPercent(iTerrain, iYield)`・`getFormerCapitalBuildingProductionModifier(iBuildingClass)`・`getNearbyCityRange()`・`getNearbyCityCommerce(i)`・`isNearbyCityDoubleInCapital()`、`CyCity.getFormerCapitalBuildingProductionModifier(eBuilding)`

## `TraitInfo/TimeZones`（`iNumZones`・`YieldModifiers`・`CommerceModifiers`）

- ファイル: `CIV4TraitInfos.xml`（`CityEffects` の次）
- 2026-12-24（フェリペ2世の「世界では足りない」）。コードは `CvTimeZones.cpp`。
- 地図を東西に `iNumZones`（省略時 12）の「時間帯」に分け、自分の都市がある時間帯 1 つにつき、首都の産出に `YieldModifiers`（% 。`<iYield>` は食料・生産・商業）、商業に `CommerceModifiers`（%。`<iCommerce>` は金・研究・文化・諜報。2026-12-27）を足す。同じ時間帯に都市がいくつあっても 1 つ。
- 時間帯の番号は `x * iNumZones / 地図の幅`（`CvPlayer::getTimeZone`。中では 0 から、画面では 1 から）。どの大きさの地図でも同じ幅に分かれる（標準の 84 なら 7 タイルずつ）。左右がつながる地図でも、境目は x = 0。
- 複数の志向が持つときは、`iNumZones` は一番大きいもの、% は合計。
- 産出の % は `CvCity::getCityEffectYieldModifier`（`CityEffects/YieldModifiers` と同じ所。内訳の「志向」の行も同じ）、商業の % は `getCityEffectCommerceModifier` に足す。首都が移ると、新しい首都に付く。
- 都市がある時間帯の数（`CvPlayer::getNumCityTimeZones`）は控えを持つ（保存しない）。都市を得たとき・失ったとき・動かしたとき（`initCity`・`deleteCity`・`CvCity::relocate`）の `updateTimeZones` で数え直し、変わったら首都の商業と市民の割り当ても更新する。ロードの後は最初に使うときに数える。
- 出来事 `OnTimeZones`（`PyOnTimeZones`。`trait-hooks.md`）と `If/iTimeZones`（`actions.md`）で、決まった数に届いたときの効果を書ける。
- 縞模様: 開拓者（都市を建てられるユニット）か、それを乗せた船を選んでいる間、探索済みのタイル（水域も）を時間帯ごとに塗る。自分の都市がない時間帯は黄、ある時間帯は緑で、1 つおきに濃くする（`CvGame::addTimeZoneColoredPlots`。`updateColoredPlots` の、ユニットを選んでいるときの最初）。
- タイルの説明: 「時間帯7（まだ自分の都市がない）」か「時間帯7（自分の都市がある）」（`CvGameTextMgr::setPlotHelpTimeZone`、`TXT_KEY_PLOT_TIME_ZONE*`）。
- 説明文: 「地図を東西に12の時間帯に分ける」。志向を持つプレイヤーのゲーム中は「（今、自分の都市がある時間帯は5）」も付く（`parseTraitTimeZones`、`TXT_KEY_TRAIT_TIME_ZONES*`）。
- AI: `CvPlayerAI::AI_timeZoneValue`。都市を建てる場所の評価（`AI_foundValue`）に、自分の都市がない時間帯なら「% の合計 x 40」を足す（5 + 5 なら 400。海沿いと同じ重み）。征服した都市を破壊するかの判定では、その時間帯でただ 1 つの都市なら、その 1/10 を引く。
- Python: `CvTraitInfo.getNumTimeZones()`・`getTimeZoneYieldModifier(eYield)`・`getTimeZoneCommerceModifier(eCommerce)`、`CyPlayer.getNumTimeZones()`・`getTimeZone(iX)`・`isCityTimeZone(iZone)`・`getNumCityTimeZones()`・`getTimeZoneRecord()`
- 検証: `TRAIT_TEST_TIME_ZONES`
- **海の時間帯**（`iMinLandPlots`。2026-12-26）: 陸のタイル（山岳を除く）がこの数より少ない時間帯は、自分の艦船が一度入れば、都市がなくても永久に数える（%・`OnTimeZones` の両方）。省略時 0（なし）。陸と水はゲーム中に変わらないので、判定は保存せずに数える。航海した時間帯は `CvPlayer` のブロックの `uiFlag` 16（時間帯は 31 個まで）。`CvUnit::setXY` → `CvPlayer::visitTimeZone`。志向を得たときにすでにその海にいる船は、次に動いたときに数える。
  - 使う志向があると、「陸のない時間帯は、残りすべてに都市があれば数に入る」は働かない。
  - 縞模様は、まだ航海していない海の時間帯が青。タイルの説明は「時間帯7（海の時間帯。まだ航海していない）」。
  - AI はこのためには船を送らない。
  - Python: `CvTraitInfo.getSeaZoneLand()`、`CyPlayer.isSeaTimeZone(iZone)`・`isTimeZoneHeld(iZone)`

## `TraitInfo/FoodSharing`

- ファイル: `CIV4TraitInfos.xml`（`iFoodKept` の次）
- 2026-12-24（ミノア文明の「宮殿の倉」）。コードは `CvFoodSharing.cpp`。
- 毎ターン、交易網でつながった自分の都市どうしで、余った食料を分け合う。食料は動くだけで、合計は変わらない。
- 中のタグ（どちらも省略可。複数の志向が持てば、それぞれ合計して 100 まで）:
  - `iPercent`: ふつうの都市の余った食料の合計のうち、集める %。
  - `iFullCityPercent`: 限界の都市（人口が 1 増えると怒る市民が出る都市）の余った食料の合計のうち、集める %。省くと `iPercent` と同じ。
- `iDeliveryBonus`（2026-12-26）: 届く食料がこの % だけ増える（50 なら 10 を送ると 15 届く。端数は交易網全体で切り捨て）。受け取る側の必要な分を超えては集めない。省略時 0。複数の志向は合計する。説明文は `TXT_KEY_TRAIT_FOOD_SHARING_BONUS`、Python は `CvTraitInfo.getFoodSharingDeliveryBonus()`。
- 余った食料とは、産出する食料から消費する食料を引いたもの（都市画面の毎ターンの「+N」）。不衛生は消費に入る。
- 集め方: 2 つの合計に別々に % をかけ、端数は切り捨てる。それぞれ、余りの多い都市から 1 ずつ取る（同じなら人口の多いほうから）。成長できる都市のうちいちばん小さい 1 つからは取らない。
- 渡す順: まず、食料が足りない都市へ、人口の少ない順に足りない分だけ。残りは、成長できる都市へ、人口の少ない順に（同じなら先に建てた都市から）、そのターンに成長するのに足りない分だけ。どの都市も受け取れない分は、集めずに元の都市に残す（限界の都市の分を先に使う）。
- 成長できる都市とは、食料が足りていて、人口が 1 増えても怒る市民が出ず、「成長を避ける」を選んでおらず、開拓者や労働者（余った食料を使うもの）を作っていない都市。
- 限界の都市で食料が足りないときは、貯めた食料で払える間は渡さない（成長しないので貯めておく必要がなく、AI もわざと貯めた分を食べる）。
- 反乱中・無政府状態の都市は、出しも受け取りもしない。開拓者や労働者を作っている都市は、余りがないものとして数える。
- 計算（`CvPlayer::calculateSharedFood`）は、聞かれるたびに今の市民の配置で行う。`CvCity::foodDifference(true)`（成長・都市画面・都市の名札）に入り、`foodDifference(false)`（AI の市民の配置と建物の評価）には入らない。
- ターンの処理では、全都市の分を先に決めてから（`CvPlayer::fixSharedFood`）、都市を順に成長させる。途中で人口が変わっても、食料が消えたり増えたりしない。
- AI と市民の自動配置: BtS の `CvCityAI::AI_yieldValue` は、限界の都市の食料をほぼ 0 と見るので、市民が鉱山や専門家に移り、送る食料が残らない。そこで、限界の都市で、同じ交易網にほかの成長できる都市がある間（`CvCity::m_bSharedFoodWanted`）は、食料 1 を生産力 1 と同じ価値（15 × `iFullCityPercent` %）に数える（`AI_sharedFoodValue`、`CvCityAITags.cpp`）。どの都市も限界なら BtS のまま。
  - `m_bSharedFoodWanted` は、そのプレイヤーの都市のターンが終わるたびに 1 回だけ決め直し（`CvCity::updateSharedFoodWanted`）、変わったら市民を配置し直す。
- セーブ: `m_bSharedFoodWanted` を `CvCity` のブロックに保存（`uiFlag=5`）。分ける量は保存しない。
- 画面: 都市画面の食料の行が「10[食料] - 8[食べた食料] + 2[食料]」になる。人口のバーのマウスオーバーに「ほかの都市から: [食料]+2」か「ほかの都市へ: [食料]-1」。
- 説明文: `TXT_KEY_TRAIT_FOOD_SHARING`、2 つの % が違うときは `TXT_KEY_TRAIT_FOOD_SHARING_CAPPED`
- Python: `CvTraitInfo.getFoodSharingPercent()`・`getFoodSharingCappedPercent()`、`CyCity.getSharedFood()`
- 検証: `TRAIT_TEST_FOOD_SHARING`


## `TraitInfo/SeaCities`（`bFoundInOcean`・`IslandTerrain`・`bIslandHills`・`bNoInlandCities`）

- ファイル: `CIV4TraitInfos.xml`（`bFoundInForeignTerritory` の次）
- 2026-12-24（ハワイの 2 人目の指導者マウイの「神の釣り針」）。コードは `CvSeaCities.cpp`。
- 中のタグ（どれも省略可）:
  - `bFoundInOcean`: 船に乗った開拓者が、外洋で都市を建てられる。
  - `IslandTerrain`: そのときにできる島の地形（`TERRAIN_PLAINS` など）。省くか `NONE`、または水の地形なら、`GlobalDefines` の `LAND_TERRAIN`（草原）。丘陵と山岳の地形（`TERRAIN_HILL`・`TERRAIN_PEAK`）は書かない。
  - `bIslandHills`: 島を丘陵にする。
  - `bNoInlandCities`: 海（10 タイル以上の水域）に面していない陸に、都市を建てられない。海のない地図では働かない（1 つも建てられなくなるため）。征服・取引・寝返りで得た内陸の都市は持てる。
- 建てられる外洋（`CvPlot::isOpenOcean`）: 地形が `DEEP_WATER_TERRAIN`、10 タイル以上の水域、氷がない、陸に隣り合っていない。
- 都市どうしの距離: 島はどれも別の大陸になるので、BtS の「同じ大陸の都市から 2 タイル」では詰め込めてしまう。外洋では、どの大陸の都市からも `getMinCityRange()` を空ける（他国の都市も）。陸に建てるときは BtS のまま。
- 都市を建てる流れ（`CvPlayer::found` → `initFoundedCity`）: 先にタイルを陸に変え（`CvPlot::raiseIsland`。`setPlotType` が、隣の外洋を近海に変え、新しい大陸を作る）、それから BtS の `initCity` を呼ぶ。できる都市はふつうの沿岸の都市なので、船・灯台・港・海上の交易路はどれもそのまま働く。
  - タイルの上のユニット: BtS の `setPlotType` は、水と陸が入れ替わるときに `CvPlot::erase` で上のユニットを消す。島が浮かぶ間（`isRisingIsland`）は消さず、`verifyUnitValidPlot` で追い出すのも止めるので、船と積み荷は都市の港に残る。そのあとで `verifyUnitValidPlot` を呼び、残れない他国のユニットを隣に出す。
  - そのタイルの資源は消える。
- 地域（`CvRegions.cpp`）はゲームの始めに決めたままなので、島はどの地域にも入らない（新世界にも海外にもならない）。
- AI: 都市の候補地（`AI_foundValue`）に、自分の都市から 8 タイル以内の外洋も入れる。資源のあるタイルと、外洋に出られる開拓者用の船をまだ作れないときは除く。価値は、同じ周りを持つ沿岸の都市の 60%、志向の産出を足すと市民 1 人を養える水のタイル 1 つにつき +2%（100% まで）。最初の都市は、10 ターンのあいだ陸の沿岸を探してから。船が候補地に着くと、船の上の開拓者が建てる（`CvUnitAI::AI_foundOceanCity`）。開拓者が 1 人乗れば、船は護衛を待たずに出る（`CvUnitAI::AI_isOceanSettlerReady`。2026-12-29。BtS の船は満員になるか、護衛と労働者がそろうまで出ない。小さな島の守備隊は都市を離れないので、開拓者が船の上で 100 ターン以上待っていた）。
- 開始位置: 外洋は候補にならない。`bNoInlandCities` があると、開始位置も海に面した陸になる。海から始めるのは `StartBias/SeaStart`。
- 画面: 都市の建設のボタンの説明に「ここに島が浮かび上がり、都市が建ちます」か「志向により、海に面していない陸には都市を建てられません」（`setFoundHelp`）。船ではなく、乗っている開拓者を選ぶとボタンが出る。
- 建てたときの資源などは、`PyOnCityFounded` で共通関数 `addCityBonuses`（`trait-hooks.md`）を使う。
- セーブするデータはない（タイルの形は BtS が保存する）。
- 説明文: `TXT_KEY_TRAIT_SEA_CITIES_OCEAN`（島の地形。丘陵なら `_HILLS`）、`TXT_KEY_TRAIT_SEA_CITIES_NO_INLAND`
- Python: `CvTraitInfo.isFoundInOcean()`・`getIslandTerrain()`・`isIslandHills()`・`isNoInlandCities()`、`CyPlayer.isFoundInOcean()`・`isNoInlandCities()`
- 検証: `TRAIT_TEST_SEA_CITIES`
