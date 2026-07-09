# 🧪 Temperature-Controlled Chemical Reactor

## 📌 Project Description

The Temperature-Controlled Chemical Reactor is an Arduino UNO based embedded automation system designed to monitor and control the temperature of a simulated chemical reactor.

Temperature is one of the most important parameters in chemical processes. Excessively low or high temperatures can affect reaction efficiency, product quality, and system safety.

This project uses a TMP36 Temperature Sensor to continuously monitor the reactor temperature. Based on the measured temperature, the Arduino automatically controls:

- 🔥 Simulated Heater
- 🌬️ Cooling Fan
- ⚙️ Emergency Safety Valve
- 🟢 Normal Operation Indicator
- 🟡 High-Temperature Warning Indicator

The system automatically responds to changing temperature conditions, demonstrating the basic concept of industrial process control and reactor safety automation.

---

# 🚀 Features

- Real-Time Reactor Temperature Monitoring
- Automatic Heater Control
- Automatic Cooling Fan Control
- Emergency Safety Valve Operation
- Low, Normal, High & Critical Temperature Detection
- Visual Status Indication
- Real-Time Serial Monitor Output
- Automatic Emergency Shutdown Logic
- Industrial Process Control Simulation

---

# 🛠️ Components Used

- Arduino UNO
- TMP36 Temperature Sensor
- DC Motor
- NPN Transistor
- 1kΩ Resistor
- Protection Diode
- Servo Motor
- Red LED
- Green LED
- Yellow LED
- 3 × 220Ω Resistors
- Breadboard
- Jumper Wires

---

# 🔌 Circuit Connections

## 🌡️ TMP36 Temperature Sensor

Keep the flat side of the TMP36 facing you.

| TMP36 Pin | Arduino Connection |
|---|---|
| Left Pin | 5V |
| Middle Pin | A0 |
| Right Pin | GND |

The TMP36 continuously measures the simulated chemical reactor temperature.

---

## 🔥 Heater Indicator LED

The Red LED represents the reactor heating system.

| Connection | Arduino |
|---|---|
| Anode (+) | D3 |
| Cathode (-) | 220Ω Resistor → GND |

When the reactor temperature is too low, the Red LED turns ON to represent the heater being activated.

---

## 🟢 Normal Operation LED

| Connection | Arduino |
|---|---|
| Anode (+) | D4 |
| Cathode (-) | 220Ω Resistor → GND |

The Green LED indicates that the reactor is operating within the normal temperature range.

---

## 🟡 High-Temperature Warning LED

| Connection | Arduino |
|---|---|
| Anode (+) | D5 |
| Cathode (-) | 220Ω Resistor → GND |

The Yellow LED indicates a high or critical reactor temperature.

---

## 🌬️ Cooling Fan

The DC motor represents the reactor cooling fan.

The motor is controlled using an NPN transistor because it should not be connected directly to an Arduino digital pin.

### Connections

| Component | Connection |
|---|---|
| Arduino D6 | 1kΩ Resistor → Transistor Base |
| Transistor Emitter | GND |
| Transistor Collector | Motor Negative (-) |
| Motor Positive (+) | 5V |

---

## ⚡ Protection Diode

The protection diode is connected across the DC motor.

```text
Diode Striped End → Motor Positive (+)
Diode Other End   → Motor Negative (-)
```

The diode protects the circuit from reverse voltage spikes generated when the motor stops.

---

## ⚙️ Emergency Safety Valve Servo

| Servo Wire | Arduino Connection |
|---|---|
| Red, Power | 5V |
| Brown/Black, GND | GND |
| Orange/Yellow, Signal | D9 |

### Servo Positions

```text
0°  → Safety Valve CLOSED
90° → Safety Valve OPEN
```

The safety valve automatically opens when the reactor reaches a critical temperature.

---

# 📌 Arduino Pin Summary

| Arduino Pin | Component |
|---|---|
| A0 | TMP36 Temperature Sensor |
| D3 | Heater Indicator LED |
| D4 | Normal Operation LED |
| D5 | High-Temperature Warning LED |
| D6 | Cooling Fan Control |
| D9 | Emergency Safety Valve Servo |

---

# ⚙️ Working Principle

The TMP36 continuously measures the temperature of the simulated chemical reactor.

The Arduino processes the temperature reading and automatically controls the heater, cooling fan, status indicators, and emergency safety valve.

The system operates in four different temperature conditions:

```text
LOW TEMPERATURE
       ↓
NORMAL OPERATION
       ↓
HIGH TEMPERATURE
       ↓
CRITICAL TEMPERATURE
```

Each condition activates different control actions.

---

# 🔥 Condition 1: Low Temperature

## Temperature Range

```text
Below 25°C
```

## System Actions

- Heater ON
- Red LED ON
- Green LED OFF
- Yellow LED OFF
- Cooling Fan OFF
- Safety Valve CLOSED

### Serial Monitor Output

```text
Reactor Temperature : 20.0 C
Reactor Status      : LOW TEMPERATURE
Heater              : ON
Cooling Fan         : OFF
Safety Valve        : CLOSED
```

The system activates the heater to increase the reactor temperature.

---

# 🟢 Condition 2: Normal Operation

## Temperature Range

```text
25°C to 40°C
```

## System Actions

- Heater OFF
- Green LED ON
- Yellow LED OFF
- Cooling Fan OFF
- Safety Valve CLOSED

### Serial Monitor Output

```text
Reactor Temperature : 32