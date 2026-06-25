# esp-tb6612-h-bridge-example

A demonstration application for controlling a differential drive robot chassis using the **ESP-IDF v6** framework on the **ESP32-S3**.

This project serves as an integration example for the custom driver component [esp-tb6612-h-bridge](https://github.com/smartsensingme/esp-tb6612-h-bridge), which is integrated as a Git submodule.

---

## 1. Project Structure

The project is organized as a standard ESP-IDF application, linking the core H-Bridge driver library inside the `components` folder:

```
.
├── CMakeLists.txt              # Project build file
├── sdkconfig.defaults          # Default configuration (S3 target)
├── .gitignore                  # Git ignore definitions
├── main/
│   ├── CMakeLists.txt          # Main component build registry
│   └── main.c                  # FreeRTOS differential drive loop task
└── components/
    └── esp-tb6612-h-bridge/    # CUSTOM COMPONENT (Git Submodule)
```

---

## 2. Hardware Setup & Pin Mapping

The example uses standard pin assignments (customizable via `menuconfig` or `sdkconfig`).

### Control Connections (ESP32-S3 to TB6612FNG)
- **PWMA (Left Motor Speed):** `GPIO 4` (LEDC PWM)
- **AIN1 (Left Motor Direction 1):** `GPIO 5` (Digital Output)
- **AIN2 (Left Motor Direction 2):** `GPIO 6` (Digital Output)
- **STBY (Standby - Active High):** `GPIO 7` (Digital Output)
- **BIN1 (Right Motor Direction 1):** `GPIO 15` (Digital Output)
- **BIN2 (Right Motor Direction 2):** `GPIO 16` (Digital Output)
- **PWMB (Right Motor Speed):** `GPIO 17` (LEDC PWM)
- **GND:** `GND` (Shared logic and power ground)

### Driver Output & Power Connections
- **AO1 / AO2:** Left Motor Terminals
- **BO1 / BO2:** Right Motor Terminals
- **VM:** High-current battery power supply ($5\text{ V} - 12\text{ V}$)
- **VCC:** ESP32-S3 `3V3` logic power pin
- **GND:** Common reference Ground (interconnect Battery ground (-) and ESP32-S3 Ground)

---

## 3. Demonstration Routine (FreeRTOS)

Upon boot, the application initializes the motor controller driver and starts an infinite FreeRTOS control task running the following timed test loop:

1. **State 1: Move Forward**
   - Speed: Left = 60.0%, Right = 60.0%
   - Duration: 5.0 seconds
2. **State 2: Spin Right**
   - Speed: Left = 50.0%, Right = -50.0% (pivots on its axis)
   - Duration: 1.5 seconds
3. **State 3: Move Backward**
   - Speed: Left = -60.0%, Right = -60.0%
   - Duration: 5.0 seconds
4. **State 4: Active Brake**
   - Speed: Left = 0.0%, Right = 0.0% (shorts windings to lock wheels)
   - Duration: 2.0 seconds

---

## 4. How to Clone, Build and Flash

### Cloning the Project
Since the driver component is linked as a Git submodule, clone this repository recursively:
```bash
git clone --recursive https://github.com/smartsensingme/esp-tb6612-h-bridge-example.git
cd esp-tb6612-h-bridge-example
```

If you already cloned without submodules, pull the dependencies using:
```bash
git submodule update --init --recursive
```

### Compiling and Flashing
Export the ESP-IDF toolchain variables and build the binary:
```bash
# 1. Export ESP-IDF path
. $IDF_PATH/export.sh

# 2. Set target to ESP32-S3
idf.py set-target esp32s3

# 3. Compile and build the project
idf.py build

# 4. Flash and open serial monitor
idf.py -p <SERIAL_PORT> flash monitor
```
