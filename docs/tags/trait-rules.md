# 志向のタグ（ルール）

社会制度・技術・陳腐化・固有ユニット・緊急生産・ランダムイベント。Python フックと `ConditionalFreeTraits` は `trait-hooks.md`、外交は `trait-diplomacy.md`。

## `TraitInfo/iReligionSpreadChange`・`iCorporationSpreadChange`

- ファイル: `CIV4TraitInfos.xml`
- そのプレイヤーの宣教師の布教（`CvUnit::spread`）と幹部の企業の進出（`CvUnit::spreadCorporation`）の成功率（%）に足す。
- 本体の成功率（ユニットの `ReligionSpreads`・`CorporationSpreads`、他チームの都市なら半分、都市の宗教・企業が少ないほど上がる）を計算した後に足すので、100 なら必ず成功する。
- 志向の合計。
- 企業の進出の費用は本体どおり。
- 都市から自然に広まる宗教の伝播（`CvCity::doReligion`）は対象外。
- 成功率は画面に出ない（本体と同じ）。
- 説明文: 100 以上は `TXT_KEY_TRAIT_RELIGION_SPREAD_ALWAYS` / `TXT_KEY_TRAIT_CORPORATION_SPREAD_ALWAYS`、それ以外は `_CHANGE`

## `TraitInfo/bNoCorporationCompetition`

- ファイル: `CIV4TraitInfos.xml`（`iCorporationSpreadChange` の次）
- 2026-12-28。ヴェネツィアの「リアルト」のために作った。BtS では、前提の資源を 1 つでも共有する企業は競合し、同じ都市に共存できない（あとから来た企業が前の企業を追い出す。本社のある都市には、競合する企業は入れず、本社も建てられない）。
- 志向を持つプレイヤーの都市では、企業が競合しない。同じ都市に何社でも共存でき、本社も同じ都市に集められる。同じ資源を、それぞれの企業が満額で数える。
- 決めるのは**都市の持ち主**。ほかの文明の重役が進出してくるときも同じ。志向を持つプレイヤーが他国の都市に進出するときは、BtS どおり競合する。
- 競合する企業がある都市に進出するときの費用の割り増し（`iSpreadFactor`）も、この都市では掛からない。企業の維持費は、BtS どおり 1 社ごとに掛かる。
- 判定は企業が都市に入るとき・本社を建てるときだけ。都市の持ち主が変わる（征服・取引・独立）とき（`setHasCorporation` の `bKeepCompeting`）や志向を失ったときは、共存している企業はそのまま残る。そのあと競合する企業が新しく入ると、BtS どおり追い出される。`bKeepCompeting` がないと、本社が 2 つある都市を征服しただけで `CvGame::replaceCorporation` が働き、片方の企業が世界中で置き換わる。
- `CvCity::isCompetingCorporation`（`CvCityTags.cpp`）。都市のわからない `CvGame::isCompetingCorporation` は BtS のまま。
- AI: 本社の建設（`CvCityAI` の建物の評価）は、競合する自分の企業があっても控えない。重役の生産（`AI_executiveValue`）は、競合する企業の都市を「進出済み」に数えない。
- 企業のペディアの「競合相手は」の行は、世界の規則なので変わらない。
- セーブは変わらない（その都度、志向を見る）。説明文 `TXT_KEY_TRAIT_NO_CORPORATION_COMPETITION`。Python は `CvTraitInfo.isNoCorporationCompetition()`
- 検証: `TRAIT_TEST_BUILDING_COSTS`

## `TraitInfo/NoAnarchyCivics`

- ファイル: `CIV4TraitInfos.xml`
- `<CivicType>` を何個でも書ける。
- その志向を持つプレイヤーは、書いた社会制度に変えても無政府状態にならない（2026-11-29、リンカーンの奴隷解放用）。
- `CvPlayer::getCivicAnarchyLength` で、書いた社会制度の `iAnarchyLength` を足さず、区分の変更も数えない（`BASE_CIVIC_ANARCHY_LENGTH` と都市数の分）。
- 同時にほかの社会制度も変えたときは、その分だけ無政府状態になる。区分の判定は `CvPlayer::isNoAnarchyCivicOptionChange`（その区分で新しく採用する社会制度がすべてこのタグのものなら変更として数えない。追加の枠の社会制度をやめるだけの変更は数える）。
- 社会制度の画面の無政府期間の表示と、AI の社会制度の変更の判断も同じ関数を使うので、そのまま反映される。
- 説明文: 志向に `TXT_KEY_TRAIT_NO_ANARCHY_CIVICS`（「無政府状態にならずに変更できる社会制度: 奴隷解放」）、社会制度に `TXT_KEY_CIVIC_NO_ANARCHY_TRAITS`（ペディアではすべての志向、ゲーム中は自分の志向だけ。`NoTechCivics` と同じ）。
- 社会制度は志向より後に読み込まれるので `readPass3()` で番号に変える。
- Python は `CvTraitInfo.isNoAnarchyCivic(i)`、`CyPlayer.isNoAnarchyCivic(eCivic)`。

## `TraitInfo/CivicOptionExtraSlots`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-22。
- `<CivicOptionExtraSlot>` に `CivicOptionType` と `iExtraSlots` を何個でも書ける。
- その分類の社会制度を同時に `1 + iExtraSlots` 個採用できる（複数の志向は合計。上限は `MAX_CIVIC_SLOTS` = 3。`CvPlayer::getNumCivicSlots`）。
- 書いていない分類は 1 個のまま。
- **仕組み**: `CvPlayer::m_paeCivics` を「分類 × 枠」の配列にした（添字は `iSlot * 分類の数 + 分類`。先頭の分類の数ぶんが枠 0 = BtS の `getCivics`。空の枠は `NO_CIVIC`）。
- `revolution`・`canRevolution`・`getCivicAnarchyLength`・`getCivicUpkeep` の配列も同じ長さ（`CvPlayer::getNumCivicEntries()`）。
- `isCivic` と、社会制度の値を直接合計していた箇所（兵科の経験値・生産・アップグレード割引・領土外アップグレード、内訳の説明文、財務の維持費、外交画面のアイコン）はすべての枠を見る。
- **ルール**: 同じ制度を 2 枠に入れられない。
- 2 つ目以降の枠は空でもよい（ゲームの途中で志向を得た直後は空）。
- 維持費は採用している制度ごと。
- 無政府は分類の制度の組が変わったら「1 分類の変更」（枠の入れ替えだけなら変更なし）で、まだ採用していない制度ごとにその制度の `iAnarchyLength` を足す。
- 決議でその分類が強制されている間は枠 0 だけ（ほかの枠は空にする）。
- 志向を失ったら、なくなった枠の制度を無政府なしで外す（`verifyCivicSlots`。`setCivicSlot` や `revolution` の途中では待ち、最後にまとめて外す。政治の制度を変えて `PrereqCivic` の志向を失うと、同じ革命で選んだ枠も外れる）。
- 外交の「制度を変えよ」・技術を得たときのポップアップ・AI・諜報・Python の `setCivics` は、制度をすでにどこかの枠で採用していなければ枠 0 に入れる（2 枠目にある制度を `setCivics` で指定すると、外さずに枠 0 へ移し、枠 0 の制度を外す）。
- AI は 2 つ目以降の枠を使わない。
- **画面**（`CvCivicsScreen.py`）: 枠が 2 以上の分類は見出しに「(2)」と出て、クリックで追加・外す（最後の 1 つは外せない。いっぱいなら最後の枠と入れ替え）。
- カーソルを乗せると、クリックした場合の無政府・維持費が出る。
- Python: `CyPlayer.getNumCivicSlots(分類)`・`getCivicSlot(分類, 枠)`・`getMaxCivicSlots()`。
- `getCivicAnarchyLength`・`getCivicUpkeep`・`sendUpdateCivics` には全枠のリストを渡す（分類の数だけのリストなら、ほかの枠は今のまま）。
- セーブ: `CvPlayer` の `uiFlag` 16（古いセーブは 2 つ目以降の枠が空）。
- 説明文 `TXT_KEY_TRAIT_CIVIC_OPTION_EXTRA_SLOTS`

## `TraitInfo/PeaceAnger`

- ファイル: `CIV4TraitInfos.xml`
- `<PeaceAnger>` に `iPerTurn`（必須）、`iDecayPerTurn`（省略可）、`iMax`（必須）を書く。
- 2026-11-21 に親タグにまとめた。
- 平和だと都市が不満になる（厭戦感情の逆）。
- 文明（マイナー文明を除く）と戦争していないターンに `iPerTurn` 増え、戦争中のターンに `iDecayPerTurn` 減る。
- 上限が `iMax`（0 なら効果なし）。
- 単位は社会制度の `iCivicPercentAnger` と同じ人口の 0.1%（50 で 5%）。
- 蛮族との戦争は数えない。
- 増減はゲーム速度の `iGrowthPercent` で割る（マラソンは 3 分の 1）。
- 厭戦感情の修正は受けない。
- 複数の志向の値は足す。
- 値はプレイヤーごとに `CvPlayer::doPeaceAnger()` で毎ターン更新し、セーブに入る（`CvPlayer` の `uiFlag` 6）。
- Python は `getPeaceAngerPercentAnger()`。
- 説明文は `TXT_KEY_TRAIT_PEACE_ANGER`、都市の怒りの内訳は `TXT_KEY_ANGER_PEACE`

