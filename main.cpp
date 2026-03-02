#include <WiFi.h>
#include <Firebase_ESP_Client.h>

#define WIFI_SSID "YOUR_WIFI_USERNAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

#define API_KEY "AIzaSyBmBjAhMNeczOxsetv1NCe6CQxINw01_ZY"
#define DATABASE_URL "https://esp32-led-control-c30ee-default-rtdb.asia-southeast1.firebasedatabase.app"

#define LED1 4
#define LED2 5

FirebaseData fbdo1;
FirebaseData fbdo2;

FirebaseAuth auth;
FirebaseConfig config;

void setup() {

Serial.begin(115200);

pinMode(LED1, OUTPUT);
pinMode(LED2, OUTPUT);

WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

Serial.print("Connecting to WiFi");

while (WiFi.status() != WL_CONNECTED) {
  Serial.print(".");
  delay(500);
}

Serial.println("\nWiFi Connected");

config.api_key = API_KEY;
config.database_url = DATABASE_URL;

if (Firebase.signUp(&config, &auth, "", "")) {
  Serial.println("Firebase signup OK");
}
else {
  Serial.printf("Signup failed: %s\n", config.signer.signupError.message.c_str());
}

Firebase.begin(&config, &auth);
Firebase.reconnectWiFi(true);

Serial.println("Firebase Initialized");
}

void loop() {

if (Firebase.ready()) {

  if (Firebase.RTDB.getInt(&fbdo1, "/led1")) {

    int led1State = fbdo1.intData();
    digitalWrite(LED1, led1State);

    Serial.print("LED1: ");
    Serial.println(led1State);
  }

  if (Firebase.RTDB.getInt(&fbdo2, "/led2")) {

    int led2State = fbdo2.intData();
    digitalWrite(LED2, led2State);

    Serial.print("LED2: ");
    Serial.println(led2State);
  }

}

delay(500);

}
