/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file    main.c
 * @brief   Robot car — UART control + HC-SR04 obstacle avoidance
 *
 * CubeMX config cần thêm so với bản gốc:
 *   • TIM2 → Clock Source: Internal, Prescaler: 63, Counter Period: 65535
 *             (1 tick = 1 µs với SYSCLK = 64 MHz)
 *   • PA0   → GPIO_Output  (TRIG)
 *   • PA1   → GPIO_Input   (ECHO)
 *
 * Pinout tổng hợp:
 *   PA0  → HC-SR04 TRIG
 *   PA1  → HC-SR04 ECHO
 *   PA9  → USART1 TX
 *   PA10 → USART1 RX
 *   PB14 → Motor trái  IN (DIR)
 *   PB15 → Motor phải IN (DIR)
 *   PA8  → TIM1_CH1  (PWM motor trái)
 *   PA9  → TIM1_CH2  (PWM motor phải)  ← kiểm tra lại nếu xung đột UART
 ******************************************************************************
 */
/* USER CODE END Header */

#include "main.h"

/* USER CODE BEGIN Includes */
#include "Car.h"
#include <stdio.h>   /* sprintf */
/* USER CODE END Includes */

/* Private variables */
TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;   /* thêm mới: timer 1µs cho HC-SR04 */
UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
static uint8_t  data_rx   = 0;
static uint8_t  uart_flag = 0;
static uint8_t  car_speed = 100;   /* tốc độ mặc định 60% */

/* Đếm tick để gọi car_update() định kỳ (không dùng delay blocking) */
static uint32_t last_sensor_tick = 0;
#define SENSOR_PERIOD_MS  60U    /* đọc HC-SR04 mỗi 60 ms */

/* Buffer UART gửi khoảng cách ra terminal (tuỳ chọn) */
static char tx_buf[32];
/* USER CODE END PV */

/* Private function prototypes */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM2_Init(void);           /* thêm mới */
static void MX_USART1_UART_Init(void);

/* USER CODE BEGIN 0 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == huart1.Instance)
    {
        uart_flag = 1;
        HAL_UART_Receive_IT(&huart1, &data_rx, 1);
    }
}
/* USER CODE END 0 */

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_TIM1_Init();
    MX_TIM2_Init();          /* khởi tạo timer µs trước car_init */
    MX_USART1_UART_Init();

    /* USER CODE BEGIN 2 */
    car_init(&htim1, &htim2);
    HAL_UART_Receive_IT(&huart1, &data_rx, 1);
    last_sensor_tick = HAL_GetTick();
    /* USER CODE END 2 */

    while (1)
    {
        /* ============================================================
         * Xử lý lệnh UART
         * ============================================================ */
        if (uart_flag)
        {
            uart_flag = 0;

            /* Điều chỉnh tốc độ trước (không nằm sau break!) */
            if (data_rx >= '0' && data_rx <= '9')
            {
                car_speed = (data_rx - '0') * 10;  /* 0–90% */
            }
            else if (data_rx == 'q')
            {
                car_speed = 100;
            }
            else
            {
                /* Lệnh hướng */
                switch (data_rx)
                {
                case 'S': car_control(CAR_STOP_STATE,     0);         break;
                case 'F': car_control(CAR_FORWARD_STATE,  car_speed); break;
                case 'B': car_control(CAR_BACKWARD_STATE, car_speed); break;
                case 'L': car_control(CAR_LEFT_STATE,     car_speed); break;
                case 'R': car_control(CAR_RIGHT_STATE,    car_speed); break;
                default:  break;
                }
            }
        }

        /* ============================================================
         * Đọc HC-SR04 định kỳ (non-blocking theo HAL_GetTick)
         * ============================================================ */
        if (HAL_GetTick() - last_sensor_tick >= SENSOR_PERIOD_MS)
        {
            last_sensor_tick = HAL_GetTick();

            float dist = car_update();   /* tự dừng nếu có vật cản */

            /* Tuỳ chọn: gửi khoảng cách qua UART để debug */
            if (dist > 0.0f)
            {
                int len = sprintf(tx_buf, "D:%.1f\r\n", dist);
                HAL_UART_Transmit(&huart1, (uint8_t *)tx_buf, len, 10);
            }
        }
    }
}

/* ============================================================
 * SystemClock_Config — giữ nguyên từ bản gốc
 * ============================================================ */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    RCC_OscInitStruct.OscillatorType      = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState            = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState        = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource       = RCC_PLLSOURCE_HSI_DIV2;
    RCC_OscInitStruct.PLL.PLLMUL          = RCC_PLL_MUL16;
    HAL_RCC_OscConfig(&RCC_OscInitStruct);

    RCC_ClkInitStruct.ClockType      = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                     | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2);
}

