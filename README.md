Self-Balancing-BLDC-Platform-dsPIC30F/
├── Hardware/
│   ├── Iteration1_PTFE_Rig/
│   │   ├── torque_arm_mount.jpg      # صفحات فولادی و بوش دوپخ (Double-D) جوش‌کاری‌شده
│   │   ├── ptfe_vertical_mount.jpg   # اتصال صفحه فولادی روی پایه تفلون صنعتی
│   │   ├── ptfe_chassis.jpg          # شاسی کامل تفلون با دو پایه عمودی روبه‌رو
│   │   └── rig_motor_mounted.jpg     # مهار شفت توخالی موتور هاب BLDC بین دو پایه تفلون
│   └── Iteration2_Integrated_PCB/
│       ├── Integrated_PCB_Top.png    # رندر سه‌بعدی بُرد یکپارچه (نمای بالا - 12 ماسفت و ایزولاسیون)
│       └── Integrated_PCB_Bottom.png # رندر سه‌بعدی بُرد یکپارچه (نمای پایین - کنترلرها و رابط‌ها)
├── Firmware/
│   ├── Iteration1_Master_Module/     # کدهای برد مرکزی (PIC30F4011.c, PIC30F4011.h, ADXL203.c, ADXL203.h, SMT16030.c, SMT16030.h, def.h)
│   └── Iteration1_Motor_Controller/  # کدهای درایور موتور ۳۵۰ وات (BLDC350w.c, BLDC350w.h, PIC30F4011.c, PIC30F4011.h, def.h)
├── Media/
│   ├── oscilloscope_commutation.mp4  # ویدیوی تست روی اسیلوسکوپ UNI-T و منبع تغذیه 27.4V
│   └── roller_rig_test.mp4           # ویدیوی تست حرکت چرخ روی سازه غلتکی شبیه‌ساز (26.8V)
└── README.md                         # مستندات جامع فنی و مهندسی
# Two-Wheeled Self-Balancing BLDC Hub Motor Platform (dsPIC30F4011)

**Development Timeline:** 2014 (Iteration 1) – 2021/2022 (Iteration 2)  
**Project Status:** R&D Hardware & Motor Control Prototype (Bench-Validated)  
**Role:** Embedded Systems, Power Electronics & Mechatronics Engineer  

An experimental **Two-Wheeled Self-Balancing Electric Mobility R&D Platform** built around high-torque 350W brushless DC (BLDC) hub motors and **Microchip dsPIC30F4011** Digital Signal Controllers. This repository documents the mechanical test fixtures, custom power/control PCBs, bare-metal C firmware, and laboratory validation tests.

---

## 📌 System Overview & Evolution

The project evolved across two distinct hardware iterations:
1. **Iteration 1 (2014):** A distributed **3-board architecture** (one central Master Module + two independent 350W BLDC Motor Controllers) mounted on a heavy-duty machined PTFE (Teflon) structural frame.
2. **Iteration 2 (2021–2022):** A consolidated **single-board Dual-Inverter PCB** integrating both 3-phase MOSFET bridges, optocoupler gate isolation, dual MCUs, and peripheral interfaces onto an aluminum scooter chassis.

```text
                                ┌──(UART1 / 0xDA Protocol)──► [Left 350W BLDC Driver (dsPIC30F4011)]  ──► [Left Hub Motor]
[ADXL203 Accelerometer] ──(ADC)─┤ Central Master MCU (MM)
                                └──(UART2 / 0xDA Protocol)──► [Right 350W BLDC Driver (dsPIC30F4011)] ──► [Right Hub Motor]
```

🔧 1. Mechanical Design & Hub-Motor Retention Fixtures

High-torque BLDC hub motors generate significant reaction torque at the axle, requiring robust anti-rotation mechanical fixturing to prevent axle spin-out and safely contain the heavy wheel assembly during bench testing.

Assembly Breakdown (Iteration 1 PTFE Rig):

