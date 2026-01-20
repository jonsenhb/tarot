/**
 *******************************************************************************
 * @file  tarot_lvgl_images.h
 * @brief 塔罗牌图片资源 - LVGL格式声明
 *******************************************************************************
 */
#ifndef __TAROT_LVGL_IMAGES_H__
#define __TAROT_LVGL_IMAGES_H__

#include "lvgl.h"

/*******************************************************************************
 * 图片尺寸定义
 ******************************************************************************/

/* 塔罗牌缩略图尺寸 */
#define TAROT_CARD_IMG_W    64
#define TAROT_CARD_IMG_H    96

/* 背景图尺寸 */
#define BG_IMG_W            240
#define BG_IMG_H            320

/*******************************************************************************
 * 原始RGB565数据声明 (来自img_xxx.c文件)
 ******************************************************************************/

extern const uint8_t img_tarot_fool[];
extern const uint8_t img_tarot_magician[];
extern const uint8_t img_tarot_priestess[];
extern const uint8_t img_background[];

/*******************************************************************************
 * LVGL图像描述符声明
 ******************************************************************************/

extern const lv_img_dsc_t img_dsc_tarot_fool;
extern const lv_img_dsc_t img_dsc_tarot_magician;
extern const lv_img_dsc_t img_dsc_tarot_priestess;
extern const lv_img_dsc_t img_dsc_background;

/*******************************************************************************
 * 图像描述符数组 (方便按索引访问)
 ******************************************************************************/

extern const lv_img_dsc_t* tarot_card_images[];

/*******************************************************************************
 * 函数声明
 ******************************************************************************/

/**
 * @brief 获取塔罗牌图像描述符
 * @param card_id 牌的ID (0-2目前可用, 其他返回NULL)
 * @return LVGL图像描述符指针
 */
const lv_img_dsc_t* TarotImg_GetCardDsc(uint8_t card_id);

/**
 * @brief 获取背景图像描述符
 * @return LVGL图像描述符指针
 */
const lv_img_dsc_t* TarotImg_GetBackgroundDsc(void);

#endif /* __TAROT_LVGL_IMAGES_H__ */
