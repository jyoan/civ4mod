# Trait Workshop — 他の MOD の調査（実ソースによる検証）

2026-12-07。`docs/archive/trait_workshop_mod_research.md`（ChatGPT の回答をまとめた資料）を、実際のソースとフォーラムの原文で確かめ直したもの。リポジトリの DLL・XML・Python は変更していない。

## 1. 材料

| MOD | 材料 | 場所 |
|---|---|---|
| Rise from Erebus（RifE）| DLL ソース（SVN r315）と Schema。Fall Further（FF）の DLL を引き継いだ後継で、FF のタグをすべて含む | `C:\claudeCode\refs\RifE` |
| A New Dawn（AND）| DLL ソース（Trunk r1096。現在の AND Resurrection 版）と Schema | `C:\claudeCode\refs\AND` |
| Caveman2Cosmos（C2C）| DLL ソース（v44 beta）| `C:\claudeCode\refs\Caveman2Cosmos`（既存）|
| Fall from Heaven 2 | DLL ソース 0.41o | `C:\claudeCode\ffh2src`（既存）|
| Mod Helper・DynTraits | DLL ソース | `<BTS>\Mods\`（既存）|
| Dawn of Civilization | DLL ソース | `C:\claudeCode\refs\DawnOfCivilization*`（既存）|
| Glory and Greatness 2.0 | 能力の一覧（フォーラムの原文）| ― |
| History Rewritten 1.25 | 志向の一覧（フォーラムの原文）| ― |

- RifE と AND は SourceForge の SVN から、`.cpp`・`.h` と Schema だけを取得した（取得の記録は各フォルダの `_fetch.log`）。
- `ffh2src\056Patch12_SDK` は FF ではなかった（FF のタグを 1 つも持たない）。

入手できなかったもの:

- Glory and Greatness と History Rewritten の本体: civfanatics と ModDB がボット確認の画面を返すので、自動ではダウンロードできない（回避はしない）。ブラウザでダウンロードしてもらえば調べられる。
  - G&G の能力は、Python で文明名を指定して書いたものと、他の作者のカスタム DLL（Asaf）。開発スレッドの投稿で確認した。汎用タグの移植元にはならないので、能力の一覧だけで足りる。
  - HR は K-Mod を土台にしている。実装方法はページに書かれていない。
- Fall Further 本体（051、ModDB）: RifE で代用した。
- World of Civilization: 中身は分割読み込み（モジュール）の仕組みで、能力を増やすものではない。同じ系統（WoCLite）を RifE が取り込んでいるので、必要なら RifE で見られる。

ライセンス（SourceForge の表示）: RifE は GPLv3、AND は Public Domain、WoC は GPLv2。C2C は未確認。これまでどおり、考え方だけを借りてコードは自分で書く。

## 2. 前資料の記述の検証

### Fall Further のタグ（3.1 節）

10 個すべて実在した（RifE の `CvInfos.cpp`、FF の開発者向けガイドの原文）。置き場所と意味の訂正:

| タグ | Info | 実際の内容 |
|---|---|---|
| `bLimitedSelection` | 文明 | 一覧に書いたユニット以外をすべて作れなくする |
| `FeatureHealthPercentChanges` | 文明 | 地形の特徴の衛生を変える（無いものは作れない）|
| `iModReligionSpreadChance` | 志向 | 宗教の自然伝播の % 補正。-100 未満で聖都の創始も止める |
| `TrainXPCaps`・`TrainXPRates` | 建物 | 兵科の一覧。その都市にいるユニットが毎ターン得る経験値の上限・速度を上げる（`Global...` は全都市）|
| `EquipmentPromotion` | 建物 | 建物を「持ち運べる昇進」にする。持ち主のいない置き場のユニットに付けて地上に落とす |
| `iPromotionDuration` | 昇進・呪文 | 昇進の有効ターン数。ユニット × 昇進ごとに残りターンを持つ（セーブあり）。呪文の側は上書き |
| `TechBuildDiscounts` | 作業 | タイルの持ち主の技術で作業を速める |
| `PrereqGlobalBuildingClassNOTs` | 建物 | Team・Global × AND・OR・NOT の 6 個の組の 1 つ |
| `bRemoveHasAttacked` | 呪文 | 攻撃済みを解除し、同じターンにもう一度攻撃できる |

- 前回 Claude が「FFH2 系のソースには `EquipmentPromotion` しかない」と書いたのは、FF 本体のソースを見ていなかったため。誤りだった。

### そのほかの記述

| 前資料の記述 | 結果 |
|---|---|
| C2C の Expression System（条件を XML で組む）| 実在。`BoolExpr`・`IntExpr` で約 1,900 行。前提として、都市・ユニット・プレイヤーなどを同じ形で扱う `CvGameObject`（約 1,900 行、boost の bind を多用）が要る。使い道は建物・ユニットの生産条件、昇進の付与条件、新しい都市への無料の建物、出現、プロパティの発生条件。**志向には使っていない** |
| C2C の Property System | 実在（約 2,600 行）。都市・ユニット・タイル・プレイヤー・チーム・ゲームに値を持たせ、発生源・減衰・隣への伝播を XML で書く。**効果は主に「値が範囲内なら建物を自動で建てる／昇進を付ける」**で、当 MOD が避けているダミー建物の方式 |
| Property System の文明ごとの表（ローマ化度・天命・名誉・恐怖・移民需要・金融資本・信仰心・革命意識）| どの MOD にも実装はない（前資料も「構想」と書いている）。C2C の Property は犯罪・汚染・教育など 7 種類と、未完成の遊牧民の 4 種類（タイル単位）で、文明に固有のものはない。DoC のモンゴルの恐怖とアメリカの移民は、値を溜めない即時・定期の規則（8 章）|
| C2C の Developing Leaders | ゲームオプション。文化の累計で指導者のレベルが上がり、ポップアップで志向を選ぶ（AI も選ぶ）|
| AND は C2C より初期で、依存の少ない実装 | 半分だけ正しい。現在の AND は C2C と同じ系統の `BoolExpr`・Property・Outcome・Spawn を持つ（どちらが先かは未確認）。AND にしかないものは少ない（外交の態度を変える社会制度のタグ、都市の接続による商業、文明名の変化 `CivNameInfo` など）|
| Mod Helper の `PythonDoTurn` など | 実在。当 MOD はすでに同じ役割のフックを持つ（名前は `Py...`）。当 MOD に無いのは `PythonAIWeight`（AI の評価値）と `PythonHelp`（説明文を Python で作る）|
| G&G の能力は汎用タグかハードコードか（要確認）| ハードコード（Python で文明名を指定）|
| HR の志向 | 一覧は前資料のとおり（20 種類）|
| WoC | 分割読み込みの仕組み。当 MOD は `ModularLoading = 0` |

## 3. 機械的な比較

各 DLL が `read()` で読む XML タグの名前を抜き出し、BtS 3.19 の元のソース・当 MOD と比べた。名前だけの比較なので、意味が同じで名前が違うタグは「当 MOD に無い」側に入る（実際の対応は 4〜6 章で人が確かめた）。

| MOD | BtS に無いタグ（既存の Info）| 新しい Info |
|---|---|---|
| 当 MOD | 556 | 呪文 |
| C2C | 1,046 | Property・PromotionLine・Outcome・Spawn・Heritage など。兵科（UnitCombat）に 269 個のタグ |
| RifE | 794（FFH2 にも無いもの 667）| StateName・SpawnGroup・Affinity・ClimateZone など |
| AND | 413 | CivName・CulturalAge・Property・Outcome・Spawn など |
| DynTraits | 163 | TraitTrigger |
| DoC | 126 | なし |
| Mod Helper | 41 | ActionButton |

- 抽出の結果は scratchpad の一時ファイルなので残らない。必要になったらこの方法でもう一度作る。

## 4. 仕組みごとの評価

「規模」は当 MOD に入れる場合の見積もり（小: タグ数個、中: 新しい仕組み 1 つ、大: 戦闘や AI まで手を入れる）。

| 仕組み | 移植元 | 当 MOD の対応 | 足りないもの | AI | 規模 |
|---|---|---|---|---|---|
| プレイヤーの数値（ゲージ）| RifE のアラインメント（善悪・倫理の 2 本。固定）、RifE・DynTraits の志向カウンター、C2C の Property | なし（累計は撃破数と占領都市数だけ）| 値を XML で定義し、出来事で増減させ、閾値で効果を出す仕組み | 効果が自動なら不要 | 中 |
| 条件式 | C2C・AND の `BoolExpr` | `ConditionalFreeTraits`（志向）、`CityPrereqs`（建物・ユニット）、`PyCondition` | AND・OR・NOT の組み合わせ、Info をまたぐ共通の条件 | 不要 | 大 |
| 段階的な志向 | C2C の Developing Leaders、DynTraits・RifE（親子の志向、排他、クラスごとの上限）| `ConditionalFreeTraits`・`TraitGain` | 排他、選択のポップアップ、ゲージによる成長 | 選択式なら要 | ゲージの上に小 |
| 期限付きの昇進 | RifE `iPromotionDuration` | `Expire/iChance`（確率）、`bByCombat`、`bWhenHealed` | 確定のターン数 | 不要 | 小〜中 |
| 指導者の外交 | RifE `HatedCivic`・`BonusAttitudeModifiers`・`FavoriteWonder`、C2C・AND の拒否の閾値（労働者・軍事ユニット・企業・事務総長の票）と勝利の重み、AND の社会制度による態度（強国・弱国・全員）| `iAttitudeChange` など | 嫌いな社会制度、資源による態度、AI の取引の閾値 | AI 自身の挙動なので自動 | 小 |
| 文明名の変化 | RifE `StateNameInfo`、AND `CivNameInfo` | なし | 都市数・社会制度・宗教・属国・征服数などで国名を変える | 不要 | 中 |
| 出現（Spawn）| C2C・AND `SpawnInfo`（地形・緯度・時期・密度・条件式）、RifE の巣と `SpawnGroupInfo` | なし | 蛮族・動物・特定のユニットを XML の条件で出す | 不要 | 中〜大 |
| 戦闘による文化の移動（IDW）| RifE `bInfluenceAllowed` と勝利・敗北・略奪の補正（志向・社会制度・技術・ユニット）| なし | 戦闘に勝つと周りのタイルの文化が動く | 自動 | 中 |
| 都市数の上限 | C2C・AND `iCityLimit`・`iCityOverLimitUnhappy` | `iMaxCities`・`iMaxCitiesPercent`（FFH2 から取り込み済み）、`bOneCityChallenge` | 技術・建物・社会制度で上がる上限、上限超過の不満 | 入植の判断に要 | 小〜中 |
| 都市の人口の上限 | RifE `iInitialCityCap`（志向）・`iMaxCityCap`・`iCityCapModifier`（建物・技術）。レギオン（`TRAIT_UNDYING`）は人口 6 で始まり、建物で上限が上がる。上限を超えた都市は毎ターン人口 -1 | なし | 都市の大きさの上限と、それを上げる手段 | 成長の判断に要 | 小〜中 |
| 都市の接続による商業 | AND `iDomesticConnectedCommerce` など | なし | 道でつながった都市の数による商業 | 自動 | 小〜中 |
| Python の AI 評価・説明文 | Mod Helper `PythonAIWeight`・`PythonHelp` | フックの説明文は手書き | 説明文を式から作る | ― | 小〜中 |
| 装備 | FF・RifE `EquipmentPromotion` | なし | 建物を昇進として運ぶ | 要 | 大 |
| 複数の兵科 | C2C `SubCombatTypes` | なし | 1 つのユニットに複数の兵科 | 要 | 大 |
| 指揮官と配下 | FF・RifE | なし | 昇進を指揮官から配下へ配る | 要 | 大 |

- プレイヤーのゲージは、前資料が S とした Property System の、当 MOD に合う形にあたる。3 つの MOD が別々に作っているので、需要は確か。
  - RifE のアラインメントは「建物・社会制度・宗教・ユニットの数で、目標の値へ毎ターン近づく」方式。前提条件（`PrereqAlignments`）と外交の態度にも使う。ゲージは 2 本で固定。
  - RifE・DynTraits は、出来事（都市の占領・偉人の誕生・交易路の数・余った衛生など）で志向ごとのカウンターを増やし、閾値で志向を得る。
  - C2C は値の発生と伝播が細かい代わりに、効果がダミー建物に頼る。
  - 当 MOD で作るなら、効果は「閾値で志向を得る」（`ConditionalFreeTraits` に条件を足す）にすれば、今ある志向のタグがすべて使え、ダミー建物も要らない。
- 推奨しない 3 つ（装備・複数の兵科・指揮官）は、AI の判断コードが要るうえ、戦闘や昇進の土台まで変わる。
- 条件式は便利だが、移植すると `CvGameObject` の抽象化ごと入れることになり、今の `ConditionalFreeTraits` や `CityPrereqs` と二重になる。条件が足りない場面が出たら、そのつど条件を足すほうが安い。

## 5. 小さなタグの候補

既存の仕組みに足すだけのもの。AI は効果が自動なので対応不要。

志向（新規、または他の Info から志向へ）:

- 都市の文化レベルごとの産出・商業（HR の創造志向・勤勉志向）
- 平時の商業 % `PeaceCommerceModifiers`、交易路の商業 % `TradeCommerceModifiers`（RifE）
- 黄金時代中のタイルの産出・商業 `GoldenAgeYieldChanges`・`GoldenAgeCommerceChanges`（C2C）
- 世界遺産・国家遺産・チームのプロジェクトごとに専門家 1 人 `bFreeSpecialistper...`（C2C）
- 首都・聖都で作ったユニットの経験値 `iCapitalXPModifier`・`iHolyCityof...XPModifier`（C2C）
- 排他の志向 `DisallowedTraitTypes`（C2C）・`MutuallyExclusives`（DynTraits）。志向を得る仕組みが増えたので、組み合わせを禁じる手段

社会制度（志向にも同じ名前で持たせられる）:

- 人口 1 あたりの食料の消費 `iFoodConsumptionPerPopulation`（RifE）
- 文化レベルの上限 `MaxCultureLevel`、都市圏の外への文化の拡大 `bExpandBeyondPlotRadius`（RifE）
- 交戦相手と外交できない `bNoDiplomacyWithEnemies`、戦時だけ採用できる `bPrereqWar`（RifE）
- 強国・弱国・全員への態度 `iPowerfulRelationsChange` など（AND）

そのほか:

- 資源の所有で技術の費用が変わる `BonusCostShifts`・`BonusCostMods`（RifE、技術）。当 MOD の `KnownTechCost` は既知の技術によるもの
- 自分の領土で略奪した敵に収入を与えない `bNoEnemyPillagingIncome`（AND、建物）
- Team・Global の前提の建物 6 個（RifE、建物）

FFH 系（FFH2・RifE）の、文明の遊び方を変える志向:

- 取り込み済み: 都市数の上限と広い都市圏（クリオテイツの `bSprawling` → `iMaxCities`・`iCityRadiusChange`）、蛮族との同盟（燃えさしの氏族 → `Barbarian/bAlly`）、志向のランダムな入れ替え（バルセラフの `bInsane` → `TraitGain/RandomBasic`）、征服した文明の固有ユニット・建物（エロヒムの `bAssimilation` → `Conquest/bLearnUniqueUnits`・`bLearnUniqueBuildings`）
- まだ無いもの:
  - 宗教を持てない `bAgnostic`（グリゴリ）。RifE には固有の宗教だけの `bUniqueCult`、国教を持たない `bIntolerant` もある
  - 食料で人口が増えない `bIgnoreFood`（インファーナル・サイオン。人口は別の手段で増やす）
  - 一定ターンごとに志向を選び直す `bAdaptive`（当 MOD の入れ替えはランダムだけ）
  - 最初の都市の前から研究できる `bNomadic`（RifE）。`CvPlayer::isResearch` の都市の判定を外すだけで、RifE の配布データ（本体と 3 つのモジュール）で使っている志向はない
- FFH2 の文明ごとの大きな仕組み（カラビムの吸血、カザドの金庫、シェイムのハルマゲドンなど）は、Python で文明名を指定して書いてある（文明ごとに 12〜28 か所）。

## 6. G&G・HR の能力と当 MOD

G&G（40 文明 × 3 能力）と HR（20 志向）のうち、規則を変える能力のほとんどは当 MOD のタグで書ける（捕獲 `CombatSpoils/iCapturePercent`、奴隷化 `Enslavement`、領内の損耗 `Borders/EnemyAttrition`、占領の抵抗 `iOccupationTimeModifier`、首都にある建物の生産 `iCapitalBuildingProductionModifier`、積載 `iCargoChange`（昇進）、他国の領土の通行 `bRivalTerritory`（昇進）、取引の許可 `Abilities`、技術なしの社会制度 `NoTechCivics`、金の利子 `GoldInterest` など）。

書けないもの:

| 能力 | 出典 | 案 |
|---|---|---|
| 文化レベルごとに商業・生産 +1 | HR 創造・勤勉 | 5 章の志向のタグ |
| 道なしで資源を共有 | G&G クメール | 新しいタグ（中）|
| 自分の領土で略奪した敵に収入なし | G&G スカンジナビア | AND と同じタグ（小）|
| 自分の領土で倒した敵が、近くの都市の文化になる | G&G 日本 | `PyOnCombatWon` のフックで書ける |
| 都市を得ると相手の研究を得る | HR 帝国 | `PyOnCityAcquired` のフックで書ける |

## 7. 推奨

1. **プレイヤーのゲージ**（4 章の 1 行目）。他の MOD の共通の答えで、当 MOD に無い唯一の大きな部品。効果は志向に任せる。
2. **小さなタグ**（5 章から選ぶ）。特に文化レベルごとの産出と排他の志向。
3. **指導者の外交のタグ**。保留中の案「置き換える前の好きな社会制度への態度」（毛沢東・徳川の固有の社会制度で失われた態度）と同じ系統なので一緒に扱える。
4. **期限付きの昇進**。フック・呪文・投票で配る一時的な効果に使える。
5. 文明名の変化・IDW・出現は、文明のデザインで使い道が決まってから。

## 8. プレイヤーの数値の実例（溜まり方と使われ方）

RifE のアラインメント（`CvPlayer::updateAlignment`・`updateAlignmentShift`、数値は RifE の XML）:

- 範囲は -750〜+750。-250 以下が悪、+250 以上が善、間が中立（`BROADER_ALIGNMENT_*`）。
- 毎ターン計算し直す基準値: 指導者（Sabathiel +555、Gaius -750）+ 国教（Empyrean +250、Ashen Veil -250）+ 採用中の社会制度（奴隷制 -16、Liberty +10）。
- 出来事で永久に加算: 都市の破壊（-2 と人口 2 につき -2）、人口による緊急生産（-1 と人口 1 につき -1）、建物の完成（奴隷市場 -10、診療所 +5）、ユニット・プロジェクト・呪文・イベント・最初に得た技術。
- 目標へ寄せる動き: 建物・ユニット・社会制度・国教が目標値と 1 ターンの移動量を持つ（Runes of Kilmorph は +325 へ毎ターン 3）。動いた分は減衰し、5 ターンごとに一部が永久分に移る（この足し算には誤りがある: `changeBroadShiftAmount`）。
- 使い方は善・中立・悪の 3 段階: 建物・ユニット・社会制度・プロジェクト・イベントの許可と禁止（奴隷制は善だと採用できない）、段階の組み合わせによる AI の態度、AI の技術選び。

DynTraits の志向カウンター（RifE も同じ系統で、志向のタグに直接書く）:

- 志向ごとに 1 本。`CIV4TraitTriggerInfos.xml` の 200 個のトリガーが加算する（建物の完成 104、毎ターン 29、施設 19、ユニットの生産 10、偉人の誕生 8 など）。
- 加算は「固定値 + 今の値の %（上下限つき）+ 乱数」。世襲制の採用中は毎ターン、権威志向に今の値の 5%（4〜12）。偉人の誕生で哲学志向に乱数と 20〜50%。
- データに減る加算も減衰もない。
- 閾値（100 × ゲーム速度の成長 %）を超えると志向を得る。志向のクラス（文明・性格・政治・技術・短所）ごとに上限があり、上限なら最も弱い志向の値 + 差（ターンとともに増え、100 ターン目で 30）を超えた志向が置き換える。

C2C の Property（`CIV4PropertyInfos.xml`）:

- 値は都市とタイルごと（プレイヤーへの集計は可燃性の 1 か所だけ）。犯罪・可燃性・水質汚染・大気汚染・疫病・教育・観光の 7 種類。
- 発生源は 16 種類の Info に書ける。酒場は犯罪 +3/ターン、警察署 -40、刑務所 -70、アカデミーは教育 +20。汚染と疫病は人口に比例する。
- 毎ターン減衰（犯罪は都市で 6%）し、都市・周りのタイル・隣の都市へ広がる。
- 効果は値の範囲ごとの自動の建物（犯罪だけで 86 個。落書きは 50 以上で幸福 -1・文化 -2・観光 -1）。AI は値ごとの重み（犯罪 -150）で評価する。建設条件のタグ（`PrereqMinProperties`）は通常の建物のデータでは使っていない。

DoC のモンゴルの恐怖とアメリカの移民（数値を溜めない）:

- 恐怖（`CvUnit.cpp`、文明をコードで指定）: 交戦中の敵の都市の隣に、その都市の守備より強い軍で入ると、その都市が max(3, 人口 / 3) ターンの騒乱になる。1 都市につき 1 回。
- 移民（`Rules.py`）: 3〜7 ターンごとに、旧世界の不満や飢えのある都市から、新世界の食料と幸福に余裕のある都市へ人口 1〜2 が移る。アメリカは受け入れた都市でさらに人口 +1 と 10 ターンの幸福。都市の値はそのつど計算し、保存しない。
- 表のほかの文明の DoC の能力は別の内容（ローマ: 首都にある建物の生産 +30%、中国: 成長後の食料 +25%、日本: 中世の技術をすべて得た後の研究、オランダ: 交易会社、アラブ: 征服した都市への国教と寺院、フランス: 外交）。

## 9. 未確認のこと

- 各タグの細かい挙動。実装の前に、移植元の該当する関数を読む。
- 3 章の数は名前の比較なので、意味の重なりは数えていない。
- G&G・HR の実際のコード。
