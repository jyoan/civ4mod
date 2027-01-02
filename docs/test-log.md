# 動作確認の記録

新しい記録を末尾に 1 行ずつ足す。2026-12-31 までの記録は `docs/archive/test-log-2026.md`。年が変わったら、前の年の分を `docs/archive/` に移す。

- 2026-12-31: v3・v4 のタグの改名と作り直し（`docs/xml-tags.md` の一覧）を自動テストで確認（69 項目。`claimsPlot`・`combatLevelActions`・`oldNames` を追加。AI 30 ターンも合格）。`bUnitsWrapX`・`bUnitsWrapY` の旧名の読み込みと、変更前のセーブの読み込みは未確認
- 2026-12-31: 開始位置の好みの緯度の範囲（`StartBiasLatitudes`、志向は `StartBias/Latitudes`）を自動テストで確認（`startBiasLatitude` 13 件。範囲の内と外、小島、大陸選び、説明文）。ペディアの文明ページの表示も画像で確認
- 2026-12-31: 交易路の文化（`iTradeRouteCulturePercent`）・戦争で切れない交易路（`bKeepTradeRoutesDuringWar`）・宗教がある都市への自然な伝播（`Religion/NaturalSpread`）を自動テストで確認（`tradeCulture`・`keepTradeRoutes`・`naturalSpread`・`textsTradeAndReligion`、関係する既存の 10 項目も）。変更前のセーブの読み込みは未確認
- 2027-01-01: 文化勝利の条件（`CultureVictory`・`iVictoryLandPercentChange`・`ExtraCultureLevels`）、首都に入る交易路の文化（`iTradeRouteCultureToCapitalPercent`）、功業のための条件（`Description`・`Bonuses`・`iMinPlots`・`iMinReligions`・`PrereqAndTraits`）、農耕志向・騎馬志向を自動テストで確認（全 78 項目を乱数の種 2 で流して 77 項目が合格。AI 30 ターンも）。勝利画面と都市画面は画像で確認。`escort` は種 2 でだけ失敗し、変更前の版でも同じ（戦争の 4 ターン目に護衛が 1 ターン離れる）。実際に文化勝利でゲームが終わるところは未確認
- 2027-01-01: ヘラクレス（`TRAIT_TWELVE_LABORS`。12 の功業と黄金期）と、v3 の指導者 13 人の基本志向の入れ替えを自動テストで確認（`twelveLabors`・`newPairs`。`civ-design` の `CIVS` 全 35 項目と AI 30 ターンが合格）。牡牛は船の 3 勝だけを確かめ、海外の都市のほうは未確認。AI のヘラクレスの強さも未確認
- 2027-01-01: フィレンツェ共和国（花の都・メディチ銀行・コンドッティエーレ・ボッテガ）を自動テストで確認（`cityOfFlowers`。`civ-design` の `CIVS` 全 36 項目と AI 10 ターンが合格）。功業の一覧の「達成済み」が 1 回だけ出ることも `twelveLabors` で確認。文化勝利で実際にゲームが終わるところと、AI のコジモの強さは未確認
- 2027-01-01: `Actions` の説明文で、済んだ航海・時間帯の条件に「達成済み」が 2 回出る不具合を修正（途中経過は済む前だけ書く）。`labors`・`timeZones`・`textsCultureVictory` が合格
- 2027-01-01: 相手の情報が見えるパッシブの諜報任務（`bSeeWonderProduction`・`bSeeWarPlans`・`bSeeHiddenAttitude`）を自動テストで確認（`textsPassiveEspionage` 43 件。指導者の顔と右下の名前のツールチップも。関係する `attitude`・`buyCity`・`textsBuyCity` も合格）。諜報顧問と、遺産・戦争計画のお知らせは画像で確認（`screenPassiveEspionage`）
- 2027-01-01: 志向の目標の一覧の画面（`bActionProgressScreen`、`CyPlayer.getTraitActionGoals`）を自動テストで確認（`labors` 17 件、画面は `screenActionProgress`: 右上のボタン、一覧と指導者の絵、行を選ぶと説明が替わる）。ヘラクレスの画面はユーザーが確認。
- 2027-01-01: WASD でカメラを移動するオプション（`CvWasdCamera.py`）を自動テストで確認（`wasdCamera` 13 件: 押し続けると 4 方向に動き、離すと止まる。回したカメラでは画面の向き。X の歩哨・放射能の除去・空爆、V の自動化。オフでは S が歩哨。AI 30 ターンも）。キーはメッセージで送ったもので、本物のキーボードでの滑らかさと、移動のあとのホイール・矢印キーは未確認
- 2027-01-01: ヴィクトリアの万国博覧会（固有プロジェクト「水晶宮の万国博覧会」: 蒸気機関、3 文明が持つ技術の獲得、世界の偉人の数だけの文化、2 つ目は作れない。AI のヴィクトリアが作る）と、ラグナル・ピョートルの新しい数値を自動テストで確認（`greatExhibition`・`aiHoldsExhibition`）
- 2027-01-01: `TraitInfo/TransitTrade`（他国どうしの交易から金と資源）を自動テストで確認（`transitTrade` 20 件: 割合・上限、資源の供給、他国に売れない、セーブとロード、国境開放・取引・戦争で止まる）。
- 2027-01-01: `PromotionInfo/Presences` と `FreeXP/iTurns`（都市に駐在するユニットの効果）を自動テストで確認（`presence` 23 件、AI の派遣 `presenceAI` 3 件、説明文 `textsPresence` 17 件）。敵の都市に居続けること、宣戦の直後でも交渉に応じること、去ったあとに態度が少しずつ戻ることも。
- 2027-01-01: 上限のタグを「省略か -1 で上限なし」にそろえた。影響しうる既存の 24 件（戦闘・外交・前哨地・宗教の伝播・方針など）と、AI だけの 30 ターンが合格。同君連合（資源を首都に足す処理を `TransitTrade` と共通にした）は自動テストがなく、個別には未確認。
- 2027-01-02: `UnitInfo/bNoGrantedExperience`（大将軍と部族の村の経験値を受け取らない）を自動テストで確認（`noGrantedExperience` 6 件: 大将軍と 2 人だけでは相手に数えられず、戦士がいれば戦士だけに入る。指揮官の `commander`・`escort` も合格）。部族の村は未確認。
- 2027-01-02: エチオピアの「エリュトゥラー海案内記」（`TRAIT_PERIPLUS`）と、スレイマンのイブラヒム（`UNIT_IBRAHIM`: 官吏で首都に 1 回だけ現れる、不可視、大将軍の経験値は入らない、覚えられるのは 6 つの称号だけ、経験値は 37 まで）を自動テストで確認（`periplus` 5 件・`ibrahim` 15 件、AI が称号を取って派遣する `aiSendsIbrahim` 3 件）。共通部分の変更が影響しうる文明の 11 件と AI 30 ターンも合格。スレイマン全体の強さは未確認。
- 2027-01-02: 同君連合（`PersonalUnion`）の資源の共有を自動テストで確認（`personalUnion` 5 件: 首都どうしが道でつながると互いの資源を数え、次のターンも二重に数えない）。`TransitTrade` と処理を共通にしたあとの確認。国庫の共有は自動テストに入れていない。
- 2027-01-02: AI のターンの短縮（FastBtS(Mikado_ex) の改善と、志向のループの修正。`CvSpeed.cpp`）を確認。`tools\compare_dll.py` で、変更前の DLL と 4 つのセーブ（8 人の地球の地図、108〜259 ターン目）の計 12 ターンの全状態が一致し、時間は 21%（1 ターン 5.2→1.2 秒、11.5→2.5 秒、19.8→3.8 秒、28.7→6.2 秒）。わざと間違えた DLL は最初のターンで違いが出た。自動テストの全 85 項目も合格。人間が遊ぶときの手触り（AI のターン中の画面の動きなど）と核兵器・航空機の空爆は、個別には未確認。
- 2027-01-02: AI のターンの短縮を取り込んだ DLL で、`civ-design` の `CIVS` と `AIUSE`（56 項目、AI だけの 30 ターンを含む）がすべて合格。
- 2027-01-02: `PromotionInfo/ConditionalCombat/CivicCombatPercents`（相手の社会制度による戦闘力。`bNotOwnCivic`）を自動テストで確認（`civicCombat` 14 件、勝率の内訳と昇進の説明 `textsCivicCombat` 6 件）。影響しうる既存の 12 項目（向き・背水・蛮族・正戦・沿岸・指揮官・昇進の段階・占領など）と、AI だけの 30 ターンも合格。
- 2027-01-02: クロムウェル（`LEADER_CROMWELL`・`TRAIT_NEW_MODEL_ARMY`）を自動テストで確認（`newModelArmy` 9 件: 世襲統治の相手に +25%、自国も世襲統治なら 0、態度 -3、AI にとっての世襲統治の価値は 0 で専制政治の 7 より低い）。影響しうる文明の 7 項目と AI だけの 30 ターンも合格。シヴィロペディアの 3 ページは画面で確認。王 7 人との AI だけの 200 ターン（早い速度）では、7 人とも世襲統治を採用し、クロムウェルは採用しなかった（200 ターン目まで専制政治のまま。ロシアから 1 都市を取り、神聖ローマの属国になった）。1 ゲームだけなので、強さは未評価。
- 2027-01-02: `TraitInfo/IncomingTradeRoutes`（外国の都市が先に自分の都市と交易し、その商業の一部を得る）を自動テストで確認（`incomingTradeRoutes` 20 件: 第三国の都市だけが入れ替わり、国内の交易路は残る。割合と上限、国庫、セーブとロード、2 つの文明が持つとき、志向の得失、国境開放、戦争。説明文は `textsTradeAndReligion`）。中継交易と計算を共通にしたので `transitTrade` も、ほかの交易路のテスト（`tradeCulture`・`keepTradeRoutes`）と AI だけの 30 ターンも合格。
- 2027-01-02: クロムウェルの航海法（`TRAIT_NAVIGATION_ACTS`）を自動テストで確認（`navigationActs` 2 件: 人間の外国との交易路が、大きなインドではなく小さなイギリスに向く。金銭は 25%）。`newModelArmy` と、交易路を使う文明など 5 項目（`periplus`・`personalUnion` など）も合格。シヴィロペディアと財務担当相は画面で確認。AI だけの 200 ターンを 2 回測り、1 回目は国境を 1 つも開かなかったので、国境開放を断る態度の境目を下げた。2 回目は 150 ターン目に 3 か国・毎ターン 15 の金銭。人間が多くの国と国境を開いたときの強さは未評価。
- 2027-01-02: 千夜一夜物語の改修（発見の報酬、難破、終わりと続きの表示）を自動テストで確認（`storyFinds`: 発見・願い・洞窟・宗教の効果。`storyChain`（`-Scenario STORIES`）: AI が 4 つの物語から千一夜目まで進む、難破で終わる、6 回目の後に誓って文化 +10。`screenStories`: 画面と、マウスを重ねた説明文）。船の経験値は Python で与える（イベントのタグだと、覚えられる昇進のない船では選べない。コードで見つけたもので、ゲームでは再現していない）。1 度だけ、漁師と魔神が 110 ターン以内に終わらない回があったが、同じ乱数と、その後の 6 通りでは再現しなかった（原因は不明）。
