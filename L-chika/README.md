# ESP32-S3 シンプルWebアプリ セットアップ手順

ブラウザからLEDのON/OFFを操作できる、ESP32-S3内蔵Webサーバーのサンプルです。

## 1. 必要なもの
- ESP32-S3搭載ボード(ESP32-S3-DevKitC-1 など)
- USBケーブル(データ通信対応)
- Arduino IDE (2.x推奨)
- ESP32-S3と同じWiFiに繋がるPC/スマホ

## 2. Arduino IDEの準備
1. Arduino IDEを起動し、「ファイル > 環境設定」で
   追加のボードマネージャURLに以下を追加:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
2. 「ツール > ボード > ボードマネージャ」で `esp32` を検索してインストール
3. 「ツール > ボード」から `ESP32S3 Dev Module` を選択
4. 「ツール > USB CDC On Boot」を `Disabled` にする
   (シリアルモニタでログを見るために必要な場合があります)

## 3. コードの書き換え
`esp32_webapp.ino` を開き、以下を自分の環境に合わせて編集:

```cpp
const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const int   LED_PIN       = 2;  // 基板のLEDピンに合わせる
```

> ⚠️ **LED_PINについて**: ESP32-S3-DevKitC-1などはアドレサブルRGB LED(GPIO48、WS2812)を
> 搭載している場合があり、この場合は単純な `digitalWrite` では制御できません。
> その場合は `Adafruit_NeoPixel` や `FastLED` ライブラリの利用が必要です。
> 「LEDが光らない」場合はまずこの点を確認してください。

## 4. 書き込みと動作確認
1. ESP32-S3をPCにUSB接続
2. 「ツール > ポート」で該当するCOMポート/シリアルポートを選択
3. 「書き込み」(→ボタン)をクリック
4. 書き込み完了後、「シリアルモニタ」を開く(通信速度: 115200bps)
5. 以下のようなログが表示されます:
   ```
   WiFiに接続中: YOUR_WIFI_SSID
   ....
   接続成功!
   ブラウザで以下にアクセスしてください: http://192.168.x.x
   ```
6. 表示されたIPアドレスに、同じWiFiに繋いだPCやスマホのブラウザでアクセス
7. 「LEDを点ける」ボタンを押して、実機のLEDが点灯/消灯すれば動作確認完了です

## 5. トラブルシューティング
| 症状 | 確認ポイント |
|---|---|
| WiFiに繋がらない | SSID/パスワードのtypo、2.4GHz帯のWiFiか(ESP32は5GHz非対応) |
| ページが開かない | PCとESP32-S3が同じWiFi(同一ネットワーク)にいるか |
| LEDが反応しない | LED_PINが正しいか、RGB LED(WS2812)ではないか |
| 書き込みできない | USBケーブルがデータ通信対応か、ドライバ(CP210x/CH340等)導入済みか |

## 6. 拡張アイデア
- センサー値(温度・照度など)をページに表示
- 複数LED/リレーの制御
- WebSocketでリアルタイム更新(ページ再読み込み不要に)
- mDNS対応で `http://esp32.local` でアクセス可能に
