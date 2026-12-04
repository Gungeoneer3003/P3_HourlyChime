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

// Function Prototypes
int main(void);

int main(void)
{
	HAL_Init();
	DFPlayer_init();
	//gpio_init();
    PIR_init();

	DFPlayer_play(1);

	HAL_Delay(5000);


	DFPlayer_stop();
}