1. Steel Torque-Arm Plates (torque_arm_mount.jpg): Two square steel plates were fabricated with four corner mounting holes. A heavy-walled steel bushing featuring a precision Double-D (flat-sided) bore was welded to the center of each plate to positively lock the flattened axle shaft of the BLDC hub motor against rotation.
2. PTFE Vertical Support Pillars (ptfe_vertical_mount.jpg): Each steel torque-arm plate was bolted onto thick, CNC/machined industrial PTFE (Teflon) vertical blocks, providing electrical isolation, vibration damping, and high mechanical rigidity.
3. Full Chassis & Dual-Side Axle Clamping (ptfe_chassis.jpg, rig_motor_mounted.jpg): Two opposing PTFE support pillars were mounted onto a thick horizontal PTFE base slab. The hollow motor axle passed through the Double-D steel bushings on both sides—allowing the Hall-effect and 3-phase power cables to exit cleanly through the center of the shaft—while suspending the wheel safely off the bench.

Steel Double-D Torque Plates	PTFE Vertical Pillar Mount	Assembled PTFE Base Frame	BLDC Hub Wheel Clamped in Rig


🛠 2. Electronic Hardware Architecture


Iteration 1: Distributed 3-Board Prototype (2014)

• Three hand-prototyped PCBs based on Microchip dsPIC30F4011 (16-bit DSC running at PLLx16).
• Master Module (MM): Mounted at the center of the PTFE base plate, interfacing with an ADXL203 dual-axis analog accelerometer and dual UART channels (UART1 & UART2).
• Motor Controllers (MC Left & MC Right): Dedicated 3-phase inverter boards driving each 350W hub motor independently.

Iteration 2: Integrated Dual-Inverter Power & Control PCB (2021–2022)

A redesigned, consolidated PCB integrating the entire system onto a single board:
• Dual 3-Phase Power Stages: 12 power MOSFETs (QL1–QL6 for Left Motor, QR1–QR6 for Right Motor) protected by a 30A main blade fuse (F30A).
• Galvanic Gate Isolation: 15 optocouplers (OC1–OC15) isolating the low-voltage logic domain from high-current inverter switching transients.
• Control & Peripherals: Dual MCUs with dedicated ICSP programming headers, analog joystick inputs (Joy_UD, Joy_LR), I2C OLED display header, battery temperature sensing (BAT_HEAT), brake interrupt (BreakINT), and piezo horn driver.

Integrated PCB (Top View — Power MOSFETs & Optocouplers)	Integrated PCB (Bottom View — Dual MCUs & Peripherals)


⚙️ 3. Bare-Metal Firmware (C / MPLAB X)

(Note: The firmware currently archived in Firmware/ corresponds to Iteration 1 (2014). Firmware files for Iteration 2 are currently being recovered from local archives and will be added once verified.)

Master Module (Firmware/Iteration1_Master_Module/)

• Simultaneous ADC Tilt Sensing (ADXL203.c): Configures ADCON1 for simultaneous 4-channel 10-bit sampling of the ADXL203 accelerometer, clamping and converting differential voltages (1.5V – 3.5V centered at 2.5V) into real-time inclination angles (Xdeg, Ydeg).
• Framed Dual-UART Protocol (PIC30F4011.c): Dispatches commands (MM_START, MM_STOP, MM_FOREWARD, MM_BACKWARD, MM_SPEED_UP, MM_SPEED_DOWN) prefixed with a 0xDA sync byte over UART1 (Left) and UART2 (Right), while handling interrupt-driven ACK/NACK and hardware fault codes (MC_OVCU over-current, MC_OVVO over-voltage).
• Thermal Interface (SMT16030.c): Initial module structure for PWM duty-cycle temperature measurement using the SMT16030 digital sensor.

350W BLDC Motor Controller (Firmware/Iteration1_Motor_Controller/)

