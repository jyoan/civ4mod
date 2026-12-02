# 公開版に必要なグラフィック

3D モデルは今回は作らない（既存のものを流用する）。用意するのはボタンと指導者の一枚絵だけ。

## 仕様

| 種類 | サイズ | 形式 | 実例 |
|---|---|---|---|
| ボタン（昇進・社会制度・ユニット・任務など） | 64×64 | DDS DXT5（アルファあり）、ミップマップなし | `GodsOfOld_Religion/An.dds` |
| 指導者の一枚絵 | 512×512 | DDS DXT1、ミップマップなし | `Leaderheads/Charlemagne_Scenario/Eleanor.dds` |
| 旗 | 128×128 | DDS DXT5、ミップマップ 3 | `TeamColor/FlagDECAL_Neustria.dds` |

- 置き場所: `Assets/Art/Interface/Buttons/<分類>/<名前>.dds`。XML の `<Button>` には、`Art/Interface/Buttons/...` のパスを 1 つだけ書く（アトラス形式の `,a,b,x,y` にはしない）
- ボタンの絵柄: 本体に合わせて、枠と外周の数ピクセルは透明にし、暗い背景にはっきりした図柄を 1 つ置く。昇進は丸い枠、社会制度は四角の枠が既存の作りに近い
- 変換: PNG → DDS は GIMP（DDS プラグインが標準で入っている）、paint.net、または NVIDIA Texture Tools で行う

## 一覧

### A. 昇進（32）

| Type | 今の流用 | 図柄の案 |
|---|---|---|
| PROMOTION_BUSHIDO | Commando | 刀 |
| PROMOTION_FLOWER_WAR | Shock | 黒曜石の剣と花 |
| PROMOTION_LONGSHIP | Navigation1 | ロングシップの竜頭 |
| PROMOTION_SEA_RAIDER | Amphibious | 斧と波 |
| PROMOTION_RAIDING | Combat5 | 燃える村 |
| PROMOTION_BEDOUIN | Mobility1 | ラクダ |
| PROMOTION_VOC | Navigation2 | VOC の組み文字 |
| PROMOTION_LETTERS_OF_MARQUE | Sentry | 封蝋付きの書状 |
| PROMOTION_ALPS | Guerilla1 | 雪山と象 |
| PROMOTION_RECONQUISTA | CityRaider1 | 十字と城 |
| PROMOTION_EXPLORER_KING | Commando | 羅針盤と王冠 |
| PROMOTION_SUN_NEVER_SETS | Amphibious | 太陽と地球 |
| PROMOTION_ROYAL_NAVY | Navigation1 | 錨と王冠 |
| PROMOTION_DRUID_FOREST | Woodsman1 | ヤドリギとオーク |
| PROMOTION_VAE_VICTIS | CityRaider1 | 剣と天秤 |
| PROMOTION_RANKS | Formation | 整列した盾 |
| PROMOTION_ART_OF_WAR | Combat3 | 竹簡 |
| PROMOTION_MOHIST_DEFENSE | Combat3 | 城壁と盾 |
| PROMOTION_BULL_HORNS | Flanking2 | 牛の角（包囲の陣形） |
| PROMOTION_GRANDE_ARMEE | Mobility1 | 鷲の軍旗 |
| PROMOTION_GOLDEN_EMPIRE | Combat1 | 金の太陽 |
| PROMOTION_VALOR | Combat5 | 勲章 |
| PROMOTION_DELAWARE | Amphibious | 小舟と川 |
| PROMOTION_BLUE_WATER | Navigation1 | 外洋の波 |
| PROMOTION_FINE_HORSES | Flanking1 | 馬の頭 |
| PROMOTION_REVENGE_QUEEN | Combat5 | 女王の冠と剣 |
| PROMOTION_BRANDENBURG_MIRACLE | Combat5 | 黒い鷲 |
| PROMOTION_SONS_OF_LIBERTY | Combat5 | 自由の帽子 |
| PROMOTION_FORCED_LABOR | Flanking1 | 鍬と鎖 |
| PROMOTION_REVOLUTIONARY_FERVOR | Combat1 | 三色の花形帽章 |
| PROMOTION_COALITION | Combat5 | 重ねた旗 |
| PROMOTION_LIBERATOR | CityRaider1 | ロレーヌ十字 |

