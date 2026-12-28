/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Código principal para el Proyecto 03: UART Echo
  ******************************************************************************
  * @attention
  * Este código configura el puerto USART1 de la STM32 Blue Pill a 115200 baudios.
  * Envía un mensaje de saludo y realiza un eco de los datos recibidos por la PC.
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <string.h> // Para usar la función strlen()

/* Si estás probando esto fuera de un proyecto generado por CubeMX,
   puedes definir aquí manualmente los pines y la estructura:
   UART_HandleTypeDef huart1;
*/

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart1;

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);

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

  /* Inicialización de periféricos configurados */
  MX_GPIO_Init();
  MX_USART1_UART_Init();

  /* USER CODE BEGIN 2 */
  /* Startup welcome banner over USART1 */
  char greeting[] = "\r\n=== STM32 Blue Pill UART Echo ===\r\nType any character and it will be echoed back:\r\n";
  HAL_UART_Transmit(&huart1, (uint8_t*)greeting, strlen(greeting), HAL_MAX_DELAY);
  /* USER CODE END 2 */

  /* Variable temporal para almacenar el byte recibido */
  uint8_t rx_byte = 0;

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* Intentar recibir 1 byte de datos por USART1.
       Si el búfer está vacío, la función espera hasta 100ms antes de retornar.
    */
    if (HAL_UART_Receive(&huart1, &rx_byte, 1, 100) == HAL_OK)
    {
      /* Si se recibió correctamente un byte, lo enviamos de regreso inmediatamente */
      HAL_UART_Transmit(&huart1, &rx_byte, 1, HAL_MAX_DELAY);
    }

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
  * @brief Inicialización de USART1
  */
static void MX_USART1_UART_Init(void)
{
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    /* Error_Handler */
  }
}

/**
  * @brief Inicialización de los puertos GPIO (USART1 Pins y LED)
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* Habilitar reloj para los puertos GPIO C y A */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_USART1_CLK_ENABLE(); // Habilitar reloj de USART1

  /* Configurar nivel de salida por defecto del pin PC13 (LED apagado) */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);

  /* Configurar PC13 como salida */
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /* Configuración de Pines de USART1:
     PA9  -> USART1_TX (Salida en modo alternativo push-pull)
     PA10 -> USART1_RX (Entrada en modo flotante o pull-up)
  */
  GPIO_InitStruct.Pin = GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = GPIO_PIN_10;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}
