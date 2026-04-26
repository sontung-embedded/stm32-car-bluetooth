#include "Motor.h"
#include "Pwm.h"
void motor_control(Motor_Typedef *motor, MotorState state, uint8_t speed)
{
    switch (state)
    {
    case MOTOR_STOP:
        HAL_GPIO_WritePin(motor->IO_Port, motor->IO_Pin, GPIO_PIN_RESET);
        pwm_set_duty(motor->tim, motor->tim_channel, 0);
        break;

    case MOTOR_CW:
        HAL_GPIO_WritePin(motor->IO_Port, motor->IO_Pin, GPIO_PIN_SET);
        pwm_set_duty(motor->tim, motor->tim_channel, speed);
        break;

    case MOTOR_CCW:
        HAL_GPIO_WritePin(motor->IO_Port, motor->IO_Pin, GPIO_PIN_RESET);
        pwm_set_duty(motor->tim, motor->tim_channel, speed);
        break;
    }
}


void motor_init (Motor_Typedef *MOTOR,	GPIO_TypeDef *IO_Port,uint16_t IO_Pin,TIM_HandleTypeDef *tim,uint32_t tim_channel)
{
	MOTOR->IO_Port=IO_Port;
	MOTOR->IO_Pin= IO_Pin;
	MOTOR->tim=tim;
	MOTOR->tim_channel=tim_channel;
	HAL_TIM_PWM_Start(MOTOR->tim, MOTOR->tim_channel);
}
