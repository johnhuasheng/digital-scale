#include "stm32f10x.h"                  // Device header

/**
	*蜂鸣器初始化
	**/
	
void Buzzer_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);   //推挽输出
	
	GPIO_SetBits(GPIOA,GPIO_Pin_2);    //默认关闭蜂鸣器
}

/**
	*开启蜂鸣器
	**/

void Buzzer_ON(void)
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_2);    
}

/**
	*关闭蜂鸣器
	**/
void Buzzer_OFF(void)
{
	GPIO_SetBits(GPIOA,GPIO_Pin_2);  
}

