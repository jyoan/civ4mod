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

### C. ユニットのボタン（完了。3D は流用、ボタンだけ作る）

ボタンは `Art/Interface/Buttons/Units/<Type>.dds`。共有の ArtDefine は変えず、ユニットごとに専用の定義（時代でモデルが変わるものは `_EARLY`・`_MIDDLE`・`_LATE`）を複製して、ボタンだけを差し替えた。

| Type | 3D の流用元 | 図柄の案 |
|---|---|---|
| UNIT_CONFUCIUS | 預言者 | 孔子の肖像 |
| UNIT_HAN_FEIZI | 商人 | 韓非の肖像 |
| UNIT_SUN_WU | 技術者 | 孫武の肖像 |
| UNIT_MOZI | 技術者 | 墨子の肖像 |
| UNIT_LAOZI | 預言者 | 老子と牛 |
| UNIT_ZOU_YAN | 科学者 | 鄒衍と陰陽 |
| UNIT_ZHANG_YI | 古代のスパイ / スパイ | 張儀の肖像 |
| UNIT_WANGARA_TRADER | 商人 | 金の砂袋を持つ商人 |
| UNIT_CHEKIST | 古代のスパイ | 黒い革コートの男 |
| UNIT_PALADIN | 大将軍 | 騎士と剣 |
| UNIT_AZTEC_MACEHUALLI | 労働者 | 鍬を持つ農民 |
| UNIT_EXECUTIVE_VOC | ガレオン船 | VOC の旗の船 |

### D. 専門家（完了。6、都市画面のアイコン）

SPECIALIST_CONFUCIUS / HAN_FEIZI / SUN_WU / MOZI / LAOZI / ZOU_YAN。C の肖像から作った。

- `<Button>`: `Art/Interface/Buttons/Specialists/<Type>.dds`（ボタンの仕様どおり非圧縮）
- `<Texture>`（都市画面の右側に 24×24 で出る）: `Art/Interface/MainScreen/CityScreen/<Type>.dds`。**64×64・DXT3・ミップマップなし（4,224 バイト）**。非圧縮の RGBA32 にすると、都市画面を開いた時点で強制終了する

### E. 命令・呪文（完了。諜報任務は元のゲームにも個別のアイコンが無いので作らない。COMMAND_CAST はボタンが表示されないので作らない）

| Type | 今 | 図柄の案 |
|---|---|---|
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
| LEADER_KING（宗主国の国王） | 完了。ジョージ 3 世の肖像のイメージの 2D の絵で、表情 2 枚（`Art/LeaderHeads/King/King_Happy.dds`・`King_Angry.dds`）を態度で切り替える。BtS の教皇の `HisHoliness.nif` を複製して使う（板を縦に 3% 伸ばし、画面上端の赤い線を消した）。ボタン（64×64）は `Art/Interface/Buttons/LeaderHeads/LEADER_KING.dds` |
| シャルルマーニュのチーム文明（6） | 完了。本体の `Charlemagne_Scenario` の指導者の絵 6 枚（アキテーヌはワイファリウスで `Anglo_Saxon.dds`）・`Charlemagne_Atlas.dds`・`FlagDECAL_*.dds` 6 枚を、同じパスで Mod の `Assets/Art` にコピーした（英語版でも確実に表示させるため） |

## 枚数

| 分類 | 枚数 |
|---|---|
| 昇進 | 32（完了） |
| 社会制度 | 2（完了） |
| ユニット | 12（完了） |
| 専門家 | 6（C から流用。完了） |
| 命令・呪文 | 3（完了） |
| 建設・プロジェクト・企業・資源 | 9（完了） |
| 国王 | 2＋ボタン（完了） |
| 合計（新しく描く枚数） | 約 60 |

## プロンプト

SDXL を想定している。共通の部分は固定し、`{subject}` だけを替える。ChatGPT などで作るときは、共通の部分と題材を 1 つの文にまとめて渡す。

### 共通（ボタン）

- Positive: `game icon, {subject}, single object, centered, bold silhouette, painterly, oil painting style, rich colors, dramatic rim lighting, dark vignette background, high contrast, readable at small size, no text, no border`
- Negative: `text, letters, watermark, signature, frame, border, multiple objects, cluttered, busy background, photo, blurry, low contrast, cropped`
- 設定の目安: 1024×1024、シードを固定する。気に入った 1 枚ができたら、それを参照にして残りを作る（IP-Adapter または img2img、denoise 0.5 前後）
- 色の系統の目安: 昇進は赤みのある金、社会制度は青みのある灰、肖像は茶系。背景の色を分類ごとに揃えると、ゲーム内で見分けやすい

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

### E. 命令・呪文

| Type | {subject} |
|---|---|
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

### G. 国王（完了）

- 形式: 512×512、DXT1、ミップマップなし（131,200 バイト）。2 枚は表情以外を完全に同じにする（透明度で混ぜて表示される）
- 会話画面では縦に約 1.29 倍伸びて表示されるので、512×660 の縦長の絵を描いてから縦だけ縮めて 512×512 にする
- ボタンは縦に縮める前の絵から作る

- Positive: `oil painting portrait of a late 18th century British king, powdered white wig, red coronation robe with ermine collar, Order of the Garter sash, crown on a table beside him, half body, regal pose, Allan Ramsay style, dark background`
- 縮小して 64×64 のボタンも作る

## H. フン（2026-12-08 に依頼。同日に接続して確認。昇進 5 枚と旗の変換はリテイク）

`civ-design` の新しい文明フン（指導者アッティラ）の分。接続: 作業・プロジェクト・昇進・呪文は `<Button>` を 1 本のパスに、固有ユニットは専用の `ART_DEF_UNIT_HUN_HORSE_ARCHER`・`_KNIGHT`（弓騎兵・騎士の複製）、文明は `ART_DEF_CIVILIZATION_HUNS`（ボタンと旗）、指導者は `ART_DEF_LEADER_ATTILA`。会話の絵は国王の `Art/LeaderHeads/King/` のモデル一式（板を 3% 伸ばした `HisHoliness.nif` と kfm・kf）を `Art/LeaderHeads/Attila/` に複製し、nif の中のテクスチャ名を `Attila_Happy.dds`・`Attila_Angry.dds` に替えた（名前が 2 文字長いので、文字列の前の長さも書き換えた。20.0.0.4 の nif にはブロックの大きさの表がないので、ずれても読める）。仕様（サイズ・形式・置き場所）は上の「仕様」と同じ。XML の `<Button>` の差し替えと、ユニット・文明・指導者の ArtDefine の複製は Claude が行うので、Codex は画像ファイルだけを置く。

### 一覧（33 枚＋指導者の一枚絵）

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| BUILD_HUN_FARM / FISHING_BOATS / WHALING_BOATS / PASTURE / MINE / WELL / OFFSHORE_PLATFORM / QUARRY / LUMBERMILL / PLANTATION / CAMP / WINERY（12 枚） | `Buttons/Builds/` | 本体の各作業のボタン | **本体の同じ作業のボタンに、共通の印を合成する**（下の「施設の印」）。元のボタンはアトラス `Actions_Builds_LeaderHeads_Specialists_Atlas.dds` から切り出す（`tools/image/extract_button_templates.py`） |
| PROJECT_HUN_MIGRATE_NORTH / NORTHEAST / EAST / SOUTHEAST / SOUTH / SOUTHWEST / WEST / NORTHWEST（8 枚） | `Buttons/Projects/` | 開拓者 | 共通の絵 1 枚に、8 方向の矢印を後から合成する（ナイルの運河と同じ作り方） |
| PROMOTION_SCOURGE_MOUNTED / MELEE / ARMOR（3 枚） | `Buttons/Promotions/` | 戦闘 I | 共通の鞭の図柄に、兵科の小さな印（馬の頭・剣・戦車）を添える。3 枚の構図と色を揃える |
| PROMOTION_HUN_RAIDER | `Buttons/Promotions/` | 突撃 | 昇進のプロンプト |
| PROMOTION_HUN_DISGUISE | `Buttons/Promotions/` | 待ち伏せ | 昇進のプロンプト |
| SPELL_HUN_DISGUISE / SPELL_HUN_REVEAL（2 枚） | `Buttons/Spells/` | 待ち伏せ・見張り | 2 枚で対になる構図にする |
| UNIT_HUN_HORSE_ARCHER / UNIT_HUN_KNIGHT（2 枚） | `Buttons/Units/` | 弓騎兵・騎士 | 肖像の共通（`bust` を `half body` に替える） |
| LEADER_ATTILA（ボタン） | `Buttons/LeaderHeads/` | チンギス・ハーン | 一枚絵から作る |
| アッティラの一枚絵（2 枚: `Art/LeaderHeads/Attila/Attila_Happy.dds`・`Attila_Angry.dds`） | `Art/LeaderHeads/Attila/` | チンギス・ハーン | G の国王と同じ形式と手順（512×660 で描いて縦だけ 512 に縮める。2 枚は表情以外を完全に同じにする） |
| FlagDECAL_Huns.dds（旗） | `Art/Interface/TeamColor/` | モンゴル | 本体の `FlagDECAL_*.dds` と同じ作り（白い図柄、ほかは透明。チームの色はゲームが付ける） |
| CIVILIZATION_HUNS（文明のボタン） | `Buttons/Civilizations/` | モンゴル | 旗の図柄を、本体の文明のボタンと同じ見た目の 64×64 にする |

### 施設の印（BUILD_HUN_* の 12 枚）

- 目的: 本体の施設と見分けがつき、「使い続けると土地が荒れて施設が変わる（収奪する）」施設だと分かること
- 図柄: ひび割れた乾いた大地の上に、馬のひづめの跡を 1 つ。赤茶色から黒の暗い色で、縁に明るい輪郭を付ける
- 位置と大きさ: 右下の隅に、ボタンの約 3 分の 1（直径 20〜24 px 程度）。元の図柄の主要な部分を隠さない
- 12 枚すべてで、印の絵・位置・大きさを完全に同じにする（印の PNG を 1 枚作って重ねる）

### プロンプト（{subject}。共通の部分は上の「共通（ボタン）」「共通（肖像のボタン・一枚絵）」、昇進は `art-src/prompts/promotion.md`）

| Type | {subject} |
|---|---|
| 施設の印 | a hoof print stamped into dry cracked earth, dark reddish brown, small round emblem |
| PROJECT_HUN_MIGRATE_* | a Hunnic felt tent loaded on a horse-drawn wooden wagon crossing the open steppe |
| PROMOTION_SCOURGE_MOUNTED | a coiled horseman's whip beside a horse head |
| PROMOTION_SCOURGE_MELEE | a coiled horseman's whip beside a short iron sword |
| PROMOTION_SCOURGE_ARMOR | a coiled horseman's whip beside a tank silhouette |
| PROMOTION_HUN_RAIDER | a recurved Hunnic composite bow over a galloping horse |
| PROMOTION_HUN_DISGUISE | a horseman's face hidden behind a dark cloth veil |
| SPELL_HUN_DISGUISE | a hand pulling a dark hood down over a rider's face |
| SPELL_HUN_REVEAL | a hand pulling a dark hood back to reveal a rider's face |
| UNIT_HUN_HORSE_ARCHER | a Hunnic horse archer drawing a recurved composite bow at full gallop, fur cap, leather armor |
| UNIT_HUN_KNIGHT | a Hunnic heavy cavalryman in lamellar armor with a lance and a long sword |
| LEADER_ATTILA | oil painting portrait of Attila the Hun, 5th century steppe king, broad face, dark beard, fur-trimmed caftan with gold plaques, gold diadem, stern gaze, half body, dark background |
| FlagDECAL_Huns | a stylized galloping horse in profile, flat white silhouette, heraldic, no background |

- アッティラの怒りの表情: 同じ絵で、眉を寄せて口を引き結んだ表情にする（`Attila_Angry`）
- 指導者の絵は G の国王と同じく、`HisHoliness.nif` の複製で表示する（Claude が用意する）

### リテイク（2026-12-08 に依頼。昇進 5 枚と旗）

ゲーム内で確かめたところ、神の鞭の 3 枚と草原の略奪者は 64 px で何の絵か分かりにくかった（細い編み目の茶色い鞭や、細部の多い金の馬が、暗い青の地に埋もれる。兵科の印も小さすぎる）。国籍秘匿は、ほかの MOD でよく使われる海賊旗にする。ファイル名と置き場所は今と同じで、上書きする（XML の変更は要らない）。

**昇進のアイコンを簡略にする規則**（このリテイクと、今後のすべての昇進に適用する。Codex は `art-src/prompts/promotion.md` にも反映する）:

- 図柄は 1 つにする（必要なら兵科などの小さな印を 1 つ足す）。場面・人物・小物を描かない
- 模様や質感（編み目・毛皮・鱗・布のしわ・細かい装飾）を描かない。面は 1〜2 色のべた塗りにして、明るい縁取りと浅い陰影だけを付ける
- 主な色は、地の暗い青とはっきり違う明るい色（金・白・明るい赤など）にする。茶・暗い赤・紺のような地に近い色を主にしない
- いちばん細い部分も、64 px で 4 px 以上の太さにする。32 px に縮めても形が分かるかを確かめる
- 兵科の印は、ボタンの 3 分の 1 以上の大きさにする。白い単色で、図柄と重ならない角に置く

| Type | {subject} | 注意 |
|---|---|---|
| PROMOTION_SCOURGE_MOUNTED / MELEE / ARMOR | a single bold whip cracking in a wide S-shaped curve with a short handle, flat bright gold silhouette | 鞭の絵は 3 枚で完全に同じにして、右下に兵科の印（馬の頭・剣・戦車）を今より大きく白で置く |
| PROMOTION_HUN_RAIDER | a flat silhouette of a galloping horse with one large arrow crossing behind it | 馬は横向きのべた塗り（白または金）。鞍・手綱・たてがみの細部は描かない |
| PROMOTION_HUN_DISGUISE | a black pirate flag with a white skull and crossed bones on a short pole, flat bold silhouette | 黒い旗が地に埋もれないよう、旗に明るい縁取りを付けるか、地を暗い赤にする |

**旗（`FlagDECAL_Huns.dds`）の変換のやり直し**: ゲーム内で馬の輪郭がギザギザに見え、縁にチームの色の段が出た。元の PNG（`art-src/huns/FlagDECAL_Huns.png`、アルファ 256 段階）は問題ないが、DDS のアルファが 0・51・102・153・204・255 の 6 段階しかない（DXT5 の圧縮で、どのブロックも端点 0 と 255 の 6 値の方式になった）。図柄は描き直さず、元の PNG から変換だけをやり直す。

- 形式は本体の旗（`FlagDECAL_Babylon.dds` など）に合わせる: 128×128、**DXT3**（アルファ 4 ビット）、ミップマップは 1×1 まで全部（8 枚）
- RGB は全面を白（255, 255, 255）にする。透明の部分も白にする（元の PNG の透明部分は黒なので、そのまま変換しない）
- 1024 から 128 への縮小は高品質のフィルタ（Lanczos など）で行い、輪郭に 1〜2 px のなめらかなアルファの階調を残す
- 確かめ方: 変換後の DDS を読み戻し、アルファの値が 17 の倍数で 10 種類以上あり、輪郭の 1 px の内側に 6 段階の段（縁取りのような輪）が出ていないこと

