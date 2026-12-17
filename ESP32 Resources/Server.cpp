#include <Arduino.h>

#define GOOD_PIN 12
#define MAYBE_PIN 27
#define BAD_PIN 25


#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include "FS.h"
#include "SD.h"
#include "SPI.h"
#include <ESPmDNS.h>

int active_pin = MAYBE_PIN;

// Replace with your network credentials
const char* ssid = "Networkname";
const char* password = "Newtworkpassword";

AsyncWebServer server(80);

void Set_Pin_Active(int pin_num){
  digitalWrite(active_pin, LOW);
  digitalWrite(pin_num, HIGH);
  active_pin = pin_num;
}

void initSDCard(){
  if(!SD.begin()){
    Serial.println("Card Mount Failed");
    Set_Pin_Active(BAD_PIN);
    return;
  }

  uint8_t cardType = SD.cardType();

  if(cardType == CARD_NONE){
    Serial.println("No SD card attached");
    Set_Pin_Active(BAD_PIN);
    return;
  }

  Serial.print("SD Card Type: " + cardType);

  Set_Pin_Active(GOOD_PIN);
  delay(1000);
  Set_Pin_Active(MAYBE_PIN);
}

void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi ..");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    delay(1000);
  }

  Set_Pin_Active(GOOD_PIN);
  delay(1000);
  Set_Pin_Active(MAYBE_PIN);
}

void setup() {
  Serial.begin(115200);

  pinMode(GOOD_PIN, OUTPUT);
  pinMode(MAYBE_PIN, OUTPUT);
  pinMode(BAD_PIN, OUTPUT);

  digitalWrite(MAYBE_PIN, HIGH);

  initSDCard();
  initWiFi();

  if (!MDNS.begin("fancytickets")) {
    Serial.println("Error starting mDNS");
    Serial.println(WiFi.localIP());
    Set_Pin_Active(BAD_PIN);
    delay(1000);
    Set_Pin_Active(MAYBE_PIN);
    return;
  } else {
    Serial.println("http://fancytickets.local");
  }

  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    Set_Pin_Active(MAYBE_PIN);
    request->send(SD, "/index.html", "text/html");
    Set_Pin_Active(GOOD_PIN);
  });

  server.serveStatic("/", SD, "/");

  Set_Pin_Active(BAD_PIN);
  delay(200);
  Set_Pin_Active(MAYBE_PIN);
  delay(200);
  Set_Pin_Active(GOOD_PIN);
  delay(200)
  Set_Pin_Active(MAYBE_PIN);

  server.begin();
}

void loop() {
  
}

