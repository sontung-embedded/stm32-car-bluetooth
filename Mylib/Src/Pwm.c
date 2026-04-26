#include "Pwm.h"


void pwm_set_duty(TIM_HandleTypeDef *tim, uint16_t channel, uint8_t duty)
{

	uint16_t crr = (uint16_t) duty * (tim->Instance->ARR) / 100;

	switch (channel) {
	case TIM_CHANNEL_1:
	    tim->Instance->CCR1 = crr;
	    break;
	case TIM_CHANNEL_2:
	    tim->Instance->CCR2 = crr;
	    break;
	case TIM_CHANNEL_3:
	    tim->Instance->CCR3 = crr;
	    break;
	case TIM_CHANNEL_4:
	    tim->Instance->CCR4 = crr;
	    break;
	}

}
