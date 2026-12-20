# 企業のタグ

2026-11-28 に作った。`CIV4CorporationInfo.xml` は BtS のものを Mod に入れた（Schema は `GameInfo\CIV4GameInfoSchema.xml`）。

## `CorporationInfo/PrereqOrTraits`

- ファイル: `CIV4CorporationInfo.xml`
- 志向のどれかを持つプレイヤーだけが、その企業を設立できる（オランダの東インド会社のため。2026-11-28）。
- 本社の建物を建てられるか（`CvCity::canConstruct` の `getFoundsCorporation`。大商人などの行動「本社を建てる」）で判定する。
- 本社を征服で得る・重役で広めることは止めない。
- 企業の説明（ペディア・マウスオーバー）に「必要: 〜志向」（`buildPrereqOrTraitsString`）。
- 志向は企業より先に読み込まれる。`CvCorporationInfo` はストリーム版の `read` / `write` を持たないので、キャッシュの形式は変わらない。
- Python には公開していない（`CyInfoInterface3.cpp` がコンパイラの上限のため）
- 代わりに 2026-11-29 に判定の関数を足した: `CyPlayer.isCorporationTraitAllowed(eCorporation)`（そのプレイヤーが志向の条件を満たす。指導者のいない枠は、志向のない企業だけ真）と `CyGame.isCorporationInGame(eCorporation)`（設立済みか、生きているプレイヤーの誰かが志向の条件を満たす）
- 画面（2026-11-29）: 都市画面の右上の企業のアイコンは、その都市にあるか `isCorporationInGame` の企業だけを出し、左から詰める（`CvMainInterface.py`）。アイコンが 7 つより多いと間隔を 34 から `204 / (数 - 1)` ピクセルに狭める（`getCityIconX`。宗教も同じ関数）。本社の印はアイコンの位置に作り直す。技術ツリーは、設立できない企業の本社の建物を出さない（`CvTechChooser.py` の `isBuildingOfPlayer`）

## 企業の前提資源の数（`GlobalDefinesAlt.xml`）

- `NUM_CORPORATION_PREREQ_BONUSES` を BtS の 5 から 6 にした（2026-11-29。civ-design の東インド会社が 6 つの資源を使う）。資源の配列の大きさなので、ほかの企業は変わらない
- 8 つ目の企業を足すと、フォントの記号（企業と本社）は宗教・企業の行の 28・29 番目になる。GameFont.tga（22 × 21 ピクセルの格子、行の上端 134）と GameFont_75.tga（17 × 17、上端 106）の該当の升に絵を入れ、`Assets\res\Fonts\` に置く（civ-design では東インド会社の仮の絵にシド寿司を複製した）

## `ReligionInfo/FontSymbolOf`、`CorporationInfo/FontSymbolOf`

- ファイル: `CIV4ReligionInfo.xml`、`CIV4CorporationInfo.xml`（Schema は `GameInfo\CIV4GameInfoSchema.xml`）
- 2026-12-20（V3 の段階 C2 の検証で見つけた）。値は別の宗教（企業）の型名。その宗教（企業）の記号と聖都（本社）の記号を借りる。
- フォントは 1 枚のシートで、宗教と企業の記号は「宗教 7 つ（2 升ずつ）、企業 7 つ（2 升ずつ）」の順に升が決まっている。宗教を 1 つ足すと、あとの企業の記号が 2 升ずれて、別の企業の絵が出る。企業を足すと 28・29 番目より後ろの升が要る（上の「8 つ目の企業を足すとき」）。
- 本体は、`CvGameTextMgr::assignFontIds`（文字の番号を決める）と `getFontSymbols`（シートの升の順に文字を並べて本体に渡す）の 2 つを使う。このタグがある宗教（企業）は**両方**で飛ばす（`continue`）。`getFontSymbols` で飛ばさないと、借りた文字が後ろの升に割り当たり、借りた相手（ユダヤ教）の記号まで別の絵になる（2026-12-20 に実際に起きた: 検証用宗教がシリアルミルの絵、シリアルミルは空白）。あとで `assignAliasedFontIds`（`CvGameTextMgrTags.cpp`）が借りる相手の記号を `setChar`・`setHolyCityChar`（`setHeadquarterChar`）で入れる。ほかの宗教・企業の升は動かない。
- 借りる相手が見つからない・自分自身・相手もこのタグを持つときは、タグがないものとして自分の升を取る。
- 使い道: 検証用の宗教・企業（絵を描かずに複製元の記号にする）、記号の絵がまだない宗教・企業の仮置き。本物の絵を描くなら、このタグは付けない。
- セーブは変わらない（キャッシュなし）。Python には公開していない。
- 検証: `RELIGION_TEST_EVENTS`（ユダヤ教の記号）、`CORPORATION_TEST_EVENTS`（企業 1 の記号）。