## I. バチカン（2026-12-08 に依頼。同日に接続）

`civ-design` の文明バチカン市国（指導者インノケンティウス3世）の分。作業は 6 項目・7 ファイル。仕様と作り方はフン（H）と同じで、ボタンは `AGENTS.md` の形式（非圧縮 A8R8G8B8、64×64、ミップマップなし）。XML の `<Button>` の差し替え、ArtDefine の複製、会話の絵のモデル（nif）の用意は Claude が行うので、Codex は画像ファイルだけを置く。

### 一覧

ボタンは `Assets/Art/Interface/Buttons/` に直接置く。指導者の一枚絵と旗は Codex の書き込み範囲の外なので、`art-src/vatican/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/vatican/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Innocent_Happy.dds / Innocent_Angry.dds（指導者の一枚絵、2 枚） | `art-src/vatican/handoff/Art/LeaderHeads/Innocent/` | シャルルマーニュ | G の国王と同じ形式と手順（512×512、DXT1、ミップマップなし、131,200 バイト。512×660 で描いて縦だけ 512 に縮める。2 枚は表情以外を完全に同じにする） |
| LEADER_INNOCENT（ボタン） | `Buttons/LeaderHeads/` | シャルルマーニュ | 縦に縮める前の一枚絵から作る |
| FlagDECAL_Vatican.dds（旗） | `art-src/vatican/handoff/Art/Interface/TeamColor/` | 神聖ローマ | H の「旗の変換のやり直し」と同じ形式（128×128、DXT3、ミップマップは 1×1 まで全部、RGB は全面が白、Lanczos で縮小）。チームの色（薄い黄色）はゲームが付ける |
| CIVILIZATION_VATICAN（文明のボタン） | `Buttons/Civilizations/` | 神聖ローマ | 旗の図柄を、本体の文明のボタンと同じ見た目にする |
| PROMOTION_CRUSADER（十字軍） | `Buttons/Promotions/` | 戦闘術Ⅰ | 昇進のプロンプト（`art-src/prompts/promotion.md`） |
| BUILDING_VATICAN（固有の使徒宮殿） | `Buttons/Buildings/` | 使徒宮殿 | 共通（ボタン） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Pope Innocent III, early 13th century pope in his late thirties, clean-shaven, narrow face, tall white conical papal tiara with a single gold crown band, white pallium with black crosses over a red chasuble, one hand raised in blessing, half body, solemn and commanding, medieval fresco colors, dark background | 長いひげや三重冠にしない（後の時代の教皇に見える） |
| Innocent_Angry | 同じ絵で、眉を寄せて口を引き結び、見下ろすような厳しい目にする | 祝福の手などの構図は変えない |
| FlagDECAL_Vatican | the two crossed keys of Saint Peter under a papal tiara, flat white silhouette, heraldic, no background | 鍵の歯と輪が 128 px でつぶれない太さにする |
| PROMOTION_CRUSADER | a single large red cross on a white heater shield, flat bold silhouette | レコンキスタ（赤い十字の旗と城の塔）と見分けられるように、旗や塔を描かない |
| BUILDING_VATICAN | the great dome of Saint Peter's Basilica glowing in golden light | 小さくても丸屋根と分かる大きさにする |

## v2 の残りの依頼（J・K・L・N・O・P・Q・R）

2026-12-14 に下の 8 節をまとめて依頼し、同日に接続した（36 ファイル。指導者の一枚絵 7 人分 14 枚、指導者のボタン 7、旗 2、文明 2、ユニット 3、建物 3、建設 3、昇進 2）。指導者の会話の絵は、国王の `HisHoliness.nif` 一式を複製してテクスチャ名を替えたもの。ゲーム内の表示は未確認。

## J. ハワイ（2026-12-14 に依頼。同日に接続済み）

`civ-design` の文明ハワイ王国（指導者カメハメハ1世）の分。作業は 6 項目・7 ファイル。仕様と作り方はフン（H）・バチカン（I）と同じで、ボタンは `AGENTS.md` の形式（非圧縮 A8R8G8B8、64×64、ミップマップなし）。XML の `<Button>` の差し替え、会話の絵のモデル（nif）の用意は Claude が行うので、Codex は画像ファイルだけを置く。文明・ユニット・建物の ArtDefine は専用のもの（`ART_DEF_CIVILIZATION_HAWAII`・`ART_DEF_UNIT_HAWAII_DOUBLE_CANOE`・`ART_DEF_BUILDING_HAWAII_FISHPOND`）が既にあり、画像だけが仮のもの。

### 一覧

ボタンは `Assets/Art/Interface/Buttons/` に直接置く。指導者の一枚絵と旗は Codex の書き込み範囲の外なので、`art-src/hawaii/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/hawaii/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Kamehameha_Happy.dds / Kamehameha_Angry.dds（指導者の一枚絵、2 枚） | `art-src/hawaii/handoff/Art/LeaderHeads/Kamehameha/` | ワイナ・カパック | G の国王と同じ形式と手順（512×512、DXT1、ミップマップなし、131,200 バイト。512×660 で描いて縦だけ 512 に縮める。2 枚は表情以外を完全に同じにする） |
| LEADER_KAMEHAMEHA（ボタン） | `Buttons/LeaderHeads/` | ワイナ・カパック | 縦に縮める前の一枚絵から作る |
| FlagDECAL_Hawaii.dds（旗） | `art-src/hawaii/handoff/Art/Interface/TeamColor/` | 地球（`FlagDECAL_NewEarth.dds`） | H の「旗の変換のやり直し」と同じ形式（128×128、DXT3、ミップマップは 1×1 まで全部、RGB は全面が白、Lanczos で縮小）。チームの色（暗い青緑とレモン色）はゲームが付ける |
| CIVILIZATION_HAWAII（文明のボタン） | `Buttons/Civilizations/` | 小文明 | 旗の図柄を、本体の文明のボタンと同じ見た目にする |
| UNIT_HAWAII_DOUBLE_CANOE（双胴カヌー） | `Buttons/Units/` | ガレー船 | 共通（ボタン） |
| BUILDING_HAWAII_FISHPOND（養魚池） | `Buttons/Buildings/` | 灯台 | 共通（ボタン） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of King Kamehameha I of Hawaii, late 18th century Polynesian warrior king in his forties, powerful build, broad face, brown skin, short dark hair, clean-shaven, crested feather helmet (mahiole) in red and yellow, long golden-yellow feather cloak with red crescents over one bare shoulder, holding a wooden spear, half body, calm and commanding, dark background with a faint sea horizon | 兜の高い飾りが上端で切れないようにする。花の首飾り・アロハシャツ・ティキ像など、観光の絵にしない |
| Kamehameha_Angry | 同じ絵で、眉を寄せて口を引き結び、正面をにらむ目にする | 槍・兜・マントなどの構図は変えない |
| FlagDECAL_Hawaii | a double-hulled Polynesian voyaging canoe with one tall crab-claw sail under a single large star, flat white silhouette, heraldic, no background | 2 つの船体と、上が開いたカニのはさみ形の帆が 128 px で分かる太さにする。索具や人は描かない |
| UNIT_HAWAII_DOUBLE_CANOE | a double-hulled Polynesian voyaging canoe with a reddish-brown crab-claw sail riding a deep blue ocean swell under a starry twilight sky | ガレー船（四角い帆と並んだ櫂）と見分けられるように、帆の形をはっきりさせる |
| BUILDING_HAWAII_FISHPOND | an ancient Hawaiian fishpond, a curved dark lava rock wall enclosing calm turquoise water at the sea shore, small wooden sluice gate, seen from above at an angle | 弧を描く石の壁と、内側の静かな水面が小さくても分かるようにする。家や人は描かない |

## K. 豊臣秀吉（2026-12-14 に依頼。同日に接続済み）

`civ-design` の日本の 2 人目の指導者の分。作業は 4 項目・5 ファイル。仕様と作り方は J と同じ（ボタンは非圧縮 A8R8G8B8、64×64、ミップマップなし）。XML の差し替えと、会話の絵のモデル（nif）の用意は Claude が行うので、Codex は画像ファイルだけを置く。

### 一覧

ボタンは `Assets/Art/Interface/Buttons/` に直接置く。指導者の一枚絵は `art-src/hideyoshi/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/hideyoshi/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Hideyoshi_Happy.dds / Hideyoshi_Angry.dds（指導者の一枚絵、2 枚） | `art-src/hideyoshi/handoff/Art/LeaderHeads/Hideyoshi/` | 徳川家康 | G の国王と同じ形式と手順（J の一枚絵と同じ） |
| LEADER_HIDEYOSHI（ボタン） | `Buttons/LeaderHeads/` | 徳川家康 | 縦に縮める前の一枚絵から作る |
| BUILD_OVERNIGHT_CASTLE（一夜城の建設。施設のボタンにも使う） | `Buttons/Builds/` | 要塞の建設 | 共通（ボタン） |
| PROMOTION_CASTLE_BUILDER（築城） | `Buttons/Promotions/` | 要塞の建設 | 共通（昇進のボタン） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Toyotomi Hideyoshi, late 16th century Japanese ruler in his fifties, small and thin, narrow wrinkled face, sharp lively eyes, thin moustache and small chin beard, tall black court cap, pale formal court robe with subtle paulownia crest pattern over a vivid crimson under-robe, holding a closed folding fan, half body, shrewd and good-humored, background of dim gold leaf folding screen | 徳川家康（太った丸顔、鎧）と一目で見分けられるようにする。猿の顔にしない。冠の上端が切れないようにする |
| Hideyoshi_Angry | 同じ絵で、眉をつり上げ、口を引き結び、正面をにらむ目にする | 扇・冠・衣などの構図は変えない |
| BUILD_OVERNIGHT_CASTLE | a small 16th century Japanese field castle on a river bank at dawn, wooden palisade, one white-walled watchtower with a dark tiled roof, morning mist | 西洋の城や大きな天守閣にしない。柵と櫓 1 つが小さくても分かるようにする |
| PROMOTION_CASTLE_BUILDER | a wooden mallet crossed with a samurai spear in front of a log palisade | 既存の昇進のボタンと同じ縁と色の調子にする |

## L. パチャクティ（2026-12-14 に依頼。同日に接続済み）

`civ-design` のインカの 2 人目の指導者の分。仕様と作り方は K と同じ。

### 一覧

指導者の一枚絵は `art-src/pachacuti/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/pachacuti/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Pachacuti_Happy.dds / Pachacuti_Angry.dds（指導者の一枚絵、2 枚） | `art-src/pachacuti/handoff/Art/LeaderHeads/Pachacuti/` | ワイナ・カパック | G の国王と同じ形式と手順 |
| LEADER_PACHACUTI（ボタン） | `Buttons/LeaderHeads/` | ワイナ・カパック | 縦に縮める前の一枚絵から作る |
| BUILD_ANDENES（アンデネスの建設。施設のボタンにも使う） | `Buttons/Builds/` | 農場の建設 | 共通（ボタン） |
| BUILD_INCA_TUNNEL（トンネルの建設。施設のボタンにも使う） | `Buttons/Builds/` | 鉱山の建設 | 共通（ボタン） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Pachacuti, 15th century Inca emperor in his forties, strong broad face, calm stern eyes, large gold ear spools, royal red fringe (mascapaicha) hanging over the forehead from a braided headband, fine tocapu-patterned tunic in red, gold and black, holding a gold-headed mace, half body, background of fitted Inca stone wall and distant snowy Andes peaks | ワイナ・カパック（BtS の絵）と見分けられるようにする。羽根の大きな冠にしない。額の赤い房飾りが切れないようにする |
| Pachacuti_Angry | 同じ絵で、眉を寄せ、口を引き結び、正面をにらむ目にする | 構図は変えない |
| BUILD_INCA_TUNNEL | an arched tunnel entrance of fitted Inca stone cut into the foot of a steep rocky mountain, a stone-paved road leading into the dark opening | 入口のアーチと、中へ続く石畳の道が小さくても分かるようにする。鉱山（坑道と木の支柱）と見分けられるようにする |
| BUILD_ANDENES | Inca agricultural terraces of fitted grey stone walls stepping down a steep green mountain slope, small water channel running between the levels, snowy peak behind | 段が 3〜4 段、小さくても分かるようにする。人や建物は描かない。農場（平地の畑）と見分けられるようにする |

## M. 諸子百家の思想家の 3D テクスチャ（2026-12-12 に依頼。同日に接続）

`civ-design` の中国の思想家 7 人は、大預言者・大商人などのモデルをそのまま使っていて、マップ上で見分けにくい（孔子と老子は同じモデル）。3D の形と動きは変えずに、テクスチャを塗り替えて 1 人ずつ違う見た目にする。作業は 7 ファイル。ゲーム内のモデル（nif）の複製、テクスチャの組み込み、XML の差し替え、配置は Claude が行うので、Codex は画像ファイルだけを置く。老子は Claude が色を変えるだけの仮の版（紫の衣）で、差し替えの手順がゲームで動くことを確認済み。

### 元の画像と置き場所

- 元: `art-src/hundred-schools/source/<フォルダ>/`（ゲームから取り出した DDS と、同じ内容の RGBA の PNG。塗る土台にするだけで、書き換えない。本体の画像なので git に入れない）
- 出力: `art-src/hundred-schools/handoff/Art/Units/<フォルダ>/<ファイル名>`
- 確認用: 塗る前と後を 7 人分並べた PNG を `art-src/hundred-schools/preview.png` に置く

| 思想家 | フォルダ | 元の画像 | 出力のファイル名 | 大きさ | ミップマップ | バイト数 |
|---|---|---|---|---|---|---|
| 孔子 | `Confucius` | `Greatprophet_128.dds` | `Confucius_128.dds` | 128×128 | 8 段 | 22,000 |
| 老子 | `Laozi` | `Greatprophet_128.dds` | `Laozi_prophet128.dds` | 128×128 | 8 段 | 22,000 |
| 韓非子 | `HanFeizi` | `Great_Merchant_128.dds` | `HanFeizi_128.dds` | 128×128 | 8 段 | 22,000 |
| 孫武 | `SunWu` | `Warlord_Ancient.dds` | `SunWu.dds` | 256×128 | 9 段 | 43,856 |
| 墨子 | `Mozi` | `Great_Engineer_128.dds` | `Mozi_128.dds` | 128×128 | 8 段 | 22,000 |
| 鄒衍 | `ZouYan` | `Great_Scientist_128.dds` | `ZouYan_128.dds` | 128×128 | 8 段 | 22,000 |
| 張儀 | `ZhangYi` | `AncientSpy_128.dds` | `ZhangYi_128.dds` | 128×128 | 8 段 | 22,000 |

### 仕様

- 形式は DXT3、ミップマップは 1×1 まで全部
- **アルファは元のまま**。アルファが暗い部分は、ゲームがチームの色を塗る場所（帯など）。出力の各 16 バイトのブロックの先頭 8 バイト（アルファ）が、全段で元の DDS と一致することを確かめる
- **部位の配置と形を変えない**（UV）。画像生成 AI で全体を描き直すと部位がずれてモデルに合わなくなるので、元の画像を土台にして、スクリプトで部位ごとに色を変え、模様を足す
- 顔と手の肌は変えない（ひげ・髪の色は、下の表で指定した人だけ）。黒い余白はそのまま
- ゲームでは小さく表示されるので、主な色の違いを最優先にする。縁取りや紋は 128 px で 2 px 以上の太さにする

