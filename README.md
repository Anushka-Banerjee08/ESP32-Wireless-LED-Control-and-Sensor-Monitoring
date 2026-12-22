# ESP32 wireless LED control and sensor monitoring

The Blynk web dashboard controls a red LED in Wokwi and displays temperature and relative humidity from a simulated DHT22. The ESP32 sends readings every five seconds over Wi-Fi.

## Wiring

| Component | ESP32 connection |
| --- | --- |
| LED anode | GPIO 18 through a 220 Ω resistor |
| LED cathode | GND |
| DHT22 VCC | 3V3 |
| DHT22 SDA | GPIO 27 |
| DHT22 NC | Leave unconnected |
| DHT22 GND | GND |

## Run the simulation

1. Create an ESP32 Wi-Fi template in Blynk. Configure the three virtual pins below and add the corresponding web dashboard widgets.
2. Create a device from the template. In a private working copy of `sketch.ino`, set the template ID, template name and device auth token. Keep the token out of public files and screenshots.
3. Open the ESP32 circuit in Wokwi with `diagram.json` and `sketch.ino`. Include Blynk and DHT sensor library for ESPx in `libraries.txt`. Use `Wokwi-GUEST` with an empty password.
4. Start the simulation. Once Blynk shows the device online, toggle the switch and observe the external LED. Click the DHT22 to change its readings, then compare the gauges with the Serial Monitor at 115200 baud.

| Pin | Web widget | Data type | Range |
| --- | --- | --- | --- |
| V0 | LED switch | Integer | 0 off, 1 on |
| V1 | Temperature gauge | Double | −40 to 80 °C |
| V2 | Humidity gauge | Double | 0 to 100% |

## Observed results

| Switch | External LED | Temperature | Relative humidity |
| --- | --- | --- | --- |
| On | Lit | −7.5 °C | 89% |
| Off | Unlit | 39.2 °C | 48% |

The OFF test showed matching readings in the Serial Monitor and on the dashboard. The switch controls the LED independently of the sensor values.
