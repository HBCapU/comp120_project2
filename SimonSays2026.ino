/*
 * Simon Says
 * Authors: Audrey Salager, Hunter Burk
 
 * A simplified version of the classic memory challenge where the Arduino generates a random sequence of 
 * LED flashes and tones. The player must replicate the sequence using two buttons.
 * Each successful round increases the pattern length (up to 25 steps).
 */

//PINS
const int PIN_BTN_LEFT  = 4;
const int PIN_BTN_RIGHT = 8;
const int PIN_PIEZO = 6;
const int PIN_LED_LEFT  = 2;
const int PIN_LED_RIGHT = 10;

//TIME
const int LIGHT_DURATION = 250; 
const int INPUT_TIMEOUT  = 3000; 

// GAME SETTINGS
const int MAX_LEVEL = 25;

/*
 * This function triggers the piezo buzzer to sound at the given frequency.
 * It includes a 20ms silent buffer after the tone to ensure distinct 
 * separation between notes.

 * int frequency - The pitch of the note in Hertz (Hz).
 * int duration -  The length of the note in milliseconds (ms).
 */
void playTone(int frequency, int duration) {
  tone(PIN_PIEZO, frequency, duration);
  delay(duration + 20);
  noTone(PIN_PIEZO);
}

/*
 * Sequences ascending notes (C4, E4, G4, C5) to indicate
 * the device has successfully initialized.
 */
void playStartupTune() {
  int notes[] = {262, 330, 392, 523}; 
  for (int i = 0; i < 4; i++) {
    playTone(notes[i], 120);
  }
}

/**
 * Plays a descending four-note (B4, A4, F4, C4) melody to signify
 * the end of the game.
 */
void playGameOverTune() {
  int notes[] = {494, 440, 349, 262}; 
  for (int i = 0; i < 4; i++) {
    playTone(notes[i], 200);
  }
}

//calls function PlayTone to ouput the note A5 for 100ms.
void playCorrectSound() {
  playTone(880, 100);
}

//calls function Playtone to output the note D3 for 400ms.
void playWrongSound() {
  playTone(150, 400);
}

/*
 * Sets either the left or right LED to LOW or HIGH.
 
 * int side - The target LED: 0 for LEFT, 1 for RIGHT.
 * int state - The digital state to apply: HIGH (1) or LOW (0).
 */
void setLED(int side, int state) { //SIDE IS EITHER LEFT = 0 OR RIGHT = 1
  int pin;
  
  if (side == 0) { //CHECK WHAT LED IS BEING PRESSED 
    pin = PIN_LED_LEFT;
  } else {
    pin = PIN_LED_RIGHT;
  }
  
  digitalWrite(pin, state); //??
}

/*
 * Turns a specific LED on, calls function delay() to pause for 250ms,
 * then tunrns the LED back off
 */
void flashLED(int side) {
  setLED(side, HIGH); //FLASH LED THAT WAS PRESSED 
  delay(LIGHT_DURATION);
  setLED(side, LOW);
  delay(LIGHT_DURATION);
}

/*
 * Waits for and confirms a button press within a window of 3 seconds.

 * int side - either 1 for right or 0 for left.

 * return 0 if the left button is pressed
 * return 1 if the right button is pressed
 * return -1 if no button is pressed within 3 seconds.
 */
int getButtonPress() {
  unsigned long startTime = millis(); //START THE TIMER SINCE THE CODE WAS RAN 
  
  while (millis() - startTime < INPUT_TIMEOUT) { //LOOP WHILE THE BUTTON IS PRESSED IN LESS THAN 3000ms 
    if (digitalRead(PIN_BTN_LEFT) == LOW) { //IF THE LEFT BUTTON WAS PRESSED 
      return 0; 
    }
    if (digitalRead(PIN_BTN_RIGHT) == LOW) { //IF THE RIGHT BUTTON WAS PRESSED 
      return 1; 
    }
  }
  return -1; //EXITS LOOP BECAUSE USER TOOK LONGER THAN 3000ms 
}