### B. 社会制度（2）

| Type | 今の流用 | 図柄の案 |
|---|---|---|
| CIVIC_GREAT_LEAP | State_Property | 溶鉱炉と赤い星 |
| CIVIC_SAKOKU | Mercantilism | 閉じた港と出島 |

### C. ユニットのボタン（3D は流用、ボタンだけ作る）

| Type | 3D の流用元 | 図柄の案 |
|---|---|---|
| UNIT_CONFUCIUS | 預言者 | 孔子の肖像 |
| UNIT_HAN_FEIZI | 商人 | 韓非の肖像 |
| UNIT_SUN_WU | 技術者 | 孫武の肖像 |
| UNIT_MOZI | 技術者 | 墨子の肖像 |
| UNIT_LAOZI | 預言者 | 老子と牛 |
| UNIT_ZOU_YAN | 科学者 | 鄒衍と陰陽 |
| UNIT_ZHANG_YI | （未確認） | 張儀の肖像 |
| UNIT_WANGARA_TRADER | 商人 | 金の砂袋を持つ商人 |
| UNIT_CHEKIST | 古代のスパイ | 黒い革コートの男 |
| UNIT_PALADIN | 大将軍 | 騎士と剣 |
| UNIT_AZTEC_MACEHUALLI | 労働者 | 鍬を持つ農民 |
| UNIT_EXECUTIVE_VOC | ガレオン船 | VOC の旗の船 |

ユニットのボタンは今も空欄にはならないので、優先度は低い。

### D. 専門家（6、都市画面のアイコン）

SPECIALIST_CONFUCIUS / HAN_FEIZI / SUN_WU / MOZI / LAOZI / ZOU_YAN。今は偉人の専門家のアイコン（`MainScreen/CityScreen/Great_*.dds`）を流用している。C の肖像を縮小して使う。元のアイコンのサイズは、作る前に確かめる。

### E. 諜報任務・命令・呪文（ボタンが無い、または流用）

| Type | 今 | 図柄の案 |
|---|---|---|
| ESPIONAGEMISSION_KILL_GREAT_PERSON | なし | 短剣と星 |
| ESPIONAGEMISSION_KIDNAP_GREAT_PERSON | なし | 袋と星 |
| ESPIONAGEMISSION_SUBVERT_CIVIC | なし | 割れた巻物 |
| ESPIONAGEMISSION_SUBVERT_RELIGION | なし | 割れた聖印 |
| ESPIONAGEMISSION_CHEKA_CITY_POISON_WATER | なし | 毒の瓶と井戸 |
| ESPIONAGEMISSION_CHEKA_CITY_UNHAPPINESS | なし | 怒った顔とビラ |
| COMMAND_CAST | なし | 光る手 |
| SPELL_LIANHENG | ProcessResearch | 結んだ紐（連衡） |
| SPELL_ISSUE_LETTERS_OF_MARQUE | Sentry | 書状を渡す手 |
| SPELL_RETURN_LETTERS_OF_MARQUE | Sentry | 破れた書状 |

### F. 建設・プロジェクト・企業・資源

| Type | 今の流用 | 図柄の案 |
|---|---|---|
| BUILD_NILE_CANAL_NORTH / EAST / SOUTH / WEST | 農場 | 運河と方角の矢印（4 枚） |
| PROJECT_TORDESILLAS | 光学 | 子午線の引かれた地球儀 |
| BUILDING_TORDESILLAS_VIOLATION | （裁判所） | 破れた条約書 |
| CORPORATION_VOC / BUILDING_CORPORATION_VOC | 企業の汎用 | VOC の組み文字 |
| BONUS_FAMOUS_HORSE | 馬 | 金の馬具を付けた馬（資源のボタンだけ） |

### G. 指導者・文明

