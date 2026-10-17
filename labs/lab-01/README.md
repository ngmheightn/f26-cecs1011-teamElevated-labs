# Lab 1 — SENSE: Giving a System Senses

- Team name: Elevated
- GitHub usernames: ngmheightn, hung0109ie-arch, HuynhNgocDangKhoaCECS, Quanmapne
  

Complete the tasks below in the same order as the lab handout. Replace prompts with your results and keep units visible.

## How to insert your photos

1. Save your own measurement photos as JPG or PNG. Use clear filenames, such as `fixed-resistor.jpg` or `ldr-covered.png`.
2. Upload them to `labs/lab-01/evidence/` in this private Labs repository using **Add file → Upload files**, then commit the upload. If the folder is missing, follow [Lab 1, Step 5](https://vinuni-cecs1011.github.io/labs/lab-01.html#upload-photos) to create it.
3. Edit this report. Replace each **Insert your photo here** prompt with an image line using your actual filename, for example: `![Fixed-resistor measurement showing the reading and unit](evidence/fixed-resistor.jpg)`. Paste the line without surrounding backticks. The `!` displays the photo inside the report.
4. Add a short caption below the image. Select **Preview** and check that the photo is visible, the reading/unit can be read, and the caption explains the result. Check filename spelling, extension and letter case if the image does not appear.
5. Commit the report update using your own account. Keep the photos in the repository so the submitted version contains both the report and evidence.

This starter contains no example photos. Insert your team's own evidence. Remove these setup instructions when your report is complete. Follow [the handout](https://vinuni-cecs1011.github.io/labs/lab-01.html) for the experiment and final submission checklist.

## Part 1: Meet the tools and the sensor

### Task 1. Measure a fixed resistor

Nominal resistance and marked tolerance: 10 kΩ and ±5%
Measured resistance (kΩ): 9.7809 kΩ
Acceptable range (kΩ) and comparison with the measured value:
* Assuming the resistor is rated at 10 kΩ ±5%:
* Minimum: (10(1-0.05)=9.50 kΩ
* Maximum: (10(1+0.05)=10.50 kΩ
* Acceptable range: 9.50–10.50 kΩ
* Comparison: The measured resistance of 9.7809 kΩ falls within the acceptable range. Therefore, the resistor passes the tolerance check.

![Fixed-resistor measurement showing the reading and unit](evidence/fixed-resistor.jpg) fixed-resistor measurement, showing the reading and unit. Add a caption stating what was measured.

### Task 2. Investigate the photoresistor

* How we reproduced the exposed and covered conditions: We exposed the LDR to normal room lighting to measure its resistance. Then, we covered the LDR with our hands to block the light and measured its resistance again.
* Exposed LDR resistance (kΩ): 10.768 kΩ
* Covered LDR resistance (kΩ): 113.639 kΩ
* How resistance changes with light: The LDR's resistance decreases as light intensity increases. When the LDR is covered, less light reaches it, causing its resistance to increase significantly. In our experiment, the resistance increased from 10.768 kΩ to 113.639 kΩ, approximately 10.55 times higher.
* Our prediction for Vout when covering the LDR, and why: The output voltage depends on the LDR's position in the voltage divider circuit. If the LDR is connected between Vout and ground, Vout will increase when the LDR is covered because its resistance increases. However, if the LDR is connected between the supply voltage and Vout, Vout will decrease when covered. Therefore, we need to know the circuit configuration to determine whether Vout increases or decreases.

![Fixed-resistor measurement showing the reading and unit](evidence/ldr-exposed.jpg) exposed LDR resistance measurement, with a caption identifying the condition and reading.

![Fixed-resistor measurement showing the reading and unit](evidence/ldr-covered.jpg) covered LDR resistance measurement, with a caption identifying the condition and reading.

## Part 2: Build the sensor circuit

### Task 3. Set up the power supply

Supply setting: 5 V
Current limit: 0.01 A (10 mA)
Measured supply voltage, Vs (V): Not provided (nominal setting: 5.00 V).

### Task 4. Build a voltage divider

**Insert your photo here:** 
<img width="1920" height="2560" alt="1792219279462_69720551017882663_3611359045702352846_469618f2b124ad72a5e9691fa6917583" src="https://github.com/user-attachments/assets/32eb1c80-2bcd-487b-9a6d-7f4273c34871" />

We built a voltage divider circuit using a photoresistor (LDR), a fixed resistor, and a breadboard. The circuit was connected to a +5 V DC power supply, with GND as the reference point. Vout was measured at the junction between the LDR and the fixed resistor using a digital multimeter.
- +5 V: Positive terminal of the DC power supply.
- Vout: Junction between the LDR and the fixed resistor, connected to the multimeter's red probe.
- GND: Ground connection, connected to the multimeter's black probe.
- Measured Vout: 2.9023 V.
Correction before powering the circuit:
We checked the breadboard connections and ensured that the power supply, ground, and measurement probes were connected to the intended nodes before turning on the power.

### Task 5. Measure the output voltage

Use the fixed resistance from Task 1, the LDR resistances from Task 2 and the supply voltage from Task 3. Calculate Vout = Vs × Rphoto / (Rs + Rphoto), using the same units for both resistances. Show one calculation with your measured values.
<img width="1422" height="1000" alt="IMG_0409" src="https://github.com/user-attachments/assets/c605f958-f826-4522-86b1-442550b6e1db" />


| Condition and method | LDR resistance (kΩ) | Calculated output (V) | Measured output (V) |
| --- | --- | --- | --- |
| Exposed: | 10.768 | 2.595 | 2.902 |
| Covered: | 113.639 | 4.600 | 4.380 |

Explanation of the observed change in Vout:
When the LDR was covered, less light reached its surface, causing its resistance to increase from 10.768 kΩ to 113.639 kΩ. According to the voltage divider formula, a higher LDR resistance results in a higher Vout. Therefore, the measured output voltage increased from 2.902 V to 4.380 V.

Comparison of calculated and measured output; one difference or limitation:
The measured voltages were slightly different from the calculated values. Under exposed conditions, the measured voltage (2.902 V) was higher than the calculated voltage (2.595 V) by 0.307 V. Under covered conditions, the measured voltage (4.380 V) was lower than the calculated voltage (4.600 V) by 0.220 V. These differences may be caused by changes in ambient light intensity during measurement, which affect the LDR's resistance.

## Part 3: Observe the signal over time

### Task 6. Connect the oscilloscope

- Probe tip and ground-reference connections:
- Probe attenuation and matching oscilloscope setting:

### Task 7. Observe the live signal

**Insert your photo here:** oscilloscope capture showing the signal change, with voltage and time scales visible. Add a caption describing what the trace shows. If you use a short recording instead, insert an accessible recording link here and explain the same result.

- Voltage scale and time scale:
- What changed when we covered/uncovered the LDR:
- Comparison with the multimeter readings and what the time trace reveals:

## Project connection

What quantity might our project measure? What decision would it support? What assumption needs testing? Our project need not use an LDR.

## Contributions

Add one row per member. Include physical, paired, analytical and documentation work as relevant. Each member commits meaningful work using their own account; commit counts are not graded.

| GitHub username | Work completed and result I can explain | Evidence or report section |
| --- | --- | --- |
| | | |

## Sources and AI use

Cite sources. Disclose permitted AI tools, purpose, relevant prompts/output used and how we checked or corrected it, or state that no AI was used. Keep private information out of the report and prompts.

Before submitting, check that your measurement photos appear inside the report and follow the handout's checklist. Submit your ordinary Labs repository link and the latest full commit SHA once per team in Canvas before the deadline. The report is `labs/lab-01/README.md`; no permanent link is required. Do not insert the SHA into this report. If you revise the work, update the SHA in Canvas only when resubmission is allowed.
