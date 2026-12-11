#include "global.h"
 
float glob_temperature = 0;
float glob_humidity    = 0;
 
String ssid     = "ESP32-TEAM09";   // Tên AP: duy nhất cho mỗi nhóm
String password = "12345678";       // >= 8 ký tự
 
String wifi_ssid     = "";          // được đặt bởi /connect
String wifi_password = "";
 
//bool isWifiConnected = false;
std::atomic<bool> isWifiConnected{false};
SemaphoreHandle_t xBinarySemaphoreInternet = NULL;  // được tạo trong setup()