### 塗り方

| 思想家 | 主な色と模様 | 注意 |
|---|---|---|
| 孔子 | 儒者の服。濃い藍の衣に白い襟と縁。ひげは濃い灰色 | 元の青緑と老子の紫のどちらとも、ひと目で違う暗さにする |
| 老子 | 紫がかった灰色の衣（紫気東来）。白いひげのまま | 鮮やかすぎる紫にしない |
| 韓非子 | 法家（秦は黒を尊んだ）。黒い衣に暗い赤の縁。青紫の袖と帽子も黒にする | 商人の金の飾りは暗くして目立たせない |
| 孫武 | 兵家の将。青い布を深紅にし、鎧は青銅色に落ち着かせる | 金色を明るいままにしない |
| 墨子 | 墨家の質素な身なり。染めていない粗い麻の生成り〜黄土色、下は焦げ茶 | 飾りを足さない |
| 鄒衍 | 陰陽家。黒と白の衣に、五行の色（青・赤・黄・白・黒）の縁。余裕があれば胸に陰陽の紋 | 橙色を残さない |
| 張儀 | 縦横家の遊説の士。深い緑の絹に金の縁 | 暗すぎて元の諜報員と同じに見えないようにする |

張儀と鄒衍は、後の時代も古代の姿のままにする（2026-12-12 に XML で変更）。塗るのは古代のモデルのテクスチャだけ。

## N. ヴァンダル（2026-12-14 に依頼。同日に接続済み）

`civ-design` の文明ヴァンダル王国（指導者ガイセリック）の分。2026-12-14 に v2 に入れると決定。作業は 6 項目・7 ファイル。仕様と作り方は J と同じ（ボタンは非圧縮 A8R8G8B8、64×64、ミップマップなし）。XML の差し替えと、会話の絵のモデル（nif）の用意は Claude が行うので、Codex は画像ファイルだけを置く。

### 一覧

ボタンは `Assets/Art/Interface/Buttons/` に直接置く。指導者の一枚絵と旗は Codex の書き込み範囲の外なので、`art-src/gaiseric/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/gaiseric/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Gaiseric_Happy.dds / Gaiseric_Angry.dds（指導者の一枚絵、2 枚） | `art-src/gaiseric/handoff/Art/LeaderHeads/Gaiseric/` | ラグナル（3D） | G の国王と同じ形式と手順（J の一枚絵と同じ） |
| LEADER_GAISERIC（ボタン） | `Buttons/LeaderHeads/` | ラグナル | 縦に縮める前の一枚絵から作る |
| FlagDECAL_Vandal.dds（旗） | `art-src/gaiseric/handoff/Art/Interface/TeamColor/` | 地球（`FlagDECAL_NewEarth.dds`） | J の旗と同じ形式（H の「旗の変換のやり直し」） |
| CIVILIZATION_VANDAL（文明のボタン） | `Buttons/Civilizations/` | 小文明 | 旗の図柄を、本体の文明のボタンと同じ見た目にする |
| UNIT_VANDAL_FLEET（ヴァンダル船団） | `Buttons/Units/` | ガレー船 | 共通（ボタン） |
| BUILDING_VANDAL_ALLOTMENT（戦士分与地） | `Buttons/Buildings/` | 穀物庫 | 共通（ボタン） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Gaiseric, king of the Vandals, 5th century Germanic ruler of Roman North Africa in his fifties, lean weathered face, graying shoulder-length hair and short beard, quiet calculating eyes, plain Roman military cloak in dark red fastened with a large gold brooch over a long-sleeved tunic with embroidered bands, hand resting on a sword hilt, half body, background of the harbor of Carthage with war galleys at dusk | ラグナル（BtS の絵）やアッティラと見分けられるようにする。角のある兜・毛皮・冠にしない |
| Gaiseric_Angry | 同じ絵で、眉を寄せ、口を引き結び、正面をにらむ目にする | 構図は変えない |
| FlagDECAL_Vandal | a late Roman war galley seen from the side with one broad square sail and a pointed bronze ram, above two waves, flat white silhouette, heraldic, no background | ハワイの旗（双胴のカヌーと三角の帆、星）と見分けられるように、四角い帆と衝角を太くする。櫂や索具は描かない |
| UNIT_VANDAL_FLEET | a late Roman war galley with a dark red square sail crowded with armed warriors and a horse, running toward a Mediterranean coast at dawn | ガレー船のボタンと見分けられるように、帆の色と乗り込んだ戦士を目立たせる |
| BUILDING_VANDAL_ALLOTMENT | a sheaf of ripe golden wheat beside a stone boundary marker with a warrior's round shield and spear leaning against it, North African farmland behind | 盾と槍と麦束が小さくても分かるようにする。穀物庫（建物）の絵にしない |

## O. ハールーン・アッ＝ラシード（2026-12-14 に依頼。同日に接続済み）

`civ-design` のアラブの 2 人目の指導者の分。仕様と作り方は K と同じ。指導者の一枚絵は `art-src/harun/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/harun/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Harun_Happy.dds / Harun_Angry.dds（指導者の一枚絵、2 枚） | `art-src/harun/handoff/Art/LeaderHeads/Harun/` | サラディン | G の国王と同じ形式と手順 |
| LEADER_HARUN（ボタン） | `Buttons/LeaderHeads/` | サラディン | 縦に縮める前の一枚絵から作る |
| BUILDING_THOUSAND_AND_ONE_NIGHTS（ボタン） | `Buttons/Buildings/` | 民族叙事詩 | 共通（ボタン） |
| UNIT_GENIE（ボタン） | `Buttons/Units/` | バーサーカー（鎚矛兵のボタン） | 共通（ボタン）。3D は FfH2 の Djinn（`Assets/Art/Units/Genie/`。2026-12-14 に `tools\copy_unit_art.py --mod` で複製） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Harun al-Rashid, Abbasid caliph of Baghdad around 800 AD, man in his thirties, black beard, calm and curious eyes, large black turban, rich black and gold silk robes (black was the Abbasid color), holding a closed book, half body, background of a lamp-lit palace hall with pointed arches and a glimpse of the round city of Baghdad at night | サラディン（BtS の絵）と見分けられるようにする。鎧や兜にしない |
| Harun_Angry | 同じ絵で、眉を寄せ、口を引き結び、正面をにらむ目にする | 構図は変えない |
| BUILDING_THOUSAND_AND_ONE_NIGHTS | an open illuminated Arabic manuscript of tales lying on a cushion, an oil lamp beside it, night sky with a crescent moon through a pointed window | 文字は読めなくてよい。民族叙事詩（巻物）と見分けられるようにする |
| UNIT_GENIE | a towering blue-skinned genie of the Arabian Nights rising as smoke from a brass jar, bare chest, golden armbands, small turban, arms crossed, stern face | ランプの魔神の型どおりの姿でよい。壺が小さく見えるようにする |

## P. ケネディ（2026-12-14 に依頼。同日に接続済み）

`civ-design` のアメリカの 4 人目の指導者の分（2026-12-13）。仕様と作り方は K と同じ。指導者の一枚絵は `art-src/kennedy/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/kennedy/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Kennedy_Happy.dds / Kennedy_Angry.dds（指導者の一枚絵、2 枚） | `art-src/kennedy/handoff/Art/LeaderHeads/Kennedy/` | ルーズベルト | G の国王と同じ形式と手順 |
| LEADER_KENNEDY（ボタン） | `Buttons/LeaderHeads/` | ルーズベルト | 縦に縮める前の一枚絵から作る |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of John F. Kennedy, President of the United States in the early 1960s, man in his forties, thick brown hair parted at the side, confident smile, dark two-button suit, white shirt and narrow dark tie, half body, background of the Oval Office with a window and an American flag, a model of a rocket on the desk | ルーズベルト（BtS の絵）と見分けられるようにする。写真のような写実ではなく、ほかの指導者と同じ油絵の調子にする |
| Kennedy_Angry | 同じ絵で、笑みを消し、口を引き結び、正面を鋭く見る目にする | 構図は変えない |

## Q. ヴァイキングの難破の心得（2026-12-14 に依頼。同日に接続済み）

`civ-design` のヴァイキングの文明志向（ロングシップ）に足した昇進の分（2026-12-13）。仕様と作り方は K と同じ。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| PROMOTION_SHIPWRECK_LORE（難破の心得） | `Buttons/Promotions/` | Navigation1 | 共通（昇進のボタン） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| PROMOTION_SHIPWRECK_LORE | a wrecked Viking longship with a broken mast lying on a rocky shore, waves breaking behind it, a round shield and an axe washed up on the beach | 昇進「ロングシップ」（竜頭）と見分けられるように、壊れた船体と浜をはっきりさせる |

## R. フリードリヒ2世（2026-12-14 に依頼。同日に接続済み）

`civ-design` の神聖ローマの 2 人目の指導者の分（2026-12-13）。仕様と作り方は K と同じ。指導者の一枚絵は `art-src/frederick2/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/frederick2/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Frederick2_Happy.dds / Frederick2_Angry.dds（指導者の一枚絵、2 枚） | `art-src/frederick2/handoff/Art/LeaderHeads/Frederick2/` | シャルルマーニュ | G の国王と同じ形式と手順 |
| LEADER_FREDERICK_II（ボタン） | `Buttons/LeaderHeads/` | シャルルマーニュ | 縦に縮める前の一枚絵から作る |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Holy Roman Emperor Frederick II of Hohenstaufen around 1230, man in his thirties, reddish-blond hair to the jaw, clean-shaven, sharp intelligent eyes, simple gold imperial crown, red and gold silk robes with an eagle motif, a falcon perched on his gloved hand, half body, background of a Sicilian palace with Norman-Arab pointed arches and a sea view | シャルルマーニュ（BtS の絵、白いひげ）と見分けられるようにする。鎧にしない。プロイセンのフリードリヒ大王（18 世紀のかつら・軍服）と混同しない |
| Frederick2_Angry | 同じ絵で、眉を寄せ、口を引き結び、正面をにらむ目にする | 構図は変えない |

## リテイク（2026-12-14 に依頼。一夜城と難破の心得）

ゲームに接続して見た結果の描き直し。指導者の絵とほかのボタンはそのまま。ファイル名・置き場所・形式（非圧縮 A8R8G8B8、64×64、ミップマップなし、枠の作り）は今と同じで、この 2 枚は上書きする（XML の変更は要らない）。

- `Assets/Art/Interface/Buttons/Builds/BUILD_OVERNIGHT_CASTLE.dds`: 立派な城に見える。一夜城は要塞の一種なので、素朴な砦にする
- `Assets/Art/Interface/Buttons/Promotions/PROMOTION_SHIPWRECK_LORE.dds`: 細部が多い。H の「昇進のアイコンを簡略にする規則」に従う

| Type | {subject} | 注意 |
|---|---|---|
| BUILD_OVERNIGHT_CASTLE | a small crude wooden stockade fort, a low square palisade of rough sharpened logs with one simple plain gate, on bare brown earth, under a thin crescent moon in a dim night sky, plain muted colors | 櫓・瓦屋根・天守・夕焼け・川や山の風景は描かない。本体の要塞の建設のボタンと同じくらい素朴にする |
| PROMOTION_SHIPWRECK_LORE | a broken ship mast with a torn square sail above one large curling wave, flat bright gold silhouette | 船体・櫂・盾・浜は描かない。竜頭は描かない（昇進「ロングシップ」と区別する） |

## S. 船の 3D（2026-12-14。双胴カヌーとヴァンダル船団）

ボタンではなく 3D モデルの分。双胴カヌーは Mod「CivGoldEmpires」のモデルが元なので、CivGoldEmpires は寄せ集めの Mod だが、原本の作者は調べきれなかったので、README には CivGoldEmpires からの引用とだけ書く（2026-12-15 ユーザー）。

- 双胴カヌー: `Assets/Art/Units/DoubleCanoe/`。`tools/make_double_canoe.py` が、アステカの 1 人乗りカヌー（`galley_canoe_aztec`）の船体と漕ぎ手を左右に 2 つ並べ、甲板・横木・帆柱・帆桁・カニの爪の帆を足して作る。帆の画像（`DoubleCanoeSail.dds`）は道具が描いたもので、塗り直したものは道具を実行し直しても残る。動きはガレー船と同じ
- ヴァンダル船団: `Assets/Art/Units/VandalFleet/`。製品版の三段櫂船（Warlords の `Trireme.nif`・`Trireme_FX.nif`）を `tools/copy_unit_art.py` で複製し、テクスチャ名を替えた（`Trireme_256.dds` → `VandalFleet_256.dds`、アルファも）。動きは三段櫂船の `Trireme.kfm` をそのまま参照する。2026-12-14 は CivGoldEmpires の帆 1 枚の `trireme_onesail` だったが、2026-12-15 に差し替えた（テクスチャは同じ製品版のものなので、塗り直しはそのまま使う）

### 塗り直し（2026-12-14 に依頼。同日に接続済み）

Codex の書き込み範囲の外なので、Codex は `art-src/` の下に `Assets/` と同じ構成で置き、Claude が `Assets/` にコピーした（2 枚とも）。アルファは全段で元と同じ。マップ上の表示は確認した（2026-12-14、ユーザー）。移動・戦闘・沈没の動きは未確認。大きい帆の中央の縞の右の縁には、生成り色が数ピクセル残っている。

| 元の画像 | 置き場所 | 形式 | 内容 |
|---|---|---|---|
| `Assets/Art/Units/VandalFleet/VandalFleet_256.dds` | `art-src/vandal/handoff/Art/Units/VandalFleet/` | 256×256、DXT3、ミップマップは 1×1 まで | 帆（画像の上半分の左側と中央、巻いた帆を含む）の生成り色の部分を、暗い赤にする。透明な縞はゲームが文明の色を塗る場所なので、アルファを 1 ピクセルも変えない。船体・甲板・櫂は変えない |
| `Assets/Art/Units/DoubleCanoe/DoubleCanoePaddler_128.dds` | `art-src/hawaii/handoff/Art/Units/DoubleCanoe/` | 128×128、DXT3、ミップマップは 4×4 まで | 漕ぎ手の服がアステカ風なので、ハワイの漕ぎ手にする（首飾り・腕輪・羽の飾りをやめ、素肌と赤と黄の腰布。羽の飾りは形が残るので、髪になじむ暗い色にした）。部品の配置（UV）は動かさない。アルファは変えない |

## v3 の依頼（T〜AU。2026-12-26 に依頼。2026-12-27 に接続して確認）

2026-12-27 に 194 ファイルがすべて揃い、接続してゲーム内で表示を確認した。指導者 41 人の会話の絵は、ガイセリックの `HisHoliness.nif` 一式を複製してテクスチャ名を替えた（周の諸侯 6 人は `_Angry` にも `_Happy` を使う）。文明 16 の `ART_DEF_CIVILIZATION_*` と、固有ユニット・固有建造物・固有の地形改善（チェママル・テマの砦・チナンパ）の専用の ArtDefine を足した（3D は元のまま）。`PROJECT_ADOPT_*` は後継の皇帝の指導者のボタン。晋と燕の旗は字が読めなかったので、游明朝の字を太くして作り直した（魯はそのまま）。下の T〜AU の表の「今の流用」は、接続前の状態。

