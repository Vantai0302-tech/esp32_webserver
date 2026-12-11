#ifndef __GLOBAL_H__
#define __GLOBAL_H__
#include <Arduino.h>
#include <atomic>
 
// Giá trị cảm biến (do tác vụ cảm biến ghi)
extern float glob_temperature;
extern float glob_humidity;
 
// Thông tin đăng nhập AP của chính ESP32
extern String ssid;
extern String password;
 
// Thông tin đăng nhập router lấy từ trang /settings
extern String wifi_ssid;
extern String wifi_password;
 
// Trạng thái mạng dùng chung với các tác vụ khác
//extern bool isWifiConnected;
extern std::atomic<bool> isWifiConnected;
extern SemaphoreHandle_t xBinarySemaphoreInternet;
#endif
