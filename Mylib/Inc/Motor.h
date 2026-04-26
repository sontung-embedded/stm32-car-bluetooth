
#ifndef MOTOR_H_
#define MOTOR_H_

#include "stm32f1xx.h"
typedef enum {
	MOTOR_STOP, MOTOR_CW,  // cung chieu kim dong ho
	MOTOR_CCW  // nguoc chieu kim dong ho
} MotorState;

typedef struct
{
	GPIO_TypeDef *IO_Port;
	uint16_t IO_Pin;
	uint16_t tim_channel;
	TIM_HandleTypeDef *tim;
	MotorState motor_state;
	uint8_t speed;
}Motor_Typedef;
void motor_control(Motor_Typedef *motor, MotorState state, uint8_t speed);
void motor_init (Motor_Typedef *MOTOR,GPIO_TypeDef *IO_Port,uint16_t IO_Pin,TIM_HandleTypeDef *tim,uint32_t tim_channel);
#endif /* MOTOR_H_ */
