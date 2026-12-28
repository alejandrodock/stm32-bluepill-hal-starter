/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Código principal para el Proyecto 04: ADC & PWM
  ******************************************************************************
  * @attention
  * Este programa lee un voltaje analógico del pin PA0 (ADC1 Canal 0) y ajusta
  * el brillo de un LED conectado a PA1 (TIM2 Canal 2 usando PWM) de forma proporcional.
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Si estás probating esto fuera de un proyecto generado por CubeMX:
   ADC_HandleTypeDef hadc1;
   TIM_HandleTypeDef htim2;
*/

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;
TIM_HandleTypeDef htim2;

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_TIM2_Init(void);

/**
  * @brief  Punto de entrada de la aplicación.
  * @retval int
  */
int main(void)
{
  /* Inicialización del hardware y la librería HAL */
  HAL_Init();

  /* Configuración del reloj a 72MHz */
  SystemClock_Config();

  /* Inicialización de los periféricos configurados */
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_TIM2_Init();

  /* USER CODE BEGIN 2 */
  /* Iniciar la salida de la señal PWM en el TIM2 Canal 2 */
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
  /* USER CODE END 2 */

  /* Variables para almacenar las lecturas y el cálculo */
  uint32_t adc_raw = 0;
  uint32_t pwm_duty = 0;

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* 1. Iniciar la conversión analógico-digital */
    HAL_ADC_Start(&hadc1);

    /* 2. Esperar a que la conversión finalice (timeout de 10ms) */
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
    {
      /* 3. Obtener el valor digital crudo (0 - 4095) */
      adc_raw = HAL_ADC_GetValue(&hadc1);

      /* 4. Escalar de 12 bits (0-4095) a la resolución del Timer (0-999)
         Fórmula: pwm_duty = (adc_raw * ARR) / ADC_Max_Value
      */
      pwm_duty = (adc_raw * 999) / 4095;

      /* 5. Actualizar el ciclo de trabajo de la señal PWM mediante el registro de comparación */
      __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, pwm_duty);
    }

    /* Pequeña pausa para estabilizar la lectura */
    HAL_Delay(20);

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief Configuración del Reloj del Sistema (72MHz)
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    /* Error_Handler */
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    /* Error_Handler */
  }
}

/**
  * @brief Inicialización de ADC1
  */
static void MX_ADC1_Init(void)
{
  ADC_ChannelConfTypeDef sConfig = {0};

  /** Configuración global del ADC1 y de sus canales
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    /* Error_Handler */
  }

  /** Configuración del canal analógico seleccionado
  */
  sConfig.Channel = ADC_CHANNEL_0; // PA0
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_55CYCLES_5;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    /* Error_Handler */
  }
}

/**
  * @brief Inicialización de TIM2 para PWM
  */
static void MX_TIM2_Init(void)
{
  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 71; // PSC: 72MHz / 72 = 1MHz Freq
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 999;   // ARR: Frecuencia de salida de 1kHz (1MHz / 1000)
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    /* Error_Handler */
  }

  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    /* Error_Handler */
  }

  if (HAL_TIM_PWM_Init(&htim2) != HAL_OK)
  {
    /* Error_Handler */
  }

  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    /* Error_Handler */
  }

  /* Configuración del canal PWM CH2 */
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0; // Inicialmente a 0%
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    /* Error_Handler */
  }
}

/**
  * @brief Inicialización de los puertos GPIO y habilitación de relojes periféricos
  */
static void MX_GPIO_Init(void)
{
  /* Habilitar los relojes para los buses de GPIOA, GPIOC y Periféricos */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_ADC1_CLK_ENABLE();
  __HAL_RCC_TIM2_CLK_ENABLE();
}
