
#include "buzzerTask.h"
#include "cmsis_os.h"
#include "tim.h"

void buzzerTask(void const * argument)
{
	while(1)
	{
		HAL_TIM_PWM_Start(&htim12, TIM_CHANNEL_2);
		TIM12->CCR2 = 30;
	}
}