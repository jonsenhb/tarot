/**
 *******************************************************************************
 * @file  tarot_lvgl_ui.c
 * @brief 塔罗牌占卜系统 - LVGL UI界面实现
 * @note  参考 Daily Augury 设计图实现像素风格界面
 *        屏幕分辨率: 240x320
 *******************************************************************************
 */

#include "tarot_lvgl_ui.h"
#include "tarot_lvgl_images.h"
#include "tarot_icons.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/*******************************************************************************
 * 布局常量定义
 ******************************************************************************/

/* 状态栏 */
#define STATUSBAR_Y             0
#define STATUSBAR_H             28

/* 标题区域 */
#define TITLE_Y                 30
#define TITLE_H                 40

/* 塔罗牌区域 */
#define CARD_AREA_Y             75
#define CARD_W                  64
#define CARD_H                  96
#define CARD_GAP                10
#define CARD_START_X            ((SCREEN_WIDTH - 3 * CARD_W - 2 * CARD_GAP) / 2)

/* 关键词区域 */
#define KEYWORD_Y               180

/* 进度条区域 */
#define PROGRESS_Y              208
#define PROGRESS_ROW_H          28
#define PROGRESS_BAR_W          68
#define PROGRESS_BAR_H          14
#define ICON_SIZE               20

/* 底部信息 */
#define BOTTOM_Y                295

/*******************************************************************************
 * 全局变量
 ******************************************************************************/

tarot_ui_objects_t g_tarot_ui;
daily_fortune_t g_current_fortune;

/*******************************************************************************
 * 静态数据
 ******************************************************************************/

/* 牌名称 */
static const tarot_card_name_t s_card_names[] = {
    {"THE FOOL",           "愚者"},
    {"THE MAGICIAN",       "魔术师"},
    {"THE HIGH PRIESTESS", "女祭司"},
    {"THE EMPRESS",        "女皇"},
    {"THE EMPEROR",        "皇帝"},
    {"THE HIEROPHANT",     "教皇"},
    {"THE LOVERS",         "恋人"},
    {"THE CHARIOT",        "战车"},
    {"STRENGTH",           "力量"},
    {"THE HERMIT",         "隐者"},
    {"WHEEL OF FORTUNE",   "命运之轮"},
    {"JUSTICE",            "正义"},
    {"THE HANGED MAN",     "倒吊人"},
    {"DEATH",              "死神"},
    {"TEMPERANCE",         "节制"},
    {"THE DEVIL",          "恶魔"},
    {"THE TOWER",          "塔"},
    {"THE STAR",           "星星"},
    {"THE MOON",           "月亮"},
    {"THE SUN",            "太阳"},
    {"JUDGEMENT",          "审判"},
    {"THE WORLD",          "世界"},
};

/* 关键词列表 */
static const char* s_keywords[] = {
    "TRANSFORMATION",
    "NEW BEGINNINGS",
    "INTUITION",
    "ABUNDANCE",
    "AUTHORITY",
    "TRADITION",
    "HARMONY",
    "DETERMINATION",
    "COURAGE",
    "REFLECTION",
    "DESTINY",
    "BALANCE",
    "SURRENDER",
    "CHANGE",
    "PATIENCE",
    "TEMPTATION",
    "UPHEAVAL",
    "HOPE",
    "ILLUSION",
    "JOY",
    "AWAKENING",
    "COMPLETION",
};
#define KEYWORD_COUNT   (sizeof(s_keywords) / sizeof(s_keywords[0]))

/* 幸运颜色 */
static const lucky_color_info_t s_lucky_colors[] = {
    {{.full = 0xF800}, "RED"},      /* 红 */
    {{.full = 0xFD20}, "ORANGE"},   /* 橙 */
    {{.full = 0xFFE0}, "YELLOW"},   /* 黄 */
    {{.full = 0x07E0}, "GREEN"},    /* 绿 */
    {{.full = 0x07FF}, "CYAN"},     /* 青 */
    {{.full = 0x001F}, "BLUE"},     /* 蓝 */
    {{.full = 0x780F}, "PURPLE"},   /* 紫 */
    {{.full = 0xF81F}, "MAGENTA"},  /* 品红 */
    {{.full = 0xFFFF}, "WHITE"},    /* 白 */
    {{.full = 0xFEA0}, "GOLD"},     /* 金 */
    {{.full = 0xC618}, "SILVER"},   /* 银 */
};

