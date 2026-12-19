/**
 * @file Edge_Detection.c
 * @brief Source code for the Edge_Detection driver.
 *
 * This file contains the function definitions for the Edge_Detection driver.
 *
 * It applies the Sobel edge detection filter to 16-bit images stored in the format
 * used by ST7735_DrawBitmap() (BGR565, one uint16_t per pixel).
 *
 * The Sobel operator estimates the image gradient at each pixel using two 3x3 kernels:
 *
 *          Gx (horizontal)             Gy (vertical)
 *          -1   0  +1                  -1  -2  -1
 *          -2   0  +2                   0   0   0
 *          -1   0  +1                  +1  +2  +1
 *
 * The edge strength (gradient magnitude) is approximated as |Gx| + |Gy|, which avoids
 * a square root. Strong edges appear white and flat regions appear black.
 *
 */

#include "../inc/Edge_Detection.h"

uint8_t Edge_Detection_BGR565_To_Gray(uint16_t pixel)
{
    // Extract the 5-bit blue, 6-bit green, and 5-bit red components
    uint32_t blue = (pixel >> 11) & 0x1F;
    uint32_t green = (pixel >> 5) & 0x3F;
    uint32_t red = pixel & 0x1F;

    // Expand each component to 8 bits (0 to 255)
    red = (red << 3) | (red >> 2);
    green = (green << 2) | (green >> 4);
    blue = (blue << 3) | (blue >> 2);

    // Gray = 0.299 * R + 0.587 * G + 0.114 * B (weights scaled by 256: 77 + 150 + 29 = 256)
    return (uint8_t)((77 * red + 150 * green + 29 * blue) >> 8);
}

uint16_t Edge_Detection_Gray_To_BGR565(uint8_t gray)
{
    // Same packing as the image converter: (blue5 << 11) | (green6 << 5) | red5
    return (uint16_t)(((gray & 0xF8) << 8) | ((gray & 0xFC) << 3) | (gray >> 3));
}

void Edge_Detection_Sobel(const uint16_t *input, uint16_t *output, int width, int height)
{
    for (int row = 0; row < height; row++)
    {
        for (int column = 0; column < width; column++)
        {
            int index = (row * width) + column;

            // Border pixels do not have a full 3x3 neighborhood, so they are set to black
            if ((row == 0) || (row == height - 1) || (column == 0) || (column == width - 1))
            {
                output[index] = 0x0000;
                continue;
            }

            // Grayscale values of the 3x3 neighborhood:
            //  p00 p01 p02
            //  p10 p11 p12
            //  p20 p21 p22
            int p00 = Edge_Detection_BGR565_To_Gray(input[index - width - 1]);
            int p01 = Edge_Detection_BGR565_To_Gray(input[index - width]);
            int p02 = Edge_Detection_BGR565_To_Gray(input[index - width + 1]);
            int p10 = Edge_Detection_BGR565_To_Gray(input[index - 1]);
            int p12 = Edge_Detection_BGR565_To_Gray(input[index + 1]);
            int p20 = Edge_Detection_BGR565_To_Gray(input[index + width - 1]);
            int p21 = Edge_Detection_BGR565_To_Gray(input[index + width]);
            int p22 = Edge_Detection_BGR565_To_Gray(input[index + width + 1]);

            // Horizontal gradient (Gx kernel)
            int gx = (p02 + 2 * p12 + p22) - (p00 + 2 * p10 + p20);

            // Vertical gradient (Gy kernel)
            int gy = (p20 + 2 * p21 + p22) - (p00 + 2 * p01 + p02);

            // Edge strength = |Gx| + |Gy|, limited to 255
            if (gx < 0)
            {
                gx = -gx;
            }

            if (gy < 0)
            {
                gy = -gy;
            }

            int magnitude = gx + gy;

            if (magnitude > 255)
            {
                magnitude = 255;
            }

            output[index] = Edge_Detection_Gray_To_BGR565((uint8_t)magnitude);
        }
    }
}
