#include "cli.h"
#include "main.h"
#include <stdio.h>
#include "string.h"
static UART_HandleTypeDef *cli_uart = NULL;
static osMessageQueueId_t horizontalQueue = NULL;
static osMessageQueueId_t verticalQueue = NULL;
static uint16_t horizontalPulseTime = PWM_TIMER_PERIOD / 2;
static uint16_t verticalPulseTime = PWM_TIMER_PERIOD / 2;
/**
    * @brief move the cursor to a specific line and print a string 
    * @param row: row number 
    * @param col: column number 
    * @param str: string which gets printed to the CLI 
    * @retval None    
 */
void move_print(int row, int col, const char* str)
{
    static char command[8];
    int length = snprintf(command, sizeof(command), "\033[%d;%dH", row, col);
    if (length > 0) {
        HAL_UART_Transmit(cli_uart, (uint8_t *)command, (uint16_t)length, 10U);
    }

    HAL_UART_Transmit(cli_uart, (uint8_t *)str, strlen(str), 10U);
}
/**
    * @brief clear the specified line 
    * @param row: row number 
    * @retval None    
 */
void clear_line(int row)
{
    move_print(row, 0,"");
    const char clear[] = "\033[2K";
    HAL_UART_Transmit(cli_uart, (uint8_t *)clear, sizeof(clear) - 1U, 10U);
}


/**
  * @brief CLI initilization code which runs on boot. captures required queues, uart handle and prints the base TUI to the terminal
  * @retval None
  */
void CLI_Init(UART_HandleTypeDef *uart, osMessageQueueId_t horizontalQueueHandle,osMessageQueueId_t verticalQueueHandle)
{
    // add screen clear + UI like lab 5
    cli_uart = uart;
    horizontalQueue = horizontalQueueHandle;
    verticalQueue = verticalQueueHandle;
    static const char message[] = "\033[2J\033[H horizontal / vertical angle:";
    HAL_UART_Transmit(cli_uart, (uint8_t *)message,
                      sizeof(message) - 1U, 100U);
}
/**
  * @brief This function handles user control, it provides the interface for the user to send movement commands over USART to the controller
  * @retval None
  */
void CLI_Task(void)
{
    uint8_t ch;
    static int horizAngle = 70;
    static int vertAngle = 70;

    if (cli_uart == NULL) {
        return;
    }

    if (HAL_UART_Receive(cli_uart, &ch, 1U, 10U) == HAL_OK) {

        osMessageQueueId_t outputQueue = NULL;
        uint16_t *pulseTime = NULL;
        int increase = 0;

        if (ch == 'd') {
            outputQueue = horizontalQueue;
            pulseTime = &horizontalPulseTime;
            increase = 1;
        } else if (ch == 'a') {
            outputQueue = horizontalQueue;
            pulseTime = &horizontalPulseTime;
            increase = 0;
        } else if (ch == 'w') {
            outputQueue = verticalQueue;
            pulseTime = &verticalPulseTime;
            increase = 1;
        } else if (ch == 's') {
            outputQueue = verticalQueue;
            pulseTime = &verticalPulseTime;
            increase = 0;
        } else {
            return;
        }

        uint16_t updatedPulseTime = *pulseTime;
        if (increase && *pulseTime <= PWM_TIMER_PERIOD - PWM_TIMER_STEP) {
            updatedPulseTime += PWM_TIMER_STEP;
        } else if (!increase &&
                   *pulseTime >= PWM_TIMER_MIN + PWM_TIMER_STEP) {
            updatedPulseTime -= PWM_TIMER_STEP;
        }

        if (updatedPulseTime == *pulseTime) {
            return;
        }

        if (osMessageQueuePut(outputQueue, &updatedPulseTime, 0U, 0U) == osOK) {
            *pulseTime = updatedPulseTime;

            char buf[8];
            if (ch == 'a' || ch == 'd') {
                horizAngle += increase ? 10 : -10;
                snprintf(buf, sizeof(buf), "H: %d  ", horizAngle);
                move_print(2, 1, buf);
            } else {
                vertAngle += increase ? 10 : -10;
                snprintf(buf, sizeof(buf), "V: %d  ", vertAngle);
                move_print(3, 1, buf);
            }
        }
    }
}