/*
 * Ensures a single button press by the user isn't read as multiple due to
 * contact bounce between the metal plates inside the button.
 */
void waitForRelease() { //DEBOUNCE FUNCTION TO GET ONLY ONE PRESS OF BUTTON 
  delay(50); 
  while (digitalRead(PIN_BTN_LEFT) == LOW || digitalRead(PIN_BTN_RIGHT) == LOW) { //ARDUINO DOES NOTHING AS LONG AS A BUTTON IS PRESSED  
    
  }
  delay(50); 
}

// --- Game Logic ---

/*
 * Flashes the LEDs in a random order stored in pattern[]
 * by calling function flasLED.

 * int pattern[] - The integer array storing the LED sequence (0s and 1s).
 * int length - The number of steps in a current game.
 */
void displayPattern(int pattern[], int length) {
  Serial.print("LED sequence: ");
  delay(500);
  for (int i = 0; i < length; i++) {
    Serial.print(pattern[i] == 0 ? "L" : "R");
    flashLED(pattern[i]);
  }
  Serial.println();
}

/*
 * Validates the player's attempt to replicate the pattern
 * each time they press either the left or right button.

 * int pattern[] - The integer array storing the LED sequence (0s and 1s).
 * int length - The number of steps in a current game.

 * return true - user input matches the entire sequence in pattern[] array
 * return false - user does not press a button after 3 seconds OR 
 *              - user pressed a button not matching the sequence.
 */
bool checkUserSequence(int pattern[], int length) {
  Serial.print("You pressed: ");
  for (int i = 0; i < length; i++) {
    int pressed = getButtonPress();

    if (pressed == -1) {
      Serial.println();
      Serial.println("Time's up! Game Over!");
      return false;
    }

    Serial.print(pressed == 0 ? "L" : "R");

    if (pressed != pattern[i]) {
      Serial.println();
      Serial.println("Wrong! Game Over!");
      return false;
    }

    flashLED(pressed);
    waitForRelease();
  }
  Serial.println();
  return true;
}

/* 
 * Responsible for coordinating gameplay
 * Manages:
 *   Initializing/Resetting the game state.
 *   Progressively building a random pattern.
 *   Playback of the pattern
 *   Validates user input against the generated pattern
 *   Outputting success or faliure feedback
 */ 
void runGame() {
  static int pattern[MAX_LEVEL];
  static int currentLength;

  currentLength = 0;
  Serial.println("\nGame starting...");
  playStartupTune();

  while (currentLength < MAX_LEVEL) {
    pattern[currentLength] = random(0, 2);
    currentLength++;

    Serial.print("\nLevel ");
    Serial.print(currentLength);
    Serial.println(":");

    displayPattern(pattern, currentLength);

    if (checkUserSequence(pattern, currentLength)) {
      Serial.print("Correct! Move to Level ");
      Serial.print(currentLength + 1);
      Serial.println("!");
      playCorrectSound();
      delay(500);
    } else {
      playWrongSound();
      playGameOverTune();
      return;
    }
  }
}

// --- Standard Arduino Entry Points ---

void setup() {
  Serial.begin(9600); // Required for Serial Monitor output

  pinMode(PIN_LED_LEFT, OUTPUT);
  pinMode(PIN_LED_RIGHT, OUTPUT);
  pinMode(PIN_BTN_LEFT, INPUT_PULLUP);
  pinMode(PIN_BTN_RIGHT, INPUT_PULLUP);

  randomSeed(analogRead(A0)); //USES RANDOM STATIC FROM PIN A0 TO GENERATE A RANDOM PATTERN EACH TIME 
  //OTHERWISE THE ARDUINO WOULD DISPLAY THE SAME PATTERN EVERY TIME THE CODE IS RAN 
}

void loop() {
  if (digitalRead(PIN_BTN_LEFT) == LOW || digitalRead(PIN_BTN_RIGHT) == LOW) { //CHECK IS THERES ANY BUTTON PRESSED 
    waitForRelease(); //DEBOUNCE 
    runGame(); //RUN THE CODE OF THE GAME 
  }
}