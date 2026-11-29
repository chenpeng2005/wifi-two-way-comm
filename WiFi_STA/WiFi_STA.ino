/* 实训作业：WiFi 双向通信 —— STA 端（ESP32，连接 AP 并自动回复）
 * 串口监视器请设 115200，编码选 UTF-8
 * 收到“你好”后自动回“收到”
 */

#include <WiFi.h>

const char*    SSID = "ESP32_AP";      // 与 AP 端热点名称一致
const char*    PASS = "12345678";      // 与 AP 端密码一致
const char*    HOST = "192.168.4.1";    // AP 端默认 IP（AP 模式下固定）
const uint16_t PORT = 8080;             // 与 AP 端端口一致

WiFiClient client;

void connectServer() {
  while (!client.connected()) {
    Serial.print("正在连接 AP 端服务器……");
    if (client.connect(HOST, PORT)) {
      Serial.println("成功");
    } else {
      Serial.println("失败，1 秒后重试");
      delay(1000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("==== STA 端已启动 ====");
  WiFi.mode(WIFI_STA);                  // 工作在 STA 模式
  WiFi.begin(SSID, PASS);

  Serial.print("正在连接热点 ");
  Serial.print(SSID);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("WiFi 已连接，本机 IP：");
  Serial.println(WiFi.localIP());

  connectServer();
  Serial.println("等待接收 AP 端消息……");
}

void loop() {
  if (!client.connected()) connectServer();

  if (client.available()) {
    String rx = client.readStringUntil('\n');
    rx.trim();
    if (rx.length() > 0) {
      Serial.print("接收到：");
      Serial.println(rx);                // 打印 接收到：你好
      client.print("收到\n");             // 自动回复
      Serial.println("已自动回复：收到");
    }
  }
}
