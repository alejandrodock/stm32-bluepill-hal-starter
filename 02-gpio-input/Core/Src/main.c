/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Código principal para el Proyecto 02: GPIO Input
  ******************************************************************************
  * @attention
  * Este código demuestra cómo leer un botón conectado a un pin digital (PA0)
  * usando resistencias Pull-up internas, y controlar el LED integrado (PC13).
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Si estás probando esto fuera de un proyecto generado por CubeMX,
   puedes definir aquí manualmente los pines:
   #define BOTON_Pin GPIO_PIN_0
   #define BOTON_GPIO_Port GPIOA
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
  /* Inicialización del hardware y la librería HAL */
  HAL_Init();

  /* Configuración del reloj a 72MHz */
  SystemClock_Config();

  /* Inicialización de los pines GPIO configurados (PA0 y PC13) */
  MX_GPIO_Init();

  /* USER CODE BEGIN 2 */
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* Leer el pin PA0 (Botón). Al usar Pull-Up:
       - Presionado = GPIO_PIN_RESET (0V / GND)
       - Suelto = GPIO_PIN_SET (3.3V)
    */
    if (HAL_GPIO_ReadPin(BOTON_GPIO_Port, BOTON_Pin) == GPIO_PIN_RESET)
    {
      /* El botón está presionado: encender LED (escribir RESET en PC13) */
      HAL_GPIO_WritePin(LED_INTERNO_GPIO_Port, LED_INTERNO_Pin, GPIO_PIN_RESET);
    }
    else
    {
      /* El botón no está presionado: apagar LED (escribir SET en PC13) */
      HAL_GPIO_WritePin(LED_INTERNO_GPIO_Port, LED_INTERNO_Pin, GPIO_PIN_SET);
    }

    /* Pequeño retardo de 10ms para evitar efectos de rebote (debouncing) */
    HAL_Delay(10);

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
  * @brief Inicialización de los puertos GPIO (PA0 como Entrada Pull-up, PC13 como Salida)
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* Habilitar reloj de los puertos GPIO A y C */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();

  /* Configurar nivel de salida por defecto del pin PC13 en ALTO (LED apagado) */
  HAL_GPIO_WritePin(LED_INTERNO_GPIO_Port, LED_INTERNO_Pin, GPIO_PIN_SET);

  /* Configuración del pin PC13 (LED) como salida */
  GPIO_InitStruct.Pin = LED_INTERNO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LED_INTERNO_GPIO_Port, &GPIO_InitStruct);

  /* Configuración del pin PA0 (Botón) como entrada con Pull-up interna */
  GPIO_InitStruct.Pin = BOTON_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(BOTON_GPIO_Port, &GPIO_InitStruct);
}
