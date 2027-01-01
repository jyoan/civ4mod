Trait Workshop（トレイトワークショップ）
Civilization IV: Beyond the Sword 日本語版（3.19）用 Mod

バージョン: 3.0
作者: jyoan
連絡先: https://forums.civfanatics.com/members/jyoan.292259/（civfanatics のアカウント）


1. この Mod について
--------------------

Trait Workshop は、Mod 作者向けの枠組みです。主に志向（TraitInfo）に、
XML のタグ・Python のフック・ルールを大量に追加しています。C++ を書かずに、
XML を書くだけで、新しい効果を持つ文明・指導者・ユニット・建物・昇進を作れます。

- 新しい XML の要素（タグとそのノード）が 900 以上。志向・昇進・ユニット・
  建物・施設・社会制度・資源・宗教・企業・諜報任務・指導者などに追加しています。
- Actions: 出来事（都市の建設、戦闘の勝利、技術の獲得など）が起きたときの
  効果を、条件も付けて、XML だけで書けます。志向・ユニット・昇進・建物・技術・
  社会制度・宗教・企業・プロジェクト・施設で使えます。
- Python のフック: Actions で足りないときは、同じ 10 種類の Info が Python の
  式を実行できます。フック用の共通関数は CvHookUtils.py にあります。式を
  間違えると、どのタグの式かが画面に出ます。
- 呪文（ボタンで使うユニットの行動。Fall from Heaven 2 の仕組み）。
- 志向による固有の建物・ユニット・施設・社会制度・資源・生産の種類・
  プロジェクト、社会制度・建物・技術が与える志向。
- Unofficial 3.19 Patch 1.6 を取り込んでいます。

この配布物は枠組みそのもので、新しい文明は入っていません。
「Trait Workshop: Civilizations」は、この枠組みで作った別の Mod で、
ゲームの文明と指導者に新しい志向を与えています。タグの使い方の大きな例にも
なっています。

Mod 作者向けのマニュアルは Manual フォルダにあります。まず Manual\README.md
を読んでください。


2. 必要なもの
-------------

- Civilization IV: Beyond the Sword 日本語版（サイバーフロント版、3.19）。
- ほかには何も要りません。この Mod は専用の CvGameCoreDLL.dll を持っていて、
  ゲーム本体のファイルは変更しません。


3. インストール
---------------

1. zip ファイルを Beyond the Sword(J) の Mods フォルダに展開します。例:
     C:\Program Files (x86)\CYBERFRONT\Sid Meier's Civilization 4(J)\Beyond the Sword(J)\Mods\
   Mods\<MODNAME>\ の中に Assets・Manual・<MODNAME>.ini ができます。
2. Beyond the Sword を起動し、「アドバンス」→「MODをロード」→ <MODNAME> を選びます。

アンインストールは、フォルダを削除するだけです。

新しいバージョンを入れるときは、先に古いフォルダを削除してください。
更新のあとにゲームの動きがおかしいときは、ゲームを終了した状態で、
ゲームのキャッシュ（%LOCALAPPDATA%\My Games\Beyond the Sword(J)\cache の
*.dat）を削除してください。


4. ゲームで変わること
---------------------

新しい文明がなければ、Unofficial Patch を当てた Beyond the Sword と同じように
遊べます。そのうえで、次のものが加わります。

- 新しいゲームオプション:
    マルチプルプロダクション   生産の余りで、キューの次の項目も同じターンに
                               完成させます。
    AI同士の戦争               AI の文明どうしが常に戦争になります。
    文明志向オフ・指導者志向オフ
                               文明の志向、または指導者の固有の志向を外します。
- 新しい諜報任務: 偉人の暗殺、偉人の誘拐、任意の社会制度・任意の宗教
  （国教なしも）の強制。
- AI 観戦: シングルプレイ中に Ctrl+Shift+O を押すと、自分の文明を手放して
  AI の対戦を眺められます。Enter で 1 ターン進み、Space で連続再生します。
  元には戻せません。
- 都市画面の生産・商業・食料の内訳に、産出の出元が出ます。
- 地球儀ビューに「地域」のレイヤー（新世界・海外・首都から遠い場所）が
  加わります。
- ゲーム本体のいくつかの不具合を直しています（Manual\misc.md）。


5. 注意
-------

- ほかの Mod や、Mod なしのゲーム、この Mod の 2.0 以前のセーブは使えません。
  新しいゲームで始めてください。
- マルチプレイでは、全員が同じバージョンの Mod を使ってください。
- AI は、新しいタグのすべてを上手に使えるわけではありません。この枠組みで
  Mod を作るときは、自分の志向について確かめてください。


6. 自分の Mod を作るには
------------------------

この Mod のフォルダを新しい名前でコピーし（<MODNAME>.ini も新しい名前に
変えます）、そこに XML と Python を足します。Mod のファイルは、ゲーム本体の
同じ名前のファイルを置き換えるので、本体のファイルを Assets の下の同じ
相対パスにコピーしてから変更してください。

はじめて作る人は、Manual\first-trait.md（最初の志向を作る）から始めてください。
順番にまねするだけで、自分の志向を持つ指導者で遊べます。コピーして使える
見本は Manual\samples.md にあります。

共通のルールと章の一覧は Manual\README.md にあります。この Mod の C++ を
ほかの DLL Mod に組み込む方法は Manual\porting.md にあります。

Trait Workshop は、自分の Mod に使ってかまいません（7 を参照）。


7. ライセンス
-------------

この Mod の成果物（DLL のソースの改変・XML・Python・マニュアル）は、自分の
Mod の一部としても、自由に使い、改変し、再配布してかまいません。その際は
Trait Workshop のクレジットを書いてください。

ただし、ほかの人が作った部分には当てはまりません。

- CvGameCoreDLL のソースは、Firaxis Games の Civilization IV: Beyond the
  Sword の SDK を元にしており、その SDK の規約に従います。
- Unofficial 3.19 Patch は、その作者（jdog5000 氏、denev 氏、ほかの協力者）
  のものです。
- Mod にコピーしたゲーム本体のファイルは、Firaxis Games・2K Games・
  サイバーフロントのものです。


8. クレジット
-------------

- Firaxis Games: Civilization IV: Beyond the Sword と、その SDK。
- jdog5000 氏、denev 氏、ほかの協力者: Unofficial 3.19 Patch。
- denev 氏: マルチプルプロダクションのルールは Multiple Production Mod の
  ものです。
- Kael 氏と Fall from Heaven 2 のチーム: 呪文の仕組みと、いくつかのタグの
  名前（資源・施設・昇進の効果）。
- Caveman2Cosmos のチーム: いくつかのタグの名前。
- FastBtS(Mikado_ex): AI のターンを短くする改善。許可をくださった Mikado_ex 氏に
  感謝します。その一部は、Sloptimized SDK の説明をもとに書かれたものです。
