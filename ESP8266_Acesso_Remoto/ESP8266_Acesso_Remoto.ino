#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// Rede Wi-Fi onde o ESP8266 esta instalado
const char* SSID  = "NOME_DA_REDE";
const char* SENHA = "SENHA_DA_REDE";

// Login da pagina (acesso pela internet)
const char* USUARIO_WEB = "admin";
const char* SENHA_WEB   = "m2m2026";

const int PINO_CARGA = D1;   // LED ou modulo rele
bool ligado = false;

// IP fixo: necessario para o redirecionamento de porta no roteador
IPAddress ip(192, 168, 0, 50);
IPAddress gateway(192, 168, 0, 1);
IPAddress mascara(255, 255, 255, 0);
IPAddress dns(8, 8, 8, 8);

ESP8266WebServer server(80);

String pagina() {
  String estado = ligado ? "LIGADO" : "DESLIGADO";
  String cor = ligado ? "#2e7d32" : "#c62828";
  String html = "<!DOCTYPE html><html><head><meta charset='utf-8'>"
    "<meta name='viewport' content='width=device-width, initial-scale=1'>"
    "<title>ESP8266 - M2M</title><style>"
    "body{font-family:Arial;text-align:center;margin-top:40px}"
    "a{display:inline-block;padding:16px 32px;margin:8px;font-size:20px;"
    "color:#fff;text-decoration:none;border-radius:8px}"
    ".on{background:#2e7d32}.off{background:#c62828}"
    "</style></head><body><h2>Controle remoto - ESP8266</h2>";
  html += "<p>Estado da carga: <b style='color:" + cor + "'>" + estado + "</b></p>";
  html += "<a class='on' href='/ligar'>LIGAR</a>";
  html += "<a class='off' href='/desligar'>DESLIGAR</a>";
  html += "<p>Ligado ha " + String(millis() / 1000) + " s | Sinal Wi-Fi: "
          + String(WiFi.RSSI()) + " dBm</p></body></html>";
  return html;
}

bool autenticar() {
  if (!server.authenticate(USUARIO_WEB, SENHA_WEB)) {
    server.requestAuthentication();
    return false;
  }
  return true;
}

void voltarParaInicio() {
  server.sendHeader("Location", "/");
  server.send(303);
}

void rotaRaiz() {
  if (!autenticar()) return;
  server.send(200, "text/html", pagina());
}

void rotaLigar() {
  if (!autenticar()) return;
  ligado = true;
  digitalWrite(PINO_CARGA, HIGH);
  Serial.println("Comando recebido: LIGAR");
  voltarParaInicio();
}

void rotaDesligar() {
  if (!autenticar()) return;
  ligado = false;
  digitalWrite(PINO_CARGA, LOW);
  Serial.println("Comando recebido: DESLIGAR");
  voltarParaInicio();
}

void rotaStatus() {   // API para outro dispositivo (M2M)
  if (!autenticar()) return;
  server.send(200, "application/json",
              String("{\"carga\":") + (ligado ? 1 : 0) + "}");
}

void setup() {
  Serial.begin(115200);
  pinMode(PINO_CARGA, OUTPUT);
  digitalWrite(PINO_CARGA, LOW);

  WiFi.mode(WIFI_STA);
  WiFi.config(ip, gateway, mascara, dns);
  WiFi.begin(SSID, SENHA);
  Serial.print("Conectando");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.print("\nConectado. IP local: ");
  Serial.println(WiFi.localIP());

  server.on("/", rotaRaiz);
  server.on("/ligar", rotaLigar);
  server.on("/desligar", rotaDesligar);
  server.on("/status", rotaStatus);
  server.begin();
  Serial.println("Servidor HTTP iniciado na porta 80");
}

void loop() {
  server.handleClient();
}
