#include "stm32f10x.h"                  // Device header
#include "Delay.h"

/****************************矩阵按键对应功能***********************/
//   {'0', '1', '2', '3'}
//   {'4', '5', '6', '7'｝
//   {'8', '9', '*', '.'}
//   {'去皮', '单价', '清除', '复位'}
/*******************************************************************/


/**
	*按键初始化
	**/

void Key_Init(void)
{
	RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);   //上拉输入
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15|GPIO_Pin_14|GPIO_Pin_13|GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructure);   //推挽输出
	
	GPIO_SetBits(GPIOB,GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15);   //设置所有行为高电平
	
}


/**
  * 函    数：矩阵按键扫描，返回按下的按键编号
  * 参    数：无
  * 返 回 值：按键编号（0-15），0xFF表示无按键
  */

uint8_t Key_GetNum(void)
{
	uint8_t Cow;
	uint8_t keyValue = 0xFF;
	
	/*将列逐个设为低电平*/
	for(Cow = 0;Cow < 4;Cow++)
	{
		switch(Cow)
     {
       case 0: 
         GPIO_ResetBits(GPIOB,GPIO_Pin_15);
         GPIO_SetBits(GPIOB,GPIO_Pin_13|GPIO_Pin_12|GPIO_Pin_14);
       break;
       case 1:
				 GPIO_ResetBits(GPIOB,GPIO_Pin_14);
         GPIO_SetBits(GPIOB,GPIO_Pin_13|GPIO_Pin_12|GPIO_Pin_15);
       break;
       case 2:
         GPIO_ResetBits(GPIOB,GPIO_Pin_13);
         GPIO_SetBits(GPIOB,GPIO_Pin_12|GPIO_Pin_15|GPIO_Pin_14);
       break;
			case 3:
         GPIO_ResetBits(GPIOB,GPIO_Pin_12);
         GPIO_SetBits(GPIOB,GPIO_Pin_14|GPIO_Pin_15|GPIO_Pin_13);
       break;
      }
		        
      Delay_us(10);  // 短暂延时
		
		/*扫描所有行*/
		if (GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6) == 0)
			{
        keyValue = Cow * 4 + 0;
				break;
			}
    if (GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5) == 0)
			{
        keyValue = Cow * 4 + 1;
        break;
			}
    if (GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_4) == 0)
			{
        keyValue = Cow * 4 + 2;
        break;
			}
    if (GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_3) == 0) 
			{
        keyValue = Cow * 4 + 3;
        break;
			}	
	}
	
	// 恢复所有行为高电平
	GPIO_SetBits(GPIOB,GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15);  
	
  return keyValue;
	
}





