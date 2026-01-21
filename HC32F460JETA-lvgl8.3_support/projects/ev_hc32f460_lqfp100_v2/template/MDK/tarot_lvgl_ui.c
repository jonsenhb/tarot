/**
 *******************************************************************************
 * @file  tarot_lvgl_ui.c
 * @brief 塔罗牌占卜系统 - LVGL UI界面实现 (优化版)
 * @note  屏幕分辨率: 240x320
 *        改进: 三张牌同时可见的3D轮播效果
 *******************************************************************************
 */

 #include "tarot_lvgl_ui.h"
 #include "tarot_lvgl_images.h"
 #include "tarot_icons.h"
 #include <stdio.h>
 #include <string.h>
 #include <stdlib.h>
 
 /*******************************************************************************
  * 屏幕与布局常量定义
  ******************************************************************************/
 
 #define SCREEN_WIDTH            240
 #define SCREEN_HEIGHT           320
 
 /* 日期显示位置 - 右移并留间距 */
 #define DATE_X                  15
 #define DATE_Y                  8
 
 /* 塔罗牌轮播区域 - 三张牌同时可见 */
 #define CAROUSEL_Y              55
 #define CAROUSEL_H              160
 #define CAROUSEL_CENTER_X       (SCREEN_WIDTH / 2)
 #define CAROUSEL_CENTER_Y       (CAROUSEL_Y + CAROUSEL_H / 2)
 
 /* 卡牌尺寸 - 根据实际图片调整 */
 #define CARD_W                  80      /* 与转换时设置的宽度一致 */
 #define CARD_H                  120     /* 与转换时设置的高度一致 */
 
 /* 轮播参数 - 三张牌同时可见 */
 #define CARD_CENTER_ZOOM        256     /* 中心卡牌原始大小 (1.0x) */
 #define CARD_SIDE_ZOOM          180     /* 侧边卡牌 (0.70x) */
 #define CARD_SIDE_OFFSET_X      70      /* 侧边卡牌X偏移 */
 #define CARD_SIDE_OFFSET_Y      10      /* 侧边卡牌Y偏移(略微下沉) */
 #define CARD_CENTER_OPA         255     /* 中心牌透明度 100% */
 #define CARD_SIDE_OPA           160     /* 侧边牌透明度 63% */
 
 /* 关键词区域 */
 #define KEYWORD_Y               220
 
 /* 进度条区域 */
 #define PROGRESS_Y              242
 #define PROGRESS_ROW_H          24
 #define PROGRESS_BAR_W          68
 #define PROGRESS_BAR_H          12
 
 /* 底部信息 */
 #define BOTTOM_Y                295
 
 /* 轮播动画参数 */
 #define CAROUSEL_ANIM_TIME      300     /* 切换动画时间 ms - 减少以提升流畅度 */
 #define CAROUSEL_AUTO_TIME      3500    /* 自动轮播间隔 ms */
 
 /* 塔罗牌抽取参数 */
 #define TAROT_TOTAL_CARDS       78      /* 完整牌组78张 */
 
 /*******************************************************************************
  * 全局变量
  ******************************************************************************/
 
 tarot_ui_objects_t g_tarot_ui;
 daily_fortune_t g_current_fortune;
 
 /* 轮播状态 */
 static int8_t s_carousel_center_idx = 0;
 static lv_timer_t* s_carousel_timer = NULL;
 static bool s_carousel_animating = false;
 
 /*******************************************************************************
  * 静态数据
  ******************************************************************************/
 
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
     "PASSION",
     "CREATIVITY",
     "EMOTION",
     "INTELLECT",
     "PROSPERITY",
     "GROWTH",
     "CONFLICT",
     "VICTORY",
 };
 #define KEYWORD_COUNT   (sizeof(s_keywords) / sizeof(s_keywords[0]))
 
 /* 幸运颜色 */
 static const lucky_color_info_t s_lucky_colors[] = {
     {{.full = 0xF800}, "RED"},
     {{.full = 0xFD20}, "ORANGE"},
     {{.full = 0xFFE0}, "YELLOW"},
     {{.full = 0x07E0}, "GREEN"},
     {{.full = 0x07FF}, "CYAN"},
     {{.full = 0x001F}, "BLUE"},
     {{.full = 0x780F}, "PURPLE"},
     {{.full = 0xF81F}, "MAGENTA"},
     {{.full = 0xFFFF}, "WHITE"},
     {{.full = 0xFEA0}, "GOLD"},
     {{.full = 0xC618}, "SILVER"},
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
 
 static void init_styles(void)
 {
     lv_style_init(&style_bg);
     lv_style_set_bg_color(&style_bg, lv_color_black());
 }
 
 /*******************************************************************************
  * 轮播辅助函数
  ******************************************************************************/
 
 /**
  * @brief 获取卡牌在轮播中的位置参数
  * @param slot 相对位置: -1=左侧, 0=中心, 1=右侧
  */
 static void get_carousel_position(int8_t slot, int16_t* out_x, int16_t* out_y, 
                                    uint16_t* out_zoom, uint8_t* out_opa)
 {
     switch (slot) {
         case 0:  /* 中心 - 最大最亮 */
             *out_x = CAROUSEL_CENTER_X - CARD_W / 2;
             *out_y = CAROUSEL_CENTER_Y - CARD_H / 2 - 8;
             *out_zoom = CARD_CENTER_ZOOM;
             *out_opa = CARD_CENTER_OPA;
             break;
         case -1: /* 左侧 - 小一点暗一点 */
             *out_x = CAROUSEL_CENTER_X - CARD_SIDE_OFFSET_X - CARD_W / 2;
             *out_y = CAROUSEL_CENTER_Y - CARD_H / 2 + CARD_SIDE_OFFSET_Y;
             *out_zoom = CARD_SIDE_ZOOM;
             *out_opa = CARD_SIDE_OPA;
             break;
         case 1:  /* 右侧 - 小一点暗一点 */
             *out_x = CAROUSEL_CENTER_X + CARD_SIDE_OFFSET_X - CARD_W / 2;
             *out_y = CAROUSEL_CENTER_Y - CARD_H / 2 + CARD_SIDE_OFFSET_Y;
             *out_zoom = CARD_SIDE_ZOOM;
             *out_opa = CARD_SIDE_OPA;
             break;
         default:
             *out_x = CAROUSEL_CENTER_X - CARD_W / 2;
             *out_y = CAROUSEL_CENTER_Y - CARD_H / 2;
             *out_zoom = CARD_SIDE_ZOOM;
             *out_opa = 0;
             break;
     }
 }
 
 /**
  * @brief 计算牌索引到轮播槽位的映射
  */
 static int8_t get_slot_for_card(uint8_t card_idx, uint8_t center_idx)
 {
     int8_t diff = (int8_t)card_idx - (int8_t)center_idx;
     
     if (diff == 2 || diff == -1) return -1;  /* 左侧 */
     if (diff == 0) return 0;                  /* 中心 */
     if (diff == 1 || diff == -2) return 1;    /* 右侧 */
     
     return 0;
 }
 
 /**
  * @brief 更新指示点显示 (已禁用)
  */
 static void update_carousel_dots(void)
 {
     /* 指示点已移除，此函数保留但不执行操作 */
 }
 
 /**
  * @brief 更新单张卡牌的位置 (无动画)
  */
 static void update_card_position(uint8_t card_idx, int8_t slot)
 {
     int16_t x, y;
     uint16_t zoom;
     uint8_t opa;
     
     get_carousel_position(slot, &x, &y, &zoom, &opa);
     
     lv_obj_t* card = g_tarot_ui.card_imgs[card_idx];
     
     /* 设置位置和属性 */
     lv_obj_set_pos(card, x, y);
     lv_img_set_zoom(card, zoom);
     lv_obj_set_style_img_opa(card, opa, 0);
     
     /* 设置层级: 中心在最上层 */
     if (slot == 0) {
         lv_obj_move_foreground(card);
     }
 }
 
 /*******************************************************************************
  * 轮播动画
  ******************************************************************************/
 
 static void carousel_anim_x_cb(void* var, int32_t v)
 {
     lv_obj_set_x((lv_obj_t*)var, (int16_t)v);
 }
 
 static void carousel_anim_y_cb(void* var, int32_t v)
 {
     lv_obj_set_y((lv_obj_t*)var, (int16_t)v);
 }
 
 static void carousel_anim_zoom_cb(void* var, int32_t v)
 {
     lv_img_set_zoom((lv_obj_t*)var, (uint16_t)v);
 }
 
 static void carousel_anim_opa_cb(void* var, int32_t v)
 {
     lv_obj_set_style_img_opa((lv_obj_t*)var, (uint8_t)v, 0);
 }
 
 static void carousel_anim_ready_cb(lv_anim_t* a)
 {
     s_carousel_animating = false;
     
     /* 更新层级 */
     for (int i = 0; i < 3; i++) {
         int8_t slot = get_slot_for_card(i, s_carousel_center_idx);
         if (slot == 0) {
             lv_obj_move_foreground(g_tarot_ui.card_imgs[i]);
         }
     }
     
     /* 更新指示点 */
     update_carousel_dots();
 }
 
 /**
  * @brief 执行轮播切换动画
  */
 static void carousel_animate_to(int8_t direction)
 {
     if (s_carousel_animating) return;
     s_carousel_animating = true;
     
     /* 计算新的中心索引 */
     int8_t new_center = s_carousel_center_idx + direction;
     if (new_center < 0) new_center = 2;
     if (new_center > 2) new_center = 0;
     
     /* 为每张牌创建动画 */
     for (int i = 0; i < 3; i++) {
         int8_t old_slot = get_slot_for_card(i, s_carousel_center_idx);
         int8_t new_slot = get_slot_for_card(i, new_center);
         
         int16_t old_x, old_y, new_x, new_y;
         uint16_t old_zoom, new_zoom;
         uint8_t old_opa, new_opa;
         
         get_carousel_position(old_slot, &old_x, &old_y, &old_zoom, &old_opa);
         get_carousel_position(new_slot, &new_x, &new_y, &new_zoom, &new_opa);
         
         lv_obj_t* card = g_tarot_ui.card_imgs[i];
         
         /* X位置动画 */
         lv_anim_t a_x;
         lv_anim_init(&a_x);
         lv_anim_set_var(&a_x, card);
         lv_anim_set_values(&a_x, old_x, new_x);
         lv_anim_set_time(&a_x, CAROUSEL_ANIM_TIME);
         lv_anim_set_path_cb(&a_x, lv_anim_path_ease_in_out);
         lv_anim_set_exec_cb(&a_x, carousel_anim_x_cb);
         lv_anim_start(&a_x);
         
         /* Y位置动画 */
         lv_anim_t a_y;
         lv_anim_init(&a_y);
         lv_anim_set_var(&a_y, card);
         lv_anim_set_values(&a_y, old_y, new_y);
         lv_anim_set_time(&a_y, CAROUSEL_ANIM_TIME);
         lv_anim_set_path_cb(&a_y, lv_anim_path_ease_in_out);
         lv_anim_set_exec_cb(&a_y, carousel_anim_y_cb);
         lv_anim_start(&a_y);
         
         /* 缩放动画 */
         lv_anim_t a_zoom;
         lv_anim_init(&a_zoom);
         lv_anim_set_var(&a_zoom, card);
         lv_anim_set_values(&a_zoom, old_zoom, new_zoom);
         lv_anim_set_time(&a_zoom, CAROUSEL_ANIM_TIME);
         lv_anim_set_path_cb(&a_zoom, lv_anim_path_ease_in_out);
         lv_anim_set_exec_cb(&a_zoom, carousel_anim_zoom_cb);
         lv_anim_start(&a_zoom);
         
         /* 透明度动画 */
         lv_anim_t a_opa;
         lv_anim_init(&a_opa);
         lv_anim_set_var(&a_opa, card);
         lv_anim_set_values(&a_opa, old_opa, new_opa);
         lv_anim_set_time(&a_opa, CAROUSEL_ANIM_TIME);
         lv_anim_set_path_cb(&a_opa, lv_anim_path_ease_in_out);
         lv_anim_set_exec_cb(&a_opa, carousel_anim_opa_cb);
         
         /* 最后一个动画添加完成回调 */
         if (i == 2) {
             lv_anim_set_ready_cb(&a_opa, carousel_anim_ready_cb);
         }
         lv_anim_start(&a_opa);
     }
     
     s_carousel_center_idx = new_center;
 }
 
 /**
  * @brief 自动轮播定时器回调
  */
 static void carousel_timer_cb(lv_timer_t* timer)
 {
     carousel_animate_to(1);
 }
 
 void TarotUI_StartCarousel(void)
 {
     if (s_carousel_timer == NULL) {
         s_carousel_timer = lv_timer_create(carousel_timer_cb, CAROUSEL_AUTO_TIME, NULL);
     }
 }
 
 void TarotUI_StopCarousel(void)
 {
     if (s_carousel_timer != NULL) {
         lv_timer_del(s_carousel_timer);
         s_carousel_timer = NULL;
     }
 }
 
 void TarotUI_CarouselNext(void)
 {
     if (s_carousel_timer) {
         lv_timer_reset(s_carousel_timer);
     }
     carousel_animate_to(1);
 }
 
 void TarotUI_CarouselPrev(void)
 {
     if (s_carousel_timer) {
         lv_timer_reset(s_carousel_timer);
     }
     carousel_animate_to(-1);
 }
 
 /*******************************************************************************
  * 辅助函数
  ******************************************************************************/
 
 /**
  * @brief 创建像素风格进度条
  */
 static lv_obj_t* create_segmented_bar(lv_obj_t* parent, int16_t x, int16_t y, 
                                        uint8_t value, lv_color_t color)
 {
     lv_obj_t* cont = lv_obj_create(parent);
     lv_obj_remove_style_all(cont);
     lv_obj_set_size(cont, PROGRESS_BAR_W, PROGRESS_BAR_H);
     lv_obj_set_pos(cont, x, y);
     lv_obj_set_style_bg_color(cont, lv_color_hex(0x222244), 0);
     lv_obj_set_style_bg_opa(cont, LV_OPA_COVER, 0);
     lv_obj_set_style_radius(cont, 2, 0);
     lv_obj_clear_flag(cont, LV_OBJ_FLAG_SCROLLABLE);
     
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
 
 /*******************************************************************************
  * 公共函数实现
  ******************************************************************************/
 
 void TarotUI_Init(void)
 {
     memset(&g_tarot_ui, 0, sizeof(g_tarot_ui));
     memset(&g_current_fortune, 0, sizeof(g_current_fortune));
     s_carousel_center_idx = 0;
     s_carousel_timer = NULL;
     s_carousel_animating = false;
     init_styles();
 }
 
 void TarotUI_CreateMainScreen(void)
 {
     /* 创建主屏幕 */
     g_tarot_ui.screen = lv_obj_create(NULL);
     lv_obj_set_style_bg_color(g_tarot_ui.screen, lv_color_black(), 0);
     lv_obj_clear_flag(g_tarot_ui.screen, LV_OBJ_FLAG_SCROLLABLE);
     
     /* ====== 背景图 (已包含 DAILY AUGURY 标题) ====== */
     g_tarot_ui.bg_img = lv_img_create(g_tarot_ui.screen);
     lv_img_set_src(g_tarot_ui.bg_img, TarotImg_GetBackgroundDsc());
     lv_obj_set_pos(g_tarot_ui.bg_img, 0, 0);
     
     /* ====== 日期显示 (改为月/日格式) ====== */
     g_tarot_ui.time_label = lv_label_create(g_tarot_ui.screen);
     lv_label_set_text(g_tarot_ui.time_label, "01/20");
     lv_obj_set_pos(g_tarot_ui.time_label, DATE_X, DATE_Y);
     lv_obj_set_style_text_color(g_tarot_ui.time_label, lv_color_white(), 0);
     lv_obj_set_style_text_font(g_tarot_ui.time_label, &lv_font_montserrat_12, 0);
     
     /* ====== 电池图标 ====== */
     g_tarot_ui.battery_cont = lv_obj_create(g_tarot_ui.screen);
     lv_obj_remove_style_all(g_tarot_ui.battery_cont);
     lv_obj_set_size(g_tarot_ui.battery_cont, 26, 12);
     lv_obj_set_pos(g_tarot_ui.battery_cont, 202, 8);
     lv_obj_set_style_border_color(g_tarot_ui.battery_cont, lv_color_white(), 0);
     lv_obj_set_style_border_width(g_tarot_ui.battery_cont, 1, 0);
     lv_obj_set_style_radius(g_tarot_ui.battery_cont, 2, 0);
     lv_obj_set_style_bg_opa(g_tarot_ui.battery_cont, LV_OPA_TRANSP, 0);
     lv_obj_clear_flag(g_tarot_ui.battery_cont, LV_OBJ_FLAG_SCROLLABLE);
     
     /* 电池帽 */
     lv_obj_t* batt_cap = lv_obj_create(g_tarot_ui.screen);
     lv_obj_remove_style_all(batt_cap);
     lv_obj_set_size(batt_cap, 2, 5);
     lv_obj_set_pos(batt_cap, 228, 11);
     lv_obj_set_style_bg_color(batt_cap, lv_color_white(), 0);
     lv_obj_set_style_bg_opa(batt_cap, LV_OPA_COVER, 0);
     
     /* ====== 轮播指示点 (已移除) ====== */
     /* 不再创建指示点 */
     for (int i = 0; i < 3; i++) {
         g_tarot_ui.carousel_dots[i] = NULL;
     }
     
     /* ====== 塔罗牌 (只创建图像，不创建边框) ====== */
     for (int i = 0; i < 3; i++) {
         g_tarot_ui.card_imgs[i] = lv_img_create(g_tarot_ui.screen);
         lv_img_set_pivot(g_tarot_ui.card_imgs[i], CARD_W / 2, CARD_H / 2);
         lv_obj_add_flag(g_tarot_ui.card_imgs[i], LV_OBJ_FLAG_HIDDEN);
         
         /* 设置抗锯齿，减少缩放时的边缘伪影 */
         lv_img_set_antialias(g_tarot_ui.card_imgs[i], true);
         
         /* 不再创建边框对象，避免白色框问题 */
         g_tarot_ui.card_borders[i] = NULL;
     }
     
     /* ====== 关键词 ====== */
     g_tarot_ui.keyword_label = lv_label_create(g_tarot_ui.screen);
     lv_label_set_text(g_tarot_ui.keyword_label, "> TRANSFORMATION <");
     lv_obj_set_width(g_tarot_ui.keyword_label, SCREEN_WIDTH);
     lv_obj_set_style_text_align(g_tarot_ui.keyword_label, LV_TEXT_ALIGN_CENTER, 0);
     lv_obj_set_pos(g_tarot_ui.keyword_label, 0, KEYWORD_Y);
     lv_obj_set_style_text_color(g_tarot_ui.keyword_label, lv_color_white(), 0);
     lv_obj_set_style_text_font(g_tarot_ui.keyword_label, &lv_font_montserrat_12, 0);
     lv_obj_add_flag(g_tarot_ui.keyword_label, LV_OBJ_FLAG_HIDDEN);
     
     /* ====== 进度条区域 ====== */
     g_tarot_ui.health_icon = lv_img_create(g_tarot_ui.screen);
     lv_img_set_src(g_tarot_ui.health_icon, &icon_heart);
     lv_obj_set_pos(g_tarot_ui.health_icon, 6, PROGRESS_Y);
     lv_obj_add_flag(g_tarot_ui.health_icon, LV_OBJ_FLAG_HIDDEN);
     
     g_tarot_ui.wealth_icon = lv_img_create(g_tarot_ui.screen);
     lv_img_set_src(g_tarot_ui.wealth_icon, &icon_coin);
     lv_obj_set_pos(g_tarot_ui.wealth_icon, SCREEN_WIDTH / 2 + 6, PROGRESS_Y);
     lv_obj_add_flag(g_tarot_ui.wealth_icon, LV_OBJ_FLAG_HIDDEN);
     
     g_tarot_ui.love_icon = lv_img_create(g_tarot_ui.screen);
     lv_img_set_src(g_tarot_ui.love_icon, &icon_hourglass);
     lv_obj_set_pos(g_tarot_ui.love_icon, 6, PROGRESS_Y + PROGRESS_ROW_H);
     lv_obj_add_flag(g_tarot_ui.love_icon, LV_OBJ_FLAG_HIDDEN);
     
     g_tarot_ui.spirit_icon = lv_img_create(g_tarot_ui.screen);
     lv_img_set_src(g_tarot_ui.spirit_icon, &icon_eye);
     lv_obj_set_pos(g_tarot_ui.spirit_icon, SCREEN_WIDTH / 2 + 6, PROGRESS_Y + PROGRESS_ROW_H);
     lv_obj_add_flag(g_tarot_ui.spirit_icon, LV_OBJ_FLAG_HIDDEN);
     
     /* ====== 底部信息 ====== */
     g_tarot_ui.lucky_num_label = lv_label_create(g_tarot_ui.screen);
     lv_label_set_text(g_tarot_ui.lucky_num_label, "[#] LUCKY: 3, 7, 9");
     lv_obj_set_pos(g_tarot_ui.lucky_num_label, 8, BOTTOM_Y);
     lv_obj_set_style_text_color(g_tarot_ui.lucky_num_label, lv_color_white(), 0);
     lv_obj_set_style_text_font(g_tarot_ui.lucky_num_label, &lv_font_montserrat_12, 0);
     lv_obj_add_flag(g_tarot_ui.lucky_num_label, LV_OBJ_FLAG_HIDDEN);
     
     g_tarot_ui.lucky_color_box = lv_obj_create(g_tarot_ui.screen);
     lv_obj_remove_style_all(g_tarot_ui.lucky_color_box);
     lv_obj_set_size(g_tarot_ui.lucky_color_box, 10, 10);
     lv_obj_set_pos(g_tarot_ui.lucky_color_box, 168, BOTTOM_Y + 2);
     lv_obj_set_style_bg_color(g_tarot_ui.lucky_color_box, lv_color_hex(0x00FFFF), 0);
     lv_obj_set_style_bg_opa(g_tarot_ui.lucky_color_box, LV_OPA_COVER, 0);
     lv_obj_set_style_border_color(g_tarot_ui.lucky_color_box, lv_color_white(), 0);
     lv_obj_set_style_border_width(g_tarot_ui.lucky_color_box, 1, 0);
     lv_obj_add_flag(g_tarot_ui.lucky_color_box, LV_OBJ_FLAG_HIDDEN);
     
     g_tarot_ui.lucky_color_label = lv_label_create(g_tarot_ui.screen);
     lv_label_set_text(g_tarot_ui.lucky_color_label, "CYAN");
     lv_obj_set_pos(g_tarot_ui.lucky_color_label, 182, BOTTOM_Y);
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
     
     /* 经典塔罗牌玩法: 从78张牌中随机抽取3张不重复的牌 */
     uint8_t used[TAROT_TOTAL_CARDS] = {0};
     
     for (int i = 0; i < 3; i++) {
         uint8_t card_id;
         do {
             card_id = rand_next() % TAROT_TOTAL_CARDS;
         } while (used[card_id]);
         
         used[card_id] = 1;
         g_current_fortune.card_ids[i] = card_id;
         /* 30%概率逆位 - 经典塔罗牌玩法 */
         g_current_fortune.reversed[i] = (rand_next() % 100) < 30;
     }
     
     /* 生成分数 */
     g_current_fortune.health_score = 30 + (rand_next() % 60);
     g_current_fortune.wealth_score = 30 + (rand_next() % 60);
     g_current_fortune.love_score   = 30 + (rand_next() % 60);
     g_current_fortune.spirit_score = 30 + (rand_next() % 60);
     
     /* 关键词 */
     g_current_fortune.keyword_idx = rand_next() % KEYWORD_COUNT;
     
     /* 幸运数字 */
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
     
     /* 重置轮播状态 */
     s_carousel_center_idx = 0;
     TarotUI_StopCarousel();
     
     /* ====== 设置三张塔罗牌 ====== */
     for (int i = 0; i < 3; i++) {
         const lv_img_dsc_t* img_dsc = TarotImg_GetCardDsc(fortune->card_ids[i]);
         
         if (img_dsc != NULL) {
             lv_img_set_src(g_tarot_ui.card_imgs[i], img_dsc);
             
             /* 逆位处理 */
             if (fortune->reversed[i]) {
                 lv_img_set_angle(g_tarot_ui.card_imgs[i], 1800);
             } else {
                 lv_img_set_angle(g_tarot_ui.card_imgs[i], 0);
             }
         }
         
         /* 计算初始位置 */
         int8_t slot = get_slot_for_card(i, 0);
         update_card_position(i, slot);
         
         lv_obj_clear_flag(g_tarot_ui.card_imgs[i], LV_OBJ_FLAG_HIDDEN);
     }
     
     /* 指示点已移除，不再显示 */
     
     /* ====== 关键词 ====== */
     char keyword_buf[64];
     snprintf(keyword_buf, sizeof(keyword_buf), "> %s <", s_keywords[fortune->keyword_idx]);
     lv_label_set_text(g_tarot_ui.keyword_label, keyword_buf);
     lv_obj_clear_flag(g_tarot_ui.keyword_label, LV_OBJ_FLAG_HIDDEN);
     
     /* ====== 进度条 ====== */
     if (g_tarot_ui.health_bar) lv_obj_del(g_tarot_ui.health_bar);
     if (g_tarot_ui.wealth_bar) lv_obj_del(g_tarot_ui.wealth_bar);
     if (g_tarot_ui.love_bar)   lv_obj_del(g_tarot_ui.love_bar);
     if (g_tarot_ui.spirit_bar) lv_obj_del(g_tarot_ui.spirit_bar);
     
     g_tarot_ui.health_bar = create_segmented_bar(g_tarot_ui.screen, 
         26, PROGRESS_Y + 2, fortune->health_score, lv_color_hex(0xFF3366));
     g_tarot_ui.wealth_bar = create_segmented_bar(g_tarot_ui.screen,
         SCREEN_WIDTH / 2 + 26, PROGRESS_Y + 2, fortune->wealth_score, lv_color_hex(0xFFD700));
     g_tarot_ui.love_bar = create_segmented_bar(g_tarot_ui.screen,
         26, PROGRESS_Y + PROGRESS_ROW_H + 2, fortune->love_score, lv_color_hex(0xFF99CC));
     g_tarot_ui.spirit_bar = create_segmented_bar(g_tarot_ui.screen,
         SCREEN_WIDTH / 2 + 26, PROGRESS_Y + PROGRESS_ROW_H + 2, fortune->spirit_score, lv_color_hex(0xCC66FF));
     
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
     
     /* 启动自动轮播 */
     TarotUI_StartCarousel();
 }
 
 /**
  * @brief 更新日期显示 (月/日格式)
  */
 void TarotUI_UpdateDate(uint8_t month, uint8_t day)
 {
     char date_str[8];
     snprintf(date_str, sizeof(date_str), "%02d/%02d", month, day);
     lv_label_set_text(g_tarot_ui.time_label, date_str);
 }
 
 /* 保留旧函数名兼容 */
 void TarotUI_UpdateTime(uint8_t hour, uint8_t minute)
 {
     /* 现在改为显示日期，这里hour当作month，minute当作day */
     TarotUI_UpdateDate(hour, minute);
 }
 
 void TarotUI_UpdateBattery(uint8_t percent)
 {
     uint8_t bars = (percent * 3) / 100;
     if (bars > 3) bars = 3;
     
     lv_obj_clean(g_tarot_ui.battery_cont);
     
     lv_color_t bar_color = (percent > 20) ? lv_color_hex(0x00FF00) : lv_color_hex(0xFF0000);
     
     for (uint8_t i = 0; i < bars; i++) {
         lv_obj_t* bar = lv_obj_create(g_tarot_ui.battery_cont);
         lv_obj_remove_style_all(bar);
         lv_obj_set_size(bar, 6, 8);
         lv_obj_set_pos(bar, 2 + i * 8, 2);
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
     /* 使用tarot_lvgl_images模块中的函数 */
     return TarotImg_GetCardNameEN(card_id);
 }
 
 const lucky_color_info_t* TarotUI_GetLuckyColor(uint8_t idx)
 {
     if (idx < LUCKY_COLOR_COUNT) {
         return &s_lucky_colors[idx];
     }
     return &s_lucky_colors[0];
 }