#include<sensor_avg.h>

static float tem_buff[AVG_N];
static float hum_buff[AVG_N];
static int buf_index = 0;
static int buf_count = 0;

SemaphoreHandle_t xSensorMutex = NULL;

void addSample(float t, float h){
    if (xSemaphoreTake(xSensorMutex, portMAX_DELAY) == pdTRUE){
        tem_buff[buf_index] = t;
        hum_buff[buf_index] = h;

        buf_index = (buf_index + 1) % AVG_N;

        if (buf_count < AVG_N){
            buf_count++;
        }

        xSemaphoreGive(xSensorMutex);
    }

}

bool getAverage(float *t_avg, float *h_avg){
    if (t_avg == NULL || h_avg == NULL)
    {
        return false;
    }
    if (xSemaphoreTake(xSensorMutex, portMAX_DELAY) != pdTRUE)
    {
        return false;
    }

    if (buf_count == 0)
    {
        xSemaphoreGive(xSensorMutex);
        return false;
    }

    float temp_sum = 0.0f;
    float hum_sum = 0.0f;

    for (int i = 0; i < buf_count; i++)
    {
        temp_sum += tem_buff[i];
        hum_sum += hum_buff[i];
    }

    *t_avg = temp_sum / buf_count;
    *h_avg = hum_sum / buf_count;

    xSemaphoreGive(xSensorMutex);
    return true;

}