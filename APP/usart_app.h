#ifndef USART_APP_H
#define USART_APP_H

#include "bsp_system.h"
void uart_proc(void);
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);

#endif
