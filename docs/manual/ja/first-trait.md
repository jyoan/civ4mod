# 最初の志向を作る

この章では、自分の志向を 1 つ作り、指導者に持たせて遊ぶところまでを、順番に進めます。C++ も Python も使いません。XML を書いたことがなくても、上から順にまねすれば動きます。

## 作るもの

**開拓者志向**: 都市を建設すると、その都市に労働者が 1 体あらわれます。徳川家康に持たせます。

要るものは、この Mod と、テキストエディタだけです。メモ帳でも作れますが、行番号が出るエディタを使うと、間違いを探すのが楽になります。

## 1. Mod を複製する

1. ゲームを終了します。
2. `Trait_Workshop` フォルダを、`ドキュメント\My Games\Beyond the Sword(J)\MODS` に複製し、名前を `MyMod` に変えます。
3. 複製したフォルダの中の `Trait_Workshop.ini` を、`MyMod.ini` に変えます。**フォルダと `.ini` は、同じ名前でなければなりません。**

このあとは、`MyMod` の中だけを編集します。失敗しても、元の `Trait_Workshop` をもう一度複製すれば、やり直せます。

- ゲームは、`ドキュメント` の `MODS` と、ゲームのフォルダの `Mods` の両方から Mod を読みます。ゲームのフォルダは `Program Files (x86)` の中にあり、ファイルを保存しようとすると断られることがあるので、作るあいだは `ドキュメント` のほうが楽です。
- `.ini` や `.xml` が見えないときは、エクスプローラーの「表示」で「ファイル名拡張子」を表示します。
- 英語版に日本語化パッチを入れて遊んでいるときは、この章のフォルダの名前の `(J)` を取って読んでください。

## 2. 志向を足す

`MyMod\Assets\XML\Civilizations\CIV4TraitInfos.xml` をエディタで開き、いちばん下へ行きます。`</TraitInfos>` という行があるので、その**すぐ上**に、次を貼ります。

```xml
<TraitInfo>
	<Type>TRAIT_PIONEER</Type>
	<Description>TXT_KEY_TRAIT_PIONEER</Description>
	<ShortDescription>TXT_KEY_TRAIT_PIONEER_SHORT</ShortDescription>
	<Actions>
		<Action>
			<When>OnCityFounded</When>
			<Do>
				<UnitClasses>
					<UnitClassType>UNITCLASS_WORKER</UnitClassType>
				</UnitClasses>
			</Do>
		</Action>
	</Actions>
</TraitInfo>
```

読み方:

| 行 | 意味 |
|---|---|
| `Type` | 志向の名札です。ほかの志向と重ならない、半角の名前にします。 |
| `Description`、`ShortDescription` | 名前と略称の「キー」です。実際の名前は、次の手順で書きます。 |
| `When` | **いつ。** `OnCityFounded` は「都市を建設したとき」です。 |
| `Do` | **何が起きるか。** 労働者を 1 体得ます。 |

XML では、`<When>` で始めたら `</When>` で終えます。始まりと終わりが必ず 1 組になること、これがいちばん大事な決まりです。字下げは見やすくするためのもので、ずれても動きます。

## 3. 名前を付ける

`MyMod\Assets\XML\Text\` に、新しいファイル `CIV4GameText_MyMod.xml` を作り、次をそのまま貼ります。このフォルダの XML はすべて読み込まれるので、ほかのファイルに手を入れる必要はありません。

```xml
<?xml version="1.0" encoding="Shift_JIS"?>
<Civ4GameText xmlns="http://www.firaxis.com">
	<TEXT>
		<Tag>TXT_KEY_TRAIT_PIONEER</Tag>
		<English>Pioneer</English>
		<French>Pioneer</French>
		<German>Pioneer</German>
		<Italian>Pioneer</Italian>
		<Spanish>Pioneer</Spanish>
		<Japanese>開拓者志向</Japanese>
	</TEXT>
	<TEXT>
		<Tag>TXT_KEY_TRAIT_PIONEER_SHORT</Tag>
		<English>Pio</English>
		<French>Pio</French>
		<German>Pio</German>
		<Italian>Pio</Italian>
		<Spanish>Pio</Spanish>
		<Japanese>拓</Japanese>
	</TEXT>
