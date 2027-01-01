# INAV for AT32F403ACGU7 (DIY Flight Controller)

Custom **INAV 10.0.0** flight controller firmware port and hardware configuration designed specifically for the **Artery AT32F403ACGU7** (240 MHz Cortex-M4F, QFN48) development board.

This target unlocks the full peripheral set of the AT32F403A in a clean, zero-conflict layout—featuring **4 hardware UARTs**, **Flexible DMA1 DShot**, **SPI Blackbox Flash**, **MAX7456 Analog OSD**, **WS2812 LED Strip**, **PINIO switching**, and **3-channel Circular DMA ADC**.

---

## Hardware Features

* **MCU:** Artery AT32F403ACGU7 (240 MHz SYSCLK, 120 MHz APB1/APB2, Hardware FPU)
* **IMU (Gyro / Acc):** MPU6500 (via `SPI2`)
* **Barometer & Compass:** BMP180 / BMP280, HMC5883L / QMC5883L (Auto-detected via `I2C1`)
* **Motor Outputs:** 4x PWM / DShot (`DSHOT150`, `DSHOT300`, `DSHOT600`, `STANDARD`, `ONESHOT125`) — Driven by Flexible DMA1 (`TMR3`)
* **Servo Outputs:** 2x Hardware PWM (`TMR4`) for Fixed-Wing or Gimbal control
* **Serial Ports (UART):** 4x Hardware UARTs (`USART1`, `USART2`, `USART3`, `UART7`) + Native USB VCP
* **Receiver Protocols:** Flysky iBUS, ExpressLRS (ELRS / CRSF), SBUS
* **OSD & Blackbox:** MAX7456 Analog OSD and M25P16 / W25Q128 SPI Flash logging (shared `SPI2` bus)
* **ADC:** Battery Voltage (`VBAT`), Current Sensor (`CURRENT`), and Analog Airspeed (`AIRSPEED`) — Continuous Circular DMA
* **Extras:** WS2812 Addressable LED Strip, Active/Passive Buzzer, PINIO switch, Dual Status LEDs

---

## Complete Pinout & Hardware Mapping (QFN48)

### Motor & Servo Outputs

| Output | Pin | Timer Channel | Mode / Notes |
| :--- | :--- | :--- | :--- |
| **Motor 1** | `PA6` | `TMR3_CH1` | Rear Right (CW) — Default |
| **Motor 2** | `PA7` | `TMR3_CH2` | Front Right (CCW) — Default |
| **Motor 3** | `PB0` | `TMR3_CH3` | Rear Left (CCW) — Default |
| **Motor 4** | `PB1` | `TMR3_CH4` | Front Left (CW) — Default |
| **Servo 1** | `PB8` | `TMR4_CH3` | Independent 50 Hz PWM — Default |
| **Servo 2** | `PB9` | `TMR4_CH4` | Independent 50 Hz PWM — Default |

> **Debug Pin Notice:** JTAG and SWD debug interfaces are disabled at boot (`SWJTAG_GMUX_100`) to free `PA13`, `PA14`, `PA15`, `PB3`, and `PB4` for flight controller peripherals. All firmware flashing is performed via the built-in USB DFU Bootloader.

### SPI2 Bus (IMU, Analog OSD & Blackbox Flash)

| Peripheral | Pin | Signal | Description |
| :--- | :--- | :--- | :--- |
| **SPI2 Clock** | `PB13` | `SPI2_SCK` | Shared SPI2 Clock |
| **SPI2 MISO** | `PB14` | `SPI2_MISO` | Shared SPI2 Master In Slave Out |
| **SPI2 MOSI** | `PB15` | `SPI2_MOSI` | Shared SPI2 Master Out Slave In |
| **MPU6500 CS** | `PB12` | `MPU6500_CS` | On-board Gyro/Accelerometer Chip Select |
| **MAX7456 CS** | `PA4` | `OSD_CS` | Analog OSD Chip Select |
| **Blackbox CS** | `PA15` | `FLASH_CS` | External SPI Flash (W25Qxx / M25P16) Chip Select |

### SPI2 Bus (MPU6500 / MPU9250 IMU, Analog OSD & Blackbox Flash)

Both **MPU6500** and **MPU9250** IMU breakout modules use identical SPI pinouts and are fully supported on `SPI2`.

### MPU6500 / MPU9250 Wiring Table

