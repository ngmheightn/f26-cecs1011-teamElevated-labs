# Lab 3 – THINK + ACT: Sense → Process → Act

- Team name: Elevated
- Prototype or display label: Elevated
- Members' GitHub usernames: ngmheightn, hung0109ie-arch, HuynhNgocDangKhoaCECS, Quanmapne
- Shared Wokwi project link: https://wokwi.com/projects/481109026110270465


## 1. Explore the Nano, program and connections

### 1.1. Explore the Nano board — Activity 1

Record your team's discussion in one or two sentences per question.

**1. Processor and Memory**

The Arduino Nano uses the ATmega328P microcontroller to run the sketch. Flash memory stores the program even when power is removed, while SRAM loses its working data when power is turned off.

**2. Clock Speed**

The Arduino Nano operates at 16 MHz, while the example laptop operates at 2.4 GHz, giving the laptop a clock frequency 150 times higher. However, clock frequency alone does not determine program speed because processor architecture, instructions per cycle, and program complexity also affect performance.

**3. Analogue Pins, Digital Pins, and Power**

A0 and D9 carry information: A0 is an analogue input that reads the sensor voltage, and D9 is a digital pin that sends timed control pulses to the servo. 5V supplies power, and GND provides the common 0 V reference and return path for the circuit.

**4. Built-in LED**

The built-in LED is connected to digital pin D13. A6 cannot replace D13 as a digital output because A6 is an analogue-input-only pin on the Arduino Nano.

**5. Smart Light System**

We can connect a light sensor to analogue pin A0 and an LED to digital pin D9 through a current-limiting resistor. The Arduino program compares the sensor reading with a predefined threshold and turns the LED on when the room is dark and off when it is bright.

**6. Automatic Window Shade**

The Arduino reads light intensity through a sensor connected to A0 and compares the reading with a chosen threshold to determine whether sunlight is too bright. A servo motor connected to D9 can physically move the shade to a closed position when the brightness exceeds the threshold.

### 1.2. Trace the program — Activity 2

When the program started, the Serial Monitor printed "Ready" once, followed by repeating messages "Loop 1", "Loop 2", and so on; after restarting, "Ready" appeared again and the loop counter restarted from 1.

### 1.3. Explain the connections — Activities 3 and 4

Use one or two sentences for each explanation. Include a labelled sensor → controller → actuator chain; text is sufficient. Include the LCD as an additional output.

1. Why must the sensor, servo and Nano share GND?

They must share GND to establish a common 0V reference, allowing signals to be interpreted correctly. Without a common ground, the sensor readings and servo control signals may become unreliable.

2. Why does AO connect to an analogue input, and what changes if A1 is used instead of A0?

AO outputs a continuously varying voltage, so it must connect to an analogue input that can convert voltage into a digital reading. If AO connects to A1 instead of A0, change analogRead(A0) to analogRead(A1).

3. What does D9 carry, which wires supply servo power, and what changes if the signal moves to D8?

D9 carries the servo control pulses, while 5V and GND supply its power and return path. If the signal moves to D8, change servo.attach(9) to servo.attach(8).

Sensor → Controller → Actuator Chain

Sensor (LDR, AO) → Controller (Arduino Nano, A0) → Actuator (Servo motor, D9)

Additional output: Arduino Nano → LCD (SDA: A4, SCL: A5) to display sensor readings and shade status.

## 2. Observe the sensor

Record two live input conditions before implementing the decision. The light setting is in lux; the sensor reading is the whole number returned by `analogRead(A0)`, from 0 to 1023.

| Condition | Simulated light setting (lux) | Observed sensor reading (0–1023) |
| --- | --- | --- |
| Less light | 0.1 | 1015 |
| More light | 3311 | 81 |

Explain how the reading changes with light. Why does the 10-bit ADC return 0–1023 even though the Nano stores the result in a 16-bit `int`?

As light intensity increases, the LDR's resistance decreases. In the Wokwi LDR module's voltage-divider configuration, this causes the analogue output voltage and ADC reading to decrease. Therefore, brighter conditions produce lower ADC readings, while darker conditions produce higher readings.

The 10-bit ADC returns values from 0 to 1023 because \(2^{10}=1024\) possible values. Although the Nano uses a 16-bit int to store the result, this only determines the storage capacity, not the ADC's measurement resolution.

## 3. State the requirement

Threshold T (sensor reading): 500

Closed command (degrees): 0°

Open command (degrees): 90°

Control rule:

If reading < 500, close the shade (0°).

If reading >= 500, open the shade (90°).

At equality (reading = 500), the shade remains open (90°).

Justification:

Our observed readings were 1015 at 0.1 lux (less light) and 81 at 3311 lux (more light), so T = 500 lies between them, near the middle of that range, and within 1–1022. Since the LDR's analogue reading decreases as light increases, a reading below 500 means the light is too bright and the shade closes; at equality the rule falls into "otherwise", so the shade stays open.

## 4. Test and revise

