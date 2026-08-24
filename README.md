# Arduino AC Energy Meter & Power Management System

An Arduino-based **AC Energy Meter and Power Management System** designed and simulated in **Proteus**.

The project uses an **Arduino Uno** and a **16×2 LCD** to monitor and display electrical parameters from two main sections:

* **I/O & Battery Section**
* **Panel Section**

The system also includes battery protection, AC overload detection, AC status control, relay control, and a gradual PWM output mechanism.

---

## Project Overview.

The system continuously reads voltage and current inputs through the Arduino's analog pins, converts the ADC readings into electrical values, calculates panel power and energy, and displays the information on a 16×2 LCD.

The LCD automatically switches between the **I/O & Battery Section** and the **Panel Section** during normal operation.

The project is currently implemented and tested as a **Proteus simulation prototype**.

---

# LCD Display Sections

## 1. I/O & Battery Section

The first LCD page displays the input/output and battery-related parameters:

```text
AC=385V OUT=296V
BV=300V CHA=100A
```

### Parameters

| Display | Meaning           | Unit |
| ------- | ----------------- | ---- |
| `AC`    | AC Input Voltage  | V    |
| `OUT`   | AC Output Voltage | V    |
| `BV`    | Battery Voltage   | V    |
| `CHA`   | Charging Current  | A    |

### AC Input

`AC` represents the measured AC input voltage.

The value is calculated from the analog input connected to **A2**.

### AC Output

`OUT` represents the measured AC output voltage.

The value is calculated from the analog input connected to **A5**.

### Battery Voltage

`BV` represents the measured battery voltage.

The battery voltage is read from **A3**.

### Charging Current

`CHA` represents the charging current.

The charging-current input is connected to **A4**.

---

# 2. Panel Section

The second LCD page is dedicated to the **solar panel/PV section**.

It displays:

```text
PV=15.2V PI=2.0A
PW=3030W PE=0.02
```

### Panel Parameters

| Display | Meaning       | Unit                 |
| ------- | ------------- | -------------------- |
| `PV`    | Panel Voltage | V                    |
| `PI`    | Panel Current | A                    |
| `PW`    | Panel Power   | W                    |
| `PE`    | Panel Energy  | Project energy value |

### PV

`PV` represents the **Panel Voltage**.

The panel voltage is measured through analog pin **A0**.

### PI

`PI` represents the **Panel Current**.

The panel current is measured through analog pin **A1**.

### PW

`PW` represents the **Panel Power**.

It is calculated using:

```text
PW = PV × PI
```

In the Arduino code:

```cpp
float pp = pv * pi;
```

### PE

`PE` represents the **accumulated Panel Energy**.

The energy value is updated approximately once every second using the calculated panel power and elapsed time.

The code keeps `PE` displayed with **two decimal places**.

---

# LCD Page Switching

During normal operation, the LCD automatically switches between the two sections.

```text
I/O & Battery Section
        ↓
     4 seconds
        ↓
Panel Section
        ↓
     4 seconds
        ↓
I/O & Battery Section
```

The switching interval is defined as:

```cpp
const unsigned long lcdPageInterval = 4000;
```

Therefore, each normal LCD page remains visible for approximately **4 seconds**.

---

# Startup Display

When the Arduino starts, the LCD initially displays the I.VOLT branding:

```text
     I.VOLT
 MPPT TECHNOLOGY
```

The startup screen remains visible for approximately **5 seconds**.

This is implemented using:

```cpp
delay(5000);
```

---

# Protection Displays

The LCD can also enter special protection states.

## Low Battery

When the battery voltage falls to **40V or below**, the system enters low-battery protection.

The LCD displays:

```text
 LOW BATTERY
   BV=XXV
```

The low-battery output on **D2** is activated.

---

## Overload

The AC output overload limit is:

```cpp
#define AC_OUT_LIMIT 300.0
```

When:

```text
AC Output > 300V
```

the system enters overload protection.

The LCD displays:

```text
   OVERLOAD
   OUT=XXX V
```

The overload output on **D4** is activated.

---

# Arduino Pin Configuration

## Analog Input Pins

| Arduino Pin | Function                  |
| ----------- | ------------------------- |
| A0          | Panel Voltage (`PV`)      |
| A1          | Panel Current (`PI`)      |
| A2          | AC Input Voltage (`AC`)   |
| A3          | Battery Voltage (`BV`)    |
| A4          | Charging Current (`CHA`)  |
| A5          | AC Output Voltage (`OUT`) |