v3 で足した文明・指導者の画像をまとめて Codex に依頼する。**作るファイルの一覧は `docs/graphics-v3-files.txt`**（1 行に 1 ファイル、194 ファイル）。題材とプロンプトは下の T〜AU の各節にある。XML の差し替え、ArtDefine と会話の絵のモデル（nif）の用意は Claude が行うので、Codex は画像ファイルだけを置く。

| 分類 | ファイル数 |
|---|---|
| 指導者の一枚絵（35 人×2 枚、周の諸侯 6 人×1 枚） | 76 |
| 指導者のボタン | 41 |
| 旗 | 16 |
| 文明のボタン | 16 |
| ユニット・建造物のボタン | 12・10 |
| 昇進・呪文のボタン | 13・1 |
| プロジェクト・生産・建設・資源のボタン | 2・1・3・3 |

**全体の決まり**（各節と食い違うときは、こちらが正しい）:

- 旗は H の「旗の変換のやり直し」の形式にする: 128×128、**DXT3**、ミップマップは 1×1 まで全部（8 枚）、RGB は全面が白。各節に「DXT5、ミップマップ 3」とあるのは古い仕様
- 指導者の一枚絵は G の国王の形式と手順にする: 512×660 で描いて縦だけ 512 に縮める、DXT1、ミップマップなし、131,200 バイト。`_Angry` は `_Happy` を編集して作り、表情（と、各節に書いた手の動き・空）以外を変えない
- ボタンは非圧縮 A8R8G8B8、64×64、ミップマップなし。昇進は H の「昇進のアイコンを簡略にする規則」と `art-src/prompts/promotion.md` に従う（題材に場面や人物が書いてあっても、1 つの図柄に簡略にする）
- 元の PNG は各節の `art-src/<名前>/` に置く
- 接続のときに Claude が `CIV4ArtDefines_*.xml`・各 Info の `<Button>` を変える。イロコイ・ブラジルなど、専用の `ART_DEF_CIVILIZATION_*` がない文明はすべて新しく作る
- 作らないもの: 3D モデル、`COMMAND_TURN` のボタン（本体の絵で足りる）、志向・投票・諜報任務（ボタンがない）、`PROJECT_ADOPT_*`（後継の皇帝の指導者のボタンを使う）

## T. マプチェ（2026-12-22）

`civ-design` の文明マプチェ族（指導者ラウタロ）の分。仕様と作り方は J・K と同じ。指導者の一枚絵と旗は `art-src/mapuche/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/mapuche/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Lautaro_Happy.dds / Lautaro_Angry.dds（指導者の一枚絵、2 枚） | `art-src/mapuche/handoff/Art/LeaderHeads/Lautaro/` | シッティング・ブル（3D） | G の国王と同じ形式と手順 |
| LEADER_LAUTARO（ボタン） | `Buttons/LeaderHeads/` | シッティング・ブル | 縦に縮める前の一枚絵から作る |
| FlagDECAL_Mapuche.dds（旗） | `art-src/mapuche/handoff/Art/Interface/TeamColor/` | ネイティブ・アメリカン | H の旗の形式 |
| CIVILIZATION_MAPUCHE（文明のボタン） | `Buttons/Civilizations/` | ネイティブ・アメリカン | 旗の図柄から |
| UNIT_MAPUCHE_MALON（マロン襲撃隊） | `Buttons/Units/` | 弓騎兵 | 共通（ボタン）。3D は弓騎兵のまま |
| BUILD_CHEMAMULL（チェママルの建設。施設のボタンにも使う） | `Buttons/Builds/` | 森林保護区 | 共通（ボタン） |
| PROMOTION_ARAUCO_RESISTANCE（アラウコの抵抗） | `Buttons/Promotions/` | 戦闘術Ⅰ | 昇進のプロンプト |
| PROMOTION_LAUTARO_SPOILS（敵に学ぶ） | `Buttons/Promotions/` | 戦闘術Ⅲ | 昇進のプロンプト |
| PROMOTION_MALON（マロン） | `Buttons/Promotions/` | 水陸両用 | 昇進のプロンプト |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Lautaro, young Mapuche war leader of the 1550s in his early twenties, strong tanned face, sharp intelligent eyes, straight black hair to the shoulders held by a plain woven red headband, dark woolen poncho with a simple stepped pattern fully covering the chest, holding a long wooden lance, half body, background of misty green hills with araucaria trees and a wide river | 羽根の冠と顔の塗りは描かない（大平原の先住民ではない）。シッティング・ブル・ハイアワサと見分けられるように、若くする |
| Lautaro_Angry | 同じ絵で、眉を寄せ、口を引き結び、正面をにらむ目にする | 構図は変えない |
| 旗・文明のボタン | the design of a Mapuche ceremonial drum (kultrun): a circle divided into four by a cross with forked ends, a small sun or crescent in each quarter, simple flat emblem | 旗は白い図柄だけを残す。64 px でも 4 つに分かれた円と分かる太さにする |
| UNIT_MAPUCHE_MALON | a Mapuche rider in a dark poncho and red headband charging on a horse with a very long lance held level, dust behind | 弓騎兵と見分けられるように、弓を持たせず、槍を長くする |
| BUILD_CHEMAMULL | two tall carved wooden Mapuche statues (chemamull) with simple human faces and arms folded on the chest, standing on a green hill, araucaria forest behind | トーテムポールにしない（動物の顔や翼を付けず、色も塗らない）。1 体ずつ人の形と分かるようにする |
| PROMOTION_ARAUCO_RESISTANCE | a single araucaria tree with an umbrella-shaped crown, flat bright gold silhouette | |
| PROMOTION_LAUTARO_SPOILS | a captured Spanish morion helmet, flat bright silver shape with a gold edge | 兜の縁の反りと、上の峰をはっきりさせる。人の顔は描かない |
| PROMOTION_MALON | a flaming torch crossed with a long lance, flat bright gold and red shapes | 「草原の略奪者」（馬と矢）と見分けられるように、馬は描かない |

## U. ウィリアム3世（2026-12-24）

`civ-design` のイギリスの 4 人目の指導者の分。仕様と作り方は K と同じ。指導者の一枚絵は `art-src/william3/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/william3/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| William3_Happy.dds / William3_Angry.dds（指導者の一枚絵、2 枚） | `art-src/william3/handoff/Art/LeaderHeads/William3/` | ヴィレム1世 | G の国王と同じ形式と手順 |
| LEADER_WILLIAM_III（ボタン） | `Buttons/LeaderHeads/` | ヴィレム1世 | 縦に縮める前の一枚絵から作る |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of King William III of England around 1690, man of about forty, thin pale face with a long hooked nose, long dark brown curly wig, polished steel breastplate with a blue sash and a white lace cravat, reserved expression, half body, background of a grey sea with a fleet of warships | ルイ14世（BtS の絵、華やかな衣装とかつら）と見分けられるようにする。鎧と暗い色にし、王冠はかぶせない |
| William3_Angry | 同じ絵で、眉を寄せ、口を引き結び、正面をにらむ目にする | 構図は変えない |

## V. イロコイとスー族（2026-12-24）

`civ-design` の新しい文明イロコイと、改名したスー族の分。仕様と作り方は J・K と同じ。画像は `art-src/iroquois/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/iroquois/` に置く。ハイアワサの志向は前からある「森を育む」なので、志向の分の画像は要らない。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Hiawatha_Happy.dds / Hiawatha_Angry.dds（指導者の一枚絵、2 枚） | `art-src/iroquois/handoff/Art/LeaderHeads/Hiawatha/` | シッティング・ブル（3D） | G の国王と同じ形式と手順 |
| LEADER_HIAWATHA（ボタン） | `Buttons/LeaderHeads/` | シッティング・ブル | 縦に縮める前の一枚絵から作る |
| FlagDECAL_Iroquois.dds（旗） | `art-src/iroquois/handoff/Art/Interface/TeamColor/` | ネイティブ・アメリカン | 128×128、DXT5、ミップマップ 3 |
| CIVILIZATION_IROQUOIS（文明のボタン） | `Buttons/Civilizations/` | ネイティブ・アメリカン | 旗の図柄から |
| UNIT_IROQUOIS_MOHAWK_WARRIOR（ユニットのボタン） | `Buttons/Units/` | 犬戦士 | 3D は犬戦士のまま |
| BUILDING_IROQUOIS_LONGHOUSE（建造物のボタン） | `Buttons/Buildings/` | 溶鉱炉 | 3D は溶鉱炉のまま |
| PROMOTION_COUNTING_COUP（昇進のボタン） | `Buttons/Promotions/` | 機動力 | スー族の文明の志向 |
| PROMOTION_BLACK_HILLS（昇進のボタン） | `Buttons/Promotions/` | ゲリラⅠ | シッティング・ブルの志向 |
| PROMOTION_STEPPE_UNITY（昇進のボタン） | `Buttons/Promotions/` | 大将軍の昇進 | チンギス・ハーンの志向（モンゴル。2026-12-24） |
| PROCESS_RUHR（生産のボタン） | `Buttons/Process/` | 鉄道の作業 | ドイツの固有の生産（2026-12-24） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Hiawatha, legendary Iroquois peacemaker, man of about fifty with a calm sad face, dark hair, deerskin robe with porcupine quill embroidery, holding a purple and white wampum belt, half body, background of a tall white pine forest with a bark longhouse and a council fire | 大平原の羽根の冠（ウォーボンネット）はかぶせない。シッティング・ブルと見分けられるようにする |
| Hiawatha_Angry | 同じ絵で、眉を寄せ、口を引き結び、正面をにらむ目にする | 構図は変えない |
| 旗・文明のボタン | the design of the Hiawatha wampum belt: a white tree in the centre and two white squares on each side joined by a white line, on purple | 旗は白い図柄だけを残す（地はゲームが文明の色を塗る） |
| モホーク戦士 | a Mohawk warrior with a scalp lock and face paint, holding a ball-headed war club, forest behind | |
| ロングハウス | an Iroquois bark longhouse with smoke rising from the roof, forest behind | |
| クーを数える | a Lakota rider on a galloping horse reaching out with a long curved coup stick decorated with feathers, open grassland and a wide sky behind | 武器で倒す場面にはしない（クーは、敵に触れて生きて帰る名誉） |
| ブラックヒルズの守り | a Lakota warrior with a lance standing guard, dark pine covered hills with granite peaks behind | |

## W. ブラジル（2026-12-24）

`civ-design` の新しい文明ブラジルの分。仕様と作り方は J・K と同じ。画像は `art-src/brazil/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/brazil/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Pedro2_Happy.dds / Pedro2_Angry.dds（指導者の一枚絵、2 枚） | `art-src/brazil/handoff/Art/LeaderHeads/Pedro2/` | ジョアン2世（3D） | G の国王と同じ形式と手順 |
| LEADER_PEDRO_II（ボタン） | `Buttons/LeaderHeads/` | ジョアン2世 | 縦に縮める前の一枚絵から作る |
| FlagDECAL_Brazil.dds（旗） | `art-src/brazil/handoff/Art/Interface/TeamColor/` | ポルトガル | 128×128、DXT5、ミップマップ 3 |
| CIVILIZATION_BRAZIL（文明のボタン） | `Buttons/Civilizations/` | ポルトガル | 旗の図柄から |
| UNIT_BRAZIL_FATHERLAND_VOLUNTEER（ユニットのボタン） | `Buttons/Units/` | ライフル兵 | 3D はライフル兵のまま |
| BUILDING_BRAZIL_BOTANICAL_GARDEN（建造物のボタン） | `Buttons/Buildings/` | 天文台 | 3D は天文台のまま |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Emperor Pedro II of Brazil around 1875, man of about fifty with a long full white beard, thick white hair and clear blue eyes, plain black frock coat with a small order on the chest, holding a book, half body, background of a library with tall palms outside the window | 王冠とマントは着けない（質素な服で知られた）。ほかのひげの指導者と見分けられるように、白いひげと黒い上着にする |
| Pedro2_Angry | 同じ絵で、眉を寄せ、口を引き結び、正面をにらむ目にする | 構図は変えない |
| 旗・文明のボタン | an armillary sphere over a cross, framed by a branch of coffee and a branch of tobacco, simple emblem of the Empire of Brazil | 旗は白い図柄だけを残す（地はゲームが文明の色を塗る）。文字は入れない |
| 祖国義勇兵 | a Brazilian infantry volunteer of 1865 in a dark blue coat and a kepi, holding a rifle with a bayonet, jungle and swamp behind | |
| 植物園 | an avenue of very tall imperial palms leading to a fountain in a tropical botanical garden, green mountains behind | |

## X. ヴェネツィア（2026-12-24）

`civ-design` の新しい文明ヴェネツィアの分。仕様と作り方は J・K と同じ。画像は `art-src/venice/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/venice/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Dandolo_Happy.dds / Dandolo_Angry.dds（指導者の一枚絵、2 枚） | `art-src/venice/handoff/Art/LeaderHeads/Dandolo/` | シャルルマーニュ（3D） | G の国王と同じ形式と手順 |
| LEADER_DANDOLO（ボタン） | `Buttons/LeaderHeads/` | シャルルマーニュ | 縦に縮める前の一枚絵から作る |
| FlagDECAL_Venice.dds（旗） | `art-src/venice/handoff/Art/Interface/TeamColor/` | ローマ | 128×128、DXT5、ミップマップ 3 |
| CIVILIZATION_VENICE（文明のボタン） | `Buttons/Civilizations/` | ローマ | 旗の図柄から |
| UNIT_VENICE_GREAT_GALLEY（ユニットのボタン） | `Buttons/Units/` | 三段櫂船 | 3D は三段櫂船のまま |
| BUILDING_VENICE_ARSENALE（建造物のボタン） | `Buttons/Buildings/` | 乾ドック | 3D は乾ドックのまま |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Doge Enrico Dandolo of Venice around 1202, very old man with a long white beard and clouded blind eyes, wearing a gold brocade mantle and the early pointed doge's cap with a small cross sewn on it, one hand on the shoulder of a page, half body, background of a lagoon full of galleys | 目は白く濁らせ、視線を正面に向けない。後の時代の角（つの）の形の帽子にはしない。シャルルマーニュと見分けられるように、王冠と剣は持たせない |
| Dandolo_Angry | 同じ絵で、眉を寄せ、口を固く結び、顎を上げる | 構図は変えない |
| 旗・文明のボタン | the winged lion of Saint Mark standing in profile with one paw on an open book, simple emblem | 旗は白い図柄だけを残す（地はゲームが文明の色を塗る）。本に文字は入れない |
| 大ガレー船 | a wide medieval Venetian merchant galley with two lateen sails and a long row of oars, high sterncastle, calm green sea | |
| アルセナーレ | the entrance of the Venetian Arsenal with two square brick towers on both sides of a canal, unfinished galleys on slipways behind | |

## Y. オーストリア（2026-12-24）

