/**
 *******************************************************************************
 * @file  tarot_lvgl_ui.h
 * @brief 塔罗牌占卜系统 - LVGL UI界面头文件
 * @note  参考 Daily Augury 设计图实现像素风格界面
 *******************************************************************************
 */
#ifndef __TAROT_LVGL_UI_H__
#define __TAROT_LVGL_UI_H__

#include "lvgl.h"
#include <stdbool.h>
#include <stdint.h>

/*******************************************************************************
 * 屏幕尺寸定义
 ******************************************************************************/

#define SCREEN_WIDTH        240
#define SCREEN_HEIGHT       320

/*******************************************************************************
 * 颜色定义 (RGB565)
 ******************************************************************************/

/* 背景色 */
#define COLOR_BG_BLACK      lv_color_hex(0x000000)
#define COLOR_BG_DARK_BLUE  lv_color_hex(0x080820)

/* 主题色 */
#define COLOR_WHITE         lv_color_hex(0xFFFFFF)
#define COLOR_CYAN          lv_color_hex(0x00FFFF)
#define COLOR_PURPLE        lv_color_hex(0x8000FF)
#define COLOR_PURPLE_GLOW   lv_color_hex(0x9933FF)
#define COLOR_GRAY          lv_color_hex(0x808080)
#define COLOR_DARK_GRAY     lv_color_hex(0x404040)

/* 进度条颜色 */
#define COLOR_HEALTH_RED    lv_color_hex(0xFF3366)
#define COLOR_WEALTH_GOLD   lv_color_hex(0xFFD700)
#define COLOR_LOVE_PINK     lv_color_hex(0xFF99CC)
#define COLOR_SPIRIT_PURPLE lv_color_hex(0xCC66FF)
#define COLOR_BAR_EMPTY     lv_color_hex(0x333366)

/* 幸运颜色数组 */
#define LUCKY_COLOR_COUNT   11

/*******************************************************************************
 * 塔罗牌数据结构
 ******************************************************************************/

/* 塔罗牌枚举 */
typedef enum {
    TAROT_THE_FOOL = 0,
    TAROT_THE_MAGICIAN,
    TAROT_HIGH_PRIESTESS,
    /* 后续可扩展... */
    TAROT_CARD_AVAILABLE_COUNT = 3,  /* 当前可用牌数 */
    TAROT_CARD_TOTAL_COUNT = 22,     /* 总共22张大阿卡纳 */
} tarot_card_id_t;

/* 牌的名称 */
typedef struct {
    const char* name_en;
    const char* name_cn;
} tarot_card_name_t;

/* 幸运颜色 */
typedef struct {
    lv_color_t  color;
    const char* name;
} lucky_color_info_t;

/* 每日占卜结果 */
typedef struct {
    /* 三张牌 */
    uint8_t     card_ids[3];
    bool        reversed[3];        /* 是否逆位 */
    
    /* 属性分数 0-100 */
    uint8_t     health_score;
    uint8_t     wealth_score;
    uint8_t     love_score;
    uint8_t     spirit_score;
    
    /* 关键词索引 */
    uint8_t     keyword_idx;
    
    /* 幸运数字 */
    uint8_t     lucky_numbers[3];
    
    /* 幸运颜色索引 */
    uint8_t     lucky_color_idx;
    
} daily_fortune_t;

/*******************************************************************************
 * UI对象结构 (方便后续更新)
 ******************************************************************************/

typedef struct {
    lv_obj_t* screen;           /* 主屏幕 */
    lv_obj_t* bg_img;           /* 背景图 */
    
    /* 状态栏 */
    lv_obj_t* time_label;       /* 时间标签 */
    lv_obj_t* title_label;      /* 标题 */
    lv_obj_t* battery_cont;     /* 电池容器 */
    
    /* 塔罗牌区域 */
    lv_obj_t* card_imgs[3];     /* 三张牌的图像对象 */
    lv_obj_t* card_borders[3];  /* 牌边框 */
    lv_obj_t* card_names[3];    /* 牌名称 */
    
    /* 关键词 */
    lv_obj_t* keyword_label;
    
    /* 进度条 */
    lv_obj_t* health_bar;
    lv_obj_t* wealth_bar;
    lv_obj_t* love_bar;
    lv_obj_t* spirit_bar;
    lv_obj_t* health_icon;
    lv_obj_t* wealth_icon;
    lv_obj_t* love_icon;
    lv_obj_t* spirit_icon;
    
    /* 底部信息 */
    lv_obj_t* lucky_num_label;
    lv_obj_t* lucky_color_box;
    lv_obj_t* lucky_color_label;
    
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
 * @brief 初始化塔罗牌UI
 * @note  需要在LVGL初始化之后调用
 */
void TarotUI_Init(void);

/**
 * @brief 创建每日占卜主界面
 */
void TarotUI_CreateMainScreen(void);

/**
 * @brief 执行每日占卜并显示结果
 * @param seed 随机种子 (可用日期生成)
 */
void TarotUI_DoDailyReading(uint32_t seed);

/**
 * @brief 更新时间显示
 * @param hour   小时 (0-23)
 * @param minute 分钟 (0-59)
 */
void TarotUI_UpdateTime(uint8_t hour, uint8_t minute);

/**
 * @brief 更新电池电量显示
 * @param percent 电量百分比 (0-100)
 */
void TarotUI_UpdateBattery(uint8_t percent);

/**
 * @brief 显示占卜结果
 * @param fortune 占卜结果数据
 */
void TarotUI_ShowResult(const daily_fortune_t* fortune);

/**
 * @brief 翻牌动画 (逐张显示)
 * @param card_idx 牌索引 (0-2)
 */
void TarotUI_AnimRevealCard(uint8_t card_idx);

/**
 * @brief 生成日期种子
 * @param year  年份
 * @param month 月份 (1-12)
 * @param day   日期 (1-31)
 * @return 种子值
 */
uint32_t TarotUI_GenerateDateSeed(uint16_t year, uint8_t month, uint8_t day);

/**
 * @brief 获取关键词字符串
 * @param idx 关键词索引
 * @return 关键词字符串
 */
const char* TarotUI_GetKeyword(uint8_t idx);

/**
 * @brief 获取牌名称
 * @param card_id 牌ID
 * @return 牌名称字符串 (英文)
 */
const char* TarotUI_GetCardName(uint8_t card_id);

/**
 * @brief 获取幸运颜色信息
 * @param idx 颜色索引
 * @return 颜色信息指针
 */
const lucky_color_info_t* TarotUI_GetLuckyColor(uint8_t idx);

#endif /* __TAROT_LVGL_UI_H__ */
