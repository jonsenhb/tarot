#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
塔罗牌图片批量转换脚本 (完整修复版)

修复内容:
1. RGB565字节序问题
2. 添加 __attribute__((section(".ex_rom"))) 外部存储标记
3. 可配置图片尺寸

使用方法:
    1. 把所有塔罗牌JPG图片放在 ./input 文件夹
    2. 运行此脚本: python convert_tarot_fixed.py
    3. 转换后的C文件在 ./output 文件夹

依赖: pip install Pillow
"""

import os
from PIL import Image

#=============================================================================
# 配置参数 - 根据需要修改
#=============================================================================
INPUT_FOLDER = "./input"      # 输入文件夹 (放JPG图片)
OUTPUT_FOLDER = "./output"    # 输出文件夹 (生成C文件)

# ============ 图片尺寸配置 ============
# 推荐尺寸 (宽×高):
#   64×96   - 最小，最流畅，约12KB/张
#   80×120  - 平衡，较流畅，约19KB/张  ← 推荐
#   100×150 - 较大，可能卡顿，约30KB/张
#   120×180 - 最大，明显卡顿，约43KB/张
TARGET_WIDTH = 80             # 目标宽度 (像素)
TARGET_HEIGHT = 120           # 目标高度 (像素)

VAR_PREFIX = "img_tarot_"     # C变量名前缀

# 字节序设置 - 根据你的lv_conf.h中LV_COLOR_16_SWAP的值设置
# 如果 LV_COLOR_16_SWAP = 1，设为 True
# 如果 LV_COLOR_16_SWAP = 0，设为 False
SWAP_BYTES = True

# 外部存储属性 - 用于将数据放到外部Flash
EX_ROM_ATTR = '__attribute__((section(".ex_rom")))'
#=============================================================================

def rgb888_to_rgb565(r, g, b):
    """RGB888 -> RGB565"""
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)

def convert_image(img_path, output_path, var_name):
    """转换单张图片"""
    img = Image.open(img_path)
    
    # 转为RGB
    if img.mode != 'RGB':
        img = img.convert('RGB')
    
    # 居中裁剪保持比例
    src_ratio = img.width / img.height
    dst_ratio = TARGET_WIDTH / TARGET_HEIGHT
    
    if src_ratio > dst_ratio:
        new_width = int(img.height * dst_ratio)
        left = (img.width - new_width) // 2
        img = img.crop((left, 0, left + new_width, img.height))
    elif src_ratio < dst_ratio:
        new_height = int(img.width / dst_ratio)
        top = (img.height - new_height) // 2
        img = img.crop((0, top, img.width, top + new_height))
    
    # 高质量缩放
    img = img.resize((TARGET_WIDTH, TARGET_HEIGHT), Image.Resampling.LANCZOS)
    
    # 转换像素
    pixels = []
    for y in range(TARGET_HEIGHT):
        for x in range(TARGET_WIDTH):
            r, g, b = img.getpixel((x, y))
            pixel = rgb888_to_rgb565(r, g, b)
            pixels.append(pixel)
    
    data_size = TARGET_WIDTH * TARGET_HEIGHT * 2
    
    # 写C文件
    with open(output_path, 'w', encoding='utf-8') as f:
        f.write(f'/**\n')
        f.write(f' * {var_name} - {TARGET_WIDTH}x{TARGET_HEIGHT} RGB565 ({data_size} bytes)\n')
        f.write(f' * 存储位置: 外部Flash (.ex_rom)\n')
        f.write(f' */\n')
        f.write('#include "lvgl.h"\n\n')
        
        # 添加外部存储属性
        f.write(f'static const uint8_t {var_name}_map[] {EX_ROM_ATTR} = {{\n')
        
        for i, pixel in enumerate(pixels):
            if i % 16 == 0:
                f.write('    ')
            
            # 根据字节序设置输出
            if SWAP_BYTES:
                # 高字节在前 (适用于 LV_COLOR_16_SWAP = 1)
                f.write(f'0x{(pixel >> 8) & 0xFF:02x},0x{pixel & 0xFF:02x},')
            else:
                # 低字节在前 (适用于 LV_COLOR_16_SWAP = 0)
                f.write(f'0x{pixel & 0xFF:02x},0x{(pixel >> 8) & 0xFF:02x},')
            
            if (i + 1) % 16 == 0:
                f.write('\n')
        
        f.write(f'\n}};\n\n')
        
        # 图片描述符也放到外部存储
        f.write(f'const lv_img_dsc_t {var_name} {EX_ROM_ATTR} = {{\n')
        f.write(f'    .header.cf = LV_IMG_CF_TRUE_COLOR,\n')
        f.write(f'    .header.w = {TARGET_WIDTH},\n')
        f.write(f'    .header.h = {TARGET_HEIGHT},\n')
        f.write(f'    .data_size = {data_size},\n')
        f.write(f'    .data = {var_name}_map,\n')
        f.write(f'}};\n')
    
    return data_size

def main():
    print("=" * 60)
    print("塔罗牌图片转换工具 (完整修复版)")
    print("=" * 60)
    print(f"目标尺寸: {TARGET_WIDTH} x {TARGET_HEIGHT}")
    print(f"字节序: {'高字节在前 (SWAP)' if SWAP_BYTES else '低字节在前'}")
    print(f"存储属性: {EX_ROM_ATTR}")
    print("=" * 60)
    
    # 创建文件夹
    os.makedirs(INPUT_FOLDER, exist_ok=True)
    os.makedirs(OUTPUT_FOLDER, exist_ok=True)
    
    # 查找图片
    exts = ('.jpg', '.jpeg', '.png', '.bmp')
    files = sorted([f for f in os.listdir(INPUT_FOLDER) if f.lower().endswith(exts)])
    
    if not files:
        print(f"\n请把JPG图片放到 {INPUT_FOLDER} 文件夹，然后重新运行！")
        input("\n按回车键退出...")
        return
    
    print(f"\n找到 {len(files)} 张图片，开始转换...\n")
    
    total = 0
    names = []
    
    for f in files:
        name = VAR_PREFIX + os.path.splitext(f)[0].lower().replace(' ', '_').replace('-', '_')
        name = ''.join(c if c.isalnum() or c == '_' else '_' for c in name)
        
        try:
            size = convert_image(
                os.path.join(INPUT_FOLDER, f),
                os.path.join(OUTPUT_FOLDER, f"{name}.c"),
                name
            )
            total += size
            names.append(name)
            print(f"  ✓ {f} -> {name}.c ({size//1024}KB)")
        except Exception as e:
            print(f"  ✗ {f}: {e}")
    
    # 生成头文件
    header = os.path.join(OUTPUT_FOLDER, "tarot_cards.h")
    with open(header, 'w', encoding='utf-8') as f:
        f.write(f'/**\n')
        f.write(f' * 塔罗牌图片 - {len(names)}张 {TARGET_WIDTH}x{TARGET_HEIGHT}\n')
        f.write(f' * 总计: {total//1024} KB\n')
        f.write(f' */\n')
        f.write('#ifndef __TAROT_CARDS_H\n#define __TAROT_CARDS_H\n\n')
        f.write('#include "lvgl.h"\n\n')
        f.write(f'#define TAROT_CARD_COUNT {len(names)}\n')
        f.write(f'#define TAROT_CARD_WIDTH {TARGET_WIDTH}\n')
        f.write(f'#define TAROT_CARD_HEIGHT {TARGET_HEIGHT}\n\n')
        
        for n in names:
            f.write(f'extern const lv_img_dsc_t {n};\n')
        
        f.write(f'\n#endif /* __TAROT_CARDS_H */\n')
    
    print(f"\n{'=' * 60}")
    print(f"转换完成!")
    print(f"{'=' * 60}")
    print(f"  图片数量: {len(names)} 张")
    print(f"  单张大小: {TARGET_WIDTH * TARGET_HEIGHT * 2 // 1024} KB")
    print(f"  总计大小: {total // 1024} KB ({total / 1024 / 1024:.2f} MB)")
    print(f"  输出目录: {OUTPUT_FOLDER}")
    print(f"{'=' * 60}")
    
    # 打印尺寸对照表
    print(f"\n【不同尺寸存储占用参考】")
    print(f"{'尺寸':<12} {'单张':<10} {'78张':<12} {'79张(含背景)':<12}")
    print("-" * 50)
    sizes = [(64, 96), (80, 120), (100, 150), (120, 180)]
    for w, h in sizes:
        single = w * h * 2
        total78 = single * 78
        total79 = single * 79
        mark = " ← 当前" if w == TARGET_WIDTH and h == TARGET_HEIGHT else ""
        print(f"{w}×{h:<8} {single//1024:>4} KB    {total78//1024:>5} KB      {total79//1024:>5} KB{mark}")
    
    input("\n按回车键退出...")

if __name__ == '__main__':
    main()