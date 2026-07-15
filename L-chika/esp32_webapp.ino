/*
 * ESP32-S3 シンプルWebアプリ (LED ON/OFF制御)
 * -----------------------------------------
 * ・WiFiに接続し、内蔵Webサーバーを起動
 * ・ブラウザからLEDのON/OFFを切り替え可能
 * ・現在の状態、稼働時間、WiFi電波強度(RSSI)を表示
 *
 * 【使い方】
 * 1. 下記の WIFI_SSID / WIFI_PASSWORD を自分の環境に書き換える
 * 2. LED_PIN を自分の基板のLEDピンに合わせて書き換える
 *    (多くのESP32-S3 DevKitC-1系は GPIO48 がRGB LED、
 *     単純なON/OFF LEDなら GPIO2 などの場合が多いです。
 *     不明な場合は基板のシルク印刷や購入元のピン配置図を確認してください)
 * 3. Arduino IDEで「ESP32S3 Dev Module」を選択して書き込み
 * 4. シリアルモニタ(115200bps)を開き、表示されたIPアドレスに
 *    同じWiFiに繋いだPC/スマホのブラウザでアクセスする
 */

#include <WiFi.h>
#include <WebServer.h>

// ==== 環境に合わせて書き換えてください ====
const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const int   LED_PIN       = 2;  // 基板に合わせて変更
// ==========================================

WebServer server(80);
bool ledState = false;

// トップページのHTML(ボタンでLEDをON/OFF、2秒ごとに状態を自動更新)
String buildHtml() {
  String html = R"HTML(
<!DOCTYPE html>
<html lang="ja">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>ESP32-S3 Web App</title>
<style>
  body {
    font-family: -apple-system, "Helvetica Neue", Arial, sans-serif;
    background: #0f172a;
    color: #e2e8f0;
    display: flex;
    flex-direction: column;
    align-items: center;
    padding: 40px 20px;
    margin: 0;
  }
  h1 { font-size: 1.4rem; margin-bottom: 4px; }
  .sub { color: #94a3b8; font-size: 0.85rem; margin-bottom: 32px; }
  .card {
    background: #1e293b;
    border-radius: 16px;
    padding: 28px 32px;
    width: 100%;
    max-width: 320px;
    box-shadow: 0 4px 20px rgba(0,0,0,0.3);
    text-align: center;
  }
  .led-dot {
    width: 60px; height: 60px;
    border-radius: 50%;
    margin: 0 auto 20px;
    background: %LED_COLOR%;
    box-shadow: 0 0 24px %LED_GLOW%;
    transition: all 0.2s;
  }
  button {
    background: #6366f1;
    color: white;
    border: none;
    padding: 14px 28px;
    border-radius: 10px;
    font-size: 1rem;
    font-weight: 600;
    cursor: pointer;
    width: 100%;
  }
  button:active { background: #4f46e5; }
  .info {
    margin-top: 24px;
    text-align: left;
    font-size: 0.85rem;
    color: #94a3b8;
    line-height: 1.8;
  }
  .info b { color: #e2e8f0; }
</style>
</head>
<body>
  <h1>ESP32-S3 Web App</h1>
  <div class="sub">Simple LED Controller</div>
  <div class="card">
    <div class="led-dot"></div>
    <form action="/toggle" method="POST">
      <button type="submit">%BUTTON_LABEL%</button>
    </form>
    <div class="info">
      <div>状態: <b>%STATE_TEXT%</b></div>
      <div>稼働時間: <b>%UPTIME%</b> 秒</div>
      <div>WiFi電波強度: <b>%RSSI%</b> dBm</div>
      <div>IPアドレス: <b>%IP%</b></div>
    </div>
  </div>
</body>
</html>
)HTML";

  html.replace("%LED_COLOR%", ledState ? "#facc15" : "#334155");
  html.replace("%LED_GLOW%",  ledState ? "#facc15aa" : "transparent");
  html.replace("%BUTTON_LABEL%", ledState ? "LEDを消す" : "LEDを点ける");
  html.replace("%STATE_TEXT%", ledState ? "ON" : "OFF");
  html.replace("%UPTIME%", String(millis() / 1000));
  html.replace("%RSSI%", String(WiFi.RSSI()));
  html.replace("%IP%", WiFi.localIP().toString());

  return html;
}

void handleRoot() {
  server.send(200, "text/html", buildHtml());
}

void handleToggle() {
  ledState = !ledState;
  digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  server.sendHeader("Location", "/");
  server.send(303); // トップページへリダイレクト
}

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.printf("WiFiに接続中: %s\n", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int retry = 0;
  while (WiFi.status() != WL_CONNECTED && retry < 40) {
    delay(500);
    Serial.print(".");
    retry++;
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\n接続失敗。SSID/パスワードを確認してください。");
    return;
  }

  Serial.println("\n接続成功!");
  Serial.print("ブラウザで以下にアクセスしてください: http://");
  Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, handleRoot);
  server.on("/toggle", HTTP_POST, handleToggle);
  server.begin();
  Serial.println("Webサーバー起動完了");
}

void loop() {
  server.handleClient();
}
