/****************************
           初始化配置
*****************************/

#include "LED.h"
#include "stm32f10x.h"

void LED_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;//定义一个变量
	
	//第一步： 使能LED端口-GPIOA时钟
	RCC_APB2PeriphClockCmd(LED_CLK,ENABLE);
	
	//第二步：配置端口的工作模式并初始化
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;     //模式：推挽输出
	GPIO_InitStructure.GPIO_Pin=LED_PIN;             //IO口：8
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_10MHz;     //速度：10M
	GPIO_Init(LED_PORT,&GPIO_InitStructure);               //初始化GPIO
	//第三步：配置端口默认电平
	GPIO_ResetBits(LED_PORT,LED_PIN);   //A8输出低电平
}



