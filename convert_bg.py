#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
背景图转换脚本

专门用于转换背景图，不添加外部存储属性（存储在内部Flash）
"""

import os
from PIL import Image

#=============================================================================
# 配置参数
#=============================================================================
INPUT_FILE = "./bg.jpeg"      # 输入背景图
OUTPUT_FILE = "./img_background.c"   # 输出C文件
TARGET_WIDTH = 240                   # 屏幕宽度
TARGET_HEIGHT = 320                  # 屏幕高度
VAR_NAME = "img_background"          # 变量名

# 字节序设置 - 与塔罗牌转换脚本保持一致！
# 如果 LV_COLOR_16_SWAP = 1，设为 True
# 如果 LV_COLOR_16_SWAP = 0，设为 False
SWAP_BYTES = True
#=============================================================================

def rgb888_to_rgb565(r, g, b):
    """RGB888 -> RGB565"""
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)

def convert_background():
    """转换背景图"""
    
    if not os.path.exists(INPUT_FILE):
        print(f"错误: 找不到输入文件 {INPUT_FILE}")
        print(f"请把背景图命名为 {INPUT_FILE} 放在当前目录")
        input("\n按回车键退出...")
        return
    
    print("=" * 50)
    print("背景图转换工具")
    print(f"输入: {INPUT_FILE}")
    print(f"输出: {OUTPUT_FILE}")
    print(f"尺寸: {TARGET_WIDTH} x {TARGET_HEIGHT}")
    print(f"字节序: {'高字节在前 (SWAP)' if SWAP_BYTES else '低字节在前'}")
    print("=" * 50)
    
    img = Image.open(INPUT_FILE)
    
    # 转为RGB
    if img.mode != 'RGB':
        img = img.convert('RGB')
    
    # 缩放到目标尺寸
    img = img.resize((TARGET_WIDTH, TARGET_HEIGHT), Image.Resampling.LANCZOS)
    
    # 转换像素
    pixels = []
    for y in range(TARGET_HEIGHT):
        for x in range(TARGET_WIDTH):
            r, g, b = img.getpixel((x, y))
            pixel = rgb888_to_rgb565(r, g, b)
            pixels.append(pixel)
    
    data_size = TARGET_WIDTH * TARGET_HEIGHT * 2
    
    # 写C文件 (不加外部存储属性)
    with open(OUTPUT_FILE, 'w', encoding='utf-8') as f:
        f.write(f'/**\n')
        f.write(f' * {VAR_NAME} - {TARGET_WIDTH}x{TARGET_HEIGHT} RGB565 ({data_size} bytes)\n')
        f.write(f' * 存储位置: 内部Flash\n')
        f.write(f' */\n')
        f.write('#include "lvgl.h"\n\n')
        
        # 不加 __attribute__((section(".ex_rom")))
        f.write(f'static const uint8_t {VAR_NAME}_map[] = {{\n')
        
        for i, pixel in enumerate(pixels):
            if i % 16 == 0:
                f.write('    ')
            
            if SWAP_BYTES:
                f.write(f'0x{(pixel >> 8) & 0xFF:02x},0x{pixel & 0xFF:02x},')
            else:
                f.write(f'0x{pixel & 0xFF:02x},0x{(pixel >> 8) & 0xFF:02x},')
            
            if (i + 1) % 16 == 0:
                f.write('\n')
        
        f.write(f'\n}};\n\n')
        
        f.write(f'const lv_img_dsc_t {VAR_NAME} = {{\n')
        f.write(f'    .header.cf = LV_IMG_CF_TRUE_COLOR,\n')
        f.write(f'    .header.w = {TARGET_WIDTH},\n')
        f.write(f'    .header.h = {TARGET_HEIGHT},\n')
        f.write(f'    .data_size = {data_size},\n')
        f.write(f'    .data = {VAR_NAME}_map,\n')
        f.write(f'}};\n')
    
    print(f"\n✓ 转换完成!")
    print(f"  文件大小: {data_size // 1024} KB")
    print(f"  输出文件: {OUTPUT_FILE}")
    print(f"\n请将 {OUTPUT_FILE} 替换到Keil项目中")
    
    input("\n按回车键退出...")

if __name__ == '__main__':
    convert_background()