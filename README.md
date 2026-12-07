# Simon Says – Arduino Memory Game

**COMP 120 – Project 2**

A two-button take on the classic *Simon Says* memory game, built on an Arduino Uno R3. The Arduino flashes a random sequence on two LEDs; you repeat it with two buttons. Each time you get it right, the sequence grows by one step, up to **25 steps**. A piezo buzzer plays a startup tune, a beep for every correct round and a game-over tune when you miss.

![Gameplay demo](media/gameplay-demo.gif)

▶️ [Watch the full gameplay video with sound](media/gameplay-demo.mp4)

---

## Group Members

- Audrey
- Hunter

---

## Game Instructions

1. **Start the game:** Press **either** button. You'll hear a rising four-note startup tune (C4 → E4 → G4 → C5).
2. **Watch:** The LEDs flash a sequence. The **green (left)** LED means *left*, the **red (right)** LED means *right*.
3. **Repeat:** Press the buttons in the same order. The left button matches the left LED and the right button matches the right LED. Each press flashes the matching LED so you can see what you entered.
4. **Level up:** If you repeat the whole sequence correctly you'll hear a short high beep. The same sequence plays again with **one new step added** to the end.
5. **Game over** happens if you:
   - press the wrong button, or
   - wait more than **3 seconds** between presses.

   You'll hear a low buzz followed by a falling four-note tune (B4 → A4 → F4 → C4).
6. **Play again:** Press either button to start a new game with a new random pattern.

The longest possible sequence is **25 steps**. Clear all 25 levels to beat the game.

---

## Hardware Circuit

![Hardware circuit](<img width="1125" height="1599" alt="image" src="https://github.com/user-attachments/assets/a9031b24-2e80-4830-8f67-bda21bcb47ff" />
)

### Tinkercad Simulation / Circuit Diagram

![Tinkercad circuit diagram](<img width="1505" height="1273" alt="image" src="https://github.com/user-attachments/assets/1e59d964-52d7-42b9-b7e8-deb6cf4231f6" />
)

### Components

| Qty | Component |
|----:|-----------|
| 1 | Arduino Uno R3 + USB cable |
| 1 | Small breadboard |
| 1 | Green LED (left) |
| 1 | Red LED (right) |
| 2 | Push buttons |
| 1 | Piezo buzzer |
| 5 | 2.2 kΩ resistors |
| – | Jumper wires |

### Pin Connections

| Arduino Pin | Connected To |
|------------:|--------------|
| D2  | Left (green) LED, through a resistor |
| D4  | Left button |
| D6  | Piezo buzzer |
| D8  | Right button |
| D10 | Right (red) LED, through a resistor |
| GND | Breadboard ground rail |

The buttons use the Arduino's internal pull-up resistors (`INPUT_PULLUP`), so a pin reads `LOW` while its button is pressed.

---

## How to Run the Game

1. **Build the circuit** using the diagram and pin table above.
2. **Install the [Arduino IDE](https://www.arduino.cc/en/software)** if you don't already have it.
3. **Download the code:** clone this repo or download [`SimonSays2026.ino`](SimonSays2026.ino).
   ```bash
   git clone https://github.com/HBCapU/comp120_project2.git
   ```
   > The Arduino IDE needs a `.ino` file to sit in a folder with the same name. If prompted, let the IDE create a `SimonSays2026` folder for it.
4. **Open** `SimonSays2026.ino` in the Arduino IDE.
5. **Connect** the Arduino Uno to your computer with the USB cable.
6. Under **Tools → Board**, select **Arduino Uno**. Under **Tools → Port**, select the port your board is on.
7. Click **Upload** (→).
8. *(Optional)* Open **Tools → Serial Monitor** and set it to **9600 baud** to see the level number, the LED sequence (`L`/`R`) and the buttons you pressed.
9. Press either button to start playing.

---

## How the Code Works

| Function | Purpose |
|----------|---------|
| `setup()` | Sets up pins, starts Serial at 9600 baud, and seeds the random number generator from noise on analog pin A0 so every game gets a new pattern. |
| `loop()` | Waits for a button press, then starts a game. |
| `runGame()` | Main game loop: adds one random step (0 = left, 1 = right) per level, plays the pattern, checks the player's input and plays the right sound. |
| `displayPattern()` | Flashes the current pattern on the LEDs. |
| `checkUserSequence()` | Reads each button press and compares it to the pattern. Returns `false` on a wrong press or timeout. |
| `getButtonPress()` | Waits up to 3 seconds for a button press. Returns `0` (left), `1` (right) or `-1` (timeout). |
| `waitForRelease()` | Debounces the button so one press isn't counted twice. |
| `flashLED()` / `setLED()` | Turn an LED on and off. |
| `playTone()` and the `play...Tune()` / `play...Sound()` functions | Play notes and melodies on the piezo buzzer. |

### Adjustable Settings

These constants at the top of the sketch change how the game plays:

```cpp
const int LIGHT_DURATION = 250;   // how long each LED stays lit (ms)
const int INPUT_TIMEOUT  = 3000;  // how long the player has for each press (ms)
const int MAX_LEVEL      = 25;    // longest possible sequence
```
