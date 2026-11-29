int potPin = A10;
int potPin2 = A14;

int potVal = 0;
int potVal2 = 0;

int mappedPotVal = 0;
int lastMappedPotVal = 0;

int mappedPotVal2 = 0;
int lastMappedPotVal2 = 0;

bool buttonState = LOW;
bool lastButtonState = LOW;
int buttonPin = 29;

int currentProfile = 0;
test

void setup() {
  Serial.begin(9600);
  pinMode(potPin, INPUT);
  pinMode(buttonPin, INPUT);
}

void loop() {
  midiPot();
  midiPot2();
  button();
}

void midiPot() {
  potVal = analogRead(potPin);

  lastMappedPotVal = mappedPotVal;
  mappedPotVal = map(potVal, 0, 1023, 0, 127);

  if (mappedPotVal != lastMappedPotVal) {
    usbMIDI.sendControlChange(1, mappedPotVal, 1);
    Serial.print("Pot 1:  ");
    Serial.println(mappedPotVal);
    delay(50);
  }
}

void midiPot2() {
  potVal2 = analogRead(potPin2);

  lastMappedPotVal2 = mappedPotVal2;
  mappedPotVal2 = map(potVal2, 0, 1023, 0, 127);

  if (mappedPotVal2 != lastMappedPotVal2) {
    usbMIDI.sendControlChange(1, mappedPotVal2, 2);
    Serial.print("Pot 2:  ");
    Serial.println(mappedPotVal2);
    delay(50);
  }
}

void button() {
  lastButtonState = buttonState;
  buttonState = digitalRead(buttonPin);

  if (lastButtonState == LOW and buttonState == HIGH) {
    Serial.println("---Button Pressed---");
    shaderProfile();
  }
}

void shaderProfile() {
  // next step
  currentProfile = currentProfile + 1;  // goes to next step

  if (currentProfile >= 5) {
    currentProfile = 1;  // makes the steps loop back to 0
  }

  if (currentProfile == 1) {
    usbMIDI.sendControlChange(1, 1, 10);
    Serial.println(1);
  }
  if (currentProfile == 2) {
    usbMIDI.sendControlChange(1, 5, 10);
    Serial.println(2);
  }
  if (currentProfile == 3) {
    usbMIDI.sendControlChange(1, 10, 10);
    Serial.println(3);
  }
  if (currentProfile == 4) {
    usbMIDI.sendControlChange(1, 15, 10);
    Serial.println(4);
  }
}
