#ifndef SENSOR_LEVEL_H
#define SENSOR_LEVEL_H

#include <Arduino.h>

constexpr float H_DRY = 30.0f;
constexpr float H_HUMID = 60.0f;
constexpr float H_DANGER = 70.0f;
constexpr float H_HYST = 1.0f;

const char *humLevel(float h);
const char *tempLevel(float t);
void sensorLevelInit();

#endif