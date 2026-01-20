/**
 *******************************************************************************
 * @file  tarot_icons.c
 * @brief 塔罗牌UI - 像素风格图标数据
 * @note  16x16 RGB565图标
 *******************************************************************************
 */

#include "tarot_icons.h"

/*******************************************************************************
 * 颜色定义 (RGB565)
 ******************************************************************************/

#define C_TRANS     0x0000  /* 透明/黑色 */
#define C_RED       0xF800  /* 红色 */
#define C_PINK      0xFBE0  /* 粉色 */
#define C_GOLD      0xFEA0  /* 金色 */
#define C_YELLOW    0xFFE0  /* 黄色 */
#define C_PURPLE    0x780F  /* 紫色 */
#define C_CYAN      0x07FF  /* 青色 */
#define C_WHITE     0xFFFF  /* 白色 */
#define C_GRAY      0x8410  /* 灰色 */

/*******************************************************************************
 * 心形图标 (16x16) - 健康
 * 颜色: 红色/粉色渐变
 ******************************************************************************/

static const uint16_t icon_heart_data[256] = {
    /* 行 0 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    /* 行 1 */
    C_TRANS, C_TRANS, C_PINK,  C_PINK,  C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_PINK,  C_PINK,  C_TRANS, C_TRANS,
    /* 行 2 */
    C_TRANS, C_PINK,  C_RED,   C_RED,   C_PINK,  C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_PINK,  C_RED,   C_RED,   C_PINK,  C_TRANS,
    /* 行 3 */
    C_TRANS, C_RED,   C_RED,   C_RED,   C_RED,   C_PINK,  C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_PINK,  C_RED,   C_RED,   C_RED,   C_RED,   C_TRANS,
    /* 行 4 */
    C_TRANS, C_RED,   C_RED,   C_RED,   C_RED,   C_RED,   C_PINK,  C_TRANS,
    C_TRANS, C_PINK,  C_RED,   C_RED,   C_RED,   C_RED,   C_RED,   C_TRANS,
    /* 行 5 */
    C_TRANS, C_RED,   C_RED,   C_RED,   C_RED,   C_RED,   C_RED,   C_PINK,
    C_PINK,  C_RED,   C_RED,   C_RED,   C_RED,   C_RED,   C_RED,   C_TRANS,
    /* 行 6 */
    C_TRANS, C_RED,   C_RED,   C_RED,   C_RED,   C_RED,   C_RED,   C_RED,
    C_RED,   C_RED,   C_RED,   C_RED,   C_RED,   C_RED,   C_RED,   C_TRANS,
    /* 行 7 */
    C_TRANS, C_PINK,  C_RED,   C_RED,   C_RED,   C_RED,   C_RED,   C_RED,
    C_RED,   C_RED,   C_RED,   C_RED,   C_RED,   C_RED,   C_PINK,  C_TRANS,
    /* 行 8 */
    C_TRANS, C_TRANS, C_PINK,  C_RED,   C_RED,   C_RED,   C_RED,   C_RED,
    C_RED,   C_RED,   C_RED,   C_RED,   C_RED,   C_PINK,  C_TRANS, C_TRANS,
    /* 行 9 */
    C_TRANS, C_TRANS, C_TRANS, C_PINK,  C_RED,   C_RED,   C_RED,   C_RED,
    C_RED,   C_RED,   C_RED,   C_RED,   C_PINK,  C_TRANS, C_TRANS, C_TRANS,
    /* 行 10 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_PINK,  C_RED,   C_RED,   C_RED,
    C_RED,   C_RED,   C_RED,   C_PINK,  C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    /* 行 11 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_PINK,  C_RED,   C_RED,
    C_RED,   C_RED,   C_PINK,  C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    /* 行 12 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_PINK,  C_RED,
    C_RED,   C_PINK,  C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    /* 行 13 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_PINK,
    C_PINK,  C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    /* 行 14-15 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
};

const lv_img_dsc_t icon_heart = {
    .header = {
        .cf = LV_IMG_CF_TRUE_COLOR,
        .always_zero = 0,
        .reserved = 0,
        .w = ICON_WIDTH,
        .h = ICON_HEIGHT,
    },
    .data_size = ICON_WIDTH * ICON_HEIGHT * 2,
    .data = (const uint8_t*)icon_heart_data,
};

/*******************************************************************************
 * 金币图标 (16x16) - 财富
 * 颜色: 金色/黄色
 ******************************************************************************/

static const uint16_t icon_coin_data[256] = {
    /* 行 0-1 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_YELLOW,C_YELLOW,C_YELLOW,
    C_YELLOW,C_YELLOW,C_YELLOW,C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    /* 行 2-3 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_YELLOW,C_GOLD,  C_GOLD,  C_GOLD,
    C_GOLD,  C_GOLD,  C_GOLD,  C_YELLOW,C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_YELLOW,C_GOLD,  C_GOLD,  C_GOLD,  C_GOLD,
    C_GOLD,  C_GOLD,  C_GOLD,  C_GOLD,  C_YELLOW,C_TRANS, C_TRANS, C_TRANS,
    /* 行 4-5 */
    C_TRANS, C_TRANS, C_YELLOW,C_GOLD,  C_GOLD,  C_GOLD,  C_YELLOW,C_YELLOW,
    C_YELLOW,C_YELLOW,C_GOLD,  C_GOLD,  C_GOLD,  C_YELLOW,C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_YELLOW,C_GOLD,  C_GOLD,  C_YELLOW,C_TRANS, C_GOLD,
    C_GOLD,  C_TRANS, C_YELLOW,C_GOLD,  C_GOLD,  C_YELLOW,C_TRANS, C_TRANS,
    /* 行 6-7 */
    C_TRANS, C_TRANS, C_YELLOW,C_GOLD,  C_GOLD,  C_YELLOW,C_GOLD,  C_GOLD,
    C_GOLD,  C_GOLD,  C_YELLOW,C_GOLD,  C_GOLD,  C_YELLOW,C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_YELLOW,C_GOLD,  C_GOLD,  C_YELLOW,C_GOLD,  C_GOLD,
    C_GOLD,  C_GOLD,  C_YELLOW,C_GOLD,  C_GOLD,  C_YELLOW,C_TRANS, C_TRANS,
    /* 行 8-9 */
    C_TRANS, C_TRANS, C_YELLOW,C_GOLD,  C_GOLD,  C_YELLOW,C_GOLD,  C_GOLD,
    C_GOLD,  C_GOLD,  C_YELLOW,C_GOLD,  C_GOLD,  C_YELLOW,C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_YELLOW,C_GOLD,  C_GOLD,  C_YELLOW,C_TRANS, C_GOLD,
    C_GOLD,  C_TRANS, C_YELLOW,C_GOLD,  C_GOLD,  C_YELLOW,C_TRANS, C_TRANS,
    /* 行 10-11 */
    C_TRANS, C_TRANS, C_YELLOW,C_GOLD,  C_GOLD,  C_GOLD,  C_YELLOW,C_YELLOW,
    C_YELLOW,C_YELLOW,C_GOLD,  C_GOLD,  C_GOLD,  C_YELLOW,C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_YELLOW,C_GOLD,  C_GOLD,  C_GOLD,  C_GOLD,
    C_GOLD,  C_GOLD,  C_GOLD,  C_GOLD,  C_YELLOW,C_TRANS, C_TRANS, C_TRANS,
    /* 行 12-13 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_YELLOW,C_GOLD,  C_GOLD,  C_GOLD,
    C_GOLD,  C_GOLD,  C_GOLD,  C_YELLOW,C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_YELLOW,C_YELLOW,C_YELLOW,
    C_YELLOW,C_YELLOW,C_YELLOW,C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    /* 行 14-15 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
};

const lv_img_dsc_t icon_coin = {
    .header = {
        .cf = LV_IMG_CF_TRUE_COLOR,
        .always_zero = 0,
        .reserved = 0,
        .w = ICON_WIDTH,
        .h = ICON_HEIGHT,
    },
    .data_size = ICON_WIDTH * ICON_HEIGHT * 2,
    .data = (const uint8_t*)icon_coin_data,
};

/*******************************************************************************
 * 沙漏图标 (16x16) - 时间/爱情
 * 颜色: 粉色
 ******************************************************************************/

static const uint16_t icon_hourglass_data[256] = {
    /* 行 0-1 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,
    C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_TRANS, C_TRANS,
    /* 行 2-3 */
    C_TRANS, C_TRANS, C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,
    C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,
    C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_TRANS, C_TRANS, C_TRANS,
    /* 行 4-5 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_PINK,  C_PINK,  C_PINK,  C_PINK,
    C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_PINK,  C_PINK,  C_PINK,
    C_PINK,  C_PINK,  C_PINK,  C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    /* 行 6-7 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_PINK,  C_PINK,
    C_PINK,  C_PINK,  C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_PINK,
    C_PINK,  C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    /* 行 8-9 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_PINK,
    C_PINK,  C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_PINK,  C_PINK,
    C_PINK,  C_PINK,  C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    /* 行 10-11 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_PINK,  C_PINK,  C_PINK,
    C_PINK,  C_PINK,  C_PINK,  C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_PINK,  C_PINK,  C_PINK,  C_PINK,
    C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    /* 行 12-13 */
    C_TRANS, C_TRANS, C_TRANS, C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,
    C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,
    C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_TRANS, C_TRANS,
    /* 行 14-15 */
    C_TRANS, C_TRANS, C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,
    C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_PINK,  C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
};

const lv_img_dsc_t icon_hourglass = {
    .header = {
        .cf = LV_IMG_CF_TRUE_COLOR,
        .always_zero = 0,
        .reserved = 0,
        .w = ICON_WIDTH,
        .h = ICON_HEIGHT,
    },
    .data_size = ICON_WIDTH * ICON_HEIGHT * 2,
    .data = (const uint8_t*)icon_hourglass_data,
};

/*******************************************************************************
 * 眼睛图标 (16x16) - 灵力
 * 颜色: 紫色
 ******************************************************************************/

static const uint16_t icon_eye_data[256] = {
    /* 行 0-1 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    /* 行 2-3 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_PURPLE,C_PURPLE,C_PURPLE,
    C_PURPLE,C_PURPLE,C_PURPLE,C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    /* 行 4-5 */
    C_TRANS, C_TRANS, C_TRANS, C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,
    C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,C_WHITE, C_WHITE,
    C_WHITE, C_WHITE, C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,C_TRANS, C_TRANS,
    /* 行 6-7 */
    C_TRANS, C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,C_WHITE, C_WHITE, C_PURPLE,
    C_PURPLE,C_WHITE, C_WHITE, C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,C_TRANS,
    C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,C_WHITE, C_WHITE, C_PURPLE,C_PURPLE,
    C_PURPLE,C_PURPLE,C_WHITE, C_WHITE, C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,
    /* 行 8-9 */
    C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,C_WHITE, C_WHITE, C_PURPLE,C_PURPLE,
    C_PURPLE,C_PURPLE,C_WHITE, C_WHITE, C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,
    C_TRANS, C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,C_WHITE, C_WHITE, C_PURPLE,
    C_PURPLE,C_WHITE, C_WHITE, C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,C_TRANS,
    /* 行 10-11 */
    C_TRANS, C_TRANS, C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,C_WHITE, C_WHITE,
    C_WHITE, C_WHITE, C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,
    C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,C_PURPLE,C_TRANS, C_TRANS, C_TRANS,
    /* 行 12-13 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_PURPLE,C_PURPLE,C_PURPLE,
    C_PURPLE,C_PURPLE,C_PURPLE,C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    /* 行 14-15 */
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
    C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS, C_TRANS,
};

const lv_img_dsc_t icon_eye = {
    .header = {
        .cf = LV_IMG_CF_TRUE_COLOR,
        .always_zero = 0,
        .reserved = 0,
        .w = ICON_WIDTH,
        .h = ICON_HEIGHT,
    },
    .data_size = ICON_WIDTH * ICON_HEIGHT * 2,
    .data = (const uint8_t*)icon_eye_data,
};
