#include "Hcsr04.h"

static void delay_us (TIM_HandleTypeDef *htim,uint32_t us)
{
	__HAL_TIM_SET_COUNTER(htim, 0);
	    while (__HAL_TIM_GET_COUNTER(htim) < us);
}

void hcsr04_init(HCSR04_Typedef *sensor,
                 GPIO_TypeDef *trig_port, uint16_t trig_pin,
                 GPIO_TypeDef *echo_port, uint16_t echo_pin,
                 TIM_HandleTypeDef *htim_us)
{
    sensor->trig_port   = trig_port;
    sensor->trig_pin    = trig_pin;
    sensor->echo_port   = echo_port;
    sensor->echo_pin    = echo_pin;
    sensor->htim_us     = htim_us;
    sensor->distance_cm = 0.0f;

    /* Đảm bảo TRIG ở mức LOW trước khi đo */
    HAL_GPIO_WritePin(sensor->trig_port, sensor->trig_pin, GPIO_PIN_RESET);

    /* Khởi động timer đếm µs */
    HAL_TIM_Base_Start(sensor->htim_us);
}

float hcsr04_read(HCSR04_Typedef *sensor)
{
    uint32_t pulse_us;

    /* ---- Bước 1: Phát xung TRIG 10 µs ---- */
    HAL_GPIO_WritePin(sensor->trig_port, sensor->trig_pin, GPIO_PIN_SET);
    delay_us(sensor->htim_us, 10);
    HAL_GPIO_WritePin(sensor->trig_port, sensor->trig_pin, GPIO_PIN_RESET);

    /* ---- Bước 2: Chờ ECHO lên HIGH ---- */
    __HAL_TIM_SET_COUNTER(sensor->htim_us, 0);
    while (HAL_GPIO_ReadPin(sensor->echo_port, sensor->echo_pin) == GPIO_PIN_RESET)
    {
        if (__HAL_TIM_GET_COUNTER(sensor->htim_us) > HCSR04_TIMEOUT_US)
            return HCSR04_ERROR;
    }

    /* ---- Bước 3: Đo độ rộng xung ECHO ---- */
    __HAL_TIM_SET_COUNTER(sensor->htim_us, 0);
    while (HAL_GPIO_ReadPin(sensor->echo_port, sensor->echo_pin) == GPIO_PIN_SET)
    {
        if (__HAL_TIM_GET_COUNTER(sensor->htim_us) > HCSR04_TIMEOUT_US)
            return HCSR04_ERROR;
    }
    pulse_us = __HAL_TIM_GET_COUNTER(sensor->htim_us);

    /* ---- Bước 4: Tính khoảng cách ---- */
    sensor->distance_cm = (float)pulse_us / 58.0f;
    return sensor->distance_cm;
}
