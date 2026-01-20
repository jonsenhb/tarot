/**
 *******************************************************************************
 * @file  tarot_lvgl_images.c
 * @brief 塔罗牌图片资源 - LVGL格式定义
 * @note  将原始RGB565数据包装为LVGL可用的图像描述符
 *******************************************************************************
 */

#include "tarot_lvgl_images.h"

/*******************************************************************************
 * 外部原始图像数据引用
 * 这些数据在 img_tarot_xxx.c 和 img_background.c 中定义
 ******************************************************************************/

/* 
 * 注意：原始数据是 uint8_t 数组，RGB565格式，低字节在前
 * LVGL的 LV_IMG_CF_TRUE_COLOR 格式也是RGB565
 */

/*******************************************************************************
 * LVGL图像描述符定义
 ******************************************************************************/

/* 愚者 - The Fool */
const lv_img_dsc_t img_dsc_tarot_fool = {
    .header = {
        .cf = LV_IMG_CF_TRUE_COLOR,
        .always_zero = 0,
        .reserved = 0,
        .w = TAROT_CARD_IMG_W,
        .h = TAROT_CARD_IMG_H,
    },
    .data_size = TAROT_CARD_IMG_W * TAROT_CARD_IMG_H * 2,
    .data = img_tarot_fool,
};

/* 魔术师 - The Magician */
const lv_img_dsc_t img_dsc_tarot_magician = {
    .header = {
        .cf = LV_IMG_CF_TRUE_COLOR,
        .always_zero = 0,
        .reserved = 0,
        .w = TAROT_CARD_IMG_W,
        .h = TAROT_CARD_IMG_H,
    },
    .data_size = TAROT_CARD_IMG_W * TAROT_CARD_IMG_H * 2,
    .data = img_tarot_magician,
};

/* 女祭司 - The High Priestess */
const lv_img_dsc_t img_dsc_tarot_priestess = {
    .header = {
        .cf = LV_IMG_CF_TRUE_COLOR,
        .always_zero = 0,
        .reserved = 0,
        .w = TAROT_CARD_IMG_W,
        .h = TAROT_CARD_IMG_H,
    },
    .data_size = TAROT_CARD_IMG_W * TAROT_CARD_IMG_H * 2,
    .data = img_tarot_priestess,
};

/* 背景图 */
const lv_img_dsc_t img_dsc_background = {
    .header = {
        .cf = LV_IMG_CF_TRUE_COLOR,
        .always_zero = 0,
        .reserved = 0,
        .w = BG_IMG_W,
        .h = BG_IMG_H,
    },
    .data_size = BG_IMG_W * BG_IMG_H * 2,
    .data = img_background,
};

/*******************************************************************************
 * 图像描述符数组 (按牌ID索引)
 ******************************************************************************/

const lv_img_dsc_t* tarot_card_images[] = {
    &img_dsc_tarot_fool,        /* 0 - 愚者 */
    &img_dsc_tarot_magician,    /* 1 - 魔术师 */
    &img_dsc_tarot_priestess,   /* 2 - 女祭司 */
    /* 后续可添加更多... */
};

#define AVAILABLE_CARD_COUNT    3

/*******************************************************************************
 * 函数实现
 ******************************************************************************/

const lv_img_dsc_t* TarotImg_GetCardDsc(uint8_t card_id)
{
    if (card_id < AVAILABLE_CARD_COUNT) {
        return tarot_card_images[card_id];
    }
    return NULL;
}

const lv_img_dsc_t* TarotImg_GetBackgroundDsc(void)
{
    return &img_dsc_background;
}
