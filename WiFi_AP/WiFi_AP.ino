/* 实训作业：WiFi 双向通信 —— AP 端（ESP32，热点 + TCP 服务器）
 * 串口监视器请设 115200，编码选 UTF-8
 * 流程：串口输入“你好”并回车 -> 发给 STA；STA 回复“收到” -> 串口打印出来
 */

#include <WiFi.h>

const char*    AP_SSID = "ESP32_AP";    // 热点名称，STA 端要改成一致
const char*    AP_PASS = "12345678";    // 热点密码（至少 8 位）
const uint16_t PORT    = 8080;          // TCP 端口，STA 端要一致

WiFiServer server(PORT);
WiFiClient client;

void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.mode(WIFI_AP);                   // 工作在 AP 模式
  WiFi.softAP(AP_SSID, AP_PASS);

  Serial.println("==== AP 端已启动 ====");
  Serial.print("热点名称："); Serial.println(AP_SSID);
  Serial.print("热点密码："); Serial.println(AP_PASS);
  Serial.print("本机 IP ："); Serial.println(WiFi.softAPIP());   // 默认 192.168.4.1
  Serial.print("TCP 端口："); Serial.println(PORT);
  server.begin();
  Serial.println("等待 STA 连接……");
}

void loop() {
  // 1. 接受 STA 的连接
  if (!client || !client.connected()) {
    WiFiClient nc = server.available();
    if (nc) {
      client = nc;
      Serial.print("STA 已连接，对方 IP：");
      Serial.println(client.remoteIP());
      Serial.println("请在串口输入“你好”并回车：");
    }
  }

  // 2. 串口输入 -> 通过 WiFi 发给 STA
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();
    if (line.length() > 0) {
      if (client && client.connected()) {
        client.print(line + "\n");
        Serial.print("已发送给 STA：");
        Serial.println(line);
      } else {
        Serial.println("STA 尚未连接，发送失败");
      }
    }
  }

  // 3. 接收 STA 的回复并打印
  if (client && client.connected() && client.available()) {
    String rx = client.readStringUntil('\n');
    rx.trim();
    if (rx.length() > 0) {
      Serial.print("收到 STA 发送的：");
      Serial.println(rx);
    }
  }
}