| MPU6500 / MPU9250 Module Pin | AT32F403ACGU7 Pin | Signal | Notes |
| :--- | :--- | :--- | :--- |
| **`VCC`** | **`3.3V`** | Power | **Do NOT connect to 5V** (3.3V logic only) |
| **`GND`** | **`GND`** | Ground | Common Ground |
| **`SCL` / `SCK`** | **`PB13`** | `SPI2_SCK` | SPI Serial Clock |
| **`SDA` / `SDI` / `MOSI`** | **`PB15`** | `SPI2_MOSI` | Master Out Slave In |
| **`AD0` / `SDO` / `MISO`** | **`PB14`** | `SPI2_MISO` | Master In Slave Out |
| **`NCS` / `CS`** | **`PB12`** | `MPU6500_CS` | IMU Chip Select |
| **`INT`** | *(Not Connected)* | — | Not required (INAV reads IMU via polling/scheduler) |

> **Important Wiring Note:** On standard GY-6500 / GY-9250 breakout boards, the SPI pins are often labeled using I2C names (`SCL`, `SDA`, `AD0`). Always wire **`SCL` → `PB13`**, **`SDA` → `PB15`**, and **`AD0` → `PB14`**.

#### Shared SPI2 Peripherals (Optional OSD & Blackbox Flash)

| Peripheral | AT32F403ACGU7 Pin | Signal | Description |
| :--- | :--- | :--- | :--- |
| **MAX7456 Analog OSD CS** | **`PA4`** | `OSD_CS` | Shares `PB13` (SCK), `PB14` (MISO), `PB15` (MOSI) |
| **Blackbox SPI Flash CS** | **`PA15`** | `FLASH_CS` | External W25Qxx / M25P16 Flash (shares `PB13/14/15`) |


### I2C1 Bus (Barometer & Magnetometer)

| Signal | Pin | Bus | Description |
| :--- | :--- | :--- | :--- |
| **I2C1 SCL** | `PB6` | `I2C1` | Barometer & Compass Clock (Default) |
| **I2C1 SDA** | `PB7` | `I2C1` | Barometer & Compass Data (Default) |

### Serial Ports (USB VCP + 4 Hardware UARTs)

| Port | TX Pin | RX Pin | Mode | Recommended Usage |
| :--- | :--- | :--- | :--- | :--- |
| **USB VCP** | `PA12` (D+) | `PA11` (D-) | Native USB | INAV Configurator |
| **UART 1** | `PA9` | `PA10` | Default | GPS Module or MSP / HD OSD (DJI / Walksnail / HDZero) |
| **UART 2** | `PA2` | `PA3` | Default | RC Receiver (Default: Flysky iBUS / ELRS CRSF) |
| **UART 3** | `PB10` | `PB11` | Default | Telemetry / SmartAudio / Tramp VTX Control |
| **UART 7** | `PB4` | `PB3` | Remap (`UART7_GMUX`) | Spare 4th Hardware UART (GPS / Peripherals) |

### Analog Inputs (ADC1 — Circular DMA)

| Function | Pin | ADC Channel | Description |
| :--- | :--- | :--- | :--- |
| **VBAT** | `PA0` | `ADC1_CH0` | Battery voltage via resistive divider (Max 3.3V input) |
| **CURRENT** | `PA1` | `ADC1_CH1` | Current sensor analog output (Max 3.3V input) |
| **AIRSPEED** | `PA5` | `ADC1_CH5` | Analog Pitot airspeed sensor (Max 3.3V input) |

### LEDs, Buzzer & PINIO

| Function | Pin | Notes |
| :--- | :--- | :--- |
| **LED0 (Primary)** | `PC13` | On-board status LED (Active Low) |
| **LED1 (Secondary)** | `PB2` | External GPS/Nav status LED. **Hardware Note:** `PB2` is `BOOT1`; connect LED anode to `PB2` and cathode to `GND` via a 1 kΩ resistor so the pin stays LOW at boot. |
| **BEEPER** | `PA13` | Active/Passive buzzer output (Active Low / Inverted) |
| **WS2812 LED Strip** | `PA8` | `TMR1_CH1` (Driven by Dynamic DMA1 pool) |
| **PINIO 1** | `PA14` | User-switchable GPIO (VTX Power Switch / Camera Switcher) |

---

## Step-by-Step Beginner Setup Guide

> **CRITICAL SAFETY WARNING:** Never mount propellers while configuring the flight controller, testing motors, or setting up transmitter switches on your workbench.

### 1. Entering DFU Mode & Flashing the Firmware

