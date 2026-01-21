/**
 *******************************************************************************
 * @file  tarot_lvgl_images.c
 * @brief 塔罗牌图片资源管理 - 78张完整牌组
 * @note  大阿卡纳 (Major Arcana): 0-21 (22张)
 *        小阿卡纳 (Minor Arcana): 22-77 (56张)
 *          - 权杖 (Wands):     22-35 (14张)
 *          - 圣杯 (Cups):      36-49 (14张)
 *          - 宝剑 (Swords):    50-63 (14张)
 *          - 星币 (Pentacles): 64-77 (14张)
 *******************************************************************************
 */

 #include "tarot_lvgl_images.h"
 #include <stddef.h>
 
 /*******************************************************************************
  * 外部图片声明 - 背景图
  ******************************************************************************/
 
 extern const lv_img_dsc_t img_background;
 
 /*******************************************************************************
  * 外部图片声明 - 大阿卡纳 (22张)
  ******************************************************************************/
 
 extern const lv_img_dsc_t img_tarot_0;      /* 0  - The Fool 愚者 */
 extern const lv_img_dsc_t img_tarot_1;      /* 1  - The Magician 魔术师 */
 extern const lv_img_dsc_t img_tarot_2;      /* 2  - The High Priestess 女祭司 */
 extern const lv_img_dsc_t img_tarot_3;      /* 3  - The Empress 女皇 */
 extern const lv_img_dsc_t img_tarot_4;      /* 4  - The Emperor 皇帝 */
 extern const lv_img_dsc_t img_tarot_5;      /* 5  - The Hierophant 教皇 */
 extern const lv_img_dsc_t img_tarot_6;      /* 6  - The Lovers 恋人 */
 extern const lv_img_dsc_t img_tarot_7;      /* 7  - The Chariot 战车 */
 extern const lv_img_dsc_t img_tarot_8;      /* 8  - Strength 力量 */
 extern const lv_img_dsc_t img_tarot_9;      /* 9  - The Hermit 隐者 */
 extern const lv_img_dsc_t img_tarot_10;     /* 10 - Wheel of Fortune 命运之轮 */
 extern const lv_img_dsc_t img_tarot_11;     /* 11 - Justice 正义 */
 extern const lv_img_dsc_t img_tarot_12;     /* 12 - The Hanged Man 倒吊人 */
 extern const lv_img_dsc_t img_tarot_13;     /* 13 - Death 死神 */
 extern const lv_img_dsc_t img_tarot_14;     /* 14 - Temperance 节制 */
 extern const lv_img_dsc_t img_tarot_15;     /* 15 - The Devil 恶魔 */
 extern const lv_img_dsc_t img_tarot_16;     /* 16 - The Tower 塔 */
 extern const lv_img_dsc_t img_tarot_17;     /* 17 - The Star 星星 */
 extern const lv_img_dsc_t img_tarot_18;     /* 18 - The Moon 月亮 */
 extern const lv_img_dsc_t img_tarot_19;     /* 19 - The Sun 太阳 */
 extern const lv_img_dsc_t img_tarot_20;     /* 20 - Judgement 审判 */
 extern const lv_img_dsc_t img_tarot_21;     /* 21 - The World 世界 */
 
 /*******************************************************************************
  * 外部图片声明 - 权杖 Wands (14张)
  ******************************************************************************/
 
 extern const lv_img_dsc_t img_tarot_wands_1;        /* Ace of Wands */
 extern const lv_img_dsc_t img_tarot_wands_2;        /* Two of Wands */
 extern const lv_img_dsc_t img_tarot_wands_3;        /* Three of Wands */
 extern const lv_img_dsc_t img_tarot_wands_4;        /* Four of Wands */
 extern const lv_img_dsc_t img_tarot_wands_5;        /* Five of Wands */
 extern const lv_img_dsc_t img_tarot_wands_6;        /* Six of Wands */
 extern const lv_img_dsc_t img_tarot_wands_7;        /* Seven of Wands */
 extern const lv_img_dsc_t img_tarot_wands_8;        /* Eight of Wands */
 extern const lv_img_dsc_t img_tarot_wands_9;        /* Nine of Wands */
 extern const lv_img_dsc_t img_tarot_wands_10;       /* Ten of Wands */
 extern const lv_img_dsc_t img_tarot_wands_page;     /* Page of Wands */
 extern const lv_img_dsc_t img_tarot_wands_knight;   /* Knight of Wands */
 extern const lv_img_dsc_t img_tarot_wands_queen;    /* Queen of Wands */
 extern const lv_img_dsc_t img_tarot_wands_king;     /* King of Wands */
 
 /*******************************************************************************
  * 外部图片声明 - 圣杯 Cups (14张)
  ******************************************************************************/
 
 extern const lv_img_dsc_t img_tarot_cups_0;         /* Ace of Cups (注意是0不是1) */
 extern const lv_img_dsc_t img_tarot_cups_2;         /* Two of Cups */
 extern const lv_img_dsc_t img_tarot_cups_3;         /* Three of Cups */
 extern const lv_img_dsc_t img_tarot_cups_4;         /* Four of Cups */
 extern const lv_img_dsc_t img_tarot_cups_5;         /* Five of Cups */
 extern const lv_img_dsc_t img_tarot_cups_6;         /* Six of Cups */
 extern const lv_img_dsc_t img_tarot_cups_7;         /* Seven of Cups */
 extern const lv_img_dsc_t img_tarot_cups_8;         /* Eight of Cups */
 extern const lv_img_dsc_t img_tarot_cups_9;         /* Nine of Cups */
 extern const lv_img_dsc_t img_tarot_cups_10;        /* Ten of Cups */
 extern const lv_img_dsc_t img_tarot_cups_page;      /* Page of Cups */
 extern const lv_img_dsc_t img_tarot_cups_knight;    /* Knight of Cups */
 extern const lv_img_dsc_t img_tarot_cups_queen;     /* Queen of Cups */
 extern const lv_img_dsc_t img_tarot_cups_king;      /* King of Cups */
 
 /*******************************************************************************
  * 外部图片声明 - 宝剑 Swords (14张)
  ******************************************************************************/
 
 extern const lv_img_dsc_t img_tarot_swords_1;       /* Ace of Swords */
 extern const lv_img_dsc_t img_tarot_swords_2;       /* Two of Swords */
 extern const lv_img_dsc_t img_tarot_swords_3;       /* Three of Swords */
 extern const lv_img_dsc_t img_tarot_swords_4;       /* Four of Swords */
 extern const lv_img_dsc_t img_tarot_swords_5;       /* Five of Swords */
 extern const lv_img_dsc_t img_tarot_swords_6;       /* Six of Swords */
 extern const lv_img_dsc_t img_tarot_swords_7;       /* Seven of Swords */
 extern const lv_img_dsc_t img_tarot_swords_8;       /* Eight of Swords */
 extern const lv_img_dsc_t img_tarot_swords_9;       /* Nine of Swords */
 extern const lv_img_dsc_t img_tarot_swords_10;      /* Ten of Swords */
 extern const lv_img_dsc_t img_tarot_swords_page;    /* Page of Swords */
 extern const lv_img_dsc_t img_tarot_swords_knight;  /* Knight of Swords */
 extern const lv_img_dsc_t img_tarot_swords_queen;   /* Queen of Swords */
 extern const lv_img_dsc_t img_tarot_swords_king;    /* King of Swords */
 
 /*******************************************************************************
  * 外部图片声明 - 星币 Pentacles (14张)
  ******************************************************************************/
 
 extern const lv_img_dsc_t img_tarot_pentacles_1;    /* Ace of Pentacles */
 extern const lv_img_dsc_t img_tarot_pentacles_2;    /* Two of Pentacles */
 extern const lv_img_dsc_t img_tarot_pentacles_3;    /* Three of Pentacles */
 extern const lv_img_dsc_t img_tarot_pentacles_4;    /* Four of Pentacles */
 extern const lv_img_dsc_t img_tarot_pentacles_5;    /* Five of Pentacles */
 extern const lv_img_dsc_t img_tarot_pentacles_6;    /* Six of Pentacles */
 extern const lv_img_dsc_t img_tarot_pentacles_7;    /* Seven of Pentacles */
 extern const lv_img_dsc_t img_tarot_pentacles_8;    /* Eight of Pentacles */
 extern const lv_img_dsc_t img_tarot_pentacles_9;    /* Nine of Pentacles */
 extern const lv_img_dsc_t img_tarot_pentacles_10;   /* Ten of Pentacles */
 extern const lv_img_dsc_t img_tarot_pentacles_page; /* Page of Pentacles */
 extern const lv_img_dsc_t img_tarot_pentacles_knight; /* Knight of Pentacles */
 extern const lv_img_dsc_t img_tarot_pentacles_queen;  /* Queen of Pentacles */
 extern const lv_img_dsc_t img_tarot_pentacles_king;   /* King of Pentacles */
 
 /*******************************************************************************
  * 图片数组 - 78张牌按标准顺序排列
  ******************************************************************************/
 
 static const lv_img_dsc_t* s_card_images[TAROT_TOTAL_COUNT] = {
     /* ===== 大阿卡纳 Major Arcana [0-21] ===== */
     &img_tarot_0,       /* 0  - The Fool 愚者 */
     &img_tarot_1,       /* 1  - The Magician 魔术师 */
     &img_tarot_2,       /* 2  - The High Priestess 女祭司 */
     &img_tarot_3,       /* 3  - The Empress 女皇 */
     &img_tarot_4,       /* 4  - The Emperor 皇帝 */
     &img_tarot_5,       /* 5  - The Hierophant 教皇 */
     &img_tarot_6,       /* 6  - The Lovers 恋人 */
     &img_tarot_7,       /* 7  - The Chariot 战车 */
     &img_tarot_8,       /* 8  - Strength 力量 */
     &img_tarot_9,       /* 9  - The Hermit 隐者 */
     &img_tarot_10,      /* 10 - Wheel of Fortune 命运之轮 */
     &img_tarot_11,      /* 11 - Justice 正义 */
     &img_tarot_12,      /* 12 - The Hanged Man 倒吊人 */
     &img_tarot_13,      /* 13 - Death 死神 */
     &img_tarot_14,      /* 14 - Temperance 节制 */
     &img_tarot_15,      /* 15 - The Devil 恶魔 */
     &img_tarot_16,      /* 16 - The Tower 塔 */
     &img_tarot_17,      /* 17 - The Star 星星 */
     &img_tarot_18,      /* 18 - The Moon 月亮 */
     &img_tarot_19,      /* 19 - The Sun 太阳 */
     &img_tarot_20,      /* 20 - Judgement 审判 */
     &img_tarot_21,      /* 21 - The World 世界 */
     
     /* ===== 权杖 Wands [22-35] ===== */
     &img_tarot_wands_1,         /* 22 - Ace of Wands 权杖A */
     &img_tarot_wands_2,         /* 23 - Two of Wands 权杖2 */
     &img_tarot_wands_3,         /* 24 - Three of Wands 权杖3 */
     &img_tarot_wands_4,         /* 25 - Four of Wands 权杖4 */
     &img_tarot_wands_5,         /* 26 - Five of Wands 权杖5 */
     &img_tarot_wands_6,         /* 27 - Six of Wands 权杖6 */
     &img_tarot_wands_7,         /* 28 - Seven of Wands 权杖7 */
     &img_tarot_wands_8,         /* 29 - Eight of Wands 权杖8 */
     &img_tarot_wands_9,         /* 30 - Nine of Wands 权杖9 */
     &img_tarot_wands_10,        /* 31 - Ten of Wands 权杖10 */
     &img_tarot_wands_page,      /* 32 - Page of Wands 权杖侍从 */
     &img_tarot_wands_knight,    /* 33 - Knight of Wands 权杖骑士 */
     &img_tarot_wands_queen,     /* 34 - Queen of Wands 权杖皇后 */
     &img_tarot_wands_king,      /* 35 - King of Wands 权杖国王 */
     
     /* ===== 圣杯 Cups [36-49] ===== */
     &img_tarot_cups_0,          /* 36 - Ace of Cups 圣杯A (注意文件名是cups_0) */
     &img_tarot_cups_2,          /* 37 - Two of Cups 圣杯2 */
     &img_tarot_cups_3,          /* 38 - Three of Cups 圣杯3 */
     &img_tarot_cups_4,          /* 39 - Four of Cups 圣杯4 */
     &img_tarot_cups_5,          /* 40 - Five of Cups 圣杯5 */
     &img_tarot_cups_6,          /* 41 - Six of Cups 圣杯6 */
     &img_tarot_cups_7,          /* 42 - Seven of Cups 圣杯7 */
     &img_tarot_cups_8,          /* 43 - Eight of Cups 圣杯8 */
     &img_tarot_cups_9,          /* 44 - Nine of Cups 圣杯9 */
     &img_tarot_cups_10,         /* 45 - Ten of Cups 圣杯10 */
     &img_tarot_cups_page,       /* 46 - Page of Cups 圣杯侍从 */
     &img_tarot_cups_knight,     /* 47 - Knight of Cups 圣杯骑士 */
     &img_tarot_cups_queen,      /* 48 - Queen of Cups 圣杯皇后 */
     &img_tarot_cups_king,       /* 49 - King of Cups 圣杯国王 */
     
     /* ===== 宝剑 Swords [50-63] ===== */
     &img_tarot_swords_1,        /* 50 - Ace of Swords 宝剑A */
     &img_tarot_swords_2,        /* 51 - Two of Swords 宝剑2 */
     &img_tarot_swords_3,        /* 52 - Three of Swords 宝剑3 */
     &img_tarot_swords_4,        /* 53 - Four of Swords 宝剑4 */
     &img_tarot_swords_5,        /* 54 - Five of Swords 宝剑5 */
     &img_tarot_swords_6,        /* 55 - Six of Swords 宝剑6 */
     &img_tarot_swords_7,        /* 56 - Seven of Swords 宝剑7 */
     &img_tarot_swords_8,        /* 57 - Eight of Swords 宝剑8 */
     &img_tarot_swords_9,        /* 58 - Nine of Swords 宝剑9 */
     &img_tarot_swords_10,       /* 59 - Ten of Swords 宝剑10 */
     &img_tarot_swords_page,     /* 60 - Page of Swords 宝剑侍从 */
     &img_tarot_swords_knight,   /* 61 - Knight of Swords 宝剑骑士 */
     &img_tarot_swords_queen,    /* 62 - Queen of Swords 宝剑皇后 */
     &img_tarot_swords_king,     /* 63 - King of Swords 宝剑国王 */
     
     /* ===== 星币 Pentacles [64-77] ===== */
     &img_tarot_pentacles_1,     /* 64 - Ace of Pentacles 星币A */
     &img_tarot_pentacles_2,     /* 65 - Two of Pentacles 星币2 */
     &img_tarot_pentacles_3,     /* 66 - Three of Pentacles 星币3 */
     &img_tarot_pentacles_4,     /* 67 - Four of Pentacles 星币4 */
     &img_tarot_pentacles_5,     /* 68 - Five of Pentacles 星币5 */
     &img_tarot_pentacles_6,     /* 69 - Six of Pentacles 星币6 */
     &img_tarot_pentacles_7,     /* 70 - Seven of Pentacles 星币7 */
     &img_tarot_pentacles_8,     /* 71 - Eight of Pentacles 星币8 */
     &img_tarot_pentacles_9,     /* 72 - Nine of Pentacles 星币9 */
     &img_tarot_pentacles_10,    /* 73 - Ten of Pentacles 星币10 */
     &img_tarot_pentacles_page,  /* 74 - Page of Pentacles 星币侍从 */
     &img_tarot_pentacles_knight,/* 75 - Knight of Pentacles 星币骑士 */
     &img_tarot_pentacles_queen, /* 76 - Queen of Pentacles 星币皇后 */
     &img_tarot_pentacles_king,  /* 77 - King of Pentacles 星币国王 */
 };
 
 /*******************************************************************************
  * 牌名称数据 - 英文
  ******************************************************************************/
 
 static const char* s_card_names_en[TAROT_TOTAL_COUNT] = {
     /* 大阿卡纳 [0-21] */
     "The Fool", "The Magician", "The High Priestess", "The Empress",
     "The Emperor", "The Hierophant", "The Lovers", "The Chariot",
     "Strength", "The Hermit", "Wheel of Fortune", "Justice",
     "The Hanged Man", "Death", "Temperance", "The Devil",
     "The Tower", "The Star", "The Moon", "The Sun",
     "Judgement", "The World",
     /* 权杖 [22-35] */
     "Ace of Wands", "Two of Wands", "Three of Wands", "Four of Wands",
     "Five of Wands", "Six of Wands", "Seven of Wands", "Eight of Wands",
     "Nine of Wands", "Ten of Wands", "Page of Wands", "Knight of Wands",
     "Queen of Wands", "King of Wands",
     /* 圣杯 [36-49] */
     "Ace of Cups", "Two of Cups", "Three of Cups", "Four of Cups",
     "Five of Cups", "Six of Cups", "Seven of Cups", "Eight of Cups",
     "Nine of Cups", "Ten of Cups", "Page of Cups", "Knight of Cups",
     "Queen of Cups", "King of Cups",
     /* 宝剑 [50-63] */
     "Ace of Swords", "Two of Swords", "Three of Swords", "Four of Swords",
     "Five of Swords", "Six of Swords", "Seven of Swords", "Eight of Swords",
     "Nine of Swords", "Ten of Swords", "Page of Swords", "Knight of Swords",
     "Queen of Swords", "King of Swords",
     /* 星币 [64-77] */
     "Ace of Pentacles", "Two of Pentacles", "Three of Pentacles", "Four of Pentacles",
     "Five of Pentacles", "Six of Pentacles", "Seven of Pentacles", "Eight of Pentacles",
     "Nine of Pentacles", "Ten of Pentacles", "Page of Pentacles", "Knight of Pentacles",
     "Queen of Pentacles", "King of Pentacles",
 };
 
 /*******************************************************************************
  * 牌名称数据 - 中文
  ******************************************************************************/
 
 static const char* s_card_names_cn[TAROT_TOTAL_COUNT] = {
     /* 大阿卡纳 [0-21] */
     "愚者", "魔术师", "女祭司", "女皇",
     "皇帝", "教皇", "恋人", "战车",
     "力量", "隐者", "命运之轮", "正义",
     "倒吊人", "死神", "节制", "恶魔",
     "塔", "星星", "月亮", "太阳",
     "审判", "世界",
     /* 权杖 [22-35] */
     "权杖A", "权杖2", "权杖3", "权杖4",
     "权杖5", "权杖6", "权杖7", "权杖8",
     "权杖9", "权杖10", "权杖侍从", "权杖骑士",
     "权杖皇后", "权杖国王",
     /* 圣杯 [36-49] */
     "圣杯A", "圣杯2", "圣杯3", "圣杯4",
     "圣杯5", "圣杯6", "圣杯7", "圣杯8",
     "圣杯9", "圣杯10", "圣杯侍从", "圣杯骑士",
     "圣杯皇后", "圣杯国王",
     /* 宝剑 [50-63] */
     "宝剑A", "宝剑2", "宝剑3", "宝剑4",
     "宝剑5", "宝剑6", "宝剑7", "宝剑8",
     "宝剑9", "宝剑10", "宝剑侍从", "宝剑骑士",
     "宝剑皇后", "宝剑国王",
     /* 星币 [64-77] */
     "星币A", "星币2", "星币3", "星币4",
     "星币5", "星币6", "星币7", "星币8",
     "星币9", "星币10", "星币侍从", "星币骑士",
     "星币皇后", "星币国王",
 };
 
 /*******************************************************************************
  * 函数实现
  ******************************************************************************/
 
 const lv_img_dsc_t* TarotImg_GetCardDsc(uint8_t card_id)
 {
     if (card_id < TAROT_TOTAL_COUNT) {
         return s_card_images[card_id];
     }
     return s_card_images[0];  /* 返回愚者牌作为默认 */
 }
 
 const lv_img_dsc_t* TarotImg_GetBackgroundDsc(void)
 {
     return &img_background;
 }
 
 const char* TarotImg_GetCardNameEN(uint8_t card_id)
 {
     if (card_id < TAROT_TOTAL_COUNT) {
         return s_card_names_en[card_id];
     }
     return "Unknown";
 }
 
 const char* TarotImg_GetCardNameCN(uint8_t card_id)
 {
     if (card_id < TAROT_TOTAL_COUNT) {
         return s_card_names_cn[card_id];
     }
     return "未知";
 }