• 3-Phase Complementary MCPWM (PIC30F4011.c): Generates 10 kHz complementary PWM (PWMCON1 = 0x00FF) with hardware dead-time insertion (DTCON1 = 0x0008) to prevent inverter shoot-through, alongside step-wise duty-cycle speed regulation (60% – 100%).
• Sensored & Sensorless Commutation (BLDC350w.c):
	• Hall-Sensored Mode: Reads 3-phase Hall-effect sensors (RB6–RB8) and switches phase outputs via the hardware OVDCON override register for 6-step trapezoidal commutation (CW and CCW).
	• Sensorless Back-EMF Mode: Implements a digital Majority Function Filter over PWM-synchronized 4-channel ADC samples (_ADCInterrupt) to detect Back-EMF zero-crossings and advance commutation sectors without Hall sensors (modeled after Microchip BLDC application notes).

🔬 4. Laboratory Validation & Roller-Rig Testing

To safely evaluate motor startup, commutation waveforms, and dynamic wheel rotation without risking uncontrolled vehicle movement, two bench-test setups were used:
1. Oscilloscope & Power-Stage Verification: Driven from a bench DC power supply at 27.4V DC (~3.85A no-load) while capturing 6-step trapezoidal phase waveforms and PWM switching edges on a UNI-T UTD2102CEX digital storage oscilloscope.
2. Roller Dynamometer Simulation Rig: Mounted the dual-wheel scooter assembly onto a custom free-spinning dual-roller test bench (25.9V – 26.9V DC, 3.5A – 3.9A), allowing the wheels to accelerate under simulated road-contact friction while remaining stationary.
(Drag and drop your oscilloscope_commutation.mp4 and roller_rig_test.mp4 files here in the GitHub editor to embed playable videos)

⚠️ Project Scope, Limitations & Engineering Takeaways

To maintain complete technical transparency, it is important to clarify the boundaries of what was achieved in this R&D effort:
• Not a Finished Passenger Vehicle: While motor commutation, dual-UART communication, power-stage switching, and open-loop/commanded wheel rotation were successfully demonstrated on the bench and roller rig, full closed-loop gyroscope/accelerometer self-balancing with a human rider was never deployed.
• Safety & Control Constraints: During early testing, abrupt torque responses ("uncontrolled shocks") and the absence of redundant safety interlocks posed significant physical hazards for a standing human operator. Recognizing these functional safety risks and the need for deeper control-theory maturity (e.g., LQR/PID state estimation and fault-tolerant fail-safes), the project was responsibly concluded at the bench-top R&D stage.
• Key Engineering Takeaways: This project provided critical hands-on experience in 3-phase MOSFET inverter design, optocoupler gate isolation, hardware dead-time management, high-torque mechanical anti-rotation fixturing, oscilloscope-based power debugging, and functional safety risk assessment.



### ۳. متن آماده برای رزومه (CV) و لینکدین (واقع‌بینانه، دقیق و حرفه‌ای)

> **Two-Wheeled Self-Balancing BLDC Hub Motor R&D Platform (dsPIC30F4011)** | *2014 – 2022*
> * Designed and built two hardware iterations of a dual-350W BLDC motor control platform: an initial distributed 3-board system (**dsPIC30F4011** + **ADXL203** accelerometer) mounted on a machined PTFE chassis with welded steel Double-D torque-arm fixtures, and a consolidated 12-MOSFET dual-inverter PCB with optocoupler gate isolation (`OC1–OC15`).
> * Developed bare-metal C firmware utilizing the dsPIC30F **MCPWM** peripheral (`10 kHz` complementary PWM with hardware dead-time and `OVDCON` switching), supporting 6-step Hall-sensored commutation, sensorless Back-EMF majority filtering, and a framed dual-UART command protocol (`0xDA` sync).
> * Validated 3-phase commutation waveforms and wheel acceleration on a **UNI-T digital oscilloscope** and a custom dual-roller simulation bench (`27.4V DC`), concluding the R&D prototype prior to human-riding trials due to functional safety and torque-shock risk assessments.
