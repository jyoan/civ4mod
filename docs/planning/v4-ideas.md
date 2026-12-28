# V4 向けのメモ

**状態: 調査の結果をまとめたもの。どれも未決定・未実装。** 実装の指示があるまで、XML・DLL・Python を変えない。ほかのアイデアは `post-v3-ideas.md`、調整案は `balance-notes.md`。

## 志向を持つ文明だけが先行スタートする（2026-12-29 調査）

### 結論

作れる。コードを読んだだけで、ゲームでは確かめていない。

### 仕組み

- 持ち点はプレイヤーごと（`CvPlayer::getAdvancedStartPoints`。-1 は対象外）。ゲーム設定の「先行スタート」は、`CvPlayer::initFreeUnits` で全員に持ち点を配り、開始ユニットを配らないだけ
- 持ち点が 0 以上なら、人間は `CvGame::update` が購入の画面に入れ、AI は `CvPlayer::setTurnActive` の `AI_doAdvancedStart` が自動で配置する
- 持ち点が 0 以上なら、都市もユニットもなくても滅亡しない（`CvPlayer::verifyAlive`）
- 開始の順: `CvGame::setInitialItems` の中で `initFreeUnits` → `startTraits`（志向の `PyOnGameStart`）。どちらも最初の番より前

### ゲーム設定の先行スタートと違う点（持ち主だけにした場合）

- 開始直後の強制和平（`CvGame::initDiplomacy`）は、設定があるときだけなので付かない
- 海上スタート（`CvPlayer::isSeaStart`）は、設定があるときだけ無効になる。持ち主だけの場合は無効にならないので、同じ指導者に両方を持たせないか、条件を足す
- ゲーム開始の画面（`CvEventManager.onGameStart`）は、設定がなければ出る。持ち主の人間は、そのあと購入の画面になるはず（要確認）
- 先行スタート中のタイルは、探索の報酬に数えない（`CvPlayer::onPlotExplored`。プレイヤーごとの判定）

### 持ち点の基準

ふつうの先行スタートの持ち点は、次の積（`CvInitCore::resetAdvancedStartPoints` と `CvPlayer::initFreeUnits`）。

- 時代の `iAdvancedStartPoints`: 太古 600、古典 1200、中世 1800、ルネサンス 2700、産業 4000、現代 5500、未来 7000
- マップの広さの `iAdvancedStartPointsMod`
- 速度の `iGrowthPercent`
- 難易度の `iAdvancedStartPointsMod`（AI は `iAIAdvancedStartPercent` も）

今の Python からは、時代の点と、広さ・難易度の `iAdvancedStartPointsMod` を読めない。`CyGame().getNumAdvancedStartPoints()` は読めるが、先行スタートを選んでいないゲームで値が入るかは未確認（計算する関数は、DLL の中からは呼ばれていない）。

### 作り方の案

**A. Python だけ**

- 志向の `PyOnGameStart` で、持ち点を与えてから `killUnits()` し、開始位置の周り（`ADVANCED_START_SIGHT_RANGE` = 4 マス）を `CyPlot.setRevealed` で開ける。順番は持ち点が先
- 消えるのは、開始ユニット全部と、先に呼ばれたほかの志向が配ったユニット
- 持ち点を固定値（`scaleBySpeed` で速度に合わせる）にするなら、DLL の変更はない。基準の何 % にするには、上の `getNumAdvancedStartPoints` の確認か、DLL の getter が要る

**B. DLL のタグ**（例: 志向の `iAdvancedStartPercent`）

- `initFreeUnits` で、持ち主には開始ユニットの代わりに、基準の持ち点の指定した % を与える
- 時代・広さ・速度・難易度が BtS と同じ式になり、開始の視界も BtS の処理のまま。ほかの志向が配るユニットは残る
- DLL の変更が要る（セーブの形は変わらない）

持ち点を基準の % にするなら B、固定値でよければ A。

### 決めること

- どの文明（指導者）の志向にするか
- 持ち点（基準の何 %、または固定値）。最初の番から複数の都市を持てるので、強い能力になる
- ゲーム設定で先行スタートを選んだときの扱い（何もしない、または上乗せ）

### 作ったあとにゲームで確かめること

- 持ち主の人間に購入の画面が出るか。ほかの人間には出ないか
- AI の持ち主が、最初の番で都市を置くか
- 常に戦争状態のゲームで、持ち主が配置の前に不利にならないか
