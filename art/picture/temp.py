#!/usr/bin/env python3
"""检查图片像素的alpha值"""

from PIL import Image

img = Image.open('grass.png')
width, height = img.size

print(f"图片尺寸: {width} x {height}")
print(f"图片模式: {img.mode}")

pixels = img.load()

# 检查第一行的像素
print(f"\n=== 第一行像素检查 (y=0) ===")
first_row_non_zero_alpha = []
for x in range(width):
    r, g, b, a = pixels[x, 0]
    if a != 0:
        first_row_non_zero_alpha.append((x, 0, r, g, b, a))

if first_row_non_zero_alpha:
    print(f"发现 {len(first_row_non_zero_alpha)} 个alpha不为0的像素:")
    for item in first_row_non_zero_alpha[:20]:  # 只显示前20个
        x, y, r, g, b, a = item
        print(f"  位置({x}, {y}): RGBA=({r}, {g}, {b}, {a})")
    if len(first_row_non_zero_alpha) > 20:
        print(f"  ... 还有 {len(first_row_non_zero_alpha) - 20} 个")
else:
    print("第一行所有像素的alpha都是0 ✓")

# 检查所有像素的alpha值
print(f"\n=== 全图alpha值统计 ===")
non_zero_alpha_pixels = []
for y in range(height):
    for x in range(width):
        r, g, b, a = pixels[x, y]
        if a != 0:
            non_zero_alpha_pixels.append((x, y, r, g, b, a))

if non_zero_alpha_pixels:
    print(f"发现 {len(non_zero_alpha_pixels)} 个alpha不为0的像素")

    # 按alpha值分组统计
    alpha_stats = {}
    for x, y, r, g, b, a in non_zero_alpha_pixels:
        alpha_stats[a] = alpha_stats.get(a, 0) + 1

    print("\nAlpha值分布:")
    for alpha_value in sorted(alpha_stats.keys()):
        count = alpha_stats[alpha_value]
        print(f"  alpha={alpha_value}: {count} 个像素")

    # 显示一些示例
    print("\n部分非零alpha像素示例:")
    for item in non_zero_alpha_pixels[:10]:
        x, y, r, g, b, a = item
        print(f"  位置({x}, {y}): RGBA=({r}, {g}, {b}, {a})")
else:
    print("所有像素的alpha都是0 ✓")
