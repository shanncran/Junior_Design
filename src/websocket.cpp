/*
Simple WebSocket client for ArduinoHttpClient library
created 28 Jun 2016
by Sandeep Mistry
modified 22 Jan 2019
by Tom Igoe
Modified by Gabriel Sessions and Emily Carlson
for EE 31
this example is in the public domain
*/
#include <websocket.h>
#include <motor.h>
/////// you can enter your sensitive data in the Secret tab/arduino_secrets.h
/////// WiFi Settings ///////
char ssid[] = "tufts_eecs";
char pass[] = "foundedin1883";

char serverAddress[] = "35.239.140.61"; // server address
int port = 8080;

WiFiClient wifi; //create wificlient object
WebSocketClient client = WebSocketClient(wifi, serverAddress, port);
String clientID = "F79721857DC5"; 
String partnerClientID = "4A9EDB0160D5";
int status = WL_IDLE_STATUS; // 0 -> what r the other statuses
int count = 0;

void setup_websocket() {
    Serial.begin(9600);
    while (status != WL_CONNECTED) { // if not connected
        Serial.print("Attempting to connect to Network named: ");
        Serial.println(ssid); // print the network name (SSID);
        // Connect to WPA/WPA2 network:
        status = WiFi.begin(ssid, pass);
    }

    // print the SSID of the network you're attached to:
    Serial.print("SSID: ");
    Serial.println(WiFi.SSID());

    // print your WiFi shield's IP address:
    IPAddress ip = WiFi.localIP();
    Serial.print("IP Address: ");
    Serial.println(ip);

    client.begin();
    client.beginMessage(TYPE_TEXT);
    client.print(clientID);
    client.endMessage();
}

void loop_websocket() {

    static bool sentID = false;

    if (client.connected() && !sentID) {
        clientSend("CLIENTID:" + clientID);
        sentID = true;
        Serial.print("ID sent");
    }

    // Polling messages, check for prefix
    if (client.connected()) {
        int messageNum = client.parseMessage();
        //Serial.print("Message?: ");
        //Serial.println(messageNum);
        if(messageNum > 0) {
            String message = client.readString();
            //Serial.print("Recieved message: ");
            //Serial.println(message);
            //if(message.startsWith(clientID)) {
                messageResponse(message);
            //}
        }
    }
}

// Parse Message and Respond with some action
void messageResponse(String message) {
    Serial.println(message);
    int period = message.indexOf('.');
    // parse_client = message.substring(0,period);
    //Serial.println("client: " + parse_client);
    String parse_data = message.substring(period + 1);
    int period1 = parse_data.indexOf('.');
    String data = parse_data.substring(period1 + 1);

    if (message.startsWith(partnerClientID)) {
        String data = parse_data.substring(period1+1);
    

        if (data == "a") {
            clientSend("Recieved");
            //Serial.println("Replied");
        }else if(data == "blue lane found"){
            phase_2 = true;
        }else if(data == "red lane found"){
            start_demo2 = true;
        }else if(data == "returned"){
            bot2_return = true;
            bot1_return = true;
        } else {}
    }
}

// Send a message to the WebSocket Server
void clientSend(String message) {
    //Serial.println(message);
    client.beginMessage(TYPE_TEXT);
    client.print(message);
    client.endMessage();
}