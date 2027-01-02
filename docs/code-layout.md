# コードの置き場所と実装の決まり

CLAUDE.md の「セーブデータ」「Mod の設計方針」の補足。C++ を書くとき、セーブするメンバを足すとき、志向の効果を足すとき、Python のフックを書くときに読む。XML のタグを足す手順は `docs/xml-rules.md`。

## どのファイルに書くか

この Mod のコードは、ほかの Mod に組み込みやすくするため、BtS のファイルとは別のファイルに置く（v3 から）。

| 書くもの | ファイル |
|---|---|
| 仕組みのあるもの（呪文・レンドリース・破門など。複数のクラスの関数を入れてよい） | 機能ごとのファイル（`CvSpells.cpp`・`CvLendLease.cpp`・`CvExcommunication.cpp` など） |
| そのほか、BtS のクラスに足す関数 | クラスごとの `Cv<クラス>Tags.cpp`（`CvCityTags.cpp`・`CvUnitTags.cpp`・`CvInfoTags.cpp` など） |
| AI の判断 | 機能ごとのファイルか `Cv<クラス>AITags.cpp` |
| ウィジェット・ポップアップ・ネットのメッセージ | `CvInterfaceTags.cpp` |
| `CvTraitInfo` | `CvTraitInfo.cpp` |
| `CvPlayer` の志向の関数（`sumTraitValues`・`hasTraitFlag`・志向のタグの getter と効果） | `CvPlayerTraits.cpp` |
| 志向の説明文の部品（`parseTrait〜`） | `CvGameTextMgrTrait.cpp` |
| `CyPlayer`・`CyCity` などに足す関数の本体 | `CyTraitWorkshop.cpp`（BtS の `Cy*.cpp` には書かない） |

- 対象の BtS のクラス: `CvCity`・`CvUnit`・`CvPlot`・`CvPlayer`・`CvTeam`・`CvGame`・`CvMap`・それぞれの AI・`CvGameTextMgr`・`CvInfos.h` の Info
- 各ファイルの中身は、そのファイルの先頭のコメントにある
- ほかの Info と共有する XML 読み込みの関数は `CvInfosReadUtils.h`、説明文の関数は `CvGameTextMgrUtils.h` で宣言する。ファイル内だけで使う補助関数は `static`
- BtS のファイルに足すのは、呼び出しの行・メンバーの初期化・セーブの読み書きと、引数を変えた BtS の関数だけ
- BtS のファイルの `static` の補助関数・変数をほかのファイルからも使うときは、クラスの `static` メンバーにするか、宣言を共有のヘッダー（`CvInfosReadUtils.h` など）に書く
- BtS の関数の中（AI の評価・説明文・ルールの判定）に足すコードは、3 行ほどまでならそのまま書く。それより長いときは、関数にして上のファイルに置き、BtS の関数には呼び出しの 1 行（`iValue += AI_〜();` など）だけを書く。BtS の途中の変数は引数で渡し、変えるものは参照で受け取る

### 速さ（`CvSpeed.cpp`）

AI のターンの時間の半分以上は、この Mod が「すべての志向（約 300）を調べるループ」に使っていた（2027-01-02 に `tools\profile_game.py` で計測）。

- **志向の値を調べる関数は `getHeldTraits()` を回す**。`for (iI = 0; iI < GC.getNumTraitInfos(); iI++) if (hasTrait(...))` と書かない。例外は、ループの中で志向を増減させうる処理（フック・`processTrait`）: 一覧が途中で作り直される
- `pathValid` は `pathValidFrom`（出発するタイルだけで決まる部分。8 方向で 1 回だけ計算する）を呼ぶ。出発するタイルだけで決まる条件は `pathValidFrom` に足す。隣のタイルによる条件は `pathValid` に足す
- `isEnemyUnitNear` は、ユニットの位置の索引（8 × 8 タイルごと）を見る。ユニットを誰が敵とみなすかを変える規則（国籍を隠すなど）を足すときは、`isUnitIndexHostile` と、値が変わる所の `resetUnitIndex` も直す
- 1 つの文で `getSorenRandNum` を 2 回呼ばない（引く順序をコンパイラが決めるため、ビルドの設定で結果が変わる）
- 速さだけの変更は、`tools\compare_dll.py` で、変更前の DLL と全状態が一致することを確かめる

