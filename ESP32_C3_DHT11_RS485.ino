/*  ESP32‑C3 Mini – DHT11 + RS485 (Modbus‑RTU slave, CMB27/ModbusRTUSlave)
 *  --------------------------------------------------------------------
 *  DHT11   → GPIO 10
 *  RS485   → UART0 (Serial1)  RX = GPIO20, TX = GPIO21
 *  (Optional) DE/RE pin for RS485 direction control – connect to a free GPIO if needed.
 *
 *  The sensor is sampled **only** when modbus.poll() reports that a request
 *  has been processed (i.e. when the master reads a holding register).
 */

#include <Arduino.h>
#include <DHT.h>
#include <ModbusRTUSlave.h>          // https://github.com/CMB27/ModbusRTUSlave   [web:130][web:132]

/* ---------- DHT11 ---------- */
#define DHTPIN    10                 // GPIO where DHT11 data pin is wired
#define DHTTYPE   DHT11
DHT dht(DHTPIN, DHTTYPE);

/* ---------- RS485 (Modbus) ---------- */
#define RS485_RX  20                 // GPIO20 → RS485 RO (receiver)
#define RS485_TX  21                 // GPIO21 → RS485 DI (driver)
// Uncomment and set a pin if your RS485 module needs DE/RE control:
// #define RS485_DE  4                // example GPIO for DE/~RE (high = transmit)

#define MB_SLAVE_ID 1                // Modbus slave address
#define MB_BAUD    9600              // Modbus RTU baud rate

// Holding‑register indexes (function 03)
#define REG_TEMP   0                 // temperature ×10 (°C)
#define REG_HUM    1                 // humidity   ×10 (%RH)
const uint8_t REG_COUNT = 2;         // we use two registers
uint16_t holdingRegs[REG_COUNT];    // storage that the library will read

// Modbus slave object – pass the HardwareSerial port and the DE/RE pin (or -1)
ModbusRTUSlave modbus(Serial1,
#ifdef RS485_DE
                      RS485_DE       // DE/RE control pin
#else
                      -1             // no DE/RE control
#endif
                     );

void setup()
{
  /* ---- Debug / monitoring ---- */
  Serial.begin(115200);
  while (!Serial) { ; }             // wait for Serial Monitor (optional)

  /* ---- DHT11 ---- */
  dht.begin();
  Serial.println(F("DHT11 initialized"));

  /* ---- RS485 / Modbus ---- */
  // Tell the library where our holding‑register array lives
  modbus.configureHoldingRegisters(holdingRegs, REG_COUNT);

  // Initialise the UART that drives the RS485 transceiver
  Serial1.begin(MB_BAUD, SERIAL_8N1, RS485_RX, RS485_TX);

  // Start the Modbus slave (ID, baud)
  modbus.begin(MB_SLAVE_ID, MB_BAUD);

  Serial.println(F("Modbus RTU slave ready – sensor will be read on demand"));
  Serial.print(F("Slave ID: ")); Serial.println(MB_SLAVE_ID);
  Serial.print(F("Baud: ")); Serial.println(MB_BAUD);
}

void loop()
{
  /* ---- Modbus housekeeping ---- */
  // poll() returns true when a request was successfully processed
  if (modbus.poll())
  {
    /* ---- Read DHT11 only when a Modbus request just happened ---- */
    float t = dht.readTemperature();   // °C
    float h = dht.readHumidity();      // %

    if (!isnan(t) && !isnan(h))
    {
      // Scale to one decimal place (×10) so it fits in a 16‑bit unsigned register
      holdingRegs[REG_TEMP] = (uint16_t)(t * 10.0);
      holdingRegs[REG_HUM]  = (uint16_t)(h * 10.0);

      // Optional debug output – shows which register caused the read
      Serial.print(F("Modbus request → T=")); Serial.print(t, 1);
      Serial.print(F("°C  H=")); Serial.print(h, 1);
      Serial.println(F("%"));
    }
    else
    {
      Serial.println(F("DHT read error – keeping previous register values"));
    }
  }

  /* ---- Optional background work can go here ---- */
  yield();                           // allow ESP32 background tasks
  delay(5);                          // tiny idle delay – adjust or remove as needed
}