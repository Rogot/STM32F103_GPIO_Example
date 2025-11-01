#include "main.h"
#include "stm32f1xx_hal.h"

// Объявление структуры для GPIO
GPIO_InitTypeDef GPIO_InitStruct = {0};

// Определяем пины для светодиодов
#define LED_RED_PIN    GPIO_PIN_13   // PC13
#define LED_GREEN_PIN  GPIO_PIN_14   // PC14
#define LED_BLUE_PIN   GPIO_PIN_15   // PC15

// Пользовательская функция для инициализации светодиодов
void LED_Init(void) {
  // Включение тактирования порта C
  __HAL_RCC_GPIOC_CLK_ENABLE();
  
  // Настройка всех светодиодов одновременно
  GPIO_InitStruct.Pin = LED_RED_PIN | LED_GREEN_PIN | LED_BLUE_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
  
  // CMSIS альтернатива для нескольких пинов:
  // GPIOC->CRH &= ~(GPIO_CRH_CNF13 | GPIO_CRH_MODE13 | 
  //                 GPIO_CRH_CNF14 | GPIO_CRH_MODE14 |
  //                 GPIO_CRH_CNF15 | GPIO_CRH_MODE15);
  // GPIOC->CRH |= (0b00 << GPIO_CRH_CNF13_Pos) | (0b10 << GPIO_CRH_MODE13_Pos) |
  //               (0b00 << GPIO_CRH_CNF14_Pos) | (0b10 << GPIO_CRH_MODE14_Pos) |
  //               (0b00 << GPIO_CRH_CNF15_Pos) | (0b10 << GPIO_CRH_MODE15_Pos);
}

// Функция для управления всеми светодиодами
void LED_Write(uint16_t leds, GPIO_PinState state) {
  HAL_GPIO_WritePin(GPIOC, leds, state);
}

int main(void) {
  HAL_Init();
  LED_Init();
  
  // Массив состояний для световой последовательности
  uint16_t led_sequence[] = {
    LED_RED_PIN,
    LED_GREEN_PIN, 
    LED_BLUE_PIN,
    LED_RED_PIN | LED_GREEN_PIN,
    LED_GREEN_PIN | LED_BLUE_PIN,
    LED_RED_PIN | LED_BLUE_PIN,
    LED_RED_PIN | LED_GREEN_PIN | LED_BLUE_PIN
  };
  
  uint8_t sequence_index = 0;
  
  while (1) {
    // Выключаем все светодиоды
    LED_Write(LED_RED_PIN | LED_GREEN_PIN | LED_BLUE_PIN, GPIO_PIN_RESET);
    
    // Включаем текущую комбинацию из последовательности
    LED_Write(led_sequence[sequence_index], GPIO_PIN_SET);
    
    // CMSIS альтернатива для управления несколькими пинами:
    // GPIOC->BSRR = led_sequence[sequence_index]; // Включить выбранные
    // GPIOC->BSRR = ((~led_sequence[sequence_index] & 0xFFFF) << 16); // Выключить остальные
    
    sequence_index++;
    if (sequence_index >= sizeof(led_sequence) / sizeof(led_sequence[0])) {
      sequence_index = 0;
    }
    
    HAL_Delay(300);
  }
}