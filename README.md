# ESP32_DHT11_MODBUS
ESP32‑C3 Mini firmware reading a DHT11 sensor on GPIO10 and exposing temperature and humidity via RS‑485 (Serial1, pins 20/21) as a Modbus‑RTU slave (CMB27/ModbusRTUSlave). Sensor values are sampled only when a Modbus master requests holding registers 0 (temp×10) and 1 (hum×10), providing fresh data with low power consumption.
