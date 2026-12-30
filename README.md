# Q Air -- IoT-Based Smart Environmental Monitoring and Gas Detection System

Q Air is an IoT-based environmental monitoring prototype built with a
**NodeMCU ESP8266**. It monitors temperature and humidity using a DHT11
sensor, reads the analog output of an MQ-135 gas sensor, displays
readings on an OLED screen, and sends sensor data to the Blynk IoT
dashboard over Wi-Fi.

## Features

-   Temperature and humidity monitoring using DHT11
-   Gas/air-quality sensing using MQ-135
-   Live readings on a 0.96-inch OLED display (SSD1306, I2C)
-   Wi-Fi connectivity through NodeMCU ESP8266
-   Remote sensor monitoring through the Blynk IoT app
-   Visual status indication using green and red LEDs
-   Audible alert using a buzzer when the configured threshold is
    exceeded

## Hardware Components

  Component                       Purpose
  ------------------------------- -----------------------------------------------------
  NodeMCU ESP8266                 Main controller and Wi-Fi connectivity
  DHT11                           Temperature and humidity measurement
  MQ-135                          Analog gas-sensor output for air-quality indication
  0.96-inch OLED (SSD1306, I2C)   Displays sensor readings
  Green LED                       Normal-status indication
  Red LED                         Alert-status indication
  Buzzer                          Audible alert
  220 Ω resistors (for LEDs)      Current limiting
  Breadboard and jumper wires     Circuit assembly

## Software and Libraries

-   Arduino IDE
-   ESP8266 board package (ESP8266 by ESP8266 Community)
-   Blynk library
-   Adafruit GFX Library
-   Adafruit SSD1306 Library
-   DHT sensor library
-   Adafruit Unified Sensor library (dependency)
-   `ESP8266WiFi` and `Wire` (provided by the ESP8266 board core)

## Circuit and Pin Connections

The following pin mapping is the working-diagram draft used for this
project. **Check it against your actual assembled circuit and source
code before treating it as a definitive wiring reference.**

  Component      Component pin              NodeMCU pin
  -------------- -------------------------- ------------------------------------
  DHT11          VCC                        3V3\*
  DHT11          DATA                       D5
  DHT11          GND                        GND
  MQ-135         VCC                        Verify module supply requirement\*
  MQ-135         AOUT                       A0\*
  MQ-135         GND                        GND
  OLED SSD1306   VCC                        3V3\*
  OLED SSD1306   GND                        GND
  OLED SSD1306   SCL                        D1 (GPIO5)
  OLED SSD1306   SDA                        D2 (GPIO4)
  Green LED      Anode via 220 Ω resistor   D6
  Red LED        Anode via 220 Ω resistor   D7
  LEDs           Cathodes                   GND
  Buzzer         Positive                   D0
  Buzzer         Negative                   GND

\* **Electrical safety:** Confirm the voltage requirements of your exact
MQ-135 module and OLED/DHT modules. Do not assume that a 3.3 V supply is
suitable for every MQ-135 module. The ESP8266 ADC input has a limited
voltage range; ensure the MQ-135 analog output never exceeds the safe A0
input range for your particular NodeMCU board. Use a suitable voltage
divider or conditioning circuit if required. Check the buzzer's current
requirement; use a transistor driver if the buzzer draws more current
than a GPIO can safely provide.

## System Working

1.  The DHT11 provides temperature and humidity readings to the NodeMCU.
2.  The MQ-135 provides an analog sensor reading through the NodeMCU A0
    input.
3.  The NodeMCU processes the sensor readings.
4.  The OLED displays the readings locally.
5.  The NodeMCU sends the available readings to the Blynk dashboard over
    Wi-Fi.
6.  The configured threshold logic controls the green LED for normal
    status, and the red LED and buzzer for alert status.

## Circuit Diagram

Add the final, verified circuit image to this repository (for example,
in an `images` folder) and update the image path below:

``` markdown
![Q Air circuit diagram](images/Q_Air_Circuit_Diagram.png)
```

## Setup

1.  Install Arduino IDE.

2.  Add the ESP8266 Boards Manager URL:

    `https://arduino.esp8266.com/stable/package_esp8266com_index.json`

3.  Open **Tools → Board → Boards Manager**, search for `esp8266`, and
    install **esp8266 by ESP8266 Community**.

4.  Select **NodeMCU 1.0 (ESP-12E Module)** under the ESP8266 board
    options.

5.  Install the libraries listed in the Software and Libraries section.

6.  Open the project sketch.

7.  Enter your Wi-Fi credentials and Blynk device/template credentials
    in the appropriate locations in the sketch. **Do not commit real
    credentials or authentication tokens to GitHub.**

8.  Connect the hardware, select the correct COM port, and upload the
    sketch.

9.  Open the Serial Monitor and Blynk dashboard to check connectivity
    and readings.

## Repository Structure

A suggested repository layout:

``` text
Q-Air/
├── images/
│   └── Q_Air_Circuit_Diagram.png
├── code/
│   └── Q_Air.ino
└── README.md
```

## Limitations and Notes

-   MQ-135 raw analog readings are not automatically accurate gas
    concentrations in ppm. Reliable concentration estimates require
    appropriate sensor conditioning, calibration, and a validated
    conversion method.
-   The MQ-135 is a broad-response gas sensor; it should not be
    presented as a precise detector for a single gas without suitable
    calibration and validation.
-   This is an academic prototype and is not a certified air-quality or
    life-safety device.
-   Verify all wiring and voltage levels against the actual modules and
    board before powering the circuit.

## Future Improvements

-   Calibrate the MQ-135 and document the measurement method.
-   Add data logging and historical charts.
-   Improve alert thresholds and status reporting.
-   Add a particulate-matter sensor for PM2.5/PM10 monitoring.

## Project

**Name:** Q Air\
**Project type:** IoT-based environmental monitoring prototype\
**Controller:** NodeMCU ESP8266
