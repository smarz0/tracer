#ifndef CLI_H
#define CLI_H
#include "cmsis_os.h"
#include "stm32f1xx_hal.h"
#include "main.h"

void CLI_Init(UART_HandleTypeDef *uart,
              osMessageQueueId_t horizontalQueue,
              osMessageQueueId_t verticalQueue);
void CLI_Task(void);

#endif 
