
#include "stm32f4xx_hal.h"

// Завдання 1 **************************************************************************
/*
volatile uint32_t interruptCount = 0;  // лічильник викликів interrupt

void GPIO_Init(){

    __HAL_RCC_GPIOA_CLK_ENABLE();   // вмикає тактування порту А
    __HAL_RCC_SYSCFG_CLK_ENABLE();  // потрібен для маршрутизації GPIO до EXTI

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING; // реагуємо на спадний фронт
    GPIO_InitStruct.Pull = GPIO_NOPULL; // зовнішня підтяжка 10 кОм

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
    if(GPIO_Pin == GPIO_PIN_0){
        interruptCount++;
    }
}

void EXTI0_IRQHandler(void){
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}

int main(void){

    HAL_Init();
    GPIO_Init();

    while (1){

    }
}
*/


// Завдання 2 ***************************************************************************************
/*
volatile uint32_t interruptCount = 0;      // лічильник підтверджених подій
volatile uint32_t buttonEvent = 0;         // прапорець події
volatile uint32_t lastInterruptTime = 0;   // час останнього переривання

void GPIO_Init(){

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_SYSCFG_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
    GPIO_InitStruct.Pull = GPIO_NOPULL;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);
}

void SysTick_Handler(void){
    HAL_IncTick();
}

// Callback: фіксуємо переривання та час
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
    if(GPIO_Pin == GPIO_PIN_0){
        lastInterruptTime = HAL_GetTick();
        buttonEvent = 1;
    }
}

void EXTI0_IRQHandler(void){
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}

int main(void){

    HAL_Init();
    GPIO_Init();

    while (1){

        if(buttonEvent == 1){

            uint32_t currentTime = HAL_GetTick();

            // Перевіряємо, чи минуло 50 мс після останнього переривання
            if(currentTime - lastInterruptTime >= 50){

                __disable_irq();

                // Переконуємося, що нове переривання не надійшло
                if(HAL_GetTick() - lastInterruptTime >= 50){
                    buttonEvent = 0;
                    interruptCount++;
                }

                __enable_irq();
            }
        }
    }
}
*/


// Завдання 3 *********************************************************************************************
/*
volatile uint32_t interruptCount = 0;
volatile uint32_t buttonEvent = 0;
volatile uint32_t lastInterruptTime = 0;

void GPIO_Init(){

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_SYSCFG_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
    GPIO_InitStruct.Pull = GPIO_NOPULL;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);
}

void SysTick_Handler(void){
    HAL_IncTick();
}

// Callback: фіксуємо подію та час переривання
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
    if(GPIO_Pin == GPIO_PIN_0){
        lastInterruptTime = HAL_GetTick();
        buttonEvent = 1;
    }
}

void EXTI0_IRQHandler(void){
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}

int main(void){

    HAL_Init();
    GPIO_Init();

    while (1){

        if(buttonEvent == 1){

            uint32_t currentTime = HAL_GetTick();

            // Чекаємо 50 мс і перевіряємо фізичний стан кнопки
            if(currentTime - lastInterruptTime >= 50){

                __disable_irq();

                // Перевіряємо, що за час очікування не було нової події
                if(HAL_GetTick() - lastInterruptTime >= 50){

                    buttonEvent = 0;

                    __enable_irq();

                    if(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET){
                        interruptCount++;
                    }

                } else {
                    __enable_irq();
                }
            }
        }
    }
}
*/


// Завдання 4 *********************************************************************************
/*
volatile uint32_t interruptCount = 0;

GPIO_PinState lastButtonState = GPIO_PIN_SET;
GPIO_PinState stableButtonState = GPIO_PIN_SET;

uint32_t lastDebounceTime = 0;

void GPIO_Init(){

    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

void SysTick_Handler(void){
    HAL_IncTick();
}

int main(void){

    HAL_Init();
    GPIO_Init();

    while (1){

        GPIO_PinState reading = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);

        if(reading != lastButtonState){
            lastDebounceTime = HAL_GetTick();
        }

        if(HAL_GetTick() - lastDebounceTime >= 50){

            if(reading != stableButtonState){
                stableButtonState = reading;

                if(stableButtonState == GPIO_PIN_RESET){
                    interruptCount++;
                }
            }
        }

        lastButtonState = reading;

        HAL_Delay(5); // опитування кожні 5 мс
    }
}
*/


// Завдання 5 *******************************************************
// Hardware debounce: RC-фільтр 100 нФ + 100 Ом
// Підтягувальний резистор 10 кОм залишається незмінним.

volatile uint32_t interruptCount = 0;

void GPIO_Init(){

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_SYSCFG_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
    GPIO_InitStruct.Pull = GPIO_NOPULL;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);
}

// Callback: рахуємо кожне переривання
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
    if(GPIO_Pin == GPIO_PIN_0){
        interruptCount++;
    }
}

// Обробник переривання
void EXTI0_IRQHandler(void){
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}

int main(void){

    HAL_Init();
    GPIO_Init();

    while (1){

        // Очікуємо переривання від кнопки
    }
}
