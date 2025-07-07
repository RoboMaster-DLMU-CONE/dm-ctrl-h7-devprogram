/*---------------------INCLUDES----------------------*/
#include "ws2812Task.h"
#include "ws2812.h"
#include "cmsis_os.h"
#include "tim.h"
#include "delayticks.h"

/*---------------------VARIABLES---------------------*/
uint8_t r = 1;
uint8_t g = 1;
uint8_t b = 1;

/*---------------------FUNCTIONS---------------------*/
void ws2812Task(void const * argument)
{
	while (1)
	{
	    WS2812_Ctrl(r, g, b);
        r++;
        g += 5;
        b += 10;
        osDelay(1);
        r++;g++;b++;
        osDelay(100);
        osDelay(10);//每个任务最后都要写在while里，要不然会导致任务切换失败
	}
	
}
      
    
