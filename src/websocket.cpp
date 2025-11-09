// /*
// Simple WebSocket client for ArduinoHttpClient library
// created 28 Jun 2016
// by Sandeep Mistry
// modified 22 Jan 2019
// by Tom Igoe
// Modified by Gabriel Sessions and Emily Carlson
// for EE 31
// this example is in the public domain
// Modified by Wilson Wu for Team Strawberries
// */
// #include <Arduino.h>
// #include <ArduinoHttpClient.h>
// #include <WiFi.h>

// /////// you can enter your sensitive data in the Secret tab/arduino_secrets.h
// /////// WiFi Settings ///////
// char ssid[] = "tufts_eecs";
// char pass[] = "foundedin1883";

// char serverAddress[] = "34.28.153.91"; // server address
// int port = 80;

// WiFiClient wifi; //create wificlient object
// WebSocketClient client = WebSocketClient(wifi, serverAddress, port);
// String clientID = "F79721857DC5"; 
// int status = WL_IDLE_STATUS; // 0 -> what r the other statuses
// int count = 0;

// void setup() {
//     Serial.begin(9600);
//     while (status != WL_CONNECTED) { // if not connected
//         Serial.print("Attempting to connect to Network named: ");
//         Serial.println(ssid); // print the network name (SSID);
//         // Connect to WPA/WPA2 network:
//         status = WiFi.begin(ssid, pass);
//     }

//     // print the SSID of the network you're attached to:
//     Serial.print("SSID: ");
//     Serial.println(WiFi.SSID());

//     // print your WiFi shield's IP address:
//     IPAddress ip = WiFi.localIP();
//     Serial.print("IP Address: ");
//     Serial.println(ip);
// }

// void loop() {
//     // start Websocket Client
//     Serial.println("starting WebSocket client");
//     client.begin();
//     client.beginMessage(TYPE_TEXT);
//     client.print(clientID);
//     client.endMessage();

//     // Loop while polling messages, check for prefix
//     while (client.connected()) {
//         int messageNum = client.parseMessage();
//         if(messageNum > 0) {
//             String message = client.readString();
//             Serial.print("Recieved message: ");
//             Serial.println(message);
//             if(message.startsWith("WebClient_" + clientID)) {
//                 messageResponse(message);
//             }
//         }
//         delay(1000);
//     }
//     Serial.println("disconnected");
// }

// // Parse Message and Respond with some action
// void messageResponse(String message) {
//     int period = message.indexOf('.');
//     String data = message.substring(period + 1);
//     Serial.print("Data: ");
//     Serial.println(data);


//     // Need to Include other functions
//     if (data == "a") {
//         clientSend("Recieved");
//         Serial.println("Replied");
//     } else {
//         clientSend("Rejected");
//         Serial.println("Message not recognized!");
//     }
// }

// // Send a message to the WebSocket Server
// void clientSend(String message) {
//     client.beginMessage(TYPE_TEXT);
//     client.print(message);
//     client.endMessage();
// }