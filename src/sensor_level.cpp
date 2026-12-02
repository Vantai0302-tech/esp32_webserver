
#include "sensor_level.h"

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

const char *humLevel(float h)
{
    HumState previousState = currentState;

    // Danger
    if (h >= H_DANGER)
    {
        currentState = HUM_DANGER;
    }
    else if (previousState == HUM_DANGER &&
             h >= H_DANGER - H_HYST)
    {
        currentState = HUM_DANGER;
    }

    // Humid
    else if (h >= H_HUMID)
    {
        currentState = HUM_HUMID;
    }
    else if (previousState == HUM_HUMID &&
             h >= H_HUMID - H_HYST)
    {
        currentState = HUM_HUMID;
    }

    // Dry
    else if (h < H_DRY)
    {
        currentState = HUM_DRY;
    }
    else if (previousState == HUM_DRY &&
             h < H_DRY + H_HYST)
    {
        currentState = HUM_DRY;
    }

    // Normal
    else
    {
        currentState = HUM_OK;
    }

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