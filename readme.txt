初代MSX専用80文字BIOS ROM

MSXIOI/MeSXの80文字モードをBASICやNextorから利用可能にするBIOS ROMです。DOS1、DOS2上での動作は未確認です。
動作未確認ですがpico9918でも動くのではないかと思います。
MSX2同様にwidth 80やmode 80(mode 80については注意事項あり後述4)で80文字モードになります。
差分と適用ツールの提供です。手順にに従ってご自分でROMファイルを作成して下さい。
初代MSX(MSX1)専用です念の為。

御注意
ROM容量の都合でテープ入出力機能を潰しています。テープ入出力機能は一切機能しません(IOエラーとなります)
MeSXの初版ファームウェアは80文字モードを搭載していません。
最新版ファームウェアにpico9918相当の80文字モードを搭載したので最新版ファームウェアを使用して下さい。

別途必要なもの

* この80文字BIOS ROMを使用するMSXから抜き出したBIOS ROMファイル(32kバイト) FM-XやHB-8000(v1.2)等、一部の機種のものはNGです。
* MSX2の「SUBROM」(ここ重要)ファイル(16kバイト) 韓国の大宇電子やMSX2+のものはNGです。
* 48kバイトのROMファイルに対応したROMカートリッジ類(MSXπでok)又はMSX本体に適合する交換用EPROM等(MeSXの場合はこれらは不要です)
* xdelta3コマンド(バイナリパッチツール オンラインサービスもあるようです(例 https://kotcrab.github.io/xdelta-wasm/))
* patcherツールを動作せるWindows PC

80文字BIOS ROM作成手順

1 xdelta3を用いてMSX2のSUBROMからパッチファイルを生成する

コマンド例

xdelta3 -d -s <MSX2のSUBROMファイル> patch.xdelta patch.rom

# patch.xdeltaはここにあるファイルです。
# patch.romは作成するパッチファイルです。
# xdelta3コマンドがチェックサムエラーを出す場合は他機種のSUBROMファイルで試してください。
# オンラインサービスで生成した場合は生成したファイルをpatch.romとしてください。

2 作成したパッチファイルをMSXのBIOS ROMファイルに適用する

2.1 80文字BIOS ROMをカートリッジからロードする場合

patcher -l <MSXのBIOS ROMファイル> patch.rom <作成する80文字BIOS ROMファイル>

# patcherはここにあるpatcher.exeです。Windows用です。
# patch.romは1で作成したパッチファイルです。
# "-l"オプションはBIOSローダー付きの80文字BIOS ROMファイルを作成する事を意味します。

2.2 本体のBIOS ROMを80文字BIOS ROMに(物理的に)交換する場合(MeSXはこちら)

patcher <MSXのBIOS ROMファイル> patch.rom <作成する80文字BIOS ROMファイル>

# patcherはここにあるpatcher.exeです。Windows用です。
# patch.romは1で作成したパッチファイルです。

3 使い方

3.1 80文字BIOS ROMをカートリッジからロードする場合

作成した80文字BIOS ROMファイル(48kバイト)を48kバイトのファイルに対応したROMカートリッジ類に書込みして下さい。
MSXπの場合はromflash機能やロム魂、ロムの嵐からロード可能です。
(ロム魂、ロムの嵐の場合は拡張子を.normal.romにします)

ROMカートリッジを挿すスロットについて。
* Nextorと併用する場合
任意のスロットに挿してください。(基本スロット、拡張スロット問いません)
* Nextorを使用しない場合
一番若い基本スロットに挿してください。

MSX本体にMSXIOIを装着すれば80文字モードが使用出来るようになります。

3.2 本体のBIOS ROMを80文字BIOS ROMに(物理的に)交換する場合(MeSXはこちら)

作成した80文字BIOS ROMファイル(32kバイト)をEPROM等に焼いて本体に取付して下さい。
MeSXの場合は作成した80文字BIOS ROMファイル(32kバイト)を使ってuf2ファイルを作成して下さい。

MSXの場合はMSXIOIを装着すれば80文字モードが使用出来るようになります。
MeSXの場合はファームウェアを書き込むだけで80文字モードが使用出来るようになります。

4 command2.comのmodeコマンドについて

command2.com version 2.44のmodeコマンドは初代MSX上で41以上の値を受け付けないのでcommand2.comにパッチをあてるか、代わりにここにあるmode80.comを使用して下さい。
# v2.44未満のバージョンは41以上の値を指定可能です。

* command2.comパッチ方法
パッチ対象ファイル
https://github.com/Konamiman/Nextor/releases/download/v2.1.0/tools.zip
に含まれるcommand2.com

ファイルオフセット0x034Eの0x29を0x51に書き換えるだけ。

* mode80.com使用方法

mode80 <41～80の値>
値を省略した場合は80が指定されたものとして処理します。値を省略する場合はmode80の後ろにスペースを入れないで下さい。
