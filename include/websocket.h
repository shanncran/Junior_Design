#ifndef WEBSOCKET_H
#define WEBSOCKET_H

#include <Arduino.h>
#include <ArduinoHttpClient.h>
#include <WiFiNINA.h>

extern WebSocketClient client;
extern String clientID;
extern bool phase_2;
extern bool bot1_return;
extern bool bot2_return;
extern bool start_demo2;
extern bool wall;
extern bool red_found;
extern bool blue_found;

void setup_websocket();
void loop_websocket();
void messageResponse(String message);
void clientSend(String message);

#endif