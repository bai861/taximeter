#ifndef _LED_H_
#define _LED_H_
#include "stm32f10x.h"

#define key_CLK		RCC_APB2Periph_GPIOA
#define key_PIN		(GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6)
#define key_PORT	GPIOB
void KEY_Init(void);

#endif