`civ-design` の新しい文明オーストリアの分。仕様と作り方は J・K と同じ。画像は `art-src/austria/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/austria/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| MariaTheresa_Happy.dds / MariaTheresa_Angry.dds（指導者の一枚絵、2 枚） | `art-src/austria/handoff/Art/LeaderHeads/MariaTheresa/` | ヴィクトリア（3D） | G の国王と同じ形式と手順 |
| LEADER_MARIA_THERESA（ボタン） | `Buttons/LeaderHeads/` | ヴィクトリア | 縦に縮める前の一枚絵から作る |
| FlagDECAL_Austria.dds（旗） | `art-src/austria/handoff/Art/Interface/TeamColor/` | 神聖ローマ | 128×128、DXT5、ミップマップ 3 |
| CIVILIZATION_AUSTRIA（文明のボタン） | `Buttons/Civilizations/` | 神聖ローマ | 旗の図柄から |
| UNIT_AUSTRIA_HUSSAR（ユニットのボタン） | `Buttons/Units/` | 騎兵隊 | 3D は騎兵隊のまま |
| BUILDING_AUSTRIA_COFFEE_HOUSE（建造物のボタン） | `Buttons/Buildings/` | 雑貨商 | 3D は雑貨商のまま |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Empress Maria Theresa of Austria around 1760, stately middle-aged woman with powdered grey hair swept up, small diamond diadem, sky blue silk gown with lace and an ermine mantle, half body, background of a baroque palace hall with a view of formal gardens | ヴィクトリアと見分けられるように、黒い喪服・白いヴェール・小さな王冠の組み合わせにしない |
| MariaTheresa_Angry | 同じ絵で、眉を寄せ、口を結び、顎を引いて見下ろす | 構図は変えない |
| 旗・文明のボタン | the double-headed eagle of the Habsburg monarchy with a crown above, a sword in one claw and an orb in the other, simple emblem | 神聖ローマの旗の鷲と見分けられるように、頭を 2 つにし、剣と宝珠を持たせる。旗は白い図柄だけを残す |
| フサール | a Hungarian hussar of the 1750s on a galloping horse, braided dolman jacket, fur-trimmed pelisse over one shoulder, fur cap, raised curved saber, open plain | |
| コーヒーハウス | interior of a Viennese coffee house, marble table with a cup of coffee and a glass of water on a small silver tray, bentwood chair, newspaper on a wooden holder, warm light | 新聞に読める文字を入れない |

## Z. エンリケ航海王子（2026-12-24）

`civ-design` のポルトガルの 2 人目の指導者の分。仕様と作り方は J・K と同じ。画像は `art-src/henry_navigator/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/henry_navigator/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| HenryNavigator_Happy.dds / HenryNavigator_Angry.dds（指導者の一枚絵、2 枚） | `art-src/henry_navigator/handoff/Art/LeaderHeads/HenryNavigator/` | ジョアン2世（3D） | G の国王と同じ形式と手順 |
| LEADER_HENRY_NAVIGATOR（ボタン） | `Buttons/LeaderHeads/` | ジョアン2世 | 縦に縮める前の一枚絵から作る |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Prince Henry the Navigator of Portugal around 1450, lean man in his fifties with a weathered face and a thin moustache, wide black Burgundian chaperon hat with a hanging scarf, plain dark robe with the red cross of the Order of Christ on a chain, half body, background of a rocky headland with caravels under lateen sails on the sea | ジョアン2世と見分けられるように、冠をかぶせず、黒い大きな帽子にする |
| HenryNavigator_Angry | 同じ絵で、眉を寄せ、口を結び、目を細める | 構図は変えない |

## AA. カルロス1世／カール5世（2026-12-24）

`civ-design` のスペインの 2 人目の指導者と、一緒に参加する神聖ローマの指導者の分（同じ人物）。仕様と作り方は J・K と同じ。画像は `art-src/charles/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/charles/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| CharlesI_Happy.dds / CharlesI_Angry.dds（スペイン王の一枚絵、2 枚） | `art-src/charles/handoff/Art/LeaderHeads/CharlesI/` | シャルルマーニュ（3D） | G の国王と同じ形式と手順 |
| CharlesV_Happy.dds / CharlesV_Angry.dds（皇帝の一枚絵、2 枚） | `art-src/charles/handoff/Art/LeaderHeads/CharlesV/` | シャルルマーニュ（3D） | G の国王と同じ形式と手順。顔はスペイン王の絵と同じ人物にする |
| LEADER_CHARLES_I・LEADER_CHARLES_V（ボタン、2 枚） | `Buttons/LeaderHeads/` | シャルルマーニュ | 縦に縮める前の一枚絵から作る |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| スペイン王の一枚絵 | oil painting portrait of King Charles I of Spain around 1525, pale young man in his twenties with a long face, a strong jaw and a short reddish-brown beard, flat black velvet cap with a jewel, black doublet with a fur collar, the collar of the Order of the Golden Fleece, half body, background of a sunlit Spanish palace courtyard with arches | 顎を笑いものにする描き方をしない |
| 皇帝の一枚絵 | oil painting portrait of the same man as Emperor Charles V around 1547, about twenty years older, greying short beard, tired eyes, polished black and gold plate armor with a red sash, the Order of the Golden Fleece on a ribbon, half body, background of a dark evening sky over a German river plain | シャルルマーニュと見分けられるように、長い髭と大きな王冠にしない |
| CharlesI_Angry・CharlesV_Angry | 同じ絵で、眉を寄せ、口を結ぶ | 構図は変えない |

## AB. フェリペ2世（2026-12-24）

`civ-design` のスペインの 3 人目の指導者の分。仕様と作り方は J・K と同じ。画像は `art-src/philip_ii/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/philip_ii/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| PhilipII_Happy.dds / PhilipII_Angry.dds（指導者の一枚絵、2 枚） | `art-src/philip_ii/handoff/Art/LeaderHeads/PhilipII/` | ジョアン2世（3D） | G の国王と同じ形式と手順 |
| LEADER_PHILIP_II（ボタン） | `Buttons/LeaderHeads/` | ジョアン2世 | 縦に縮める前の一枚絵から作る |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of King Philip II of Spain around 1580, pale man in his fifties with a short greying blond beard and tired blue eyes, tall black hat, plain black doublet with a small white ruff, the Order of the Golden Fleece on a thin black ribbon, one hand on a stack of letters, half body, background of a bare stone study with a globe and a window toward the towers of El Escorial | カルロス1世と見分けられるように、黒ずくめの服と高い帽子にする。鎧は着せない |
| PhilipII_Angry | 同じ絵で、眉を寄せ、口を結び、目を細める | 構図は変えない |

## AC. 五賢帝（2026-12-24）

`civ-design` のローマの 3 人目の指導者ネルウァと、その後に続く 4 人の分。仕様と作り方は J・K と同じ。画像は `art-src/five_emperors/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/five_emperors/` に置く。ゲームの途中で顔が替わるので、5 人が並んで見分けられることが大事。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Nerva_Happy.dds / Nerva_Angry.dds（一枚絵、2 枚） | `art-src/five_emperors/handoff/Art/LeaderHeads/Nerva/` | アウグストゥス（3D） | G の国王と同じ形式と手順 |
| Trajan_Happy.dds / Trajan_Angry.dds（2 枚） | `…/Art/LeaderHeads/Trajan/` | ユリウス・カエサル（3D） | 同上 |
| Hadrian_Happy.dds / Hadrian_Angry.dds（2 枚） | `…/Art/LeaderHeads/Hadrian/` | ペリクレス（3D） | 同上 |
| AntoninusPius_Happy.dds / AntoninusPius_Angry.dds（2 枚） | `…/Art/LeaderHeads/AntoninusPius/` | ユスティニアヌス1世（3D） | 同上 |
| MarcusAurelius_Happy.dds / MarcusAurelius_Angry.dds（2 枚） | `…/Art/LeaderHeads/MarcusAurelius/` | シャルルマーニュ（3D） | 同上 |
| LEADER_NERVA・LEADER_TRAJAN・LEADER_HADRIAN・LEADER_ANTONINUS_PIUS・LEADER_MARCUS_AURELIUS（ボタン、5 枚） | `Buttons/LeaderHeads/` | 上と同じ指導者 | 縦に縮める前の一枚絵から作る。後の 4 枚は、プロジェクトのボタンにも使う |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| ネルウァ | oil painting portrait of the Roman emperor Nerva in 97 AD, thin clean-shaven man in his late sixties with a long hooked nose, hollow cheeks and short grey hair, white toga with a purple border, laurel wreath, half body, background of the senate house in soft morning light | 5 人の中でいちばん年を取っている |
| トラヤヌス | oil painting portrait of the Roman emperor Trajan around 106 AD, clean-shaven weathered man in his early fifties with straight grey-brown hair combed onto the forehead, bronze muscle cuirass with a red cloak, half body, background of legion standards and a wooden bridge across a wide river | 鎧を着せるのは、トラヤヌスとマルクス |
| ハドリアヌス | oil painting portrait of the Roman emperor Hadrian around 125 AD, man in his late forties with curly brown hair and a short full curly beard, traveling cloak over a tunic, half body, background of a long stone wall that runs over green hills under grey clouds | 髭のある最初の皇帝。長城を背景に入れる |
| アントニヌス・ピウス | oil painting portrait of the Roman emperor Antoninus Pius around 150 AD, calm kind man in his sixties with grey curly hair and a trimmed grey beard, plain white toga, a rolled letter in his hand, half body, background of a sunlit country villa with vines | ハドリアヌスより年上で、穏やかな顔にする |
| マルクス・アウレリウス | oil painting portrait of the Roman emperor Marcus Aurelius around 172 AD, tired thoughtful man of about fifty with thick curly dark hair turning grey and a long curly beard, dark cuirass under a heavy cloak, half body, background of a tent at night with an oil lamp and an open notebook | 長い髭で、ハドリアヌスと見分ける |
| 5 人の Angry | 同じ絵で、眉を寄せ、口を結ぶ | 構図は変えない |

## AD. ミノア（2026-12-24）

`civ-design` の新しい文明ミノアの分。仕様と作り方は J・K と同じ。画像は `art-src/minoa/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/minoa/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Minos_Happy.dds / Minos_Angry.dds（指導者の一枚絵、2 枚） | `art-src/minoa/handoff/Art/LeaderHeads/Minos/` | ペリクレス（3D） | G の国王と同じ形式と手順 |
| LEADER_MINOS（ボタン） | `Buttons/LeaderHeads/` | ペリクレス | 縦に縮める前の一枚絵から作る |
| FlagDECAL_Minoa.dds（旗） | `art-src/minoa/handoff/Art/Interface/TeamColor/` | ギリシャ | 128×128、DXT5、ミップマップ 3 |
| CIVILIZATION_MINOA（文明のボタン） | `Buttons/Civilizations/` | ギリシャ | 旗の図柄から |
| UNIT_MINOA_CRETAN_ARCHER（ユニットのボタン） | `Buttons/Units/` | 弓兵 | 3D は弓兵のまま |
| BUILDING_MINOA_BULL_COURT（建造物のボタン） | `Buttons/Buildings/` | コロシアム | 3D はコロシアムのまま |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of the legendary king Minos of Crete around 1500 BC, dignified man of about fifty with long black curls over the shoulders and a trimmed dark beard with grey, tall crown with lilies and a peacock feather, blue and red patterned woolen robe, gold necklace, half body, background of a palace hall with red columns that taper downward and a fresco of dolphins | ギリシャ風の白い衣と月桂冠にしない。ペリクレスと見分けられるようにする |
| Minos_Angry | 同じ絵で、眉を寄せ、口を結び、顎を引いて見下ろす | 構図は変えない |
| 旗・文明のボタン | a pair of stylized bull horns (horns of consecration) with a double axe standing between them, simple emblem | 旗は白い図柄だけを残す |
| クレタ弓兵 | a Cretan archer kneeling on a rocky hill, drawing a recurved bow, short kilt with a wide belt, long black curls, quiver on the back, blue sea behind | 全身の服装は壁画の男性に合わせる |
| 牛跳びの中庭 | bull-leaping in the style of a Minoan fresco, a charging spotted bull with an athlete in a somersault over its back, long paved palace court with red columns and spectators on the steps | 血や怪我を描かない |

## AE. マウイ（2026-12-24）

`civ-design` のハワイの 2 人目の指導者の分。仕様と作り方は J・K と同じ。画像は `art-src/maui/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/maui/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Maui_Happy.dds / Maui_Angry.dds（指導者の一枚絵、2 枚） | `art-src/maui/handoff/Art/LeaderHeads/Maui/` | カメハメハ1世（一枚絵） | G の国王と同じ形式と手順 |
| LEADER_MAUI（ボタン） | `Buttons/LeaderHeads/` | カメハメハ1世 | 縦に縮める前の一枚絵から作る |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of the Polynesian demigod Maui from Hawaiian legend, strong lean man of about thirty with long wavy black hair tied back and a sly grin, plain brown bark cloth cloak over one shoulder, necklace of braided cord with a bone pendant, a large carved bone fishhook with a thick rope over his shoulder, half body, background of a double-hulled canoe on a dark blue sea and a green island rising from the waves at sunrise | カメハメハ1世と見分けられるように、羽根の兜と黄色い羽根のマントは着せない。映画『モアナと伝説の海』のマウイ（太った大男、全身の入れ墨）に似せない |
| Maui_Angry | 同じ絵で、笑みを消し、眉を寄せ、釣り針を握りしめる | 構図は変えない |

## AF. 北条時宗（2026-12-24）

`civ-design` の日本の 3 人目の指導者の分。仕様と作り方は J・K と同じ。画像は `art-src/tokimune/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/tokimune/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Hojo_Tokimune_Happy.dds / Hojo_Tokimune_Angry.dds（指導者の一枚絵、2 枚） | `art-src/tokimune/handoff/Art/LeaderHeads/Hojo_Tokimune/` | 豊臣秀吉（一枚絵） | G の国王と同じ形式と手順 |
| LEADER_HOJO_TOKIMUNE（ボタン） | `Buttons/LeaderHeads/` | 豊臣秀吉 | 縦に縮める前の一枚絵から作る |
| PROMOTION_COASTAL_GUARD（異国警固） | `Buttons/Promotions/` | 訓練4 | |
| PROMOTION_RAGING_WIND（荒ぶる風） | `Buttons/Promotions/` | 側面攻撃1 | |
| SPELL_TYPHOON（暴風） | `Buttons/Spells/` | 側面攻撃1 | |
| UNIT_TYPHOON（台風のボタン） | `Buttons/Units/` | FfH2 の Air Elemental のボタン（`Assets/Art/Units/Typhoon/Typhoon_Button.dds`） | |

台風の 3D は FfH2 の Air Elemental（`Assets/Art/Units/Typhoon/`。2026-12-25 に `tools\copy_unit_art.py --mod --erase` で複製し、腕を透明にした）。画像の依頼はない。ボタンができたら、`ART_DEF_UNIT_TYPHOON` の `Button` を変えて、仮のボタンを消す。

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Hojo Tokimune, regent of Kamakura Japan in the 1270s, calm stern man of about thirty with a shaved head and a thin moustache, plain dark monk-like robe with a wide surplice over the shoulder, holding a folded letter, half body, background of a stone wall along a grey bay with storm clouds gathering over distant ships | 満願寺の肖像と同じ、頭を剃った法衣の姿。戦国時代の鎧や月代の髷にしない。豊臣秀吉・徳川家康と見分けられるように |
| Hojo_Tokimune_Angry | 同じ絵で、眉を寄せ、手紙を握りつぶしている | 構図は変えない |
| PROMOTION_COASTAL_GUARD | Kamakura samurai with a longbow standing behind a low stone wall on a sandy shore, sea behind | |
| PROMOTION_RAGING_WIND | white spiral of wind on a dark blue sky | 暴風のボタンと見分けられるように、海と船は描かない |
| SPELL_TYPHOON | wooden medieval warships thrown about by huge waves and slanting rain | |
| UNIT_TYPHOON | typhoon over the sea seen from high above, white spiral cloud with a clear eye | |

## AG. グロティウスと平和宮（2026-12-25）

`civ-design` のオランダの 2 人目の指導者の分。仕様と作り方は J・K と同じ。画像は `art-src/grotius/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/grotius/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Grotius_Happy.dds / Grotius_Angry.dds（指導者の一枚絵、2 枚） | `art-src/grotius/handoff/Art/LeaderHeads/Grotius/` | オラニエ公ヴィレム1世（3D） | G の国王と同じ形式と手順 |
| LEADER_GROTIUS（ボタン） | `Buttons/LeaderHeads/` | オラニエ公ヴィレム1世 | 縦に縮める前の一枚絵から作る |
| PROMOTION_JUST_WAR（正戦） | `Buttons/Promotions/` | 裁判所のボタン | 共通（昇進のボタン） |
| BUILDING_PEACE_PALACE（平和宮） | `Buttons/Buildings/` | 国際連合のボタン | 共通（ボタン） |

