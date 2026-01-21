/**
 *******************************************************************************
 * @file  tarot_lvgl_images.h
 * @brief 塔罗牌图片资源管理 - 78张完整牌组
 * @note  大阿卡纳 (Major Arcana): 0-21 (22张)
 *        小阿卡纳 (Minor Arcana): 22-77 (56张)
 *          - 权杖 (Wands):     22-35 (14张)
 *          - 圣杯 (Cups):      36-49 (14张)
 *          - 宝剑 (Swords):    50-63 (14张)
 *          - 星币 (Pentacles): 64-77 (14张)
 *******************************************************************************
 */

 #ifndef __TAROT_LVGL_IMAGES_H
 #define __TAROT_LVGL_IMAGES_H
 
 #include "lvgl.h"
 
 /*******************************************************************************
  * 常量定义
  ******************************************************************************/
 
 /* 塔罗牌总数 */
 #define TAROT_TOTAL_COUNT           78
 
 /* 大阿卡纳 */
 #define TAROT_MAJOR_START           0
 #define TAROT_MAJOR_COUNT           22
 
 /* 小阿卡纳 */
 #define TAROT_MINOR_START           22
 #define TAROT_MINOR_COUNT           56
 
 /* 四种花色 */
 #define TAROT_WANDS_START           22      /* 权杖 */
 #define TAROT_CUPS_START            36      /* 圣杯 */
 #define TAROT_SWORDS_START          50      /* 宝剑 */
 #define TAROT_PENTACLES_START       64      /* 星币 */
 #define TAROT_SUIT_COUNT            14      /* 每种花色14张 */
 
 /*******************************************************************************
  * 牌ID枚举 (可选，方便代码阅读)
  ******************************************************************************/
 
 /* 大阿卡纳 */
 typedef enum {
     CARD_THE_FOOL = 0,          /* 0 - 愚者 */
     CARD_THE_MAGICIAN,          /* 1 - 魔术师 */
     CARD_THE_HIGH_PRIESTESS,    /* 2 - 女祭司 */
     CARD_THE_EMPRESS,           /* 3 - 女皇 */
     CARD_THE_EMPEROR,           /* 4 - 皇帝 */
     CARD_THE_HIEROPHANT,        /* 5 - 教皇 */
     CARD_THE_LOVERS,            /* 6 - 恋人 */
     CARD_THE_CHARIOT,           /* 7 - 战车 */
     CARD_STRENGTH,              /* 8 - 力量 */
     CARD_THE_HERMIT,            /* 9 - 隐者 */
     CARD_WHEEL_OF_FORTUNE,      /* 10 - 命运之轮 */
     CARD_JUSTICE,               /* 11 - 正义 */
     CARD_THE_HANGED_MAN,        /* 12 - 倒吊人 */
     CARD_DEATH,                 /* 13 - 死神 */
     CARD_TEMPERANCE,            /* 14 - 节制 */
     CARD_THE_DEVIL,             /* 15 - 恶魔 */
     CARD_THE_TOWER,             /* 16 - 塔 */
     CARD_THE_STAR,              /* 17 - 星星 */
     CARD_THE_MOON,              /* 18 - 月亮 */
     CARD_THE_SUN,               /* 19 - 太阳 */
     CARD_JUDGEMENT,             /* 20 - 审判 */
     CARD_THE_WORLD,             /* 21 - 世界 */
 } tarot_major_arcana_t;
 
 /*******************************************************************************
  * 函数声明
  ******************************************************************************/
 
 /**
  * @brief 获取塔罗牌图片
  * @param card_id 牌ID (0-77)
  * @return 图片描述符指针，无效ID返回第一张牌
  */
 const lv_img_dsc_t* TarotImg_GetCardDsc(uint8_t card_id);
 
 /**
  * @brief 获取背景图片
  * @return 背景图片描述符指针
  */
 const lv_img_dsc_t* TarotImg_GetBackgroundDsc(void);
 
 /**
  * @brief 获取牌的英文名称
  * @param card_id 牌ID (0-77)
  * @return 英文名称字符串
  */
 const char* TarotImg_GetCardNameEN(uint8_t card_id);
 
 /**
  * @brief 获取牌的中文名称
  * @param card_id 牌ID (0-77)
  * @return 中文名称字符串
  */
 const char* TarotImg_GetCardNameCN(uint8_t card_id);
 
 #endif /* __TAROT_LVGL_IMAGES_H */