### コンパイラの上限に達しているファイル

次のファイルには `.def` を足せない。足す先を変える。

| 上限のファイル | エラー | 足す先 |
|---|---|---|
| `CyPlayerInterface1.cpp`・`CyPlayerInterface2.cpp` | C1067 | `CyPlayer` は `CyPlayerInterface3.cpp` |
| `CyCityInterface1.cpp` | C1067 | `CyCity` は `CyCityInterface2.cpp` |
| `CyInfoInterface3.cpp` | C1204（同じファイルの別の関数に分けても出る。2027-01-02 に半分を `CyInfoInterface5.cpp` に移した） | `CvTraitInfo` は `CyInfoInterface4.cpp` の `CyInfoPythonInterfaceTrait2` |

`CyInfoInterface3.cpp` は、`.def` を足さなくても、`CvInfos.h` などの共通のヘッダーが増えるだけで上限を超えた（2027-01-02 に 2 回）。そこで後ろ半分を `CyInfoInterface5.cpp` に分け、余裕を作った。また出たら、同じようにクラスの登録を別のファイルの関数に移し、元の関数の最後から呼ぶ。

## セーブデータ

BtS のデータは BtS と同じ形で保存し、Mod のデータは最後のブロックにまとめる（v3 から）。`read(FDataStreamBase*)` / `write(FDataStreamBase*)` を持つクラス（`CvUnit`・`CvCity`・`CvPlayer` など）にメンバを足すときは、すべて `CvSaveBlocks.cpp` に書く。BtS のコンストラクタ・`reset()`・`uninit()`・`read`・`write` には書かない。

1. そのクラスの `resetTraitWorkshop` で初期化する
   - Info の数で長さが決まる配列は `if (!bConstructorCall)` の中で作り、`uninitTraitWorkshop` で解放する。ポインタを `NULL` にするのは `constructTraitWorkshop`
2. `writeTraitWorkshop` と `readTraitWorkshop` の**末尾**に、同じ順序で足す
3. ブロックの `uiFlag` を上げ、`readTraitWorkshop` で `if (uiFlag > N)` のように分岐する。クラスの `uiFlag`（`SAVE_FLAG_TRAIT_WORKSHOP_BLOCK`）は変えない

- これらの関数がまだないクラス（`CvTeam`・`CvGame` など）で 3 行を超えるときは、`CvSaveBlocks.cpp` に作って BtS の関数から 1 行で呼ぶ
- 3.0 より前のセーブ（クラスの `uiFlag` が `SAVE_FLAG_TRAIT_WORKSHOP_BLOCK` 未満）は `CvSaveLegacy.cpp` の `readLegacy`（2.0 の `read` をそのまま残したもの）で読む。ここには新しいメンバを足さない（`reset()` の値のままになる）
- BtS の配列を長くしたとき（都市圏のタイルなど）は、BtS の位置には BtS の長さだけを書き、残りをブロックに入れる

## 志向の値を調べる関数

志向を 1 つずつ見るループを自分で書く前に、次を使う。

| 調べること | 関数 |
|---|---|
| 数値の合計 | `CvPlayer::sumTraitValues(&CvTraitInfo::getFoo)`（引数 2 つまで） |
| どれかが持っていれば有効 | `CvPlayer::hasTraitFlag(&CvTraitInfo::isFoo)`（引数 1 つまで） |
| 同じことをチーム単位で | `CvTeam::hasPlayerTraitFlag` |
| 昇進 | `CvUnit::hasPromotionFlag` / `countPromotions` / `sumPromotionValues` |
| 上で書けないループ | `CvPlayer::getHeldTraits()`（持っている志向の一覧。保存しない控え） |

- ループの中で志向が増減する（`changeFreeTraitCount` を呼ぶなど）ときは、`getHeldTraits()` でなく全志向を `hasTrait` で回す
- `hasTrait` が見るもの（`CvGame::isStartingTrait`）を増やしたら、`getHeldTraits` が作り直す条件にも足す
- セーブしない昇進の値は `CvUnit::updatePromotionCounts` で読み込み時に数え直す
- 丘と山を表す `TERRAIN_HILL`・`TERRAIN_PEAK` は `getHillTerrain()`・`getPeakTerrain()`（`CvGameCoreUtils`）で得る。タイルの形（山・丘・それ以外）は `CvPlot::getShapeTerrain()`。文字列で引かない

