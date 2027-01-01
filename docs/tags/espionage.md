# 諜報任務のタグ

`CIV4EspionageMissionInfo.xml` は BtS のものを Mod に入れた（Schema は `GameInfo\CIV4GameInfoSchema.xml`）。志向側にはタグを持たせず、任務の側で志向を指定する。効果を強めた任務は、強めた値の任務を別に足して `PrereqOrTraits` で使えるようにし、元の任務を `DisableTraits` で使えなくする（例: 検証用の `ESPIONAGEMISSION_TEST_CITY_POISON_WATER`）。

## `EspionageMissionInfo/PrereqOrTraits`・`DisableTraits`

- ファイル: `CIV4EspionageMissionInfo.xml`
- どちらも `<TraitType>` を何個でも書ける（省略で制限なし）。
- `PrereqOrTraits` の志向のどれかを持つプレイヤーだけがその任務を使える。
- `DisableTraits` の志向のどれかを持つプレイヤーはその任務を使えない（2026-11-22 に志向 1 つの `PrereqTrait`・`DisableTrait` から変えた）。
- 判定は `CvPlayer::isEspionageMissionAllowed`。
- `CvPlayer::getEspionageMissionBaseCost` が -1（無効）を返すので、スパイの任務の一覧・諜報顧問の費用・AI のどれにも効く（諜報顧問の一覧には行ごと出ない。2027-01-01 から）。
- 志向は諜報任務より先に読み込まれるので `read` で番号に変える。
- 志向の説明文に、その志向が `PrereqOrTraits` にある任務を `TXT_KEY_TRAIT_ENABLED_ESPIONAGE_MISSIONS`（「使える諜報任務: 水源への毒混入（検証用）, …」）、`DisableTraits` にある任務を `TXT_KEY_TRAIT_DISABLED_ESPIONAGE_MISSIONS`（「使えない諜報任務: 水源への毒混入, …」）で出す。
- 諜報任務は `LoadPreMenuGlobals` で読み込むので、メインメニューのシヴィロペディアや文明選択の画面の説明文にも出る（2026-12-10。BtS ではゲームを始めるときに読み込まれ、それまでは出なかった）。
- Python は `CyPlayer.isEspionageMissionAllowed(eMission)`（任務のタグは Python に公開していない）

## `EspionageMissionInfo/bKillGreatPerson`・`bKidnapGreatPerson`

- ファイル: `CIV4EspionageMissionInfo.xml`
- 都市に定住した偉人を 1 人取り除く（`bKillGreatPerson`。任務 `ESPIONAGEMISSION_KILL_GREAT_PERSON`「要人の殺害」）。
- `bKidnapGreatPerson` はさらに、その偉人のユニットを任務を行ったプレイヤーの首都に作る（任務 `ESPIONAGEMISSION_KIDNAP_GREAT_PERSON`「要人の誘拐」）。
- `bIsTwoPhases` を `1` にすると、建物破壊と同じ標的選択の画面で偉人の種類を選べる（ボタンは種類ごとに「大科学者 x2 (費用)」。ランダムではない）。
- 定住偉人は、偉人ユニットが定住する専門家（ユニットクラスの既定ユニットの `GreatPeoples` にある専門家）の無料の専門家のうち、建物が与える分を除いた数（BtS の `CvCity::getAddedFreeSpecialistCount`。イベントで得た偉人の専門家も含む）。
- 誘拐で作るユニットは、そのプレイヤーの文明・志向の固有ユニットを含めた、その専門家に定住するユニットクラスのユニット（`CvPlayer::getGreatPersonUnit`）。
- 首都がなければ誘拐はできない。
- 必要 EP は `iCost`（費用の係数を持たない BtS の任務と同じく、ゲーム速度の研究の補正をかける。距離・諜報への防御などの補正も BtS どおり）。
- 足した 2 つの任務は `iCost` 500・800、`iDifficultyMod` 25・50、`PrereqOrTraits` なし（誰でも使える）。
- メッセージ: 相手に `TXT_KEY_ESPIONAGE_TARGET_GREAT_PERSON_KILLED` / `_KIDNAPPED`、誘拐した側に `TXT_KEY_ESPIONAGE_GREAT_PERSON_KIDNAPPED_TO`。
- 費用のツールチップ `TXT_KEY_ESPIONAGE_HELP_KILL_GREAT_PERSON` / `_KIDNAP_GREAT_PERSON`。
- AI も使う（2026-11-29 から。`CvPlayerAI::AI_greatPersonMissionValue`）: 態度の悪い相手の都市で、その偉人が毎ターン生む分から評価し、費用が足りなければ諜報ポイントを貯める。
- Python は `CyPlayer.getGreatPersonUnit(eSpecialist)`

