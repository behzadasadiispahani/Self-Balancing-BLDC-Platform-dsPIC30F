# Two-Wheeled Self-Balancing BLDC Hub Motor Platform (dsPIC30F4011)

**Development Timeline:** 2014 (Iteration 1) – 2021/2022 (Iteration 2)  
**Project Status:** R&D Hardware & Motor Control Prototype (Bench-Validated)  
**Role:** Embedded Systems, Power Electronics & Mechatronics Engineer  

An experimental **Two-Wheeled Self-Balancing Electric Mobility R&D Platform** built around high-torque 350W brushless DC (BLDC) hub motors and **Microchip dsPIC30F4011** Digital Signal Controllers. This repository documents the mechanical test fixtures, custom power/control PCBs, bare-metal C firmware, and laboratory validation tests.

---

## 📌 System Overview & Evolution

The project evolved across two distinct hardware iterations:
1. **Version1_2014 (2014-2015):** A distributed **3-board architecture** (one central Master Module + two independent 350W BLDC Motor Controllers) mounted on a heavy-duty machined PTFE (Teflon) structural frame.
2. **Version2_2021 (2021–2022):** A consolidated **single-board Dual-Inverter PCB** integrating both 3-phase MOSFET bridges, optocoupler gate isolation, dual MCUs, and peripheral interfaces onto an aluminum scooter chassis.

```text
                                ┌──(UART1 / 0xDA Protocol)──► [Left 350W BLDC Driver (dsPIC30F4011)]  ──► [Left Hub Motor]
[ADXL203 Accelerometer] ──(ADC)─┤ Central Master MCU (MM)
                                └──(UART2 / 0xDA Protocol)──► [Right 350W BLDC Driver (dsPIC30F4011)] ──► [Right Hub Motor]
```
---

## 🔧 1. Mechanical Design & Hub-Motor Retention Fixtures

High-torque BLDC hub motors generate significant reaction torque at the axle, requiring robust anti-rotation mechanical fixturing to prevent axle spin-out and safely contain the heavy wheel assembly during bench testing.

### Assembly Breakdown (`Version1_2014` PTFE Rig):
1. **Steel Torque-Arm Plates (`torque_arm_mount.jpg`):** Two square steel plates were fabricated with four corner mounting holes. A heavy-walled steel bushing featuring a precision **Double-D (flat-sided) bore** was welded to the center of each plate to positively lock the flattened axle shaft of the BLDC hub motor against rotation.
2. **PTFE Vertical Support Pillars (`ptfe_vertical_mount.jpg`):** Each steel torque-arm plate was bolted onto thick, CNC/machined industrial **PTFE (Teflon)** vertical blocks, providing electrical isolation, vibration damping, and high mechanical rigidity.
3. **Full Chassis & Dual-Side Axle Clamping (`ptfe_chassis.jpg`, `rig_motor_mounted.jpg`):** Two opposing PTFE support pillars were mounted onto a thick horizontal PTFE base slab. The hollow motor axle passed through the Double-D steel bushings on both sides—allowing the Hall-effect and 3-phase power cables to exit cleanly through the center of the shaft—while suspending the wheel safely off the bench.

