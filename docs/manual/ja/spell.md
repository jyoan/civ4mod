# 呪文のタグ

呪文は、ユニットの行動バーにボタンとして出る行動（火の玉を放つ魔術師、助けを呼ぶ宣教師など）。仕組みは FFH2 から移したもので、タグ・ファイル・関数の名前は FFH2 と同じ。呪文を使えるのはユニットだけ。

- ファイル: `Assets\XML\Units\CIV4SpellInfos.xml`。Schema は別ファイルの `Assets\XML\Units\CIV4SpellSchema.xml`。
- 下のタグはすべて省略できる。省略すると 0・偽・「なし」になる。ただし `iDamageLimit` は 100、`iCreateUnitNum` は 1。
- タグは Schema の順序で書く。
- 呪文はペディアの「呪文」の分類に出る。ボタンのマウスオーバーの説明は、タグから自動で作られる（「説明文」の節）。

```xml
<SpellInfo>
	<Type>SPELL_BLESSING</Type>
	<Description>TXT_KEY_SPELL_BLESSING</Description>
	<Civilopedia>TXT_KEY_SPELL_BLESSING_PEDIA</Civilopedia>
	<PromotionPrereq1>PROMOTION_PRIEST</PromotionPrereq1>
	<bHasCasted>1</bHasCasted>
	<iRange>1</iRange>
	<bImmuneEnemy>1</bImmuneEnemy>
	<bAllowAI>1</bAllowAI>
	<AddPromotionType1>PROMOTION_BLESSED</AddPromotionType1>
	<bDisplayWhenDisabled>1</bDisplayWhenDisabled>
	<Effect>EFFECT_PROMOTION_UNIT</Effect>
	<Button>,Art/Interface/Buttons/Promotions/Medic1.dds,Art/Interface/Buttons/Promotions_Atlas.dds,3,4</Button>
</SpellInfo>
```

## 名前とボタン

| タグ | 値 | 意味 |
|---|---|---|
| `Type` | テキスト | 呪文の名前（`SPELL_...`）。必須。 |
| `Description` | テキストキー | ボタンに出る名前。必須。 |
| `Civilopedia` | テキストキー | ペディアのページの文（「歴史」）。 |
| `Strategy` | テキストキー | 戦略の文。 |
| `Help` | テキストキー | マウスオーバーの説明に足す 1 行。Python で書いた効果は自動では説明されないので、ここに書く。 |
| `Button` | テキスト | アイコン。`.dds` ファイルのパス、または `,<小さいアイコン>,<アトラス>,<x>,<y>` でアトラスの升を使う。 |
| `HotKey`、`bAltDown`、`bShiftDown`、`bCtrlDown`、`iHotKeyPriority` | | ホットキー（ほかの行動と同じ）。 |
| `iOrderPriority` | 整数 | 行動の中でのボタンの順序。 |
| `bDisplayWhenDisabled` | 真偽 | 使えないときもボタンを（灰色で）出す。ないと、使えるときだけボタンが出る。 |

## 誰が、どこで使えるか

書いた条件のすべてを満たしたときに使える。

**ユニット**

| タグ | 意味 |
|---|---|
| `PromotionPrereq1`、`PromotionPrereq2` | 術者がその昇進を持つ（両方書けば両方）。 |
| `UnitPrereq` | 術者がちょうどこのユニット。 |
| `UnitClassPrereq` | 術者がこのユニットクラス。 |
| `UnitCombatPrereq` | 術者がこの兵科。 |
| `iCasterMinLevel` | 術者のレベルがこの値以上。 |
| `bCasterNoDuration` | 術者が、いずれ消える召喚ユニットでない。 |
| `PromotionInStackPrereq` | 同じタイルにいる同じ持ち主の別のユニットが、この昇進を持つ。術者自身が持つと使えない。 |
| `UnitInStackPrereq` | 同じタイルに、同じ持ち主のこの種類の別のユニットがいる。術者自身がその種類だと使えない。 |

**持ち主**

| タグ | 意味 |
|---|---|
| `CivilizationPrereq` | 術者の文明。 |
| `TechPrereq` | チームがその技術を持つ。 |
| `StateReligionPrereq` | 持ち主の国教。 |
| `BuildingClassOwnedPrereq` | 持ち主がどこかの都市にこの建物クラスを持つ。 |
| `iCost` | 正の値: 持ち主がその額の資金を持つこと。資金は消費される（「効果」の節）。 |

**場所**