## `EspionageMissionInfo/bSwitchAnyCivic`

- ファイル: `CIV4EspionageMissionInfo.xml`
- `iSwitchCivicCostFactor` と一緒に使う。
- BtS の「体制変革」は自分が採用している社会制度しか押し付けられないが、`1` にすると相手が採用でき、まだ採用していない社会制度をすべて選べる（`CvPlayer::canForceCivics` の `bAnyCivic`）。
- 選ぶ画面は BtS どおり、建物の破壊と同じ標的選択の画面（`bIsTwoPhases` 1。社会制度のアイコンと費用のボタン）。
- 効果・費用の式・メッセージは BtS の体制変革と同じ。
- BtS の AI は社会制度の変更の任務を使わないが、`bSwitchAnyCivic` の任務は使う（2026-11-29 から。`CvPlayerAI::AI_switchAnyCivicValue`）: 相手にとって今より悪い社会制度だけ。
- 社会制度の枠が複数ある項目では枠 0 の社会制度と置き換わる（`setCivics`）。
- 足した任務 `ESPIONAGEMISSION_SUBVERT_CIVIC`「体制転覆」: `iSwitchCivicCostFactor` 90000（体制変革は 60000。普通の速度で 900 と 600）、`iDifficultyMod` 50、`PrereqOrTraits` なし（誰でも使える）。
- 任務のタグは Python に公開していない

## `EspionageMissionInfo/bSwitchAnyReligion`・`bSwitchNoReligion`

- ファイル: `CIV4EspionageMissionInfo.xml`
- `iSwitchReligionCostFactor` と一緒に使う。
- BtS の「国教変更」は自分の国教しか押し付けられないが、`bSwitchAnyReligion` を `1` にすると、相手が国教にでき（相手のチームの都市にある）、今の国教ではない宗教をすべて選べる（`CvPlayer::canForceReligion` の `bAnyReligion`）。
- `bSwitchNoReligion` を `1` にすると、相手に国教があれば「国教なし」も選べる（ボタンは宗教の画面と同じ ×。任務の追加データは `GC.getNumReligionInfos()`。追加データが -1 のとき（諜報顧問の費用）は、押し付けられる宗教がなければ国教なしの費用を出す）。
- 選ぶ画面は BtS どおり、建物の破壊と同じ標的選択の画面。
- 費用の式・改宗の待ち期間は BtS の国教変更と同じ。
- 国教なしにされた相手には `TXT_KEY_ESPIONAGE_TARGET_SWITCH_NO_RELIGION`（「敵スパイが宗教界を乗っ取り、我が国の国教を廃止させました！」）、費用のツールチップは BtS のキーに「国教なし」（`TXT_KEY_RELIGION_SCREEN_NO_STATE`）を入れる。
- BtS の AI は宗教の変更の任務を使わないが、`bSwitchAnyReligion`・`bSwitchNoReligion` の任務は使う（2026-11-29 から。`CvPlayerAI::AI_switchAnyReligionValue`。国教なしも評価する）: 自分と同じ国教の相手には使わない。
- 足した任務 `ESPIONAGEMISSION_SUBVERT_RELIGION`「国教転覆」: 両方 `1`、`iSwitchReligionCostFactor` 90000（国教変更は 60000）、`iDifficultyMod` 50、`PrereqOrTraits` なし

## `EspionageMissionInfo/SmuggleBonuses`

