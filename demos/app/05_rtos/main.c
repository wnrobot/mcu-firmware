/**
 * @file 05_rtos/main.c —— FreeRTOS 任务/队列 + IWDG 看门狗演示（按开发板适配）
 * @brief 双任务协作：io_task 每 200ms 向队列发计数（并每 1s 翻转板载继电器 K3 做指示）；
 *        print_task 每 1s 收完队列里累积的消息并打印统计（N≈5）。
 *        IWDG 看门狗默认关闭（IWDG_DEMO_ENABLE=0）；改 1 可演示“任务饿死 → IWDG 复位”
 *        （crash_task 3s 后挂起喂狗任务 → 无人喂狗 → 约 1s 复位）。
 *        ★ 演示完务必改回 0，否则板子会周期性复位循环！
 * 接线：USB-C（板载 CH340 → USART1）；无需外设（输出指示用继电器 K3）。
 * 学习要点：FreeRTOS 接管 SysTick/PendSV/SVC；任务创建、队列收发、vTaskDelayUntil。
 */
#include <stdio.h>

#include "gpio.h"
#include "uart.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#define IWDG_DEMO_ENABLE     0     /* 1=演示看门狗复位(危险循环)，0=正常运行 */

/* SVC_Handler / PendSV_Handler / SysTick_Handler 由 FreeRTOS port.c 提供并映射到
 * vPortSVCHandler / vPortPendSVHandler / xPortSysTickHandler，应用无需重复定义。 */

TaskHandle_t g_led_handle = NULL;

static void led_task(void *pv)
{
    QueueHandle_t q = (QueueHandle_t)pv;
    uint32_t n = 0;
    TickType_t last = xTaskGetTickCount();

    for (;;)
    {
        if ((n % 5u) == 0u)          /* 每 5×200ms = 1s 翻转一次继电器(避免频繁动作) */
            OUT_TOGGLE();

        xQueueSend(q, &n, 0u);
        n++;

#if IWDG_DEMO_ENABLE
        IWDG_ReloadCounter();        /* 喂狗：每 200ms 一次(<1.02s) */
#endif
        vTaskDelayUntil(&last, pdMS_TO_TICKS(200));
    }
}

static void print_task(void *pv)
{
    QueueHandle_t q = (QueueHandle_t)pv;
    uint32_t got = 0, n = 0;
    TickType_t last = xTaskGetTickCount();

    for (;;)
    {
        /* 取出“当前已就绪”的所有消息（**非阻塞**：超时给 0）。
         * ★ 常见坑：若写成 xQueueReceive(q, &got, pdMS_TO_TICKS(1000))，
         *   由于生产者 led_task 每 200ms 就投递一条，该调用每次都会在超时前返回成功，
         *   于是 while 条件恒真、永远出不了循环，后面的 printf 一次都不会执行
         *   —— 现象就是“串口只有启动横幅，print_task 没有任何输出”。 */
        while (xQueueReceive(q, &got, 0u) == pdTRUE)
            n++;

        printf("[05_rtos] print_task: received %lu msgs in last 1s\r\n",
               (unsigned long)n);
        n = 0;

        vTaskDelayUntil(&last, pdMS_TO_TICKS(1000));   /* 固定 1s 周期统计 */
    }
}

#if IWDG_DEMO_ENABLE
/* 演示“某任务饿死”：3s 后把喂狗任务挂起，之后无人喂狗 → IWDG 复位 */
static void crash_task(void *pv)
{
    (void)pv;
    vTaskDelay(pdMS_TO_TICKS(3000));
    printf("[05_rtos] crash_task: suspend led_task(喂狗者)! 系统将 ~1s 后 IWDG 复位...\r\n");
    vTaskSuspend(g_led_handle);
    for (;;) vTaskDelay(pdMS_TO_TICKS(1000));
}
#endif

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask; (void)pcTaskName;
    taskDISABLE_INTERRUPTS();
    for (;;);
}

void vApplicationMallocFailedHook(void)
{
    taskDISABLE_INTERRUPTS();
    for (;;);
}

int main(void)
{
    QueueHandle_t q;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
    gpio_init();
    uart1_init();

    printf("\r\n[05_rtos] FreeRTOS demo (tick=%luHz), IWDG_DEMO_ENABLE=%d\r\n",
           (unsigned long)configTICK_RATE_HZ, IWDG_DEMO_ENABLE);

#if IWDG_DEMO_ENABLE
    /* IWDG：LSI~40kHz，Prescaler=32 → 每计数 0.8ms，Reload=1279 → 超时≈1.02s */
    IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);
    IWDG_SetPrescaler(IWDG_Prescaler_32);
    IWDG_SetReload(1279);
    IWDG_ReloadCounter();
    IWDG_Enable();
#endif

    q = xQueueCreate(16, sizeof(uint32_t));

    xTaskCreate(led_task,   "led",   128, (void *)q, 2, &g_led_handle);
    xTaskCreate(print_task, "print", 256, (void *)q, 1, NULL);   /* 栈要够 printf 用 */
#if IWDG_DEMO_ENABLE
    xTaskCreate(crash_task, "crash", 128, NULL, 3, NULL);
#endif

    vTaskStartScheduler();
    for (;;);
}