| タグ | 意味 |
|---|---|
| `BuildingPrereq` | 術者がこの建物のある都市にいる。 |
| `CorporationPrereq` | 術者がこの企業のある都市にいる。 |
| `ImprovementPrereq` | タイルにこの施設がある。 |
| `FeatureOrPrereq1`、`FeatureOrPrereq2` | タイルにこれらの地形の特徴のどちらかがある。 |
| `bInBordersOnly` | タイルが持ち主の領土。 |
| `bInCityOnly` | タイルが都市（どの国の都市でも）。 |
| `bAdjacentToWaterOnly` | 周りの 8 タイルに水（海・湖。川・オアシスは含まない）がある。 |

**タイミング**

| タグ | 意味 |
|---|---|
| `bHasCasted` | 実行したあと、そのターンはもう使えない（`bIgnoreHasCasted` の呪文を除く）。印は持ち主のターンの開始時に戻り、アップグレードでは引き継ぐ。 |
| `bIgnoreHasCasted` | そのターンにすでに実行していても使える。 |
| `bGlobal` | 世界呪文。各プレイヤーが 1 ゲームに 1 回、世界呪文すべてで合わせて 1 回。ボタンを押すと確認が出て、実行すると全プレイヤーにメッセージが出る（出会っていない指導者は「未知の指導者」）。 |
| `PyRequirement` | 結果が真でなければならない Python の式（「Python」の節）。 |

呪文の効果（`iImmobileTurns`・`iDelay`）で動けないユニットは使えない。AI のユニットは `bAllowAI` の呪文だけ使う。

効果のない呪文は使えない。そのときに効く効果が少なくとも 1 つ必要（召喚、与える・外す昇進、変身、建物、地形の特徴、施設、宗教、人口、資金、相手のいるダメージ・移動不能、`bRemoveHasCasted`、`PyResult`）。

## 効果

術者自身・今いるタイル・今いる都市への効果。

| タグ | 値 | 意味 |
|---|---|---|
| `AddPromotionType1`〜`3` | 昇進 | 昇進を与える。誰が得るかは「周りのユニットへの効果」の節。すでに持つ昇進は数えない。 |
| `RemovePromotionType1`〜`3` | 昇進 | 昇進を外す。 |
| `bBuffCasterOnly` | 真偽 | `1`: 昇進は術者だけ。`0`（既定）: `iRange` の範囲のユニット（下記）。 |
| `ConvertUnitType` | ユニット | 術者をこのユニットに変える。経験値・昇進・実行済みの印・積み荷は引き継ぐ。新しいユニットはそのターン動けない。すでにその種類のユニットは使えない。ほかの効果と `PyResult` は元のユニットに対して働く。 |
| `CreateBuildingType` | 建物 | 都市に建てる。自分の都市だけ。すでにその建物がある都市では使えない。世界遺産などの数の制限は見ない。 |
| `CreateFeatureType` | 地形の特徴 | タイルに作る。都市でなく、他チームの領土でなく、地形の特徴のないタイル。施設のあるタイルは、タイルの持ち主が志向のタグ `MaintainFeatures` でその特徴を保つときだけ（施設を禁止する特徴は不可）。その地形に存在できる特徴であること。 |
| `CreateImprovementType` | 施設 | タイルに作る。都市でなく、他チームの領土でなく、施設のないタイル。 |
| `SpreadReligion` | 宗教 | 今いる都市に広める（どの国の都市でも。まだ創始されていない宗教でも広まる）。 |
| `iChangePopulation` | 整数 | 都市の人口を変える。自分の都市だけで、人口が 1 以上残ること。 |
| `iCost` | 整数 | 正は消費する資金、負は得る資金。消費は効果の前に払う。 |
| `bSacrificeCaster` | 真偽 | 呪文のあとに術者が消える。 |
| `bRemoveHasCasted` | 真偽 | 術者の実行済みの印を消し、そのターンにもう一度使えるようにする。そのターンに実行済みのユニットだけが使え、いずれ消える召喚ユニットは使えない。 |
| `Effect` | 演出 | 見た目の演出（`CIV4EffectInfos.xml` の `EFFECT_...`）。 |
| `Sound` | テキスト | 音のスクリプト（`AS2D_...`）。 |
| `PyResult` | テキスト | 最後の効果として実行する Python の式（「Python」の節）。 |

効果の順序: 召喚、昇進、変身、建物、地形の特徴、施設、宗教、ダメージ、移動不能、実行済みの印の取り消し、資金を得る、人口、演出と音とメッセージ、`PyResult`、最後に術者が消える。

## 周りのユニットへの効果

