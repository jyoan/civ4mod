# 動作確認の記録

新しい記録を末尾に 1 行ずつ足す。2026-12-31 までの記録は `docs/archive/test-log-2026.md`。年が変わったら、前の年の分を `docs/archive/` に移す。

- 2026-12-31: v3・v4 のタグの改名と作り直し（`docs/xml-tags.md` の一覧）を自動テストで確認（69 項目。`claimsPlot`・`combatLevelActions`・`oldNames` を追加。AI 30 ターンも合格）。`bUnitsWrapX`・`bUnitsWrapY` の旧名の読み込みと、変更前のセーブの読み込みは未確認
- 2026-12-31: 開始位置の好みの緯度の範囲（`StartBiasLatitudes`、志向は `StartBias/Latitudes`）を自動テストで確認（`startBiasLatitude` 13 件。範囲の内と外、小島、大陸選び、説明文）。ペディアの文明ページの表示も画像で確認
- 2026-12-31: 交易路の文化（`iTradeRouteCulturePercent`）・戦争で切れない交易路（`bKeepTradeRoutesDuringWar`）・宗教がある都市への自然な伝播（`Religion/NaturalSpread`）を自動テストで確認（`tradeCulture`・`keepTradeRoutes`・`naturalSpread`・`textsTradeAndReligion`、関係する既存の 10 項目も）。変更前のセーブの読み込みは未確認
- 2027-01-01: 文化勝利の条件（`CultureVictory`・`iVictoryLandPercentChange`・`ExtraCultureLevels`）、首都に入る交易路の文化（`iTradeRouteCultureToCapitalPercent`）、功業のための条件（`Description`・`Bonuses`・`iMinPlots`・`iMinReligions`・`PrereqAndTraits`）、農耕志向・騎馬志向を自動テストで確認（全 78 項目を乱数の種 2 で流して 77 項目が合格。AI 30 ターンも）。勝利画面と都市画面は画像で確認。`escort` は種 2 でだけ失敗し、変更前の版でも同じ（戦争の 4 ターン目に護衛が 1 ターン離れる）。実際に文化勝利でゲームが終わるところは未確認
- 2027-01-01: `Actions` の説明文で、済んだ航海・時間帯の条件に「達成済み」が 2 回出る不具合を修正（途中経過は済む前だけ書く）。`labors`・`timeZones`・`textsCultureVictory` が合格
- 2027-01-01: 相手の情報が見えるパッシブの諜報任務（`bSeeWonderProduction`・`bSeeWarPlans`・`bSeeHiddenAttitude`）を自動テストで確認（`textsPassiveEspionage` 43 件。指導者の顔と右下の名前のツールチップも。関係する `attitude`・`buyCity`・`textsBuyCity` も合格）。諜報顧問と、遺産・戦争計画のお知らせは画像で確認（`screenPassiveEspionage`）
- 2027-01-01: 志向の目標の一覧の画面（`bActionProgressScreen`、`CyPlayer.getTraitActionGoals`）を自動テストで確認（`labors` 17 件、画面は `screenActionProgress`: 右上のボタン、一覧と指導者の絵、行を選ぶと説明が替わる）。ヘラクレスの画面はユーザーが確認。
- 2027-01-01: WASD でカメラを移動するオプション（`CvWasdCamera.py`）を自動テストで確認（`wasdCamera` 13 件: 押し続けると 4 方向に動き、離すと止まる。回したカメラでは画面の向き。X の歩哨・放射能の除去・空爆、V の自動化。オフでは S が歩哨。AI 30 ターンも）。キーはメッセージで送ったもので、本物のキーボードでの滑らかさと、移動のあとのホイール・矢印キーは未確認
- 2027-01-01: `TraitInfo/TransitTrade`（他国どうしの交易から金と資源）を自動テストで確認（`transitTrade` 20 件: 割合・上限、資源の供給、他国に売れない、セーブとロード、国境開放・取引・戦争で止まる）。
- 2027-01-01: `PromotionInfo/Presences` と `FreeXP/iTurns`（都市に駐在するユニットの効果）を自動テストで確認（`presence` 23 件、AI の派遣 `presenceAI` 3 件、説明文 `textsPresence` 17 件）。敵の都市に居続けること、宣戦の直後でも交渉に応じること、去ったあとに態度が少しずつ戻ることも。
- 2027-01-01: 上限のタグを「省略か -1 で上限なし」にそろえた。影響しうる既存の 24 件（戦闘・外交・前哨地・宗教の伝播・方針など）と、AI だけの 30 ターンが合格。同君連合（資源を首都に足す処理を `TransitTrade` と共通にした）は自動テストがなく、個別には未確認。
- 2027-01-02: `UnitInfo/bNoGrantedExperience`（大将軍と部族の村の経験値を受け取らない）を自動テストで確認（`noGrantedExperience` 6 件: 大将軍と 2 人だけでは相手に数えられず、戦士がいれば戦士だけに入る。指揮官の `commander`・`escort` も合格）。部族の村は未確認。
- 2027-01-02: AI のターンの短縮（FastBtS(Mikado_ex) の改善と、志向のループの修正。`CvSpeed.cpp`）を確認。`tools\compare_dll.py` で、変更前の DLL と 4 つのセーブ（8 人の地球の地図、108〜259 ターン目）の計 12 ターンの全状態が一致し、時間は 21%（1 ターン 5.2→1.2 秒、11.5→2.5 秒、19.8→3.8 秒、28.7→6.2 秒）。わざと間違えた DLL は最初のターンで違いが出た。自動テストの全 85 項目も合格。人間が遊ぶときの手触り（AI のターン中の画面の動きなど）と核兵器・航空機の空爆は、個別には未確認。
- 2027-01-02: `PromotionInfo/ConditionalCombat/CivicCombatPercents`（相手の社会制度による戦闘力。`bNotOwnCivic`）を自動テストで確認（`civicCombat` 14 件、勝率の内訳と昇進の説明 `textsCivicCombat` 6 件）。影響しうる既存の 12 項目（向き・背水・蛮族・正戦・沿岸・指揮官・昇進の段階・占領など）と、AI だけの 30 ターンも合格。
- 2027-01-02: `TraitInfo/IncomingTradeRoutes`（外国の都市が先に自分の都市と交易し、その商業の一部を得る）を自動テストで確認（`incomingTradeRoutes` 20 件: 第三国の都市だけが入れ替わり、国内の交易路は残る。割合と上限、国庫、セーブとロード、2 つの文明が持つとき、志向の得失、国境開放、戦争。説明文は `textsTradeAndReligion`）。中継交易と計算を共通にしたので `transitTrade` も、ほかの交易路のテスト（`tradeCulture`・`keepTradeRoutes`）と AI だけの 30 ターンも合格。
- 2027-01-02: Ctrl＋←／→ でカメラを 45 度ずつ回す機能（`CvCameraTurn.py`）と、回した地図での産出アイコンの位置（`CyMap.setYieldIconTurn`）を自動テストで確認（`cameraTurn` 6 件: 8 回で一周、左右、押しっぱなしは 1 回、アイコンの角度）。写真で 0・45・90・180・225・270 度と 180 度の都市画面のアイコンが、北が上のときと同じ位置に出ることを確認。南が上の地図（首都の南北、手で回したあと、ロード後）・`wasdCamera`・`pythonApi`・AI 30 ターンも合格。Ctrl は模擬入力なので、本物のキーボードでは未確認
- 2027-01-02: `ExtraTrainedUnits`（生産したユニットに付いてくる同じユニット。志向と建物）を自動テストで確認（`extraTrainedUnits` 21 件: 兵科・ユニットの種類・ユニットそのもの・領域での指定、N 体に 1 回の数え方とセーブ・ロード、コスト、経験値の割合、限りのあるユニットの除外。説明文 `textsExtraTrainedUnits` 10 件）。`CyInfoInterface3.cpp` を 2 つに分けたあとの `pythonApi` と、AI だけの 30 ターンも合格
- 2027-01-02: AI の部隊が、見える敵と同じタイルにいる味方に合流しようとして、ターンが終わらなくなる不具合（BtS の `CvUnitAI::AI_groupMergeRange`。ex 氏の指摘）の修正を自動テストで確認（`mergeWithEnemy`。直す前の DLL では 15 秒・約 10 万回の更新でも終わらず、敵を消すとすぐ進んだ）。移民のイベントの条件の関数が値を返すこと（`immigrantsEvent`。直す前は None）も確認。影響しうる `escort`・`commander`・`outpostAI`・`presenceAI`・`liberateAI`・`settlerShip` と、AI だけの 30 ターンも合格。全項目は流していない。
