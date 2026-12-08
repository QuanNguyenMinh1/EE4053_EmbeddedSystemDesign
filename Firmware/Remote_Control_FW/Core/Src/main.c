/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "../protocols/Inc/crc16.h"
#include "../protocols/Inc/uart_proto.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define JOY_Y_CHANNEL       ADC_CHANNEL_2   // PA2 (Trục dọc: Tiến / Lùi)
#define JOY_X_CHANNEL       ADC_CHANNEL_1   // PA1 (Trục ngang: Trái / Phải)
#define JOY_SW_PORT         GPIOA
#define JOY_SW_PIN          GPIO_PIN_0      // PA0 (SW: Bật/Tắt điều khiển)

#define ADC_DEFAULT_CENTER  2048
#define ADC_DEADZONE        350             // Vùng chết rộng chặn triệt để độ rơ lò xo
#define ADC_EFFECTIVE_SPAN  1450            // Biên độ quét thực tế của KY-023 để chạm đỉnh 40.00
#define MAX_WHEEL_SPEED     40.0f
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
uint16_t joyX = 2048, joyY = 2048;
uint16_t centerX = ADC_DEFAULT_CENTER;
uint16_t centerY = ADC_DEFAULT_CENTER;
uint8_t joyButton = 1;

uint8_t controlEnabled = 0;
GPIO_PinState lastReading = GPIO_PIN_SET;
GPIO_PinState stableState = GPIO_PIN_SET;
uint32_t debounceTime = 0;
const uint32_t debounceDelay = 50;

uint32_t lastPlotTime = 0;
uint32_t lastBluetoothTime = 0;
const uint32_t plotInterval = 100;
const uint32_t bluetoothInterval = 80;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */
uint16_t ReadADC(uint32_t channel);
void calibrateJoystickCenter(void);
void readJoystick(void);
void updateEnableButton(void);
void sendBluetooth(void);
void sendPlotData(void);
void SWV_Print(char *str);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
static float normalize_joystick(uint16_t adc_val, uint16_t center_val)
{
    int32_t diff = (int32_t)adc_val - (int32_t)center_val;
    if (abs(diff) < ADC_DEADZONE) {
        return 0.0f;
    }

    float norm;
    float active_range = (float)(ADC_EFFECTIVE_SPAN - ADC_DEADZONE);
    if (diff > 0) {
        norm = (float)(diff - ADC_DEADZONE) / active_range;
    } else {
        norm = (float)(diff + ADC_DEADZONE) / active_range;
    }

    if (norm > 1.0f) norm = 1.0f;
    if (norm < -1.0f) norm = -1.0f;
    return norm;
}

uint16_t ReadADC(uint32_t channel)
{
    ADC_ChannelConfTypeDef sConfig = {0};
    sConfig.Channel = channel;
    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;

    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK) Error_Handler();

    // Đọc bỏ 1 mẫu đầu tiên sau khi đổi kênh để xả tụ ADC
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, 10);
    HAL_ADC_GetValue(&hadc1);
    HAL_ADC_Stop(&hadc1);

    // Lấy trung bình 8 mẫu tiếp theo
    uint32_t sum = 0;
    for (uint8_t i = 0; i < 8; i++)
    {
        if (HAL_ADC_Start(&hadc1) != HAL_OK) Error_Handler();
        if (HAL_ADC_PollForConversion(&hadc1, 10) != HAL_OK)
        {
            HAL_ADC_Stop(&hadc1);
            return ADC_DEFAULT_CENTER;
        }
        sum += HAL_ADC_GetValue(&hadc1);
        HAL_ADC_Stop(&hadc1);
    }

    return (uint16_t)(sum >> 3);
}

void calibrateJoystickCenter(void)
{
    uint32_t sumX = 0, sumY = 0;
    for (uint8_t i = 0; i < 16; i++)
    {
        sumX += ReadADC(JOY_X_CHANNEL);
        sumY += ReadADC(JOY_Y_CHANNEL);
        HAL_Delay(5);
    }
    centerX = (uint16_t)(sumX >> 4);
    centerY = (uint16_t)(sumY >> 4);
}