| タグ | 値 | 意味 |
|---|---|---|
| `iRange` | 整数 | 範囲。術者から縦横 `iRange` タイル以内の正方形。0 なら術者のタイルだけ。 |
| `iDamage` | 整数 | 対象ごとのダメージ。`iDamage` の 50〜149%（`iDamage / 2` に `iDamage` 未満の乱数を足す）で、`iDamageLimit` を超えない。100 に達すると倒れ、倒したのは術者の持ち主。防御力・レベル・都市の防御では軽減されない。 |
| `iDamageLimit` | 整数 | ダメージでユニットがこの値を超えない（既定 100）。 |
| `iImmobileTurns` | 整数 | すでに動けなくなっていない対象を、この数のターンだけ動けなくする。数えるのはその持ち主のターン。タイマーは持ち主のターンの開始時に減るので、今回の巡でまだ手番が来ていないプレイヤーには 1 多く設定する。動けないユニットも防御はする。 |
| `bImmuneTeam` | 真偽 | 術者のチームのユニットを対象にしない。 |
| `bImmuneEnemy` | 真偽 | 術者のチームと交戦中のチームのユニットを対象にしない。 |
| `bImmuneFlying` | 真偽 | 航空ユニットを対象にしない。 |

- 昇進は術者のタイルのユニット（術者自身を含む）にも与える。ダメージと移動不能は術者のタイルを除く。
- 交戦中でない他チームのユニットは、常に対象外。国籍を隠すユニット（私掠船など）は交戦中の扱い。他チームのユニットは、術者のチームから見えているものだけが対象。
- 昇進を与えるのは、兵科のあるユニットだけ（開拓者・労働者には付かない）。昇進の `UnitCombats` は見ない。
- 動けないユニットの説明に「移動不能」と出る。

## 召喚・失敗・遅延

| タグ | 値 | 意味 |
|---|---|---|
| `CreateUnitType` | ユニット | 術者のタイルに召喚するユニット。 |
| `iCreateUnitNum` | 整数 | 体数（既定 1）。 |
| `bPermanentUnitCreate` | 真偽 | 召喚したユニットが消えない。ないと、一定のターンで消える（下記）。 |
| `bCopyCastersPromotions` | 真偽 | 術者の昇進をすべて付ける（大将軍の指導者の昇進を除く）。 |
| `CreateUnitPromotion` | 昇進 | 召喚したユニットにこの昇進を付ける。 |
| `iMiscastChance` | 整数 | 失敗する確率（%）。失敗すると効果はなく、資金も消費しないが、実行したことになる（`bHasCasted`・`bGlobal`）。 |
| `PyMiscast` | テキスト | 失敗したときに実行する Python の式。 |
| `iDelay` | 整数 | 術者がこのターン数動けなくなり、そのターン後の持ち主のターンの開始時に効果が出る。効果はそのときに、一つずつ効くかを確かめ直す。資金は最初に払い、遅延の間に術者が倒されても戻らない。失敗の判定と世界呪文のメッセージは 1 回だけ。 |

召喚できないとき:
- 消えるユニットが、自分と同じ種類を召喚する。
- 術者のタイルに見えている敵がいる。
- そのユニットがいられないタイル（陸のユニットを水上に、海のユニットを陸に。都市・砦は可）。
- ユニットクラスの数の上限（国家・チーム・世界）を超える。

**消える召喚ユニット**（`bPermanentUnitCreate` なし）:
- `1 + 持ち主の志向の iSummonDuration の合計` ターンで消える。召喚したターンは動ける。ユニットの説明に残りのターンが出る。
- 維持費がかからず、捕獲されず、倒されても厭戦感情・戦争の成果にならない。
- `iCombatCapturePercent` で捕獲したユニットは、同じターン数で消える。
- アップグレード・変身しても残りのターンを引き継ぐ。
- `bRemoveHasCasted` と `bCasterNoDuration` の呪文を使えない。

**消えない召喚ユニット**（`bPermanentUnitCreate`）:
- 召喚したターンは動けない。
- 数に上限がある。呪文の条件（昇進・ユニット・ユニットクラス・兵科）を満たす自国のユニットの数が、召喚するユニットクラスの数より多くなければならない。つまり、術者 1 体につき 1 体。

## Python

Python のファイルは `Assets\Python\EntryPoints\CvSpellInterface.py`。

`PyRequirement`・`PyResult`・`PyMiscast` は Python の式。式の中では `pCaster`（術者の `CyUnit`）と `eSpell`（呪文）が使える。引数つきの共通関数を XML から呼べる。

```xml
<PyRequirement>reqNotHasPromotion(pCaster, 'PROMOTION_BLESSED')</PyRequirement>
<PyResult>spellGainGold(pCaster, 25)</PyResult>
```

