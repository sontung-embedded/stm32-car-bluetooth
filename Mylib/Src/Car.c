#include "Car.h"
/* Dung trong UART
 * Dung : S
 * Tien : F
 * Trai : L
 * Phai : R
 * Speed: 0->9, max: q
 * Bật đèn pha (trước): W , w: Tắt đèn
 * Bật đèn pha (Sau): U, u: tắt đèn
 *
 */
#include "Motor.h"
#include "Hcsr04.h"
static Motor_Typedef motor_left;
static Motor_Typedef motor_right;
static HCSR04_Typedef hcsr04;
static CarState current_state = CAR_STOP_STATE;

void car_control(CarState car_state, uint8_t speed) {
	current_state = car_state;
	switch (car_state) {
	case CAR_STOP_STATE:
		motor_control(&motor_left, MOTOR_STOP, 0);
		motor_control(&motor_right, MOTOR_STOP, 0);
		break;
	case CAR_FORWARD_STATE:
		motor_control(&motor_left, MOTOR_CW, speed);
		motor_control(&motor_right, MOTOR_CW, speed);
		break;
	case CAR_BACKWARD_STATE:
		motor_control(&motor_left, MOTOR_CCW, speed);
		motor_control(&motor_right, MOTOR_CCW, speed);
		break;
	case CAR_LEFT_STATE:
		motor_control(&motor_left, MOTOR_STOP, 0);
		motor_control(&motor_right, MOTOR_CW, speed);
		break;
	case CAR_RIGHT_STATE:
		motor_control(&motor_left, MOTOR_CW, speed);
		motor_control(&motor_right, MOTOR_STOP, 0);
		break;
	default:
		break;
	}

}
void car_init(TIM_HandleTypeDef *htim_pwm,TIM_HandleTypeDef *htim_us) {
	motor_init(&motor_left, GPIOB, GPIO_PIN_14,htim_pwm, TIM_CHANNEL_1);
	motor_init(&motor_right, GPIOB, GPIO_PIN_15, htim_pwm, TIM_CHANNEL_2);
	hcsr04_init(&hcsr04, GPIOA, GPIO_PIN_0,
	GPIOA, GPIO_PIN_1, htim_us);
	car_control(CAR_STOP_STATE, 0);

}
float car_update(void)
{
    float dist = hcsr04_read(&hcsr04);

    /*
     * Chỉ kiểm tra vật cản khi xe đang TIẾN.
     * Khi lùi / rẽ không cần kiểm tra phía trước.
     */
    if (current_state == CAR_FORWARD_STATE)
    {
        if (dist > 0.0f && dist < CAR_OBSTACLE_THRESHOLD_CM)
        {
            car_control(CAR_STOP_STATE, 0);
        }
    }

    return dist;
}
float car_get_distance(void)
{
    return hcsr04.distance_cm;
}