void readJoystick(void)
{
    joyX = ReadADC(JOY_X_CHANNEL);
    joyY = ReadADC(JOY_Y_CHANNEL);
    joyButton = (uint8_t)HAL_GPIO_ReadPin(JOY_SW_PORT, JOY_SW_PIN);
}

void updateEnableButton(void)
{
    GPIO_PinState reading = HAL_GPIO_ReadPin(JOY_SW_PORT, JOY_SW_PIN);
    if (reading != lastReading) debounceTime = HAL_GetTick();
    if ((HAL_GetTick() - debounceTime) >= debounceDelay)
    {
        if (reading != stableState)
        {
            stableState = reading;
            if (stableState == GPIO_PIN_RESET) controlEnabled = !controlEnabled;
        }
    }
    lastReading = reading;
}

void sendBluetooth(void)
{
    if ((HAL_GetTick() - lastBluetoothTime) >= bluetoothInterval)
    {
        lastBluetoothTime = HAL_GetTick();

        char cmd_payload[100];
        uint8_t tx_frame[PROTO_BUFF_SIZE];
        uint16_t tx_len = 0;

        if (controlEnabled)
        {
            float linear  = -normalize_joystick(joyY, centerY);
            float angular = -normalize_joystick(joyX, centerX);

            float sp1 = (linear + angular) * MAX_WHEEL_SPEED;
            float sp2 = (linear - angular) * MAX_WHEEL_SPEED;

            if (sp1 >  MAX_WHEEL_SPEED) sp1 =  MAX_WHEEL_SPEED;
            if (sp1 < -MAX_WHEEL_SPEED) sp1 = -MAX_WHEEL_SPEED;
            if (sp2 >  MAX_WHEEL_SPEED) sp2 =  MAX_WHEEL_SPEED;
            if (sp2 < -MAX_WHEEL_SPEED) sp2 = -MAX_WHEEL_SPEED;

            if (sp1 > -0.01f && sp1 < 0.01f) sp1 = 0.0f;
            if (sp2 > -0.01f && sp2 < 0.01f) sp2 = 0.0f;

            snprintf(cmd_payload, sizeof(cmd_payload),
                     "VTUN %.2f 0.00 0.00 0.00 %.2f 0.00 0.00 0.00", sp1, sp2);

            UART_frame_data((uint8_t *)cmd_payload, (uint8_t)strlen(cmd_payload), tx_frame, &tx_len);
            HAL_UART_Transmit(&huart1, tx_frame, tx_len, 100);
        }
        else
        {
            snprintf(cmd_payload, sizeof(cmd_payload),
                     "STOP 0.00 0.00 0.00 0.00 0.00 0.00 0.00 0.00");

            UART_frame_data((uint8_t *)cmd_payload, (uint8_t)strlen(cmd_payload), tx_frame, &tx_len);
            HAL_UART_Transmit(&huart1, tx_frame, tx_len, 100);
        }
    }
}

void SWV_Print(char *str)
{
    while (*str) ITM_SendChar(*str++);
}

void sendPlotData(void)
{
    if ((HAL_GetTick() - lastPlotTime) >= plotInterval)
    {
        lastPlotTime = HAL_GetTick();
        char buffer[64];
        snprintf(buffer, sizeof(buffer), "%u,%u,%u,%u\n",
                 joyX, joyY, joyButton, controlEnabled);
        SWV_Print(buffer);
    }
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  if (HAL_ADCEx_Calibration_Start(&hadc1) != HAL_OK)
  {
      Error_Handler();
  }

  // Tự động lấy điểm 0 của joystick lúc khởi động (không chạm vào cần gạt khi bật nguồn)
  calibrateJoystickCenter();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
      updateEnableButton();
      readJoystick();
      sendPlotData();
      sendBluetooth();
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV6;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{
  ADC_ChannelConfTypeDef sConfig = {0};

  hadc1.Instance = ADC1;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  sConfig.Channel = ADC_CHANNEL_1;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 9600;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin : PA0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}
#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
}
#endif /* USE_FULL_ASSERT */