平和宮の 3D はオックスフォード大学のモデルを使う（画像の依頼はない）。ボタンができたら、`ART_DEF_BUILDING_PEACE_PALACE` の `Button` を変える。

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Hugo Grotius, Dutch jurist around 1631, man in his late forties with short wavy brown hair, brown moustache and small pointed beard, calm thoughtful eyes, black doublet with a wide white pleated ruff, one hand on a thick open book, half body, background of a study with a large wooden book chest and a window toward a harbor with Dutch sailing ships | 1631 年のミーレフェルトの肖像を手がかりにする。ヴィレム1世（黒い頭巾）・ウィリアム3世（長い巻き毛のかつら）と見分けられるように |
| Grotius_Angry | 同じ絵で、眉を寄せ、口を結び、本を閉じて手で押さえている | 構図は変えない |
| PROMOTION_JUST_WAR | a pair of golden scales hanging from the hilt of an upright steel sword, dark background | 裁判所のボタン（建物）と見分けられるように、剣をはっきりさせる |
| BUILDING_PEACE_PALACE | the Peace Palace in The Hague, long red brick and sandstone palace with a tall slender clock tower on one side, steep slate roofs, formal garden in front | 塔が小さくても分かるようにする。国際連合（ガラスの高い板）と見分けられるように |

## AH. フィリッポス2世（2026-12-25）

`civ-design` のギリシャの 3 人目の指導者の分。仕様と作り方は J・K と同じ。画像は `art-src/philip_macedon/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/philip_macedon/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Philip_Macedon_Happy.dds / Philip_Macedon_Angry.dds（指導者の一枚絵、2 枚） | `art-src/philip_macedon/handoff/Art/LeaderHeads/Philip_Macedon/` | アレクサンドロス（3D） | G の国王と同じ形式と手順 |
| LEADER_PHILIP_MACEDON（ボタン） | `Buttons/LeaderHeads/` | アレクサンドロス | 縦に縮める前の一枚絵から作る |
| PROMOTION_SARISSA（サリッサ） | `Buttons/Promotions/` | 密集隊形のボタン | 共通（昇進のボタン） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of King Philip II of Macedon around 340 BC, sturdy bearded man in his early forties, curly dark hair and full beard, a scar across his blind right eye, simple gold wreath, bronze muscle cuirass under a purple cloak, a few gold coins in his open hand, half body, background of a rocky path up to a walled town with a laden donkey climbing it | ヴェルギナの象牙の小像を手がかりにする。ひげのない若いアレクサンドロス、兜をかぶったペリクレスと見分けられるように。フェリペ2世（スペイン）とは別人 |
| Philip_Macedon_Angry | 同じ絵で、眉を寄せ、硬貨を握りしめている | 構図は変えない |
| PROMOTION_SARISSA | a dense row of very long Macedonian pikes lowered to one side, bronze shields behind them | 密集隊形のボタンと見分けられるように、槍を長く、そろって同じ方向に向ける |

## AI. ヒッタイト（2026-12-25）

`civ-design` の文明ヒッタイト（指導者ハットゥシリ3世）の分。仕様と作り方は J・K と同じ。画像は `art-src/hittite/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/hittite/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Hattusili_Happy.dds / Hattusili_Angry.dds（指導者の一枚絵、2 枚） | `art-src/hittite/handoff/Art/LeaderHeads/Hattusili/` | ハンムラビ（3D） | G の国王と同じ形式と手順 |
| LEADER_HATTUSILI（ボタン） | `Buttons/LeaderHeads/` | ハンムラビ | 縦に縮める前の一枚絵から作る |
| FlagDECAL_Hittite.dds（旗） | `art-src/hittite/handoff/Art/Interface/TeamColor/` | シュメール | 128×128、DXT5、ミップマップ 3 |
| CIVILIZATION_HITTITE（文明のボタン） | `Buttons/Civilizations/` | シュメール | 旗の図柄から |
| UNIT_HITTITE_CHARIOT（三人乗り戦車） | `Buttons/Units/` | チャリオット兵のボタン | 共通（ボタン）。3D はチャリオット兵のまま |
| BUILDING_HITTITE_LION_GATE（獅子の門） | `Buttons/Buildings/` | 防壁のボタン | 共通（ボタン） |

旗ができたら、新しい `ART_DEF_CIVILIZATION_HITTITE` が要る。

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of King Hattusili III of the Hittites around 1260 BC, man in his fifties, clean shaven upper lip and short beard, long dark hair to the shoulders, tight rounded cap with small horns, long embroidered robe with a cloak over one shoulder, holding a small silver tablet covered with cuneiform writing, half body, background of the great stone walls of Hattusa and a gate flanked by two carved lions | ハンムラビ（長いあごひげ、縁のある帽子）と見分けられるようにする。ヤズルカヤとフィルクティンの浮き彫りを手がかりにする |
| Hattusili_Angry | 同じ絵で、眉を寄せ、粘土板を強く握っている | 構図は変えない |
| 旗・文明のボタン | a Hittite double-headed eagle relief as at Yazilikaya and Alaca Hoyuk, wings spread, simple emblem | オーストリアの双頭の鷲（冠と剣と宝珠）と見分けられるように、冠を描かず、石の浮き彫りの形にする。旗は白い図柄だけを残す |
| UNIT_HITTITE_CHARIOT | a light Bronze Age war chariot drawn by two horses carrying three men, a driver, a shield bearer and a spearman, side view | 3 人が 64 px でも数えられるようにする |
| BUILDING_HITTITE_LION_GATE | a massive stone gateway with two lions carved out of the door jambs, their heads facing forward, seen from the front | 2 頭の獅子が小さくても分かるようにする |

## AJ. 世宗大王・ディードー・バシレイオス2世（2026-12-25）

`civ-design` の指導者 3 人の分。仕様と作り方は J・K と同じ。画像は `art-src/<名前>/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/<名前>/` に置く。`<名前>` は `sejong`・`dido`・`basil_ii`。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Sejong_Happy.dds / Sejong_Angry.dds（指導者の一枚絵、2 枚） | `art-src/sejong/handoff/Art/LeaderHeads/Sejong/` | 王建（3D） | G の国王と同じ形式と手順 |
| Dido_Happy.dds / Dido_Angry.dds（指導者の一枚絵、2 枚） | `art-src/dido/handoff/Art/LeaderHeads/Dido/` | ハトシェプスト（3D） | 同じ |
| Basil_II_Happy.dds / Basil_II_Angry.dds（指導者の一枚絵、2 枚） | `art-src/basil_ii/handoff/Art/LeaderHeads/Basil_II/` | ユスティニアヌス1世（3D） | 同じ |
| LEADER_SEJONG・LEADER_DIDO・LEADER_BASIL_II（ボタン） | `Buttons/LeaderHeads/` | 上と同じ指導者 | 縦に縮める前の一枚絵から作る |
| BUILD_THEME_FORT（テマの砦の建設。施設のボタンにも使う） | `Buttons/Builds/` | 要塞の建設 | 共通（ボタン）。3D は要塞のまま |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| Sejong の一枚絵 | oil painting portrait of King Sejong of Joseon Korea around 1445, calm heavy-set man in his late forties, thin beard and moustache, red royal robe with round golden dragon emblems, black winged ikseongwan cap, a brush in his hand over a sheet of paper, half body, background of a palace study with shelves of thread-bound books and a bronze rain gauge at the window | 王建（鎧）と見分けられるようにする。紙の文字は読めない程度にぼかす |
| Sejong_Angry | 同じ絵で、眉を寄せ、筆を置いている | 構図は変えない |
| Dido の一枚絵 | oil painting portrait of Dido, Phoenician queen of Carthage around 814 BC, woman in her thirties, dark hair braided under a thin gold diadem, fully covering purple Tyrian robe with a gold brooch, gold earrings, long narrow strips of oxhide in her hands, half body, background of a hill above a harbor with ships drawn up on the beach and the first walls of a city | ハトシェプスト（エジプトの頭飾り）と見分けられるようにする |
| Dido_Angry | 同じ絵で、眉を寄せ、皮の紐を強く握っている | 構図は変えない |
| Basil_II の一枚絵 | oil painting portrait of the Byzantine emperor Basil II around 1015, stern man in his fifties with bright blue eyes, round face and thick grey beard, plain gold lamellar armor over a dark purple tunic, simple closed crown with hanging pearls, one hand on a spear, half body, background of a mountain frontier with a stone fort among fields | ユスティニアヌス1世（宝石の多い礼服）と見分けられるように、質素な武人の姿にする。ヴェネツィアの写本の詩篇の肖像を手がかりにする |
| Basil_II_Angry | 同じ絵で、眉を寄せ、槍を強く握っている | 構図は変えない |
| BUILD_THEME_FORT | a small square Byzantine stone fort with banded brick walls and a beacon fire on its tower, wheat fields right up to the walls | 要塞のボタンと見分けられるように、畑とのろしの火を描く |

## AK. イツコアトルとチナンパ（2026-12-25）

`civ-design` の分。仕様と作り方は J・K と同じ。`<名前>` は `itzcoatl`。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Itzcoatl_Happy.dds / Itzcoatl_Angry.dds（指導者の一枚絵、2 枚） | `art-src/itzcoatl/handoff/Art/LeaderHeads/Itzcoatl/` | モンテスマ（3D） | G の国王と同じ形式と手順 |
| LEADER_ITZCOATL（ボタン） | `Buttons/LeaderHeads/` | モンテスマ | 縦に縮める前の一枚絵から作る |
| BUILD_CHINAMPA（チナンパの建設。施設のボタンにも使う） | `Buttons/Builds/` | 農場の建設 | 共通（ボタン） |

チナンパの 3D は漁船のまま（湖の上に畑を置くモデルは、ゲームで見てから考える）。

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| Itzcoatl の一枚絵 | oil painting portrait of Itzcoatl, ruler of Tenochtitlan around 1435, lean man in his fifties with a calm sharp gaze, turquoise pointed diadem, jade ear ornaments, cloak of woven cotton with a serpent pattern fully covering the chest, half body, background of an island city with white temples on a wide lake and long green field beds with canoes between them | モンテスマ（羽根の大きな頭飾り）と見分けられるようにする |
| Itzcoatl_Angry | 同じ絵で、眉を寄せ、口を固く結んでいる | 構図は変えない |
| BUILD_CHINAMPA | a long rectangular bed of maize and flowers standing just above a shallow lake, held by a woven fence and willow trees, a small canoe beside it | 農場のボタンと見分けられるように、周りを水にする |

## AL. ジウスドラ（2026-12-25）

`civ-design` の分。仕様と作り方は J・K と同じ。`<名前>` は `ziusudra`。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Ziusudra_Happy.dds / Ziusudra_Angry.dds（指導者の一枚絵、2 枚） | `art-src/ziusudra/handoff/Art/LeaderHeads/Ziusudra/` | ギルガメッシュ（3D） | G の国王と同じ形式と手順 |
| LEADER_ZIUSUDRA（ボタン） | `Buttons/LeaderHeads/` | ギルガメッシュ | 縦に縮める前の一枚絵から作る |
| PROMOTION_WATERS_OF_DEATH（死の水の渡し） | `Buttons/Promotions/` | 航海術 II | 共通（ボタン） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| Ziusudra の一枚絵 | oil painting portrait of Ziusudra, legendary Sumerian king who survived the flood, very old man with calm deep eyes, shaved head, long white square-cut beard, white woolen fleece robe fully covering the chest, plain gold band on the head, half body, background of a still sea at sunrise with a great reed boat resting on a green shore | ギルガメッシュ（黒いひげの戦士の王）と見分けられるようにする |
| Ziusudra_Angry | 同じ絵で、眉を寄せ、空が暗い雲に変わっている | 構図は変えない |
| PROMOTION_WATERS_OF_DEATH | a small Sumerian reed boat with a lone ferryman passing between floes of ice on dark water | 小さい画像でも、船と氷がはっきり見えるように |

## AM. 赤毛のエイリーク（2026-12-25）

`civ-design` の分。仕様と作り方は J・K と同じ。`<名前>` は `erik_the_red`。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| ErikTheRed_Happy.dds / ErikTheRed_Angry.dds（指導者の一枚絵、2 枚） | `art-src/erik_the_red/handoff/Art/LeaderHeads/ErikTheRed/` | ラグナル（3D） | G の国王と同じ形式と手順 |
| LEADER_ERIK_THE_RED（ボタン） | `Buttons/LeaderHeads/` | ラグナル | 縦に縮める前の一枚絵から作る |
| PROMOTION_DRIFT_ICE（流氷渡り） | `Buttons/Promotions/` | 航海術 II | 共通（ボタン） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| ErikTheRed の一枚絵 | oil painting portrait of Erik the Red, Norse explorer around 985, broad man in his thirties with long wild red hair and a full red beard, weathered face with a confident half smile, fur-trimmed dark green cloak held by a large silver brooch over a wool tunic, half body, background of a green fjord under snowy mountains with a longship at the shore | ラグナルと見分けられるように、兜をかぶせず、緑の景色と赤い髪を目立たせる |
| ErikTheRed_Angry | 同じ絵で、眉を寄せ、歯を食いしばっている | 構図は変えない |
| PROMOTION_DRIFT_ICE | a line of footprints crossing floating ice floes on dark blue water toward a snowy shore | 死の水の渡し（船と氷）と見分けられるように、船を描かない |

## AN. インドネシア（2026-12-25）

