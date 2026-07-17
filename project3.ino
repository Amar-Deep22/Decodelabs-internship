#include <WiFi.h>
#include <HTTPClient.h>

// ---------- WIFI SETTINGS ----------
const char* wifiName = "YOUR_WIFI_NAME";
const char* wifiPassword = "YOUR_WIFI_PASSWORD";

// ---------- ADAFRUIT IO SETTINGS ----------
const char* aioUsername = "YOUR_ADAFRUIT_USERNAME";
const char* aioKey = "YOUR_ADAFRUIT_AIO_KEY";
const char* feedName = "distance"; // must match the feed you created

// ---------- SENSOR PIN SETUP ----------
const int trigPin = 5;
const int echoPin = 18;

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Step 1: Connect to Wi-Fi
  Serial.print("Connecting to Wi-Fi");
  WiFi.begin(wifiName, wifiPassword);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi connected!");
}

void loop() {
  // Step 2: Measure distance using the ultrasonic sensor
  float distanceCm = readDistanceCm();

  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.println(" cm");

  // Step 3: Send the reading to Adafruit IO
  sendToAdafruitIO(distanceCm);

  delay(5000); // wait 5 seconds before sending the next reading
}

// ---------- FUNCTION: Measure distance ----------
float readDistanceCm() {
  // Send a short pulse out on trigPin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Measure how long it takes for the echo to come back
  long duration = pulseIn(echoPin, HIGH);

  // Convert time into distance (speed of sound formula)
  float distance = duration * 0.034 / 2;
  return distance;
}

// ---------- FUNCTION: Send data to Adafruit IO ----------
void sendToAdafruitIO(float value) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi not connected, skipping send.");
    return;
  }

  HTTPClient http;

  // Build the URL for your specific feed
  String url = "http://io.adafruit.com/api/v2/" + String(aioUsername) +
               "/feeds/" + String(feedName) + "/data";

  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("X-AIO-Key", aioKey);

  // Build the JSON we are sending, e.g. {"value": 23.5}
  String jsonBody = "{\"value\":" + String(value) + "}";

  int responseCode = http.POST(jsonBody);

  if (responseCode > 0) {
    Serial.print("Sent to Adafruit IO. Response code: ");
    Serial.println(responseCode);
  } else {
    Serial.print("Error sending data. Code: ");
    Serial.println(responseCode);
  }

  http.end();
}
