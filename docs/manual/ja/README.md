# Mod 作者向けマニュアル: 目次

このマニュアルは、この Mod が Civilization IV: Beyond the Sword に追加した XML のタグ、Python のフック、ルールを説明します。この Mod の狙いは、XML から設定できる要素を増やすことです。新しい効果は、Info（主に志向 `TraitInfo`）のタグとして足し、特定の文明だけのための専用コードを DLL に書きません。タグを書けば、DLL と Python が働きます。

章は分野ごとに分かれています。作りたいものに合う章を開き、タグの見出しを読んでください。どのタグも同じ形式で、値、働き、XML の例、読み出す Python 関数の順に書いてあります。

## 章の一覧

### はじめての人へ

XML を書いたことがなくても大丈夫です。この 2 つから始めてください。

| 章 | 内容 |
|---|---|
| [first-trait.md](first-trait.md) | 最初の志向を作る。Mod を複製し、自分の志向を 1 つ足し、指導者に持たせて遊ぶまでを、順番に。うまくいかないときの表も。 |
| [samples.md](samples.md) | コピーして使える見本 10 個（志向・ユニット・昇進・建物・社会制度・宗教）。専用のタグと `Actions` のどちらで書くかの早見表も。 |

### 志向

志向（`CIV4TraitInfos.xml` の `TraitInfo`）は、新しい効果を置く主な場所です。プレイヤーが持つすべての志向の値は合計されます。

| 章 | 内容 |
|---|---|
| [trait-economy.md](trait-economy.md) | 産出、商業、幸福、衛生、専門家、偉人、黄金期、交易路、国庫（利子と借金）。志向の章に共通のルールもあるので、最初に読んでください。 |
| [trait-military.md](trait-military.md) | ユニット、戦闘、征服、昇進、経験値、維持費、ほかの指導者の基本志向を得る `TraitGain`。 |
| [trait-cities.md](trait-cities.md) | 都市の建設（1 都市チャレンジを含む）、都市圏、国境と文化、占領した都市、都市の建物。 |
| [trait-territory.md](trait-territory.md) | 地域区分（新世界・海外・遠方）、地形と地形の特徴、移動、蛮族、資源の発見、開始位置。 |
| [trait-religion.md](trait-religion.md) | 都市の宗教、宣教師、宗教の伝播、他国の文化による不満。 |
| [trait-diplomacy.md](trait-diplomacy.md) | 他国の情報、接触前の諜報、AI の態度、交易（取引を含む）、属国、ユニットの貸与、大義のある戦争（正戦）、バチカン宮殿と国連の決議（破門・十字軍）、国際会議の法。 |
| [trait-rules.md](trait-rules.md) | 社会制度、技術、陳腐化、固有ユニット、急ぎ、余った食料での生産、ランダムイベント、そのほかのゲームルール。 |
| [actions.md](actions.md) | `Actions`: 志向・ユニット・昇進・建物・技術・社会制度・宗教・企業・プロジェクト・施設に、出来事の効果（都市を建設した、宣戦された、戦闘に勝った、1 歩進んだなど）を XML だけで書く方法。ユニットと昇進の Python のフックの一覧も。Python を書く前に、まずここを読んでください。 |
| [trait-hooks.md](trait-hooks.md) | Python のフック（`PyOn...`）、`CvHookUtils.py` の共通関数、一時的な志向とカウンター、暦による偉人、条約圏、`ConditionalFreeTraits`。 |

### そのほかの Info

| 章 | 内容 |
|---|---|
| [promotion.md](promotion.md) | 昇進のタグ: 経験値と期限、戦闘の結果、移動、略奪、そのほかの能力、都市での駐在、Python のフック。 |
| [promotion-combat.md](promotion-combat.md) | 戦闘力を % で変える昇進のタグ（`ConditionalCombat`）。 |
| [unit.md](unit.md) | ユニットのタグ: ユニットを許す志向、アップグレードの割引、費用の増加、都市がユニットを作る条件（`CityPrereqs`）など。 |
| [building-civ.md](building-civ.md) | 建物・文明・指導者のタグ: 都市圏の半径、世界遺産、建設の条件、固有の建造物、開始位置の好み、AI の指導者の好き嫌い。 |
| [improvement-civic.md](improvement-civic.md) | 施設（トンネル・変化する施設を含む）、作業、専門家、社会制度、資源、技術、イベントのトリガー、生産の種類、プロジェクト（都市の移動を含む）、`FreeTraits`、技術・社会制度・ユニットのフック。 |
| [corporation.md](corporation.md) | 企業のタグ。 |
| [espionage.md](espionage.md) | 諜報任務のタグ。 |
| [spell.md](spell.md) | 呪文: ボタンで使うユニットの行動（FFH2 の仕組み）。 |

