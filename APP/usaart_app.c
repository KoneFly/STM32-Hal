#include "usart_app.h"

ringbuffer_t usart_rb; //定义一个全局的环形缓冲区变量，用于存储接收到的数据
uint8_t usart_read_buffer[128]; //定义一个缓冲区数组，用于从环形缓冲区中读取数据

/*串口接收完成回调函数，每接收一个字节就会调用一次该函数，在该函数中记录当前系统时间戳，
并将接收到的数据存储到uart_rx_buffer数组中，同时更新uart_rx_index索引，
以便下次接收数据时存储到正确的位置。最后再次调用HAL_UART_Receive_IT函数，
准备接收下一个字节的数据。*/
//  void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
// {
//     if (huart->Instance == USART1)
//     {
//         uart_rx_ticks = HAL_GetTick();
//         uart_rx_index++;
//         HAL_UART_Receive_IT(&huart1, &uart_rx_buffer[uart_rx_index], 1);

//     }
// }



void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    printf("dma data:%s\n", uart_rx_dma_buffer); //打印接收到的数据 
    if(!ringbuffer_is_full(&usart_rb)) //如果环形缓冲区未满
    {
        ringbuffer_write(&usart_rb, uart_rx_dma_buffer, Size); //将DMA接收缓冲区中的数据写入环形缓冲区
    }
    memset(uart_rx_dma_buffer, 0, sizeof(uart_rx_dma_buffer)); //清空DMA接收缓冲区
}


//串口处理函数，在主循环中调用该函数，检查是否有新的数据接收完成，如果有则进行相应的处理。
void uart_proc(void)
{
    // if(uart_rx_index == 0) return;

    // if(HAL_GetTick() - uart_rx_ticks > 100) //如果距离上次接收数据已经超过100ms，认为本次接收完成
    // {
    //     printf("uart data:%s\n", uart_rx_buffer); //打印接收到的数据
    //     memset(uart_rx_buffer, 0, sizeof(uart_rx_buffer)); //清空接收缓冲区
    //     uart_rx_index = 0; //重置索引，准备接收下一次数据
    //     huart1.pRxBuffPtr = uart_rx_buffer; //重置接收缓冲区指针
    // }

    if(ringbuffer_is_empty(&usart_rb)) return; //如果环形缓冲区为空，直接返回

    ringbuffer_read(&usart_rb, usart_read_buffer, usart_rb.itemCount); //从环形缓冲区中读取数据到usart_read_buffer数组中

    uint16_t value = 0;
    uint16_t *p = NULL;
    if(sscanf((const char*)usart_read_buffer, "$PD(%hu)", &value) == 1) //尝试从读取到的数据中解析出一个无符号短整数
    {
        p = &pd_value; //如果解析成功，将解析出的值的地址赋给指针p
    }
    else if(sscanf((const char*)usart_read_buffer, "$PH(%hu)", &value) == 1)
    {
        p = &ph_value; //如果解析成功，将解析出的值的地址赋给指针p
    }

    if(p != NULL) //如果成功解析出值
    {
        if(value <= 4096) //如果解析出的值在合理范围内
        {
            *p = value; //将解析出的值赋给对应的全局变量
        }
    }
    
    printf("ringbuffer data:%s\n", usart_read_buffer); //打印接收到的数据

    memset(usart_read_buffer, 0, sizeof(uint8_t)*128); //清空读取缓冲区
}
