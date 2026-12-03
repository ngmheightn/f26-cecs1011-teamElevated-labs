# Lab 4 – CONNECT: Architecture Showcase

- Team name: Elevated
- Members’ GitHub usernames: ngmheightn, hung0109ie-arch, HuynhNgocDangKhoaCECS, Quanmapne, Tuanminhb
- Project name: Smart Aquarium — temperature monitoring and scheduled feeding.
- Selected challenge: **Challenge 3 — Digital platforms and smart sensors for sustainable aquaculture.**
- Connection to the challenge: Our Smart Aquarium prototype monitors water temperature and controls scheduled feeding based on a configured temperature range. It demonstrates a small-scale sensing and automation approach relevant to aquaculture; benefits for sustainability remain to be evaluated through testing.

**Review status:** This is a proposed architecture and test plan prepared for team review. Owners, member rows and contributions below are proposed assignments, not evidence of work or approval by those members. Each member must review and save their own Before the lab row using their own GitHub account. The three interface agreements need confirmation by the named members. No Lab 4 tests have been run. 

## Before the lab: one block per member

| GitHub username | Block I am responsible for (proposed) | What it receives and what it sends | One way it could fail |
| --- | --- | --- | --- |
| ngmheightn | Water-temperature sensing | Receives supply power and a conversion request; sends a temperature in °C or a sensor error to the controller. | A disconnected probe or failed conversion produces no valid temperature. |
| hung0109ie-arch | Feeder actuator and regulated power | Receives a feeding command and regulated 5 V; the servo moves the feeder to release food. Supplies power to the electronics. | Servo current causes a voltage drop and restarts the controller. |
| HuynhNgocDangKhoaCECS | Structure and component mounts | Receives the tank-rim dimensions, component dimensions and mechanical loads; holds the probe, feeder and electronics in position. | A loose mount shifts the feeder or exposes electronics to splashes. |
| Quanmapne | Processing, local display and settings | Receives sensor data, elapsed time and USB configuration; sends servo commands, LCD status and diagnostic records. | A stale temperature is reused at a scheduled feeding event. |
| Tuanminhb | 	Sensing (water pH) | R	Receives a signal from the pH probe and sends the aquarium’s pH reading to the controller. | If the probe is poorly calibrated, it can report an incorrect pH. |


## 1. Architecture

### Chosen measurable requirement

**Proposed requirement R1:** At each configured feeding event, if a valid water-temperature measurement no more than **2 s** old is within **24–28 °C inclusive**, the controller shall issue exactly one feeding-cycle command within **1 s** of the event. If the temperature is outside that range, missing, invalid or stale, it shall issue **zero** feeding-cycle commands and display `FEED BLOCKED` within **1 s**.

The 24–28 °C interval comes from the team's Lab 3 design, not a verified biological requirement for every fish species. The freshness limit and response time are proposed acceptance targets to confirm in the specification. A feeding-cycle command is a controller output; it does not prove that food actually dropped or establish the portion mass.

### Scope and operating assumptions

- Retain the Arduino Nano, waterproof DS18B20 temperature probe, feeder servo and I2C LCD described in Lab 3. Configure the sampling period to 1 s and use nonblocking sensor conversion and actuator control so display and scheduling can continue.
- For the first prototype, store the feeding interval and enable flag in firmware and use elapsed time since startup. Feeding starts disabled after reset and requires an explicit USB enable command. Reset restarts the schedule; wall-clock feeding requires a later clock/time-source design.
- One event produces one decision: a blocked event is logged and skipped, with no delayed catch-up feed. A persistent safe temperature alone must not trigger additional feeds. After a feeding cycle, return to the calibrated closed position.
- Treat disconnects, conversion errors, failed integrity checks and incomplete startup conversion as invalid. Only successful completed readings update the timestamp. Never use a cached last-good value beyond the freshness limit.
- Use a regulated power source sized for the controller, sensor, LCD and servo peak current. The actuator power branch shares ground with the controller. The Lab 2 battery holder is a mechanical starting point; battery chemistry, protection, regulator and electrical ratings remain unselected.
- This version has a local LCD and USB diagnostics, with no network or cloud dependency. pH sensing is a possible later extension, outside R1 and this architecture baseline.

