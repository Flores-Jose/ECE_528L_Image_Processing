/**
 * @file Edge_Detection.h
 * @brief Header file for the Edge_Detection driver.
 *
 * This file contains the function declarations for the Edge_Detection driver.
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

#ifndef INC_EDGE_DETECTION_H_
#define INC_EDGE_DETECTION_H_

#include <stdint.h>

/**
 * @brief Converts a 16-bit BGR565 pixel into an 8-bit grayscale value.
 *
 * The color components are expanded to 8 bits and combined using the
 * ITU-R BT.601 luma weights: Gray = 0.299 * R + 0.587 * G + 0.114 * B,
 * computed in fixed point as (77 * R + 150 * G + 29 * B) / 256.
 *
 * @param pixel - 16-bit BGR565 pixel: Bits 15-11 = Blue, Bits 10-5 = Green, Bits 4-0 = Red
 *
 * @return uint8_t - Grayscale value (0 = black, 255 = white)
 */
uint8_t Edge_Detection_BGR565_To_Gray(uint16_t pixel);

/**
 * @brief Converts an 8-bit grayscale value into a 16-bit BGR565 pixel.
 *
 * @param gray - Grayscale value (0 = black, 255 = white)
 *
 * @return uint16_t - 16-bit BGR565 pixel with equal red, green, and blue components
 */
uint16_t Edge_Detection_Gray_To_BGR565(uint8_t gray);

/**
 * @brief Applies the Sobel edge detection filter to an image.
 *
 * Each input pixel is converted to grayscale, the Sobel kernels Gx and Gy are applied to its
 * 3x3 neighborhood, and the output pixel is set to the gray level min(|Gx| + |Gy|, 255).
 * Pixels on the border of the image (which do not have a full 3x3 neighborhood) are set to black.
 *
 * The rows of the image can be stored in either order (top to bottom or bottom to top), since
 * flipping the image vertically only changes the sign of Gy, not the edge strength.
 * This means the output can be drawn with ST7735_DrawBitmap() exactly like the input.
 *
 * @param input  - Pointer to the input image (width * height pixels, BGR565)
 * @param output - Pointer to the output buffer (width * height pixels, BGR565). Must not overlap input
 * @param width  - Image width in pixels
 * @param height - Image height in pixels
 *
 * @return None
 */
void Edge_Detection_Sobel(const uint16_t *input, uint16_t *output, int width, int height);

#endif /* INC_EDGE_DETECTION_H_ */
