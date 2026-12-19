# Ashes of Erebus の志向まとめ（2026-12-08 調査）

対象: Steam 版 BtS の `Mods\Ashes of Erebus`（FfH2 系）。本体の XML と有効なモジュール（`Assets\Modules`）を読んだ。`Inactive Modules` は含まない。全 189 件。

DLL のソースは無いので、効果は XML・説明文・Python から読める範囲。ゲーム内では確認していない。

## 仕組み（DynTraits）

志向は固定ではなく、行動で点数がたまると獲得・成長する。指導者の「型」で、どの分類が変わるかが決まる。

| 指導者の型 | 持てる数 | 変化 |
|---|---|---|
| Historical（歴史的） | 性格 2 | なし |
| Important（重要） | 性格 3 | 行動に応じて性格志向が変わる |
| Emergent（成長） | 固有 1 | 固有志向が I → II（300 点）→ III（1500 点） |

- 文明による追加枠: Elohim は「守り手」、Luchuirp は Craftmaster、Clan of Embers は Horde → Civilized、指導者 Kahd は 2 択の分岐
- 獲得に必要な点: 性格 500、守り手は対象地を領有すると +2000・失うと −2000

## 性格志向（40）

### 行動で獲得できるもの（21）

| 志向 | 効果 | 点がたまる行動 |
|---|---|---|
| Aggressive | 戦闘ユニットに戦闘術 I（+20%） | 都市の征服、敵の撃破 |
| Arcane | 魔法使いに Potency（術の成長が速く、抵抗されにくい） | 呪文の使用 |
| Charismatic | 幸福 +1、レベルに必要な経験値 −25% | ユニットのレベルアップ |
| Creative | 文化 +2 | 都市の文化レベル上昇 |
| Defender | 国境固定、都市駐留 I、自領内で Homeland、労働者に Hardy I | 砦・城壁・城の建設 |
| Expansive | 衛生 +6 | 衛生の建物 |
| Explorer | 斥候に Adventurer（遺跡で悪い結果が出にくい） | 巣窟の探索 |
| Financial | 商業 2 以上のタイルに商業 +1 | 市場・徴税所など |
| Fisherman | 漁船に食料 +1・商業 +1、船が動物を捕獲 | 海産資源の接続 |
| Hunter | 狩猟小屋に食料 +1・商業 +1、動物を捕獲 | 狩猟小屋、動物の捕獲、斥候の生産 |
| Imperialist | 大将軍 +100%、新しい都市は文化レベル 2 | 領土の獲得 |
| Industrious | 遺産の生産 +50%、労働者の作業 +50% | 改善と建物の建設 |
| Ingenuity | アップグレード費用 −50%、火器に Corned Powder | 攻城工房、アップグレード |
| Organized | 社会制度の維持費 −50% | 裁判所・紫禁城など |
| Philosophical | 偉人の出現 +100% | 偉人の誕生 |
| Raiders | 移動しながら略奪、略奪の収入と影響力が増加 | 略奪、都市の破壊 |
| Spiritual | 信徒ユニットに移動 +1 と Potency | 寺院、改宗、信徒の生産 |
| Summoner | 召喚の持続 +2 ターン | 魔術師ギルド、魔法使いの生産 |
| Swashbuckler | 近接に上陸攻撃と教練 I | 港・造船所、海戦 |
| Trader | 開始資金、交易路から生産力も得る（50%） | 交易 |
| Warlord | 戦闘ユニットの経験値 +25% | 宣戦 |

### 指導者固有・イベントなど（19、ほかに分類なし 3）

