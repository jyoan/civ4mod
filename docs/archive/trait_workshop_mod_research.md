# Trait Workshop — Civ4 MOD開発基盤・機能移植候補の調査

> **保管（2026-12-31）: 実ソースで確かめ直した版が `docs/trait_workshop_mod_research_verified.md` にある。**

## 1. 目的と前提

Trait Workshop（Civilization IV: Beyond the Sword向けMOD）の拡張にあたり、他のMODの開発基盤となるMOD、文明・指導者の固有能力を柔軟に定義できるMOD、および汎用的なDLL・XML・Python拡張の移植元を調査する。

重視する条件：

- DLLに汎用的な機能が実装されていること。
- XMLの変更によって能力を別の文明・指導者にも転用できること。
- 文明・指導者ごとにゲームルールを変更できること。
- 他のMODの開発基盤、または個別機能のソースコード移植元として利用できること。
- 単純な数値補正だけでなく、プレイスタイルや意思決定を変える能力を実現できること。

本資料は直前のChatGPTによるCivFanatics調査回答をMarkdown化したもの。公開スレッド・開発者向け資料に基づく調査メモであり、各MODの実ソースコード、最新バージョン、ライセンス、Trait Workshopとの互換性は未検証。記載されたタグや機能の詳細は、実装に着手する前に原典およびソースで確認すること。

## 2. MOD比較

評価は今回の目的に対する相対的・主観的評価。

| MOD | XML拡張性 | 文明の差別化 | 基盤としての適性 |
| --- | --- | --- | --- |
| Fall Further | 非常に高い | 非常に高い | 高い |
| Caveman2Cosmos (C2C) | 非常に高い | 高い | 個別機能の移植元向け |
| Dom Pedro's Mod Helper | 高い | 高い | 非常に高い |
| History Rewritten | 要詳細調査 | 高い | 中程度 |
| Glory and Greatness | 要詳細調査 | 非常に高い | 要詳細調査 |
| Dawn of Civilization (DoC) | 低〜中 | 非常に高い | 固有能力の移植元向け |
| World of Civilization (WoC) | 高い | 間接的 | 高い |
| Rise of Mankind: A New Dawn (AND) | 高い | 要詳細調査 | 個別機能の移植元向け |

## 3. 個別MODの調査メモ

### 3.1 Fall Further (FF)