- ファイル: `CIV4EspionageMissionInfo.xml`（末尾のタグ）
- 2026-12-24。ビザンツ固有の「資源の密輸」のためのタグ（`civ-design` の `ESPIONAGEMISSION_SILK_SMUGGLERS`「絹の密輸」が使う）。
- `<BonusType>` を何個でも書ける（省略で、密輸しない任務）。
- 相手の領土にある、一覧の資源のタイルの上のスパイが行う。成功すると、その資源が 1 つ、行ったプレイヤーの首都に加わる。
- 相手のタイル・施設・資源は変わらない。施設がなくてもでき、都市のタイルでもよい。
- 条件（`CvPlayer::getSmuggleBonus`）: 自分に見えていて陳腐化していない資源、自分の首都がある、その資源を自分では持っていない（`CvPlayer::hasOwnBonus`）。
- 「持っている」に数えるもの: 自分の領土のタイル（施設や道がなくても）、建物・企業・志向が与える分、前に密輸した分。取引で受け取っている分は数えない（2026-12-15 ユーザーの決定）。
- 資源の `TechCityTrade` は見ない。技術を条件にするなら、任務の `TechPrereq` に書く。
- 使える文明は `PrereqOrTraits` で決める。
- 必要 EP は `iCost`（要人の誘拐と同じく、ゲーム速度の研究の補正をかける。距離などの補正も BtS どおり）。
- 施設の破壊と同じく、`bSelectPlot` を `1`、`bTargetsCity` を `0` にする（`bSelectPlot` が `0` だと、距離の補正がスパイのタイルではなく相手の首都までで決まる）。
- 密輸した資源はプレイヤーに記録し（`CvPlayer::changeSmuggledBonus`。セーブする）、輸入した資源と同じく首都の交易網に数える（`CvPlot::updatePlotGroupBonus`）。遷都しても、首都を落とされても、新しい首都に移る。ほかの文明との取引にも出せる。
- 見つかったときの態度の低下は BtS のまま（`CvUnit::testSpyIntercepted`）。
- メッセージ: 相手に `TXT_KEY_ESPIONAGE_TARGET_BONUS_SMUGGLED`、行った側に `TXT_KEY_ESPIONAGE_BONUS_SMUGGLED_TO`。任務のツールチップは `TXT_KEY_ESPIONAGE_HELP_SMUGGLE_BONUS`。
- 志向の説明文の「使える諜報任務」では、任務の名前のあとに資源の一覧が付く（`TXT_KEY_TRAIT_MISSION_SMUGGLES`）。
- AI の評価: その資源をもう 1 つ得る価値（`AI_bonusVal`）の 2 倍。親しみを感じている相手には行わない。
- AI のスパイの動き（`CvUnitAI::AI_smuggleSpy`）: 費用を払える対象のタイルのうち、10 ターン以内で着く、いちばん価値の高いものへ向かい、着いた次のターンに行う。1 つのタイルに向かうのは 1 体だけ。相手の都市の中で働いているスパイは動かさない。
- コードは `CvSmuggling.cpp`。
- Python: `CyPlayer.getSmuggledBonus(eBonus)`
- 検証: `ESPIONAGEMISSION_TEST_SMUGGLE_BONUS`

## `EspionageMissionInfo/BuyCity`（`bNoCapital`・`bArmy`・`iCostPerPopulation`・`iCostPerDefender`）

- ファイル: `CIV4EspionageMissionInfo.xml`（`SmuggleBonuses` の次）
- 2026-12-25（フィリッポス2世の「黄金のロバ」）。都市を買収する任務の条件と値段。
- 都市を買収する任務そのものは BtS の DLL にあり、`iBuyCityCostFactor` を 0 より大きくすると働く。BtS の XML にはその任務がなく、そのまま使うと、戦争中でも守備隊が都市に残り、値段は都市によらず同じで、AI は使えなかった。
- 使えるプレイヤーは `PrereqOrTraits` で決める。
- `bArmy`: 戦争中の相手の都市で、隣の 8 タイルに自分の陸上ユニットがいるときだけできる（`CvPlayer::canBuyCity`）。
  - 数えるのは、戦闘力があり、都市を占領できるユニット。輸送中・`bNoCapture`・国籍を隠したユニットは数えない。
  - 成功すると、そのうちいちばん強い 1 体が入城する。移動力はなくなる。
  - 都市にいた敵は、いられる一番近いタイルへ出る（船も）。スパイは残る。