| 志向 | 効果 | 持ち主 |
|---|---|---|
| Adaptive | 志向を途中で取り替える（bAdaptive） | Cassiel, Varn, Cardith, Dannmos |
| Ambitious | 秘術ユニットの昇格に必要なレベルが下がる | Kahd |
| Aspect of War（2 種） | 全戦闘ユニット +5%・先制 | Capria, Mahon |
| Conqueror | 戦闘の勝敗で動く文化影響力 +200、同化 | Decius |
| Tolerant | 同化（征服都市の固有要素を使える） | Esirce, Thessalonica |
| Intolerant | 国教を持たず、宗教が広まらない | Kahd |
| Personality Cult | 国教なし、宗教の伝播 −50%、独自の教団 | Risen Emperor |
| Insane | 志向が入れ替わる（bInsane） | Perpentach |
| Magic Resistant | 戦闘ユニットの呪文・属性耐性 +20 | Gosea、蛮族（動物） |
| Magical | 全 21 種のマナ | 蛮族（動物） |
| Ruthless | 無政府 1 ターン、維持費 −30%、文化 −20%、勝利時 10% で奴隷 | — |
| Humanist | 資金 −15%、固有兵種、維持費なしの民兵 | Iram |
| Master of the Mekara | Sluga（改造生物）を作る呪文と指揮官 | Jamal |
| Strategist | 戦闘ユニットに戦術 I | — |
| Deathtouched | 魔法使いと信徒に死霊術、骸骨が近接扱い | — |
| Ice Touched | XML に効果なし | Auric |
| Tyrant | 衛生 −5、全都市に不満を消す記念碑 | Mahon |
| Nightmarish | 幸福 −1、研究 +1、術者に恐怖と衰弱の接触 | Malchavic |
| Barbarian / Foolish / Weak | 蛮族と同盟・研究 −10% / 研究 −25% / ユニットが弱くなる | Foolish と Weak は Braeden |

## 固有志向（Emergent、23 系統 × 3 段階）

各段階の欄は、その段階の XML に書かれた内容。

| 系統（指導者） | I | II | III | 点がたまる行動 |
|---|---|---|---|---|
| Dominant（Elijah） | 敵を支配して従わせる | 建物「真理省」 | 支配の上位昇進。吸血鬼は摂食で指揮 I〜III | 精神マナ、捕獲、摂食 |
| Egalitarian（Yakut） | 幸福 +3、食料 3 以上のタイルに +1、資金 −10% | 騎兵が強化・移動 +1 | 専門家に幸福と資金、文化 +10 | 小屋、幸福と衛生の建物、自由の社会制度 |
| Syncretist（Sauros） | 2 文明の信徒と建物 | 司祭 | 高位司祭 | 火・肉体マナ、異教寺院、生贄 |
| Hydromancer（Lorelei） | 水マナ、都市防御の波 | 水車に生産 +1、水の精霊 | 水車の産出増、海で隠密 | 水の呪文、海の領有 |
| Illusionist（Nojah） | 幻影の召喚が強化 | 建物「幻影地区」 | 都市呪文 Illutopia | 精神マナ、幸福の建物、文化 |
| Instructor（Tethira） | 生産ユニットに無料昇進、司令所 | 士官学校 | 別館 | 司令所、レベルアップ、徒弟制 |
| Lycanthropic（Duin） | 人狼化、噛みつきの呪文、戦死者が食料に | 戦闘で経験値 | 噛みつきの死亡リスクなし | 人狼の増加と戦果 |
| Necromancer（Naxus） | 死マナ、召喚した死者が強化 | アンデッドが死マナで成長 | リッチ上限 +4 | 死マナ、死霊の召喚 |
| Graveleech（Churel） | 全ユニットがアンデッド | 敵をアンデッド化 | 都市の住民を不死にする儀式 | 死マナ、死霊の召喚 |
| Soul Binder（Waldrun） | 撃破で 33% の亡霊兵 | 新しい召喚呪文 | 大魔道士の変身 | 死・影マナと呪文 |
| Skiamancer（Rivanna） | 影の召喚、森の守護者 | 幻影が強化 | 魔道士が不可視 | 影マナと呪文 |
| Haunted Strategist（Ophelia） | 大将軍 +50%、戦術と教練 | さらに +50%、軍事生産 +25%、アップグレード −25% | さらに +50%、指揮官の昇進 | 戦闘、指揮官、軍事技術 |
| Scorched Earth（Hafgan） | 征服都市を焼く、火無効、炎が広がる | 略奪と都市攻撃の強化 | 炎のタイルに産出 | 略奪、破壊、火の呪文 |
| Slaver（Athel） | 資金 +10%、奴隷の獲得 | 犯罪者の奴隷化 | 人口による緊急生産 +50% | 奴隷、奴隷制 |
| Spiderkin（Corane） | 蜘蛛が増える（維持費 +20%、偉人 −10%） | 蜘蛛に種族昇進 | 一般兵にも | 蜘蛛の戦果 |
| Demon of the Deep（Blackheart） | 敵船を拿捕して溺死兵に | 船の砲撃強化 | 上位の兵に変換 | 拿捕、深海の宗教 |
| Theocratic（Gaius） | 信徒の強化、国教で聖職者 +1 | テンプル騎士の昇進 | 専門家の追加、昇進と呪文 | 寺院、異端審問 |
| Veinhunter（Reorx） | 銅・鉄・ミスリルが見える、鉱脈発見 | 生産 2 以上のタイルに +1 | ミスリルと火薬で全軍強化 | 鉱山、鉱物資源 |
| Virtuous Pirate（Mordmorgan） | 船が国籍を隠す | 戦闘後回復、蛮族討伐で交易相手の好感 | 移動 +1、拿捕、交易の産出増 | 港・灯台、善の行い |
| Caretaker（Zaria） | 衛生 +6、衛生兵、固有兵（維持費 +10%） | 幸福 +2、精神マナ | 治療師の無料化、固有兵の上限増 | 幸福と衛生の建物 |
| Reckless（Tya） | 魔法使いが高位の術を持つが裏切りうる | 効果なし | 効果なし | 魔法使いの生産 |
| Opportunistic（Emma） | 勝利で収入、維持費 −10% | 効果なし | 効果なし | 条件なし |
| Treacherous（Thanatos） | 暗殺系に毒 | 効果なし | 効果なし | 条件なし（イベントで付与あり） |