- 開発者：Vehem、xienwolfほか
- Fall from Heaven II（FFH2）派生。Rise from Erebusなどの派生MODにつながった。
- 設計思想がTrait Workshopに近い。追加XMLタグをファイル別に整理した開発者向け資料がある。
- 参照：[Mod-Modders Guide to Fall Further](https://forums.civfanatics.com/threads/mod-modders-guide-to-fall-further.292532/)

| XMLタグ・機能 | 調査回答で挙げた用途 |
| --- | --- |
| `bLimitedSelection` | 文明が生産可能なユニットを限定する |
| `FeatureHealthPercentChanges` | 文明ごとに森林などの衛生効果を変更 |
| `iModReligionSpreadChance` | 宗教の自然伝播率を変更 |
| `TrainXPCaps` | 施設で得られる訓練経験値の上限 |
| `TrainXPRates` | 施設で得られる訓練経験値の速度 |
| `EquipmentPromotion` | 建造物を携帯可能な装備として扱う |
| `iPromotionDuration` | 昇進に有効期間を設定 |
| `TechBuildDiscounts` | 技術によって特定の労働作業を高速化 |
| `PrereqGlobalBuildingClassNOTs` | 世界に特定建造物がないことを建設条件にする |
| `bRemoveHasAttacked` | 攻撃済みフラグを解除する |

#### Trait Workshopへの応用案

- 装備システムを利用し、世界遺産や国家遺産をユニットに携帯させて別の都市へ移転する。
- 訓練施設や軍事拠点を地形改善・建造物として表現する。
- 時限昇進により士気、疲労、負傷などを表現する。

上記は応用構想であり、既存機能だけで実現できるとは限らない。

### 3.2 Caveman2Cosmos (C2C)

巨大な総合MOD。MOD全体を基盤にするより、個別の汎用機能を移植する用途に向く。

参照：

- [Modder's Documentation](https://forums.civfanatics.com/threads/modders-documentation.441325/)
- [Player's Guide to Complex Traits](https://forums.civfanatics.com/threads/players-guide-to-complex-traits.643570/)
- [Leader Traits Revisited](https://forums.civfanatics.com/threads/leader-traits-revisited.559119/)
- [The Expression System](https://forums.civfanatics.com/threads/the-expression-system.460236/)

| システム | Trait Workshopへの応用 |
| --- | --- |
| Developing Leaders | ゲーム中に指導者が志向を獲得 |
| Complex Traits | 長所・短所・段階的な志向 |
| Property System | 犯罪・教育・疫病などの独自パラメータ |
| Expression System | 複雑な条件をXMLだけで記述 |
| SubCombat Classes | 複数の戦闘属性をユニットに設定 |
| Spawn XML | 蛮族・動物などの発生条件を設定 |
| Improvement Upgrade Mechanism | 地形改善の複雑な成長・変化 |

#### Property System

都市・ユニットなどに独自パラメータを持たせ、施設・志向等を通じて変化させる仕組み。文明固有の蓄積型能力への応用が考えられる。

| 文明 | 独自プロパティの構想 |
| --- | --- |
| ローマ | ローマ化度 |
| 中国 | 天命 |
| 日本 | 名誉 |
| モンゴル | 恐怖 |
| アメリカ | 移民需要 |
| オランダ | 金融資本 |
| アラブ | 信仰心 |
| フランス | 革命意識 |

#### Expression System

国教・社会制度・志向・建造物などの複数条件を組み合わせて記述する汎用条件式の仕組み。条件ごとに専用DLLタグを増やす設計からの脱却に役立つ可能性がある。

特にProperty SystemとExpression Systemは優先調査対象とする。

### 3.3 Dom Pedro's Mod Helper for Python Modders

- 2009年公開のSDK・XML・Python連携基盤。
- ゲーム内容の追加そのものではなく、MOD開発者向け機能の提供が目的。
- 参照：[Dom Pedro's Mod Helper for Python Modders](https://forums.civfanatics.com/threads/dom-pedros-mod-helper-for-python-modders.328626/)

文明・指導者・志向・ユニット・昇進・専門家・宗教・社会制度・建造物などにPython処理を関連付ける仕組み。

前回回答で示したXML記述例（実際のシグネチャ・対応Infoは原典で要確認）：

```xml
<PythonDoTurn>doLeonardoWorkshopDoTurn</PythonDoTurn>
```

構成：XMLで関数を指定 → DLLがイベント時に呼び出す → Pythonで固有能力を処理。

その他の調査候補：

- `PythonAIWeight` によるAI評価値の設定。
- `CIV4ActionButtonInfos.xml` による新しいアクションボタンの定義。
- SDK関数のPythonへの公開。
- オブジェクト単位のPython処理の関連付け。

Trait WorkshopのDLL中心の宣言的定義と、Python中心の柔軟なイベント処理を組み合わせることが考えられる。

### 3.4 Rise of Mankind: A New Dawn (AND)

- Afforessによる大型MOD。
- 参照：[Modder's Guide to A New Dawn](https://forums.civfanatics.com/threads/modders-guide-to-a-new-dawn.344522/)
- C2Cの開発者資料からも参照されているXML拡張ガイド。
- C2Cで巨大化した機能のより初期の実装、依存関係の少ない実装を探せる可能性がある。
- 同種の機能がC2CとANDの両方に存在する場合、ソースを比較し、移植しやすい実装を選ぶ。

### 3.5 Glory and Greatness

参照：[Glory and Greatness](https://forums.civfanatics.com/resources/civ-iv-bts-mod-glory-and-greatness.16413/)

公開資料から前回回答で挙げた規模：

| 項目 | 内容 |
| --- | --- |
| 文明数 | 40 |
| 文明固有能力 | 各3種類 |
| 固有ユニット | 各2〜3種類 |
| 固有建造物 | 各1〜2種類 |

Civ5以降に近い文明固有能力をCiv4に導入する歴史MOD。ゲームデザイン面でTrait Workshopと近い。

**要確認：** 固有能力が汎用XMLタグで実装されているのか、文明を指定したPython/DLLのハードコードなのかは未調査。

### 3.6 History Rewritten

参照：

- [About History Rewritten（文明・志向一覧）](https://forums.civfanatics.com/threads/about-history-rewritten.431470/)
- [ダウンロードページ](https://forums.civfanatics.com/resources/history-rewritten.25373/)

前回回答で挙げた規模：58文明、178指導者、20種類の志向。各文明が固有遺産も持つ。

| 志向 | 特殊能力の例 |
| --- | --- |
| Defensive | 都市建設時に城壁、地形改善の略奪防止 |
| Creative | 都市の文化レベルに応じた商業増加 |
| Enterprising | 海軍ユニットの積載量増加 |
| Diplomatic | 外交関係改善、交易路追加 |
| Aggressive | 都市占領・略奪による収入増加 |

都市の文化レベルを固有能力の変数として利用する設計が参考になる。

### 3.7 Dawn of Civilization (DoC)

参照：[Guide: Adding a Civilization to DoC](https://forums.civfanatics.com/threads/guide-adding-a-civilization-to-doc-updated.561840/)

- モンゴルの恐怖、アメリカの移民など、独自性の高い文明固有能力を持つ。
- 汎用XMLタグだけで固有能力を定義するMODではないため、固有能力のアイデア・実装の参考として利用する。
- 文明固有のハードコードを抽象化し、別の文明にも適用できるXMLタグとして移植する方針が考えられる。

### 3.8 World of Civilization (WoC)

- 文明単位のモジュール分割やXMLのモジュール化の参考候補。
- 前回回答では比較表および機能候補として言及したが、個別資料・実装の詳細は未調査。

## 4. 汎用機構の移植候補

| 優先度 | 機構 | 参考MOD |
| --- | --- | --- |
| S | 汎用条件式 | C2C |
| S | XMLからのPythonイベント呼び出し | Dom Pedro |
| S | 独自プロパティの定義 | C2C |
| A | 昇進・装備の携帯と移転 | Fall Further |
| A | 段階的な志向の成長 | C2C |
| A | ユニットの複数戦闘属性 | C2C |
| A | XMLによる蛮族発生制御 | C2C |
| A | 都市の文化レベルに応じた能力 | History Rewritten |
| B | 条件付き国家名称変更 | Fall Further |
| B | 文明単位のモジュール分割 | World of Civilization |

優先度は前回回答の設計上の評価であり、実装工数や互換性を評価したものではない。

## 5. 長期的な設計構想：汎用Ability System

現在のように能力ごとに専用XMLタグを増やす設計を、Civ6のModifier Systemに近い汎用機構に発展させる案。

1. **Trigger（発動条件）**：都市建設、戦闘勝利、技術取得、ターン開始など。
2. **Requirement（制約条件）**：志向、社会制度、宗教、地形、資源、外交関係など。
3. **Target（対象）**：自国、都市、ユニット、周辺タイル、他文明など。
4. **Effect（効果）**：昇進付与、資源獲得、志向獲得、地形変化、外交補正など。

```mermaid
flowchart TD
    A[Trigger: 発動イベント] --> B[Requirement: 条件判定]
    B --> C[Target: 対象の解決]
    C --> D[Effect: 効果の適用]
```

将来的なXML構想（**未実装。既存スキーマにそのまま追加しないこと**）：

```xml
<AbilityInfo>
    <Type>ABILITY_FOREST_CONQUEST</Type>
    <Trigger>TRIGGER_COMBAT_VICTORY</Trigger>
    <Requirements>
        <Trait>TRAIT_FOREST_WARRIOR</Trait>
        <Feature>FEATURE_FOREST</Feature>
    </Requirements>
    <Effects>
        <Heal>20</Heal>
        <Gold>10</Gold>
        <Promotion>PROMOTION_MORALE</Promotion>
    </Effects>
</AbilityInfo>
```

発動条件、制約条件、対象、効果を独立した部品として再利用することで、文明・指導者を追加するたびにDLLを改修する必要を減らす。

## 6. ソースコード調査の推奨順序

| 順位 | 調査対象 | 目的 |
| --- | --- | --- |
| 1 | Fall Further | FFH系XML拡張の再利用 |
| 2 | Caveman2Cosmos | 未実装の汎用タグ・システムの発掘 |
| 3 | Dom Pedro's Mod Helper | Python連携の拡張 |
| 4 | A New Dawn | 比較的独立したSDK実装の発掘 |
| 5 | Glory and Greatness | 歴史文明の固有能力の抽出 |
| 6 | History Rewritten | 志向・固有建造物の設計参考 |

現在のTrait Workshopを別の大型MODで置き換えるのではなく、必要な機能だけを調査して再利用・移植する方針を推奨する。

## 7. Claude Codeでの後続調査に向けた作業案

以下はMarkdown化にあたり追加した調査手順案であり、実装依頼ではない。

- [ ] 現在のTrait Workshopの追加XMLタグ一覧（`tag_inventory_v1.xlsx`、リポジトリ内のスキーマ・タグ仕様など）を確認する。
- [ ] Fall FurtherとC2CのXMLスキーマ・Infoクラスと比較し、未実装の機能を抽出する。
- [ ] `TraitInfo` だけでなく `PromotionInfo`、`ImprovementInfo`、`BuildingInfo`、`UnitInfo`、`CivilizationInfo`、`CivicInfo` なども比較対象にする。
- [ ] タグ名が同じでも意味・適用対象・発動時期・累積方法が異なる可能性を考慮する。
- [ ] 候補ごとに、実装ファイル・関数、依存クラス、XML読込、セーブ互換性、Python公開、AI評価、ヘルプ表示などへの影響を確認する。
- [ ] ソース入手可否、バージョン、再利用・配布条件を確認する。
- [ ] 既存タグの組み合わせで再現できるもの、軽微な追加で実現できるもの、大規模な新機構が必要なものに分類する。
- [ ] 調査結果を比較表にまとめ、個別機能の実装は別途方針を決めてから着手する。

### 比較表の推奨カラム

| 移植元MOD | Info・タグ／機能 | 効果 | Trait Workshopの対応機能 | 差分 | 依存関係 | AI対応 | 移植難度 | 出典・コード位置 | 検証状態 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| | | | | | | | | | |

### 注意事項

- 本資料の記述は既存DLLの動作保証ではない。
- 上記のタグ名、機能説明、文明数等は前回調査回答の内容を保存したものであり、今回改めてウェブや実ソースで照合したものではない。
- 調査の段階ではリポジトリのDLL・XML・Pythonを変更しない。実装を行う場合は、別途その範囲と方針を決定する。