Write predictions before running the tests. Record actual results separately and state whether each agrees. Mark an unexecuted test as “Not run.”

Complete the first three rows in Activity 5, before adding the LCD; record its state as “Not added.” Restore `int reading = analogRead(A0);`, then add the LCD and complete the two live-test rows in Activity 6.

| Test | Input value and source | Expected command and response | Observed command, virtual response and LCD state | Agreement or correction |
|---|---|---|---|---|
| Below threshold | T − 1 = 499; injected software input | 0°, SHUT | Serial: `commanded_angle=0`; servo moved to 0°; LCD: Not added. | Agrees |
| At threshold | T = 500; injected software input | 90°, OPEN | Serial: `commanded_angle=90`; servo moved to 90°; LCD: Not added. | Agrees |
| Above threshold | T + 1 = 501; injected software input | 90°, OPEN | Serial: `commanded_angle=90`; servo moved to 90°; LCD: Not added. | Agrees |
| Bright live input | 3311 lux; observed count 81; simulated LDR | 0°, SHUT | Serial: `reading=81, commanded_angle=0`; servo moved to 0°; LCD: `Elevated` / `A0:  81 CMD:SHUT`. | Agrees; LCD reading and command match the serial output and servo response. |
| Live recovery | 13 lux; observed count 829–848; simulated LDR | 90°, OPEN | Serial: `reading=848, commanded_angle=90`; servo moved to 90°; LCD: `Elevated` / `A0: 829 CMD:OPEN`. | Agrees on the command: LCD, Serial and servo all show OPEN (90°). The LCD count (829) lagged the serial count (848), likely because the simulated display updated more slowly; both counts are above T, so the decision is unchanged. |


The first three tests used injected software readings (fixed values replacing `analogRead(A0)`) to check the decision at the boundary, while the final two tests used live readings from the simulated LDR. Limitation: the angle on the LCD and Serial Monitor is a command, not a measured position, so the virtual servo does not confirm the position, torque or accuracy of a physical shade; moving the servo also does not change the simulated light.

![Circuit and live test](controller.png)

**Figure 1.** Live recovery test at 13 lux. The Arduino Nano commanded the servo to 90° (OPEN). The LCD displayed the team name, sensor reading (829), and `CMD:OPEN`, while the Serial Monitor confirmed `commanded_angle=90`.

In the two live-test rows, record whether the LCD reading and command agree with the serial output and servo response. Use the handout’s [I2C explanation and connection table](https://vinuni-cecs1011.github.io/labs/lab-03.html#lcd-interface) to check the display wiring and address.

Insert **one screenshot** showing the complete circuit, readable LCD and serial output during a live test. Use your actual filename, for example `![Circuit and live test](controller.png)`, and add a caption identifying the condition and response. The LCD must show your team or prototype label, current reading and commanded state. The other results belong in the table; additional screenshots are not required.

## 5. Connect to the final project

For our smart aquarium, a waterproof DS18B20 temperature sensor (data → D2 with a 4.7 kΩ pull-up, VCC → 5V, GND → common GND) sends the water temperature → the Nano checks whether it is in the safe range of 24–28 °C at each scheduled feeding time → a feeder servo (signal → D9, powered from a separate 5 V supply sharing GND) rotates to drop food only when the water is safe, while the I2C LCD (SDA → A4, SCL → A5) shows the temperature and status. One physical test: run 10 feeding cycles and weigh the food dispensed each time, while comparing the sensor's reading with a reference thermometer in the tank.

## Source files

- [Controller program](sketch.ino).
- [Circuit diagram](diagram.json).
- [Library list](libraries.txt).

Restore `int reading = analogRead(A0);` in the final program so it uses the sensor rather than a fixed test value. Check that all three files are present beside this report and that the links open. Include both Servo and LiquidCrystal I2C in the library list. Save the same final version in Wokwi, then ask another member to open the shared project link above and run it. The GitHub SHA identifies the assessed version; the Wokwi link provides a runnable copy.

## Contributions

Use one row per member. Each member should commit meaningful work using their own GitHub account and explain their practice or team contribution. Prediction, coding, testing, interpretation, paired work and documentation all count when supported by evidence.


| GitHub username | Contribution and related evidence | One result or concept I can explain |
|---|---|---|
| ngmheightn | [Actual contribution and evidence] | [Concept learned] |
| hung0109ie-arch | [Actual contribution and evidence] | [Concept learned] |
| HuynhNgocDangKhoaCECS | [Actual contribution and evidence] | [Concept learned] |
| Quanmapne | [Actual contribution and evidence] | [Concept learned] |

## Sources and AI use

Credit sources beyond the supplied course checkpoints. If AI was used, identify the tool, relevant prompt and output, and your verification or corrections. Otherwise, write “No AI used.”

Before submission, check this record against the handout supplied for Lab 3. Submit your team name, ordinary repository URL, report path, latest full `main` SHA and shared Wokwi project link in Canvas after all files are saved. Keep the SHA out of this report.
