


const int soilSensorPin = A0;   // sensor connected here
const int relayPin = 7;         // relay connected here

const int dryThreshold = 500;

void setup() {
  Serial.begin(9600);        
  pinMode(relayPin, OUTPUT);  
  digitalWrite(relayPin, LOW); 
}

void loop() {
  // Step 1: Read the sensor (gives a number from 0 to 1023)
  int moistureValue = analogRead(soilSensorPin);

  // Step 2: Print it so we can watch it live
  Serial.print("Soil Moisture Reading: ");
  Serial.println(moistureValue);

  // Step 3: Decide if soil is too dry
  if (moistureValue > dryThreshold) {
    // Soil is dry -> turn pump ON
    digitalWrite(relayPin, HIGH);
    Serial.println("Soil is DRY -> Pump ON");
  } else {
    // Soil is wet enough -> turn pump OFF
    digitalWrite(relayPin, LOW);
    Serial.println("Soil is WET -> Pump OFF");
  }

  delay(1000); // wait 1 second before checking again
}
