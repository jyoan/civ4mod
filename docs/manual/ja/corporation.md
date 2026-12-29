# 企業のタグ

この Mod が `CIV4CorporationInfo.xml`（本体のファイル。Schema は `GameInfo\CIV4GameInfoSchema.xml`）に足したタグ。

## CorporationInfo/PrereqOrTraits

- ファイル: `CIV4CorporationInfo.xml`
- 値: `<TraitType>` のリスト。省略できる（既定は空のリスト = 制限なし）。
- 列挙した志向のどれかを持つプレイヤーだけが、その企業を設立できる。本社の建物を建てるとき（大商人の行動「本社を建てる」を含む）に判定する。
- 本社を征服で得ること、重役で企業を広めることは止めない。
- 企業の説明（ペディア・マウスオーバー）に「必要: 〜志向」が出る。
- 志向は企業より先に読み込まれるので、どの志向も書ける。
- 要素は Schema の順序に合わせて、`<CorporationInfo>` の末尾に置く。

```xml
<CorporationInfo>
	...
	<PrereqOrTraits>
		<TraitType>TRAIT_FINANCIAL</TraitType>
	</PrereqOrTraits>
</CorporationInfo>
```

### Python

- `CyPlayer.isCorporationTraitAllowed(eCorporation)`: そのプレイヤーが企業の志向の条件を満たしていれば真。指導者のいない枠は、志向を列挙していない企業だけ真。
- `CyGame.isCorporationInGame(eCorporation)`: 設立済みか、生きているプレイヤーの誰かが志向の条件を満たしていれば真。

### 画面

- 都市画面の右上の企業のアイコンは、その都市にあるか `isCorporationInGame` が真の企業だけを出し、左から詰める。アイコンが 7 つより多いと、間隔を 34 から `204 / (数 - 1)` ピクセルに狭める。
- 技術ツリーは、そのプレイヤーが設立できない企業の本社の建物を出さない。

## NUM_CORPORATION_PREREQ_BONUSES

- ファイル: `GlobalDefinesAlt.xml`
- 値: 整数。本体は 5、この Mod は 6。
- 企業が前提として列挙できる資源の数。企業がもっと多くの資源を使うときに増やす。資源のリストの大きさだけを決めるので、ほかの企業には影響しない。

## 8 つ目の企業を足すとき

企業と本社の記号は、フォントのシートの宗教・企業の行の 28 番目と 29 番目の升にある。その升に絵を描き、両方のシートを `Assets\res\Fonts\` に置く。

| ファイル | 升の大きさ | 行の上端 |
|---|---|---|
| `GameFont.tga` | 22 × 21 ピクセル | 134 |
| `GameFont_75.tga` | 17 × 17 ピクセル | 106 |

## 絵を描かずに別の宗教・企業の記号を借りる（`FontSymbolOf`）（v3）

フォントのシートは 1 枚で、宗教と企業の記号は決まった順に並んでいます。宗教を 1 つ足すだけで、あとに並ぶ企業の記号が 2 升ずれて、別の企業の絵が出ます。絵がまだない宗教・企業や、検証用の宗教・企業には、別の宗教・企業の記号を借りる `FontSymbolOf` が使えます。

```xml
<FontSymbolOf>RELIGION_JUDAISM</FontSymbolOf>
```

- 値は、借りる宗教（企業）の型名です。`ReligionInfo` と `CorporationInfo` のどちらにも書けます。
- 書いた宗教（企業）はシートの升を使わないので、ほかの記号は動きません。
- 借りる相手は、このタグを持たない別の宗教（企業）にします。見つからないときは、自分の升を使います。