## 志向の効果

- `CvPlayer::init()` で 1 回だけ適用されるもの（健康・幸福・商業・偉人率・労働者速度など）は、既存のセーブには反映されない。動作確認は新しいゲームで行う（ゲーム中に得た志向は `CvPlayer::processTrait` が足し引きする）
- 社会制度・建物がすでに持つ「文明全体に効く数値」は、志向にも同じ名前のタグで持たせ、既存の `CvPlayer::change〜()` で適用する。説明文は社会制度のテキストキーを流用する（キーは `[ICON_BULLET]` 始まりで改行を含まないので、コード側で改行と字下げ 2 文字を付ける）
- 「首都の産出 +X%」系（`CapitalYieldModifiers` など）は計算のたびに現在の首都を参照するので、遷都しても自動で移る

## 志向の説明文

- Mod の部分は `CvGameTextMgr::parseTrait〜`（`CvGameTextMgrTrait.cpp`）に分けてある。1 行の追加は `appendTraitLine`（値が 0 でなければ出す行は `appendTraitValueLine`、フラグの行は `appendTraitFlagLine`）、リンクは `getLinkText`
- 文明選択の画面（ゲーム開始前）からも呼ばれ、そこでは指導者が `NO_LEADER` なので `hasTrait` などを呼ぶと**強制終了する**。プレイヤーを見るときは `GC.getGameINLINE().isFinalInitialized()` と指導者を先に確かめる

## DLL のタグか、`Actions` か、Python のフックか

1 つの文明だけが使う、出来事で 1 回起きる効果（都市の建設・獲得、技術、宣戦、ゲーム開始など）は、まず志向・ユニット・昇進の `Actions`（`CvActions.cpp`。使い方は `docs/manual/ja/actions.md`）で書く。`Actions` で書けないものだけを Python フックと `CvHookUtils.py` の共通関数で書く（2026-12-20 から。それより前の文明のフックは書き換えない）。複数の文明で使い回す数値や仕組みは DLL のタグにする。

DLL のタグにするもの:

- ゲーム中ずっと効く数値（産出・戦闘力・維持費・移動力など）
- タイルごと・戦闘ごと・産出の計算のたびに呼ばれるもの（Python では重い）
- 計算の途中に入るもの（建物の残存率など）
- 許可を決めるもの（生産・通行・緊急生産）
- 状態を保存するもの

動作確認済みの既存のタグ（`bConquestHeal` など）は Python に移さない。

## Python のフック

- XML には共通関数を呼ぶ 1 行だけを書き、処理は `CvHookUtils.py`（仕組みごとのファイルがあればそちら）の関数にする。凝った式（条件の連結・計算式・lambda）を XML に書かない
- 種類は文字列で渡す（`'RELIGION_CHRISTIANITY'`・`'BUILDINGCLASS_HARBOR'`）。建物などは一覧で渡す（`['BUILDINGCLASS_LIGHTHOUSE']`）
- 文明ごとに変わりそうな条件・数値・テキストキーはパラメータにして、ほかの文明でも使い回せるようにする（例: `addColonyBuildings` の海沿いだけかの `bCoastalOnly`、`rewardImprovementReplaced` の施設ごとの値とメッセージのキー）
- 関数は `master` で作って `docs/tags/trait-hooks.md` に書き、`civ-design` で使う
- 説明文は自動で出ないので、志向の `Help` に手で書く。フックは式を書いた志向を持つプレイヤーにだけ呼ばれる

フックの種類を足すとき:

- ユニットと昇進: `CvUnitEvents.h` の `UNIT_EVENT_LIST` に足す
- 建造物・技術・社会制度・宗教・企業・プロジェクト・施設: `CvInfoEvents.cpp` の `g_asz〜EventTags` に足す（ここまでの手順は `docs/tags/actions.md`）
- そのほかの志向以外の Info: 式を `evalHook` で評価し、`CvHookErrors.py` の `INFO_HOOKS` に 1 行足す（誤りの表示と検査に使う）