| Steel Double-D Torque Plates | PTFE Vertical Pillar Mount | Assembled PTFE Base Frame | BLDC Hub Wheel Clamped in Rig | Wheel |
| :---: | :---: | :---: | :---: | :---: |
| ![Steel Double-D Torque Plates](https://github.com/behzadasadiispahani/Self-Balancing-BLDC-Platform-dsPIC30F/blob/main/Version1_2014/Hardware/torque_arm_mount.JPG) | ![PTFE Vertical Pillar Mount](https://github.com/behzadasadiispahani/Self-Balancing-BLDC-Platform-dsPIC30F/blob/main/Version1_2014/Hardware/ptfe_vertical_mount.JPG) | ![Assembled PTFE Base Frame](https://github.com/behzadasadiispahani/Self-Balancing-BLDC-Platform-dsPIC30F/blob/main/Version1_2014/Hardware/ptfe_chassis.JPG) | ![BLDC Hub Wheel Clamped in Rig](https://github.com/behzadasadiispahani/Self-Balancing-BLDC-Platform-dsPIC30F/blob/main/Version1_2014/Hardware/rig_motor_mounted.JPG) | ![Wheel](https://github.com/behzadasadiispahani/Self-Balancing-BLDC-Platform-dsPIC30F/blob/main/Version1_2014/Hardware/Wheel.JPG)
---

## 🛠 2. Electronic Hardware Architecture

### Iteration 1: Distributed 3-Board Prototype (`Version1_2014`)
* Three hand-prototyped PCBs based on **Microchip dsPIC30F4011** (16-bit DSC running at `PLLx16`).
* **Master Module (MM):** Mounted at the center of the PTFE base plate, interfacing with an **ADXL203** dual-axis analog accelerometer and dual UART channels (`UART1` & `UART2`).
* **Motor Controllers (MC Left & MC Right):** Dedicated 3-phase inverter boards driving each 350W hub motor independently.

### Iteration 2: Integrated Dual-Inverter Power & Control PCB (Version2_2021)

A redesigned, consolidated PCB integrating the entire system onto a single board (full Altium Designer .SchDoc/.PcbDoc source files and `Driver.pdf` schematic are archived in Version2_2021/Hardware/):
* **Dual 3-Phase Power Stages:** 12 N-channel power MOSFETs (IRFP3710, 100V / 57A; QL1–QL6 for Left Motor, QR1–QR6 for Right Motor) protected by a 30A main blade fuse (F30A).
* **Galvanic Gate Isolation & Bootstrap Drive:** 15 high-speed gate-drive optocouplers (TLP-250) paired with fast Schottky bootstrap diodes (10MQ100N) to isolate the low-voltage logic domain from high-current inverter switching transients.
* **Hall-Effect Current Sensing & Back-EMF Comparators:** Dual ACS712-30A (UCL, UCR) Hall-effect current sensors for real-time phase/bus over-current fault detection (LeftMotorOverCurrent / RightMotorOverCurrent), alongside dual LM339D (OPL, OPR) quad comparators for sensorless Back-EMF zero-crossing detection.
* **Multi-Rail Industrial Power Supply:** High-voltage switching buck regulator (LM2576HVS) generating an isolated ~18.7V (Vopto) gate-driver rail, paired with a low-dropout linear regulator (MIC29302AWU) supplying a clean 5.0V (VCC) logic rail.
* **Control & Peripherals:** Dual dsPIC30F4011 MCUs with dedicated ICSP programming headers, analog joystick inputs (Joy_UD, Joy_LR), I2C OLED display header, battery temperature sensing (BAT_HEAT), brake interrupt (BreakINT), and piezo horn driver.

| Integrated PCB (Top View — Power MOSFETs & Optocouplers) | Integrated PCB (Bottom View — Dual MCUs & Peripherals) | Integrated Altium Designer files (Schematic - PCB) |
| :---: | :---: |
| ![Integrated PCB Top](https://github.com/behzadasadiispahani/Self-Balancing-BLDC-Platform-dsPIC30F/blob/main/Version2_2021/Hardware/Wheelchair-top.png) | ![Integrated PCB Bottom](https://github.com/behzadasadiispahani/Self-Balancing-BLDC-Platform-dsPIC30F/blob/main/Version2_2021/Hardware/Wheelchair-Bottom.png) |

📄 **[View Full Circuit Schematic (Driver.pdf)](https://github.com/behzadasadiispahani/Self-Balancing-BLDC-Platform-dsPIC30F/blob/main/Version2_2021/Hardware/Driver.pdf)**

---

## ⚙️ 3. Bare-Metal Firmware (`C` / MPLAB X)

### Iteration 1: Master Module (`Version1_2014/Firmware/Master_Module/`)
* **Simultaneous ADC Tilt Sensing (`ADXL203.c`):** Configures `ADCON1` for simultaneous 4-channel 10-bit sampling of the **ADXL203** accelerometer, clamping and converting differential voltages (`1.5V – 3.5V` centered at `2.5V`) into real-time inclination angles (`Xdeg`, `Ydeg`).
* **Framed Dual-UART Protocol (`PIC30F4011.c`):** Dispatches commands (`MM_START`, `MM_STOP`, `MM_FOREWARD`, `MM_BACKWARD`, `MM_SPEED_UP`, `MM_SPEED_DOWN`) prefixed with a `0xDA` sync byte over `UART1` (Left) and `UART2` (Right), while handling interrupt-driven `ACK`/`NACK` and hardware fault codes (`MC_OVCU` over-current, `MC_OVVO` over-voltage).
* **Thermal Interface (`SMT16030.c`):** Initial module structure for PWM duty-cycle temperature measurement using the `SMT16030` digital sensor.

### Iteration 1: 350W BLDC Motor Controller (`Version1_2014/Firmware/Motor_Controller/`)
* **3-Phase Complementary MCPWM (`PIC30F4011.c`):** Generates `10 kHz` complementary PWM (`PWMCON1 = 0x00FF`) with hardware dead-time insertion (`DTCON1 = 0x0008`) to prevent inverter shoot-through, alongside step-wise duty-cycle speed regulation (`60% – 100%`).
* **Sensored & Sensorless Commutation (`BLDC350w.c`):**
  * **Hall-Sensored Mode:** Reads 3-phase Hall-effect sensors (`RB6–RB8`) and switches phase outputs via the hardware `OVDCON` override register for 6-step trapezoidal commutation (`CW` and `CCW`).
  * **Sensorless Back-EMF Mode:** Implements a digital **Majority Function Filter** over PWM-synchronized 4-channel ADC samples (`_ADCInterrupt`) to detect Back-EMF zero-crossings and advance commutation sectors without Hall sensors (modeled after Microchip BLDC application notes).

### Iteration 2: Dual-Inverter Motor Firmware (`Version2_2021/Firmware/`)
* **Dual-Axis Joystick & Soft-Ramping Engine:** Reads analog Up/Down (`UD`) and Left/Right (`LR`) joystick channels with a `±15%` center dead-band, applying a 20-step smooth acceleration/deceleration ramp (`_T5Interrupt` 32-bit timer) to `PDC1–PDC3` duty-cycle registers to prevent abrupt torque transients (alongside a direct fixed-duty bench-test mode).
* **Hardware Input-Capture Hall Commutation:** Evolved from Port Change Notification (`_CNInterrupt`) to high-priority hardware **Input Capture (`IC1`, `IC2`, `IC8`)** interrupts on `RB5/RD0/RD1`, automatically handling differential wheel rotation (`CW` for `MOTOR_LEFT`, `CCW` for `MOTOR_RIGHT`) for straight-line motion.
---

## 🔬 4. Laboratory Validation & Roller-Rig Testing

To safely evaluate motor startup, commutation waveforms, and dynamic wheel rotation without risking uncontrolled vehicle movement, two bench-test setups were used. During these video demonstrations, the analog joystick was disconnected and the motors ran in direct fixed-duty drive mode, with wheel speed varied manually by adjusting the bench DC power supply voltage:

1. **Oscilloscope & Power-Stage Verification:** Driven from a bench DC power supply at `27.4V DC` (`~3.85A` no-load) while capturing 6-step trapezoidal phase waveforms and PWM switching edges on a **UNI-T UTD2102CEX** digital storage oscilloscope.
2. **Roller Dynamometer Simulation Rig:** Mounted the dual-wheel scooter assembly onto a custom free-spinning dual-roller test bench (`25.9V – 26.9V DC`, `3.5A – 3.9A`), allowing the wheels to accelerate under simulated road-contact friction while remaining stationary.

### Oscilloscope & Power-Stage Test (`27.4V DC`)

https://github.com/user-attachments/assets/e33badbb-03d3-40cf-a7f3-0f13caa799c1

### Roller Dynamometer Simulation Rig (`26.8V DC`)

https://github.com/user-attachments/assets/c21b60c7-d6c3-4086-aa85-b3707b821a01

### Hall-Sensor Disconnection Fail-Safe Cut-Off Test

https://github.com/user-attachments/assets/fca4b15f-23ae-4fe2-904f-f8e80e1aa0bc

Demonstrating immediate motor power cut-off upon accidental disconnection of the Hall-effect rotor position sensor connector during live rotation on the roller rig.

### Voltage-Controlled Speed Ramp & Roller-Rig Load Test (25.9V–26.0V DC)

https://github.com/user-attachments/assets/c899682f-6e2b-480c-b0c5-803edf564406

Testing smooth wheel acceleration and current draw (2.94A – 3.63A) on a dual-roller simulation bench by varying the DC supply voltage without an external joystick.

---

## ⚠️ Project Scope, Limitations & Engineering Takeaways

To maintain complete technical transparency, it is important to clarify the boundaries of what was achieved in this R&D effort:

* **Not a Finished Passenger Vehicle:** While motor commutation, dual-UART communication, power-stage switching, and open-loop/commanded wheel rotation were successfully demonstrated on the bench and roller rig, full closed-loop gyroscope/accelerometer self-balancing with a human rider was never deployed.
* **Safety & Control Constraints:** During early testing, abrupt torque responses ("uncontrolled shocks") and the absence of redundant safety interlocks posed significant physical hazards for a standing human operator. Recognizing these functional safety risks and the need for deeper control-theory maturity (e.g., LQR/PID state estimation and fault-tolerant fail-safes), the project was responsibly concluded at the bench-top R&D stage.
* **Key Engineering Takeaways:** This project provided critical hands-on experience in 3-phase MOSFET inverter design, optocoupler gate isolation, hardware dead-time management, high-torque mechanical anti-rotation fixturing, oscilloscope-based power debugging, and functional safety risk assessment.