</Civ4GameText>
```

- **保存するときの文字コードは Shift_JIS にします。** メモ帳では、「名前を付けて保存」の「エンコード」で「ANSI」を選びます。メモ帳の標準の UTF-8 のままだと、ゲームの起動中にエラーの窓が出ます。1 行目の `encoding` を `UTF-8` に変えても直りません。
- `<Tag>` には、手順 2 で書いたキーと同じものを書きます。
- 6 つの言語は、この順番のまま全部残します。ゲームは言語を順番で数えるので、1 つでも抜けると、日本語が出ません。
- 英語版に日本語化パッチを入れて遊んでいるときは、`<French>` にも日本語を書きます（そのパッチは、フランス語の場所を日本語に使っています）。
- この Mod のほかのファイルで、日本語が `&#25126;` のような数字になっているのは、どの環境でも文字化けしないようにする書き方です。自分のファイルでは使わなくてもかまいません。

説明文は書かなくてよいです。「都市を建設したとき: 労働者を1体」という説明は、`Actions` からゲームが自動で作ります。

## 4. 指導者に持たせる

`MyMod\Assets\XML\Civilizations\CIV4LeaderHeadInfos.xml` を開きます。3 万行ほどある大きなファイルなので、エディタの検索で `LEADER_TOKUGAWA` を探します。見つかった行から 80 行ほど下に、徳川家康の `<Traits>` があります。その終わりの `</Traits>` の**すぐ上**に、次を貼ります。

```xml
<Trait>
	<TraitType>TRAIT_PIONEER</TraitType>
	<bTrait>1</bTrait>
</Trait>
```

これで、徳川家康は志向を 3 つ持ちます。元の志向と入れ替えたいときは、`TRAIT_PROTECTIVE` などを `TRAIT_PIONEER` に書き換えます。文明のほうに持たせることもできます（`CIV4CivilizationInfos.xml` の `<Traits>`。書き方は同じです）。

## 5. 動かす

1. ゲームのキャッシュを消します。`%LOCALAPPDATA%\My Games\Beyond the Sword(J)\cache` をエクスプローラーのアドレス欄に貼って開き、`.dat` のファイルを全部消します（フォルダは残します）。**志向やユニットの数が変わったときは、必ず消してください。** 消さないと、ゲームが落ちることがあります。
2. ゲームを起動し、「アドバンス」→「MODをロード」→「MyMod」を選びます。
3. 新しいゲームで日本を選びます。徳川家康の志向に「開拓者志向」と説明が出ていれば、読み込みは成功です。
4. ゲームを始めて、都市を建てます。労働者が 1 体あらわれ、「開拓者志向: 労働者を1体」という知らせが、都市の名前と一緒に出ます。

毎回 Mod を選ぶのが面倒なら、ゲームのショートカットの「リンク先」の最後に、半角の空白と `"mod= mods\MyMod"` を足します。そのショートカットで起動すると、最初から `MyMod` が読み込まれます。

## 6. 育てる

動いたら、少しずつ変えてみます。変えるたびに、ゲームを起動し直して、新しいゲームで確かめます。

### 条件を足す

「**首都を**建てたときは、斥候を 2 体」を足します。条件は `If` に書きます。

### いつも効く効果を足す

`Actions` は「何かが起きたときに 1 回」の効果です。「衛生 +1」のように**ずっと効く**効果は、`Actions` ではなく、専用のタグで書きます。専用のタグは、`CIV4TraitInfos.xml` に元からある志向にも使われているものと、この Mod が足した数百個があります（[README.md](README.md) の章の一覧から探せます）。

両方を足した全体は、次のとおりです。手順 2 で貼った `<TraitInfo>` から `</TraitInfo>` までを、これに置き換えます。

```xml
<TraitInfo>
	<Type>TRAIT_PIONEER</Type>
	<Description>TXT_KEY_TRAIT_PIONEER</Description>
	<ShortDescription>TXT_KEY_TRAIT_PIONEER_SHORT</ShortDescription>
	<iHealth>1</iHealth>
	<Actions>
		<Action>
			<When>OnCityFounded</When>
			<Do>
				<UnitClasses>
					<UnitClassType>UNITCLASS_WORKER</UnitClassType>
				</UnitClasses>
			</Do>
		</Action>
		<Action>
			<When>OnCityFounded</When>
			<If>
				<CityCondition>
					<bCapital>1</bCapital>
				</CityCondition>
			</If>
			<Do>
				<UnitClasses>
					<UnitClassType>UNITCLASS_SCOUT</UnitClassType>
				</UnitClasses>
				<iNumUnits>2</iNumUnits>
			</Do>
		</Action>
	</Actions>
</TraitInfo>
```

