#include <DHT.h>

// ---------------- SETTINGS YOU CAN CHANGE ----------------
#define DHT_PIN     4        // pin the DHT22 data wire is connected to
#define DHT_TYPE    DHT22    // sensor type
#define LED_PIN     2        // pin controlling the LED (our "action")

float TEMP_LIMIT = 28.0;     // <-- THE CONDITION: alert if temperature goes above this

const unsigned long CHECK_INTERVAL_MS = 2000; // how often to check the rule


DHT dht(DHT_PIN, DHT_TYPE);

bool ruleIsActive = false; 

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  dht.begin();

  Serial.println("Automation logic started.");
  Serial.print("Rule: Temperature > ");
  Serial.print(TEMP_LIMIT);
  Serial.println(" -> turn ON action (LED)");
}

void loop() {
  float temperature = dht.readTemperature();

  if (isnan(temperature)) {
    Serial.println("Sensor read failed, trying again...");
    delay(CHECK_INTERVAL_MS);
    return;
  }

  // ---------------- STEP 1: Check the condition ----------------
  bool conditionMet = (temperature > TEMP_LIMIT);

  // ---------------- STEP 2: Trigger the action (only when the ----
  // ----------------  condition CHANGES, not every single loop) ----
  if (conditionMet && !ruleIsActive) {
    ruleIsActive = true;
    digitalWrite(LED_PIN, HIGH);   // turn the action ON

    Serial.println("------------------------------------");
    Serial.print("TRIGGERED - Temperature is ");
    Serial.print(temperature);
    Serial.println(" C (above limit). Action: LED ON");
  }
  else if (!conditionMet && ruleIsActive) {
    ruleIsActive = false;
    digitalWrite(LED_PIN, LOW);    // turn the action back OFF

    Serial.println("------------------------------------");
    Serial.print("CLEARED - Temperature is back to ");
    Serial.print(temperature);
    Serial.println(" C (normal). Action: LED OFF");
  }
  else {
    // No change in state - just print the current reading for visibility
    Serial.print("Reading: ");
    Serial.print(temperature);
    Serial.print(" C | Status: ");
    Serial.println(ruleIsActive ? "ALERT (LED ON)" : "Normal");
  }

  delay(CHECK_INTERVAL_MS);
}