| 項目 | 内容 |
|---|---|
| LEADER_KING（宗主国の国王） | 512×512 の一枚絵。ジョージ 3 世の肖像のイメージ。ボタン（64×64）も同じ絵から作る |
| シャルルマーニュのチーム文明（6） | 本体の `Charlemagne_Scenario`・`Charlemagne_Atlas.dds`・`FlagDECAL_*.dds` を、同じパスで Mod の `Assets/Art` にコピーして含める（英語版でも確実に表示させるため） |

## 枚数

| 分類 | 枚数 |
|---|---|
| 昇進 | 32 |
| 社会制度 | 2 |
| ユニット | 12 |
| 専門家 | 6（C から流用） |
| 諜報任務・命令・呪文 | 10 |
| 建設・プロジェクト・企業・資源 | 9 |
| 国王 | 1＋ボタン |
| 合計（新しく描く枚数） | 約 66 |

## プロンプト

SDXL を想定している。共通の部分は固定し、`{subject}` だけを替える。ChatGPT などで作るときは、共通の部分と題材を 1 つの文にまとめて渡す。

### 共通（ボタン）

- Positive: `game icon, {subject}, single object, centered, bold silhouette, painterly, oil painting style, rich colors, dramatic rim lighting, dark vignette background, high contrast, readable at small size, no text, no border`
- Negative: `text, letters, watermark, signature, frame, border, multiple objects, cluttered, busy background, photo, blurry, low contrast, cropped`
- 設定の目安: 1024×1024、シードを固定する。気に入った 1 枚ができたら、それを参照にして残りを作る（IP-Adapter または img2img、denoise 0.5 前後）
- 色の系統の目安: 昇進は赤みのある金、社会制度は青みのある灰、諜報任務は暗い緑、肖像は茶系。背景の色を分類ごとに揃えると、ゲーム内で見分けやすい

### 共通（肖像のボタン・一枚絵）

- Positive: `oil painting portrait, {subject}, bust, facing three-quarter, museum painting, soft chiaroscuro lighting, dark plain background, detailed face, no text`
- Negative: 共通（ボタン）と同じものに `modern clothing, smile, cartoon` を足す

### A. 昇進

| Type | {subject} |
|---|---|
| PROMOTION_BUSHIDO | a katana in its sheath with a red silk cord |
| PROMOTION_FLOWER_WAR | an Aztec obsidian macuahuitl crossed with a marigold flower |
| PROMOTION_LONGSHIP | a carved Viking dragon-head prow |
| PROMOTION_SEA_RAIDER | a bearded axe over a breaking sea wave |
| PROMOTION_RAIDING | a burning thatched village hut |
| PROMOTION_BEDOUIN | a desert camel in profile with a rider's lance |
| PROMOTION_VOC | a Dutch East India Company merchant ship flag on a mast |
| PROMOTION_LETTERS_OF_MARQUE | a rolled parchment letter with a red wax seal |
| PROMOTION_ALPS | a war elephant before snowy mountain peaks |
| PROMOTION_RECONQUISTA | a red cross banner above a castle tower |
| PROMOTION_EXPLORER_KING | a brass compass rose under a golden crown |
| PROMOTION_SUN_NEVER_SETS | a golden sun rising behind a globe |
| PROMOTION_ROYAL_NAVY | a ship's anchor with a royal crown |
| PROMOTION_DRUID_FOREST | a sprig of mistletoe on an oak branch |
| PROMOTION_VAE_VICTIS | a sword thrown onto a balance scale |
| PROMOTION_RANKS | a row of overlapping round shields |
| PROMOTION_ART_OF_WAR | an open ancient Chinese bamboo scroll |
| PROMOTION_MOHIST_DEFENSE | a fortified wooden city gate with a shield |
| PROMOTION_BULL_HORNS | a pair of curved bull horns |
| PROMOTION_GRANDE_ARMEE | a golden Napoleonic eagle standard |
| PROMOTION_GOLDEN_EMPIRE | a radiant golden sun disc |
| PROMOTION_VALOR | a bronze military medal on a ribbon |
| PROMOTION_DELAWARE | a small rowboat crossing an icy river |
| PROMOTION_BLUE_WATER | a tall deep blue ocean wave |
| PROMOTION_FINE_HORSES | a noble horse head with a braided mane |
| PROMOTION_REVENGE_QUEEN | a queen's crown pierced by a sword |
| PROMOTION_BRANDENBURG_MIRACLE | a black eagle with spread wings |
| PROMOTION_SONS_OF_LIBERTY | a red liberty cap on a pole |
| PROMOTION_FORCED_LABOR | a wooden hoe bound with an iron chain |
| PROMOTION_REVOLUTIONARY_FERVOR | a blue white and red cockade |
| PROMOTION_COALITION | several crossed national banners |
| PROMOTION_LIBERATOR | a Cross of Lorraine |

