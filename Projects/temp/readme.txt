================================================================================
                                样例使用说明
                             Sample Description
================================================================================
功能描述：
此样例演示了STK板上的按键、LED灯、打印等功能。

Function descriptions:
This sample demonstrates the functionality of buttons, LED lights, and printing on
the STK board.

================================================================================
测试环境：
测试用板：PY32H859_STK
MDK版本： 6.22
IAR版本： 9.20
GCC版本：GNU Arm Embedded Toolchain 10.3-2021.10

Test environment:
Test board: PY32H859_STK
MDK Version: 6.22
IAR Version: 9.20
GCC Version: GNU Arm Embedded Toolchain 10.3-2021.10
================================================================================
使用步骤：
1. 编译并下载程序；
2. 按下按键，调试助手打印：print test；并且LED灯闪烁

Example execution steps:
1.Compile and download the program.
2.Press the button, and the debug assistant will print "print test", while 
the LED blinks.

================================================================================
注意事项：
通过USB转TTL模块连接PC与STK板,STK板与USB转TTL模块的连线方式如下；
@PrintfConfigStart
STK板        USB转TTL模块
PC10(TX)  -->  RX
PC11(RX)  -->  TX
GND       -->  GND
UART配置为波特率115200，数据位8，停止位1，校验位None
@PrintfConfigEnd

Notes:
Connect the PC to the STK board through the USB to TTL module, and the connection
method between the STK board and the USB to TTL module is as follows:
@PrintfConfigStart
STK board USB to TTL module
PC10(TX)  -->  RX
PC11(RX)  -->  TX
GND       -->  GND
UART is configured as BaudRate 115200, data bit 8, stop bit 1, and parity None.
@PrintfConfigEnd
================================================================================