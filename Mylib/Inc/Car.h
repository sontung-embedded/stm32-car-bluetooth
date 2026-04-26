
#ifndef INC_CAR_H_
#define INC_CAR_H_

#include <stdint.h>
#include "stm32f1xx.h"
/* Dừng xe khi vật cản < ngưỡng này (cm) */
#define CAR_OBSTACLE_THRESHOLD_CM   20.0f
typedef enum {
	CAR_STOP_STATE,
	CAR_FORWARD_STATE, //* tiến */
    CAR_BACKWARD_STATE,  /* lùi  */
    CAR_LEFT_STATE,      /* trái */
    CAR_RIGHT_STATE      /* phải */
}CarState;

void car_init(TIM_HandleTypeDef *htim_pwm, TIM_HandleTypeDef *htim_us);
void car_control(CarState car_state,uint8_t speed);
float car_update(void);
float car_get_distance(void);
#endif /* INC_CAR_H_ */




