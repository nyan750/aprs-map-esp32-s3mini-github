# APRS Map Viewer ― ESP32-S3 Super Mini 用ファームウェア一式

対象ボード： ESP32-S3 Super Mini（Flash 4MB）
機能： APRS／航空機（FLIGHT）／船舶（AIS）のマップ表示。タブ順 FLIGHT／AIS／APRS、起動時は FLIGHT。
ADS-B は adsb.lol 主＋adsb.fi 予備の二重化、AIS は Open Waters スナップショットのみ（キー不要）。

今回（v29／v31b／v43／v42t／v45s）の変更： APRSの局をAPRS標準シンボルアイコン（aprs.fi と同じ絵柄、16×16）で表示するようにしました。また、局のシンボル情報も保存されるようになり、再起動後も最初からアイコンで表示されます（従来はシンボルが保存されず、再起動すると丸マーカーに戻って、次のビーコンを受信するまでアイコンになりませんでした）。

## 書き込み方法

- `*-app-0x10000.bin` … アプリ単体。**0x10000** に書き込み。設定と生成済みマップは残ります
- `*-full-0x0.bin` … フルイメージ。**0x0** に書き込み。設定（Wi-Fi・中心座標など）が初期化されます
- 初回起動時は Wi-Fi アクセスポイント「APRSMap-Setup」が出るので、スマホで接続して
  http://192.168.4.1 から Wi-Fi と中心座標を設定してください。マップは自動生成されます
- 稼働中の設定変更も同じポータルです： BOOT ボタンを2秒長押しで AP モード起動（自動オフなし）、
  もう一度2秒長押しで閉じます
- この GitHub 版は初期中心が東京になっています（ポータルで変更可）

## 共通配線（表示）

SCK=GPIO12／MOSI=GPIO11／MISO=GPIO13／DC=GPIO9／CS=GPIO10／RST=GPIO8

## ボタン版の操作（v31b／v43／v45s 共通）

ボタンは A=GPIO4／B=GPIO5／C=GPIO6／D=GPIO7 を GND へ（内部プルアップ）。

- 短押し A／B／C ＝ 画面切替 FLIGHT／AIS／APRS（同じ画面をもう一度押すと LIST）
- 長押し A ＝ ズーム−、B ＝ ズーム+、C ＝ 最初の縮尺に戻す
- D 短押し ＝ 次の対象（中央表示、ズームは変わりません）、D 長押し ＝ 選択中の対象の詳細
- LIST 中： A 短押し ＝ 選択 −、B 短押し ＝ 選択 ＋（端で回ります。離した瞬間に動作し、押し続けても連続移動しません）、A・B・C の長押し ＝ 選んだ対象の詳細、D ＝ 閉じる
- 詳細表示中： 短押し ＝ 閉じるだけ（画面は切り替わりません）、長押しは何もしません
- ボタン版の配色： 選択中の対象は赤、移動中の APRS 局はシアンの三角形＋シアンの軌跡、詳細・LIST の背景は黒です（タッチ版は選択中＝黄色、移動局＝赤、背景は濃いグレー）

## 各ファームの説明

### 1. v29 ― 2.8インチ・タッチ版（env: esp32-s3-supermini）
- ファイル： aprs-map-s3mini-v29-app-0x10000.bin ／ aprs-map-s3mini-v29-full-0x0.bin
- パネル： 赤基板 2.8" TFT 240x320（ILI9341系）、抵抗膜タッチ付き
- タッチ配線： CLK=GPIO6／DIN=GPIO5／DO=GPIO4／CS=GPIO2／IRQ=GPIO1
- 電源： パネル VCC は 5V（J1 オープン）、LED は 3.3V
- 操作： タブをタップで画面切替、同じタブ再タップで LIST、[-][+] でズーム、対象タップで詳細

### 2. v31b ― 2.8インチ・ボタン版（env: esp32-s3-supermini-btn）
- ファイル： aprs-map-s3mini-v31b-app-0x10000.bin ／ aprs-map-s3mini-v31b-full-0x0.bin
- パネル： v29 と同じ 2.8" パネル（タッチは使いません）
- 操作： 上記「ボタン版の操作」のとおり

### 3. v43 ― 赤い3.5インチ・ボタン版（env: esp32-s3-supermini-35）
- ファイル： aprs-map-s3mini-v43-app-0x10000.bin ／ aprs-map-s3mini-v43-full-0x0.bin
- パネル： 赤基板 '3.5" TFT SPI 480X320 V1.0'（ILI9488系、タッチなし）
- 電源： VCC 5V（J1 オープン）、LED 3.3V
- v29 系からの追加： 設定ポータルが AP モード（BOOT 2秒長押し、自動オフなし）

### 4. v42t ― 赤い3.5インチ・タッチ版（env: esp32-s3-supermini-35touch）
- ファイル： aprs-map-s3mini-v42t-app-0x10000.bin ／ aprs-map-s3mini-v42t-full-0x0.bin
- パネル： v40 と同じ 3.5" パネルのタッチ付きモジュール用
- 注意： タッチコントローラのないパネルではタッチは反応しません（表示はします）

### 5. v45s ― 青基板 ST7796・ボタン版（env: esp32-s3-supermini-35s）
- ファイル： aprs-map-s3mini-v45s-app-0x10000.bin ／ aprs-map-s3mini-v45s-full-0x0.bin
- パネル： 青基板 3.5" ST7796 320x480 モジュール（8ピン SPI）
- 配線は共通配線のとおり（モジュール側表記 SCL／SDA／RST／DC／CS）
- 電源： VCC・BL とも **3.3V**（5V 不可）
- v43s の後継版です（詳細を閉じたとき右側に黒い消し残りが出る問題を修正）。実機確認はこれからです
- 注意： v42 系（ILI9488用）ではこのモジュールは動きません
