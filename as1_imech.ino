// Initial Setup
int greenLight = 9;
int yellowLight = 10;
int redLight = 11;

int leftButton = 12;
int rightButton = 8;

int state = 1;
int nextState = HIGH;
int lastRightState = LOW;

unsigned long time;
unsigned long timePrev = 0;
unsigned long timeStatusPrev = 0;
unsigned long timeDebouncePrev = 0;
unsigned long timeCap;
unsigned long debounceDelay = 50;

int cancelCounter = 0;
String status[] = {"OFF", "SOLID", "FLASH"};

bool inputs[2];
int lights[3];

void setup() {
  pinMode(greenLight, OUTPUT);
  pinMode(yellowLight, OUTPUT);
  pinMode(redLight, OUTPUT);
  pinMode(leftButton, INPUT);
  pinMode(rightButton, INPUT);

  Serial.begin(9600);
}

void loop() {
  time = millis();

  // Every second display arduino status
  if (time - timeStatusPrev >= 1000) {
    displayStatus();
    timeStatusPrev = time;
    memset(inputs, 0, sizeof(inputs));
    memset(lights, 0, sizeof(lights));
  }

  inputs[0] = digitalRead(leftButton);
  inputs[1] = digitalRead(rightButton);

  if (lastRightState == HIGH && inputs[1] == LOW) {
    if (time - timeDebouncePrev > debounceDelay) {
      cancelCounter++;
      timeDebouncePrev = time;
    }
  }

  // 24560221 -> 35671332
  // State 1: GREEN SOLID
  // State 2: GREEN SOLID FOR 3 SECONDS
  // State 3: GREEN FLASHING AT 5HZ (100ms) FOR 6 SECONDS
  // State 4: YELLOW SOLID FOR 7 SECONDS
  // State 5: YELLOW FLASHING AT 1HZ (500ms) FOR 3 SECONDS
  // State 6: RED SOLID 
  // State 7: RED FLASHING AT 3HZ (167ms) FOR 2 SECONDS
  switch(state) {
    case 1:
      state1(3000);
      break;
    case 2:
      state2(6000);
      break;
    case 3:
      state3(100, 7000);
      break;
    case 4:
      state4(3000);
      break;
    case 5:
      state5(500);
      break;
    case 6:
      state6(2000);
      break;
    case 7:
      state7(167);
      break;
    default:
      Serial.println("-----STATE OUT OF BOUND-----");
      state = 1;
      break;
  }

  if (cancelCounter > 1) {
    state = 1;
    cancelCounter = 0;
    Serial.println("-----LOCK CANCELLED-----");
    digitalWrite(yellowLight, LOW);
    digitalWrite(redLight, LOW);
  }

  lastRightState = inputs[1];
}

void displayStatus() {
  Serial.println("-------------------------------");

  Serial.print("Time: ");
  Serial.println(time);

  Serial.print("State: ");
  Serial.println(state);

  Serial.print("System: ");
  if (state < 6) Serial.println("UNLOCKED");
  else Serial.println("LOCKED");

  Serial.print("Left Button Pressed: ");
  Serial.println(inputs[0]);
  Serial.print("Right Button Pressed: ");
  Serial.println(inputs[1]);

  Serial.print("Green: ");
  Serial.print(status[lights[0]]);
  Serial.print(", Yellow: ");
  Serial.print(status[lights[1]]);
  Serial.print(", Red: ");
  Serial.println(status[lights[2]]);
}

// Functions are setup so that I input the NEXT DELAY for the next state
void state1(unsigned int nextDelay) {
  digitalWrite(greenLight, HIGH);
  lights[0] = 1;
  if (inputs[1]) {
    timeCap = time + nextDelay;
    Serial.println("-----LOCK START-----");
    state++;
  }
}

void state2(unsigned int nextDelay) {
   if (time > timeCap) {
    timeCap = time + nextDelay;
    state++;
  }
}

void state3(unsigned int ms, unsigned int nextDelay) {
  lights[0] = 2;
  if (time - timePrev > ms) {
    if (nextState == HIGH) nextState = LOW;
    else nextState = HIGH;
    digitalWrite(greenLight, nextState); 
    timePrev = time;
  }
  if (time > timeCap) {
    state++;
    lights[0] = 0;
    timeCap = time + nextDelay;
    digitalWrite(greenLight, LOW); 
    digitalWrite(yellowLight, HIGH); 
  }
}

void state4(unsigned int nextDelay) {
  lights[1] = 1;
  if (time > timeCap) {
    state++;
    timeCap = time + nextDelay;
  }
}

void state5(unsigned int ms) {
  lights[1] = 2;
  if (time - timePrev >= ms) {
    if (nextState == HIGH) nextState = LOW;
    else nextState = HIGH;
    digitalWrite(yellowLight, nextState); 
    timePrev = time;
  }
  if (time > timeCap) {
    state++;
    lights[1] = 0;
  }
}

void state6(unsigned int nextDelay) {
  digitalWrite(yellowLight, LOW); 
  digitalWrite(redLight, HIGH); 
  lights[2] = 1;
  cancelCounter = 0;
  if (inputs[0]) {
    state++;
    timeCap = time + nextDelay;
  }
}

void state7(unsigned int ms) {
  lights[2] = 2;
  cancelCounter = 0;
  if (time - timePrev >= ms) {
    if (nextState == HIGH) nextState = LOW;
    else nextState = HIGH;
    digitalWrite(redLight, nextState); 
    timePrev = time;
  }
  if (time > timeCap) {
    digitalWrite(redLight, LOW); 
    state = 1;
    lights[2] = 0;
  }
}