/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Código principal para el Proyecto 01: Blink LED
  ******************************************************************************
  * @attention
  * Este código demuestra el uso básico de GPIO en modo salida digital utilizando
  * la biblioteca STM32 HAL. Hace parpadear el LED interno de la Blue Pill (PC13).
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Si estás probando esto fuera de un proyecto generado por CubeMX, 
   puedes definir aquí manualmente los pines:
   #define LED_INTERNO_Pin GPIO_PIN_13
   #define LED_INTERNO_GPIO_Port GPIOC
*/

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);

/**
  * @brief  Punto de entrada de la aplicación.
  * @retval int
  */
int main(void)
{
  /* Reset de todos los periféricos, inicializa la interfaz Flash y el Systick. */
  HAL_Init();

  /* Configuración del reloj del sistema (HSE a 72MHz) */
  SystemClock_Config();

  /* Inicialización de periféricos configurados (GPIO PC13) */
  MX_GPIO_Init();

  /* USER CODE BEGIN 2 */
  // Código que se ejecuta una sola vez antes del ciclo principal
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* Alternar el estado lógico del pin PC13 (LED) */
    HAL_GPIO_TogglePin(LED_INTERNO_GPIO_Port, LED_INTERNO_Pin);

    /* Pausa de 500 ms (medio segundo) */
    HAL_Delay(500);

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief Configuración del Reloj del Sistema
  * (Configurado para ejecutarse con el oscilador de cristal externo a 72MHz)
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Inicializa los osciladores RCC según los parámetros especificados
  * en la estructura RCC_OscInitTypeDef.
  */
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

  /** Inicializa los relojes de CPU, AHB y APB 
  */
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
  * @brief Inicialización de los puertos GPIO
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* Habilitar reloj de los puertos GPIO en el bus APB2 (Puerto C) */
  __HAL_RCC_GPIOC_CLK_ENABLE();

  /* Configurar nivel de salida por defecto del pin PC13 en ALTO (LED apagado) */
  HAL_GPIO_WritePin(LED_INTERNO_GPIO_Port, LED_INTERNO_Pin, GPIO_PIN_SET);

  /* Configurar el pin PC13 como salida push-pull */
  GPIO_InitStruct.Pin = LED_INTERNO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LED_INTERNO_GPIO_Port, &GPIO_InitStruct);
}
