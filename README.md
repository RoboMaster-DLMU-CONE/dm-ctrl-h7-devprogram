# 达妙MC02开发板FreeRTOS摸索进展
1.基础功能：
- 蜂鸣器 √
- 定时器 √
- WS2812 √
- 串口
- CAN通信
- 

motor control task still not inited

#注意事项：
CubeMX生成时会覆盖portmacro.h文件，请自行修改回带有头文件的版本。

change be like this:

```c
#ifndef PORTMACRO_H
#define PORTMACRO_H

#include "FreeRTOS.h"
#include "FreeRTOSConfig.h"//这两行要添加的

#ifdef __cplusplus
extern "C" {
#endif
```