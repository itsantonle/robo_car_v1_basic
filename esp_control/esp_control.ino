#include <WiFi.h>
#include <WebServer.h>
#include <WiFiManager.h>
#include <ESPmDNS.h>
#include <SPIFFS.h>


#define FILESYSTEM SPIFFS

WebServer server(80);

String obstacleData = "";

String getContentType(String filename) {
  if (server.hasArg("download")) {
    return "application/octet-stream";
  } else if (filename.endsWith(".htm")) {
    return "text/html";
  } else if (filename.endsWith(".html")) {
    return "text/html";
  } else if (filename.endsWith(".css")) {
    return "text/css";
  } else if (filename.endsWith(".js")) {
    return "application/javascript";
  } else if (filename.endsWith(".png")) {
    return "image/png";
  } else if (filename.endsWith(".gif")) {
    return "image/gif";
  } else if (filename.endsWith(".jpg")) {
    return "image/jpeg";
  } else if (filename.endsWith(".ico")) {
    return "image/x-icon";
  } else if (filename.endsWith(".xml")) {
    return "text/xml";
  } else if (filename.endsWith(".pdf")) {
    return "application/x-pdf";
  } else if (filename.endsWith(".zip")) {
    return "application/x-zip";
  } else if (filename.endsWith(".gz")) {
    return "application/x-gzip";
  }
  return "text/plain";
}

bool exists(String path){
  bool yes = false;
  File file = FILESYSTEM.open(path, "r");
  if(!file.isDirectory()){
    yes = true;
  }
  file.close();
  return yes;
}

bool handleFileRead(String path) {
  Serial.println("handleFileRead: " + path);
  if (path.endsWith("/")) {
    path += "index.html";
  }
  String contentType = getContentType(path);
  if (exists(path)) {
    File file = FILESYSTEM.open(path, "r");
    server.streamFile(file, contentType);
    file.close();
    return true;
  }
  return false;
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Serial2.begin(9600, SERIAL_8N1, 16, 17);

  FILESYSTEM.begin();

  WiFi.mode(WIFI_STA);

  WiFiManager wm;

  bool response;

  response = wm.autoConnect("SkilletAP", "skilletacademy");

  if(!response) {
    Serial.println("Not Connected");
  } else {
     Serial.println("Connected with IP Address: ");
     Serial.println(WiFi.localIP());
  }

  server.on("/command", HTTP_GET, []() {
    String command = server.arg("cmd");

    if (command == "forward") {
      Serial2.write("F\n");
    }
    if (command == "backward") {
      Serial2.write("B\n");
    }
    if (command == "left") {
      Serial2.write("L\n");
    }
    if (command == "right") {
      Serial2.write("R\n");
    }
    if (command == "stop") {
      Serial2.write("S\n");
    }
    Serial.println(command);

    server.send(200, "text/plain", "Command Sent! " + command);
  });

  server.on("/status", HTTP_GET, []() {
    server.send(200, "text/plain", obstacleData);
  });

  server.onNotFound([]() {
    if (!handleFileRead(server.uri())) {
      server.send(404, "text/plain", "FileNotFound");
    }
  });

  MDNS.begin("skillet");
  server.begin();
  Serial.println("Started HTTP Server");
}

void loop() {
  // put your main code here, to run repeatedly:
  server.handleClient();

  if (Serial2.available()) {
    obstacleData = Serial2.readStringUntil('\n');
    obstacleData.trim();
  }
}
