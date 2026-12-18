# Ultrasonic controller

This example uses a four pin HC-SR04. Put your hand at least 2 cm and less
than 10 cm from the sensor to jump. Holding it there produces one jump.
Move it to 12 cm or farther for a moment to arm the next jump. The game
uses the same jump function as Space, including its midair jump limit.

## PC: Arduino Uno and USB

1. Wire VCC to 5V, GND to GND, TRIG to D9, and ECHO to D10.
2. Open Arduino_Uno_Sensor/Arduino_Uno_Sensor.ino in Arduino IDE and upload
   it to the Uno. Close Serial Monitor if it is open.
3. Connect the Uno to the PC with a data USB cable.
4. Open the game in desktop Chrome or Edge, select Connect USB, and choose
   the Arduino port. Play normally.

## Android phone: ESP32 and Bluetooth

Use a classic ESP32 with Bluetooth LE and an HC-SR04. In Arduino IDE install
the ESP32 board package, select your board, and upload
ESP32_Bluetooth_Sensor/ESP32_Bluetooth_Sensor.ino.

Wire VCC to the board's 5V/VIN supply (when powered by USB), GND to GND,
and TRIG to GPIO 18. Connect ECHO to GPIO 19 through a voltage divider:
ECHO → 1 kΩ resistor → GPIO 19; GPIO 19 → 2 kΩ resistor → GND.
Do not connect the 5V ECHO directly to an ESP32 pin.

Power the ESP32, enable Bluetooth on the phone, open the game in Chrome,
tap Connect Bluetooth, and select Milo Sensor. Allow the browser's Bluetooth
permission. Browser support varies; iPhone Safari does not support Web
Bluetooth. An Uno alone does not provide Bluetooth.

The game still supports touch, Space and Up without a sensor. Close other
programs using the serial port if USB connection fails.

