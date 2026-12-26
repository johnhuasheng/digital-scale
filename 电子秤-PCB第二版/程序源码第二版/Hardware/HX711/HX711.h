#ifndef __HX711_H
#define __HX711_H
#include "Stdint.h"

void HX711_Init(void);  //HX711初始化
uint32_t HX711_Read(void);  //读取AD值
uint32_t Get_Maopi(void);   //获取空载质量
float Get_Weight(void);   //获取物体质量

#endif

