For Civilization IV: Beyond the Sword 3.19.

| File | Mod | Edition |
|---|---|---|
| `Trait_Workshop_Civs_2.0_en.zip` | Trait Workshop: Civilizations (new traits for all civilizations and leaders) | English (Steam / disc) |
| `Trait_Workshop_Civs_2.0_ja.zip` | Trait Workshop: Civilizations | Japanese (CyberFront) |
| `Trait_Workshop_2.0_en.zip` | Trait Workshop (the framework for modders) | English (Steam / disc) |
| `Trait_Workshop_2.0_ja.zip` | Trait Workshop | Japanese (CyberFront) |
| `Trait_Workshop_Civs_2.0_ja-steam.zip` | Trait Workshop: Civilizations | Japanese (English Steam + unofficial Japanese patch from civ4multi.info; start with Civ4BeyondSword_japan.exe) |

Players: take Trait Workshop: Civilizations (it includes the framework). Modders: take Trait Workshop, and read the `Manual` folder.

Delete the folder of 1.0 before you extract 2.0, and start a new game: saved games of 1.0 are not supported.

## Trait Workshop: Civilizations

### Four new civilizations

| Civilization | Civilization trait | Leader and unique trait | In short |
|---|---|---|---|
| Vatican | Holy See | Innocent III: Plenitude of Power | One city with a wide city area. The Pope of the Apostolic Palace, with excommunication and crusades. |
| Huns | Great Migration | Attila: Scourge of God | At most three cities, which can move, even across water. Yields and combat strength grow with the resources. |
| Hawaii | Wayfinding | Kamehameha I: Law of the Splintered Paddle | Starts at sea in double canoes. Rewards for exploring the ocean. |
| Vandals | Lord of the Barbarians | Gaiseric: Sack of Rome | Allies of the barbarians. Gold from plunder. |

### Five new leaders of existing civilizations

| Leader | Civilization | Unique trait | In short |
|---|---|---|---|
| Hideyoshi | Japan | Tenkabito | Soldiers build roads and the Overnight Castle. |
| Pachacuti | Inca | Tawantinsuyu | Terraces (Andenes) and tunnels through mountain ranges. |
| Kennedy | America | New Frontier | Cheaper research of technologies nobody has, and a better spaceship. |
| Frederick II | Holy Roman Empire | Stupor Mundi | Researches one era ahead without the prerequisites. |
| Harun al-Rashid | Arabia | One Thousand and One Nights | More random events, fewer bad ones, and chains of stories. |

### Changes to existing civilizations and leaders

- Hannibal gets a second unique trait, Italian Campaign: more experience abroad, and cheaper upgrades anywhere.
- Roosevelt (Arsenal of Democracy): lend-lease now sends military units only, to civilizations with Open Borders (teammates and vassals need none).
- Mali (Trans-Saharan Trade): the yields from desert tiles now work in every city, not only in the capital.
- Stalin (Cheka): espionage points from before the first contact are kept.
- Vikings (Longship): the units on a sunk ship wash ashore (except on the ocean).
- Asoka: the traits he gets after a war showed the names of Tokugawa's (Pax Tokugawa). They are called Rule of Dhamma and Edicts of Dhamma again.
- China (Hundred Schools): each thinker has a look of its own.
- Maritime is now a basic trait, so it can be drawn where a random basic trait is given.
- The Civilopedia no longer lists the traits that no leader or civilization has.

## The framework (in both mods)

### New tags and Python

- Cities: `CityEffects` (effects only in cities that meet a condition), long aqueducts, One City Challenge for one civilization, stacked bonuses, a city radius up to 4.
- Diplomacy: excommunication and crusade resolutions, conditions of lend-lease, espionage kept before the first contact.
- Barbarians: traits that make a permanent alliance with them.
- Military: upkeep and supply of units, moves and upgrades, combat bonuses from a technology lead.
- Technology: cheaper technologies that nobody has, research without prerequisites, technologies, civics and worker builds that a trait cannot use.
- Events: how often they happen, avoiding bad events, texts for ignoring one, chains of events.
- Improvements: yields to adjacent tiles, tunnels, forts in enemy territory, builds from the adjacent tile, improvements that turn into others.
- Others: projects that move a city (with techs also across water), yields that grow with the number of resources, construction by military units, shipwrecks, free units from buildings, spaceship traits, walls that turn your land into a labyrinth when war is declared on you.
- Map edges (experimental): `MapWrap` lets a trait connect the east-west or north-south edges of the map, also during the game. No civilization uses it yet, and the manual does not describe it yet.
- The walls of the labyrinth are drawn as lines. The pictures of the Great Wall are in the optional module `EdgeWalls` (it is read only with `ModularLoading = 1`).

