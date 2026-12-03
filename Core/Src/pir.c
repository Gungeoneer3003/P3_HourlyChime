#include "pir.h"
#include "stm32l476xx.h"
#include <stdint.h>
#include <stdbool.h>

void PIR_init(void) {
    // Configure GPIO
	RCC->AHB2ENR |= (RCC_AHB2ENR_GPIOAEN | RCC_AHB2ENR_GPIOBEN);

    // Enable SYSCFG clock
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

    // Configure PB0 as an input
    GPIOB->MODER &= ~(GPIO_MODER_MODE0_Msk);

    // Configure PB0 with no pull-up or pull-down
    GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD0_Msk);

    // Configure PA5 as a general-purpose output
    GPIOA->MODER &= ~(GPIO_MODER_MODE5);
	GPIOA->MODER |= (GPIO_MODER_MODE5_0);

    // Configure PA5 as push-pull
    GPIOA->OTYPER &= ~(GPIO_OTYPER_ODR_5);

    // Configure PA5 with no pull-up/down
    GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPD5_Msk);

    // Initially turn off the onboard LED
    GPIOA->ODR &= ~(GPIO_ODR_OD5_Msk);

    // Configure SYSCFG
    SYSCFG->EXTICR[0] &= ~(0xF);

    // Configure EXTI
    EXTI->RTSR1 &= ~(0x1);
    EXTI->FTSR1 |= (0x1);
    EXTI->IMR1 |= (0x1);
    EXTI->PR1 = 1;     // Write 1 to clear 

    // Unmask EXTI
    SYSCFG->EXTICR[0] |= (0x1);

    // Configure NVIC
    NVIC->ISER[0] = 1 << EXTI0_IRQn;
}

void EXTI0_IRQHandler(void)
{
    if (EXTI->PR1 & (1U << 0))
    {         
        EXTI->PR1 = 1;     // Write 1 to clear 

        // Turn on the onboard LED
        GPIOA->ODR |= (GPIO_ODR_OD5_Msk);
    }
}