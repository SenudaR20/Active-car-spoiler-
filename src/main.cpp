#include <WiFi.h>
#include <ESP32Servo.h>

// Wi-Fi credentials
const char* ssid = "SLT";
const char* password = "pixar@456";

// Servo setup
Servo servo1;
Servo servo2;
const int servoPin1 = 18;  // ESP32 safe GPIO
const int servoPin2 = 19;

// Spoiler positions (adjust to your mechanical setup)
int idlePos1 = 27, idlePos2 = 155;
int leftPos1 = 40, leftPos2 = 180;
int rightPos1 = 0, rightPos2 = 140;
int brakePos1 = 0, brakePos2 = 180;

// Web server on port 80
WiFiServer server(80);
String header;

void setup() {
  Serial.begin(9600);

  // Attach servos
  servo1.attach(servoPin1);
  servo2.attach(servoPin2);

  // Connect to Wi-Fi
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected.");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {
  WiFiClient client = server.available();   // Listen for incoming clients

  if (client) {
    Serial.println("New Client.");
    String currentLine = "";
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        Serial.write(c);
        header += c;

        if (c == '\n') {
          if (currentLine.length() == 0) {
            // Handle requests
            if (header.indexOf("GET /idle") >= 0) {
              servo1.write(idlePos1);
              servo2.write(idlePos2);
            }
            else if (header.indexOf("GET /left") >= 0) {
              servo1.write(leftPos1);
              servo2.write(leftPos2);
            }
            else if (header.indexOf("GET /right") >= 0) {
              servo1.write(rightPos1);
              servo2.write(rightPos2);
            }
            else if (header.indexOf("GET /brake") >= 0) {
              servo1.write(brakePos1);
              servo2.write(brakePos2);
            }

            // HTML web page
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();

            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<title>Spoiler Control</title>");
            client.println("<style>");
            client.println("body { font-family: Helvetica; text-align: center; margin: 20px; }");
            client.println(".button { background-color: #4CAF50; border: none; color: white; padding: 20px 50px;");
            client.println("text-decoration: none; font-size: 30px; margin: 10px; cursor: pointer; }");
            client.println(".button2 { background-color: #555555; }");
            client.println("</style></head>");

            client.println("<body>");
            client.println("<h1>ESP32 Spoiler Control</h1>");
            client.println("<p><a href=\"/idle\"><button class=\"button\">IDLE</button></a></p>");
            client.println("<p><a href=\"/brake\"><button class=\"button\">BRAKE</button></a></p>");
            client.println("<p><a href=\"/left\"><button class=\"button\">LEFT</button></a></p>");
            client.println("<p><a href=\"/right\"><button class=\"button\">RIGHT</button></a></p>");
            client.println("</body></html>");

            client.println();
            break;
          } else {
            currentLine = "";
          }
        } else if (c != '\r') {
          currentLine += c;
        }
      }
    }
    header = "";
    client.stop();
    Serial.println("Client disconnected.\n");
  }
}
