/*
 * Hcsr04.h
 *
 * Driver cho cảm biến siêu âm HC-SR04
 *
 * Phần cứng:
 *   TRIG → PA0 (Output PP)
 *   ECHO → PA1 (Input, không cần pull)
 *   TIM2 → Prescaler=63, ARR=65535  (1 tick = 1µs với SYSCLK=64MHz)
 *
 * Công thức:
 *   distance_cm = pulse_width_us / 58.0
 *   (Âm thanh đi và về: 343 m/s × 2 ÷ 10000 ≈ 58 µs/cm)
 */
#ifndef INC_HCSR04_H_
#define INC_HCSR04_H_

#include "stm32f1xx.h"

#define HCSR04_TIMEOUT_US 25000U

#define HCSR04_ERROR  -1.0f

typedef struct
{
	GPIO_TypeDef *trig_port;
	uint16_t trig_pin;
	GPIO_TypeDef *echo_port;
	uint16_t echo_pin;
	TIM_HandleTypeDef *htim_us;
	float distance_cm;
}HCSR04_Typedef;
void  hcsr04_init(HCSR04_Typedef *sensor,
                  GPIO_TypeDef *trig_port, uint16_t trig_pin,
                  GPIO_TypeDef *echo_port, uint16_t echo_pin,
                  TIM_HandleTypeDef *htim_us);
float hcsr04_read(HCSR04_Typedef *sensor);
#endif /* INC_HCSR04_H_ */