The manual describes each of them.

### Other changes

- The civics screen shows every adopted civic of a category that has more than one slot.
- The text of a trait lists its unique processes and espionage missions also before a game.
- The AI uses lend-lease, hands captured cities to the barbarians, and keeps the deals that give it a second copy of a resource that counts.
- Fixed: a city lost by conquest, trade or razing left the commerce that traits give each city in the income of its old owner.
- Fixed: extra unhealthiness that civics, traits or events add to a building was counted twice.

## For modders

### Old tags

2.0 still reads these tags of 1.0 and writes a `Deprecated tag: ...` line into xml.log. The next release removes them.

| 1.0 | 2.0 |
|---|---|
| `CapitalYieldModifiers` | a `CityEffect` with `CityCondition/bCapital` and `YieldModifiers` |
| `CapitalCommerceModifiers` | the same condition with `CommerceModifiers` |
| `CapitalTerrainYieldPercents` | the same condition with `TerrainYieldPercents` |
| `FormerCapitalBuildingProductionModifiers` | `CityCondition/bFormerCapital` with `BuildingProductionModifiers` |
| `NearbyCityCommerce/bDoubleInCapital` | another `CityEffect` with `CityCondition/bCapital` and the same `NearbyCityCommerce` |
| `CityFoundedUnit/bCoastalOnly` | `CityFoundedUnit/CityCondition/bCoastal` |
| `ForbiddenCivics` of a trait | `DisableTraits` of the civic |

### Removed Python functions

- `CvTraitInfo`: `getCapitalYieldModifier`, `getCapitalCommerceModifier`, `getCapitalTerrainYieldPercent`, `getFormerCapitalBuildingProductionModifier`, `getNearbyCityRange`, `getNearbyCityCommerce`, `isNearbyCityDoubleInCapital`, `isCityFoundedUnitCoastalOnly`, `isForbiddenCivic`
- `CyCity.getFormerCapitalBuildingProductionModifier`
- `CyPlayer.isForbiddenCivic`

---

Beyond the Sword 3.19 用です。

遊ぶ人は Trait Workshop: Civilizations を（枠組みも入っています）、Mod 作者は Trait Workshop を選んでください。日本語版（サイバーフロント版）は `_ja.zip` です。Steam 英語版に非公式日本語化パッチ（civ4multi.info）を入れて遊ぶ場合は `_ja-steam.zip` を使い、`Civ4BeyondSword_japan.exe` から起動してください。

1.0 のフォルダを削除してから 2.0 を展開し、新しいゲームで始めてください（1.0 のセーブは引き継げません）。

## Trait Workshop: Civilizations

### 新しい 4 文明

| 文明 | 文明の志向 | 指導者と固有の志向 | ひとことで |
|---|---|---|---|
| バチカン | 聖座 | インノケンティウス3世「教皇権」 | 広い都市圏を持つ 1 都市の国。バチカン宮殿の教皇として、破門と十字軍を使う |
| フン | 民族大移動 | アッティラ「神の鞭」 | 移動できる都市が 3 つまで（水も越える）。資源の数だけ産出と戦闘力が伸びる |
| ハワイ | 星の航海術 | カメハメハ1世「砕けた櫂の法」 | 双胴カヌーで海から始まる。海の探検に報酬 |
| ヴァンダル | 蛮族の盟主 | ガイセリック「ローマ略奪」 | 蛮族と手を組み、略奪で稼ぐ |

### 既存の文明の新しい指導者 5 人

| 指導者 | 文明 | 固有の志向 | ひとことで |
|---|---|---|---|
| 豊臣秀吉 | 日本 | 天下人 | 兵が道路と一夜城を造る |
| パチャクティ | インカ | タワンティンスーユ | 棚畑（アンデネス）と、山脈を抜けるトンネル |
| ケネディ | アメリカ | ニューフロンティア | 誰も持たない技術が安くなり、宇宙船にも強い |
| フリードリヒ2世 | 神聖ローマ帝国 | 世界の驚異 | 前提技術なしで 1 つ先の時代まで研究できる |
| ハールーン・アッ＝ラシード | アラビア | 千夜一夜物語 | ランダムイベントが増え、悪いものは減る。物語の連続イベント |

