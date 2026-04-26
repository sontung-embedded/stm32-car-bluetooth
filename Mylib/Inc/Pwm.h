/*
 * Pwm.h
 *
 *  Created on: Apr 25, 2026
 *      Author: sontu
 */

#ifndef INC_PWM_H_
#define INC_PWM_H_

#include "stm32f1xx.h"

void pwm_set_duty(TIM_HandleTypeDef *tim, uint16_t channel, uint8_t duty);

#endif /* INC_PWM_H_ */
