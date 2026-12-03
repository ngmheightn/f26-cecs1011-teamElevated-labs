# Lab 4 – CONNECT: Architecture Showcase

- Team name: Elevated
- Members’ GitHub usernames: ngmheightn (Hằng), hung0109ie-arch (Hùng), HuynhNgocDangKhoaCECS (Khoa), Quanmapne (Quân), Tuanminhb (Tuấn Minh)
- Project name: Smart Aquarium — temperature and pH monitoring, scheduled feeding and web access.
- Selected challenge: **Challenge 3 — Digital platforms and smart sensors for sustainable aquaculture.**
- Connection to the challenge: Our proposed Smart Aquarium monitors water temperature and pH, records readings through a USB gateway and web platform, and supports scheduled feeding and browser-based feed requests. The controller checks the configured temperature range before permitting a feeding command. It demonstrates a small-scale sensing and automation approach relevant to aquaculture; benefits for sustainability remain to be evaluated through testing.

## Before the lab: one block per member

| GitHub username | Block I am responsible for (proposed) | What it receives and what it sends | One way it could fail |
| --- | --- | --- | --- |
| ngmheightn | Water-temperature sensing and USB gateway | The sensor receives power/conversion requests and returns digital temperature. The separately powered gateway exchanges telemetry, commands and acknowledgements between USB serial and HTTPS. | A disconnected probe invalidates temperature; a stopped gateway interrupts web access. |
| hung0109ie-arch | Feeder actuator and regulated power | Receives a feeding command and regulated 5 V; the servo moves the feeder to release food. Supplies power to the electronics. | Servo current causes a voltage drop and restarts the controller. |
| HuynhNgocDangKhoaCECS | Structure and component mounts | Receives the tank-rim dimensions, component dimensions and mechanical loads; holds the probe, feeder and electronics in position. | A loose mount shifts the feeder or exposes electronics to splashes. |
| Quanmapne | Processing/control, LCD, web platform/storage and browser UI | Receives digital temperature, analog pH voltage and feed requests; sends servo commands, LCD data and telemetry. The web service stores readings and exchanges data/requests/status with the browser through HTTPS. | A stale reading or duplicated remote request causes a wrong feeding decision. |
| Tuanminhb | pH sensing and calibration | Receives supply power and probe response; the conditioning board sends analog voltage to the Nano, which converts ADC readings to pH using calibration. | Incorrect calibration or an incompatible output voltage produces misleading pH readings. |

## 1. Architecture

### Chosen measurable requirement

**Proposed requirement R1:** At each configured feeding event, if a valid water-temperature measurement no more than **2 s** old is within **24–28 °C inclusive**, the controller shall issue exactly one feeding-cycle command within **1 s** of the event. If the temperature is outside that range, missing, invalid or stale, it shall issue **zero** feeding-cycle commands and display `FEED BLOCKED` within **1 s**.

The 24–28 °C interval comes from the team's Lab 3 design, not a verified biological requirement for every fish species. The freshness limit and response time are proposed acceptance targets to confirm in the specification. A feeding-cycle command is a controller output; it does not prove that food actually dropped or establish the portion mass.

### Scope and operating assumptions

- Retain the Arduino Nano, waterproof DS18B20 temperature probe, feeder servo and I2C LCD described in Lab 3. Configure the sampling period to 1 s and use nonblocking sensor conversion and actuator control so display and scheduling can continue.
- For the first prototype, store the feeding interval and enable flag in firmware and use elapsed time since startup. Feeding starts disabled after reset and requires an explicit enable command delivered through USB serial, either by local setup or via the authenticated web-to-gateway path. Reset restarts the schedule; wall-clock feeding requires a later clock/time-source design.
- One event produces one decision: a blocked event is logged and skipped, with no delayed catch-up feed. A persistent safe temperature alone must not trigger additional feeds. After a feeding cycle, return to the calibrated closed position.
- Treat disconnects, conversion errors, failed integrity checks and incomplete startup conversion as invalid. Only successful completed readings update the timestamp. Never use a cached last-good value beyond the freshness limit.
- Use a regulated power source sized for the controller, both sensing interfaces, LCD and servo peak current. The actuator power branch shares ground with the controller. The Lab 2 battery holder is a mechanical starting point; battery chemistry, protection, regulator and electrical ratings remain unselected.
- Add an analog pH probe with a conditioning/interface board. The board sends voltage, not a calibrated pH number; the Nano applies calibration. Verify supply/output voltage compatibility and calibration buffers before selecting the board. Tuanminhb owns pH sensing/calibration; Quanmapne owns the LCD.
- Add a computer gateway (ngmheightn), web platform/storage and browser UI (Quanmapne). The Nano has no direct Internet connection in this design: telemetry and remote commands travel through USB serial and the gateway. Gateway/computer and web hosting have separate power sources outside the device power boundary.
- R1 remains the local temperature-gated scheduled-feeding requirement. pH monitoring and web access are additional architecture scope, not yet covered by a confirmed measurable specification. Remote feed requests must be checked locally for authorization, expiry, duplicate command IDs and the same temperature gate; an acknowledgement reports the controller decision, not measured food delivery. On network loss, show stale data and do not replay old feeding commands.

