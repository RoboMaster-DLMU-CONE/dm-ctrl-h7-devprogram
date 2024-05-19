
#include "buzzerTask.h"
#include "cmsis_os.h"
#include "tim.h"

void buzzerTask(void const * argument)
{
	while(1)
	{
		HAL_TIM_PWM_Start(&htim12, TIM_CHANNEL_2);
		// 设置 TIM12 预分频器和计数器的值
		__HAL_TIM_SET_PRESCALER(&htim12, 350);   // 预分频器设置为 107，时钟周期为 108MHz / (107+1) = 1MHz
		__HAL_TIM_SET_AUTORELOAD(&htim12, 999);  // 计数器自动重装值设置为 999，定时周期为 1ms

		TIM12->CCR2 = 200;// 设置 PWM 占空比
	}
}

//#include "buzzerTask.h"
//#include "cmsis_os.h"
//#include "tim.h"

//void buzzerTask(void const * argument)
//{
//    uint16_t currentTone = 50; // 当前音调
//    uint16_t isIncreasing = 0;  // 变化方向，默认为下降
//	uint16_t gradient = 100;  // 渐变值
//	uint16_t minTone = 100;  // 最小音调
//	uint16_t maxTone = 1000 ;  // 最大音调
//	
//    while(1)
//    {
//        HAL_TIM_PWM_Start(&htim12, TIM_CHANNEL_2);
//        // 设置 TIM12 预分频器和计数器的值
//        __HAL_TIM_SET_PRESCALER(&htim12, 107);   // 预分频器设置为 107，时钟周期为 108MHz / (107+1) = 1MHz
//        __HAL_TIM_SET_AUTORELOAD(&htim12, 999);  // 计数器自动重装值设置为 999，定时周期为 1ms

//        TIM12->CCR2 = currentTone; // 设置 PWM 占空比
//		osDelay(500);
//		
//        if (isIncreasing == 0)
//        {
//            currentTone += gradient; // 梯度上升
//        }
//        else
//        {
//            currentTone -= gradient; // 梯度下降
//        }

//        if (currentTone <= minTone || currentTone >= maxTone)
//        {
//            isIncreasing = !isIncreasing; // 切换变化方向
//        }

//    }
//}