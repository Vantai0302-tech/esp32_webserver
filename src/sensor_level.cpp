#include "sensor_level.h"
#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

static SemaphoreHandle_t levelMutex = NULL;

void sensorLevelInit()
{
    levelMutex = xSemaphoreCreateMutex();
    configASSERT(levelMutex != NULL);
}

enum HumState
{
    HUM_OK,
    HUM_DRY,
    HUM_HUMID,
    HUM_DANGER
};

static HumState currentState = HUM_OK;

static const char *stateName(HumState state)
{
    switch (state)
    {
        case HUM_DRY:
            return "dry";

        case HUM_HUMID:
            return "humid";

        case HUM_DANGER:
            return "danger";

        default:
            return "ok";
    }
}

const char *tempLevel(float t)
{
    if (t >= 40.0f)
        return "danger";

    if (t >= 35.0f)
        return "warning";

    if (t >= 30.0f)
        return "caution";

    return "ok";
}