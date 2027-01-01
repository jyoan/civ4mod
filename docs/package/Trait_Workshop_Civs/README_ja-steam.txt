Trait Workshop: Civilizations（トレイトワークショップ：シヴィライゼーションズ）
Civilization IV: Beyond the Sword（Steam 英語版 3.19 + 非公式日本語化パッチ）用 Mod

バージョン: 3.0
作者: jyoan
連絡先: https://forums.civfanatics.com/members/jyoan.292259/（civfanatics のアカウント）


1. この Mod について
--------------------

Trait Workshop: Civilizations は、Beyond the Sword のすべての文明と指導者に、
それぞれ固有の志向を与える Mod です。

- 48 の文明に、文明の志向が付きます（日本の武士道、エジプトのナイルの賜物、
  中国の諸子百家など）。日本・ドイツ・ビザンチンには 2 つ付きます。うち 14 は、
  この Mod で加える新しい文明です: バチカン・フン・ハワイ・ヴァンダル・
  マプチェ・イロコイ・ブラジル・ヴェネツィア・オーストリア・ミノア・
  ヒッタイト・インドネシア・アッシリア・琉球。
- 90 人の指導者は、ゲームの基本志向 2 つに加えて、3 つ目の固有の志向を持ちます
  （ハンニバルのアルプス越え、ナポレオンの大陸軍、徳川家康の鎖国など。例外が
  数人います）。うち 38 人は新しい指導者です。

狙いは、どの文明でも遊び方が変わることです。効果は重ならないようにしてあり、
多くはゲームになかった新しいルールです（エジプトは川を掘り、アメリカは本国の
植民地から始まり、神聖ローマは属国の諸侯と一緒に始まり、マヤは暦で偉人を
得る、など）。

この Mod は、志向のための XML のタグと Python のフックの枠組み
「Trait Workshop」の上に作っています。すべて XML と Python で書いてあるので、
Mod 作者向けの大きな例にもなっています。枠組みは同梱しているので、別に
インストールする必要はありません。

各志向の効果と、その魅力・ほかとの違いは Manual\civilizations.md にあります。
Manual フォルダのほかの章は、枠組みの Mod 作者向けマニュアルです
（まず Manual\README.md）。


2. 必要なもの
-------------

- Civilization IV: Beyond the Sword の Steam 版（英語、3.19）。
- 非公式日本語化パッチ「Civ4 BtS 日本語化パッチ for Steam」（Civ4 Multi Wiki、
  Ver 1.0.7。http://civ4multi.info/patch/）。インストールすると
  Civ4BeyondSword_japan.exe ができます。
- ほかには何も要りません。この Mod は専用の CvGameCoreDLL.dll を持っていて、
  ゲーム本体のファイルは変更しません。

英語のままで遊ぶなら、日本語化パッチは要りません。その場合は、英語版の zip を
使ってください。


3. インストール
---------------

1. zip ファイルを Steam 版 Beyond the Sword の Mods フォルダに展開します。例:
     C:\Program Files (x86)\Steam\steamapps\common\Sid Meier's Civilization IV Beyond the Sword\Beyond the Sword\Mods\
   Mods\<MODNAME>\ の中に Assets・Manual・<MODNAME>.ini ができます。
2. 日本語化パッチの起動方法で起動します。Steam からは起動せず、デスクトップの
   ショートカット「Civ4 BtSを日本語で起動（Steam版）」か、Beyond the Sword
   フォルダの Civ4BeyondSword_japan.exe から起動してください。
3. 「アドバンス」→「MODをロード」→ <MODNAME> を選びます。

この zip の文言は、日本語化パッチと同じ「フランス語」の枠に日本語を入れてあります。
ゲームの言語はパッチの案内どおりにしてください（オプションの言語がフランス語）。

アンインストールは、フォルダを削除するだけです。

新しいバージョンを入れるときは、先に古いフォルダを削除してください。
更新のあとにゲームの動きがおかしいときは、ゲームを終了した状態で、
ゲームのキャッシュ（%LOCALAPPDATA%\My Games\beyond the sword\cache の
*.dat）を削除してください。


4. 遊び方
---------

- いつもどおり文明と指導者を選びます。選択画面に志向が出て、ペディアと国旗の
  マウスオーバーに詳しい効果が出ます。
- ゲームの基本志向（攻撃志向・創造志向など）の効果は Beyond the Sword のまま
  です。
- ゲームオプション「文明志向オフ」「指導者志向オフ」で、新しい文明の志向や、
  指導者の固有の志向を外せます。
- AI も新しい志向を使います。
- ミノスの迷宮とハドリアヌスの長城の壁は、万里の長城の絵で描きます。線に替える
  方法は Manual\labyrinth-walls.md にあります。
- 枠組みの機能もすべて入っています: ゲームオプション「マルチプルプロダクション」
  「AI同士の戦争」、AI 観戦（Ctrl+Shift+O）、都市画面の産出の内訳、地球儀
  ビューの「地域」レイヤー、Unofficial 3.19 Patch。Manual\misc.md を参照して
  ください。


5. 注意
-------

- ほかの Mod や、Mod なしのゲーム、この Mod の 2.0 以前のセーブは使えません。
  新しいゲームで始めてください。
- マルチプレイでは、全員が同じバージョンの Mod を使ってください。
- 志向の数値は、バランス調整で変わることがあります。


6. ライセンス
-------------

この Mod の成果物（DLL のソースの改変・XML・Python・マニュアル）は、自分の
Mod の一部としても、自由に使い、改変し、再配布してかまいません。その際は
Trait Workshop: Civilizations のクレジットを書いてください。

ただし、ほかの人が作った部分には当てはまりません。

- CvGameCoreDLL のソースは、Firaxis Games の Civilization IV: Beyond the
  Sword の SDK を元にしており、その SDK の規約に従います。
- Unofficial 3.19 Patch は、その作者（jdog5000 氏、denev 氏、ほかの協力者）
  のものです。
- Mod にコピーしたゲーム本体のファイルは、Firaxis Games・2K Games・
  サイバーフロントのものです。
- ほかの Mod の 3D モデル（魔神と台風は Fall from Heaven 2、双胴カヌーは
  CivGoldEmpires からの引用）は、それぞれの作者のものです。


7. クレジット
-------------

- Firaxis Games: Civilization IV: Beyond the Sword と、その SDK。
- jdog5000 氏、denev 氏、ほかの協力者: Unofficial 3.19 Patch。
- denev 氏: マルチプルプロダクションのルールは Multiple Production Mod の
  ものです。
- Kael 氏と Fall from Heaven 2 のチーム: 呪文の仕組みと、いくつかのタグの
  名前（資源・施設・昇進の効果）、魔神の 3D モデル（Djinn）、台風の
  3D モデル（Air Elemental から腕を消したもの）。
- ex 氏の CivGoldEmpires: 双胴カヌーの 3D モデル（引用）。
- Caveman2Cosmos のチーム: いくつかのタグの名前。
- FastBtS(Mikado_ex): AI のターンを短くする改善。許可をくださった Mikado_ex 氏に
  感謝します。その一部は、Sloptimized SDK の説明をもとに書かれたものです。
- 新しいボタンなどの画像の多くは、OpenAI Codex で作成しました。
