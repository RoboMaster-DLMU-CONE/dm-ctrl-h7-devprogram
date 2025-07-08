/*---------------------INCLUDES----------------------*/
#include "ws2812Task.h"
#include "ws2812.h"
#include "cmsis_os.h"
#include "tim.h"
#include "delayticks.h"

/*---------------------VARIABLES---------------------*/
uint8_t r = 0;
uint8_t g = 0;
uint8_t b = 0;

/*---------------------FUNCTIONS---------------------*/
void ws2812Task(void const * argument)
{
	while (1)
	{
	    // WS2812_Ctrl(r, g, b);
        // r++;
        // g += 5;
        // b += 10;
        r=0;g=255;b=0;
        WS2812_Ctrl(r, g, b);
        delay_ticks(1000); // 使用延时函数代替osDelay，避免任务切换失败
        r=255;g=0;b=0;
        WS2812_Ctrl(r, g, b);
        delay_ticks(1000);
        r=0;g=0;b=255;
        WS2812_Ctrl(r, g, b);
        delay_ticks(1000);
        r=0;g=255;b=255;
        WS2812_Ctrl(r, g, b);
        delay_ticks(1000); // 使用延时函数代替osDelay，避免任务切换失败
        r=255;g=255;b=0;
        WS2812_Ctrl(r, g, b);
        delay_ticks(1000);
        r=255;g=0;b=255;
        WS2812_Ctrl(r, g, b);
        delay_ticks(1000);
        // r=255;g=255;b=255;
        // WS2812_Ctrl(r, g, b);
        // delay_ticks(1000);
        // osDelay(1);
        // osDelay(100);
        osDelay(10);//每个任务最后都要写在while里，要不然会导致任务切换失败
	}
	
}
      
    