## `TraitInfo/UniqueUnits`、`UniqueBuildings`

- ファイル: `CIV4TraitInfos.xml`
- 志向の固有ユニット・固有建造物。
- `<UniqueUnit><UnitClassType>…</UnitClassType><UnitType>…</UnitType></UniqueUnit>` の形で、文明の XML と同じくユニットクラス（建物クラス）ごとに書く。
- ユニットはそのクラスのものであること（違うと起動時にエラー）。
- **文明の固有より志向が優先**で、複数の志向が同じクラスを持つと XML の順で先のもの。
- 偉人と大将軍も固有にできる。
- 解決は `CvPlayer::getCivilizationUnit`・`getCivilizationBuilding` で、プレイヤーが分かる処理はすべてこれを通す（Python も `CyPlayer` の同名の関数。文明のペディアなど文明単位の表示は文明の XML のまま）。
- ゲーム中に志向を得ると、それ以降の生産が固有のものに変わる。
- すでにあるユニットと建物はそのまま残り、生産キューの元のものは続けられなくなる。
- BtS の大将軍の生成は全ユニットから `iLeaderExperience` などを持つものをランダムに選ぶだけだったので、そのプレイヤーのユニットに変換するよう直した（文明の固有の大将軍もこれで動く）。
- 説明文は `TXT_KEY_TRAIT_UNIQUE_UNIT`・`TXT_KEY_TRAIT_UNIQUE_BUILDING`。
- ユニットと建物の説明には `TXT_KEY_UNIQUE_UNIT`・`TXT_KEY_UNIQUE_BUILDING` で志向名を出す。
- Mod に入れていない BtS の Python（`CvAdvisorUtils`・`CvRandomEventInterface`・`CvTechSplashScreen`）と、捕獲したユニット（`getCaptureUnitType`）は文明の XML のまま

## `TraitInfo/KnownTechCost`

- ファイル: `CIV4TraitInfos.xml`
- `<KnownTechCost>` に `iModifier`・`iLimit`・`iUnknownModifier` を書く（どれも省略可。2026-12-13 に `iModifier` を必須から省略可にした）。
- 2026-11-21 に親タグにまとめた。
- 研究費 %。
- その技術を持つ、出会ったことのある他のチーム（生きている、マイナー文明と蛮族を除く）1 つにつき `iModifier`（-10 なら -10%）。
- 合計は `iLimit`（-75 なら -75% まで）で止める。
- `iLimit` 0 は上限なし（研究費は最低 1）。
- チームの研究費（`CvTeam::getResearchCost`）に掛ける。
- `iUnknownModifier`（2026-12-13。ケネディの「ニューフロンティア」用）: 出会ったことのある他のチーム（数え方は `iModifier` と同じ）が 1 つもその技術を持っていないときの研究費 %（-15 なら -15%）。`iModifier` とは別の値で、持っているチームが 1 つでもあれば `iModifier` の計算になる。
  - まだ誰とも出会っていなければ、すべての技術に効く。
  - 出会っていない文明が持っていても効く（知らない文明の技術は分からないため）。宗主国・属国は別のチームなので数える。チームメイトは自分のチームなので数えない。
  - プラスの値（研究費が上がる）も書ける。
- チームのメンバーのうち、いちばん小さい値（大きい割引）を使う（`CvTeam::getKnownTechCostModifier`）。どのメンバーもプラスなら、その中でいちばん小さいプラスを使う（2026-12-13 から。それまではプラスの値が効かなかった）。
- 合計は `CvPlayer::sumTraitValues`（志向ごとの値を足す）。
- BtS の「技術を知っている国の数による研究速度」（研究力に足す）とは別に効く。
- 説明文は `TXT_KEY_TRAIT_KNOWN_TECH_COST_LIMIT` / `TXT_KEY_TRAIT_KNOWN_TECH_COST`、`iUnknownModifier` は `TXT_KEY_TRAIT_UNKNOWN_TECH_COST`
- AI: 研究費として効くので、そのまま使う。
- Python: `CvTraitInfo.getKnownTechCostUnknownModifier()`、`CyPlayer.getKnownTechCostUnknownModifier()`

## `TraitInfo/TechShare`（`iTeams`・`AttitudeThreshold`・`iMaxPerTurn`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-25（ゲーム内は未確認）。出会った文明（チーム）のうち `iTeams`（ノードを書いて省略すると 1）個が持つ技術を、自動で得る。BtS のプロジェクト「インターネット」の `iTechShare` を志向に付けたもの。はじめは 1 つのタグ `iTechShare` だったが、同じ日にノードに変えた。コードは `CvTeamTags.cpp`。使う指導者（`civ-design`）: プトレマイオス3世（2・`ATTITUDE_FRIENDLY`・1）。
- `AttitudeThreshold`（例: `ATTITUDE_PLEASED`）: 持ち主への態度がこれ以上の AI の指導者がいる文明だけを数える。人間は、相手をどう思っているかをゲームが知らないので数えない。自発的な属国は、いつも「親しみを感じている」（`ATTITUDE_FRIENDLY`）になる。省略すると、態度を見ず、人間も数える。
- `iMaxPerTurn`: 1 ターンに得る技術の数の上限。0（省略時）は制限なし。
- 2 つの動き:
  - どちらも書かないとき: インターネットと同じ（`CvTeam::updateTechShare`・`getTraitTechShare`）。だれかが技術を得たとき、新しい文明に出会ったとき、志向を得たときに、その場で得る。複数の志向・チームの中のプレイヤー・インターネットの間では、いちばん小さい数を使う。
  - どちらかを書いたとき（`isTechShareTurn`）: チームのターンの始めに調べる（`CvTeam::doTraitTechShare`）。研究費の安い技術から得る。志向ごとに別々に数える。態度は変わりやすいので、その場では調べない。
- 前提技術は要らない。`DisableTraits` などで持てない技術は飛ばす。
- 最初に見つけた文明への特典（無料技術・偉人）は、もうほかの文明が持っている技術なので起きない。
- 態度は、技術を贈っても最大 +4（`AI_getTradeAttitude`）なので、配るだけでは「親しみを感じている」（10 以上）に届きにくい。
- AI: そのまま効く。
- 説明文: 態度を書かなければ `TXT_KEY_PROJECT_TECH_SHARE`（インターネットと同じ文）、書けば `TXT_KEY_TRAIT_TECH_SHARE_ATTITUDE`。上限は `TXT_KEY_TRAIT_TECH_SHARE_LIMIT`。得たときのメッセージは `TXT_KEY_MISC_TECH_SHARE`（ターンの始めに得るときだけ）
- Python: `CvTraitInfo.getTechShare()`（`iTeams`）・`getTechShareAttitude()`・`getTechShareMaxPerTurn()`
- セーブに足したものはない。
- 検証: `TRAIT_TEST_TECH_SHARE`・`TRAIT_TEST_TECH_SHARE_FRIENDS`

## `TraitInfo/IgnoreTechPrereqs`

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-13（フリードリヒ2世の「世界の驚異」のため）。
- `<IgnoreTechPrereqs>` に `iEras`（時代の数）と `Techs`（`<TechType>` の一覧。2026-12-23、ヒッタイトの「鉄の秘密」のため）を書く。どちらも省略できる。
- `Techs` の技術は、時代に関係なく前提なしで研究でき、取引や譲渡でも受け取れる。以下は `iEras` の説明。
- 技術の時代が、プレイヤーの今の時代（`CvPlayer::getCurrentEra`。持っている技術のいちばん新しい時代）から `iEras` 先の時代まででなら、前提技術（AND・OR とも）を持っていなくても研究できる（`CvPlayer::canIgnoreTechPrereqs`）。1 なら今の時代と次の時代の技術。
  - 時代のはしご: 次の時代の技術を 1 つ得ると今の時代が上がり、さらに先の時代まで届く。
  - 研究費は変わらない。
