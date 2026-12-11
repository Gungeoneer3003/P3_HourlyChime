// rtc.h
#ifndef rtc_h
#define rtc_h

#include <stdbool.h>

bool RTC_init(void);
char* RTC_getTime(void);
bool RTC_setDemoTime(void);

#endif 