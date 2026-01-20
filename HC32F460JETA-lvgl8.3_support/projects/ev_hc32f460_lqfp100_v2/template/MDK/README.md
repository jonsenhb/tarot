# 塔罗牌每日占卜 LVGL UI

## 📁 文件说明

```
tarot_ui/
├── tarot_lvgl_ui.h          # UI接口头文件
├── tarot_lvgl_ui.c          # UI主实现
├── tarot_lvgl_images.h      # 图像资源声明
├── tarot_lvgl_images.c      # 图像资源定义
├── tarot_icons.h            # 像素图标声明
├── tarot_icons.c            # 像素图标数据
├── tarot_app_example.c      # 应用示例代码
└── README.md                # 本说明文档
```

## 🚀 快速开始

### 1. 添加文件到项目

将所有 `.c` 和 `.h` 文件复制到你的项目 `source/` 目录下。

### 2. 添加原始图像文件

确保以下图像数据文件已添加到项目中：
- `img_tarot_fool.c`
- `img_tarot_magician.c`
- `img_tarot_priestess.c`
- `img_background.c`

### 3. 修改 main.c

```c
#include "tarot_lvgl_ui.h"

int main(void)
{
    /* 系统初始化... */
    
    /* LVGL初始化 */
    lv_init();
    lv_port_disp_init();
    
    /* 塔罗牌UI初始化 */
    TarotUI_Init();
    TarotUI_CreateMainScreen();
    
    /* 执行占卜 (使用日期作为种子) */
    uint32_t seed = TarotUI_GenerateDateSeed(2025, 1, 15);
    TarotUI_DoDailyReading(seed);
    
    /* 主循环 */
    while (1) {
        lv_timer_handler();
        DDL_DelayMS(5);
    }
}
```

## 📐 屏幕布局 (240×320)

```
┌──────────────────────────────────────┐
│  23:45        <DAILY>        [████]  │  状态栏 (0-28)
│               AUGURY                 │  标题区 (30-70)
│  ┌────────┐ ┌────────┐ ┌────────┐   │
│  │        │ │        │ │        │   │  塔罗牌区
│  │ 愚者   │ │ 魔术师 │ │ 女祭司 │   │  (75-171)
│  │        │ │        │ │        │   │  64×96像素
│  └────────┘ └────────┘ └────────┘   │
│         > TRANSFORMATION <           │  关键词 (180)
│  ❤️ ████▓▓  💰 ███▓▓▓               │  进度条区
│  ⏳ ████▓▓  👁 █████▓               │  (208-264)
│  ─────────────────────────────────── │  分隔线 (285)
│  [#] LUCKY: 3,7,9  · [■] CYAN       │  底部信息 (295)
└──────────────────────────────────────┘
```

## 🔧 API 参考

### 初始化
```c
void TarotUI_Init(void);           // 初始化UI模块
void TarotUI_CreateMainScreen(void); // 创建主屏幕
```

### 占卜
```c
void TarotUI_DoDailyReading(uint32_t seed);  // 执行占卜并显示
uint32_t TarotUI_GenerateDateSeed(uint16_t year, uint8_t month, uint8_t day);
```

### 更新显示
```c
void TarotUI_UpdateTime(uint8_t hour, uint8_t minute);
void TarotUI_UpdateBattery(uint8_t percent);
void TarotUI_ShowResult(const daily_fortune_t* fortune);
```

### 动画
```c
void TarotUI_AnimRevealCard(uint8_t card_idx);  // 翻牌动画
```

## 🎨 颜色定义

| 名称 | RGB565 | 用途 |
|------|--------|------|
| 黑色 | 0x0000 | 背景 |
| 白色 | 0xFFFF | 文字/边框 |
| 青色 | 0x07FF | 标题/高亮 |
| 红色 | 0xF800 | 健康进度条 |
| 金色 | 0xFEA0 | 财富进度条 |
| 粉色 | 0xFBE0 | 爱情进度条 |
| 紫色 | 0x780F | 灵力进度条 |

## 📝 数据结构

```c
typedef struct {
    uint8_t     card_ids[3];      // 三张牌ID
    bool        reversed[3];       // 是否逆位
    uint8_t     health_score;      // 健康 0-100
    uint8_t     wealth_score;      // 财富 0-100
    uint8_t     love_score;        // 爱情 0-100
    uint8_t     spirit_score;      // 灵力 0-100
    uint8_t     keyword_idx;       // 关键词索引
    uint8_t     lucky_numbers[3];  // 幸运数字
    uint8_t     lucky_color_idx;   // 幸运颜色索引
} daily_fortune_t;
```

## ⚠️ 注意事项

1. **LVGL版本**: 本代码基于 LVGL v8.x 编写，如使用 v9.x 需要修改部分API

2. **字体**: 使用 `lv_font_montserrat_12/14/16`，确保在 `lv_conf.h` 中启用：
   ```c
   #define LV_FONT_MONTSERRAT_12    1
   #define LV_FONT_MONTSERRAT_14    1
   #define LV_FONT_MONTSERRAT_16    1
   ```

3. **图像格式**: RGB565 小端序，与你的LCD驱动保持一致

4. **内存**: 背景图约150KB，三张塔罗牌共约37KB

## 🔗 按键集成示例

```c
void Button_Handler(uint8_t btn_id)
{
    if (btn_id == 3) {  // 右键
        // 重新抽签
        uint32_t new_seed = get_tick() ^ 0x12345678;
        TarotUI_DoDailyReading(new_seed);
    }
}
```

## 📚 扩展开发

### 添加更多塔罗牌
1. 准备64×96的PNG图片
2. 使用图片转换工具生成 `.c` 文件
3. 在 `tarot_lvgl_images.c` 中添加图像描述符
4. 更新 `TAROT_CARD_AVAILABLE_COUNT`

### 添加翻牌动画
使用 `TarotUI_AnimRevealCard()` 函数，配合延时逐张显示：
```c
for (int i = 0; i < 3; i++) {
    TarotUI_AnimRevealCard(i);
    DDL_DelayMS(500);
}
```
