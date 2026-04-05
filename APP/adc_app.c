#include "adc_app.h"

#define BUFFER_SIZE 30
#define WINDOW_SIZE_MS 3000

uint32_t dma_buff[2][30];
float adc_value[2];
uint8_t vh_flag = 0;
uint8_t pd_flag = 0;

typedef struct
{
    uint32_t timestamp;  // 时间戳
    uint32_t adc;  // 存储ADC转换结果的变量
} adc_data_t;  // 定义一个结构体类型，用于存储ADC数据和对应的时间戳

adc_data_t buffer[BUFFER_SIZE];  // 环形缓冲区
int buffer_head = 0;  // 环形缓冲区头指针
int buffer_end = 0;  // 环形缓冲区尾指针



// 将ADC值和时间戳添加到环形缓冲区的函数
void add_adc_data(uint32_t adc, uint32_t current_time, adc_data_t *buffer)
{
    buffer[buffer_end].timestamp = current_time;  // 将当前时间戳存储到缓冲区
    buffer[buffer_end].adc = adc;  // 将ADC转换结果存储到缓冲区
    buffer_end = (buffer_end + 1) % BUFFER_SIZE;  // 更新尾指针
    if(buffer_end == buffer_head)  // 如果尾指针追上了头指针，说明缓冲区已满
    {
        buffer_head = (buffer_head + 1) % BUFFER_SIZE;  // 更新头指针，丢弃最旧的数据
    }
    while (current_time - buffer[buffer_head].timestamp > WINDOW_SIZE_MS)  // 移除超过3秒的数据
    {
        buffer_head = (buffer_head + 1) % BUFFER_SIZE;  // 更新头指针，丢弃最旧的数据
    }
}



// 检查ADC值是否发生突变的函数
void check_adc_sudden_change(adc_data_t *buffer, uint16_t *sudden_change_count)
{
    uint32_t f_max = buffer[buffer_head].adc;  // 初始化最大值为缓冲区头部的ADC值
    uint32_t f_min = buffer[buffer_head].adc;  // 初始化最小值为缓冲区头部的ADC值
    int index = buffer_head;  // 从缓冲区头部开始遍历
    while (index != buffer_end)
    {
        if (buffer[index].adc > f_max)  // 更新最大值
        {
            f_max = buffer[index].adc;
        }
        if (buffer[index].adc < f_min)  // 更新最小值
        {
            f_min = buffer[index].adc;
        }
        index = (index + 1) % BUFFER_SIZE;  // 更新索引，循环遍历缓冲区
    }

    uint32_t diff = f_max - f_min;  // 计算最大值和最小值的差值
    if(diff < pd_value)
    {
        pd_flag = 1;  // 如果差值小于设定的阈值，设置pd_flag为1
    }
    else if (pd_flag == 1)  // 如果差值大于等于设定的阈值，并且pd_flag为1，说明发生了突变
    {
        pd_flag = 0;  // 重置pd_flag
        (*sudden_change_count) += 1;  // 增加突变计数 
    }
    
}

void adc_proc(void)  // ADC处理函数，负责读取ADC值、更新环形缓冲区，并检查是否发生突变
{
	adc_value[0] = 0;  // 先清零
    adc_value[1] = 0;
    for(uint8_t i=0;i<30;i++)
    {
        adc_value[0] += (float)dma_buff[0][i];
        adc_value[1] += (float)dma_buff[1][i];
    }

    adc_value[0] = adc_value[0] / 30 ;  //将ADC值转换为电压值，假设使用的是12位ADC，参考电压为3.3V
    adc_value[1] = adc_value[1] / 30 ;

    add_adc_data((int)adc_value[0], HAL_GetTick(), buffer);  // 将当前ADC值和时间戳添加到环形缓冲区

    check_adc_sudden_change(buffer, &vd_value);  // 检查ADC值是否发生突变，并更新突变计数

    if((int)adc_value[1] < ph_value)
    {
        vh_flag = 1;
    }
    else if(vh_flag == 1)
    {
        vh_value++;
        vh_flag = 0;
    }
}