- 効く場面: 研究（`CvPlayer::canResearch`）、無料の技術（オラクル・自由主義などの選択の一覧）、偉人の技術発見（`getDiscoveryTech`）、スパイの技術を盗む、イベントの技術。
- 効かない場面: 技術の取引（`canResearch` の `bTrade`。受け取る側の前提が要る。`Techs` の技術は受け取れる）、部族集落の技術（`isTechPrereqsKnown` も見る。`Techs` も効かない）。
- 研究の予約（`CvPlayer::pushResearch`）と道筋の長さ（`findPathLength`。AI の技術の評価）は、前提を飛ばせる技術の前提を入れない。
- `canResearch` は exe から呼ばれる（DllExport）ので引数を変えず、前提の判定を `CvPlayer::isTechPrereqsKnown(eTech, bTrade)` に分けた。
- 合計は `CvPlayer::sumTraitValues`。
- 説明文 `TXT_KEY_TRAIT_IGNORE_TECH_PREREQS`、`Techs` は `TXT_KEY_TRAIT_IGNORE_TECH_PREREQS_TECHS`。
- AI: `canResearch` と `findPathLength` を使うので、そのまま使う。
- Python: `CvTraitInfo.getIgnoreTechPrereqEras()`・`isIgnoreTechPrereq(eTech)`（`Techs`）、`CyPlayer.getIgnoreTechPrereqEras()`・`canIgnoreTechPrereqs(eTech)`・`isTechPrereqsKnown(eTech, bTrade)`

## `TraitInfo/RivalTechCosts`

- ファイル: `CIV4TraitInfos.xml`（`IgnoreTechPrereqs` の次）
- 2026-12-23（ヒッタイトの「鉄の秘密」のため）。技術の秘密。
- `<RivalTechCost>`（`TechType` + `iModifier`）を何個でも。
- 志向の持ち主がその技術を持っていない間、ほかのチームの、その技術の研究費が `iModifier`% 変わる（`CvTeam::getRivalTechCostModifier`、`CvTeam::getResearchCost`）。
- 持ち主と出会っていない文明にも効く。持ち主と同じチームには効かない。
- 持ち主がその技術を得るか、滅びると終わる。毎回計算するので、セーブするものはない。
- 持ち主が何人かいれば、まだ持っていない持ち主がいる間は続く。いちばん大きい値だけが効く（足さない）。
- 小国・蛮族・観戦モードの人間は、持ち主として数えない。
- 研究費を見るものすべてに効く（取引での技術の価値、技術を盗む諜報任務の費用、イベント）。
- AI: 研究費が高く見えるので、自然に後回しにする。特別なコードはない。
- 説明文: 志向は `TXT_KEY_TRAIT_RIVAL_TECH_COST`。技術の説明に `TXT_KEY_TECH_RIVAL_COST`（「研究費 +100%（ヒッタイトがこの技術を得るまで）」。出会っていなければ「未知の文明」。`CvGameTextMgr::parseRivalTechCostHelp`）
- Python: `CvTraitInfo.getRivalTechCostModifier(eTech)`。割り増しの入った研究費は `CyTeam.getResearchCost(eTech)`
- 検証: `TRAIT_TEST_TECH_SECRET`

## `TraitInfo/GoldenAge/iAnarchyPercent`

- ファイル: `CIV4TraitInfos.xml`
- 社会制度・宗教の変更による無政府期間が終わると、その無政府期間のターン数のこの % の黄金期になる（`CvPlayer::changeAnarchyTurns` で無政府が終わったとき）。
- ゲームの速度は BtS の黄金期と同じ比率で効かせる: 無政府のターン数を速度の `iAnarchyPercent` で割って通常の速度に直し、`iGoldenAgePercent` を掛ける（エピックは無政府 150%・黄金期 125%、クイックは 67%・80%）。
- 黄金期の期間 % `getGoldenAgeModifier` もかかる。
- 1/100 ターンの精度で計算して最後に四捨五入、最低 1 ターン。
- マップサイズ・都市数・開始時代は無政府の長さを通して効く（志向独自の補正はない）。
- 数えるのは実際に無政府で過ごしたターン数で、社会制度・宗教の変更で足された無政府のターン数まで（スパイの任務による無政府は数えない）。
- 無政府にならなければ黄金期もない（宗教志向やキリスト像では起きない）。
- 数えている値は `CvPlayer` のセーブ（`uiFlag=9`）に入る。
- フランスの「革命」の案

## `TraitInfo/iTechCostModifier`、`iAttitudeChange`

- ファイル: `CIV4TraitInfos.xml`
- RFC の固有能力から。
- `iTechCostModifier`: 技術の研究コスト %（`CvTeam::getResearchCost` の最後。チームの生きているメンバーの値の平均。RFC のマヤ「中世の終わりまで -40%」は `ConditionalFreeTraits` の `EraMax` と組み合わせる）。
- `iAttitudeChange`: ほかのプレイヤー（AI）からこのプレイヤーへの態度 +N（`CvPlayerAI::AI_getAttitudeVal`。外交画面の態度の内訳に「志向による印象」の行。RFC のフランス）

## `TraitInfo/iMaxNationalWondersPerCity`、`iMaxNationalWondersPerCityForOCC`

- ファイル: `CIV4TraitInfos.xml`
- 1 都市に建設できる国家遺産の数の上限。
- GlobalDefines の `MAX_NATIONAL_WONDERS_PER_CITY`（通常 2）・`MAX_NATIONAL_WONDERS_PER_CITY_FOR_OCC`（1 つの都市でチャレンジの人間のプレイヤー。通常 5）を、その志向を持つプレイヤーについて**置き換える**（緩める値だけでなく、define より小さい値も効く）。
- `-1` で無制限、`0`（省略時）は指定なしで define のまま。
- 複数の志向が値を持つときは最も緩いもの（`-1` が最優先、ほかは最大値）。
- `CvPlayer::getMaxNationalWondersPerCity` にまとめ、`CvCity::isNationalWondersMaxed` と建物の説明文（上限に達したときの警告）がこれを使う。
- ゲーム中に志向が変われば即座に反映される（数えるだけで状態を持たない）。
- 上限を下げても建設済みの国家遺産は消えない。
- Python: `CyPlayer.getMaxNationalWondersPerCity()`

## `TraitInfo/NoObsolescence`（`bAllBuildings`・`BuildingClasses`・`SpecialBuildings`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-23 に `<NoObsolescence>` の子に移し、名前を `bIgnoreBuildingObsolescence`・`NoObsoleteBuildingClasses`・`NoObsoleteSpecialBuildings` から変えた（getter と Python の名前は元のまま）。
- その志向を持つプレイヤーの都市では、建物が陳腐化しない。
- `bAllBuildings` はすべての建物、`BuildingClasses`（`<BuildingClassType>` を何個でも。固有建物にも効く）と `SpecialBuildings`（`<SpecialBuildingType>` を何個でも。僧院は宗教ごとに建物クラスが違うので `SPECIALBUILDING_MONASTERY` で書く）は書いたものだけ。
- 建物自身の `ObsoleteTech` と特殊建物の `ObsoleteTech` の**両方**を無視する。
- BtS の陳腐化はチーム単位（`CvTeam::isObsoleteBuilding`）なので、プレイヤー単位の `CvPlayer::isObsoleteBuilding()`（チームとして陳腐化していて、志向で無視していない）を作り、都市の効果（`CvCity::processBuilding`・`getNumActiveBuilding`・`hasActiveWorldWonder`）、建設の可否（`CvPlayer::canConstruct`。陳腐化しないので技術の後も建てられる）、陳腐化した瞬間に効果を外す処理（`CvTeam::changeObsoleteBuildingCount`。志向を持つプレイヤーの都市は外さない）、チームの合流（`CvTeam::addTeam`）、商業・産出の内訳の表示をこれに置き換えた。
- 同じチームでも、志向を持つメンバーの都市だけ効き続ける。
- 説明文: 志向は `TXT_KEY_TRAIT_IGNORE_BUILDING_OBSOLESCENCE`（「建物が陳腐化しない」）か `TXT_KEY_TRAIT_NO_OBSOLETE_BUILDINGS`（「陳腐化しない: 城, 大図書館, 僧院」。建物はその文明の建物で、リンク付き）。
- ゲーム中は、志向で無視する建物について、建物の「○○によって陳腐化」と技術の「○○を陳腐化させる」を出さない（ペディアでは常に出す）。
- 資源（`TechObsolete`。BtS のデータでは未使用）とイベント（`ObsoleteTechs`）は対象外。
- 建物クラスは志向より後に読み込まれるので、`readPass3()` で番号に変える（このため `CvTraitInfo::readPass3()` を呼ぶ位置を建物クラスの読み込みの後に移した）。
- そのつど判定するのでセーブデータは変わらないが、**既存のセーブで志向を与えると、すでに陳腐化して外された効果は戻らず、その建物が壊されると値がずれる**ので、確認は新しいゲームで行う。
- 志向をゲームの途中で付け外しできるようにするときは、陳腐化した建物の効果の足し引きが必要