Because JTAG/SWD debug pins are repurposed for flight controller peripherals, all firmware updates are performed over USB using the built-in Artery DFU bootloader.

1. **Disconnect** the battery and USB cable from the flight controller.
2. Press and **hold the `BOOT0` button** on the AT32F403ACGU7 board.
3. While still holding `BOOT0`, **plug the USB cable** into your computer, then release the button after 1 second.
4. *(Driver Installation — If DFU / COM Port is Not Detected)*:
   * Visit the official [Artery Development Tools](https://arterychip.com) page.
   * Select **"USB Tool and Driver"** from the left menu, download and install the **"Virtual serial port PC driver"** (and DFU driver package) on your PC.
   * Alternatively, if INAV Configurator still does not detect the DFU device on Windows, use **Zadig** to install the **WinUSB** driver for `AT32 DFU Mode`.
5. Open **INAV Configurator** and go to the **Firmware Flasher** tab (do not click *Connect* yet).
6. Click **Load Firmware [Local]** at the bottom right and select the compiled `AT32F403ACGU7.hex` (or `.bin`) file.
7. Click **Flash Firmware** and wait for the progress bar to complete. Once finished, the board will automatically reboot into normal USB VCP flight controller mode.

---

### 2. Accelerometer (IMU) Calibration

Before the flight controller can arm or fly in stabilized modes (`ANGLE` / `HORIZON`), the 6-axis accelerometer must be calibrated.

1. Click **Connect** at the top right of INAV Configurator.
2. Go to the **Calibration** tab on the left menu.
3. Place the flight controller flat on a level surface and click **Calibrate Accelerometer** (Step 1). Wait for the green checkmark.
4. Follow the on-screen 6-position diagrams (upside down, nose down, nose up, left side, right side) and click **Calibrate Accelerometer** for each orientation until all 6 positions turn green.
5. Click **Save and Reboot**.

---

### 3. Configuring & Testing Motors (Outputs Tab)

1. Go to the **Outputs** tab in INAV Configurator.
2. Turn **ON** the master switch labeled **"Enable motor and servo output"**.
3. Under **Motor Output Protocol**, select your ESC protocol:
   * **`DSHOT300`** or **`DSHOT600`** for modern digital BLHeli_S / BLHeli_32 / AM32 ESCs.
   * **`STANDARD`** for traditional analog PWM ESCs.
4. Click **Save and Reboot** at the bottom right.
5. **To Test Motors:**
   * Double-check that **all propellers are removed**.
   * Connect your LiPo flight battery to power the ESCs.
   * Re-open the **Outputs** tab and toggle **ON** the safety switch **"I understand the risks, propellers are removed — Enable motor testing"**.
   * Slowly raise the **Master** slider (or individual **Motor 1–4** sliders) to verify that each motor spins smoothly and matches the correct motor number and rotation direction (`CW` / `CCW`).
   * Lower all sliders back to `1000` and turn off the motor test switch before disconnecting the battery.

---

### 4. Receiver Setup & Transmitter ARM Switch (Modes Tab)

#### A. Receiver Verification
1. Connect your RC receiver's signal wire to **`PA3` (`UART2 RX`)** and power it with `5V` (or `3.3V` for ELRS/CRSF).
2. Go to the **Ports** tab and verify that **Serial RX** is enabled on **UART2**.
3. Go to the **Receiver** tab, confirm your protocol (`IBUS` for Flysky or `CRSF` for ExpressLRS), and turn on your transmitter.
4. Move the throttle, roll, pitch, and yaw sticks to verify that the on-screen channel bars move smoothly between `1000` and `2000` (centered at `1500`).

#### B. Setting Up the ARM Switch
In INAV, motors are locked until you flip a dedicated physical switch on your radio transmitter.

1. Go to the **Modes** tab in INAV Configurator.
2. Locate the **ARM** mode box at the top and click **Add Range**.
3. Select the **AUX channel** assigned to your arming switch (e.g., `AUX 1` / Channel 5).
4. Flip the switch on your transmitter to the **Armed** position and drag the yellow range slider so it covers the active yellow tick mark (typically `1700` to `2100`).
5. *(Recommended)* Add ranges for flight modes such as **ANGLE** (self-leveling mode for beginners) on another switch (`AUX 2`) and **BEEPER** on `AUX 3`.
6. Click **Save** at the bottom right.
7. **Final Check:** Return to the **Setup** tab and verify that **Arming Disabled Flags** shows no red warnings (only `CLI` or `RX` when the transmitter is off).