/*******************************************************************************
 * 伪随机数生成
 ******************************************************************************/

static uint32_t s_rand_seed = 0;

static void rand_init(uint32_t seed)
{
    s_rand_seed = seed ^ 0xDEADBEEF;
}

static uint32_t rand_next(void)
{
    s_rand_seed = s_rand_seed * 1103515245 + 12345;
    return (s_rand_seed >> 16) & 0x7FFF;
}

/*******************************************************************************
 * 样式定义
 ******************************************************************************/

static lv_style_t style_bg;
static lv_style_t style_card_border;
static lv_style_t style_progress_bg;
static lv_style_t style_progress_indicator;
static lv_style_t style_label_white;
static lv_style_t style_label_cyan;

static void init_styles(void)
{
    /* 背景样式 */
    lv_style_init(&style_bg);
    lv_style_set_bg_color(&style_bg, lv_color_black());
    
    /* 卡牌边框样式 */
    lv_style_init(&style_card_border);
    lv_style_set_border_color(&style_card_border, lv_color_white());
    lv_style_set_border_width(&style_card_border, 2);
    lv_style_set_radius(&style_card_border, 4);
    lv_style_set_bg_opa(&style_card_border, LV_OPA_TRANSP);
    
    /* 进度条背景样式 */
    lv_style_init(&style_progress_bg);
    lv_style_set_bg_color(&style_progress_bg, lv_color_hex(0x333366));
    lv_style_set_radius(&style_progress_bg, 2);
    
    /* 进度条指示器样式 */
    lv_style_init(&style_progress_indicator);
    lv_style_set_radius(&style_progress_indicator, 2);
    
    /* 白色标签样式 */
    lv_style_init(&style_label_white);
    lv_style_set_text_color(&style_label_white, lv_color_white());
    
    /* 青色标签样式 */
    lv_style_init(&style_label_cyan);
    lv_style_set_text_color(&style_label_cyan, lv_color_hex(0x00FFFF));
}

/*******************************************************************************
 * 辅助函数
 ******************************************************************************/

/**
 * @brief 创建像素风格进度条 (分段显示)
 */
static lv_obj_t* create_segmented_bar(lv_obj_t* parent, int16_t x, int16_t y, 
                                       uint8_t value, lv_color_t color)
{
    /* 创建容器 */
    lv_obj_t* cont = lv_obj_create(parent);
    lv_obj_remove_style_all(cont);
    lv_obj_set_size(cont, PROGRESS_BAR_W, PROGRESS_BAR_H);
    lv_obj_set_pos(cont, x, y);
    lv_obj_set_style_bg_color(cont, lv_color_hex(0x222244), 0);
    lv_obj_set_style_bg_opa(cont, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(cont, 2, 0);
    lv_obj_clear_flag(cont, LV_OBJ_FLAG_SCROLLABLE);
    
    /* 计算填充格数 (5格) */
    uint8_t filled = (value * 5) / 100;
    if (filled > 5) filled = 5;
    
    uint8_t seg_w = (PROGRESS_BAR_W - 8) / 5;
    uint8_t seg_gap = 2;
    
    for (int i = 0; i < 5; i++) {
        lv_obj_t* seg = lv_obj_create(cont);
        lv_obj_remove_style_all(seg);
        lv_obj_set_size(seg, seg_w - seg_gap, PROGRESS_BAR_H - 4);
        lv_obj_set_pos(seg, 2 + i * seg_w, 2);
        lv_obj_set_style_radius(seg, 1, 0);
        
        if (i < filled) {
            lv_obj_set_style_bg_color(seg, color, 0);
        } else {
            lv_obj_set_style_bg_color(seg, lv_color_hex(0x444466), 0);
        }
        lv_obj_set_style_bg_opa(seg, LV_OPA_COVER, 0);
    }
    
    return cont;
}

/**
 * @brief 创建像素风格图标标签
 */
static lv_obj_t* create_icon_label(lv_obj_t* parent, int16_t x, int16_t y,
                                    const char* icon_char, lv_color_t color)
{
    lv_obj_t* label = lv_label_create(parent);
    lv_label_set_text(label, icon_char);
    lv_obj_set_pos(label, x, y);
    lv_obj_set_style_text_color(label, color, 0);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_16, 0);
    return label;
}