## `TraitInfo/NoObsolescence`（`bAllBonuses`・`Bonuses`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-23 に `<NoObsolescence>` の子に移し、名前を `bIgnoreBonusObsolescence`・`NoObsoleteBonuses` から変えた（getter と Python の名前は元のまま）。
- 資源の陳腐化を防ぐ（上の項目の `bAllBuildings`・`BuildingClasses` の資源版）。
- `bAllBonuses` はすべての資源、`Bonuses`（`BonusType` を何個でも）は書いた資源。
- BtS で陳腐化する資源は毛皮（プラスチック）、象牙（工業主義）、鯨（内燃機関）。
- 資源の陳腐化はチーム単位（`CvTeam::isBonusObsolete`）なので、チームの生きているプレイヤーの誰かが志向を持てば、チーム全体でその資源が陳腐化しない（`isBonusObsolescenceIgnored`）。
- ゲームの途中で志向を得た・失ったときは、そのチームのタイルの資源を数え直す（`CvPlayer::updateTraitBonusPlots`）。
- 取引は本体どおり、受け取る側で陳腐化していれば取引できない。
- 資源は志向より後に読み込まれるので、リストは `readPass3()` で番号に変える。
- 説明文 `TXT_KEY_TRAIT_IGNORE_BONUS_OBSOLESCENCE` / `TXT_KEY_TRAIT_NO_OBSOLETE_BONUSES`

## `TraitInfo/Hurrys`

- ファイル: `CIV4TraitInfos.xml`
- 緊急生産の解禁と補正（2026-11-19 に `WonderHurrys`・`bIgnoreWonderHurryCostModifier`・`UnitHurrys`・`HurryUnitExperiences` をまとめて作り直した）。
- `<Hurry>` を何個でも書ける。
- 各項目は `HurryType` と、省略可の対象の絞り込み `bUnitsOnly`（ユニット）・`bBuildingsOnly`（建造物すべて）・`bWondersOnly`（世界遺産・チーム遺産・国家遺産）・`bWorldWondersOnly`・`bNationalWondersOnly`（どれもなければユニットと建造物すべて、複数あればそのどれか）、`iCostModifier`（その緊急生産の費用 %）、`bIgnoreCostModifier`（遺産などの追加の費用 `iHurryCostModifier` を無視。割引はそのまま）、`iExperience`（その方法で緊急生産したユニットの経験値。ユニット以外では何もしない。エラーも出さない）。
- 対象の項目があれば、その緊急生産を社会制度なしで使える（`CvPlayer::isTraitHurry`。`CvCity::canHurry` / `canHurryUnit` / `canHurryBuilding`、緊急生産のボタンの説明で必要な社会制度を出さない）。
- 費用・追加費用の無視・経験値は、社会制度で解禁された緊急生産にも効く（`CvPlayer::getTraitHurryCostModifier` / `isTraitHurryIgnoreCostModifier` / `getTraitHurryExperience`）。
- 費用は `CvCity::getHurryCostModifier` に緊急生産の種類を渡して掛ける（`hurryGold` / `hurryPopulation` / `hurryProduction` も同じ種類で計算するので、人口による緊急生産でも完成までの生産になる。AI の見積もりの一部は種類を渡さない）。
- 経験値は、緊急生産した都市で次に完成した同じユニットに付く（`CvCity` の `m_eHurriedUnit`・`m_eHurriedUnitHurry`、セーブの `uiFlag=6`）。
- 緊急生産の種類は志向より後に読み込まれるので `readPass3()` で番号に変える。
- 説明文 `TXT_KEY_TRAIT_HURRY`（「社会制度なしで資金による緊急生産ができる（ユニット）：費用-25%、緊急生産したユニットの経験値+3」。対象は `TXT_KEY_TRAIT_HURRY_TARGET_*`、補正は `TXT_KEY_TRAIT_HURRY_COST` / `_IGNORE_COST` / `_EXPERIENCE`）。
- Python は `CvTraitInfo.getNumHurrys()` / `getHurryType(i)` / `getHurryCostModifier(i)` / `getHurryExperience(i)`、`CyPlayer.isTraitHurry(eHurry, eUnit, eBuilding)` / `getTraitHurryCostModifier(eHurry, eUnit, eBuilding)` / `getTraitHurryExperience(eHurry, eUnit)`

## `TraitInfo/FoodProduction`（`CivicInfo` にも同名タグ）

- ファイル: `CIV4TraitInfos.xml`・`CIV4CivicInfos.xml`
- 2026-12-24。クメールの指導者の「余剰食料による造営」のために、BtS の社会制度の `bMilitaryFoodProduction`（余った食料を軍事ユニットの生産に回す）を、ほかの生産にも広げたもの。
- 中に書くフラグ（どれも真偽、既定 0。いくつ書いてもよく、どれかに当てはまればよい）: `bUnits`（すべてのユニット）・`bBuildings`（すべての建造物。遺産も入る）・`bWorldWonders`（世界遺産）・`bNationalWonders`（国家遺産）・`bProjects`（プロジェクト）。軍事ユニットだけなら `bMilitaryFoodProduction`（`docs/tags/trait-military.md`）。
- フラグの名前は、わざと `Hurrys` の `bUnitsOnly` などと違えてある。`Hurry` はフラグがなければすべてが対象で、フラグは対象を絞る（だから `Only`）。`FoodProduction` はフラグがなければ何も対象にならず、フラグは対象を足す。
- 効き方は、開拓者・労働者（ユニットの `bFood`）と同じ BtS の仕組み:
  - 作っている間、余った食料 1 つが生産力 1 になる。食料の分に生産の % は掛からない（`CvCity::getProductionDifference`）。
  - その間、都市は成長しない（`foodDifference` は 0 以下になる）。貯めた食料は減らない。食料が足りなければ、いつもどおり飢える。
  - 市民の自動の割り当ては、食料も生産力とみなす。作るものが変わると割り当て直す。
  - 都市画面の「食料 + 生産力」の表示と、生産の内訳の食料の行も BtS のまま出る。
- 判定は `CvCity::isFoodProduction()`（先頭の注文）と、`isFoodProduction(BuildingTypes)`・`isFoodProduction(ProjectTypes)`。`CvPlayer::isFoodProductionUnits()`・`isFoodProductionBuilding()`・`isFoodProductionProjects()` が、持っている志向と採用中の社会制度をそのつど見る。何も保存しないので、志向を得る・失う、社会制度を変えるとすぐに切り替わる。
- 完成までのターン数（`getProductionTurnsLeft`）にも食料が入るので、一覧の表示と AI の見積もりが短くなる。
- `bUnits` と `bBuildings` を付けた文明は、都市がほとんど成長しなくなる（何かを作っている間は育たない）。`bWorldWonders` などに絞るか、短い間だけの社会制度に付けるとよい。
- 「一度に複数の生産」のオプション（`GAMEOPTION_MULTIPLE_PRODUCTION`）では、食料を使うものは、その前に完成したものも食料を使っていたときだけ、同じターンに続けて作る。
- AI:
  - 人口 4 未満で、まだ育つ都市（食料・幸福・健康・良いタイルに余裕がある）は、食料を使う建造物とプロジェクトを選ばず、先に育つ（`CvCityAI::AI_isGrowBeforeFoodProduction`。`AI_bestBuildingThreshold`・`AI_bestProject`）。
  - BtS の「育てたい小さい都市では、食料を使うユニットを選ばない」（`AI_bestUnitAI` の `bGrowMore`）は、`bFood` のユニットだけに変えた。志向や社会制度のせいで食料を使うユニットまで避けると、小さい都市が守備のユニットを作らなくなるため。`bMilitaryFoodProduction` の軍事ユニットも同じ。
  - その代わり、志向や社会制度のせいで食料を使うユニットは、人口 4 未満でまだ育つ都市が、平和で（戦争の計画もなく）、守備のユニットがいて、近くに危険がなく、ほかに建てる建造物があるときだけ、後回しにする（`CvCityAI::AI_isGrowBeforeFoodUnits`。日本の石高制のために追加）。
  - AI は、社会制度のこのタグを価値に数えない（BtS の `bMilitaryFoodProduction` も 0）。要るなら `iAIWeight` で足す。
- 説明文 `TXT_KEY_FOOD_PRODUCTION`（「余った食料も世界遺産の生産力になる（その間、都市は成長しない）」。対象の名前は `TXT_KEY_TRAIT_HURRY_TARGET_*` と `TXT_KEY_FOOD_PRODUCTION_PROJECTS`）。
- キャッシュの形式: `CvCivicInfo` `uiFlag=14`。
- Python: `CvTraitInfo`・`CvCivicInfo` の `isFoodProductionUnits()`・`isFoodProductionBuildings()`・`isFoodProductionWorldWonders()`・`isFoodProductionNationalWonders()`・`isFoodProductionProjects()`、`CyCity.isBuildingFoodProduction(iBuilding)`・`isProjectFoodProduction(iProject)`（ユニットは BtS の `isUnitFoodProduction(iUnit)`、今の生産は `isFoodProduction()`）

## `TraitInfo/NoTechProcesses`

- ファイル: `CIV4TraitInfos.xml`
- 生産の種類（`ProcessType`。富・研究・文化）を何個でも書ける。
- その生産の `TechPrereq` なしで都市が選べる（`CvPlayer::canMaintain`）。
- アルファベットなしで研究、通貨なしで富。
- 志向を失うと、次に都市が生産を続けられるか確かめたときに外れる（BtS の判定）。
- 生産の種類は `readPass3()` より後に読み込まれるので、`CvTraitInfo::readPass4()` で番号に変える。
- 説明文 `TXT_KEY_TRAIT_NO_TECH_PROCESSES`（「技術なしで選べる生産: 富, 研究」）。
- Python は `CyPlayer.isNoTechProcess(eProcess)`、`CvTraitInfo.isNoTechProcess(iProcess)`

