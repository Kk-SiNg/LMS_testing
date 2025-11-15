#include <Arduino.h>
#include <WiFi.h>
#include "Test_QTR.h"
#include "Test_Encoders.h"

int ticks = 0;

Sensors sensors;
Motors motors;

const char* ap_ssid = "ESP32_Control_Network";
const char* ap_password = "robot123";


WiFiServer server(8888);    //using port 8888 for server

// This object will hold the connected client
WiFiClient client;

String commandState = "";

void setupWiFi() {
  Serial.print("Connecting to ");
  Serial.println(ap_ssid);

  // Start the Access Point
  // WiFi.softAP(ssid, password)
  if (!WiFi.softAP(ap_ssid, ap_password)) {
    Serial.println("Failed to start AP! Rebooting...");
    delay(1000);
    ESP.restart();
  }

  IPAddress myIP = WiFi.softAPIP();

  // Wait until the connection is established
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("Access Point created! 👍");
  Serial.print("AP IP address: ");
  Serial.println(myIP); // This will print "192.168.4.1"
}

void setup() {
  Serial.begin(115200);
  delay(100); // Wait for serial to initialize

  setupWiFi();

  // Start the server
  server.begin();
  Serial.println("Server started on port 8888.");
  Serial.println("connect using a TCP client");
}


void loop() {
  // Check if a client has disconnected
  if (client && !client.connected()) {
    Serial.println("Client disconnected.");
    client.stop();
    commandState = ""; // Reset state when client leaves
  }

  // Check if a new client is trying to connect

  if (!client.connected()) {
    client = server.available();
    if (client) {
      Serial.println("New client connected! 🤝");
      // Send a welcome message
      client.println("Welcome to the ESP32 Command Server!");
    }
  }

  // If we don't have a client, just exit the loop
  if (!client) {
    return;
  }

  // Check if the client has sent data
  if (client.available()) {
    // Read the incoming line
    commandState = "";
    int ticks = 0;
    String line = client.readStringUntil('\n');
    line.trim(); // Clean up whitespace

    Serial.print("Received from client: ");
    Serial.println(line);
    commandState = line;

    //for Motors and encoder
    if(commandState == "forward"){
      while(!ticks){
        ticks = (client.readStringUntil('\n')).toInt();
      }
      motors.moveForward(ticks);
    }
    else if(commandState == "left"){
      while(!ticks){
        ticks = (client.readStringUntil('\n')).toInt();
      }
      motors.turn_90_left(ticks);
    }
    else if(commandState == "right"){
      while(!ticks){
        ticks = (client.readStringUntil('\n')).toInt();
      }
      motors.turn_90_right(ticks);
       
    }
    else if(commandState == "stop"){
      motors.stopBrake();
       
    }
    else if(commandState == "turn"){
      while(!ticks){
        ticks = (client.readStringUntil('\n')).toInt();
      }
      motors.turn_180_back(ticks);
    }
    else if(commandState == "center"){
      while(!ticks){
        ticks = (client.readStringUntil('\n')).toInt();
      }
      motors.moveForward(ticks);
    }

    // for QTR
    else if(commandState == "getLineError"){
      client.println(sensors.getLineError());
    }
    else if(commandState == "isintersection"){
      client.println(sensors.isIntersection());
    }
    else if(commandState == "islineend"){
      client.println(sensors.isLineEnd());
    }
    else if(commandState == "pathoptions"){
      client.print("left: ");
      client.println((sensors.getOpenPaths()).left);
      client.print("right: ");
      client.println((sensors.getOpenPaths()).right);
    }
    else if(commandState == "rawdata"){
      uint16_t values[8];
      sensors.readRaw(values);
      for (int i:values){
        client.print(i);
        client.print(" ");
      }
      client.println();
    }
    else{
      client.println("invalid command");
      client.print(">");
    }
  }
}