- `bNoCapital`: 首都は買えない。
- 値段: `iBuyCityCostFactor` ÷ 100 × 成長の速度の %（標準の速度で 30000 なら 300）に、次を順に掛ける。
  - `iCostPerPopulation`: 人口が 1 増えるごとの %（人口 1 なら足さない）
  - `iCostPerDefender`: 都市を守るユニット 1 体ごとの %
  - 距離・文化・宗教・待ったスパイなど、BtS のほかの任務と同じ補正
- 渡った都市の人口と建物は減らず、反乱の期間もない（BtS の動きのまま）。
- 講和の交渉では、都市を占領したのと同じ戦勝点が付く。
- 「都市 1 つの挑戦」の人間は使えない。
- 奪われた側にとっては、譲った都市ではない（志向の `JustWar/bRecovery`）。
- 表示: 任務の説明に「（ユニット）が入城し、守備隊は都市の外へ出されます」と、人口・守備ユニットの補正。志向の説明文に、任務ごとの決まり（`TXT_KEY_TRAIT_BUY_CITY_*`）。買収は、その都市を知る全員に知らせる。
- AI（`CvBuyCity.cpp`）:
  - 戦争中か戦争を計画している相手への諜報費を増やし、15 ターンで 1 都市分を溜める（`AI_getBuyCitySpending`）。
  - 戦争中は、平均の値段の 2 倍までポイントを溜め、ほかの任務に使わない（`AI_isSavingForBuyCity`）。
  - スパイを、自分の軍隊が 3 タイル以内にいる敵の都市に送り、買えるようになりしだい買う（`CvUnitAI::AI_buyCitySpy`）。
- Python の関数はない（`CyInfoInterface3.cpp` がコンパイラの上限のため）。
- 検証: `ESPIONAGEMISSION_TEST_BUY_CITY`（`TRAIT_TEST_BUY_CITY`）

## `EspionageMissionInfo/bSeeWonderProduction`・`bSeeWarPlans`・`bSeeHiddenAttitude`

- ファイル: `CIV4EspionageMissionInfo.xml`
- 2027-01-01。志向の `Reveal`（`trait-diplomacy.md`）と同じ情報を、パッシブの任務（`bIsPassive` 1）で見せる。
- 相手への諜報ポイントが費用以上ある間だけ見える（ポイントは減らない）。BtS の `bSeeDemographics`・`bSeeResearch` と同じ。
- 判定は `CvPlayer::canSeeWonderProduction`・`canSeeWarPlans`・`canSeeHiddenAttitude`（`CvRevealedPlans.cpp`）。志向の `Reveal` か、`canDoEspionageMission` を満たす任務があれば真。
- `bSeeHiddenAttitude` は態度を示す側の文明へのポイントで決まるので、外交顧問での AI 同士の態度にも出る。
- アナウンス（遺産の着工・戦争計画）は、そのときポイントが足りている相手の分だけ出る。あとからポイントが足りたときは、ツールチップにだけ出る。
- 費用はパッシブの任務の式（`iCost` × (100 + 相手がこちらに持つポイント) / 100 に、ポイントの総量などの補正）。
- 諜報顧問（`Screens\CvEspionageAdvisor.py`）は、`PrereqOrTraits`・`DisableTraits` で使えない任務の行を出さない（パッシブもスパイの任務も）。
- 表示だけなので AI には得がない。
- `PrereqOrTraits` を省くと全文明が使える。実在の文明に付ける任務は、検証用とは別に作る（検証用は配布物から外れる）。
- Python は `CyPlayer.canSeeWonderProduction(ePlayer)`・`canSeeWarPlans(ePlayer)`・`canSeeHiddenAttitude(ePlayer)`。
- 検証: `ESPIONAGEMISSION_TEST_SEE_HIDDEN_ATTITUDE`・`_WONDER_PRODUCTION`・`_WAR_PLANS`（`TRAIT_TEST_PASSIVE_ESPIONAGE`）