## `TraitInfo/FreeTechs`

- ファイル: `CIV4TraitInfos.xml`
- 文明の `FreeTechs` と同じ書式（`<FreeTech>` が `TechType` + `bFreeTech`）。
- ゲーム開始時にその技術をチームに与える（`CvPlayer::initTraitFreeTechs`。`CvGame::setInitialItems` で、`ConditionalFreeTraits` の後、`PyOnGameStart` の前。開始時に条件で得た志向の分も与える）。
- 文明の初期技術と同じく、前提の技術は見ない。
- ゲームの途中で得た志向では与えない。
- 技術の数は開始時代で価値が変わる（後の時代から始めると、すでに持っている）。
- 説明文 `TXT_KEY_TRAIT_FREE_TECHS`（「ゲーム開始時に得る技術: 車輪, 陶器」。リンク）。
- Python は `CvTraitInfo.isFreeTech(iTech)`

## `TraitInfo/Events/bIgnore`、`Events/iChanceChange`、`Events/bNoFirstDelay`、`Events/iChancePercent`、`Events/IgnoreButton`、`Events/IgnoreMessages`、`Events/bAvoidBad`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-23。
- `Events/bIgnore`: その志向を持つプレイヤーのランダムイベントの画面に、選択肢「このイベントを無視する」（`TXT_KEY_POPUP_IGNORE_EVENT`）が増える（`CvDLLButtonPopup::launchEventPopup`。選べる選択肢が 1 つもなく画面が出ないイベントには出ない）。
- イベントの XML は変えず、良いイベントにも出る。
- 選ぶとどの選択肢も適用されず、トリガーは選択肢を選んだときと同じく発生済みになる（繰り返さないトリガーは二度と来ない。グローバル・チームのトリガーは他のプレイヤーでも発生済み。世界ニュースは出さない。トリガーの `PythonCallback` は呼ばれる。BtS のトリガーには設定されていない）（`CvPlayer::ignoreEvent`）。
- 結果は `ModNetMessage`（`MOD_NET_MESSAGE_IGNORE_EVENT` = -20261126。`CvNetModNetMessage::Execute` が DLL で処理し、Python には渡さない）で全員のコンピューターに送る。
- 無視できないもの: クエストは断ることになる（完了報酬の画面で選ぶと報酬を失う）、前の選択で予約された後続のイベント（`AdditionalEvent` のカウントダウン。画面なしで適用）、他国の選択による効果。
- AI は、いちばん良い選択肢でも評価（`CvPlayerAI::AI_eventValue`）がマイナスのときに無視する（2026-12-12。`CvPlayer::trigger`。`AI_chooseEventAndValue` が評価も返す）。0 以上なら BtS どおりいちばん良い選択肢を選ぶ。
- `Events/iChanceChange`: 毎ターンの新しいイベントの判定（`CvPlayer::doEvents`。100 面のうち時代の `iEventChancePerTurn`。古代 1 〜 未来 10）に志向の合計を足す。
- 100 以上なら毎ターン判定に通る（そのうえで発生できるトリガーの重みから 1 つ選ぶ）。
- 最初の 20 ターン（`FIRST_EVENT_DELAY_TURNS`）は変わらず発生しない。
- `Events/bNoFirstDelay`: その最初の 20 ターンの待ちをなくし、ゲームの開始直後から新しいイベントの判定をする（`doEvents`）。
- `Events/iChancePercent`（2026-12-12。ハールーン・アッ＝ラシードの案）: 新しいイベントの確率（時代の値 + `iChanceChange`）に掛ける %（志向の合計。`× (100 + 合計) / 100`、0 未満にしない）。
  - 200 で 3 倍（古代 1% → 3%、中世 4% → 12%、未来 10% → 30%）。`iChanceChange` と違い、どの時代でも同じ倍率になる。
- `Events/IgnoreButton`（2026-12-12）: `bIgnore` の選択肢の文言のテキストキー。`TXT_KEY_POPUP_IGNORE_EVENT` の代わり。
  - 持っている志向のうち、XML で先にあるものを使う（`CvPlayer::getIgnoreEventButtonText`）。
  - 色はテキストに書く（元の文言は `[COLOR_YELLOW]…[COLOR_REVERT]`）。
- `Events/IgnoreMessages`（2026-12-12）: `<IgnoreMessage>` にテキストキーを何個でも書く。
  - 人間のプレイヤーがイベントを無視すると、持っている志向すべての文言から 1 つをランダムに選び、小さな画面（`BUTTONPOPUP_TEXT`）で出す（`CvPlayer::ignoreEvent`）。
  - 表示だけなので非同期の乱数（`getASyncRand`）で選び、無視したプレイヤーのコンピューターだけに出す。AI が無視したときは出さない。
- `bIgnore` は、トリガーの `bNoIgnore`（連続イベント。`docs/tags/civic.md`）には効かない（2026-12-12）。
- `Events/bAvoidBad`（2026-12-12。ユーザーの案）: 新しいイベントの抽選の前に、悪いイベント（いちばん良い選択肢でも評価がマイナス。`bIgnore` の AI と同じ評価）を候補から外す。代わりにほかのイベントが選ばれ、画面は出ず、発生率も減らない（`CvPlayer::doEvents`・`isBadEventTriggered`）。
  - 外さないもの: すぐ起きるトリガー（`iWeight` -1: クエストの完了、連続イベントの続き）と、トリガーの `bNoIgnore`。
  - 外れないもの: 効果を Python で書いたイベント。評価は XML の効果しか見ないので、マイナスにならない。BtS の蛮族の来襲（フン族・ヴァンダル・ゴート・ペリシテ・ヴェーダのアーリア人。選択肢 1 つ、`iAIValue` 1000）がそう。評価には乱数（`iAIValue` まで）も入るので、悪さの小さいイベントは外れたり外れなかったりする。説明文は「起きにくい（蛮族の来襲は防げない）」（2026-12-13、ユーザー）
  - 評価は AI と同じく同期の乱数を使う（全員のコンピューターで同じ）。候補ごとに選択肢の `PythonCanDo` が呼ばれる。
- 説明文 `TXT_KEY_TRAIT_AVOID_BAD_EVENTS`（「悪いランダムイベントが起きにくい（蛮族の来襲は防げない）」）・`TXT_KEY_TRAIT_IGNORE_EVENTS`・`TXT_KEY_TRAIT_EVENT_CHANCE_CHANGE`・`TXT_KEY_TRAIT_NO_FIRST_EVENT_DELAY`（`FIRST_EVENT_DELAY_TURNS` の値を渡す）・`TXT_KEY_TRAIT_EVENT_CHANCE_PERCENT`（「毎ターンのランダムイベントの発生率 +200%」）。文言は説明文に出さない。
- Python: `CvTraitInfo.isIgnoreEvents()`・`isAvoidBadEvents()`・`getEventChanceChange()`、`CyPlayer.isAvoidBadEvents()`、`CvTraitInfo.isNoFirstEventDelay()`・`getEventChancePercent()`・`getIgnoreEventButton()`・`getNumIgnoreEventMessages()`・`getIgnoreEventMessage(i)`、`CyPlayer.isIgnoreEvents()`・`getEventChanceChange()`・`isNoFirstEventDelay()`・`getEventChancePercent()`・`ignoreEvent(iEventTriggeredId)`（全員のコンピューターで呼ぶこと）

## `TraitInfo/iInflationModifier`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-26（ダレイオス1世の案）。
- インフレ率の補正 %（`CvPlayer::calculateInflationRate` の `iModifier` に志向の合計を足す。イベントの `iInflationModifier` と同じ足し方）。
- -50 で半分、-100 でインフレなし。
- AI の難易度の補正（`iAIInflationPercent`）とは足し算。
- 毎回計算するので、既存のセーブでも効き、志向を得た・失った時点から変わる。
- 説明文 `TXT_KEY_TRAIT_INFLATION_MODIFIER`。
- Python: `CvTraitInfo.getInflationModifier()`（プレイヤーのインフレ率は BtS の `CyPlayer.calculateInflationRate()`）

## `TraitInfo/LockedImprovements`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-26（毛沢東の大躍進の案）。
- `<ImprovementType>` を何個でも書ける。
- 志向を持つプレイヤーのタイルでは、その施設をほかの施設で上書きできない（`CvPlot::canBuild`。同じチームの作業員も含めて誰も）。
- 道路と、地形の特徴を取り除くだけの作業はできる。
- 持ち主のユニットは、その施設のあるタイルを略奪できない（`CvUnit::canPillage`。道路も略奪できなくなる）。
- ほかのプレイヤーの略奪は BtS どおり。略奪された後は、また別の施設を建てられる。
- 社会制度の `FreeTraits` で与えれば、その社会制度をやめると固定もなくなる。
- そのつど判定するのでセーブデータは変わらない。
- 説明文 `TXT_KEY_TRAIT_LOCKED_IMPROVEMENTS`（「ほかの施設に変えられず、自分で略奪もできない施設: 工房」）。
- Python: `CvTraitInfo.isLockedImprovement(iImprovement)`、`CyPlayer.isLockedImprovement(eImprovement)`

