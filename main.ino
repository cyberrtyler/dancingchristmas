// MSGEQ7 Pins
const int resetPin  = 3;
const int strobePin = 4;

// Audio inputs
const int leftInput  = A0;
const int rightInput = A1;

// Relay outputs
const int relayPins[4] = {10, 11, 12, 13};

// Button input
const int buttonPin = 7;
int buttonState = HIGH;
int lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50; // ms

// Mode: 0 = OFF, 1 = Audio Logic, 2 = ON
int mode = 0;

// Data storage
int leftValue = 0;
int rightValue = 0;

void setup() {
  Serial.begin(9600);

  pinMode(resetPin, OUTPUT);
  pinMode(strobePin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP); // button tied to GND

  for (int i=0; i<4; i++) {
    pinMode(relayPins[i], OUTPUT);
    digitalWrite(relayPins[i], LOW);  // Relays OFF initially
  }

  digitalWrite(resetPin, LOW);
  digitalWrite(strobePin, HIGH);
  delay(10);
}

void loop() {
  // ------------------------------
  // Button handling
  // ------------------------------
  int reading = digitalRead(buttonPin);

  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == LOW) { // button pressed
        mode++;
        if (mode > 2) mode = 0; // cycle through 0,1,2
        Serial.print("Mode changed to: ");
        Serial.println(mode);
      }
    }
  }

  lastButtonState = reading;

  // ------------------------------
  // Relay logic based on mode
  // ------------------------------
  switch(mode) {
    case 0: // All relays off
      Serial.println("Mode 0: Turning all relays OFF");
      for (int i=0; i<4; i++) digitalWrite(relayPins[i], LOW);
      break;

    case 1: // Audio energy logic
      // Begin a full 7-band MSGEQ7 read cycle:
      digitalWrite(resetPin, HIGH);
      delayMicroseconds(1);
      digitalWrite(resetPin, LOW);

      int energyTotal = 0;
      int bandValues[7];

      for (int band = 0; band < 7; band++) {
        digitalWrite(strobePin, LOW);
        delayMicroseconds(30);

        leftValue  = analogRead(leftInput);
        rightValue = analogRead(rightInput);

        digitalWrite(strobePin, HIGH);

        bandValues[band] = leftValue; // left channel
        energyTotal += leftValue;
      }

      int averageEnergy = energyTotal / 7;

      Serial.print("Average Energy: ");
      Serial.println(averageEnergy);

      int t1 = 200;
      int t2 = 350;
      int t3 = 500;
      int t4 = 650;

      digitalWrite(relayPins[0], averageEnergy > t1 ? HIGH : LOW);
      digitalWrite(relayPins[1], averageEnergy > t2 ? HIGH : LOW);
      digitalWrite(relayPins[2], averageEnergy > t3 ? HIGH : LOW);
      digitalWrite(relayPins[3], averageEnergy > t4 ? HIGH : LOW);

      break;

    case 2: // All relays on
      break;
  }

  if (mode == 2) {
    Serial.println("Mode 2: Turning all relays ON");
    for (int i=0; i<4; i++) digitalWrite(relayPins[i], HIGH);
  }

  delay(25); // stability
}
