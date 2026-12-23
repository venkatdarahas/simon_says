# Simon Says!
A memory-based electronic game built using an Arduino Uno, 4 coloured LEDs, 4 push buttons, and a 16×2 I2C LCD display



**How It Works**

Start: The LCD displays the game title.

Watch: Four LEDs flash in a randomly generated sequence.

Remember: The player observes and memorises the sequence.

Repeat: Using the four corresponding push buttons, the player enters the sequence in the exact same order.

Level Up: A correct sequence advances the player to the next level.

Game Over: An incorrect button press ends the game.

Victory: Successfully completing all 10 levels displays a victory message.


**BOM**

1. Arduino Uno R3

2. LCD 16x2 with i2c module

3. 4 push buttons(prefferably with color coded caps)

4. 4 leds (of different colors)

5. Breadboard and jumper wires


**Connections**


<img width="795" height="571" alt="image" src="https://github.com/user-attachments/assets/96756597-4cec-4ced-86e6-b6a36c6ee0da" />


LCD I2C Address used in this code: 0x27
(Yours may differ)



Install the following Arduino libraries:

Wire.h – Enables I2C communication with the LCD.

LiquidCrystal_I2C.h – Controls the I2C LCD display.

Wire.h is included with the Arduino environment.


