#include <WiFi.h>
#include <PubSubClient.h>
#include "global.h"
#include "mainserver.h"
#include "sensor_level.h"
#include "sensor_avg.h"
#define MQTT_HOST "app.coreiot.io"
#define MQTT_PORT 1883
#define MQTT_TOKEN "YOUR_ACCESS_TOKEN"

#define MQTT_TOPIC "v1/devices/me/telemetry"

#define PUBLISH_PERIOD_MS 10000UL
#define BACKOFF_MIN_MS 1000UL
#define BACKOFF_MAX_MS 32000UL

 
// Chờ tín hiệu "Internet sẵn sàng"
void internet_task(void *pvParameters)
{
  while (1) {
    // Bị chặn tại đây cho đến khi main_server_task gọi xSemaphoreGive()
    if (xSemaphoreTake(xBinarySemaphoreInternet, portMAX_DELAY) == pdTRUE) {
      Serial.println("[NET] Internet ready");
      // Bài tập 5: kết nối tới CoreIOT và gửi dữ liệu tại đây
    }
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
 
  // 1) Tạo semaphore TRƯỚC khi bất kỳ tác vụ nào sử dụng nó
  xBinarySemaphoreInternet = xSemaphoreCreateBinary();
  xSensorMutex = xSemaphoreCreateMutex();

  configASSERT(xSensorMutex != NULL);
  // 2) Khởi động các tác vụ
  xTaskCreate(main_server_task, "server",   8192, NULL, 2, NULL);
  xTaskCreate(internet_task,    "internet", 4096, NULL, 1, NULL);
  xTaskCreate(sensor_task,      "sensor",   4096, NULL, 1, NULL);
}
 
void loop() { vTaskDelay(pdMS_TO_TICKS(1000)); }   // không có gì để làm