### Block diagram

![Smart aquarium architecture with proposed owners and numbered connections](diagram.png)

Solid arrows carry digital data or control; dashed arrows carry power. The structure boundary shows the parts held by the proposed mount/enclosure. The user and USB computer are external. All block owners are proposed pending team review.

### Three critical interface agreements

| ID | From → to | Type (analog, digital, control or power) | What passes and what both sides must agree on | Agreed by (two usernames) |
| --- | --- | --- | --- | --- |
| C1 | Temperature sensor → controller | Digital | DS18B20 digital temperature, converted to °C, plus valid/error status and completion timestamp in the controller. Sample target: once per second; freshness ≤2 s. Both owners must agree on °C, successful-conversion criteria and invalid/stale handling. The 1-Wire bus also carries requests from the controller. | Proposed: ngmheightn + Quanmapne; confirmation pending. |
| C2 | Controller → feeder servo | Control | One calibrated closed → dispense → closed pulse sequence per permitted feeding event. Agree on pulse endpoints, dwell time, feeding-cycle duration and mechanical closed position during integration; do not assume the Lab 3 shade angles dispense the correct portion. Use compatible signal levels and a shared ground. | Proposed: Quanmapne + hung0109ie-arch; confirmation pending. |
| C3 | Controller → LCD | Digital | I2C display data: temperature in °C when valid, otherwise `TEMP INVALID` or `TEMP STALE`; feeding state including `FEED BLOCKED`. Status update within 1 s of a blocked event. Agree on LCD address, layout and 16-character row limit during integration. | Proposed: Quanmapne + HuynhNgocDangKhoaCECS (second-member checker); confirmation pending. |

### Other numbered connections

| ID | From → to | Type | Interface purpose |
| --- | --- | --- | --- |
| C4 | Regulated power → sensor, controller, servo and LCD | Power | Regulated 5 V and common GND. Confirm device ratings, wiring and peak-current budget before assembly. |
| C5 | LCD → user | Visual output | User reads current temperature, validity and feeding state locally. |
| C6 | User → USB computer | User interaction | User configures/enables the prototype and inspects diagnostics. |
| C7 | USB computer ↔ controller | Digital | USB serial configuration and diagnostic records. Proposed records: event ID, uptime in ms, temperature in °C or null, validity, sample age and decision. Agree on framing and baud rate before implementation. USB supply and external supply must be coordinated to avoid backfeeding. |

Structure support is represented by the enclosure boundary rather than an electrical connection. C5 and C6 are human interactions, not electrical signal lines.

## 2. Failures and test plan

These are planned tests; expected results are acceptance criteria, not observations.

