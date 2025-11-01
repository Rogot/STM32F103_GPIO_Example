// Объявление структуры для GPIO
GPIO_InitTypeDef GPIO_InitStruct = {0};

int main(void) {
  // Инициализация HAL библиотеки
  HAL_Init();
  
  // Включение тактирования порта C через HAL
  // HAL эквивалент: __HAL_RCC_GPIOC_CLK_ENABLE();
  // CMSIS эквивалент: RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
  __HAL_RCC_GPIOC_CLK_ENABLE();
  
  // Настройка вывода PC13
  GPIO_InitStruct.Pin = GPIO_PIN_13;       // Выбираем ножку 13
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;  // Режим: выход Push-Pull
  GPIO_InitStruct.Pull = GPIO_NOPULL;      // Подтяжка отключена
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW; // Скорость: низкая (2 МГц)
  
  // Инициализация порта через HAL
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
  
  // CMSIS альтернатива настройки:
  // GPIOC->CRH &= ~(GPIO_CRH_CNF13 | GPIO_CRH_MODE13);
  // GPIOC->CRH |= (0b00 << GPIO_CRH_CNF13_Pos) | (0b10 << GPIO_CRH_MODE13_Pos);

  while (1) {
    // Переключение состояния светодиода через HAL
    // HAL эквивалент: HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);   // Включить светодиод
    
    // CMSIS альтернатива: 
    // GPIOC->BSRR = GPIO_BSRR_BS13;  // Установить бит (включить)
    // или GPIOC->ODR |= GPIO_ODR_ODR13;
    
    HAL_Delay(500);  // Задержка 500 мс
    
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET); // Выключить светодиод
    
    // CMSIS альтернатива:
    // GPIOC->BSRR = GPIO_BSRR_BR13;  // Сбросить бит (выключить)
    // или GPIOC->ODR &= ~GPIO_ODR_ODR13;
    
    HAL_Delay(500);
  }
}