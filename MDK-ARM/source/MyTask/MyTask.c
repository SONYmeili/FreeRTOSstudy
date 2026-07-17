#include "MyTask.h"
#include <stdio.h>

typedef enum
{
  TASK_PRIORITY_0,
  TASK_PRIORITY_1,
  TASK_PRIORITY_2,
  TASK_PRIORITY_3,
  TASK_PRIORITY_4,
} Task_Priority_t;

void KEY_Task(void *pvParameters);
#define KEY_TASK_NAME "KEY_Task"
#define KEY_TASK_STACK_DEPTH 128
TaskHandle_t KEY_task_handle;

QueueHandle_t queue_handle;


void MyTask_Start_Work(void)
{

  // !xQueueCreate : 创建一个队列
  // !   需要传递2个参数：
  //     第一个参数UBaseType_t uxQueueLength : 队列中容纳数据的条数
  //     第二个参数UBaseType_t uxItemSize : 每一条数据的大小
  // "a"
  queue_handle = xQueueCreate(5, 10); // Max : 5 * 10 = 50 byte


  xTaskCreate(KEY_Task, KEY_TASK_NAME, KEY_TASK_STACK_DEPTH, NULL, TASK_PRIORITY_4, &KEY_task_handle);
  vTaskStartScheduler();
}

void KEY_Task(void *pvParameters)
{
  Key_Type kt = KEY_NONE;
  while (1) {
    kt = Int_KEY_Scan();
    if ( kt == KEY1 ) {
      // 增加(发送)数据
      BaseType_t state = xQueueSend(queue_handle, "a", 1000);
      if (state == pdTRUE) {
        // 数据发送成功
        printf("Add Data Success..\n");
      } else {
        printf("Queue is Full ... Add Data Fail...\n");
      }
      kt = KEY_NONE;
    }

    if ( kt == KEY2 ) {
      // 接收数据
      uint8_t buffer[10] = {0};
      BaseType_t state = xQueueReceive(queue_handle, buffer, 1000);
      if (state == pdTRUE) {
        printf("Get Data Success : %s..\n", buffer);
      } else {
        printf("Queue is Empty ... Get Data Fail...\n");
      }
      kt = KEY_NONE;
    }
  }
}

