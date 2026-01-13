

#include <WiFi.h>
// Biblioteca correta para ESP32 é WebServer.h, mas muitas vezes está incluída na WiFi.h
// Se der erro, use #include <ESPWebServer.h> ou #include <WebServer.h> dependendo da sua instalação.
#include <WebServer.h>

// Substitua pelas suas credenciais de rede
const char* ssid = "G6_2774";
const char* password = "senhaforte";

// Pino onde o Relé está conectado (GPIO 2)
const int relePin = 2;
// O relé começa DESLIGADO, e o estado inicial é 'off'.
// A lógica Ativo-Baixo será aplicada nas funções de manipulação.
String releState = "off";

// Cria o objeto do servidor web
WebServer server(80);


// Função para manipular a URL raiz e mostrar o estado atual
void handleRoot() {
 String html = "<!DOCTYPE html><html><head>";
  // Linha CORRIGIDA: Adicione a tag de codificação
  html += "<meta charset=\"UTF-8\">"; 
  html += "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">";
  html += "<link rel=\"icon\" href=\"data:,\">";
  html += "<style>";
  html += "html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}";
  html += ".button { background-color: #4CAF50; border: none; color: white; padding: 16px 40px; text-decoration: none; font-size: 30px; margin: 2px; cursor: pointer;}";
  html += ".button2 { background-color: #ff0000; }"; // Cor vermelha para OFF
  html += "</style></head>";
  html += "<body><h1>Ignitor do Foguete</h1>";
  html += "<p>Endereco IP Local: <strong>";
  html += WiFi.localIP().toString(); // Exibe o IP
  html += "</strong></p>";

  // Display do controle do Relé (GPIO 2)
  html += "<p>Estado: <strong>" + releState + "</strong></p>";
  
  if (releState == "off") {
    html += "<p><a href=\"/on\"><button class=\"button\">LIGAR</button></a></p>";
  } else {
    html += "<p><a href=\"/off\"><button class=\"button button2\">DESLIGAR</button></a></p>";
  }

  html += "</body></html>";
  server.send(200, "text/html", html);
}

// --- FUNÇÕES DE CONTROLE ---

// Função para manipular o LIGAR
void handleReleOn() {
  releState = "on";
  // Ativo-Baixo: LOW LIGA o relé
  digitalWrite(relePin, HIGH); 
  handleRoot();
}

// Função para manipular o DESLIGAR
void handleReleOff() {
  releState = "off";
  // Ativo-Baixo: HIGH DESLIGA o relé
  digitalWrite(relePin, LOW); 
  handleRoot();
}


// --- SETUP E LOOP ---

void setup() {
  Serial.begin(115200);

  // Inicializa o pino de saída
  pinMode(relePin, OUTPUT);

  // Conexão Wi-Fi
  Serial.print("Conectando a ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("");
  Serial.println("WiFi conectado.");
  Serial.print("Endereço IP: ");
  Serial.println(WiFi.localIP());

  // Configura o servidor web para manipular as rotas
  server.on("/", handleRoot);
  server.on("/on", handleReleOn);
  server.on("/off", handleReleOff);
  
  // Inicia o servidor web
  server.begin();
  Serial.println("Servidor HTTP iniciado");
}

void loop() {
  // Manipula requisições de clientes
  server.handleClient();
}