#define BUZZER 8
#define BUTTON 9

int leds[] = {2,3,4,5,6,7};

int melody[] = {
  262,262,294,262,349,330,
  262,262,294,262,392,349,
  262,262,523,440,349,330,294,
  466,466,440,349,392,349
};

int durations[] = {
  4,4,2,2,2,1,
  4,4,2,2,2,1,
  4,4,2,2,2,2,1,
  4,4,2,2,2,1
};

bool wasPressed = false;

void setup() {

  pinMode(BUZZER, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);

  for(int i=0;i<6;i++) {
    pinMode(leds[i], OUTPUT);
  }
}

void playSong() {

  for(int i=0;i<25;i++) {

    int noteDuration = 1000/durations[i];

    tone(BUZZER, melody[i], noteDuration);

    digitalWrite(leds[i%6], HIGH);

    delay(noteDuration);

    digitalWrite(leds[i%6], LOW);

    noTone(BUZZER);

    delay(50);
  }

  // Grand finale
  for(int i=0;i<6;i++) {
    digitalWrite(leds[i], HIGH);
  }

  delay(1500);

  for(int i=0;i<6;i++) {
    digitalWrite(leds[i], LOW);
  }
}

void loop() {

  bool buttonPressed = (digitalRead(BUTTON) == LOW);

  if(buttonPressed && !wasPressed) {
    playSong();
  }

  wasPressed = buttonPressed;
}