### Trait Workshop: Civilizations

| 章 | 内容 |
|---|---|
| [civilizations.md](civilizations.md) | Trait Workshop: Civilizations の 49 文明・93 人の指導者の志向（新しい 15 文明を含む）: それぞれの効果と、魅力・ほかとの違い。 |

### Mod 全体

| 章 | 内容 |
|---|---|
| [misc.md](misc.md) | ゲームオプション、AI 観戦、ゲーム中の志向の付け外し、`GlobalDefinesAlt.xml` の値、AI の重み（`iAIWeight`）、BtS 本体の修正（Unofficial Patch を含む）、画面の表示の追加。 |
| [labyrinth-walls.md](labyrinth-walls.md) | 迷宮と国境の壁を、万里の長城の絵か線で描く（モジュール `EdgeWalls`）。 |
| [python-api.md](python-api.md) | フックから Mod の仕組みを動かす Python の関数: 志向、迷宮の壁、破門と十字軍、ユニットの貸与、態度、寝返るユニット、施設の変化。画面の説明文を読む関数。マルチプレイで呼んでよい場所。 |
| [porting.md](porting.md) | この Mod の C++ をほかの DLL Mod に組み込む: Mod のファイル、BtS のファイルの変更、都市圏の半径と列挙型、セーブ、XML、Python、ビルド。 |

## 目的から探す

| やりたいこと | 読む章 |
|---|---|
| はじめて志向を作る、動く例から始める | `first-trait.md`、`samples.md`。 |
| 文明に新しいボーナスや新しいルールを与える | 志向の章。上の表から分野を探す。 |
| 出来事が起きたときに 1 回だけ何かをする（都市の建設、技術の獲得、宣戦など） | `actions.md`（志向・ユニット・昇進・建物など 10 種類。Python なし）、`trait-hooks.md`（志向。Python）、`improvement-civic.md` の末尾のフック（技術・社会制度）。 |
| 固有の建物・ユニット・施設・社会制度・資源を作る | `building-civ.md`、`unit.md`、`improvement-civic.md`（固有版は `PrereqOrTraits` か置換のタグ）。 |
| AI に自分の Info を選ばせる（避けさせる） | `misc.md`（`iAIWeight`）、`actions.md`（`iAIValue`）、`building-civ.md`（指導者の好き嫌い）。 |
| 戦闘を変える昇進を作る | `promotion-combat.md`、`promotion.md`。 |
| 呪文やユニットの行動を足す | `spell.md`。 |
| 地図で効果を変える（新世界・海外・遠方） | `trait-territory.md`。 |
| ゲーム全体のルールを変える | `misc.md`（ゲームオプション、`GlobalDefinesAlt.xml`）。1 つの文明だけ定数を変えるときは [trait-rules.md](trait-rules.md) の `RuleChanges`。 |
| Mod の仕組みを Python から動かす（壁、破門、寝返るユニット） | `python-api.md`。 |

## 共通のルール

次のルールは、どの章でも同じです。

