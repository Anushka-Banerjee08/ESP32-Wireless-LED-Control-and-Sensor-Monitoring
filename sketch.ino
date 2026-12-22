#define BLYNK_TEMPLATE_ID "TMPL3OHj1Ci3P"
#define BLYNK_TEMPLATE_NAME "Wireless LED and Sensor Monitoring"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32_SSL.h>
#include <DHTesp.h>

#define LED_PIN 18
#define DHT_PIN 27

DHTesp dht;
BlynkTimer timer;

char ssid[] = "Wokwi-GUEST";
char pass[] = "";

// Control LED from Blynk
BLYNK_WRITE(V0)
{
  int value = param.asInt();

  digitalWrite(LED_PIN, value);

  if (value == 1)
  {
    Serial.println("LED ON");
  }
  else
  {
    Serial.println("LED OFF");
  }
}

// Restore LED state when connected
BLYNK_CONNECTED()
{
  Blynk.syncVirtual(V0);
}

// Read and send sensor data
void sendSensorData()
{
  TempAndHumidity data = dht.getTempAndHumidity();

  if (isnan(data.temperature) || isnan(data.humidity))
  {
    Serial.println("Failed to read DHT22");
    return;
  }

  Blynk.virtualWrite(V1, data.temperature);
  Blynk.virtualWrite(V2, data.humidity);

  Serial.print("Temperature: ");
  Serial.print(data.temperature);
  Serial.println(" °C");

  Serial.print("Humidity: ");
  Serial.print(data.humidity);
  Serial.println(" %");

  Serial.println("--------------------");
}

void setup()
{
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  dht.setup(DHT_PIN, DHTesp::DHT22);

  Serial.println("Connecting to Blynk...");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("Connected to Blynk!");

  timer.setInterval(5000L, sendSensorData);
}

void loop()
{
  Blynk.run();
  timer.run();
}