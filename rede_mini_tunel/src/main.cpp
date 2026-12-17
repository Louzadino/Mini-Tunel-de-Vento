#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>

/* 
 * Configuracoes de Rede e do Endpoint HTTP POST do Node-RED
 */
const char* WIFI_SSID     = "Interneterus";
const char* WIFI_PASSWORD = "ultrabots3";

/* IP local do PC */
const char* NODERED_URL = "http://192.168.100.101:1880/pid";

#define RXD2 16
#define TXD2 17

static WiFiClient wifiClient;
static HTTPClient http;

static void conectar_wifi(void) {
    if (WiFi.status() == WL_CONNECTED) {
        return;
    }

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    Serial.print("Conectando ao Wi-Fi");

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nWi-Fi conectado! IP da ESP32: " + WiFi.localIP().toString());
}

void setup() {
    Serial.begin(115200);

    /* UART2 conectada ao conversor de nivel (9600 bps, mesmo baud do ATmega328P) */
    Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
    Serial2.setTimeout(40); /* Evita travar 1s caso chegue linha incompleta */

    conectar_wifi();

    /* Mantem conexao HTTP reutilizavel para suportar envios a cada 200 ms */
    http.setReuse(true);
    http.setTimeout(500);
}

void loop() {
    if (WiFi.status() != WL_CONNECTED) {
        conectar_wifi();
    }

    /* Se houver mais de uma linha acumulada no buffer, le ate a mais recente */
    String ultimoJsonValido = "";
    while (Serial2.available() > 0) {
        String linha = Serial2.readStringUntil('\n');
        linha.trim();

        if (linha.startsWith("{") && linha.endsWith("}")) {
            ultimoJsonValido = linha;
        }
    }

    if (ultimoJsonValido.length() > 0) {
        Serial.println("RX -> POST: " + ultimoJsonValido);

        if (http.begin(wifiClient, NODERED_URL)) {
            http.addHeader("Content-Type", "application/json");
            int codigoHttp = http.POST(ultimoJsonValido);

            if (codigoHttp <= 0) {
                Serial.printf("Falha no HTTP POST: %s\n",
                              http.errorToString(codigoHttp).c_str());
            }
            http.end();
        }
    }
}