- `PyRequirement` は、使えるときに真を返す。ボタンを描くたびに、各マシンで別々に呼ばれるので、ゲーム状態を変えない。
- `PyResult` と `PyMiscast` はマルチプレイの全マシンで実行される。乱数は `CyGame().getSorenRandNum(iNum, "reason")` を使う。
- `PyResult` で術者を消すときは、遅延の kill（`pCaster.kill(True, -1)`）を使う。
- Python の効果は説明文に出ない。`Help` に書く。

`CvSpellInterface.py` の共通関数:

| 関数 | 使う場所 | 意味 |
|---|---|---|
| `reqNotHasPromotion(pCaster, szPromotion)` | `PyRequirement` | 術者がその昇進を持たない。 |
| `reqInWarEnemyCity(pCaster)` | `PyRequirement` | 術者が、チームの戦争相手の都市にいて、和平できる（属国でなく、志向で和平が禁じられていない）。 |
| `spellAddPromotion(pCaster, szPromotion)` | `PyResult` | 術者にその昇進を与える。 |
| `spellGainGold(pCaster, iGold)` | `PyResult` | 持ち主に資金を与える。 |
| `spellDamageCaster(pCaster, iDamage)` | `PyResult`、`PyMiscast` | 術者にダメージを与える。 |
| `spellForcePeaceWithCityOwner(pCaster)` | `PyResult` | 術者のチームと、今いる都市の持ち主を和平させ、術者を消す。 |

`CvHookUtils.py` の共通関数（`gainGold`・`createUnits`・`addPromotion` など）も使える。

Python から呪文を使う: `gc.getNumSpellInfos()`、`gc.getSpellInfo(i)`、`CyUnit.canCast`、`cast`（`canCast` の判定を通さない）、`isHasCasted`、`setHasCasted`、`getDuration`、`setDuration`、`changeDuration`、`getDelayedSpell`、`CyPlayer.getSummonDuration`、`CyGameTextMgr.getSpellHelp(iSpell, bCivilopediaText)`。

## AI

| タグ | 値 | 意味 |
|---|---|---|
| `bAllowAI` | 真偽 | AI（蛮族を含む）がこの呪文を使ってよい。既定 0。 |
| `iAIWeight` | 整数 | AI の評価値に足す値。 |

AI は、ユニットごとに、評価値が最大で 0 より大きい呪文を 1 つ、自分のターンの初めと終わりに実行する。呪文を使うために移動はしない。宗教・実行済みの印の取り消し・遅延・世界呪文・`PyResult` は評価しないので、そういう呪文は `iAIWeight` で値を付ける。評価値:
- 召喚: 召喚するユニットの戦闘力 × 100 × 体数。ユニットの移動力の範囲に見えている敵がいるときだけ。
- 昇進: AI の昇進の評価（敵が得る昇進は損として数える）。
- ダメージ: 敵 1 体につき ダメージ × 10、自チーム 1 体につき ダメージ × -20。
- 移動不能: 動ける敵 1 体につき ターン数 × 20（自チームは -20）。
- 変身: 新旧のユニットの評価の差。
- 建物: AI の建物の評価。
- 地形の特徴・施設: 10。人口: 1 につき 50。資金: 消費は 1 につき -4、得るなら +4。
- 術者が消える: 「レベル × ユニットの評価」を引く。
- 失敗率の分だけ評価を下げる。

## 説明文

ボタンのマウスオーバーとペディアの説明は、タグから作られる。順序は、世界呪文、条件、効果、`Help`、場所の条件、費用・遅延・失敗率・術者が消えること。テキストキーは、FFH2 にあるものは同じ名前（`TXT_KEY_SPELL_...`）。

呪文のペディアのページには、ボタン、必要条件（ユニット・建物などへのリンク付き）、効果、特殊能力（マウスオーバーと同じ文）、歴史（`Civilopedia`）が出る。

## FFH2 との違い

- AI は呪文を使うために移動しない。FFH2 の自動化のタグはない。
- `iCreateUnitNum` は、省略すると 1。
- 交戦中でない他チームのユニットには、呪文は効かない（`bImmuneNeutral`・`bCausesWar` はない）。
- ダメージは、防御力・レベル・都市の防御・ダメージの種類では軽減されない。
- `iImmobileTurns` は対象の持ち主のターンで数える。
- `CreateBuildingType` と `iChangePopulation` は、自分の都市だけで使える。`CreateImprovementType` は、他チームの領土では使えない。
- 消えない召喚の数は、昇進と宗教でなく、術者になれるユニットの数で制限される。
- 遅延する呪文の失敗の判定は 1 回。
- ゲームオプション「世界呪文なし」はない。
