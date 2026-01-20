/**
 *******************************************************************************
 * @file  tarot_app_example.c
 * @brief 塔罗牌占卜系统 - 应用层示例代码
 * @note  展示如何在main.c中调用塔罗牌UI
 *******************************************************************************
 */

#include "tarot_lvgl_ui.h"
#include "tarot_lvgl_images.h"
#include "lvgl.h"

/* 如果有RTC，包含RTC头文件 */
// #include "rtc.h"

/*******************************************************************************
 * 示例: 在main()中的调用方式
 ******************************************************************************/

#if 0  /* 示例代码，根据实际项目修改后使用 */

int main(void)
{
    /* 1. 系统初始化 */
    BSP_CLK_Init();      /* 时钟初始化 */
    DDL_DelayMS(10);
    
    /* 2. 外设初始化 */
    BSP_IO_Init();       /* GPIO初始化 */
    LCD_Init();          /* LCD初始化 */
    
    /* 3. LVGL初始化 (假设已有lvgl_init函数) */
    lv_init();
    lv_port_disp_init();    /* 显示接口初始化 */
    // lv_port_indev_init();   /* 输入设备初始化 (如果有触摸) */
    
    /* 4. 塔罗牌UI初始化 */
    TarotUI_Init();
    TarotUI_CreateMainScreen();
    
    /* 5. 执行每日占卜 */
    /* 使用日期作为种子，确保同一天结果相同 */
    uint32_t seed = TarotUI_GenerateDateSeed(2025, 1, 15);  /* 示例日期 */
    TarotUI_DoDailyReading(seed);
    
    /* 6. 更新时间显示 */
    TarotUI_UpdateTime(23, 45);
    
    /* 7. 更新电池显示 */
    TarotUI_UpdateBattery(75);
    
    /* 8. 主循环 */
    while (1)
    {
        lv_timer_handler();  /* LVGL任务处理 */
        DDL_DelayMS(5);
        
        /* 按键处理 */
        // if (button_pressed) {
        //     uint32_t new_seed = get_new_seed();
        //     TarotUI_DoDailyReading(new_seed);
        // }
    }
}

#endif

/*******************************************************************************
 * 按键处理示例
 ******************************************************************************/

/**
 * @brief 按键回调函数示例
 * @param button_id 按键ID (1=左键1, 2=左键2, 3=右键)
 * @param event 事件类型 (0=单击, 1=双击, 2=长按)
 */
void Tarot_OnButtonEvent(uint8_t button_id, uint8_t event)
{
    static uint32_t reading_count = 0;
    
    switch (button_id) {
        case 3:  /* 右键 - 抽签 */
            if (event == 0) {  /* 单击 */
                reading_count++;
                /* 使用当前计数作为种子（测试用）*/
                /* 正式版应使用RTC日期 */
                TarotUI_DoDailyReading(reading_count * 12345);
            }
            break;
            
        case 1:  /* 左键1 */
        case 2:  /* 左键2 */
            /* 其他功能... */
            break;
    }
}

/*******************************************************************************
 * 与RTC集成示例
 ******************************************************************************/

#if 0  /* 如果有RTC模块 */

/**
 * @brief 从RTC获取日期并执行占卜
 */
void Tarot_DoDailyReadingFromRTC(void)
{
    /* 假设有RTC获取函数 */
    uint16_t year;
    uint8_t month, day, hour, minute;
    
    // RTC_GetDateTime(&year, &month, &day, &hour, &minute, NULL);
    
    /* 生成日期种子 */
    uint32_t seed = TarotUI_GenerateDateSeed(year, month, day);
    
    /* 执行占卜 */
    TarotUI_DoDailyReading(seed);
    
    /* 更新时间显示 */
    TarotUI_UpdateTime(hour, minute);
}

#endif

/*******************************************************************************
 * 摇一摇触发示例 (使用DA213加速度传感器)
 ******************************************************************************/

#if 0  /* 如果有加速度传感器 */

#define SHAKE_THRESHOLD     800
#define SHAKE_COUNT_NEED    3
#define SHAKE_TIMEOUT_MS    1500

static struct {
    uint8_t  shake_count;
    uint32_t last_shake_time;
    int16_t  last_magnitude;
} s_shake_detector = {0};

/**
 * @brief 检测摇晃并触发抽签
 * @param acc_x X轴加速度
 * @param acc_y Y轴加速度
 * @param acc_z Z轴加速度
 * @return 1=触发抽签, 0=未触发
 */
uint8_t Tarot_CheckShakeAndDraw(int16_t acc_x, int16_t acc_y, int16_t acc_z)
{
    /* 计算加速度幅值变化 */
    int32_t magnitude = abs(acc_x) + abs(acc_y) + abs(acc_z);
    int32_t delta = abs(magnitude - s_shake_detector.last_magnitude);
    s_shake_detector.last_magnitude = magnitude;
    
    uint32_t now = SysTick_GetTick();
    
    /* 超时重置 */
    if (now - s_shake_detector.last_shake_time > SHAKE_TIMEOUT_MS) {
        s_shake_detector.shake_count = 0;
    }
    
    /* 检测摇晃 */
    if (delta > SHAKE_THRESHOLD) {
        s_shake_detector.shake_count++;
        s_shake_detector.last_shake_time = now;
        
        /* 振动反馈 */
        // Motor_Vibrate(30);
        
        if (s_shake_detector.shake_count >= SHAKE_COUNT_NEED) {
            s_shake_detector.shake_count = 0;
            
            /* 触发抽签 */
            uint32_t seed = now ^ 0x5A5A5A5A;
            TarotUI_DoDailyReading(seed);
            
            /* 强振动反馈 */
            // Motor_Vibrate(100);
            
            return 1;
        }
    }
    
    return 0;
}

#endif
