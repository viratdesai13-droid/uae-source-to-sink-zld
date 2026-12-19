# Judges' Proof of Working MVP — Al Dhafra Lagoon & ZLD Saltworks

* **Full Video Demo (Working Model + Design Thinking + 2 Testers):** [Watch on YouTube](https://youtu.be/7MmWlu3A1D0) (`https://youtu.be/7MmWlu3A1D0`)
* **GitHub Repository:** [viratdesai13-droid/uae-source-to-sink-zld](https://github.com/viratdesai13-droid/uae-source-to-sink-zld) (`https://github.com/viratdesai13-droid/uae-source-to-sink-zld`)
* **Live Interactive Visual Story (GitHub Pages):** [Al Dhafra Smart Lagoon & ZLD Story](https://viratdesai13-droid.github.io/uae-source-to-sink-zld/) (`https://viratdesai13-droid.github.io/uae-source-to-sink-zld/`)
* **Firmware Source Code:** [`firmware/al_dhafra_brine_ctrl.ino`](./firmware/al_dhafra_brine_ctrl.ino)
* **Technical Manuals, Wiring Schematics & Engineering Datasheet:**
  * [`Working Model Setup.pdf`](./Working%20Model%20Setup.pdf) (Circuit Schematic, Breadboard Pin Table, Logic Flowchart & C++ Code)
  * [`System Specification List and Engineering Datasheet`](./System%20Specification%20List%20and%20Engineering%20Datasheet%20for%20the%20Al%20Dhafra%20ZLD%20Smart%20Lagoon%20Control%20System.pdf)
* **Unified Source-to-Sink Decks, Proposal, References & Regulatory Proof:**
  * [`UAE_Unified_Source_to_Sink_ZLD_Master_Deck.pdf`](./UAE_Unified_Source_to_Sink_ZLD_Master_Deck.pdf) | [`UAE_Unified_Source_to_Sink_ZLD_Master_Proposal.pdf`](./UAE_Unified_Source_to_Sink_ZLD_Master_Proposal.pdf)
  * [`Al_Dhafra_Lagoon_ZLD_Saltworks_8_Slides.pdf`](./Al_Dhafra_Lagoon_ZLD_Saltworks_8_Slides.pdf) | [`References for Al Dhafra Lagoon & ZLD Saltworks.pdf`](./References%20for%20Al%20Dhafra%20Lagoon%20&%20ZLD%20Saltworks.pdf)
  * [`EAD_TAMM_Partnership_Outreach_Proof.pdf`](./EAD_TAMM_Partnership_Outreach_Proof.pdf)

---

## 1. Hardware Proof (Working Physical Prototype)

> **Scope Note (Physical Prototype vs. Visual ZLD Architecture):** Our working physical hardware prototype demonstrates the **mangrove lagoon subsurface brine extraction and low-tide safety control loop** (sensors, ELEGOO Mega 2560 controller, 16×2 LCD, LED/buzzer alerts, and extraction pump). The **downstream Zero Liquid Discharge (ZLD) brine treatment** (onshore H₂S scrubber, 1.0 ha solar evaporation ponds, and 6-stage CO₂ mineral refinery) is **not built in physical hardware** in this MVP—it is represented through the **3D architectural projection and process flow diagrams** in Section 2.

Our physical benchtop MVP demonstrates the **automated subsurface brine extraction & low-tide safety control loop** using an **ELEGOO Mega 2560 R3**, a simulated acrylic mangrove lagoon basin, a water-level reservoir, a 16×2 LCD telemetry readout, status LEDs, an audible 2000 Hz piezo alarm, and a transistor-driven 3–6V DC extraction pump.

* **Watch Working Model, Design Thinking Steps & 2 Testers (YouTube):**  
  [https://youtu.be/7MmWlu3A1D0](https://youtu.be/7MmWlu3A1D0)
* **Prototype Physical Setup Photo:**  
  ![Prototype Physical Setup](./Prototype%20Physical%20Setup.jpeg)
* **Local Repository Video Files (Backup — GitHub does not stream large `.mp4` files in-browser; click any link below and select "View raw" to download and watch, or watch the combined video on YouTube above):**
  * [`Introduction to Project Presentation (1).mp4`](./Introduction%20to%20Project%20Presentation%20(1).mp4)
  * [`Stage 1__Design Thinking_Emphatise Project Presentation (1).mp4`](./Stage%201__Design%20Thinking_Emphatise%20Project%20Presentation%20(1).mp4)
  * [`Stage 2__Design Thinking_Define Project Presentation.mp4`](./Stage%202__Design%20Thinking_Define%20Project%20Presentation.mp4)
  * [`Stage 3__Design Thinking_Ideate Project Presentation.mp4`](./Stage%203__Design%20Thinking_Ideate%20Project%20Presentation.mp4)
  * [`Stage 4__Design Thinking_Prototype Project Presentation (1).mp4`](./Stage%204__Design%20Thinking_Prototype%20Project%20Presentation%20(1).mp4)
  * [`Stage 5__Design Thinking_Test And Validate Project Presentation (1).mp4`](./Stage%205__Design%20Thinking_Test%20And%20Validate%20Project%20Presentation%20(1).mp4)
  * [`Stage 6__Conclusion Project Presentation (1).mp4`](./Stage%206__Conclusion%20Project%20Presentation%20(1).mp4)
  * [`TESTER 1 - AL DHAFRA LAGOON & ZLD SALTWORKS (1) (1) (2).mp4`](./TESTER%201%20-%20AL%20DHAFRA%20LAGOON%20&%20ZLD%20SALTWORKS%20(1)%20(1)%20(2).mp4)
  * [`TESTER 2 - AL DHAFRA LAGOON & ZLD SALTWORKS (1) (1).mp4`](./TESTER%202%20-%20AL%20DHAFRA%20LAGOON%20&%20ZLD%20SALTWORKS%20(1)%20(1).mp4)
* **Detailed Wiring Schematics, Logic Flowchart & Pinout Guide:** See [`Working Model Setup.pdf`](./Working%20Model%20Setup.pdf) (Pages 1–3) for the full circuit schematic, breadboard pin mapping, and control flowchart.

---

## 2. How It Works (Data Flow, System Architecture & 3D ZLD Projection)
The MVP operates on a **300 ms closed-loop control cycle** (`delay(300)`):

1. **Sensing (Inputs):**
   * **Water Level (`Pin A0`):** Conductive trace water-level sensor reads lagoon/tidal water availability (`0–1023` raw ADC).
   * **Subsurface Bottom Salinity (`Pin A1`):** 10kΩ rotary potentiometer maps `0–1023` raw analog values linearly to `40–95 ppt` marine salinity (`map(rawSalt, 0, 1023, 40, 95)`).
2. **Decision Logic (Hysteresis + Safety Interlock):**
   * **Low-Tide Safety Interlock (`Water Level < 200`):** Overrides salinity and forces the extraction pump **OFF** (`LOW W` on LCD, Red LED **ON**, Buzzer **OFF**) to prevent over-draining the lagoon when Arabian Gulf tidal refill is unavailable.
   * **Hypersaline Alert (`Salinity > 50 ppt` & `Water Level ≥ 200`):** Turns the extraction pump **ON** (`Pin D7` via PN2222 NPN transistor + 1N4007 flyback diode), illuminates the Red LED (`Pin D8`), sounds the 2000 Hz buzzer (`Pin D10`), and displays `HIGH` on the LCD.
   * **Hysteresis Flushing Band (`47–50 ppt` & `Water Level ≥ 200`):** Holds the previous pump state so the pump keeps flushing dense bottom brine until clean Gulf water restores equilibrium, preventing rapid motor flickering.
   * **Healthy Equilibrium (`Salinity ≤ 46 ppt` & `Water Level ≥ 200`):** Shuts the pump and buzzer **OFF**, turns the Green LED **ON** (`Pin D9`), and displays `OK`.
3. **Downstream ZLD Brine Treatment & Unified Source-to-Sink Architecture (Visual Diagrams):**
   * Once extracted from `-1.5 m` beneath the `-0.8 m` mangrove root zone via sealed-top gravel-filtered inverse borewells, anoxic brine is modeled as being routed onshore through an H₂S gas scrubber, 1.0 ha HDPE solar evaporation ponds, and a pressurized CO₂-assisted 6-stage Zero Liquid Discharge (ZLD) refinery so **0 liters** return to the Arabian Gulf:
   ![Unified Source-to-Sink ZLD 3D Architecture](./Unified_Source_to_Sink_ZLD_3D_Architecture.png.jpg)
   ![6-Stage ZLD Refinery Flowchart](./visual%20diagram%20image%20of%20this%206-stage%20refinery%20flowchart.jpg)

---

## 3. Technical Notes: How the Code Works & How to Run It

### Hardware Requirements
* **Board:** ELEGOO Mega 2560 R3 (or Arduino Mega 2560)
* **Libraries:** Built-in Arduino `LiquidCrystal.h` (no third-party installs required)
* **Pin Connections:**
  * `LCD1602 (4-bit)`: RS=`D12`, E=`D11`, D4=`D5`, D5=`D4`, D6=`D3`, D7=`D2`
  * `Sensors`: Water-Level Sensor=`A0`, Salinity Potentiometer=`A1`
  * `Actuators/Indicators`: Pump Transistor Base=`D7`, Red LED=`D8`, Green LED=`D9`, Passive Buzzer=`D10`

### Steps to Run Firmware
1. Open [`firmware/al_dhafra_brine_ctrl.ino`](./firmware/al_dhafra_brine_ctrl.ino) in **Arduino IDE**.
2. Select **Tools > Board > Arduino Mega or Mega 2560** and choose your USB COM port.
3. Click **Upload**. The 16×2 LCD displays `Al Dhafra ZLD / Smart Controller` for 1.5 seconds, then begins live 300 ms telemetry updates.
4. **Test Scenarios:**
   * Lift the `A0` water sensor out of the reservoir (`W < 200`) → LCD shows `LOW W`, Red LED turns ON, pump stays OFF.
   * Submerge `A0` (`W ≥ 200`) and turn the `A1` knob above ~20% (`> 50 ppt`) → LCD shows `HIGH`, buzzer sounds at 2000 Hz, and the pump impeller spins.
   * Dial `A1` back to `47–50 ppt` → Pump stays ON (hysteresis active) until rotated down to `≤ 46 ppt` (`OK`, Green LED ON).

### Steps to Run Interactive Visual Story
* Open the live GitHub Pages deployment at **[https://viratdesai13-droid.github.io/uae-source-to-sink-zld/](https://viratdesai13-droid.github.io/uae-source-to-sink-zld/)** (or open [`index.html`](./index.html) directly in any browser).
* Click **Read Aloud** or **Auto-Play Story** at the top of the page to walk through the 7-scene interactive narrative covering the hypersaline crisis, sub-root extraction, passive tidal refill, and onshore ZLD saltworks.

---

## 4. What Is Novel & Where to See It
1. **Ecological Hysteresis + Low-Tide Interlock ([`firmware/al_dhafra_brine_ctrl.ino`](./firmware/al_dhafra_brine_ctrl.ino), Lines 37–51):** Instead of naive threshold pumping that chatters hardware or drains tidal mudflats during low tide, the controller couples a `>50 ppt ON / ≤46 ppt OFF` hysteresis deadband with a mandatory `MIN_TIDE_LEVEL = 200` cutoff.
2. **Sub-Root Selective Extraction + Unified Source-to-Sink ZLD ([`Unified_Source_to_Sink_ZLD_3D_Architecture.png.jpg`](./Unified_Source_to_Sink_ZLD_3D_Architecture.png.jpg) & [`UAE_Unified_Source_to_Sink_ZLD_Master_Proposal.pdf`](./UAE_Unified_Source_to_Sink_ZLD_Master_Proposal.pdf)):** Targets trapped bottom brine at `-1.5 m` beneath the `-0.8 m` *Avicennia marina* root zone without disturbing seedling mudflats, pairing passive Arabian Gulf tidal flushing with onshore ZLD salt crystallization and CO₂-assisted mineral recovery (0 L marine outfall).

---

## 5. What Is Real vs. Simulated

| Subsystem / Component | Status in Current MVP | Details |
| :--- | :--- | :--- |
| **Microcontroller & Control Firmware** | **LIVE (Real)** | ELEGOO Mega 2560 R3 executing [`firmware/al_dhafra_brine_ctrl.ino`](./firmware/al_dhafra_brine_ctrl.ino) in real time every 300 ms. |
| **Water-Level Detection** | **LIVE (Real)** | Physical conductive trace sensor (`A0`) submerged in the water reservoir tank. |
| **Brine Extraction Pump & Alerts** | **LIVE (Real)** | Physical 3–6V DC pump (`D7` via PN2222 driver), 16×2 LCD, Red/Green LEDs, and 2000 Hz buzzer respond dynamically to sensor inputs. |
| **Interactive Visual Story (`index.html`)** | **LIVE (Deployed Web App)** | Hosted live at [https://viratdesai13-droid.github.io/uae-source-to-sink-zld/](https://viratdesai13-droid.github.io/uae-source-to-sink-zld/) with working browser audio narration (`Read Aloud`) and automated scene playback (`Auto-Play Story`). |
| **Subsurface Bottom Salinity (`40–95 ppt`)** | **SIMULATED (Hardware Input)** | Modeled via a physical 10kΩ rotary potentiometer (`A1`) so judges can smoothly sweep across the full 40–95 ppt hypersaline range during benchtop testing. |
| **Onshore ZLD Refinery & Solar Ponds** | **VISUAL DIAGRAM ONLY (Not in Physical Hardware)** | Downstream H₂S scrubbing, 1.0 ha HDPE solar evaporation ponds (`1,250 t/yr` NaCl), and 6-stage CO₂ brine mineral recovery (`850 L/m³` water + 6 minerals) are not built in physical hardware; they are modeled visually in [`Unified_Source_to_Sink_ZLD_3D_Architecture.png.jpg`](./Unified_Source_to_Sink_ZLD_3D_Architecture.png.jpg), [`visual diagram image of this 6-stage refinery flowchart.jpg`](./visual%20diagram%20image%20of%20this%206-stage%20refinery%20flowchart.jpg), and [`UAE_Unified_Source_to_Sink_ZLD_Master_Deck.pdf`](./UAE_Unified_Source_to_Sink_ZLD_Master_Deck.pdf). |
| **Field Controller Hardware** | **ARCHITECTURAL PROJECTION** | Benchtop MVP runs on an ELEGOO Mega 2560 R3 via USB; full-scale deployment specifies a solar-powered ESP32 telemetry node. |