## `TraitInfo/bClaimLastReligion`、`PyOnLastReligionClaimed`

- ファイル: `CIV4TraitInfos.xml`
- 2026-11-26（アラブの「最後の預言者」の案）。
- 対象は、技術で創始する宗教のうち、枠が空いていて（`isReligionSlotTaken`）その技術をまだどのチームも持っていないもの。
- 他のチームが宗教を創始して残りが 1 つになると、志向を持つプレイヤーがその技術を無償で得て、その宗教を創始する。
- 創始は通常どおり（聖地・無料の宣教師・`PyOnReligionFounded`）で、そのあと `PyOnLastReligionClaimed` を呼ぶ。
- 割り込み: 残りが 2 つで、他のチームが一方の技術を最初に得たときに判定する（`CvTeam::getLastReligionClaim` の `bBeforeFounding`）。
  - 第三のチーム（そのチームでも志向の持ち主のチームでもない）のプレイヤーが、もう一方の技術を研究中で 1 ターン以内に終えそうか（`getResearchTurnsLeft` が 1 で研究速度が正）を見る
  - 終えそうで、いま得た技術の基本の研究費（`getResearchCost`）の方が高ければ、志向の持ち主がその宗教を先に取る
  - 技術を得たチームは技術だけで宗教は得ない。もう一方の宗教は、研究した文明が通常どおり創始する
  - 研究費が同じか低ければ割り込まず、通常どおり創始された後に残りの 1 つを取る
- 研究はプレイヤーの順に処理されるので（`CvPlayer::doTurn` → `doResearch`）、「同時に開発」はこの予測で代える。
- 予測は外れることがある（技術の取引、偉人の研究、研究の変更）。そのときは割り込みが起きないか、取った後にもう一方が残るだけ。
- 割り込みでは、`setHasTech` の宗教の処理の前に枠を予約し（`setReligionSlotTaken`）、宗教の処理は予約済みの枠を飛ばす。
- 実際に与えるのは、そのチームの「最初の発見」のボーナスの後（`CvPlayer::claimLastReligion`）。志向の持ち主は 2 番目に得たことになる。
- 残りが 1 つになったのが志向の持ち主のチーム自身の創始なら、何もしない。
- 志向の持ち主が複数いるときは、プレイヤー番号の小さい 1 人だけ。都市のないプレイヤーと蛮族は除く。
- 「宗教を選択」のオプションでは、枠（技術）で数え、創始する宗教は AI の選び方（`AI_chooseReligion`）で決める。人間にもポップアップを出さない。
- ゲームの初期化前とワールドビルダーでは何もしない。
- セーブデータは変わらない（枠と技術の状態から毎回数える）。
- `PyOnLastReligionClaimed` の名前: `pPlayer`・`eTrait`・`pCity`（聖地）・`eReligion`。
- 例（聖地に大預言者）: `createUnits(pPlayer, 'UNITCLASS_PROPHET', 1, pCity.plot())`（偉人の誕生に数えないので、次の偉人に必要なポイントは増えない）。
- 説明文 `TXT_KEY_TRAIT_CLAIM_LAST_RELIGION`。フックの効果は自動で出ないので `Help` に書く。
- Python: `CvTraitInfo.isClaimLastReligion()`・`getPythonHookByTag('PyOnLastReligionClaimed')`
## `TraitInfo/Abilities`（技術の能力）

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-03。技術が持つ能力のうち、志向になかったものを 1 つのノードにまとめた。タグ名と書き方は `CIV4TechInfos.xml` と同じ（`CIV4TechnologiesSchema.xml` の技術のタグ）。
- 技術の能力はチーム単位の数（`CvTeam` の `m_i...Count`）で、志向を得る・失うときに `CvPlayer::processTraitAbilities` が増減する（技術の `CvTeam::processTech` と同じ関数を呼ぶ）。同じチームの複数のプレイヤーが同じ能力を持てば、持つ人数だけ数が増える（1 人が失っても残る）。
- 真偽のタグ（どれも省略可。1 で有効）:
  - `bOpenBordersTrading`（相互通行条約の取引）
  - `bDefensivePactTrading`（防衛協定）
  - `bPermanentAllianceTrading`（永久同盟。ゲームオプション `GAMEOPTION_PERMANENT_ALLIANCES` も要る）
  - `bVassalStateTrading`（属国の取引）
  - `bMapTrading`（地図の取引）
  - `bTechTrading`（技術の取引）
  - `bGoldTrading`（資金の取引）
  - `bBridgeBuilding`（川の上に道を作れる）
  - `bIrrigation`（農地の灌漑が連鎖して広がる）
  - `bIgnoreIrrigation`（水がなくても農地を作れる）
  - `bWaterWork`（水上のタイルを使える）
  - `bExtraWaterSeeFrom`（水上の視界 +1）
  - `bRiverTrade`（河川で交易網がつながる）
- `iFeatureProductionModifier`（労働者が森の伐採で得る生産の %。`CvPlayer::changeFeatureProductionModifier`。技術の同名のタグ）。
- `DomainExtraMoves`（`DomainExtraMove` に `DomainType` と `iExtraMoves`。そのチームの領域ごとの追加の移動力。技術と同じ書き方）。
- `CommerceFlexible`（`bFlexible` を商業の順（資金・研究・文化・諜報）に 4 つ。1 の商業のスライダーを調整できる。技術と同じ書き方）。
- `TerrainTrades` は以前からのタグなので、ノードに移さずにそのまま（`TraitInfo/TerrainTrades`）。
- 説明文は技術の説明のテキストキーを流用する（`TXT_KEY_MISC_ENABLES_...`・`TXT_KEY_MISC_EXTRA_MOVES`・`TXT_KEY_MISC_ADJUST_COMMERCE_RATE`・`TXT_KEY_FEATURE_PRODUCTION_MODIFIER`）。能力を足すときの手順は `CvEnums.h` の `TRAIT_ABILITY_LIST` のコメントのとおり（表に 1 行、Schema、`processTraitAbilities`、この項目）。
- 技術が持つ `bMapCentering`・`bMapVisible` と、技術が最初に得たときの `FirstFreeUnitClass`・`FirstFreeTechs` は、一度きりの効果なのでこのノードには入れない（フックで書く）。
- 志向を持つかどうかで能力が決まるので、AI も同じ規則で使う（取引の条件に `CvTeam` の `isOpenBordersTrading` などをそのまま使うため、AI 側の追加はない）。
- チームが合流しても（`CvTeam::addTeam`。属国の合流・永久同盟）、プレイヤーの志向のチームの値は合流先に移る（`CvPlayer::setTeam` が `moveTraitTeamEffects` で外して付け直す。`TerrainTrades` も同じ）。
- Python: `CvTraitInfo.isAbilityByTag('bIrrigation')`・`getDomainExtraMoves(iDomain)`・`isCommerceFlexible(iCommerce)`・`getFeatureProductionModifier()`

## `TraitInfo/CivicRules`（社会制度の規則）

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-03。社会制度が持つ「文明全体の規則」の真偽のタグを、志向からも与える。タグ名は `CIV4CivicInfos.xml` と同じ。
- 志向を得る・失うときに `CvPlayer::processTraitCivicRules` が、社会制度（`CvPlayer::processCivics`）と同じ数（`CvPlayer` の `m_i...Count`）を足し引きする。社会制度と志向のどちらかが持っていれば有効（重なっても 1 つ失っただけでは消えない）。
- 真偽のタグ（どれも省略可。1 で有効）:
  - `bNoForeignTrade`（外国との交易路が作れない）
  - `bNoCorporations`（企業の効果がない）
  - `bNoForeignCorporations`（外国の企業の効果がない）
  - `bNoNonStateReligionSpread`（国教以外の宗教が広まらない）
  - `bStateReligion`（国教を持てる。BtS では異教・組織宗教・神権政治・平和主義が国教を許し、宗教の自由だけが許さないので、宗教の自由を採用していても国教を持たせたいときに使う）
- 専門家の無制限（`SpecialistValids`）は `SpecialistSlotChanges` の `-1` で同じことができるので、このノードには入れない（`TraitInfo/iWeLoveTheKingChance`、`SpecialistSlotChanges`）。
- 説明文は社会制度のテキストキーを流用する（`TXT_KEY_CIVIC_NO_FOREIGN_TRADE` など）。`bStateReligion` だけ `TXT_KEY_TRAIT_CIVIC_RULE_STATE_RELIGION`（「国教を採用できる」）。
- 規則を足すときの手順は `CvEnums.h` の `TRAIT_CIVIC_RULE_LIST` のコメントのとおり（表に 1 行、Schema、`processTraitCivicRules`、この項目）。
- 国教を採用できる志向を失うと、国教を持っていても社会制度の側が持たなければ BtS の仕組みで国教の効果が止まる（`CvPlayer::isStateReligion`）。
- AI は規則の有無を BtS と同じ関数で見るので、AI 側の追加はない。
- Python: `CvTraitInfo.isCivicRuleByTag('bNoForeignTrade')`