「効果なし」は XML と Python に何も見つからなかったもの。DLL に直接書かれている可能性は残る。

## 文明志向

| 志向 | 文明 | 効果 |
|---|---|---|
| Agnostic | Grigori | 国教を持てない |
| Cold Blooded | Cualli | 無政府は最大 1 ターン、国教なし |
| Fallow | Infernal | 食料と衛生が不要 |
| Reborn | Scions | 食料が不要、幽霊の土地が広がる |
| Feral | Archos, Doviello | 動物と共存、偉人 −20% |
| Horde → Civilized | Clan of Embers | 蛮族と同盟、研究 −10% → 研究 +20% |
| Horselord | Hippus | 騎兵の昇進、傭兵が安い・貸し出し |
| Thrifty | Khazad | 開始資金、維持費とアップグレード −30% |
| Mechanic | Mechanos | 国教なし、攻城兵器が精製マナで成長 |
| Merchant | Malakim | 衛生 +2、資金 +15%、交易路から食料 |
| Regimented | Bannor | 衛兵の昇進、余剰生産の活用 |
| Enslavers | Mekara | 全ユニットが 30% で奴隷を獲得 |
| Sinister | Svartalfar | 斥候と暗殺系の昇進 |
| Sprawling | Kuriotates | 幸福 +3、都市は 3 つまで（都市が広い） |
| Sundered | Sheaim | 魔法使いに不浄耐性、召喚物が強化 |
| Undying | D'tesh | 食料・衛生・幸福が不要、都市上限 6、偉人 −50%、大魔道士 +4・リッチ −4 |
| Wanderer | Austrin | 斥候に Adventurer |
| Hidden | Sidar | 霧が出る、交易路の商業 −90% |
| Educated | Dural | 専門家が衛生 +1、労働者が各宗教の施設を建てる |
| Craftmaster I〜III | Luchuirp | ゴーレムの移動 → 装甲と再利用で文化 → 自己修復 |
| Demonic Hate | 蛮族（悪魔） | 常に暴走 |