`civ-design` の文明インドネシア（指導者ガジャ・マダ）の分。仕様と作り方は J・K と同じ。画像は `art-src/indonesia/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/indonesia/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| GajahMada_Happy.dds / GajahMada_Angry.dds（指導者の一枚絵、2 枚） | `art-src/indonesia/handoff/Art/LeaderHeads/GajahMada/` | スーリヤヴァルマン2世（3D） | G の国王と同じ形式と手順 |
| LEADER_GAJAH_MADA（ボタン） | `Buttons/LeaderHeads/` | スーリヤヴァルマン2世 | 縦に縮める前の一枚絵から作る |
| FlagDECAL_Indonesia.dds（旗） | `art-src/indonesia/handoff/Art/Interface/TeamColor/` | クメール | 128×128、DXT5、ミップマップ 3 |
| CIVILIZATION_INDONESIA（文明のボタン） | `Buttons/Civilizations/` | クメール | 旗の図柄から |
| BONUS_NUTMEG・BONUS_CLOVES・BONUS_CINNAMON（ナツメグ・クローブ・シナモン） | `Buttons/`（資源） | 香辛料のボタン | 共通（ボタン）。文字の中の小さい絵（GameFont。今は香辛料の 28 番）と地面の 3D は香辛料のまま |
| UNIT_INDONESIA_KRIS（クリス剣士） | `Buttons/Units/` | 剣士のボタン | 共通（ボタン）。3D は剣士のまま |
| BUILDING_INDONESIA_CANDI（チャンディ） | `Buttons/Buildings/` | モニュメントのボタン | 共通（ボタン） |

旗ができたら、新しい `ART_DEF_CIVILIZATION_INDONESIA` が要る。

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| GajahMada の一枚絵 | oil painting portrait of Gajah Mada, first minister of Majapahit around 1340, powerful broad-faced man in his forties with a stern determined look, hair tied up in a high knot, thin moustache, gold ear ornaments and collar, dark red batik cloth with gold pattern draped over one shoulder and fully covering the chest, hand on the hilt of a kris, half body, background of a red brick split gate and tropical trees at sunset | 顔はよく知られた素焼きの像をなぞらず、新しく描く |
| GajahMada_Angry | 同じ絵で、眉を寄せ、クリスの柄を強く握っている | 構図は変えない |
| 旗・文明のボタン | an eight-pointed sun emblem of Majapahit (Surya Majapahit), eight pointed rays around a round center, simple flat emblem | 旗は白い図柄だけを残す。人や文字は入れない |
| BONUS_NUTMEG | two whole nutmeg seeds, one of them wrapped in bright red mace, and a split yellow fruit | 3 つを並べたときに色で見分けられるように: ナツメグは赤と黄 |
| BONUS_CLOVES | a small heap of dried dark brown cloves with a sprig of pink-green clove buds | クローブは濃い茶色と緑 |
| BONUS_CINNAMON | a bundle of rolled cinnamon sticks tied with a cord | シナモンは明るい茶色の棒 |
| UNIT_INDONESIA_KRIS | a Javanese warrior in dark red batik holding a long wavy kris blade in front of him, side view | 波打つ刃が 64 px でも分かるように大きく描く |
| BUILDING_INDONESIA_CANDI | a tall slender Javanese stone temple with a stepped pointed tower on a square base, seen from the front, palm trees beside it | クメールの寺院と見分けられるように、塔は 1 つだけにする |

## AO. 織田信長（2026-12-25）

`civ-design` の分。仕様と作り方は J・K と同じ。`<名前>` は `oda_nobunaga`。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| OdaNobunaga_Happy.dds / OdaNobunaga_Angry.dds（指導者の一枚絵、2 枚） | `art-src/oda_nobunaga/handoff/Art/LeaderHeads/OdaNobunaga/` | 徳川家康（3D） | G の国王と同じ形式と手順 |
| LEADER_ODA_NOBUNAGA（ボタン） | `Buttons/LeaderHeads/` | 徳川家康 | 縦に縮める前の一枚絵から作る |
| PROJECT_BURN_HOLY_CITY（聖都焼き討ち） | `Buttons/Projects/` | 略奪 | 共通（ボタン） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| OdaNobunaga の一枚絵 | oil painting portrait of Oda Nobunaga, Japanese warlord around 1575, lean man in his early forties with a long narrow face, thin moustache and sharp eyes, hair tied up in a topknot, faint cool smile, black samurai armor under a red European velvet cape with a white ruff collar, half body, background of a golden folding screen with a tall castle tower | 徳川家康・豊臣秀吉・北条時宗と見分けられるように、兜をかぶせず、南蛮風の赤いマントとひだ襟を目立たせる。長興寺の肖像画をなぞらず、新しく描く |
| OdaNobunaga_Angry | 同じ絵で、笑みを消し、目を細めてにらんでいる | 構図は変えない |
| PROJECT_BURN_HOLY_CITY | a five-roofed Japanese pagoda on a dark forested mountain, engulfed in flames at night, orange glow and smoke | 人は描かない |

## AP. メイヴ（2026-12-25）

`civ-design` の分。仕様と作り方は J・K と同じ。`<名前>` は `medb`。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Medb_Happy.dds / Medb_Angry.dds（指導者の一枚絵、2 枚） | `art-src/medb/handoff/Art/LeaderHeads/Medb/` | ブーディカ（3D） | G の国王と同じ形式と手順 |
| LEADER_MEDB（ボタン） | `Buttons/LeaderHeads/` | ブーディカ | 縦に縮める前の一枚絵から作る |
| PROJECT_CURSE_OF_MACHA（マハの呪い） | `Buttons/Projects/` | 多神教（技術） | 共通（ボタン） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| Medb の一枚絵 | oil painting portrait of Queen Medb of Connacht, legendary Iron Age Irish queen, proud woman in her forties with long pale golden hair, confident half smile, heavy twisted gold torc, gold circlet, crimson wool cloak fastened with a large round brooch, holding a slender spear, half body, background of misty green Irish hills with a herd of cattle and a round earthwork fort | ブーディカ（赤毛）と見分けられるように、淡い金髪にし、金の飾りで豊かさを見せる。背景に牛を入れる。肌の出ない衣装にする |
| Medb_Angry | 同じ絵で、笑みを消し、あごを上げて見下ろしている | 構図は変えない |
| PROJECT_CURSE_OF_MACHA | a ghostly red-cloaked woman running ahead of two chariot horses under a stormy sky, shields and spears of fallen asleep warriors in the grass below | 顔は細かく描かない |

## AQ. アッシリア（2026-12-25）

`civ-design` の文明アッシリア（指導者ティグラト・ピレセル3世・アッシュールバニパル）の分。仕様と作り方は J・K と同じ。画像は `art-src/assyria/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/assyria/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| TiglathPileser_Happy.dds / TiglathPileser_Angry.dds（指導者の一枚絵、2 枚） | `art-src/assyria/handoff/Art/LeaderHeads/TiglathPileser/` | ギルガメシュ（3D） | G の国王と同じ形式と手順 |
| Ashurbanipal_Happy.dds / Ashurbanipal_Angry.dds（指導者の一枚絵、2 枚） | `art-src/assyria/handoff/Art/LeaderHeads/Ashurbanipal/` | ハンムラビ（3D） | G の国王と同じ形式と手順 |
| LEADER_TIGLATH_PILESER・LEADER_ASHURBANIPAL（ボタン） | `Buttons/LeaderHeads/` | ギルガメシュ・ハンムラビ | 縦に縮める前の一枚絵から作る |
| FlagDECAL_Assyria.dds（旗） | `art-src/assyria/handoff/Art/Interface/TeamColor/` | バビロニア | 128×128、DXT5、ミップマップ 3 |
| CIVILIZATION_ASSYRIA（文明のボタン） | `Buttons/Civilizations/` | バビロニア | 旗の図柄から |
| UNIT_ASSYRIA_SIEGE_TOWER（攻城塔） | `Buttons/Units/` | カタパルトのボタン | 共通（ボタン）。3D はカタパルトのまま |
| BUILDING_ASSYRIA_EKAL_MASHARTI（エカル・マシャルティ） | `Buttons/Buildings/` | 兵舎のボタン | 共通（ボタン） |

旗ができたら、新しい `ART_DEF_CIVILIZATION_ASSYRIA` が要る。

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| TiglathPileser の一枚絵 | oil painting portrait of King Tiglath-Pileser III of Assyria around 740 BC, powerful man in his fifties with a hard calm look, long square-cut beard in rows of tight curls, shoulder-length curled hair, tall conical royal cap with a small spike and a wide band of rosettes, fringed robe of deep blue and white, one hand on a long staff, half body, background of an army camp with round tents before the walls of a city at dawn | ギルガメシュ・ハンムラビと見分けられるように、先のとがった高い冠をはっきり描く |
| TiglathPileser_Angry | 同じ絵で、眉を寄せ、杖を強く握っている | 構図は変えない |
| Ashurbanipal の一枚絵 | oil painting portrait of King Ashurbanipal of Assyria around 645 BC, man in his forties with an attentive proud look, long square-cut curled beard, diadem of gold rosettes instead of a tall crown, richly embroidered dark red robe with fringes, gold bracelets with rosettes, a writing stylus stuck in his belt, holding a clay tablet covered with cuneiform, half body, background of a palace room with shelves of clay tablets lit by an oil lamp | ティグラト・ピレセル3世と見分けられるように、冠はかぶらせず、粘土板の棚を背景にする。腰の筆記具は獅子狩りの浮き彫りから |
| Ashurbanipal_Angry | 同じ絵で、眉を寄せ、粘土板を強く握っている | 構図は変えない |
| 旗・文明のボタン | the winged sun disk of Assyria with the god Ashur drawing a bow inside the ring, simple flat emblem, wings spread wide | 旗は白い図柄だけを残す。64 px でも翼と輪が分かるように単純にする |
| UNIT_ASSYRIA_SIEGE_TOWER | an Assyrian siege engine on wheels covered with hides, a low tower with archers at the front and a long battering pole pushed against a brick wall, on an earth ramp, side view | カタパルトと見分けられるように、投げる腕を描かない |
| BUILDING_ASSYRIA_EKAL_MASHARTI | a walled Assyrian palace of the arsenal with stepped battlements, a gate flanked by two winged bulls, chariots and spears in the courtyard, seen from above at an angle | 門の両側の有翼の牡牛を大きく描く |

## AR. 周公旦と周の諸侯・プトレマイオス3世（2026-12-25）

`civ-design` の中国の指導者の周公旦、その属国になる 6 国、エジプトの指導者のプトレマイオス3世の分。仕様と作り方は J・K と同じ。画像は `art-src/zhou/handoff/`・`art-src/ptolemy/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| DukeOfZhou_Happy.dds / DukeOfZhou_Angry.dds（指導者の一枚絵、2 枚） | `art-src/zhou/handoff/Art/LeaderHeads/DukeOfZhou/` | 始皇帝（3D） | G の国王と同じ形式と手順 |
| PtolemyIII_Happy.dds / PtolemyIII_Angry.dds（指導者の一枚絵、2 枚） | `art-src/ptolemy/handoff/Art/LeaderHeads/PtolemyIII/` | アレクサンドロス（3D） | G の国王と同じ形式と手順 |
| LEADER_DUKE_OF_ZHOU・LEADER_PTOLEMY_III（ボタン） | `Buttons/LeaderHeads/` | 始皇帝・アレクサンドロス | 縦に縮める前の一枚絵から作る |
| 諸侯の君主 6 人の一枚絵（優先度は低い。TaigongWang・Boqin・DukeOfShao・ShuYu・KangShu・WeiziQi） | `art-src/zhou/handoff/Art/LeaderHeads/` | 王建・始皇帝・クビライ（3D） | 1 人 1 枚でよい（表情の違いはなし） |
| FlagDECAL_Qi.dds ほか 6 国の旗 | `art-src/zhou/handoff/Art/Interface/TeamColor/` | 中国 | 128×128、DXT5、ミップマップ 3 |
| CIVILIZATION_QI ほか 6 国の文明のボタン | `Buttons/Civilizations/` | 中国 | 旗の図柄から |

旗ができたら、国ごとに新しい `ART_DEF_CIVILIZATION_*` が要る。

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| DukeOfZhou の一枚絵 | oil painting portrait of the Duke of Zhou, Chinese regent around 1040 BC, dignified man in his fifties with a calm kind look, long thin black beard, hair tied in a topknot under a flat ritual cap, dark silk robe with cloud patterns crossed at the chest, a ritual bronze vessel with inscriptions behind him | 秦より 800 年前の人物。玉すだれの付いた皇帝の冠や、後の時代の官服を描かない |
| DukeOfZhou_Angry | 同じ絵で、眉を寄せ、目を伏せずに見すえている | 構図は変えない |
| PtolemyIII の一枚絵 | oil painting portrait of King Ptolemy III Euergetes of Egypt around 240 BC, heavy-set Macedonian man in his forties with curly hair and clean-shaven round face, white cloth diadem tied behind the head, purple cloak over a white Greek tunic, one hand on a papyrus scroll, the harbor and lighthouse of Alexandria behind | ギリシャ風の王で、ファラオの頭巾は描かない。大灯台は遠くに小さく |
| PtolemyIII_Angry | 同じ絵で、笑みを消し、巻物を引き寄せている | 構図は変えない |
| 諸侯の一枚絵 | oil painting portrait of a feudal lord of the early Zhou dynasty around 1040 BC, robe crossed at the chest, topknot with a small bronze cap | 6 人を見分ける持ち物: 太公望は釣り竿（白髪の老人）、伯禽は竹簡、召公は甘棠の枝、唐叔虞は桐の葉（若者）、康叔は青銅の斧、微子啓は殷の白い衣と青銅の酒器 |
| 6 国の旗・文明のボタン | ancient Chinese bronze inscription character on a plain field | 国の名の一字（斉・魯・燕・晋・衛・宋）を金文風の太い線で。旗は白い図柄だけを残す。64 px でも読めるように、字の形は単純にする |

## AS. 琉球（2026-12-25）

`civ-design` の文明琉球（指導者尚真王）の分。仕様と作り方は J・K と同じ。画像は `art-src/ryukyu/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/ryukyu/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| ShoShin_Happy.dds / ShoShin_Angry.dds（指導者の一枚絵、2 枚） | `art-src/ryukyu/handoff/Art/LeaderHeads/ShoShin/` | 始皇帝（3D） | G の国王と同じ形式と手順 |
| LEADER_SHO_SHIN（ボタン） | `Buttons/LeaderHeads/` | 始皇帝 | 縦に縮める前の一枚絵から作る |
| FlagDECAL_Ryukyu.dds（旗） | `art-src/ryukyu/handoff/Art/Interface/TeamColor/` | 朝鮮 | 128×128、DXT5、ミップマップ 3 |
| CIVILIZATION_RYUKYU（文明のボタン） | `Buttons/Civilizations/` | 朝鮮 | 旗の図柄から |
| UNIT_RYUKYU_TRIBUTE_SHIP（進貢船） | `Buttons/Units/` | キャラベル船のボタン | 共通（ボタン）。3D はキャラベル船のまま |
| BUILDING_RYUKYU_GUSUKU（グスク） | `Buttons/Buildings/` | 城のボタン | 共通（ボタン） |