## `TraitInfo/RuleChanges`（`RuleChange`: `DefineName`・`iChange`）

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-25（ゲーム内は未確認）。BtS では全文明に共通の `GlobalDefines.xml` の定数を、志向の持ち主だけ変える。コードは `CvRuleChanges.cpp`。使う文明は未定。
- 値は「元の値 + 志向の `iChange` の合計」（複数の志向、同じ志向の中の同じ定数も合計）。下の表の範囲に収める。志向が変えていないプレイヤーは、範囲に関係なくファイルの値のまま。
- 全文明の値を変えるなら、このタグではなく `GlobalDefines.xml` を書き換える（志向はその値に足し引きする）。
- 効く側は、持ち主のユニット（場所を問わない）・持ち主の都市・持ち主の研究や偉人。相手がいる定数:
  - `RIVER_ATTACK_MODIFIER`・`AMPHIB_ATTACK_MODIFIER`: 持ち主のユニットが攻めるとき。守るときは相手の値。
  - `MAX_CITY_DEFENSE_DAMAGE`・`CITY_DEFENSE_DAMAGE_HEAL_RATE`: 持ち主の都市。攻める文明は関係ない。
  - `OVERSEAS_TRADE_MODIFIER`・`VASSAL_HAPPINESS`: 持ち主の都市だけ。
- 表に無い定数と、名前の書き間違いは、読み込み時に XML Error を出して無視する。check_refs も調べる。

| 定数 | 元の値 | 範囲 | 効果 |
|---|---|---|---|
| `CITY_HEAL_RATE` | 20 | 0〜100 | 都市でのユニットの回復（%）。 |
| `FRIENDLY_HEAL_RATE` | 15 | 0〜100 | 自国・同じチーム・属国などの領土での回復（%）。 |
| `NEUTRAL_HEAL_RATE` | 10 | 0〜100 | 中立の土地での回復（%）。 |
| `ENEMY_HEAL_RATE` | 5 | 0〜100 | 敵の領土での回復（%）。 |
| `MAX_FORTIFY_TURNS` | 5 | 0〜100 | 守りを固めたボーナスが増え続けるターン数。スパイが都市で待つ割引のターン数も同じ。 |
| `FORTIFY_MODIFIER_PER_TURN` | 5 | 0〜100 | 守りを固めたボーナスの、1 ターンごとの増え方（%）。 |
| `RIVER_ATTACK_MODIFIER` | -25 | -100〜100 | 川を渡って攻撃するときの修正（%）。プラスにすると、川越しの攻撃が有利になる。 |
| `AMPHIB_ATTACK_MODIFIER` | -50 | -100〜100 | 船の上から陸を攻撃するときの修正（%）。 |
| `MAX_WITHDRAWAL_PROBABILITY` | 90 | 0〜100 | 昇進で上げられる退却のチャンスの上限（%）。 |
| `MAX_EXPERIENCE_PER_COMBAT` | 10 | 1〜1000 | 1 回の戦闘で得られる経験値の上限。 |
| `WARLORD_EXTRA_EXPERIENCE_PER_UNIT_PERCENT` | 0 | 0〜50 | 大将軍が同じマスのユニットに与える経験値の、2 体目からの 1 体ごとの増え方（%）。合計で +50% まで。元のゲームは 0。 |
| `SHIP_BLOCKADE_RANGE` | 3 | 1〜10 | 船の海上封鎖が届くマス数。 |
| `MAX_CITY_DEFENSE_DAMAGE` | 100 | 0〜100 | 自国の都市の防御が、砲撃で失われる割合の上限（%）。0 なら砲撃されない。 |
| `CITY_DEFENSE_DAMAGE_HEAL_RATE` | 5 | 0〜100 | 砲撃された自国の都市の防御の、1 ターンごとの回復（%）。 |
| `GREAT_PEOPLE_THRESHOLD_INCREASE` | 50 | 0〜1000 | 偉人が 1 人生まれるごとに、次に必要なポイントが増える割合（%）のうち、自分の分。チームの分（+50%）は別に足され、この定数では変わらない。志向を持つ前に増えた分は変わらない。 |
| `GREAT_GENERALS_THRESHOLD` | 30 | 1〜10000 | 大将軍の誕生に必要な経験ポイントの基本値（ゲーム速度などの補正の前）。 |
| `GREAT_GENERALS_THRESHOLD_INCREASE` | 50 | 0〜1000 | 大将軍が 1 人生まれるごとに、次に必要な経験ポイントが増える割合（%）のうち、自分の分。チームの分（+50%）は別に足され、この定数では変わらない。すでに増えた分は変わらない。 |
| `GOLDEN_AGE_UNITS_MULTIPLIER` | 1 | 0〜100 | 偉人で黄金時代を起こすたびに、次に必要な偉人が増える人数。0 ならいつも 1 人で起こせる。 |
| `FOOD_CONSUMPTION_PER_POPULATION` | 2 | 1〜10 | 市民 1 人が食べる食料。 |
| `CITY_GROWTH_MULTIPLIER` | 2 | 0〜100 | 都市の成長に必要な食料が、人口 1 ごとに増える量（ゲーム速度の補正の前）。元のゲームの必要量は 20 + 人口 × 2。 |
| `HURRY_POP_ANGER` | 1 | 0〜10 | 人口を使う緊急生産 1 回で不満になる人数。 |
| `HURRY_ANGER_DIVISOR` | 10 | 1〜1000 | その不満が続くターン数（標準の速度）。 |
| `MAXED_BUILDING_GOLD_PERCENT` | 100 | 0〜1000 | ほかの文明に先に建てられた遺産の生産を、ゴールドに換える割合（%）。あふれて失われる建造物の生産も同じ。 |
| `UNIT_UPGRADE_COST_PER_PRODUCTION` | 3 | 0〜100 | アップグレードの費用の、生産コストの差 1 ごとのゴールド。 |
| `OVERSEAS_TRADE_MODIFIER` | 100 | 0〜10000 | 別の大陸の都市との交易路の割り増し（%）。相手の都市の収入は変わらない。 |
| `TECH_COST_KNOWN_PREREQ_MODIFIER` | 20 | 0〜1000 | 「どれか 1 つでよい」前提技術を 1 つ知るごとの、研究の割り増し（%）。 |
| `MIN_REVOLUTION_TURNS` | 5 | 0〜100 | 社会制度を変えてから、次に変えられるまでのターン数（無政府状態は別）。0 でも 1 ターンは待つ。 |
| `MIN_CONVERSION_TURNS` | 5 | 0〜100 | 国教を変えてから、次に変えられるまでのターン数。0 でも 1 ターンは待つ。 |
| `VASSAL_HAPPINESS` | 1 | 0〜10 | 属国 1 つごとに、自国の都市で増える幸福。自国が属国のときは、同じ数の不満になる。 |
| `ESPIONAGE_EACH_TURN_UNIT_COST_DECREASE` | 10 | 0〜100 | スパイが都市で 1 ターン待つごとの、諜報任務の費用の割引（%）。待つターン数の上限は `MAX_FORTIFY_TURNS`。合計で 100% を超えると 0 になる。 |

