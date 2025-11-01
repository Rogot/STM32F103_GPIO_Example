#include "main.h"
#include "stm32f1xx_hal.h"

// Объявление структур для GPIO
GPIO_InitTypeDef GPIO_InitStruct = {0};

int main(void) {
  HAL_Init();
  
  // Включение тактирования портов A и C
  // PORTA - для кнопки (PA0), PORTC - для светодиода (PC13)
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  
  // Настройка PA0 как вход с подтяжкой к питанию
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;      // Режим входа
  GPIO_InitStruct.Pull = GPIO_PULLUP;          // Внутренняя подтяжка к VCC
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
  
  // CMSIS альтернатива для входа с подтяжкой:
  // GPIOA->CRL &= ~(GPIO_CRL_CNF0 | GPIO_CRL_MODE0);
  // GPIOA->CRL |= (0b10 << GPIO_CRL_CNF0_Pos); // Input with pull-up/pull-down
  // GPIOA->BSRR = GPIO_BSRR_BS0; // Активировать подтяжку вверх
  
  // Настройка PC13 как выхода
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  while (1) {
    // Чтение состояния кнопки через HAL
    // Кнопка подключена к PA0, при нажатии - LOW (из-за подтяжки к VCC)
    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET) {
      // Кнопка нажата - включаем светодиод
      HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
    } else {
      // Кнопка отпущена - выключаем светодиод
      HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
    }
    
    // CMSIS альтернатива чтения:
    // if ((GPIOA->IDR & GPIO_IDR_IDR0) == 0) { ... }
    
    HAL_Delay(10); // Небольшая задержка для антидребезга
  }
}