| Connection | Failure or mismatch | What the system should do | How we will test it | Expected result |
| --- | --- | --- | --- | --- |
| C1 | Probe disconnected, failed conversion or stale cached reading treated as valid. | Block feeding and distinguish invalid/stale data from a current measurement. | In a software harness, inject no sample, a failed conversion, and a last-good sample aged 2001 ms at an event. Later disconnect the physical probe. | Zero feeding-cycle commands in every case; `FEED BLOCKED` visible within 1 s, with an invalid/stale diagnostic. |
| C1 | Unit or boundary mismatch between sensor and control logic. | Interpret values in °C and allow both endpoints of the 24–28 °C interval. | Inject valid fresh readings of 23.9, 24.0, 26.0, 28.0 and 28.1 °C; separately compare the installed probe with a reference thermometer and record the difference. | Command counts for the five injected events: 0, 1, 1, 1, 0. Each allowed command occurs within 1 s. Reference comparison is recorded; measurement tolerance must be agreed in the specification. |
| C2 | The loop repeatedly commands a feed while the temperature remains safe. | Execute only one cycle per scheduled event and consume blocked events without catch-up. | Hold 26 °C for 100 loop iterations around one event, then create a second event. Repeat with an unsafe event followed by recovery before the next event. | One cycle for each safe event; no extra cycle from loop repetition or recovery after a skipped event. |
| C2 | Servo endpoint, food portion or supply current does not match the feeder. | Return to the closed position without controller resets; dispense a calibrated portion. | Check supply/device ratings including servo stall current; then run 10 supervised cycles, recording supply voltage, resets, motion and portion mass. | All 10 cycles return closed with no resets; voltage stays within selected device ratings. Record all masses; portion target and tolerance must be set before claiming a dosing pass. |
| C3 | LCD uses the wrong address, clips a message or shows an old safe value after a sensor failure. | Display the current validity and feeding state without misleading stale numbers. | Verify the actual I2C address, then inject valid → invalid → stale → recovered readings while creating events; record display update times and both rows. | No clipped text; `FEED BLOCKED` appears within 1 s for blocked events and old data is not shown as current. |
| C4 | Servo load causes brownout, or battery output is assumed to be regulated 5 V. | Keep the controller stable and feed disabled after any reset. | Before wiring, compare source voltage/current and regulator ratings with every load. Later monitor the rail during servo startup/stall-limited testing and reset the Nano. | Ratings cover simultaneous peak demand; no reset during normal cycles. After deliberate reset, no feeding occurs until explicitly enabled. |
| Structure | Mount slips, feeder jams, or splash reaches electronics. | Hold the probe/feeder securely while keeping electronics above and protected from tank water. | Compare CAD clearances with measured components and tank rim; perform a dry fit and supervised movement check away from water before installation. | Components fit, wires are not pinched, servo travel is unobstructed and the mount stays secure; revise the mount if any check fails. |

## 3. Progress and next steps

- **Progress supported by repository evidence:** Lab 2 contains a battery-holder STL and design images. Lab 3 contains the light-sensor/servo/LCD simulation and a written aquarium adaptation. This Lab 4 draft adds a proposed system architecture, explicit interfaces and planned acceptance tests. The repository does not demonstrate a built aquarium prototype.
- **Current difficulties:** No project specification link is recorded here. Confirm fish-specific temperature limits, feeding schedule and portion target; select actual sensor/servo/power parts; calibrate the feeder; check tank-rim dimensions and splash protection.
- **Next tasks and proposed owners:** ngmheightn verifies the temperature probe and comparison method; hung0109ie-arch selects the servo and regulated supply and calculates peak demand; HuynhNgocDangKhoaCECS measures the tank and adapts the mount; Quanmapne implements the event state machine, freshness checks, LCD status and injected-input tests. All members review R1 and confirm their interface agreements before assembly.
- **Parts/materials needed:** Arduino Nano; waterproof DS18B20 probe and suitable pull-up resistor (Lab 3 proposes 4.7 kΩ); feeder servo and hopper; 16×2 I2C LCD; regulated supply with sufficient peak current; wiring/connectors and USB cable; reference thermometer; weighing scale; mounting fasteners and printable mount/enclosure material. Battery cells, protection and regulator are optional pending power-design review.

## Contributions

These are proposed review responsibilities. Replace them with each member's actual completed contribution and decision after their review; do not present this table as completed individual participation.

| GitHub username | Proposed contribution to confirm | One decision to review and be able to explain |
| --- | --- | --- |
| ngmheightn | Review sensing block, C1 and sensor failure tests; complete own preparation row. | Why a stale or invalid sample must block feeding. |
| hung0109ie-arch | Review actuator/power blocks, C2 and peak-current test; complete own preparation row. | Why a servo command does not prove a food portion was dispensed. |
| HuynhNgocDangKhoaCECS | Review structure, check C3 as second member and plan CAD/fit tests; complete own preparation row. | How clearance, splash protection and readable status affect the assembled system. |
| Quanmapne | Review/integrate this report and diagram, define R1 and controller test cases; complete own preparation row. | How event tracking prevents repeated feeding while temperature remains safe. |
| Tuanminhb | Review how the sensing block sends pH readings to the controller, plan tests for calibration errors and probe disconnection, and complete my own preparation row. | Why the controller should flag a disconnected pH probe so the user can tell that the last reading is out of date. |

## Sources and AI use