- 仕組み: `CvPlayer::getHeldTraits` の控えを作り直すときに、志向の合計（`m_aiRuleChanges`）も作る。DLL は定数の代わりに `CvPlayer::getRuleValue`（`CvCity`・`CvUnit` にも、持ち主の値を返す同名の関数）を読む。
- `SHIP_BLOCKADE_RANGE`: 封鎖されたタイルの数は保存されるので、志向を得る・失うときに、封鎖中の船の封鎖を元の範囲で解いてから、新しい範囲で始め直す（`CvPlayer::updateTraitRules`）。
- `MAX_CITY_DEFENSE_DAMAGE`: 上限だけを変える。防御の計算（`getDefenseModifier`）の分母は元の値のまま。上限まで削れた都市は、砲撃できない（`CvCity::isBombardable`）。
- `GREAT_PEOPLE_THRESHOLD_INCREASE`・`GREAT_GENERALS_THRESHOLD_INCREASE`: 偉人が生まれたときに足されて保存されるので、あとから志向を得ても、それまでの分は変わらない。
- 同じ 2 つの定数には、対になる `GREAT_PEOPLE_THRESHOLD_INCREASE_TEAM`・`GREAT_GENERALS_THRESHOLD_INCREASE_TEAM`（どちらも 50）がある。BtS は偉人が 1 人生まれるごとに（`CvPlayer::createGreatPeople`）、生んだプレイヤーに元の定数を、そのプレイヤーを含むチーム全員に `_TEAM` の定数を足す。生んだプレイヤーの増え方は合計 +100% で、`RuleChanges` で減らせるのは半分の +50% まで。`_TEAM` はチーム全員に効くので、表に入れていない。どちらも、10 人目からは 2 倍、20 人目からは 3 倍の数が足される。
- `MIN_REVOLUTION_TURNS`・`MIN_CONVERSION_TURNS`: 次に変えたときから効く。残りのターン数は変わらない。
- `RIVER_ATTACK_MODIFIER` をプラスにしたときのボーナスは、渡河のペナルティを受けない昇進（上陸作戦など）のユニットには付かない（BtS が計算を飛ばすため）。
- 開始地点の調整（`CvGame` の食料の調整）と、得点の最大人口の計算は、元の値のまま。
- 説明文: 定数ごとに 1 行（`TXT_KEY_RULE_` + 定数の名前）。その志向だけのときの値と、元の値を出す。
- AI: 値はルールとして AI にも効く。市民の配置・都市の建設地・緊急生産・砲撃・封鎖・川越しの攻撃など、AI がその定数を見て決めるところも、持ち主の値で計算する。
- 定数を足すとき: `CvEnums.h` の `TRAIT_RULE_LIST` に 1 行、DLL がその定数を読むところを `getRuleValue` に変える、説明文 `TXT_KEY_RULE_〜`、この表とマニュアルの表。配列の長さや保存した値に関わる定数（`MAX_TRADE_ROUTES`・`MAX_HIT_POINTS` など）は、足す前に使われ方を確かめる。
- Python: `CvTraitInfo.getRuleChangeByName('CITY_HEAL_RATE')`、`CyPlayer.getRuleValue('CITY_HEAL_RATE')`（表に無い定数は、ファイルの値を返す）
- セーブに足したものはない。
- 検証: `TRAIT_TEST_RULE_CHANGES`

## `TraitInfo/BuildingEffects`（建物の効果）

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-03。建物が持つ「全都市またはプレイヤー全体に効く値」を、志向からも与える。タグ名と書式は `CIV4BuildingInfos.xml` と同じ（`CIV4CivilizationsSchema.xml` の `BuildingEffects`）。
- どれも省略可。値は志向の合計。
  - `iAnarchyModifier`（無政府期間と社会制度・国教の変更の待ち時間の増減 %。-100 で無政府なし）。志向の得失で `CvPlayer::m_iAnarchyModifier` を足し引きする（`CvPlayer::processTraitBuildingEffects`）。建物（`changeAnarchyModifier`）と違い、いま進んでいる革命・改宗のタイマーは変えない（得て失うと元に戻らなくなるため）。
  - `iHurryAngerModifier`（緊急生産の怒りの持続の増減 %）。`CvCity::getHurryAngerModifier` が建物の値に足す。
  - `iAirUnitCapacity`（都市に置ける空軍ユニットの数）。`CvCity::getAirUnitCapacity` が足す。
  - `iAirlift`（空輸の数）。`CvCity::getMaxAirlift` が足す。全都市が空輸の出発地・到着地になる。
  - `iAirlift` の制限はノード `Airlift` に書く（2026-12-25。2026-12-27 に `iAirliftRange` などの 7 つのタグをまとめた）: `iRange`（マス数。航空ユニットと同じ `plotDistance`。0 で無制限）、`CityCondition`（出発地も到着地も満たす条件。`CityEffects` と同じ。満たさない都市は空輸の数も増えない）、`bNoOcean`（外洋を越えられない。`CvPlot::getRegion` が違う都市へは飛べない = 浅い海でつながった島へは飛べる）、`OceanTech`（この技術で `bNoOcean` がなくなる）。名前とボタンの `Text`・`Help`・`Button` は `trait-cities.md`。判定は `CvCity::canTraitAirliftTo`（`CvUnit::canAirliftAt` から）。出発する都市に空港（建物の `iAirlift`）があれば、制限はない。
  - `bAllowsNukes`（核が使えるようになる）。志向を得たときに `CvGame::makeNukesValid(true)`。建物・プロジェクトと同じく全プレイヤーが対象で、あとで失っても戻らない。核のユニットの技術は別に必要。
  - `bNukeImmuneBuildings`（核攻撃を受けたこの志向のプレイヤーの都市で、建物が壊れない）。`CvPlot::nuke`。建物の `bNukeImmune` を都市全体に広げたもの。ユニットと人口は影響を受ける。
  - `GlobalSeaPlotYieldChanges`（全都市の海タイルの産出。`iYield` を食料・生産・商業の順に）。`CvPlayer::changeSeaPlotYield`。
  - `iGlobalSpaceProductionModifier`（全都市の宇宙船の部品の生産補正 %）。2026-12-11。志向の得失で `CvPlayer::changeSpaceProductionModifier` を足し引きするので、`getProductionModifier(ProjectTypes)` と都市の生産の説明に自動で出る（建物の `iGlobalSpaceProductionModifier` と同じ）。
- 全都市に置く建物（ダミー建物）の代わりになる。説明文は建物のテキストキーを流用する（`TXT_KEY_BUILDING_ANARCHY_MOD` など）。`bNukeImmuneBuildings` だけ `TXT_KEY_TRAIT_NUKE_IMMUNE_BUILDINGS`。
- 建物と違い、都市ごとの値（緊急生産の怒り・空軍の数・空輸）はそのつど志向を合計するので、志向を得た後に建てた都市にも、失ったときにも自動で反映される。セーブデータは変わらない。
- 志向を失って空軍の上限が下がっても、超えた空軍ユニットを追い出す処理はない。緊急生産の怒りの残りの期間は、志向の得失では比率で調整し直さない。
- AI は BtS と同じ関数で値を見るので、AI 側の追加はない。
- Python: `CvTraitInfo.getAnarchyModifier()`・`getHurryAngerModifier()`・`getAirUnitCapacity()`・`getAirlift()`・`getAirliftRange()`・`isAirliftCoastalOnly()`・`isAirliftNoOcean()`・`getAirliftOceanTech()`・`isAllowsNukes()`・`isNukeImmuneBuildings()`・`getGlobalSeaPlotYieldChange(i)`・`getGlobalSpaceProductionModifier()`

## `TraitInfo/Spaceship`（宇宙船の打ち上げ）

- ファイル: `CIV4TraitInfos.xml`
- 2026-12-11。宇宙船（プロジェクトの部品 `bSpaceship` を集めて打ち上げ、到着で勝つ勝利条件）の打ち上げに効く志向のノード。どれも省略可。値は志向の合計で、さらに `CvTeam::sumPlayerTraitValues` で同じチームの生存しているプレイヤーの分も足す（チームの計算なので、打ち上げたプレイヤーを区別しない）。部品の生産補正は `BuildingEffects/iGlobalSpaceProductionModifier`。
  - `iLaunchDelayPercent`（打ち上げから到着までのターン数の増減 %。-50 で半分）。`CvTeam::getVictoryDelay` が元の結果（`VictoryDelayTurns` × ゲームスピード × エンジン・スラスター不足の遅れ）に掛ける。元の 10% が下限、最低 1 ターン、元が 0 のときは 0。`CvPlayer::launch` が打ち上げの瞬間にカウントダウンへ入れるので、そのあと志向を失っても変わらない。打ち上げ確認の到着予定日（`CvDLLButtonPopup`）・宇宙船の画面（Python の `getVictoryDelay`）・AI（`AI_launch`）は同じ関数を呼ぶので自動で反映される。
  - `iLaunchSuccessChange`（到着の判定の成功率に足すパーセントポイント）。`CvTeam::getLaunchSuccessRate` が元の結果（100% からケーシングなどの不足ぶんを引いたもの）に足し、100% で止める。最小の部品数に満たないときの 0% には足さない。判定は `CvGame::checkVictory` が到着のときに 1 回行い、そのときのチームの志向で計算する。宇宙船の画面の「成功率」・AI の打ち上げ判断も同じ関数。
- 説明文は新しいキー `TXT_KEY_TRAIT_LAUNCH_DELAY`・`TXT_KEY_TRAIT_LAUNCH_SUCCESS`（`CvGameTextMgr::parseTraitSpaceship`）。
- セーブデータは変わらない（打ち上げ済みのカウントダウンは元の仕組みで保存される）。
- AI は元の関数を通じて値を使うので、AI 側の追加はない。
- Python: `CvTraitInfo.getLaunchDelayPercent()`・`getLaunchSuccessChange()`


## `TraitInfo/bGraphicalOnly`

- ファイル: `CIV4TraitInfos.xml`
- BtS の Info に共通のタグ（`CvInfoBase` が読む）を、2026-12-14 に志向の Schema にも足した。`Help` のすぐ後に書く。
- シヴィロペディアの志向の一覧に出さない（`CvPediaScreen.getSortedList` が除く）。効果や取得は変わらない。
- どの指導者・文明も持たず、ほかの志向やイベントからも得られない志向を、XML に残したまま隠すのに使う。