/* ============================================================
 * TIM1 — PWM motor (giữ nguyên)
 * ============================================================ */
static void MX_TIM1_Init(void)
{
    TIM_ClockConfigTypeDef    sClockSourceConfig  = {0};
    TIM_MasterConfigTypeDef   sMasterConfig       = {0};
    TIM_OC_InitTypeDef        sConfigOC           = {0};
    TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

    htim1.Instance               = TIM1;
    htim1.Init.Prescaler         = 63;
    htim1.Init.CounterMode       = TIM_COUNTERMODE_UP;
    htim1.Init.Period            = 999;
    htim1.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
    htim1.Init.RepetitionCounter = 0;
    htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    HAL_TIM_Base_Init(&htim1);

    sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
    HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig);
    HAL_TIM_PWM_Init(&htim1);

    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode     = TIM_MASTERSLAVEMODE_DISABLE;
    HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig);

    sConfigOC.OCMode       = TIM_OCMODE_PWM1;
    sConfigOC.Pulse        = 0;
    sConfigOC.OCPolarity   = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCNPolarity  = TIM_OCNPOLARITY_HIGH;
    sConfigOC.OCFastMode   = TIM_OCFAST_DISABLE;
    sConfigOC.OCIdleState  = TIM_OCIDLESTATE_RESET;
    sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
    HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1);
    HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_2);

    sBreakDeadTimeConfig.OffStateRunMode  = TIM_OSSR_DISABLE;
    sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
    sBreakDeadTimeConfig.LockLevel        = TIM_LOCKLEVEL_OFF;
    sBreakDeadTimeConfig.DeadTime         = 0;
    sBreakDeadTimeConfig.BreakState       = TIM_BREAK_DISABLE;
    sBreakDeadTimeConfig.BreakPolarity    = TIM_BREAKPOLARITY_HIGH;
    sBreakDeadTimeConfig.AutomaticOutput  = TIM_AUTOMATICOUTPUT_DISABLE;
    HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig);

    HAL_TIM_MspPostInit(&htim1);
}

/* ============================================================
 * TIM2 — Timer đếm µs cho HC-SR04  (thêm mới)
 * CubeMX: Clock Source = Internal, Prescaler = 63, Period = 65535
 * ============================================================ */
static void MX_TIM2_Init(void)
{
    htim2.Instance               = TIM2;
    htim2.Init.Prescaler         = 63;    /* 64 MHz / 64 = 1 MHz → 1 tick = 1 µs */
    htim2.Init.CounterMode       = TIM_COUNTERMODE_UP;
    htim2.Init.Period            = 65535;
    htim2.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
    htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    HAL_TIM_Base_Init(&htim2);

    TIM_ClockConfigTypeDef sClockSourceConfig = {0};
    sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
    HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig);

    TIM_MasterConfigTypeDef sMasterConfig = {0};
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode     = TIM_MASTERSLAVEMODE_DISABLE;
    HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig);
}

/* ============================================================
 * USART1 — giữ nguyên
 * ============================================================ */
static void MX_USART1_UART_Init(void)
{
    huart1.Instance          = USART1;
    huart1.Init.BaudRate     = 9600;
    huart1.Init.WordLength   = UART_WORDLENGTH_8B;
    huart1.Init.StopBits     = UART_STOPBITS_1;
    huart1.Init.Parity       = UART_PARITY_NONE;
    huart1.Init.Mode         = UART_MODE_TX_RX;
    huart1.Init.HwFlowCtl   = UART_HWCONTROL_NONE;
    huart1.Init.OverSampling = UART_OVERSAMPLING_16;
    HAL_UART_Init(&huart1);
}

/* ============================================================
 * GPIO — thêm PA0 (TRIG) và PA1 (ECHO)
 * ============================================================ */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    /* PA0 — TRIG (Output PP) */
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET);
    GPIO_InitStruct.Pin   = GPIO_PIN_0;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* PA1 — ECHO (Input, no pull — HC-SR04 tự drive) */
    GPIO_InitStruct.Pin  = GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* PB14, PB15 — Motor direction pins */
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_RESET);
    GPIO_InitStruct.Pin   = GPIO_PIN_14 | GPIO_PIN_15;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

void Error_Handler(void)
{
    __disable_irq();
    while (1) {}
}
