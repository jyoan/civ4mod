# 動作確認の記録

新しい記録を末尾に 1 行ずつ足す。2026-12-31 までの記録は `docs/archive/test-log-2026.md`。年が変わったら、前の年の分を `docs/archive/` に移す。

- 2026-12-31: v3・v4 のタグの改名と作り直し（`docs/xml-tags.md` の一覧）を自動テストで確認（69 項目。`claimsPlot`・`combatLevelActions`・`oldNames` を追加。AI 30 ターンも合格）。`bUnitsWrapX`・`bUnitsWrapY` の旧名の読み込みと、変更前のセーブの読み込みは未確認
- 2026-12-31: 開始位置の好みの緯度の範囲（`StartBiasLatitudes`、志向は `StartBias/Latitudes`）を自動テストで確認（`startBiasLatitude` 13 件。範囲の内と外、小島、大陸選び、説明文）。ペディアの文明ページの表示も画像で確認
- 2026-12-31: 交易路の文化（`iTradeRouteCulturePercent`）・戦争で切れない交易路（`bKeepTradeRoutesDuringWar`）・宗教がある都市への自然な伝播（`Religion/NaturalSpread`）を自動テストで確認（`tradeCulture`・`keepTradeRoutes`・`naturalSpread`・`textsTradeAndReligion`、関係する既存の 10 項目も）。変更前のセーブの読み込みは未確認
