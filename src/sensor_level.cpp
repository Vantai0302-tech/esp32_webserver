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

static const char *humLevelImpl(float h)
{
    HumState previousState = currentState;

    if (h >= H_DANGER)
        currentState = HUM_DANGER;

    else if (previousState == HUM_DANGER &&
             h >= H_DANGER - H_HYST)
        currentState = HUM_DANGER;

    else if (h >= H_HUMID)
        currentState = HUM_HUMID;

    else if (previousState == HUM_HUMID &&
             h >= H_HUMID - H_HYST)
        currentState = HUM_HUMID;

    else if (h < H_DRY)
        currentState = HUM_DRY;

    else if (previousState == HUM_DRY &&
             h < H_DRY + H_HYST)
        currentState = HUM_DRY;

    else
        currentState = HUM_OK;

    if (currentState != previousState)
    {
        Serial.printf(
            "[HUM] level %s -> %s (%.2f %%)\n",
            stateName(previousState),
            stateName(currentState),
            h
        );
    }

    return stateName(currentState);
}

const char *humLevel(float h)
{
    xSemaphoreTake(levelMutex, portMAX_DELAY);

    const char *level = humLevelImpl(h);

    xSemaphoreGive(levelMutex);

    return level;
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