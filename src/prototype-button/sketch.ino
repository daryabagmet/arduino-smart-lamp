
const int buttonPin = 2;
const int lampPin = 8;
int lastButtonState = HIGH;
int clickCount = 0;
unsigned long lastClickTime = 0;
const unsigned long clickWindow = 500;

void setup() {
  Serial.begin(9600);

  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(lampPin, OUTPUT);
}

void loop() {
  int debouncedButtonState = debounce(buttonPin);

  if (lastButtonState == HIGH && debouncedButtonState == LOW) {
    clickCount++;
    lastClickTime = millis();
  }

  if(clickCount > 0 && millis()-lastClickTime > clickWindow){
    
    if (clickCount == 1) {
      digitalWrite(lampPin,LOW);
      Serial.println("Single click, the lamp is off");
    } else if (clickCount == 2) {
      digitalWrite(lampPin,HIGH);
      Serial.println("Double click, the lamp is on");
    }else{
      digitalWrite(lampPin,LOW);
      Serial.println("Too many click, the lamp is off");
    }
    clickCount = 0;
  }

  lastButtonState = debouncedButtonState;
}

int debounce(int pin) {
  static int stableState = HIGH;
  static int lastReading = HIGH;
  static unsigned long lastChangeTime = 0;
  const unsigned long debounceDelay = 50;

  int reading = digitalRead(pin);

  if (reading != lastReading) {      // signal changed: restart the timer
    lastChangeTime = millis();
    lastReading = reading;
  }

  if (millis() - lastChangeTime > debounceDelay) {
    stableState = reading;           // stable long enough: accept it
  }

  return stableState;
}