ESP32‑C3 Mini – DHT11 + RS485 Modbus‑RTU Slave (sensor read on demand)

This repository contains an Arduino sketch for the ESP32‑C3 Mini that:

    Reads a DHT11 temperature/humidity sensor on GPIO 10.

    Exposes the sensor data over RS‑485 using the Modbus‑RTU protocol (function 03 – Read Holding Registers).

    The sensor is sampled only when a Modbus master requests a register, keeping power consumption low and ensuring the values are always fresh at the moment of the query.

    Uses the CMB27/ModbusRTUSlave library (https://github.com/CMB27/ModbusRTUSlave).

Table of Contents

    Hardware

    Wiring Diagram

    Software Dependencies

    Installation

    Usage

    Modbus Request Format

    Example Response

    License

Hardware
Item	Description
Board	ESP32‑C3 Mini (or any ESP32‑C3 dev‑kit)
Sensor	DHT11 temperature & humidity sensor
Transceiver	MAX485 (or compatible) RS‑485 module
Power	5 V via USB or external supply (sensor powered from 3.3 V)
Optional	DE/RE control pin (if your MAX485 needs driver‑enable)
Wiring Diagram

text
ESP32‑C3 Mini                DHT11                MAX485 RS‑485
------------                -----                -------------
GPIO 10  ------------------- DATA (DHT11)       
GPIO 20  ------------------- RO   (receiver input)  
GPIO 21  ------------------- DI   (driver output)  
GPIO 4   (optional) ------- DE/~RE (driver enable, active‑high)  
3.3 V    ------------------- VCC (DHT11)  
GND      ------------------- GND (common)  

If you do not need DE/RE control, leave the DE/RE pin of the MAX485 tied to GND (receiver always enabled) and set RS485_DE to -1 in the sketch.
Software Dependencies
Library	Installation Method
DHT sensor library	Sketch → Include Library → Manage Libraries… → search “DHT sensor library” → install
ModbusRTUSlave (CMB27)	Sketch → Include Library → Manage Libraries… → search “ModbusRTUSlave” → install or download the ZIP from https://github.com/CMB27/ModbusRTUSlave and add via Sketch → Include Library → Add .ZIP Library…
Installation

    Clone or download this repository.

    Open ESP32_C3_DHT11_RS485.ino in the Arduino IDE (or VS Code + PlatformIO).

    Ensure the two libraries above are installed.

    Select Tools → Board → ESP32 Arduino → ESP32C3 Dev Module (or your specific board).

    Choose the correct COM port and click Upload.

Usage

After uploading, open the Serial Monitor (115200 baud) to see debug messages.
The slave will:

    Initialise the DHT11 and RS‑485 (Serial1).

    Wait for Modbus‑RTU requests.

    When a request is detected (modbus.poll() returns true), it reads the DHT11, scales the values (×10) and updates the holding registers:

        Register 0 → temperature × 10 (°C)

        Register 1 → humidity × 10 (%RH)

    The sensor is not read continuously; it is sampled only when the master asks for data.

Modbus Request Format

To obtain both temperature and humidity, send a Read Holding Registers (function 03) query starting at address 0 for two registers.
Request (hexadecimal, RTU mode)

text
01 03 00 00 00 02 C4 0B

Byte	Meaning
01	Slave address (ID = 1, as set in the sketch)
03	Function code – Read Holding Registers
00 00	Starting register address (0x0000)
00 02	Quantity of registers (0x0002)
C4 0B	CRC‑16 (low byte, high byte)
Example Response (if temperature = 23.5 °C, humidity = 45.2 %)

text
01 03 04 00 EB 01 C4 38 3F

Byte	Meaning
01	Slave address
03	Function code
04	Byte count (2 reg × 2 bytes)
00 EB	Register 0 → 0x00EB = 235 → 23.5 °C
01 C4	Register 1 → 0x01C4 = 452 → 45.2 %
38 3F	CRC‑16 of the response

You can use any Modbus‑RTU master (PLC, PC‑based poller, another ESP32, etc.) connected to the RS‑485 bus (RX = GPIO20, TX = GPIO21) to send the request above.
License

This project is licensed under the MIT License – see the LICENSE file for details.

Happy hacking!

References

    Modbus function 03 request/response description and CRC example.

    CMB27/ModbusRTUSlave library documentation and examples.

    ESP32‑C3 UART pins (Serial1 = UART0) – ESP‑IDF reference.

    DHT11 sensor handling on ESP32 – Adafruit DHT library example.

Prepared using Nemotron 3 Super
