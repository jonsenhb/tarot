/**
 *******************************************************************************
 * @file  tarot_lvgl_ui.h
 * @brief 塔罗牌占卜系统 - LVGL UI界面头文件 (优化版)
 *******************************************************************************
 */

 #ifndef __TAROT_LVGL_UI_H
 #define __TAROT_LVGL_UI_H
 
 #include "lvgl.h"
 #include <stdint.h>
 #include <stdbool.h>
 
 /*******************************************************************************
  * 塔罗牌常量
  ******************************************************************************/
 
 #define TAROT_CARD_TOTAL_COUNT      78      /* 塔罗牌总数 (大阿卡纳22 + 小阿卡纳56) */
 #define TAROT_CARD_AVAILABLE_COUNT  78      /* 可用牌数 (78张完整牌组) */
 #define LUCKY_COLOR_COUNT           11
 
 /*******************************************************************************
  * Flash存储计算 (78张塔罗牌)
  * 
  * 每张牌: 64 x 96 像素, RGB565 格式
  * 每张大小: 64 * 96 * 2 = 12,288 字节 ≈ 12KB
  * 78张牌总计: 78 * 12KB = 936KB ≈ 0.9MB
  * 
  * 如果增大分辨率:
  * - 80x120: 78 * 19KB ≈ 1.5MB
  * - 100x150: 78 * 30KB ≈ 2.3MB
  * - 120x180: 78 * 43KB ≈ 3.3MB
  * 
  * 16MB Flash 完全足够!
  ******************************************************************************/
 
 /*******************************************************************************
  * 数据类型定义
  ******************************************************************************/
 
 /* 幸运颜色信息 */
 typedef struct {
     lv_color_t color;
     const char* name;
 } lucky_color_info_t;
 
 /* 牌名称 */
 typedef struct {
     const char* name_en;
     const char* name_cn;
 } tarot_card_name_t;
 
 /* 每日运势数据 */
 typedef struct {
     uint8_t card_ids[3];        /* 抽到的三张牌ID */
     bool reversed[3];           /* 是否逆位 */
     uint8_t health_score;       /* 健康运 0-100 */
     uint8_t wealth_score;       /* 财富运 0-100 */
     uint8_t love_score;         /* 爱情运 0-100 */
     uint8_t spirit_score;       /* 灵力运 0-100 */
     uint8_t keyword_idx;        /* 关键词索引 */
     uint8_t lucky_numbers[3];   /* 幸运数字 */
     uint8_t lucky_color_idx;    /* 幸运颜色索引 */
 } daily_fortune_t;
 
 /* UI对象集合 */
 typedef struct {
     lv_obj_t* screen;               /* 主屏幕 */
     lv_obj_t* bg_img;               /* 背景图 */
     
     /* 状态栏 */
     lv_obj_t* time_label;           /* 日期显示 (月/日) */
     lv_obj_t* battery_cont;         /* 电池容器 */
     
     /* 塔罗牌轮播 - 三张牌同时可见 */
     lv_obj_t* card_imgs[3];         /* 三张牌图像 */
     lv_obj_t* card_borders[3];      /* 保留兼容性，不再使用 */
     lv_obj_t* carousel_dots[3];     /* 轮播指示点 */
     
     /* 信息显示 */
     lv_obj_t* keyword_label;        /* 关键词 */
     
     /* 进度条 */
     lv_obj_t* health_icon;
     lv_obj_t* health_bar;
     lv_obj_t* wealth_icon;
     lv_obj_t* wealth_bar;
     lv_obj_t* love_icon;
     lv_obj_t* love_bar;
     lv_obj_t* spirit_icon;
     lv_obj_t* spirit_bar;
     
     /* 底部信息 */
     lv_obj_t* lucky_num_label;      /* 幸运数字 */
     lv_obj_t* lucky_color_box;      /* 幸运颜色色块 */
     lv_obj_t* lucky_color_label;    /* 幸运颜色名称 */
     
 } tarot_ui_objects_t;
 
 /*******************************************************************************
  * 全局变量声明
  ******************************************************************************/
 
 extern tarot_ui_objects_t g_tarot_ui;
 extern daily_fortune_t g_current_fortune;
 
 /*******************************************************************************
  * 函数声明
  ******************************************************************************/
 
 /**
  * @brief 初始化塔罗牌UI系统
  */
 void TarotUI_Init(void);
 
 /**
  * @brief 创建主界面
  */
 void TarotUI_CreateMainScreen(void);
 
 /**
  * @brief 根据日期生成种子
  */
 uint32_t TarotUI_GenerateDateSeed(uint16_t year, uint8_t month, uint8_t day);
 
 /**
  * @brief 执行每日占卜
  * @param seed 随机种子 (可用日期生成)
  */
 void TarotUI_DoDailyReading(uint32_t seed);
 
 /**
  * @brief 显示占卜结果
  */
 void TarotUI_ShowResult(const daily_fortune_t* fortune);
 
 /**
  * @brief 更新日期显示 (月/日格式)
  */
 void TarotUI_UpdateDate(uint8_t month, uint8_t day);
 
 /**
  * @brief 更新时间显示 (保留兼容性, 内部调用UpdateDate)
  */
 void TarotUI_UpdateTime(uint8_t hour, uint8_t minute);
 
 /**
  * @brief 更新电池显示
  */
 void TarotUI_UpdateBattery(uint8_t percent);
 
 /**
  * @brief 获取关键词
  */
 const char* TarotUI_GetKeyword(uint8_t idx);
 
 /**
  * @brief 获取牌名称
  */
 const char* TarotUI_GetCardName(uint8_t card_id);
 
 /**
  * @brief 获取幸运颜色信息
  */
 const lucky_color_info_t* TarotUI_GetLuckyColor(uint8_t idx);
 
 /*******************************************************************************
  * 轮播控制函数
  ******************************************************************************/
 
 /**
  * @brief 启动自动轮播
  */
 void TarotUI_StartCarousel(void);
 
 /**
  * @brief 停止自动轮播
  */
 void TarotUI_StopCarousel(void);
 
 /**
  * @brief 手动切换到下一张牌
  */
 void TarotUI_CarouselNext(void);
 
 /**
  * @brief 手动切换到上一张牌
  */
 void TarotUI_CarouselPrev(void);
 
 #endif /* __TAROT_LVGL_UI_H */