- **タグはすべて省略できます。** 省略したタグは 0・偽・空のリストです（ノードの中には、違うものがあります。下の「省略したときに 0 にならないタグ」）。初期値でないタグだけを書いてください。「なし」は `NONE` と書きます（`UPKEEP_NONE` のような値はありません）。
- **タグの順序**は、スキーマ（`CIV4*Schema.xml`）の順です。この Mod のスキーマは `Assets\XML\` にあります。新しいタグは、スキーマで `minOccurs="0"` です。スキーマには見出しのコメント（「幸福と衛生」など）があり、タグを置く場所がわかります。
- **リスト。** `<iYield>` のリストの順は、食料・生産・商業です。`<iCommerce>` のリストの順は、金・研究・文化・諜報です。リストは項目数より短くてもよく、残りは 0 です。
- **Mod のファイルは、同じ名前の本体のファイルを置き換えます。** 本体の XML や Python を変えるには、まず `Assets\` の下の同じ相対パスにコピーしてから、そのコピーを編集します。XML は ASCII で、改行は CRLF のまま保ってください。本体の Python は Python 2.4 なので、`with` 文、条件式（`a if c else b`）、`except E as e`、`str.format` は使えません。
- **新しい Info は、ファイルの末尾に足します。** Info の番号はファイルの順なので、新しい志向・昇進・技術・ユニットは、必ず末尾に足します。Info の数が変わったら、ゲームを終了した状態で、ゲームのキャッシュ（ローカルのアプリケーションデータの `My Games\Beyond the Sword` の `cache` フォルダの `*.dat`）を消してください。
- **あとで読み込まれる Info。** あとで読み込まれる Info を参照するタグは、DLL で特別な手順（`readPass3`）が必要です。このマニュアルのタグには、すでに入っています。C++ で自分のタグを足すときにだけ関係します。
- **テキスト。** 名前と説明文は `Assets\XML\Text\` にあります。自分の文は新しいファイルに書けます。日本語をそのまま書く方法は [first-trait.md](first-trait.md) の手順 3 にあります。Python のフックの説明は志向の `Help` に自動では出ないので、フックの働きは自分で書いてください。
- **マルチプレイ。** ゲーム状態を変える乱数は、`CyGame().getSorenRandNum(iNum, "reason")` を使います。`random` や `rand()` は使いません。フックと呪文は、すべてのマシンで同じ順に呼ばれます。
- **既存のセーブ。** ゲーム開始時にプレイヤーへ足す値（志向の章の表の「start」の印）は、それなしで始めたセーブには与えられません。そのようなタグは、新しいゲームで確かめてください。そのほかは、そのつど計算するので、古いセーブでも効きます。
- **（v2）・（v3）・（v4）の印。** この Mod の 2.0、3.0、4.0 で入ったタグやルールです。3.0 のタグを書いた XML は、それより前の版では読み込めません。2.0 で入ったもののすべてに印があるわけではありません。
- **例。** XML の例では `TRAIT_EXAMPLE` のような名前を使っています。自分の Info の名前に置き換えてください。例は、その節のタグだけを示しています。実際の Info には、本体のタグも必要です。

## 省略したときに 0 にならないタグ

次のタグは、親のノードを書いて、そのタグだけを省略すると、この値になります。このほかに、上限のタグ（`iMaxLevel`・`iMaxColonies`・`iMaxPercent` など）は、どれも省略か -1 で「上限なし」です。3.0 までのタグの一部（`iMaxCities`、`GoldInterest/iMax`、`TechShare/iMaxPerTurn` など）では、0 も「上限なし」です。それぞれの説明は、各章にあります。

| 志向のタグ | 省略したときの値 |
|---|---|
| `iMaxAnarchy` | -1 |
| `CityFoundedTerrains/iRange` | 1 |
| `CityFoundedUnit/iNumUnits` | 1 |
| `SeaStart/iMinLandDistance`, `iMaxLandDistance` | 2, 5 |
| `StartBias/Latitudes/StartBiasLatitude/iMinLatitude`, `iMaxLatitude` | -90, 90 |
| `FoundingVassal/iRange` | 5 |
| `FoundingOverlord/iMinAreaPlots`, `iPeaceGoldenAgePercent`, `iCityGoldenAgePercent`, `iEliminateGoldenAgePercent` | 20, 100, 200, 300 |
| `PersonalUnion/iMinRange`, `iRange` | 3, 5 |
| `TechShare/iTeams` | 1 |
| `Conquest/Knowledge/bTech`, `iResearchPerPopulation`, `iResearchBuildingCostPercent`, `iResearchCulturePercent` | 1, 20, 20, 10 |
| `PeaceTribute/iPayments`, `iPopulation`, `iMinWarSuccess` | 1, 1, 1 |
| `TimeZones/iNumZones` | 12 |
| `Borders/Wall/iGateEdges` | 4 |
| `Borders/Occupation/iTurnsAfterPeace` | 10 (`PEACE_TREATY_LENGTH`) |
| `Borders/EnemyAttrition/iLimit` | 100 |
| `Siege/iMaxOpenPlots`, `iSurrenderTurns`, `iGarrisonDamage`, `iGarrisonDamageLimit` | 1, 5, 10, 90 |
| `ExtraTrainedUnits/ExtraTrainedUnit/iExtraUnits`（建物も） | 1 |

## 名前が変わったタグ

次のタグは、3.0 のあとで、働きのわかる名前に変えました。3.0 の名前で書いた XML もそのまま読めます（両方を書いたときは、新しい名前が使われます）。新しく書くときは、新しい名前を使ってください。

| 3.0 の名前（志向） | 新しい名前 |
|---|---|
| `MapWrap/bUnitsWrapX` | `bOwnerWrapX` |
| `MapWrap/bUnitsWrapY` | `bOwnerWrapY` |
| `Siege/iMaxGap` | `iMaxOpenPlots` |
| `FoodSharing/iCappedPercent` | `iFullCityPercent` |
| `TimeZones/iSeaZoneLand` | `iMinLandPlots` |
| `Borders/Occupation/iKeepTurns` | `iTurnsAfterPeace` |
| `Borders/Occupation/iUnheldTurns` | `iTurnsWithoutUnit` |
| `iGreatPeoplePoolPercent` | `iGreatPeopleToCapitalPercent` |
| `ProvokeWar/bProvokeWar` | 不要になりました。`ProvokeWar` を書くだけで有効です（0 と書けば、今までどおり無効です）。 |
