#ifndef RTC_H
#define RTC_H

#include <RTClib.h>   // Must be installed

class  RTCModule {
private:
    RTC_DS3231 rtc;   // Provided by RTClib

public:
    void begin();
    DateTime now();   // DateTime also comes from RTClib
};

#endif
