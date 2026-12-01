#include <stdio.h>

/* 按照 stb 库的规定，在包含头文件前定义实现宏。
   每个实现宏只在一个 C 源文件中定义。 */
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

int main(void)
{
    const char *input = "sample.jpg";        /* 输入图片的文件名或路径 */
    const char *output = "starter_copy.png"; /* 输出 PNG 的文件名或路径 */
    int width, height;                      /* 图片宽度和高度，单位为像素 */
    unsigned char *pixels;                  /* 指向一维 RGB 图像数组 */
    int written;                           /* 接收保存函数的返回值 */

    /* 读取图片。
       input 指定输入文件。
       &width、&height 用于接收图片宽度和高度。
       NULL 表示不获取原文件的颜色通道数。
       3 表示将读取结果统一为 RGB 格式。
       成功时返回图像数据的首地址，失败时返回 NULL。
       图像按行排列，每个像素依次存放 R、G、B，
       数组共有 width * height * 3 个 unsigned char 元素。 */
    pixels = stbi_load(input, &width, &height, NULL, 3);
    if (pixels == NULL) {
        fprintf(stderr, "Cannot read image: %s\n", input);
        return 1;
    }

    /* 保存图片。
       output 指定输出文件。
       width、height 为待保存图片的宽度和高度。
       3 表示 RGB 三个颜色通道。
       pixels 指向待保存的图像数据。
       width * 3 为相邻两行起始位置之间的字节数。
       返回非零值表示保存成功，返回 0 表示保存失败。 */
    written = stbi_write_png(output, width, height,
                             3, pixels, width * 3);

    /* 释放 stbi_load 分配的图像内存，无返回值。
       释放后不能继续访问原来的图像数据。 */
    stbi_image_free(pixels);
    pixels = NULL;

    if (written == 0) {
        fprintf(stderr, "Cannot save image: %s\n", output);
        return 1;
    }
    return 0;
}