### 既存の文明と指導者の変更

- ハンニバルに 2 つ目の固有の志向「イタリア遠征」を足しました（領土外の戦いで経験値が増え、どこでも安くアップグレードできます）。
- ルーズベルト（民主主義の兵器廠）: レンドリースで送れるのは軍事ユニットだけで、相手は相互通行条約を結んだ文明になりました（チームメイトと属国は条約なしで送れます）。
- マリ（サハラ交易）: 砂漠の産出が、首都だけでなく全都市で効くようになりました。
- スターリン（チェカ）: ほかの文明と接触する前の諜報ポイントも貯まります。
- ヴァイキング（ロングシップ）: 沈んだ船に乗っていたユニットは、近くの陸に流れ着きます（外洋を除く）。
- アショーカ: 戦後に得る志向が、徳川の名前（天下泰平）で表示されていたのを、「ダルマの治世」「ダルマの勅令（戦時）」に直しました。
- 中国（諸子百家）: 思想家のユニットが、それぞれ専用の見た目になりました。
- 海洋志向が基本志向になりました。基本志向をランダムに得る仕組みの候補にも入ります。
- どの文明・指導者も持たない志向は、市民百科に出なくなりました。

## 枠組み（両方の Mod）

### 新しいタグと Python

- 都市: `CityEffects`（条件を満たす都市だけに効く効果）、長い水道、文明ごとの「1都市チャレンジ」、資源の重ねがけ、都市圏の半径が最大 4
- 外交: 破門と十字軍の決議、レンドリースの条件、接触前の諜報の蓄積
- 蛮族: 蛮族と永久同盟を結ぶ志向
- 軍事: ユニットの維持費と補給費、移動力とアップグレード、技術の差による戦闘力
- 技術: 誰も持たない技術の割引、前提技術なしの研究、志向で使えなくする技術・社会制度・作業
- イベント: 発生率、悪いイベントの回避、無視したときの文言、連続イベント
- 施設: 隣のタイルへの産出、トンネル、敵地の要塞、隣のタイルからの建設、ほかの施設への変化
- そのほか: 都市を移すプロジェクト（技術があれば水も越える）、資源の数で増える産出、軍事ユニットによる建設、難破、建物が生むユニット、宇宙船の志向、宣戦されると国土が迷宮になる壁
- 地図の端（実験版）: `MapWrap` で、志向が地図の東西・南北の端をつなげます（ゲームの途中でも）。使う文明はまだなく、マニュアルにもまだ書いていません。
- 迷宮の壁は線で描きます。万里の長城の絵は、任意のモジュール `EdgeWalls` に入れました（`ModularLoading = 1` のときだけ読まれます）。

それぞれの書き方はマニュアルにあります。

### そのほかの変更

- 社会制度の画面で、枠が 2 つ以上ある区分は、採用中の社会制度をすべて表示します。
- 志向の説明文の「固有の生産」と「使える諜報任務」が、ゲームを始める前にも出るようになりました。
- AI がレンドリースを使い、占領した都市を蛮族に引き渡し、重ねがけできる 2 個目の資源の取引を切らないようになりました。
- 修正: 占領・譲渡・焼き払いで失った都市の分の、志向の商業が、元の持ち主の収入に残っていました。
- 修正: 社会制度・志向・イベントが建物に足す不衛生が、2 回数えられていました。

## Mod 作者の方へ

### 古いタグ

2.0 は 1.0 の次のタグも読みますが、xml.log に `Deprecated tag: ...` の行を出します。次の版で削除します。

| 1.0 | 2.0 |
|---|---|
| `CapitalYieldModifiers` | `CityCondition/bCapital` と `YieldModifiers` を持つ `CityEffect` |
| `CapitalCommerceModifiers` | 同じ条件と `CommerceModifiers` |
| `CapitalTerrainYieldPercents` | 同じ条件と `TerrainYieldPercents` |
| `FormerCapitalBuildingProductionModifiers` | `CityCondition/bFormerCapital` と `BuildingProductionModifiers` |
| `NearbyCityCommerce/bDoubleInCapital` | `CityCondition/bCapital` と同じ `NearbyCityCommerce` を持つ `CityEffect` をもう 1 つ |
| `CityFoundedUnit/bCoastalOnly` | `CityFoundedUnit/CityCondition/bCoastal` |
| 志向の `ForbiddenCivics` | 社会制度の `DisableTraits` |

### 削除した Python の関数

上の英語の一覧（Removed Python functions）のとおりです。