- `<Action>` は、いくつでも並べられます。最初の都市では両方が動き、労働者 1 体と斥候 2 体を得ます。
- `TraitInfo` の中のタグには**順番**があります。`iHealth` のような専用のタグは `Actions` より上に書きます。順番が違うと、起動したときにエラーが出ます。順番は、スキーマ（`CIV4CivilizationsSchema.xml` の `TraitInfo`）に書いてあるとおりです。`If` と `Do` の中だけは、順番は自由です。

### 名前の探し方

`UNITCLASS_WORKER` のような名前は、Mod の XML から探します。`MyMod\Assets\XML\` に無いファイルは、本体の `Beyond the Sword(J)\Assets\XML\`、`Warlords(J)\Assets\XML\`、いちばん外の `Assets\XML\` の順に探します。

| ほしい名前 | ファイル |
|---|---|
| ユニットの種類（`UNITCLASS_〜`） | `Units\CIV4UnitClassInfos.xml` |
| 建物の種類（`BUILDINGCLASS_〜`） | `Buildings\CIV4BuildingClassInfos.xml` |
| 技術（`TECH_〜`） | `Technologies\CIV4TechInfos.xml` |
| 昇進（`PROMOTION_〜`） | `Units\CIV4PromotionInfos.xml` |
| 宗教（`RELIGION_〜`） | `GameInfo\CIV4ReligionInfo.xml` |
| 社会制度（`CIVIC_〜`） | `GameInfo\CIV4CivicInfos.xml` |
| 地形（`TERRAIN_〜`）、森など（`FEATURE_〜`） | `Terrain\CIV4TerrainInfos.xml`、`Terrain\CIV4FeatureInfos.xml` |

## うまくいかないとき

| 起きたこと | 原因と直し方 |
|---|---|
| 起動中に、XML の読み込みの失敗を知らせる窓が出る | 窓にファイルの名前と行番号が出ます。その行の近くで、閉じるタグの忘れ、つづりの間違い、タグの順番を確かめます。本当の原因は、その行の少し上にあることもあります。 |
| `Actions of TRAIT_PIONEER, …` という窓が出る | XML の形は合っていますが、`Actions` の中身が間違っています。知らない名前（`UNITCLASS_WORKR` など）か、その出来事では使えない条件です。どのタグかも書いてあります。その Action だけが動かず、ほかは動きます。 |
| 名前が `TXT_KEY_TRAIT_PIONEER` のまま出る | テキストのファイルの `<Tag>` と、志向の `Description` のつづりが違うか、ファイルが `Assets\XML\Text\` にありません。 |
| `CIV4GameText_MyMod.xml` の読み込みの失敗を知らせる窓が出て、タグは合っているのに「開始タグと一致していません」と書いてある。または、名前が文字化けする | テキストのファイルが UTF-8 で保存されています。Shift_JIS（メモ帳の「ANSI」）で保存し直します（手順 3）。 |
| 変えたのに、何も変わらない | 別のフォルダを編集しているか、ゲームで選んだ Mod が違います。`MyMod` を `ドキュメント` の `MODS` とゲームの `Mods` の両方に置いていないかも確かめます。 |
| 志向は出るのに、効果が起きない | 前のセーブを続けていませんか。志向の効果には、ゲームの開始時に決まるものがあるので、新しいゲームで確かめます。ワールドビルダーで置いた都市では、出来事は起きません。 |
| 起動の途中や、ゲームを始めるときに落ちる | キャッシュを消します（手順 5）。 |

直らないときは、動いていたところまで戻して、1 つずつ足します。**一度に 1 か所だけ変える**のが、いちばんの近道です。

## 次に読むもの

1. [samples.md](samples.md): コピーして使える見本が 10 個あります。志向のほか、ユニット・昇進・建物・社会制度・宗教の例もあります。
2. [actions.md](actions.md): `When`・`If`・`Do` に書けるもののすべて。
3. [README.md](README.md) の「目的から探す」: 戦闘・都市・外交など、ずっと効く効果のタグ。
4. [trait-hooks.md](trait-hooks.md): XML で足りなくなったら、Python で 1 行だけ書く方法。

人に配るときは、`MyMod` のフォルダを zip にします。クレジットなどの決まりは、この Mod の `README.txt` にあります。
