# EE4053 - Embedded System Design: RC Car V1

[![MCU](https://img.shields.io/badge/MCU-STM32F103C8T6%20(72MHz)-blue.svg)](https://www.st.com/)
[![RTOS](https://img.shields.io/badge/Vehicle%20OS-FreeRTOS-green.svg)](https://www.freertos.org/)
[![Driver](https://img.shields.io/badge/Vehicle%20Drivers-Bare--Metal%20Register%20Level-red.svg)]()
[![Wireless](https://img.shields.io/badge/Bluetooth-HC--05%20(Master)%20%E2%86%94%20HC--06%20(Slave)-blueviolet.svg)]()

Hardware and embedded system design project for a wireless remote-controlled mobile robot (**RC Car V1**) developed for the **Embedded System Design (EE4053)** course at Ho Chi Minh City University of Technology (HCMUT), featuring bidirectional Bluetooth SPP communication between an **HC-05 (Master)** on the **KY-023 single-joystick handheld Remote Control unit** (STM32 HAL) and an **HC-06 (Slave)** on the **STM32 vehicle controller** (Bare-Metal Register-Level Drivers + FreeRTOS) using a **custom framed binary protocol with Byte Stuffing and CRC-16**.

---

## 📋 Table of Contents
- [🎥 Demo Videos](#-demo-videos)
- [1. Hardware, PCB & Schematic Showcase](#-1-hardware-pcb--schematic-showcase)
- [2. Key Hardware Features & BOM](#-2-key-hardware-features--bom)
- [3. System Architecture & Pinout](#-3-system-architecture--pinout)
  - [3.1 Handheld Controller (HC-05 Master Transmitter)](#31-handheld-controller-hc-05-master-transmitter)
  - [3.2 RC Car V1 / Vehicle (HC-06 Slave Receiver)](#32-rc-car-v1--vehicle-hc-06-slave-receiver)
  - [3.3 Complete Peripheral & GPIO Mapping](#33-complete-peripheral--gpio-mapping)
- [4. Custom Communication Protocol (`uart_proto` & `crc16`)](#-4-custom-communication-protocol-uart_proto--crc16)
  - [4.1 Frame Layout, Special Control Bytes & Byte Stuffing](#41-frame-layout-special-control-bytes--byte-stuffing)
  - [4.2 Command & DMA Telemetry Payloads](#42-command--dma-telemetry-payloads)
  - [4.3 Verified On-Wire Hex Frame Examples](#43-verified-on-wire-hex-frame-examples)
- [5. Firmware Implementation Details](#-5-firmware-implementation-details)
  - [5.1 Controller Firmware (STM32 HAL)](#51-controller-firmware-stm32-hal)
  - [5.2 Vehicle Firmware (Bare-Metal Drivers + FreeRTOS)](#52-vehicle-firmware-bare-metal-drivers--freertos)
  - [5.3 Fault Tolerance & Watchdog Supervision](#53-fault-tolerance--watchdog-supervision)
- [6. Repository Structure](#-6-repository-structure)
- [7. Build & Operation Guide](#-7-build--operation-guide)
- [8. Team Members](#-8-team-members)

---

## 🎥 Demo Videos

Experimental demonstrations of the **RC Car V1** operating via both the custom STM32 handheld joystick controller and a smartphone Bluetooth interface:

### 1. Handheld Remote Control (`STM32 + KY-023 Joystick + HC-05 Master`)
Closed-loop velocity and differential steering control paired wirelessly with **HC-06 (Slave)** on the vehicle:

https://github.com/user-attachments/assets/244cbbd2-7bce-4d46-b330-862fe1fedf6d

### 2. Smartphone Bluetooth Control (`Bluetooth SPP Terminal`)
Wireless framed UART command transmission (`VTUN`, `PTUN`, `STOP`) and real-time response testing:

https://github.com/user-attachments/assets/5a2b9b13-ca18-4d88-8ca4-fb83357576a7

---

## 📸 1. Hardware, PCB & Schematic Showcase

The vehicle controller board (**RC Car V1**) is designed as a **2-Layer PCB** integrating a central **40-pin STM32F103C8T6** socket, optocoupler isolation stage, dual H-bridge MOSFET motor driver circuitry, and peripheral expansion headers.

### 1.1 Fabricated 2-Layer PCB (`Top` & `Bottom` Views)

| Fabricated PCB Top View (`pcb_top`) | Fabricated PCB Bottom View (`pcb_bottom`) |
| :---: | :---: |
| <img src="Media/pcb_top.jpg" width="420" alt="Fabricated PCB Top View"> | <img src="Media/pcb_bottom.jpg" width="420" alt="Fabricated PCB Bottom View"> |

### 1.2 Circuit Schematic & 2D PCB Routing Layout

| Complete Circuit Schematic (`schematic_v1`) | 2D PCB Routing Layout (`pcb_v1`) |
| :---: | :---: |
| <img src="Media/schematic_v1.png" width="420" alt="Schematic Diagram V1"> | <img src="Media/pcb_v1.jpg" width="420" alt="PCB Layout V1"> |

---

## ⚙️ 2. Key Hardware Features & BOM

Based on the **RC CAR V1** PCB layout and Bill of Materials (BOM), the system includes the following core functional blocks:

- **Central Microcontroller (`U3`):** Standard **40-pin ($2 \times 20$)** DIP header socket compatible with the **STM32F103C8T6 (Blue Pill)** development board (ARM Cortex-M3 @ 72 MHz, `STM32F103C8TX_FLASH`), providing hardware quadrature encoder timers, multi-channel PWM, and DMA-assisted communication.
- **Motor Driver Power Stage (Dual Complementary H-Bridge):**
  - Utilizes **8 power MOSFETs** (`Q1` – `Q8`, TO-220 package)—combining **4× IRF9540N** P-Channel MOSFETs (`Q1`, `Q4`, `Q5`, `Q8`) and **4× IRF540N** N-Channel MOSFETs (`Q2`, `Q3`, `Q6`, `Q7`)—configured into two independent H-bridges for bidirectional DC motor control and PWM speed regulation.
  - Integrates **4 Optocouplers** (`EL817` — `U1`, `U2`, `U4`, `U5`), **8 Schottky freewheeling diodes** (`1N5819` — `D1` – `D7`, `D9`), and gate biasing/current-limiting resistors (`R1` – `R18`) to electrically isolate the 3.3V STM32 logic domain from the 12V high-current motor power stage, suppressing back-EMF/EMI noise and protecting the microcontroller.
- **Power Supply & Protection:**
  - Equipped with a resettable PTC overcurrent protection fuse (`F1`), Schottky protection diode (`D8` — `SS24`, SMA), **LM7805** 5V linear voltage regulator (`U6`, TO-220), and **10 bulk/decoupling capacitors** (`C1` – `C10`: `100µF`, `2.2µF`, `1µF`, and `100nF`) to deliver clean, stable 5V and 3.3V logic rails.
- **Connectors & Peripheral Expansion:**
  - **Power & Motor Screw Terminals (5.0mm pitch):** Dedicated 2-pin terminals for **+12V** motor power input (`J1`), regulator power input (`J7`), **+5V** auxiliary power output (`J2`), and **Motor 1 & Motor 2** power outputs (`J6`, `J8`).
  - **Signal & Encoder Screw Terminals (5.0mm pitch):** Four 2-pin terminals (`J3`, `J9`, `J10`, `J11`) for quadrature encoder inputs (`EN1A/EN1B`, `EN2A/EN2B`) and auxiliary PWM/GPIO signals.
  - **Peripheral Interfaces (`J4` & `J5`):** Dedicated **4-pin screw terminal** (`J4`, **2.54mm pitch**) for the **LCD1602 (I2C)** display, alongside a **12-pin header** (`J5`, **2.54mm pitch**) breaking out **UART** (`HC-06` Slave Bluetooth module), GPIO, and power rails.
- **Mechanical Mounting:** Features 4 grounded corner mounting holes (`H1` – `H4`) for secure attachment to the robot chassis.

---

## 🛠️ 3. System Architecture & Pinout

```text
+-----------------------------------------+        Bluetooth SPP        +---------------------------------------------+
|   HANDHELD CONTROLLER (HC-05 MASTER)    |       (9600 bps, 8N1)       |       RC CAR V1 / UGV (HC-06 SLAVE)         |
|           [STM32F103C8T6 HAL]           |                             |     [STM32F103C8T6 Bare-Metal + FreeRTOS]   |
|                                         |                             |                                             |
|  [KY-023 Joystick]                      |                             |  [HC-06 Slave (J5)] ─> (USART3 PB10/11 DMA) |
|   ├─ VRx (PA1) ──> ADC1_IN1             |                             |        │                                    |
|   ├─ VRy (PA2) ──> ADC1_IN2             |                             |        ▼                                    |
|   └─ SW  (PA0) ──> GPIO Input Pull-Up   |                             |  [TIM2 PWM (PA0..PA3)] ─> Opto + H-Bridges  |
|        │                                |                             |  [TIM4 Enc (PB6, PB7)] <─ Motor 1 (EN1A/B)  |
|        ▼                                |                             |  [TIM1 Enc (PA8, PA9)] <─ Motor 2 (EN2A/B)  |
| (USART1 PA9/PA10) ──> [HC-05 Master] ~~|~~~~~~~~~~~~~~~~~~~~~~~~~~~~>|  [I2C1 Remap (PB8, PB9)] ─> LCD1602 (J4)   |
+-----------------------------------------+                             +---------------------------------------------+
```

### 3.1 Handheld Controller (HC-05 Master Transmitter)
- **Wireless Module:** **HC-05 Bluetooth Module configured in Master Mode (`AT+ROLE=1`, `AT+CMODE=0`)**, automatically initiating connection and binding to the vehicle's HC-06 Slave MAC address (`AT+BIND=<HC06_MAC>`).
- **Clock Configuration:** External 8 MHz HSE crystal multiplied by PLL $\times 9 \rightarrow \text{SYSCLK} = 72\text{ MHz}$, $\text{APB1} = 36\text{ MHz}$, $\text{ADC} = 12\text{ MHz}$ (`DIV6`).
- **KY-023 Joystick Interface:**
  - `PA1` (`ADC_CHANNEL_1`): Horizontal axis (`joyX`) for angular steering.
  - `PA2` (`ADC_CHANNEL_2`): Vertical axis (`joyY`) for linear forward/reverse motion.
  - `PA0` (`GPIO_PIN_0`, `GPIO_PULLUP`): Integrated tactile switch (`SW`) with $50\text{ ms}$ debounce to toggle `controlEnabled`.
- **Telemetry / Debug:** SWV ITM (`ITM_SendChar`) streams `joyX,joyY,joyButton,controlEnabled` every $100\text{ ms}$.

### 3.2 RC Car V1 / Vehicle (HC-06 Slave Receiver)
- **Wireless Module:** **HC-06 Bluetooth Module (Dedicated Slave Mode)** mounted on header `J5`, interfacing with `USART3` (`PB10` TX, `PB11` RX with Pull-Up) at `9600 bps` backed by **DMA1 Circular Ring Buffer** and **IDLE Line Interrupt**.
- **Clock Configuration:** Bare-metal `systemClock_config_72MHz()` configuring Flash 2 Wait States + Prefetch Buffer, HSE $\times 9 = 72\text{ MHz}$, `APB1 = 36 MHz`, `APB2 = 72 MHz`.
- **Motor Drive & Encoders:**
  - `TIM2` PWM (`1 kHz`, `PSC = 719`, `ARR = 99`): 4 channels (`PA0`–`PA3`) driving forward/reverse PWM through `EL817` optocouplers and dual MOSFET H-bridges (`J6`, `J8`).
  - `TIM4` (`PB6`, `PB7`) & `TIM1` (`PA8`, `PA9`): Hardware Quadrature Encoder mode (`ARR = 0xFFFF`) connected to `EN1A/EN1B` and `EN2A/EN2B`.
- **I2C1 Bus (`AFIO_MAPR_I2C1_REMAP` $\rightarrow$ `PB8` SCL, `PB9` SDA, 100 kHz Standard Mode):**
  - **LCD1602 I2C (`lcd1602_i2c.c` on `J4`):** 4-bit PCF8574 expander mode displaying live encoder counts (`E1`, `E2`) and wheel speeds (`V1`, `V2` in $\text{cm/s}$).

### 3.3 Complete Peripheral & GPIO Mapping

| Node | Peripheral / Signal | STM32F103 Pins | Function & Register / HAL Configuration |
| :--- | :--- | :--- | :--- |
| **Controller** | `ADC1_IN1` / `ADC1_IN2` | `PA1` / `PA2` | 12-bit Right-Aligned, `239.5` cycles, 1 dummy + 8x average |
| **Controller** | `JOY_SW` | `PA0` | `GPIO_MODE_INPUT`, `GPIO_PULLUP` ($50\text{ ms}$ debounce) |
| **Controller** | `USART1_TX / RX` | `PA9` / `PA10` | `9600 bps, 8N1` $\rightarrow$ **HC-05 Bluetooth (Master)** |
| **RC Car V1** | `TIM2 (PWM)` | `PA0`, `PA1`, `PA2`, `PA3` | Dual H-Bridge PWM Control (`CH1`–`CH4`, `1 kHz`, AF Push-Pull 50 MHz) |
| **RC Car V1** | `TIM1 (Encoder)` | `PA8`, `PA9` | Motor 2 Quadrature Encoder Input (`EN2A`, `EN2B`, Input Floating) |
| **RC Car V1** | `TIM4 (Encoder)` | `PB6`, `PB7` | Motor 1 Quadrature Encoder Input (`EN1A`, `EN1B`, Input Floating) |
| **RC Car V1** | `I2C1 (Remapped)` | `PB8` (SCL), `PB9` (SDA) | **LCD1602 I2C Display** (`J4`, AF Open-Drain 2 MHz) |
| **RC Car V1** | `USART3 (DMA)` | `PB10` (TX), `PB11` (RX) | **HC-06 Bluetooth (Slave)** (`J5`, Car HC-06 $\leftrightarrow$ Remote HC-05) |
| **RC Car V1** | `GPIO` | `PC13` | Onboard Status LED (GP Output Push-Pull 2 MHz) |

---

## 📡 4. Custom Communication Protocol (`uart_proto` & `crc16`)

### 4.1 Frame Layout, Special Control Bytes & Byte Stuffing
Both the controller and vehicle link `uart_proto.c` / `uart_proto.h` and `crc16.c` to guarantee deterministic packet framing and integrity over the HC-05 $\leftrightarrow$ HC-06 Bluetooth SPP link (`PROTO_MAX_PAYLOAD = 200` bytes, `PROTO_BUFF_SIZE = 406` bytes):

- **Special Control Bytes (`uart_proto.h`):**

| Constant Macro | Hex Value | ASCII / Role | Description |
| :--- | :---: | :---: | :--- |
| `PROTO_START_BYTE` | `0x02` | `STX` | Marks the start of a new frame. |
| `PROTO_ESC_BYTE` | `0x7E` | `~` (`ESC`) | Escape byte preceding any stuffed data/CRC byte (`byte ^ 0x20`). |
| `PROTO_END_BYTE` | `0x03` | `ETX` | Marks the end of a frame. |

- **Frame Encoding (`UART_frame_data`) & Validation (`UART_get_data`):**
  1. **Raw Packet Construction:** `[LEN (1B)] + [ASCII PAYLOAD (LEN B)]`
  2. **CRC-16 Calculation (`crc16_buff`):** Computes a 16-bit CCITT CRC (`0x1021` polynomial lookup table) over `[LEN + PAYLOAD]` and appends `[CRC_H]` and `[CRC_L]`.
  3. **Byte Stuffing (`ESC` XOR `0x20`):** Any byte inside `[LEN + PAYLOAD + CRC16]` matching `0x02` (`STX`), `0x03` (`ETX`), or `0x7E` (`ESC`) is replaced by the 2-byte sequence `0x7E` followed by `byte ^ 0x20` (`0x22`, `0x23`, or `0x5E`).
  4. **Decoder Status (`check_frame`):** Returns `right (2)` on valid frame extraction, or diagnostic error codes `false_lenght_data (-4)`, `buffer_small (-3)`, `false_CRC (-2)`, and `no_valid (-1)`.
  5. **On-Wire Frame Format:**
     ```text
     +------------+---------------------------------------------------+------------+
     | STX (0x02) |  ByteStuffed( LEN | ASCII_PAYLOAD | CRC_H | CRC_L ) | ETX (0x03) |
     +------------+---------------------------------------------------+------------+
     ```

### 4.2 Command & DMA Telemetry Payloads
Every **$80\text{ ms}$ ($12.5\text{ Hz}$)**, the controller transmits a framed ASCII command string:

| Mode / State | Transmitted Payload Format | Vehicle Action (`UART_Task` $\rightarrow$ `Motor_Task`) |
| :--- | :--- | :--- |
| **Armed (`controlEnabled == 1`)** | `VTUN <sp1> 0.00 0.00 0.00 <sp2> 0.00 0.00 0.00` | Sets velocity setpoints `fset_point1`, `fset_point2` ($\pm 40.0$) and runs `motor_set_velocity()` PID. |
| **Disarmed (`controlEnabled == 0`)** | `STOP 0.00 0.00 0.00 0.00 0.00 0.00 0.00 0.00` | Zeroes setpoints, calls `pid_reset()`, and forces all `TIM2` PWM channels (`CH1`–`CH4`) to `0`. |
| **Position Control** | `PTUN <sp1> <kp1> <ki1> <kd1> <sp2> <kp2> <ki2> <kd2>` | Executes `motor_set_position()` PID and updates PID gains if non-zero. |
| **Live PID Tuning** | `SPID 0.00 <kp1> <ki1> <kd1> 0.00 <kp2> <ki2> <kd2>` | Updates `tpid_ctrl1` and `tpid_ctrl2` parameters on the fly via `pid_tunning_set()`. |
| **System Reset** | `RSET` | Resets `odom_x = 0`, `odom_y = 0`, `TIM1->CNT = 0`, `TIM4->CNT = 0`, and PID states. |

- **Differential Mixing on Controller:**
  $$\text{linear} = -\text{normalize}(\text{joyY}, \text{centerY}), \quad \text{angular} = -\text{normalize}(\text{joyX}, \text{centerX})$$
  $$\text{sp}_1 = \text{clamp}\big((\text{linear} + \text{angular}) \times 40.0,\; -40.0,\; 40.0\big)$$
  $$\text{sp}_2 = \text{clamp}\big((\text{linear} - \text{angular}) \times 40.0,\; -40.0,\; 40.0\big)$$
- **DMA Telemetry (`serial_write_com_DMA_Odom`):** Every $40\text{ ms}$ ($25\text{ Hz}$), if `DMA1_Channel2->CNDTR == 0`, the vehicle encodes and transmits framed odometry and wheel velocity telemetry over `USART3` TX DMA using `UART_frame_data()`.

### 4.3 Verified On-Wire Hex Frame Examples
Captured directly from the STM32CubeIDE `test_tx_frame[406]` memory watch buffer:

- **Velocity Control (`VTUN = 40.0` on both wheels):**
  - ASCII Payload (`LEN = 0x1A` = 26 bytes): `VTUN 40.0 0 0 0 40.0 0 0 0`
  - CRC-16: `0x7964`
  - Hex Frame:
    ```text
    02 1A 56 54 55 4E 20 34 30 2E 30 20 30 20 30 20 30 20 34 30 2E 30 20 30 20 30 20 30 79 64 03
    ```
- **Forward Position Control (`PTUN = 60.0` on both wheels):**
  - ASCII Payload (`LEN = 0x1A` = 26 bytes): `PTUN 60.0 0 0 0 60.0 0 0 0`
  - CRC-16: `0xC506`
  - Hex Frame:
    ```text
    02 1A 50 54 55 4E 20 36 30 2E 30 20 30 20 30 20 30 20 36 30 2E 30 20 30 20 30 20 30 C5 06 03
    ```
- **Reverse Position Control (`PTUN = -40.0` on both wheels):**
  - ASCII Payload (`LEN = 0x1C` = 28 bytes): `PTUN -40.0 0 0 0 -40.0 0 0 0`
  - CRC-16: `0xD0AD`
  - Hex Frame:
    ```text
    02 1C 50 54 55 4E 20 2D 34 30 2E 30 20 30 20 30 20 30 20 2D 34 30 2E 30 20 30 20 30 20 30 D0 AD 03
    ```

---

## 💻 5. Firmware Implementation Details

The embedded firmware is built on **STM32CubeIDE** (`STM32F103C8TX_FLASH`) using bare-metal register-level drivers combined with **FreeRTOS**:

### 5.1 Controller Firmware (STM32 HAL)
- **Auto-Calibrating Joystick (`calibrateJoystickCenter`):** Samples 16 readings per axis at boot to cancel mechanical spring bias.
- **Anti-Ghosting ADC Sampling (`ReadADC`):** After switching `ADC1` between `PA1` and `PA2`, the first conversion is discarded to discharge the internal sampling capacitor, followed by an 8-sample average (`sum >> 3`).
- **Deadzone & Span Normalization:** Deflections within `ADC_DEADZONE` ($350$) return `0.0f`; active deflections are linearly scaled across `ADC_EFFECTIVE_SPAN - ADC_DEADZONE` ($1450 - 350 = 1100$) so the KY-023 joystick cleanly reaches full scale (`1.0f`).

### 5.2 Vehicle Firmware (Bare-Metal Drivers + FreeRTOS)

| Task / ISR | Priority | Period / Trigger | Core Responsibilities |
| :--- | :--- | :--- | :--- |
| `USART3_IRQHandler` | NVIC `6` | `USART_SR_IDLE` | Clears IDLE flag (`SR` then `DR` read) and unblocks `UART_Task` with zero-copy `vTaskNotifyGiveFromISR()`. |
| `Motor_Task` (`vTaskMotor`) | `3` (High) | $10\text{ ms}$ ($100\text{ Hz}$) | Executes closed-loop velocity/position **PID controllers**, reads hardware quadrature encoders (`TIM4`/`TIM1`), computes 2D dead-reckoning **Odometry** $(x, y)$, drives `TIM2` PWM, and dispatches DMA telemetry every $40\text{ ms}$. |
| `UART_Task` (`vTaskUART`) | `2` (Med) | Event-Driven (`ulTaskNotifyTake`) | Handles framed serial command & telemetry packets (with CRC-16 & byte stuffing via `UART_get_data`) using **USART3 DMA Circular RX** and **IDLE Line Interrupts**, sending parsed `CommandMsg_t` to `xCmdQueue`. |
| `LCD_Task` (`vTaskDisplay`) | `1` (Low) | $150\text{ ms}$ ($6.7\text{ Hz}$) | Displays real-time encoder counts (`E1:%5u E2:%5u`) and wheel speeds (`V1:%+4d V2:%+4d` in $\text{cm/s}$) on a mutex-protected (`xI2CMutex`) **LCD1602 I2C** screen. |

### 5.3 Fault Tolerance & Watchdog Supervision
- **Task-Aware Independent Watchdog (`IWDG`):** Initialized with a **$6000\text{ ms}$ timeout**. Inside `vApplicationIdleHook()`, `IWDG->KR = 0xAAAA` is executed **only** when both `flag_uart_alive` and `flag_motor_alive` have completed a cycle, resetting the MCU automatically if either critical task deadlocks.
- **I2C Bus Recovery (`I2C1_clearBus`):** If `i2c_flag_timeOut` is triggered on `PB8`/`PB9`, the firmware generates 9 clock pulses to release any hung I2C slave and re-initializes `I2C1`.
- **Debug Traps:** `vApplicationStackOverflowHook()` and `HardFault_Handler()` disable interrupts and trap the CPU for immediate call-stack inspection via ST-Link.

---

## 📁 6. Repository Structure

```text
EE4053-Embedded-System-Design/
├── Docs/                                  # references
├── Firmware/                              # STM32F103C8T6 FreeRTOS & bare-metal driver source code
│   ├── Remote_Control_FW/                 # STM32Cube HAL project for Handheld Joystick (HC-05 Master)
│   │   ├── Core/
│   │   │   ├── Inc/                       # main.h, stm32f1xx_hal_conf.h, stm32f1xx_it.h
│   │   │   ├── protocols/                 # Custom serial framing & CRC-16:
│   │   │   │   ├── Inc/                   #   - crc16.h, uart_proto.h
│   │   │   │   └── Src/                   #   - crc16.c, uart_proto.c
│   │   │   ├── Src/                       # main.c, stm32f1xx_hal_msp.c, stm32f1xx_it.c,
│   │   │   │                              # syscalls.c, sysmem.c, system_stm32f1xx.c
│   │   │   └── Startup/                   # startup_stm32f103c8tx.s
│   │   ├── Drivers/                       # STM32F1xx HAL & CMSIS drivers
│   │   ├── EE4053_RemoteControl.ioc       # STM32CubeMX hardware configuration
│   │   └── STM32F103C8TX_FLASH.ld         # Linker script
│   ├── Car_FW/
│   │   └── app/                           # STM32CubeIDE Bare-Metal + FreeRTOS project (HC-06 Slave)
│   │       ├── controllers/               # Closed-loop PID controller (pid.c / pid.h)
│   │       ├── devices/                   # External hardware drivers:
│   │       │   └── Inc/ & Src/            #   - motor.c, lcd1602_i2c.c
│   │       ├── drivers/                   # Custom STM32F103xx register-level drivers:
│   │       │   └── Inc/ & Src/            #   - rcc, gpio, timer, i2c, usart, iwdg drivers
│   │       ├── FreeRTOS/                  # FreeRTOS kernel & heap management
│   │       ├── protocols/                 # Custom serial framing & CRC-16:
│   │       │   └── Inc/ & Src/            #   - crc16.c, uart_proto.c, serial.c
│   │       ├── Inc/ & Src/                # Application entry (main.c, FreeRTOS tasks & hooks)
│   │       ├── Startup/                   # startup_stm32f103c8tx.s
│   │       └── STM32F103C8TX_FLASH.ld     # Linker script
│   └── Simulator/                         # Interactive HTML5/SVG/JS system & RTOS visualizers
│       ├── EE4053_System_Simulator.html                 # 5-tab interactive system architecture & C-code explorer
│       ├── EE4053_FreeRTOS_Scheduler_Visualizer.html    # 30 ms Gantt chart visualizer for FreeRTOS preemptive scheduling
│       └── EE4053_StateMachine_Visualizer.html          # Hierarchical Finite State Machine (HSM/FSM) diagram tool
├── Hardware/                              # Schematic, PCB Layout, and BOM files
├── Media/                                 # Fabricated PCB photos (top/bottom), 2D PCB layout, and circuit schematic
├── LICENSE                                # MIT License
└── README.md                              # Project documentation
```

---

## 🚀 7. Build & Operation Guide

1. **HC-05 (Master) $\leftrightarrow$ HC-06 (Slave) Pairing:**
  - **Vehicle HC-06 (Slave):** Operates in default Slave mode (`9600 bps, 8N1`, PIN `1234`). Note its Bluetooth MAC address (e.g., `98D3:31:FD1234`).
  - **Controller HC-05 (Master):** Enter AT command mode and configure `AT+ROLE=1` (Master), `AT+CMODE=0` (Connect to bound address), `AT+PSWD="1234"`, `AT+UART=9600,0,0`, and `AT+BIND=98D3,31,FD1234`.
2. **Build & Flash:**
  - Open `Firmware/Remote_Control_FW` in **STM32CubeIDE**, build, and flash to the Controller STM32F103C8T6.
  - Open `Firmware/Car_FW/app` in **STM32CubeIDE**, build, and flash to the Vehicle STM32F103C8T6.
3. **Operating Sequence:**
  - Power on the controller without touching the joystick thumbstick so `calibrateJoystickCenter()` records the exact resting center.
  - Once the HC-05 (Master) automatically pairs with the HC-06 (Slave) on the car, press the joystick button (`PA0`) to arm (`controlEnabled = 1`) and drive. Press `PA0` again at any time to broadcast `STOP` frames and halt all motors.
4. **Interactive System & RTOS Simulators:**
  - Open any `.html` file inside `Firmware/Simulator/` directly in a modern web browser (Chrome/Edge) to inspect the interactive FSM transitions, FreeRTOS 30 ms Gantt scheduling, and control loop signal flows.

---

## 👥 8. Team Members

**Course:** EE4053 – Embedded System Design (Thiết kế Hệ thống Nhúng)  
**Institution:** Ho Chi Minh City University of Technology (HCMUT – VNU-HCM)

| No. | Member Name | Role | Key Responsibilities |
| :---: | :--- | :--- | :--- |
| 1 | **Nguyen Minh Quan** | **Project Lead · Firmware Lead · Hardware** | System architecture, STM32 FreeRTOS firmware, PID & HC-05/HC-06 communication protocol, hardware integration |
| 2 | **Nguyen Minh Kha** | **Hardware Lead** | Schematic design, 2-layer PCB layout (`RC CAR V1`), H-bridge & optocoupler isolation, BOM & assembly |
| 3 | **Tran Trung Minh Tien** | **Firmware (Remote Control)** | Remote Control firmware development, control input processing, HC-05 (Master) wireless link with HC-06 (Slave) |