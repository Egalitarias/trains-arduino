// Simple 3 Aspect Block Signal Control Gary D 2025
// Set up for one 3 aspect signals. When a train passes signal 1 reed switch
// it will turn red, when it passes reed switch 2 it will turn yellow 
// when the train passes reed switch signal 3 will turn green
// Prototypically the signal will act to protect a second train if passing the signal before
// the first train has cleared the third reed switch
// By copying the sketch and adding pins to the sketch additional signal can be added, all // working independently but sharing reed switches.
// an override switch connected to pin A1 will turn all the signals red
// a reset push switch connected to pin A0 will reset all the
// signals back to green.

#define train_detection_pin1 2   // Signal 1 train detection sensor is pin 2
#define green1_pin 3             // Signal 1 green LED is pin 3
#define amber1_pin 4             // Signal 1 amber LED is pin 4
#define red1_pin 5               // Signal 1 red LED is pin 5
#define train_detection_pin2 6   // Signal 2 train detection sensor is pin 6
#define train_detection_pin3 10  // Signal 3 train detection sensor is pin 10
#define reset_switch A0          // Reset switch is pin A0
#define overide_switch A1        // Overide switch is pin A1
byte loop_around = 0;
byte state = 0;
byte signal1_can_change_to_green = 1;

void setup() {
  // put your setup code here, to run once:

  pinMode(green1_pin, OUTPUT);
  pinMode(amber1_pin, OUTPUT);
  pinMode(red1_pin, OUTPUT);
  pinMode(train_detection_pin1, INPUT_PULLUP);
  pinMode(train_detection_pin2, INPUT_PULLUP);
  pinMode(train_detection_pin3, INPUT_PULLUP);
  pinMode(reset_switch, INPUT_PULLUP);
  pinMode(overide_switch, INPUT_PULLUP);

  // Begin Lamp Test - each lamp will light in turn for 1 second (1000 ms = 1 second)
  digitalWrite(green1_pin, HIGH);
  delay(500);
  digitalWrite(green1_pin, LOW);
  digitalWrite(amber1_pin, HIGH);
  delay(500);
  digitalWrite(amber1_pin, LOW);
  digitalWrite(red1_pin, HIGH);
  delay(500);
  digitalWrite(red1_pin, LOW);
  // End Lamp Test

  digitalWrite(green1_pin, HIGH);
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:

  if (digitalRead(overide_switch) == LOW) {
    state = 1;
  }

  switch (state) {
    case 1:  //overide switch
      digitalWrite(green1_pin, LOW);
      digitalWrite(amber1_pin, LOW);
      digitalWrite(red1_pin, HIGH);
      if (digitalRead(overide_switch) == HIGH) {
        state = 0;
        digitalWrite(green1_pin, HIGH);
        digitalWrite(amber1_pin, LOW);
        digitalWrite(red1_pin, LOW);
      }
      break;
  }

  if (digitalRead(reset_switch) == LOW) {
    digitalWrite(green1_pin, HIGH);
    digitalWrite(amber1_pin, LOW);
    digitalWrite(red1_pin, LOW);
  }

  if (digitalRead(train_detection_pin2) == LOW && signal1_can_change_to_green == 1) {  //if train is detected at signal 2
    digitalWrite(green1_pin, HIGH);
    digitalWrite(amber1_pin, LOW);
    digitalWrite(red1_pin, LOW);
  }
  else if (digitalRead(train_detection_pin3) == LOW) {  //if train is detected at signal 3
    digitalWrite(green1_pin, LOW);
    digitalWrite(amber1_pin, HIGH);
    digitalWrite(red1_pin, LOW);
    signal1_can_change_to_green = 1;
  }
  else  if (digitalRead(train_detection_pin1) == LOW) {  //if train is detected at signal 1
    digitalWrite(green1_pin, LOW);
    digitalWrite(amber1_pin, LOW);
    digitalWrite(red1_pin, HIGH);
    signal1_can_change_to_green = 0;
  }

}
