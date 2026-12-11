#include <WiFi.h>
#include <PubSubClient.h>
#include "global.h"
#include "mainserver.h"
#include "sensor_level.h"
#include "sensor_avg.h"
#define MQTT_HOST "app.coreiot.io"
//#define MQTT_HOST "invalid.example"
#define MQTT_PORT 1883
#define MQTT_TOKEN "tai03022006"

#define MQTT_TOPIC "v1/devices/me/telemetry"

#define PUBLISH_PERIOD_MS 10000UL
#define BACKOFF_MIN_MS 1000UL
#define BACKOFF_MAX_MS 32000UL

 
// Chờ tín hiệu "Internet sẵn sàng"
void internet_task(void *pvParameters)
{
   WiFiClient wifiClient;
    PubSubClient mqtt(wifiClient);

    mqtt.setServer(MQTT_HOST, MQTT_PORT);
    mqtt.setSocketTimeout(3);

    String clientId = "YoloUNO-" + WiFi.macAddress();

    bool prevTempDanger = false;
    bool prevHumDanger = false;

    while (1)
    {
        Serial.println("[NET] Waiting for WiFi");

        xSemaphoreTake(xBinarySemaphoreInternet,
                       portMAX_DELAY);

        uint32_t backoff = BACKOFF_MIN_MS;
        uint32_t nextRetry = millis();
        uint32_t lastPublish =
            millis() - PUBLISH_PERIOD_MS;

        while (isWifiConnected)
        {
            if (!mqtt.connected())
            {
                if ((int32_t)(millis() - nextRetry) >= 0)
                {
                    if (mqtt.connect(clientId.c_str(),
                                     MQTT_TOKEN, NULL))
                    {
                        Serial.println("[MQTT] Connected");

                        backoff = BACKOFF_MIN_MS;

                        lastPublish =
                            millis() - PUBLISH_PERIOD_MS;
                    }
                    else
                    {
                        Serial.printf(
                            "[MQTT] Failed, rc=%d, retry=%lu ms\n",
                            mqtt.state(),
                            (unsigned long)backoff);

                        nextRetry = millis() + backoff;

                        backoff *= 2;

                        if (backoff > BACKOFF_MAX_MS)
                            backoff = BACKOFF_MAX_MS;
                    }
                }

                vTaskDelay(pdMS_TO_TICKS(100));
                continue;
            }

            mqtt.loop();

            if (!isWifiConnected)
                break;

            if (millis() - lastPublish >=
                PUBLISH_PERIOD_MS)
            {
                lastPublish = millis();

                float t, h;

                if (getAverage(&t, &h))
                {
                    const char *tl = tempLevel(t);
                    const char *hl = humLevel(h);

                    char payload[256];

                    snprintf(payload, sizeof(payload),
                        "{\"temperature\":%.2f,"
                        "\"humidity\":%.2f,"
                        "\"temp_level\":\"%s\","
                        "\"hum_level\":\"%s\"}",
                        t, h, tl, hl);

                    if (mqtt.publish(MQTT_TOPIC, payload))
                    {
                        Serial.printf(
                            "[MQTT] Telemetry: %s\n",
                            payload);
                    }
                    bool tempDanger =
                        strcmp(tl, "danger") == 0;

                    bool humDanger =
                        strcmp(hl, "danger") == 0;

                    if (tempDanger && !prevTempDanger)
                    {
                        if (mqtt.publish(MQTT_TOPIC,
                            "{\"alert\":\"temperature_danger\"}"))
                        {
                            Serial.println(
                                "[ALERT] Temperature danger");

                            prevTempDanger = true;
                        }
                    }

                    if (humDanger && !prevHumDanger)
                    {
                        if (mqtt.publish(MQTT_TOPIC,
                            "{\"alert\":\"humidity_danger\"}"))
                        {
                            Serial.println(
                                "[ALERT] Humidity danger");

                            prevHumDanger = true;
                        }
                    }

                    if (!tempDanger)
                        prevTempDanger = false;

                    if (!humDanger)
                        prevHumDanger = false;
                }
            }

            vTaskDelay(pdMS_TO_TICKS(100));
        }

        mqtt.disconnect();
        wifiClient.stop();

        Serial.println("[MQTT] Disconnected");
    }
}
 
// Tác vụ cảm biến giả lập: dùng tạm cho đến khi tác vụ DHT20 của LAB2 sẵn sàng
void sensor_task(void *pvParameters)
{
      uint32_t sample_id = 0;

    const float test_hum[] = {
        25.0f,
        45.0f,
        65.0f,
        75.0f,
        55.0f
    };

    const int level_count = 5;
    const int samples_per_level = 15;

    while (1)
    {
        int index =
            (sample_id / samples_per_level) % level_count;

        float raw_t = 29.0f;
        float raw_h = test_hum[index];

        addSample(raw_t, raw_h);

        float avg_t;
        float avg_h;

        if (getAverage(&avg_t, &avg_h))
        {
            Serial.printf(
                "RAW: T=%.2f H=%.2f | AVG: T=%.2f H=%.2f\n",
                raw_t, raw_h, avg_t, avg_h
            );
        }

        sample_id++;

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
 
void setup()
{
  Serial.begin(115200);

    xBinarySemaphoreInternet = xSemaphoreCreateBinary();
    xSensorMutex = xSemaphoreCreateMutex();

    configASSERT(xBinarySemaphoreInternet != NULL);
    configASSERT(xSensorMutex != NULL);

    sensorLevelInit();

    xTaskCreate(main_server_task, "server",
                8192, NULL, 2, NULL);

    xTaskCreate(internet_task, "internet",
                4096, NULL, 1, NULL);

    xTaskCreate(sensor_task, "sensor",
                4096, NULL, 1, NULL);
}
 
void loop() { vTaskDelay(pdMS_TO_TICKS(1000)); }   // không có gì để làm
