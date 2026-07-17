#include "App_Main.h"
#include <stdio.h>
#include "Int_KEY.h"
#include "Int_LED.h"
#include "MyTask.h"

void App_main(void)
{
    // Key_Type kt;
    // while (1)
    // {
    //     // 自定义按键函数，用于获取按键编号
    //     kt = Int_KEY_Scan();
    //     if (kt == KEY1)
    //     {
    //         // 切换LED灯状态
    //         HAL_GPIO_TogglePin(LED_YELLOW_GPIO_Port, LED_YELLOW_Pin);
    //         kt = KEY_NONE;
    //     }
    // }

    MyTask_Start_Work();
}
