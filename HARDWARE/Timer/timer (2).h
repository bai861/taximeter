
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _TIMER_H_
#define _TIMER_H_
  
/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "key.h"
#include "delay.h"
extern u8 count_ms;
void TIM2_Int_Init(u16 arr, u16 psc) ; 
void TIM3_Init(u16 arr,u16 psc);
// 
#endif
