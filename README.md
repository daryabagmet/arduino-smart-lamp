# Arduino smart lamp

## Stage 1: Wokwi simulation (button as a "clap")

**Live demo:** [Link](https://wokwi.com/projects/484098818556100609)

### Goal
At this stage, the goal is to develop a simple prototype and test the underlying logic.

### Components (simulated)
| Part | Role in the prototype | Role in the real lamp |
|---|---|---|
| Arduino Uno | microcontroller | same |
| Pushbutton | stands in for a clap | will be replaced by a sound sensor |
| LED + 220 Ω resistor | stands in for the lamp | will be replaced by a low-voltage LED + MOSFET |

### Wiring
![Wiring](docs/wiring-wokwi.png)
<table of connections: part, pin, Arduino pin>

### How it works
1. Click detection. 
The button is connected to pin 2 with the internal pull-up resistor enabled, so the pin reads HIGH when the button is released and LOW when it is pressed. The program does not react to the pressed state itself. Instead, it detects the moment when the signal changes from HIGH to LOW (a "falling edge"), so a long press counts as only one click.

2. Debounce. 
A mechanical button does not switch cleanly. For a few milliseconds it bounces, which the Arduino reads as multiple presses. To fix this, the debounce() function accepts a new state only if the signal stays stable for at least 50 ms. In the simulation, without debounce(), a single click was counted as 85 to 134 clicks.

3. Timeout window. 
After each click, the program stores a timestamp (millis()) and increases the click counter. It then waits for clickWindow (500 ms) to see if another click follows. If no new click arrives within this time, the program checks the counter. One click turns the lamp off, and two clicks turn it on. Any other number of clicks is ignored. Then the program resets the counter to zero.

4. Why the decision is made after the pause. 
The program cannot decide immediately because the first click of a double click looks exactly the same as a single click. It does not yet know whether a second click will follow. Therefore, it waits until the window expires, and only then checks the counter. The cost of this approach is a delay of about 500 ms before the lamp reacts to a click.The program uses millis() instead of delay(), because delay() blocks the program, so it could miss a click while it is waiting.

### Test results
| # | Scenario | Initial lamp state | Action | Expected result | Check |
|---|---|---|---|---|---|
|1|	Single click|off|one click|lamp stays off|✔️
|2|	Double click|off|two quick clicks|lamp turns on|✔️
|3|	Double click|on|two quick clicks|lamp stays on|✔️
|4|	Slow double click|off|two clicks|1 s apart two separate single clicks, lamp stays off|✔️
|5|	Triple click|off|three quick clicks|off|✔️
|6|	Long press for 3s|off|counted as one click|lamp stays off|✔️
|7|	Fast repeated clicks|	off|too many clicks|lamp stays off|✔️
|8|	Bounce enabled, no debounce |off|	too many clicks|lamp stays off|✔️
|9| Bounce enabled, with debounce|off| one click|lamp stays off|✔️


### Next stage
Replace the button with an analog sound sensor and test it again.