### Block diagram

![Smart Aquarium architecture: temperature, pH, control, web and five proposed owners](diagram.png)

Each functional block has one proposed GitHub owner, and all five members own at least one block. The dashed enclosure boundary represents mechanical support by HuynhNgocDangKhoaCECS. The gateway, web service and user/browser are outside the aquarium enclosure. Solid numbered arrows carry analog, digital or control signals; dashed C4 branches carry regulated 5 V and common GND to both sensing interfaces, the controller, servo and LCD. Filled dots mark connected power branches; bends alone do not indicate additional components. The gateway has its own computer supply, and the hosted web service is outside this power domain. Double-headed arrows indicate bidirectional exchange.

Temperature and pH use **different IDs (C1 and C5)**. C5 carries analog voltage from the pH conditioning board; calibrated pH is computed by the controller. C6 is USB serial, C7 is gateway-to-web HTTPS, and C8 is browser-to-web HTTPS. Human viewing is described inside the user-interface block rather than labelled as an electrical connection. C2 uses timed servo control pulses; a hardware PWM pin is not implied.

### Three critical interface agreements

| ID | From → to | Type (analog, digital, control or power) | What passes and what both sides must agree on | Agreed by (two usernames) |
| --- | --- | --- | --- | --- |
| C1 | Temperature sensor ↔ controller | Digital (1-Wire) | Conversion requests travel to the DS18B20; digital temperature data returns to the controller, which converts it to °C and attaches validity and a completion timestamp. Sample target: once per second; freshness ≤2 s. Both owners must agree on °C, successful-conversion criteria and invalid/stale handling. The 1-Wire bus also carries requests from the controller. | Proposed: ngmheightn + Quanmapne; confirmation pending. |
| C2 | Controller → feeder servo | Control | One calibrated closed → dispense → closed pulse sequence per permitted feeding event. Agree on pulse endpoints, dwell time, feeding-cycle duration and mechanical closed position during integration; do not assume the Lab 3 shade angles dispense the correct portion. Use compatible signal levels and a shared ground. | Proposed: Quanmapne + hung0109ie-arch; confirmation pending. |
| C3 | Controller → LCD | Digital | I2C display data: temperature in °C, calibrated pH, per-sensor validity and feeding state. Invalid/stale temperature is labelled `TEMP INVALID` or `TEMP STALE`; a blocked feeding event shows `FEED BLOCKED`. Rotate screens if needed to fit the 16×2 display. Status update within 1 s of a blocked event. Agree on LCD address, layout and 16-character row limit during integration. | Proposed: Quanmapne + HuynhNgocDangKhoaCECS (second-member checker); confirmation pending. |

### Other numbered connections

| ID | From → to | Type | What passes / interface purpose | Proposed reviewers |
| --- | --- | --- | --- | --- |
| C4 | Regulated power → temperature sensor, pH interface, controller, servo and LCD | Power | 5 V and common GND; confirm every device rating, peak-current budget and USB power arrangement. | hung0109ie-arch + Quanmapne |
| C5 | pH conditioning board → controller | Analog | Board output voltage; the controller performs ADC conversion and applies agreed calibration to obtain dimensionless pH. Confirm output range, calibration coefficients and invalid-reading detection. | Tuanminhb + Quanmapne |
| C6 | USB gateway ↔ controller | Digital (USB serial) | Framed telemetry containing uptime, temperature, pH, validity/sample age; commands containing ID and expiry; acknowledgements with decision and state. Baud rate and schema to be agreed. | ngmheightn + Quanmapne |
| C7 | Gateway ↔ web platform | Digital (HTTPS over Internet) | Timestamped telemetry, feed requests and acknowledgements. Agree on authentication, schema, stale-data handling and retry/deduplication rules. | ngmheightn + Quanmapne |
| C8 | Browser UI ↔ web platform | Digital (HTTPS over Internet) | Readings/history/alerts, authenticated feeding requests and status. User is the aquarium keeper; Khoa checks this interface because Quân owns both software sides. | Quanmapne + HuynhNgocDangKhoaCECS |

