AI Cookie Monster – Interactive Bias Awareness Prototype

An Arduino-based interactive installation that critiques how bias enters AI systems through selective training data. This prototype was created as part of a seminar on Critical Making / Uncovering Biases.

The device simulates an "AI model" that demands to be fed with statements via user interaction. The user can choose to accept biased data ("YES") or refuse it ("NO"). As biased inputs accumulate, the system becomes increasingly unstable, culminating in a full “I am totally biased!” meltdown.

This physical metaphor demonstrates how real-world AI systems inherit bias from the data they are fed, and how user agency in dataset creation is often limited.

Features
1. LCD Interaction
Displays prompts like “Feed me!”
“NO” button triggers:
LCD turns red
Displays “Permission to press DENIED.”
Shows that refusing biased data is not always permitted in real AI pipelines

2. Bias Accumulation (LEDs)
Pressing the YES button activates LEDs one by one
Each LED represents the accumulation of biased data
After 5 accepted inputs, the system reaches full bias

3. Stepper Motor Animation
Buttons allow manual clockwise/counterclockwise control
During the meltdown sequence, the stepper spins rapidly as instability increases

4. “Totally Biased” Meltdown
After 5 accepted biased inputs:
LCD flashes random colors
All LEDs blink
Stepper motor spins repeatedly
LCD displays “I’m totally biased”

5. After a short frenzy, the system resets
LEDs turn off progressively
LCD returns to “Feed me!”

Hardware Requirements:
- Arduino Uno (or compatible board)
- Grove RGB LCD (rgb_lcd library required)
- 28BYJ-48 or similar 4-wire stepper motor + ULN2003 driver
- 5 LEDs
- Push buttons:
    -- YES (bias accept)
    -- NO (refuse)
- Resistors for LEDs
- Breadboard / wiring
- Pin Connections
- Stepper Motor


Libraries Used:
Wire.h
rgb_lcd.h
Install the Grove LCD library via Library Manager if needed.

How It Works ? 

The device begins with
1. “Hey there / Feed me!”
2. The user scrolls through statements (handled externally) and chooses:
3. YES → LED lights up, representing accepted bias
4. NO → LCD shows “Permission to press DENIED”
5. Each YES increases the bias level until the system is overwhelmed.

On full bias:
- LCD flashes random colors
- LEDs blink
- Stepper motor spins wildly
- System displays “I’m totally biased”
- System resets and is ready for the next user.

Code
The full Arduino code is included in this repository inside cookieMonster.ino.

Purpose
This prototype is designed to:
- Make algorithmic bias tangible
- Show how biased training data shapes AI behavior
- Highlight the power imbalance in data selection
- Demonstrate how user agency is often restricted in real AI workflows