文明志向なし: Amurites, Balseraphs, Calabim, Chislev, Elohim, Illians, Lanun, Ljosalfar, Mazatl, Dao, Goblin, Mercurians

## 守り手（Keepers、34、Elohim 専用）

世界の名所を領有している間だけ得る。最大 30 まで重ねられる。善・中立と悪で効果が変わるものがある。

| 名所 | 効果 |
|---|---|
| Yggdrasil（世界樹） | 食料 3 以上のタイルに +1 |
| Standing Stones | 生産 3 以上のタイルに +1 |
| Seven Pines | 平和時に研究と文化 +10% |
| Remnants of Patria | 距離の維持費 −20% |
| Mount Kalshekk | ジャングルに食料・生産・商業 +1 |
| Mirror of Heaven | オアシスに食料・商業 +1、視界 +1 |
| Aifon Isle | 交易路の商業 +25% |
| Majen's Workshop | 幸福 +1、文化 +1 |
| Bair of Lacuna | 儀式の生産 +20% |
| Odio's Prison | 戦闘で経験値 |
| Guardian | 無料の守護者の建物、雷耐性 |
| Pool of Tears | 衛生 +4、毒耐性 |
| Letum Frigus | ツンドラに食料 +1・タイガに生産 +1、冷気耐性 |
| Pyre of the Seraphic | 灼熱の砂に生産・商業 +1、火耐性（悪は対天使） |
| Rinwell | 湿地と浅瀬に食料 +1、上陸攻撃、不浄耐性 |
| Grave of Asmoday | 荒廃地形 3 種に全産出 +1、巻き添え攻撃（悪は強化） |
| Well of Souls | 荒れ地に全産出 +1、対アンデッド（悪は死属性） |
| Tower of Eyes | 捕獲されない、呪文耐性 |
| Tomb of Sucellus | 回復が速い |
| Sirona's Beacon | 善の信徒が精神マナで成長 |
| Ring of Carcer | 経験値 +15%、火マナで成長 |
| Maelstrom | 船と暗殺系に移動 +1 |
| Clockwork Tower | 攻城兵器に魔法無効と遠隔攻撃 |
| Foxford | 先制、近接・動物に +25% |
| Dragon Bones | 対獣 +25%、獣を捕獲 |
| Cliffs of Tali | 撤退率 +25% |
| Broken Sepulcher | 敵の撤退率 −25%、死耐性 |
| Bradeline's Well | 対悪魔 +20%（悪は先制と不浄属性） |
| Abaddon's Pit | 陣地ボーナス 2 倍と視界（悪は対天使） |
| Carnivean's Camp | 撤退率 +25% |
| Badb's Blizzard | 術者と暗殺系に冷気属性 |
| Whispering Wood | 隠密の看破 +3 |
| 浄化された Bradeline's Well | 経験値が自然に増える（上の井戸の浄化版） |
| 開かれた Well of Souls | 上と同じ経験値の昇進（浄化版） |

## そのほか

| 分類 | 内容 |
|---|---|
| 悪魔の契約（7、Infernal の指導者） | 術者に戦闘時の状態異常か召喚＋マナの術、固有ユニットと固有建物。Hyborem（解体・Balor）、Meresin（疫病・イナゴ）、Ouzza（麻痺・肉ゴーレム）、Lethe（亡霊化・デスナイト）、Judecca（錆・魔女）、Statius（離反・堕天使）、Sallos（魅了・サキュバス） |
| Kahd の分岐（2） | 2000 点で Oghma（Intolerant が Spiritual に変わる）か Mammon に進み、固有ユニットを得る |
| 道教（2、Dao の指導者） | 水と土、または火と風のマナ。国教なし |
| 共和制用（8） | 基本志向の表示専用の写し |