---

## Digital Output Pins

| Arduino Pin | Function               |
| ----------- | ---------------------- |
| D2          | Low Battery            |
| D3          | AC Status              |
| D4          | Overload               |
| D5          | PWM Output             |
| D6          | Battery Voltage Port 2 |
| D7          | Battery Voltage Port 1 |

---

# 16×2 LCD Connection

The project uses a **standard parallel 16×2 LCD**, not an I2C LCD.

The Arduino code initializes the LCD using:

```cpp
LiquidCrystal lcd(13, 12, 11, 10, 9, 8);
```

### LCD Pin Mapping

| LCD Signal | Arduino Pin |
| ---------- | ----------- |
| RS         | D13         |
| E          | D12         |
| D4         | D11         |
| D5         | D10         |
| D6         | D9          |
| D7         | D8          |

LCD initialization:

```cpp
lcd.begin(16, 2);
```

---

# Voltage & Current Calibration

The project currently uses the following calibration values:

```cpp
float acScale = 100.0;
float batteryScale = 60.0;
float currentSensitivity = 0.025;
```

## AC Voltage

The AC input and output voltage calculations use:

```text
Voltage = ADC / 1023 × 5 × acScale
```

with:

```text
acScale = 100.0
```

---

## Battery Voltage

The battery voltage is calculated using:

```text
Battery Voltage = ADC / 1023 × 5 × batteryScale
```

with:

```text
batteryScale = 60.0
```

---

## Charging Current

The charging-current measurement uses a **2.5V reference point**.

When the measured signal is close to 2.5V, the charging current is treated as zero.

Otherwise:

```text
Charging Current =
(Voltage - 2.5) / currentSensitivity
```

Negative charging-current values are prevented by the code.

---

## Panel Current

Panel current is calculated from the A1 analog input using the configured current sensitivity.

Negative panel-current values are also prevented.

---

# Panel Power Calculation

The panel power is calculated from panel voltage and panel current:

```text
PW = PV × PI
```

For example:

```text
PV = 15.2V
PI = 2.0A

PW = 15.2 × 2.0
   = 30.4W
```

The calculated result is displayed in the **Panel Section** as:

```text
PW=30.4W
```

---

# Panel Energy Calculation

The project maintains an accumulated energy value called `PE`.

The energy calculation is based on the calculated panel power and elapsed time.

The update interval is:

```cpp
const unsigned long peInterval = 1000;
```

Therefore, the energy calculation is updated approximately every **1 second**.

The LCD displays `PE` with two decimal places:

```text
PE=0.02
```

---

# Battery Management

The project contains two battery-related output ports.

## Battery Port 1

Battery Port 1 is controlled using hysteresis:

```text
Battery ≥ 56V → ON
Battery ≤ 46V → OFF
```

Arduino pin:

```text
D7
```

---

## Battery Port 2

Battery Port 2 uses:

```text
Battery ≥ 60V → ON
Battery ≤ 57V → OFF
```

Arduino pin:

```text
D6
```

Using separate ON and OFF thresholds helps prevent rapid switching around a single voltage value.

---

# Low Battery Protection

Low-battery protection is activated when:

```text
Battery Voltage ≤ 40V
```

Arduino pin:

```text
D2
```

When low battery is detected:

* Low Battery output is turned ON.
* Overload output is turned OFF.
* The LCD displays the Low Battery screen.

---

# AC Overload Protection

The AC output limit is configured as:

```cpp
#define AC_OUT_LIMIT 300.0
```

When:

```text
AC Output > 300V
```

the system:

* Activates the overload output.
* Turns OFF the low-battery output.
* Displays the overload screen.

Arduino pin:

```text
D4
```

---

# AC Status Control

The AC status output is controlled according to the AC input voltage.

The current logic is:

```text
AC Input > 50V  → LOW
AC Input ≤ 50V  → HIGH
```

Arduino pin:

```text
D3
```

---

# PWM Battery Control

The PWM output is connected to:

```text
Arduino D5
```

The PWM system starts when:

```text
Battery Voltage > 44V
```

Instead of immediately applying maximum PWM, the value increases gradually.

Current settings:

```cpp
const int pwmStep = 5;
const unsigned long pwmInterval = 50;
```

The PWM value increases from:

```text
0 → 255
```

When the maximum value is reached, the PWM process stops increasing.

---

## Battery Disconnection

When the measured battery voltage falls below:

```text
5V
```

the PWM output is immediately reset:

```text
PWM = 0
```

This prevents the PWM output from remaining active when the battery is considered disconnected.

---

# Value Formatting

The LCD formatting removes unnecessary `.0` values from most displayed parameters.

For example:

```text
300.0V
```

is displayed as:

```text
300V
```

while values that require decimal precision remain displayed with their decimal values.

The `PE` energy value is intentionally displayed with **two decimal places**.

---

# Proteus Simulation

The project includes a complete Proteus simulation containing the Arduino, LCD, simulated inputs, LEDs, relays, and control circuitry.

### Proteus Project

```text
AC Energy Meter Circuit 16 x 2.pdsprj
```

The simulation can be used to test:

* AC input voltage
* AC output voltage
* Battery voltage
* Charging current
* Panel voltage
* Panel current
* Panel power
* Panel energy
* Low-battery protection
* Overload protection
* Battery control outputs
* PWM output
* LCD display behavior

---

# Project Images

## I.VOLT MPPT Technology Startup

![I.VOLT MPPT Technology](AC_Energy_Meter_Code%20Intro%20I%20VOLT%20MPPT%20Technology.png)

---

## I/O & Battery Section

This display represents the **I/O & Battery Section** of the project.

![I/O and Battery Section](AC_Energy_Meter_Code%20I_O%20battery%20Display%20Section.png)

The display contains:

```text
AC   → AC Input
OUT  → AC Output
BV   → Battery Voltage
CHA  → Charging Current
```

---

## Panel Section

This display represents the **Panel Section** of the project.

![Panel Section](AC_Energy_Meter_Code%20Panle%20Display%20Section.png)

The display contains:

```text
PV → Panel Voltage
PI → Panel Current
PW → Panel Power
PE → Panel Energy
```

---

# Project Structure

```text
Arduino-LCD-Energy-Meter/
│
├── AC_Energy_Meter_Code.ino
│
├── AC Energy Meter Circuit 16 x 2.pdsprj
│
├── AC_Energy_Meter_Code Intro I VOLT MPPT Technology.png
│
├── AC_Energy_Meter_Code I_O battery Display Section.png
│
└── AC_Energy_Meter_Code Panle Display Section.png
```

---

# Software Requirements

* Arduino IDE
* Arduino Uno board support
* Proteus Design Suite
* Standard Arduino `LiquidCrystal` library

The `LiquidCrystal` library is used for controlling the 16×2 parallel LCD.

---

# How to Run

## Arduino

1. Open `AC_Energy_Meter_Code.ino` in Arduino IDE.
2. Select **Arduino Uno** as the board.
3. Select the correct COM port.
4. Compile the program.
5. Upload the program to the Arduino.

## Proteus

1. Open:

```text
AC Energy Meter Circuit 16 x 2.pdsprj
```

2. Load the compiled Arduino program into the Arduino simulation if required.
3. Start the Proteus simulation.
4. Adjust the simulated input controls.
5. Observe the LCD and protection outputs.

---

# Applications

This project can serve as a prototype for:

* Solar power monitoring
* UPS monitoring
* Inverter systems
* Battery monitoring
* Energy monitoring
* Power electronics projects
* Embedded systems
* Arduino-based electrical measurement
* MPPT system monitoring prototypes

---

# Future Improvements

Possible improvements include:

* Real voltage sensors instead of simulated potentiometers
* Real current sensors
* I2C LCD version
* SD-card data logging
* Real-time clock integration
* Wi-Fi monitoring
* Bluetooth monitoring
* Web-based dashboard
* Mobile application
* EEPROM-based energy storage
* Configurable protection thresholds
* Improved sensor calibration
* Real-time graphical energy monitoring

---

# Author

**Affan Khan**

Developer | Electronics & Embedded Systems Enthusiast

This project was developed as an Arduino and Proteus-based prototype for monitoring AC, battery, and solar-panel parameters with integrated protection and control features.

---

# License

This project is intended for educational, experimental, and personal learning purposes.

If you use or modify this project, giving credit to the original author is appreciated.