旗ができたら、新しい `ART_DEF_CIVILIZATION_RYUKYU` が要る。

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| ShoShin の一枚絵 | oil painting portrait of King Sho Shin of Ryukyu around 1500, calm man in his thirties with a thin moustache and a small beard, black Ming style crown with rows of coloured beads and a golden hairpin, red silk robe with golden dragons and a jade belt, half body, background of a red wooden palace hall above curved limestone walls and a blue bay with junks | 始皇帝・王建と見分けられるように、赤い宮殿と青い海を背景にする |
| ShoShin_Angry | 同じ絵で、眉を寄せ、口を結んでいる | 構図は変えない |
| 旗・文明のボタン | the crest of the Ryukyu royal house, three comma shapes swirling to the left inside a circle, simple flat emblem | 旗は白い図柄だけを残す。朝鮮の旗と見分けられるように、巴を 3 つはっきり描く |
| UNIT_RYUKYU_TRIBUTE_SHIP | a Ryukyuan tribute junk with a high stern, a flat bow, a large painted eye on the side, ribbed sails and many long flags, side view on a blue sea | キャラベル船と見分けられるように、舷側の目と、桟の入った帆を大きく描く |
| BUILDING_RYUKYU_GUSUKU | an Okinawan gusuku castle on a green hill, long curved walls of pale limestone with a small arched gate, no towers, sea behind, seen from above at an angle | 西洋の城と見分けられるように、塔を描かず、曲がった石垣を大きく描く |

## AT. 一覧に漏れていた分（2026-12-26）

各節の表にない、またはプロンプトのない分。元の PNG の置き場所は、イロコイの節にある 2 つが `art-src/iroquois/`、クレタの弓が `art-src/minoa/`、諸侯のボタンが `art-src/zhou/`。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| PROMOTION_CRETAN_BOW（クレタの弓） | `Buttons/Promotions/` | 訓練4 | 昇進のプロンプト |
| LEADER_TAIGONG_WANG・LEADER_BOQIN・LEADER_DUKE_OF_SHAO・LEADER_SHU_YU・LEADER_KANG_SHU・LEADER_WEIZI_QI（ボタン、6 枚） | `Buttons/LeaderHeads/` | 王建・始皇帝・クビライ | AR の一枚絵（縦に縮める前）から作る |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| PROMOTION_CRETAN_BOW | a double-curved composite bow with one arrow pointing up, flat bright gold silhouette | 本体の訓練の昇進と見分けられるように、弓を大きく 1 つだけ描く |
| PROMOTION_STEPPE_UNITY（V の節） | a Mongol spirit banner, a tall pole with a round top and a thick ring of horsehair hanging from it, flat white and gold shapes | 旗布は描かない。馬の毛の束を太くする |
| PROCESS_RUHR（V の節） | a Ruhr steelworks at dusk, two tall blast furnaces and a chimney against an orange glowing sky, a railway line in front | 鉄道の作業のボタンと見分けられるように、高炉を大きく描く |
| PROMOTION_COUNTING_COUP（V の節の題材を簡略に） | a long curved coup stick with two hanging feathers, flat bright gold and white shapes | 人と馬は描かない |
| PROMOTION_BLACK_HILLS（V の節の題材を簡略に） | three pine trees on a dark hill in front of one white granite peak | 人は描かない |
| PROMOTION_COASTAL_GUARD（AF の節の題材を簡略に） | a low stone wall above one large curling wave, a Japanese longbow standing behind the wall, flat bright shapes | 人は描かない |
| PROMOTION_WATERS_OF_DEATH・PROMOTION_DRIFT_ICE（AL・AM の節の題材を簡略に） | a reed boat between two white ice floes ／ footprints across three white ice floes | 人は描かない。並べたときに、船の有無で見分けられるようにする |

## AU. ストラティオティス（2026-12-26）

バシレイオス2世の固有ユニット（労働者の置き換え）。仕様は他のユニットのボタンと同じ。元の PNG は `art-src/basil_ii/`。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| UNIT_BYZANTINE_STRATIOTES | `Buttons/Units/` | 労働者 | 共通（肖像のボタン）。3D は労働者のまま |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| UNIT_BYZANTINE_STRATIOTES | a Byzantine farmer soldier in a padded tunic and simple iron helmet, holding a spear in one hand and a farming mattock over the shoulder | 兵士と農民の両方と分かるように、槍と鍬を大きく描く |

## AV. ヘラクレス（2027-01-01）

`civ-design` のギリシャの 4 人目の指導者の分。仕様と作り方は J・K と同じ。画像は `art-src/heracles/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/heracles/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Heracles_Happy.dds / Heracles_Angry.dds（指導者の一枚絵、2 枚） | `art-src/heracles/handoff/Art/LeaderHeads/Heracles/` | アレクサンドロス（3D） | G の国王と同じ形式と手順 |
| LEADER_HERACLES（ボタン） | `Buttons/LeaderHeads/` | アレクサンドロス | 縦に縮める前の一枚絵から作る |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of the Greek hero Heracles, broad shouldered man in his thirties with short curly dark hair and a thick beard, the head of a lion skin worn as a hood with its paws tied on his chest, a heavy olive wood club resting on his shoulder, half body, background of rocky hills by the sea with two rivers | 獅子の頭の頭巾と棍棒を大きく描く。ひげのない若いアレクサンドロス、花冠のフィリッポス2世と見分けられるように |
| Heracles_Angry | 同じ絵で、眉を寄せ、口を結んでいる | 構図は変えない |

## AW. フィレンツェ共和国とコジモ・デ・メディチ（2027-01-01）

`civ-design` の新しい文明の分。仕様と作り方は J・K と同じ。画像は `art-src/florence/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/florence/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Cosimo_Happy.dds / Cosimo_Angry.dds（指導者の一枚絵、2 枚） | `art-src/florence/handoff/Art/LeaderHeads/Cosimo/` | オラニエ公ヴィレム1世（3D） | G の国王と同じ形式と手順 |
| LEADER_COSIMO（ボタン） | `Buttons/LeaderHeads/` | オラニエ公ヴィレム1世 | 縦に縮める前の一枚絵から作る |
| FlagDECAL_Florence（旗）・CIVILIZATION_FLORENCE（ボタン） | `Art/Interface/TeamColor/`・`Buttons/Civilizations/` | ローマ | ヴェネツィアの旗と同じ形式 |
| UNIT_FLORENCE_CONDOTTIERE | `Buttons/Units/` | 騎士 | 共通（肖像のボタン）。3D は騎士のまま |
| BUILDING_FLORENCE_BOTTEGA | `Buttons/Buildings/` | 溶鉱炉 | 共通（建造物のボタン）。3D は溶鉱炉のまま |
| PROMOTION_CONDOTTA（コンドッタ） | `Buttons/Promotions/` | 戦闘Ⅰ | 共通（昇進のボタン） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Cosimo de' Medici around 1450, lean elderly Florentine man with a long hooked nose, deep lines and a clean shaven face, plain dark red robe and a soft red cap, folded hands holding a small account book, half body, background of the cathedral of Florence with its red dome seen through a window | 白いひげの総督ダンドロと見分けられるように、ひげを描かない。質素な服にする |
| Cosimo_Angry | 同じ絵で、眉を寄せ、口を結んでいる | 構図は変えない |
| 旗・文明のボタン | the Florentine lily, a stylized fleur-de-lis with two thin stamens between the petals, simple flat red emblem | フランスの百合と見分けられるように、花びらの間の 2 本の雄しべをはっきり描く |
| UNIT_FLORENCE_CONDOTTIERE | an Italian mercenary captain of the 1430s in full plate armour and a large round red hat, on a white horse, holding a commander's baton | 兜の騎士と見分けられるように、大きな丸い帽子と指揮棒を描く |
| BUILDING_FLORENCE_BOTTEGA | a Renaissance workshop open to a street, an unfinished painting on an easel, a marble bust and a small furnace glowing at the back | 溶鉱炉と見分けられるように、絵と胸像を手前に大きく描く |
| PROMOTION_CONDOTTA | a rolled parchment contract with a red wax seal beside three gold coins, flat bright shapes | 人は描かない |

## AX. 水晶宮の万国博覧会（2027-01-01）

`civ-design` のヴィクトリアの固有プロジェクトの分。仕様と作り方は J・K と同じ。画像は `art-src/exhibition/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/exhibition/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| PROJECT_CRYSTAL_PALACE（水晶宮の万国博覧会） | `Buttons/Projects/` | 蒸気機関（技術） | 共通（ボタン） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| PROJECT_CRYSTAL_PALACE | the Crystal Palace of 1851, a long hall of white iron and glass with a high arched transept, small flags of many nations along the roof, a green park in front | 中央のアーチの屋根を大きく描く |

## AY. スレイマンの宰相イブラヒム（2027-01-02）

`civ-design` のスレイマンの固有ユニットの分。仕様と作り方は J・K と同じ。画像は `art-src/ibrahim/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/ibrahim/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| UNIT_IBRAHIM（イブラヒム） | `Buttons/Units/` | 大スパイ | 共通（肖像のボタン）。3D は古代の大スパイのまま。兵科 `UNITCOMBAT_IBRAHIM` のボタンにも使う |
| PROMOTION_IBRAHIM_FAVORITE（スルタンの寵臣） | `Buttons/Promotions/` | 士気 | 共通（昇進のボタン） |
| PROMOTION_IBRAHIM_PASHA（パシャ） | `Buttons/Promotions/` | 都市の守備Ⅰ | 共通（昇進のボタン） |
| PROMOTION_IBRAHIM_FALCONER（鷹匠頭） | `Buttons/Promotions/` | 歩哨 | 共通（昇進のボタン） |
| PROMOTION_IBRAHIM_SERASKER（総司令官） | `Buttons/Promotions/` | 都市の襲撃Ⅰ | 共通（昇進のボタン） |
| PROMOTION_IBRAHIM_GATEKEEPER（門衛長） | `Buttons/Promotions/` | 衛生兵Ⅰ | 共通（昇進のボタン） |
| PROMOTION_IBRAHIM_CHAMBERLAIN（小姓頭） | `Buttons/Promotions/` | 戦術 | 共通（昇進のボタン） |
| PROMOTION_IBRAHIM_GRAND_VIZIER（大宰相） | `Buttons/Promotions/` | 統率力 | 共通（昇進のボタン） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| UNIT_IBRAHIM | Ibrahim Pasha, Ottoman grand vizier of the 1520s, a slim man about thirty years old with a short dark beard, a large white turban and a gold embroidered kaftan, calm half smile, background of a palace door | スレイマンと見分けられるように、若く、細い顔にする |
| PROMOTION_IBRAHIM_FAVORITE | a gold signet ring with a red stone on dark green silk, flat bright shapes | 人は描かない |
| PROMOTION_IBRAHIM_PASHA | an Ottoman tugh, a pole with a gold crescent ball and two white horse tails, flat bright shapes | 房は 2 本 |
| PROMOTION_IBRAHIM_FALCONER | a falcon with spread wings on a leather glove, flat bright shapes | 鷹を大きく描く |
| PROMOTION_IBRAHIM_SERASKER | a curved Ottoman sabre in front of a broken city wall, flat bright shapes | 城壁の割れ目をはっきり描く |
| PROMOTION_IBRAHIM_GATEKEEPER | a tall palace gate with a pointed arch, half open, warm light behind it, flat bright shapes | 門を中央に描く |
| PROMOTION_IBRAHIM_CHAMBERLAIN | a gold key on a red cushion, flat bright shapes | 鍵を大きく描く |
| PROMOTION_IBRAHIM_GRAND_VIZIER | a large white turban with a jeweled plume above a sealed scroll, flat bright shapes | 顔は描かない |

## AZ. クロムウェル（2027-01-02）

`civ-design` のイギリスの新しい指導者の分。仕様と作り方は J・K と同じ。画像は `art-src/cromwell/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/cromwell/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Cromwell_Happy.dds / Cromwell_Angry.dds（指導者の一枚絵、2 枚） | `art-src/cromwell/handoff/Art/LeaderHeads/Cromwell/` | オラニエ公ヴィレム1世（3D） | G の国王と同じ形式と手順 |
| LEADER_CROMWELL（ボタン） | `Buttons/LeaderHeads/` | オラニエ公ヴィレム1世 | 縦に縮める前の一枚絵から作る |
| PROMOTION_NEW_MODEL_ARMY（ニューモデル軍） | `Buttons/Promotions/` | 戦闘術Ⅴ | 共通（昇進のボタン） |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Oliver Cromwell around 1650, English general in his early fifties, strong plain face with a large nose, heavy brow and a wart below the lower lip, thinning shoulder length brown hair, small moustache, black steel plate armour with a plain wide white linen collar, stern steady eyes, half body, background of a grey field with lines of cavalry under a cloudy sky | ウィリアム3世（巻き毛のかつらと鎧）と見分けられるように、かつらを描かず、薄い地毛にする。王冠と飾りは描かない |
| Cromwell_Angry | 同じ絵で、眉を寄せ、口を固く結び、正面をにらむ目にする | 構図は変えない |
| PROMOTION_NEW_MODEL_ARMY | a lobster-tailed steel cavalry helmet with a face guard of three bars above a broken golden crown, flat bright shapes | 兜を大きく、割れた王冠を下に小さく描く |

## BA. スキタイとトミュリス（2027-01-02）

`civ-design` の新しい文明の分。仕様と作り方は J・K と同じ。画像は `art-src/scythia/handoff/` の下に `Assets/` と同じ構成で置く（Claude がコピーする）。元の PNG は `art-src/scythia/` に置く。

| Type（ファイル名） | 置き場所 | 今の流用 | 作り方 |
|---|---|---|---|
| Tomyris_Happy.dds / Tomyris_Angry.dds（指導者の一枚絵、2 枚） | `art-src/scythia/handoff/Art/LeaderHeads/Tomyris/` | ブーディカ（3D） | G の国王と同じ形式と手順 |
| LEADER_TOMYRIS（ボタン） | `Buttons/LeaderHeads/` | ブーディカ | 縦に縮める前の一枚絵から作る |
| FlagDECAL_Scythia（旗）・CIVILIZATION_SCYTHIA（ボタン） | `Art/Interface/TeamColor/`・`Buttons/Civilizations/` | モンゴル | ヴェネツィアの旗と同じ形式 |
| UNIT_SCYTHIA_SAKA_HORSE_ARCHER | `Buttons/Units/` | 弓騎兵 | 共通（肖像のボタン）。3D は弓騎兵のまま |
| BUILDING_SCYTHIA_KURGAN | `Buttons/Buildings/` | モニュメント | 共通（建造物のボタン）。3D はモニュメントのまま |

### プロンプト（{subject}）

| Type | {subject} | 注意 |
|---|---|---|
| 指導者の一枚絵 | oil painting portrait of Tomyris, queen of the Massagetae around 530 BC, woman of about fifty with a weathered proud face and dark braided hair with grey strands, tall pointed felt cap with golden plaques of running deer, dark red wool coat edged with gold, a composite bow on her back, half body, background of an evening steppe with wagons and horses | ブーディカ（赤毛の若い女王）と見分けられるように、黒髪と高い帽子にする |
| Tomyris_Angry | 同じ絵で、眉を寄せ、片手に黒い革袋を握っている | 血は描かない。構図は変えない |
| 旗・文明のボタン | the golden stag of Kostromskaya, a recumbent Scythian deer with its legs folded and a long row of curled antlers over its back, simple flat emblem in one color | 枝角の渦を大きく描く。モンゴルの旗の馬と見分けられるようにする |
| UNIT_SCYTHIA_SAKA_HORSE_ARCHER | a Saka rider in a tall pointed cap and patterned trousers, turning in the saddle to shoot a short curved bow backwards | 弓騎兵と見分けられるように、高い帽子と後ろ向きの射撃を描く |
| BUILDING_SCYTHIA_KURGAN | a tall round grassy burial mound on the steppe with a stone figure on its top and a ring of horsemen around it | 塚を画面いっぱいに描く。騎手は小さく |
