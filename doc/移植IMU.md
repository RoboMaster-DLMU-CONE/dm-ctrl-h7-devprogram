

BMI088：

| 版本/对应引脚        | 加热           | SPI                 | INT(1-Accel 3-Gyro)              | CSB1           | CSB2           |
| -------------------- | -------------- | ------------------- | -------------------------------- | -------------- | -------------- |
| Basic_framework(C板) | TIM10_CH1(PF6) | SPI1(CLK MOSI MISO) | INT1(Accel) INT3(GYRO)           | CS1_Accel(PA4) | CS1_Gyro(PB0)  |
| Test(mc02)           | TIM3_CH4(PB1)  | SPI2(CLK MOSI MISO) | INT1(PE10 ACCEL) INT3(PE12 GYRO) | SPI2_CS0(PC00) | SPI2_CS1(PC03) |

BMI088Middleware.c