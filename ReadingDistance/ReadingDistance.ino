#include <WiFi.h>
#include "Dashboard.h"

char ssid[] = "30N1F";
char password[] = "0933461691";

constexpr int triggerPin = 4;  // PF11
constexpr int echoPin = 5;     // PF12, requires a 3.3 V Echo signal
WiFiServer server(80);

float measureDistance() {
    digitalWrite(triggerPin, LOW);
    delayMicroseconds(2);
    digitalWrite(triggerPin, HIGH);
    delayMicroseconds(12);
    digitalWrite(triggerPin, LOW);

    const unsigned long duration = pulseIn(echoPin, HIGH, 30000UL);
    const float distance = duration / 58.0f;
    return distance >= 2.0f && distance <= 400.0f ? distance : -1.0f;
}

void sendHeader(WiFiClient& client, const char* status, const char* type, size_t length) {
    client.print("HTTP/1.1 ");
    client.println(status);
    client.print("Content-Type: ");
    client.println(type);
    client.print("Content-Length: ");
    client.println(length);
    client.print("Cache-Control: no-store\r\nConnection: close\r\n\r\n");
}

void serve(WiFiClient& client) {
    char requestLine[128];
    size_t length = 0;
    bool firstLine = true;
    bool hasHeaderText = false;
    const unsigned long started = millis();

    while (millis() - started < 1000) {
        if (!client.available()) {
            if (!client.connected()) return;
            delay(1);
            continue;
        }
        const int byte = client.read();
        if (byte < 0 || byte == '\r') continue;
        if (firstLine && byte != '\n') {
            if (length == sizeof(requestLine) - 1) return;
            requestLine[length++] = static_cast<char>(byte);
        } else if (firstLine) {
            requestLine[length] = '\0';
            firstLine = false;
        } else if (byte != '\n') {
            hasHeaderText = true;
        } else if (hasHeaderText) {
            hasHeaderText = false;
        } else {
            if (strncmp(requestLine, "GET / HTTP/", 11) == 0) {
                sendHeader(client, "200 OK", "text/html; charset=utf-8", sizeof(dashboard) - 1);
                client.print(dashboard);
            } else if (strncmp(requestLine, "GET /api/distance HTTP/", 23) == 0) {
                static unsigned long sampledAt = 0;
                static bool sampled = false;
                static float distance = -1.0f;
                if (!sampled || millis() - sampledAt >= 200) {
                    distance = measureDistance();
                    sampledAt = millis();
                    sampled = true;
                }
                char body[48] = "{\"distanceCm\":null}";
                if (distance >= 0) {
                    const unsigned int thousandths = static_cast<unsigned int>(distance * 1000 + 0.5f);
                    snprintf(body, sizeof(body), "{\"distanceCm\":%u.%03u}",
                             thousandths / 1000, thousandths % 1000);
                }
                sendHeader(client, "200 OK", "application/json", strlen(body));
                client.print(body);
            } else {
                sendHeader(client, "404 Not Found", "text/plain", 0);
            }
            return;
        }
    }
}

void setup() {
    Serial.begin(115200);
    pinMode(triggerPin, OUTPUT);
    digitalWrite(triggerPin, LOW);
    pinMode(echoPin, INPUT);

    while (WiFi.begin(ssid, password) != WL_CONNECTED) {
        Serial.println("Wi-Fi connection failed. Retrying...");
        delay(3000);
    }
    server.begin();
    Serial.print("Open http://");
    Serial.println(WiFi.localIP());
}

void loop() {
    WiFiClient client = server.available();
    if (client) {
        serve(client);
        client.stop();
    }
    delay(1);
}
