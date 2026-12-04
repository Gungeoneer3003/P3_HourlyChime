/* CPE 3160
 * John Oliver
 *
 * P3 - Function Generator
 * Chris Amey 
 */


#include "stdbool.h"
#include "stm32l476xx.h"
#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_gpio.h"
#include "stm32l4xx_hal_gpio_ex.h"
#include <stddef.h>
#include <stdint.h>

#include "init.h"
#include "keypad.h"
#include "dfplayer.h"
#include "pir.h"
#include "rng.h"

#define AVAILABLE_SONGS 2

// Function Prototypes
int main(void);

int main(void)
{
	HAL_Init();
	DFPlayer_init();
	//gpio_init();
    PIR_init();
	RNG_init();

	uint32_t randNum = RNG_getNumber();
	int choice = (randNum % AVAILABLE_SONGS) + 1;

	DFPlayer_play(choice);

	HAL_Delay(5000);


	DFPlayer_stop();
}
