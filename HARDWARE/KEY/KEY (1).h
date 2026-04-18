#ifndef _KEY_H_
#define _KEY_H_
#include "stm32f10x.h"
#include	"sys.h"

#define KEY_CLK		RCC_APB2Periph_GPIOB
#define KEY_PIN		(GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3)
#define KEY_PORT	GPIOB

#define Km PBin(0)			//输入
#define Stop_Time PBin(1)			//输入

#define Cost PBin(2)			//输入
#define Car_State PBin(3)			//输入


void KEY_Init(void);
void Out_Init (void);
#endif



