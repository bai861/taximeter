/****************************
           初始化配置
*****************************/

#include "KEY.h"
#include "stm32f10x.h"
# include "stm32f10x_gpio.h"
void KEY_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;//定义一个变量
	
	//第一步： 使能KEY端口-GPIOA时钟
	RCC_APB2PeriphClockCmd(KEY_CLK,ENABLE);
	
	//第二步：配置端口的工作模式并初始化
	GPIO_InitStructure.GPIO_Mode= GPIO_Mode_IPU;     //模式：上拉输入
	GPIO_InitStructure.GPIO_Pin=KEY_PIN;             //IO口：8
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_10MHz;     //速度：10M
	GPIO_Init(KEY_PORT,&GPIO_InitStructure);               //初始化GPIO
	//第三步：配置端口默认电平
}
