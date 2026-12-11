#include "rtc.h"
#include "stm32l476xx.h"
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#define CPU_FREQ_HZ 4000000U
#define DBP_TIMEOUT_MS 100U
#define LSE_TIMEOUT_MS 5000U
#define RTC_INIT_TIMEOUT_MS 100U
#define CYCLES_PER_MS (CPU_FREQ_HZ / 1000U)
#define RTC_ASYNC_PRESCALER 127U
#define RTC_SYNC_PRESCALER 255U

bool RTC_init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

    // Enable power interface clock
    RCC->APB1ENR1 |= RCC_APB1ENR1_PWREN;

    // Enable backup domain write access
    PWR->CR1 |= PWR_CR1_DBP;

    // TODO: Wait until DBP is set
    uint32_t start = DWT->CYCCNT;

    while (!(PWR->CR1 & PWR_CR1_DBP))
    {
        if ((uint32_t)(DWT->CYCCNT - start) >=
            DBP_TIMEOUT_MS * CYCLES_PER_MS)
        {
            return false;
        }
    }

    RCC->BDCR |= RCC_BDCR_LSEON;

    // Wait for oscillator readiness
    start = DWT->CYCCNT;
    while (!(RCC->BDCR & RCC_BDCR_LSERDY))
    {
        if ((uint32_t)(DWT->CYCCNT - start) >=
            LSE_TIMEOUT_MS * CYCLES_PER_MS)
        {
            return false;
        }
    }

    // Select LSE using RTCSEL (01)
    uint32_t rtcClock = RCC->BDCR & RCC_BDCR_RTCSEL;

    // If no clock has been selected
    if (rtcClock == 0)
    {
        RCC->BDCR |= RCC_BDCR_RTCSEL_0;
    }
    else if (rtcClock != RCC_BDCR_RTCSEL_0)
    {
        return false;
    }

    // Enable RTC
    RCC->BDCR |= RCC_BDCR_RTCEN;

    // Disable RTC register write protection
    RTC->WPR = 0xCA;
    RTC->WPR = 0x53;

    RTC->ISR |= RTC_ISR_INIT;
    start = DWT->CYCCNT;

    // Check timeout
    // On timeout, clear INIT,
    // restore write protection and return false
    while (!(RTC->ISR & RTC_ISR_INITF))
    {

        if ((uint32_t)(DWT->CYCCNT - start) >=
            RTC_INIT_TIMEOUT_MS * CYCLES_PER_MS)
        {
            RTC->ISR &= ~RTC_ISR_INIT;
            RTC->WPR = 0xFF;
            return false;
        }
    }

    // Configure prescalers
    RTC->PRER = RTC_SYNC_PRESCALER;
    RTC->PRER |= (RTC_ASYNC_PRESCALER
                  << RTC_PRER_PREDIV_A_Pos);

    // Configure 24-hour time format
    RTC->CR &= ~RTC_CR_FMT;

    // Set initial time (RTC->TR)
    RTC->TR = 0x00135800;

    // Set initial date (RTC->DR)
    RTC->DR = 0x00269210;

    // Exit initialization mode
    RTC->ISR &= ~RTC_ISR_INIT;

    // Wait for shadow register synchronization
    start = DWT->CYCCNT;

    while (!(RTC->ISR & RTC_ISR_RSF))
    {
        if ((uint32_t)(DWT->CYCCNT - start) >=
            RTC_INIT_TIMEOUT_MS * CYCLES_PER_MS)
        {
            RTC->WPR = 0xFF;
            return false;
        }
    }

    // Restore RTC register write protection
    RTC->WPR = 0xFF;
    return true;
}

static uint8_t BCD_to_Decimal(uint8_t bcd)
{
    return ((bcd >> 4) * 10) + (bcd & 0x0F);
}

char* RTC_getTime(void) {
    static char timeString[9];

    uint32_t time = RTC->TR;

    // Extract and convert BCD fields
    uint8_t hours = BCD_to_Decimal((time >> 16) & 0x3F);

    // TODO: Extract and convert minutes
    uint8_t minutes = BCD_to_Decimal((time >> 8) & 0x7F);

    // TODO: Extract and convert seconds
    uint8_t seconds = BCD_to_Decimal((time) & 0x7F);

    // Format the string
    snprintf(timeString, sizeof(timeString),
             "%02u:%02u:%02u",
             (unsigned)hours,
             (unsigned)minutes,
             (unsigned)seconds);

    return timeString;
}


bool RTC_setDemoTime(void)
{
    // Preserve the current hour
    uint32_t hour = RTC->TR & 0x003F0000;
    (void)RTC->DR;

    RTC->WPR = 0xCA;
    RTC->WPR = 0x53;

    RTC->ISR |= RTC_ISR_INIT;

    // Reuse INITF waiting loop
    // including timeout and failure cleanup
    uint32_t start = DWT->CYCCNT;
    while (!(RTC->ISR & RTC_ISR_INITF))
    {

        if ((uint32_t)(DWT->CYCCNT - start) >=
            RTC_INIT_TIMEOUT_MS * CYCLES_PER_MS)
        {
            RTC->ISR &= ~RTC_ISR_INIT;
            RTC->WPR = 0xFF;
            return false;
        }
    }

    // Preserve hours, set minutes and seconds
    RTC->TR = hour | 0x00005955;

    RTC->ISR &= ~RTC_ISR_INIT;

    // Reuse INITF waiting loop
    // including timeout and failure cleanup
    start = DWT->CYCCNT;
    while (!(RTC->ISR & RTC_ISR_RSF))
    {
        if ((uint32_t)(DWT->CYCCNT - start) >=
            RTC_INIT_TIMEOUT_MS * CYCLES_PER_MS)
        {
            RTC->WPR = 0xFF;
            return false;
        }
    }

    RTC->WPR = 0xFF;

    return true;
}