The three critical agreements above remain C1–C3 for the chosen local R1. The additional C4–C8 reviewers are proposed, not confirmed approvals. Web/pH requirements need measurable acceptance criteria in the project specification before claiming full end-to-end performance.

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
| C5 | pH calibration is wrong or interface voltage exceeds the ADC input range. | Flag invalid readings rather than reporting unreliable pH. | Check electrical ratings before wiring; calibrate and compare with known buffer solutions. | Voltage is compatible; calibration error meets a tolerance to be agreed in the specification. |
| C6–C8 | Network loss or retries make stale data look current or duplicate a feed request. | Mark stale data; reject expired requests and execute each accepted command ID at most once. | Disconnect the gateway/network and resend the same and expired command IDs after reconnection. | No catch-up/duplicate feed; stale status is visible and acknowledgements distinguish accepted/rejected requests. Timing limits require specification agreement. |
| Structure | Mount slips, feeder jams, or splash reaches electronics. | Hold the probe/feeder securely while keeping electronics above and protected from tank water. | Compare CAD clearances with measured components and tank rim; perform a dry fit and supervised movement check away from water before installation. | Components fit, wires are not pinched, servo travel is unobstructed and the mount stays secure; revise the mount if any check fails. |

## 3. Progress and next steps

- **Progress supported by repository evidence:** Lab 2 contains a battery-holder STL and design images. Lab 3 contains the light-sensor/servo/LCD simulation and a written aquarium adaptation. This Lab 4 draft adds a proposed system architecture, explicit interfaces and planned acceptance tests. The repository does not demonstrate a built aquarium prototype.
- **Current difficulties:** No project specification link is recorded here. Agree on pH calibration tolerance, web freshness/response targets and command schema. Confirm fish-specific temperature limits, feeding schedule and portion target; select actual sensor/servo/power parts; calibrate the feeder; check tank-rim dimensions and splash protection.
- **Next tasks and proposed owners:** ngmheightn verifies the temperature probe and comparison method; hung0109ie-arch selects the servo and regulated supply and calculates peak demand; HuynhNgocDangKhoaCECS measures the tank and adapts the mount; Quanmapne implements the event state machine, freshness checks and injected-input tests; Tuanminhb selects/calibrates the pH interface; ngmheightn also plans the USB gateway; Quanmapne also defines LCD layout, the web/API schema and browser UI. All members review R1 and confirm their interface agreements before assembly.
- **Parts/materials needed:** Arduino Nano; waterproof DS18B20 probe and suitable pull-up resistor (Lab 3 proposes 4.7 kΩ); feeder servo and hopper; 16×2 I2C LCD; pH probe/interface board and calibration buffers; Internet-connected USB gateway computer and web hosting; regulated supply with sufficient peak current; wiring/connectors and USB cable; reference thermometer; weighing scale; mounting fasteners and printable mount/enclosure material. Battery cells, protection and regulator are optional pending power-design review.

## Contributions

These are proposed review responsibilities. Replace them with each member's actual completed contribution and decision after their review; do not present this table as completed individual participation.

| GitHub username | Proposed contribution to confirm | One decision to review and be able to explain |
| --- | --- | --- |
| ngmheightn | Review temperature sensing, gateway, C1/C6/C7 and sensor/network failure tests; complete own preparation row. | Why a stale or invalid sample must block feeding. |
| hung0109ie-arch | Review actuator/power blocks, C2 and peak-current test; complete own preparation row. | Why a servo command does not prove a food portion was dispensed. |
| HuynhNgocDangKhoaCECS | Review structure and plan CAD/fit tests; complete own preparation row. | How clearance, splash protection and readable status affect the assembled system. |
| Quanmapne | Review/integrate the report and diagram, define R1, controller/LCD behavior and web/storage/browser interfaces (C3/C8); complete own preparation row. | How event tracking prevents repeated feeding while temperature remains safe. |
| Tuanminhb | Review pH sensing, calibration and C5; complete own preparation row. | Why analog voltage requires calibration before it can be reported as pH. |

## Sources and AI use
AI is utilized for the following purposes:
- Information grouping using the prompt "Summarize the following infomation about the apparatuses needed for our group projects, explain difficult concepts if they exist"
- Fact-check using the prompt "Imagine you're a professional engineer, check our equipment and draft chart design and highlight any error and devise ways to improve"
Chart design from raw blueprint using the prompt "Redesign our draft chart with summarized information and explanation of jargons"


