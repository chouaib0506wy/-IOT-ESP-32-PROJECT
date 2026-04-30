// RTC.cpp
#include "RTC.h"

void RTCModule::begin() {
    if (!rtc.begin()) {
        Serial.println("RTC not found!");
        while (1);
    }
}

DateTime RTCModule::now() { return rtc.now(); }