### B. 社会制度

| Type | {subject} |
|---|---|
| CIVIC_GREAT_LEAP | a backyard steel furnace with a red star |
| CIVIC_SAKOKU | a closed Japanese harbor with a fan-shaped artificial island |

### C. ユニット（肖像は「肖像」の共通を使う）

| Type | {subject} |
|---|---|
| UNIT_CONFUCIUS | Confucius, elderly Chinese sage with a long beard and scholar's robe |
| UNIT_HAN_FEIZI | Han Feizi, stern Chinese legalist scholar holding a bamboo scroll |
| UNIT_SUN_WU | Sun Tzu, ancient Chinese general in bronze armor |
| UNIT_MOZI | Mozi, ancient Chinese engineer in plain hemp clothes |
| UNIT_LAOZI | Laozi, old Taoist sage riding an ox |
| UNIT_ZOU_YAN | Zou Yan, Chinese philosopher with a yin-yang disc |
| UNIT_ZHANG_YI | Zhang Yi, Chinese diplomat in an official's hat |
| UNIT_WANGARA_TRADER | a West African Wangara merchant holding a bag of gold dust |
| UNIT_CHEKIST | a Soviet secret policeman in a black leather coat |
| UNIT_PALADIN | a Carolingian knight with a sword and a cross shield |
| UNIT_AZTEC_MACEHUALLI | an Aztec commoner farmer holding a digging stick |
| UNIT_EXECUTIVE_VOC | a Dutch merchant in a black hat and white collar |

UNIT_WANGARA_TRADER 以降の 5 つは、肖像の共通を使い、`bust` を `half body` に替える。

### E. 諜報任務・命令・呪文

| Type | {subject} |
|---|---|
| ESPIONAGEMISSION_KILL_GREAT_PERSON | a dagger stabbing a golden star |
| ESPIONAGEMISSION_KIDNAP_GREAT_PERSON | a tied sack with a golden star glowing inside |
| ESPIONAGEMISSION_SUBVERT_CIVIC | a torn parchment law scroll |
| ESPIONAGEMISSION_SUBVERT_RELIGION | a cracked golden holy symbol |
| ESPIONAGEMISSION_CHEKA_CITY_POISON_WATER | a green poison bottle over a stone well |
| ESPIONAGEMISSION_CHEKA_CITY_UNHAPPINESS | scattered propaganda leaflets and an angry fist |
| COMMAND_CAST | an open hand emitting soft golden light |
| SPELL_LIANHENG | two hands tied together with a red cord |
| SPELL_ISSUE_LETTERS_OF_MARQUE | a hand giving a sealed parchment letter |
| SPELL_RETURN_LETTERS_OF_MARQUE | a torn sealed parchment letter |

### F. 建設・プロジェクト・企業・資源

| Type | {subject} |
|---|---|
| BUILD_NILE_CANAL_* | an irrigation canal through desert sand（同じ 1 枚に、後から北・東・南・西の矢印を合成する） |
| PROJECT_TORDESILLAS | an antique globe divided by a red meridian line |
| BUILDING_TORDESILLAS_VIOLATION | a torn treaty document with broken wax seals |
| CORPORATION_VOC | a stack of spice sacks and a Dutch merchant ship |
| BONUS_FAMOUS_HORSE | a horse wearing a golden bridle and harness |

VOC の組み文字は AI が崩すので、生成した絵に後から合成する。

### G. 国王（512×512）

- Positive: `oil painting portrait of a late 18th century British king, powdered white wig, red coronation robe with ermine collar, Order of the Garter sash, crown on a table beside him, half body, regal pose, Allan Ramsay style, dark background`
- 縮小して 64×64 のボタンも作る
