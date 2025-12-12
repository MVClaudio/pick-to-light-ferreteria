#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_NeoPixel.h>


#define PIN_LEDS 4
#define NUM_LEDS 30
#define BRIGHTNESS 50
Adafruit_NeoPixel pixels(NUM_LEDS, PIN_LEDS, NEO_GRB + NEO_KHZ800);


const char* ssid = "";
const char* password = "";

WebServer server(80);


int producto_activo = -1;


struct Producto {
  String sku;
  String nombre;
  String medida;
  int casillero;
  int led_inicio;
};

Producto inventario[10] = {
  {"TORN-001", "Tornillo Roscalata", "1/4 x 2 pulgadas", 1, 0},
  {"TORN-002", "Tornillo Roscalata", "1/4 x 2.5 pulgadas",  2, 3},
  {"TORN-003", "Tornillo Roscalata", "5/16 x 2 pulgadas",   3, 6},
  {"TORN-004", "Tornillo Volcanita", "6x1 5/8 pulgadas",     4, 9},
  {"TORN-005", "Tornillo Volcanita", "6x2 pulgadas",         5, 12},
  {"CLAV-001", "Clavo Acero",        "2 pulgadas",      6, 15},
  {"CLAV-002", "Clavo Acero",        "3 pulgadas",      7, 18},
  {"CLAV-003", "Clavo Acero",        "4 pulgadas",      8, 21},
  {"TUER-001", "Tuerca Hexagonal",   "1/4 pulgadas",    9, 24},
  {"TUER-002", "Tuerca Hexagonal",   "3/8 pulgadas",    10, 27}
};


void handleRoot() {
  String html = "<!DOCTYPE html><html><head><meta charset='utf-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<title>Sistema Pick-to-Light</title>";
  html += "<style>";
  html += "body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background-color: #f4f7f6; text-align: center; margin: 0; padding: 20px; }";
  html += "h1 { color: #333; margin-bottom: 30px; }";
  html += ".grid { display: flex; flex-wrap: wrap; justify-content: center; gap: 20px; }";
  html += ".card { background: white; width: 300px; padding: 20px; border-radius: 12px; box-shadow: 0 4px 6px rgba(0,0,0,0.1); text-align: left; border-top: 5px solid #007bff; transition: transform 0.2s; }";
  html += ".card:hover { transform: translateY(-5px); }";
  html += ".card-active { border-top: 5px solid #ffc107; background-color: #fff9db; border: 2px solid #ffc107; }";
  html += ".sku { font-weight: bold; color: #555; font-size: 0.9em; display: flex; justify-content: space-between; }";
  html += ".name { font-size: 1.2em; font-weight: bold; margin: 10px 0; color: #222; }";
  html += ".medida { color: #666; margin-bottom: 15px; }";
  html += "a { text-decoration: none; }";
  html += ".btn { display: block; width: 100%; padding: 12px 0; background: #007bff; color: white; text-align: center; border-radius: 8px; font-weight: bold; cursor: pointer; }";
  html += ".btn-on { display: block; width: 100%; padding: 12px 0; background: #ffc107; color: #333; text-align: center; border-radius: 8px; font-weight: bold; cursor: default; }";
  html += ".btn-confirm { display: block; width: 100%; max-width: 400px; margin: 40px auto; padding: 15px; background: #28a745; color: white; text-align: center; border-radius: 10px; font-weight: bold; font-size: 1.2em; box-shadow: 0 4px 10px rgba(40,167,69,0.3); }";
  
  html += "</style></head><body>";

  html += "<h1>Sistema Pick-to-Light</h1>";
  html += "<div class='grid'>";
  for (int i = 0; i < 10; i++) {
    
    
    bool esActivo = (i == producto_activo);
    
    
    if (esActivo) {
      html += "<div class='card card-active'>"; 
    } else {
      html += "<div class='card'>"; 
    }

    html += "<div class='sku'><span>" + inventario[i].sku + "</span><span>Casillero " + String(inventario[i].casillero) + "</span></div>";
    html += "<div class='name'>" + inventario[i].nombre + "</div>";
    html += "<div class='medida'>" + inventario[i].medida + "</div>";
    
    
    if (esActivo) {
        
        html += "<a class='btn-on'>LUZ ENCENDIDA</a>";
    } else {
        
        html += "<a class='btn' href='/activar?id=" + String(i) + "'>ACTIVAR LED</a>";
    }
    
    html += "</div>";
  }

  html += "</div>";
  
  
  html += "<a class='btn-confirm' href='/apagar'> CONFIRMAR RETIRO</a>";
  
  html += "</body></html>";

  server.send(200, "text/html", html);
}


void handleActivar() {
  if (server.hasArg("id")) {
    int id = server.arg("id").toInt();
    if (id >= 0 && id < 10) {
      pixels.clear(); 
      producto_activo = id; 
      
      int led = inventario[id].led_inicio;
      pixels.setPixelColor(led, pixels.Color(0, 255, 0));     
      pixels.setPixelColor(led + 1, pixels.Color(0, 255, 0)); 
      pixels.show();
      
      Serial.print("Activado ID: "); Serial.println(id);
    }
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleApagar() {
  pixels.clear();
  pixels.show();
  
  
  producto_activo = -1;
  
  Serial.println("Apagado total");
  server.sendHeader("Location", "/");
  server.send(303);
}
void setup() {
  Serial.begin(115200);
  pixels.begin(); pixels.show();

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  
  Serial.println("\n--- CONECTADO ---");
  Serial.print("IP: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/activar", handleActivar);
  server.on("/apagar", handleApagar);
  
  server.begin();
}

void loop() {
  server.handleClient();
}