/*******************************************************************************
 * 公共函数实现
 ******************************************************************************/

void TarotUI_Init(void)
{
    memset(&g_tarot_ui, 0, sizeof(g_tarot_ui));
    memset(&g_current_fortune, 0, sizeof(g_current_fortune));
    init_styles();
}

void TarotUI_CreateMainScreen(void)
{
    /* 创建主屏幕 */
    g_tarot_ui.screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(g_tarot_ui.screen, lv_color_black(), 0);
    lv_obj_clear_flag(g_tarot_ui.screen, LV_OBJ_FLAG_SCROLLABLE);
    
    /* ====== 背景图 ====== */
    g_tarot_ui.bg_img = lv_img_create(g_tarot_ui.screen);
    lv_img_set_src(g_tarot_ui.bg_img, TarotImg_GetBackgroundDsc());
    lv_obj_set_pos(g_tarot_ui.bg_img, 0, 0);
    
    /* ====== 状态栏 ====== */
    /* 时间 */
    g_tarot_ui.time_label = lv_label_create(g_tarot_ui.screen);
    lv_label_set_text(g_tarot_ui.time_label, "23:45");
    lv_obj_set_pos(g_tarot_ui.time_label, 10, 6);
    lv_obj_set_style_text_color(g_tarot_ui.time_label, lv_color_white(), 0);
    lv_obj_set_style_text_font(g_tarot_ui.time_label, &lv_font_montserrat_14, 0);
    
    /* 电池图标容器 */
    g_tarot_ui.battery_cont = lv_obj_create(g_tarot_ui.screen);
    lv_obj_remove_style_all(g_tarot_ui.battery_cont);
    lv_obj_set_size(g_tarot_ui.battery_cont, 30, 14);
    lv_obj_set_pos(g_tarot_ui.battery_cont, 200, 7);
    lv_obj_set_style_border_color(g_tarot_ui.battery_cont, lv_color_white(), 0);
    lv_obj_set_style_border_width(g_tarot_ui.battery_cont, 1, 0);
    lv_obj_set_style_radius(g_tarot_ui.battery_cont, 2, 0);
    lv_obj_set_style_bg_opa(g_tarot_ui.battery_cont, LV_OPA_TRANSP, 0);
    lv_obj_clear_flag(g_tarot_ui.battery_cont, LV_OBJ_FLAG_SCROLLABLE);
    
    /* 电池帽 */
    lv_obj_t* batt_cap = lv_obj_create(g_tarot_ui.screen);
    lv_obj_remove_style_all(batt_cap);
    lv_obj_set_size(batt_cap, 3, 6);
    lv_obj_set_pos(batt_cap, 230, 11);
    lv_obj_set_style_bg_color(batt_cap, lv_color_white(), 0);
    lv_obj_set_style_bg_opa(batt_cap, LV_OPA_COVER, 0);
    
    /* ====== 标题区域 ====== */
    /* DAILY */
    lv_obj_t* title_daily = lv_label_create(g_tarot_ui.screen);
    lv_label_set_text(title_daily, "<DAILY>");
    lv_obj_set_pos(title_daily, 85, TITLE_Y);
    lv_obj_set_style_text_color(title_daily, lv_color_white(), 0);
    lv_obj_set_style_text_font(title_daily, &lv_font_montserrat_16, 0);
    
    /* AUGURY */
    lv_obj_t* title_augury = lv_label_create(g_tarot_ui.screen);
    lv_label_set_text(title_augury, "AUGURY");
    lv_obj_set_pos(title_augury, 90, TITLE_Y + 18);
    lv_obj_set_style_text_color(title_augury, lv_color_hex(0x00FFFF), 0);
    lv_obj_set_style_text_font(title_augury, &lv_font_montserrat_16, 0);
    
    /* ====== 塔罗牌区域 (初始隐藏，抽签后显示) ====== */
    for (int i = 0; i < 3; i++) {
        int16_t card_x = CARD_START_X + i * (CARD_W + CARD_GAP);
        
        /* 牌图像 */
        g_tarot_ui.card_imgs[i] = lv_img_create(g_tarot_ui.screen);
        lv_obj_set_pos(g_tarot_ui.card_imgs[i], card_x, CARD_AREA_Y);
        lv_obj_add_flag(g_tarot_ui.card_imgs[i], LV_OBJ_FLAG_HIDDEN);
        
        /* 牌边框 */
        g_tarot_ui.card_borders[i] = lv_obj_create(g_tarot_ui.screen);
        lv_obj_remove_style_all(g_tarot_ui.card_borders[i]);
        lv_obj_set_size(g_tarot_ui.card_borders[i], CARD_W + 4, CARD_H + 4);
        lv_obj_set_pos(g_tarot_ui.card_borders[i], card_x - 2, CARD_AREA_Y - 2);
        lv_obj_set_style_border_color(g_tarot_ui.card_borders[i], lv_color_white(), 0);
        lv_obj_set_style_border_width(g_tarot_ui.card_borders[i], 2, 0);
        lv_obj_set_style_radius(g_tarot_ui.card_borders[i], 4, 0);
        lv_obj_set_style_bg_opa(g_tarot_ui.card_borders[i], LV_OPA_TRANSP, 0);
        lv_obj_add_flag(g_tarot_ui.card_borders[i], LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(g_tarot_ui.card_borders[i], LV_OBJ_FLAG_SCROLLABLE);
    }
    
    /* ====== 关键词 ====== */
    g_tarot_ui.keyword_label = lv_label_create(g_tarot_ui.screen);
    lv_label_set_text(g_tarot_ui.keyword_label, "> TRANSFORMATION <");
    lv_obj_set_width(g_tarot_ui.keyword_label, SCREEN_WIDTH);
    lv_obj_set_style_text_align(g_tarot_ui.keyword_label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_pos(g_tarot_ui.keyword_label, 0, KEYWORD_Y);
    lv_obj_set_style_text_color(g_tarot_ui.keyword_label, lv_color_white(), 0);
    lv_obj_set_style_text_font(g_tarot_ui.keyword_label, &lv_font_montserrat_14, 0);
    lv_obj_add_flag(g_tarot_ui.keyword_label, LV_OBJ_FLAG_HIDDEN);
    
    /* ====== 进度条区域 ====== */
    /* 第一行 - 左: 健康(心), 右: 财富(金币) */
    /* 健康图标 */
    g_tarot_ui.health_icon = lv_img_create(g_tarot_ui.screen);
    lv_img_set_src(g_tarot_ui.health_icon, &icon_heart);
    lv_obj_set_pos(g_tarot_ui.health_icon, 6, PROGRESS_Y);
    lv_obj_add_flag(g_tarot_ui.health_icon, LV_OBJ_FLAG_HIDDEN);
    
    /* 财富图标 */
    g_tarot_ui.wealth_icon = lv_img_create(g_tarot_ui.screen);
    lv_img_set_src(g_tarot_ui.wealth_icon, &icon_coin);
    lv_obj_set_pos(g_tarot_ui.wealth_icon, SCREEN_WIDTH / 2 + 6, PROGRESS_Y);
    lv_obj_add_flag(g_tarot_ui.wealth_icon, LV_OBJ_FLAG_HIDDEN);
    
    /* 第二行 - 左: 时间(沙漏), 右: 灵力(眼) */
    /* 沙漏图标 */
    g_tarot_ui.love_icon = lv_img_create(g_tarot_ui.screen);
    lv_img_set_src(g_tarot_ui.love_icon, &icon_hourglass);
    lv_obj_set_pos(g_tarot_ui.love_icon, 6, PROGRESS_Y + PROGRESS_ROW_H);
    lv_obj_add_flag(g_tarot_ui.love_icon, LV_OBJ_FLAG_HIDDEN);
    
    /* 灵力图标 */
    g_tarot_ui.spirit_icon = lv_img_create(g_tarot_ui.screen);
    lv_img_set_src(g_tarot_ui.spirit_icon, &icon_eye);
    lv_obj_set_pos(g_tarot_ui.spirit_icon, SCREEN_WIDTH / 2 + 6, PROGRESS_Y + PROGRESS_ROW_H);
    lv_obj_add_flag(g_tarot_ui.spirit_icon, LV_OBJ_FLAG_HIDDEN);
    
    /* ====== 分隔线 ====== */
    lv_obj_t* divider = lv_obj_create(g_tarot_ui.screen);
    lv_obj_remove_style_all(divider);
    lv_obj_set_size(divider, SCREEN_WIDTH - 16, 1);
    lv_obj_set_pos(divider, 8, BOTTOM_Y - 10);
    lv_obj_set_style_bg_color(divider, lv_color_hex(0x666666), 0);
    lv_obj_set_style_bg_opa(divider, LV_OPA_COVER, 0);
    
    /* ====== 底部信息 ====== */
    /* 幸运数字 */
    g_tarot_ui.lucky_num_label = lv_label_create(g_tarot_ui.screen);
    lv_label_set_text(g_tarot_ui.lucky_num_label, "[#] LUCKY: 3, 7, 9");
    lv_obj_set_pos(g_tarot_ui.lucky_num_label, 8, BOTTOM_Y);
    lv_obj_set_style_text_color(g_tarot_ui.lucky_num_label, lv_color_white(), 0);
    lv_obj_set_style_text_font(g_tarot_ui.lucky_num_label, &lv_font_montserrat_12, 0);
    lv_obj_add_flag(g_tarot_ui.lucky_num_label, LV_OBJ_FLAG_HIDDEN);
    
    /* 幸运颜色方块 */
    g_tarot_ui.lucky_color_box = lv_obj_create(g_tarot_ui.screen);
    lv_obj_remove_style_all(g_tarot_ui.lucky_color_box);
    lv_obj_set_size(g_tarot_ui.lucky_color_box, 12, 12);
    lv_obj_set_pos(g_tarot_ui.lucky_color_box, 170, BOTTOM_Y + 2);
    lv_obj_set_style_bg_color(g_tarot_ui.lucky_color_box, lv_color_hex(0x00FFFF), 0);
    lv_obj_set_style_bg_opa(g_tarot_ui.lucky_color_box, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(g_tarot_ui.lucky_color_box, lv_color_white(), 0);
    lv_obj_set_style_border_width(g_tarot_ui.lucky_color_box, 1, 0);
    lv_obj_add_flag(g_tarot_ui.lucky_color_box, LV_OBJ_FLAG_HIDDEN);
    
    /* 幸运颜色名称 */
    g_tarot_ui.lucky_color_label = lv_label_create(g_tarot_ui.screen);
    lv_label_set_text(g_tarot_ui.lucky_color_label, "CYAN");
    lv_obj_set_pos(g_tarot_ui.lucky_color_label, 186, BOTTOM_Y);
    lv_obj_set_style_text_color(g_tarot_ui.lucky_color_label, lv_color_hex(0x00FFFF), 0);
    lv_obj_set_style_text_font(g_tarot_ui.lucky_color_label, &lv_font_montserrat_12, 0);
    lv_obj_add_flag(g_tarot_ui.lucky_color_label, LV_OBJ_FLAG_HIDDEN);
    
    /* 加载屏幕 */
    lv_scr_load(g_tarot_ui.screen);
}

uint32_t TarotUI_GenerateDateSeed(uint16_t year, uint8_t month, uint8_t day)
{
    return ((uint32_t)year << 16) | ((uint32_t)month << 8) | day;
}

void TarotUI_DoDailyReading(uint32_t seed)
{
    rand_init(seed);
    
    /* 随机抽3张不重复的牌 */
    uint8_t used[TAROT_CARD_AVAILABLE_COUNT] = {0};
    
    for (int i = 0; i < 3; i++) {
        uint8_t card_id;
        do {
            card_id = rand_next() % TAROT_CARD_AVAILABLE_COUNT;
        } while (used[card_id]);
        
        used[card_id] = 1;
        g_current_fortune.card_ids[i] = card_id;
        g_current_fortune.reversed[i] = (rand_next() % 100) < 30;  /* 30%逆位 */
    }
    
    /* 生成分数 */
    g_current_fortune.health_score = 30 + (rand_next() % 60);  /* 30-89 */
    g_current_fortune.wealth_score = 30 + (rand_next() % 60);
    g_current_fortune.love_score   = 30 + (rand_next() % 60);
    g_current_fortune.spirit_score = 30 + (rand_next() % 60);
    
    /* 关键词 */
    g_current_fortune.keyword_idx = rand_next() % KEYWORD_COUNT;
    
    /* 幸运数字 (1-9, 不重复) */
    uint8_t num_used[10] = {0};
    for (int i = 0; i < 3; i++) {
        uint8_t num;
        do {
            num = (rand_next() % 9) + 1;
        } while (num_used[num]);
        num_used[num] = 1;
        g_current_fortune.lucky_numbers[i] = num;
    }
    /* 排序 */
    for (int i = 0; i < 2; i++) {
        for (int j = i + 1; j < 3; j++) {
            if (g_current_fortune.lucky_numbers[i] > g_current_fortune.lucky_numbers[j]) {
                uint8_t tmp = g_current_fortune.lucky_numbers[i];
                g_current_fortune.lucky_numbers[i] = g_current_fortune.lucky_numbers[j];
                g_current_fortune.lucky_numbers[j] = tmp;
            }
        }
    }
    
    /* 幸运颜色 */
    g_current_fortune.lucky_color_idx = rand_next() % LUCKY_COLOR_COUNT;
    
    /* 显示结果 */
    TarotUI_ShowResult(&g_current_fortune);
}

void TarotUI_ShowResult(const daily_fortune_t* fortune)
{
    if (fortune == NULL) return;
    
    /* ====== 显示三张塔罗牌 ====== */
    for (int i = 0; i < 3; i++) {
        const lv_img_dsc_t* img_dsc = TarotImg_GetCardDsc(fortune->card_ids[i]);
        
        if (img_dsc != NULL) {
            lv_img_set_src(g_tarot_ui.card_imgs[i], img_dsc);
            
            /* 逆位处理 - 旋转180度 */
            if (fortune->reversed[i]) {
                lv_img_set_angle(g_tarot_ui.card_imgs[i], 1800);  /* 180度，单位0.1度 */
                lv_img_set_pivot(g_tarot_ui.card_imgs[i], CARD_W / 2, CARD_H / 2);
            } else {
                lv_img_set_angle(g_tarot_ui.card_imgs[i], 0);
            }
        }
        
        lv_obj_clear_flag(g_tarot_ui.card_imgs[i], LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(g_tarot_ui.card_borders[i], LV_OBJ_FLAG_HIDDEN);
    }
    
    /* ====== 关键词 ====== */
    char keyword_buf[64];
    snprintf(keyword_buf, sizeof(keyword_buf), "> %s <", s_keywords[fortune->keyword_idx]);
    lv_label_set_text(g_tarot_ui.keyword_label, keyword_buf);
    lv_obj_clear_flag(g_tarot_ui.keyword_label, LV_OBJ_FLAG_HIDDEN);
    
    /* ====== 进度条 ====== */
    /* 删除旧的进度条 */
    if (g_tarot_ui.health_bar) lv_obj_del(g_tarot_ui.health_bar);
    if (g_tarot_ui.wealth_bar) lv_obj_del(g_tarot_ui.wealth_bar);
    if (g_tarot_ui.love_bar)   lv_obj_del(g_tarot_ui.love_bar);
    if (g_tarot_ui.spirit_bar) lv_obj_del(g_tarot_ui.spirit_bar);
    
    /* 创建新进度条 */
    g_tarot_ui.health_bar = create_segmented_bar(g_tarot_ui.screen, 
        28, PROGRESS_Y + 2, fortune->health_score, lv_color_hex(0xFF3366));
    g_tarot_ui.wealth_bar = create_segmented_bar(g_tarot_ui.screen,
        SCREEN_WIDTH / 2 + 28, PROGRESS_Y + 2, fortune->wealth_score, lv_color_hex(0xFFD700));
    g_tarot_ui.love_bar = create_segmented_bar(g_tarot_ui.screen,
        28, PROGRESS_Y + PROGRESS_ROW_H + 2, fortune->love_score, lv_color_hex(0xFF99CC));
    g_tarot_ui.spirit_bar = create_segmented_bar(g_tarot_ui.screen,
        SCREEN_WIDTH / 2 + 28, PROGRESS_Y + PROGRESS_ROW_H + 2, fortune->spirit_score, lv_color_hex(0xCC66FF));
    
    /* 显示图标 */
    lv_obj_clear_flag(g_tarot_ui.health_icon, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(g_tarot_ui.wealth_icon, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(g_tarot_ui.love_icon, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(g_tarot_ui.spirit_icon, LV_OBJ_FLAG_HIDDEN);
    
    /* ====== 幸运数字 ====== */
    char lucky_str[32];
    snprintf(lucky_str, sizeof(lucky_str), "[#] LUCKY: %d, %d, %d",
             fortune->lucky_numbers[0],
             fortune->lucky_numbers[1],
             fortune->lucky_numbers[2]);
    lv_label_set_text(g_tarot_ui.lucky_num_label, lucky_str);
    lv_obj_clear_flag(g_tarot_ui.lucky_num_label, LV_OBJ_FLAG_HIDDEN);
    
    /* ====== 幸运颜色 ====== */
    const lucky_color_info_t* color_info = &s_lucky_colors[fortune->lucky_color_idx];
    lv_obj_set_style_bg_color(g_tarot_ui.lucky_color_box, color_info->color, 0);
    lv_label_set_text(g_tarot_ui.lucky_color_label, color_info->name);
    lv_obj_set_style_text_color(g_tarot_ui.lucky_color_label, color_info->color, 0);
    lv_obj_clear_flag(g_tarot_ui.lucky_color_box, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(g_tarot_ui.lucky_color_label, LV_OBJ_FLAG_HIDDEN);
}

void TarotUI_UpdateTime(uint8_t hour, uint8_t minute)
{
    char time_str[8];
    snprintf(time_str, sizeof(time_str), "%02d:%02d", hour, minute);
    lv_label_set_text(g_tarot_ui.time_label, time_str);
}

void TarotUI_UpdateBattery(uint8_t percent)
{
    /* 更新电池显示 - 清除旧的填充并重新绘制 */
    /* 这里简化处理，后续可以优化 */
    uint8_t bars = (percent * 3) / 100;
    if (bars > 3) bars = 3;
    
    /* 先删除旧的电量条 */
    lv_obj_clean(g_tarot_ui.battery_cont);
    
    /* 绘制新的电量条 */
    lv_color_t bar_color = (percent > 20) ? lv_color_hex(0x00FF00) : lv_color_hex(0xFF0000);
    
    for (uint8_t i = 0; i < bars; i++) {
        lv_obj_t* bar = lv_obj_create(g_tarot_ui.battery_cont);
        lv_obj_remove_style_all(bar);
        lv_obj_set_size(bar, 7, 10);
        lv_obj_set_pos(bar, 2 + i * 9, 2);
        lv_obj_set_style_bg_color(bar, bar_color, 0);
        lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, 0);
    }
}

const char* TarotUI_GetKeyword(uint8_t idx)
{
    if (idx < KEYWORD_COUNT) {
        return s_keywords[idx];
    }
    return "UNKNOWN";
}

const char* TarotUI_GetCardName(uint8_t card_id)
{
    if (card_id < TAROT_CARD_TOTAL_COUNT) {
        return s_card_names[card_id].name_en;
    }
    return "UNKNOWN";
}

const lucky_color_info_t* TarotUI_GetLuckyColor(uint8_t idx)
{
    if (idx < LUCKY_COLOR_COUNT) {
        return &s_lucky_colors[idx];
    }
    return &s_lucky_colors[0];
}

/**
 * @brief 翻牌动画 (使用LVGL动画系统)
 */
void TarotUI_AnimRevealCard(uint8_t card_idx)
{
    if (card_idx >= 3) return;
    
    /* 简单的渐显动画 */
    lv_obj_t* card = g_tarot_ui.card_imgs[card_idx];
    lv_obj_t* border = g_tarot_ui.card_borders[card_idx];
    
    /* 清除隐藏标志 */
    lv_obj_clear_flag(card, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(border, LV_OBJ_FLAG_HIDDEN);
    
    /* 创建缩放动画 */
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, card);
    lv_anim_set_values(&a, 0, 256);  /* 从0到正常大小 */
    lv_anim_set_time(&a, 300);
    lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)lv_img_set_zoom);
    lv_anim_start(&a);
}
