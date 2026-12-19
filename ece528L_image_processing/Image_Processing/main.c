/**
 * @file main.c
 * @brief ECE 528/L Lab 6 image-processing demonstration.
 *
 * S1 cycles through the Cat and Pikachu original images.
 * S2 alternates between the selected image's Sobel edges and the name screen.
 *
 * @author Jose Flores and Erendira Miranda
 */

#include <stdint.h>
#include <stdio.h>
#include "msp.h"
#include "inc/Clock.h"
#include "inc/CortexM.h"
#include "inc/GPIO.h"
#include "inc/EUSCI_A0_UART.h"
#include "inc/ST7735.h"
#include "inc/cat.h"
#include "inc/pikachu.h"
#include "inc/Edge_Detection.h"

#define NUMBER_OF_IMAGES 2
#define SHOWING_ORIGINAL 0
#define SHOWING_EDGES    1
#define SHOWING_NAME     2

static const uint16_t *images[NUMBER_OF_IMAGES] = {cat, pikachu};
static uint16_t edge_image[CAT_WIDTH * CAT_HEIGHT];
static uint8_t image_index = 0;
static uint8_t showing = SHOWING_ORIGINAL;

void Display_Image(const uint16_t *image, char *label)
{
    int16_t x = (ST7735_TFTWIDTH - CAT_WIDTH) / 2;
    int16_t top = (ST7735_TFTHEIGHT - CAT_HEIGHT) / 2;
    int16_t bottom = top + CAT_HEIGHT - 1;

    ST7735_FillScreen(ST7735_BLACK);
    ST7735_DrawBitmap(x, bottom, image, CAT_WIDTH, CAT_HEIGHT);
    ST7735_DrawString(0, 0, label, ST7735_YELLOW);
}

void Display_Name_And_Color(void)
{
    char jose_first[] = "Jose";
    char jose_last[] = "Flores";
    char erendira_first[] = "Erendira";
    char erendira_last[] = "Miranda";
    uint16_t favorite_color = ST7735_Color565(0, 0, 255);
    int i;

    ST7735_FillRect(0, 0, ST7735_TFTWIDTH, ST7735_TFTHEIGHT / 2,
                    ST7735_WHITE);
    for (i = 0; jose_first[i] != '\0'; i++) {
        ST7735_DrawCharS(4 + (i * 12), 4, jose_first[i], ST7735_BLACK,
                         ST7735_WHITE, 2);
    }
    for (i = 0; jose_last[i] != '\0'; i++) {
        ST7735_DrawCharS(4 + (i * 12), 22, jose_last[i], ST7735_BLACK,
                         ST7735_WHITE, 2);
    }
    for (i = 0; erendira_first[i] != '\0'; i++) {
        ST7735_DrawCharS(4 + (i * 12), 40, erendira_first[i], ST7735_BLACK,
                         ST7735_WHITE, 2);
    }
    for (i = 0; erendira_last[i] != '\0'; i++) {
        ST7735_DrawCharS(4 + (i * 12), 58, erendira_last[i], ST7735_BLACK,
                         ST7735_WHITE, 2);
    }
    ST7735_FillRect(0, ST7735_TFTHEIGHT / 2, ST7735_TFTWIDTH,
                    ST7735_TFTHEIGHT / 2, favorite_color);
    LED1_Output(1);
}

void Character_Test(void)
{
    const char text[] = "charTEST";
    const uint16_t colors[] = {ST7735_RED, ST7735_ORANGE, ST7735_YELLOW,
                               ST7735_GREEN, ST7735_CYAN, ST7735_BLUE,
                               ST7735_MAGENTA, ST7735_WHITE};
    const int16_t rows[] = {0, 8, 24, 48};
    uint8_t size;
    int i;

    ST7735_FillScreen(ST7735_BLACK);
    for (size = 1; size <= 4; size++) {
        for (i = 0; i < 8; i++) {
            int16_t x = (i < 4) ? i * 6 * size : (i + 1) * 6 * size;
            ST7735_DrawCharS(x, rows[size - 1], text[i], colors[i],
                             ST7735_BLACK, size);
        }
    }
    ST7735_DrawChar(0, 100, 'A', ST7735_LIGHTGREY, ST7735_BLACK, 2);
    ST7735_DrawChar(12, 100, 'd', ST7735_RED, ST7735_BLACK, 2);
    ST7735_DrawChar(24, 100, 'v', ST7735_ORANGE, ST7735_BLACK, 2);
    ST7735_DrawString(0, 15, "Adv charTest", ST7735_LIGHTGREY);
    Clock_Delay1ms(3000);
}

void Graphics_Test(void)
{
    uint32_t j;
    ST7735_FillScreen(ST7735_BLACK);
    ST7735_SetCursor(0, 0);
    ST7735_SetTextColor(ST7735_YELLOW);
    ST7735_OutString("Graphics test\n");
    ST7735_OutString("cubic function\n");
    ST7735_PlotClear(0, 4095);
    for (j = 0; j < 128; j++) {
        ST7735_PlotPoints(j * j / 2 + 900 - (j * j / 256) * j,
                          32 * j);
        ST7735_PlotNext();
    }
    Clock_Delay1ms(3000);
}

void Shapes_Test(void)
{
    const uint16_t colors[] = {ST7735_RED, ST7735_YELLOW, ST7735_GREEN,
                               ST7735_CYAN, ST7735_BLUE, ST7735_MAGENTA,
                               ST7735_WHITE, ST7735_BLACK};
    int i;
    int16_t x;

    ST7735_FillScreen(ST7735_BLACK);
    for (i = 0; i < 8; i++) {
        ST7735_FillRect(i * 16, 0, 16, 40, colors[i]);
    }
    ST7735_DrawFastHLine(0, 0, ST7735_TFTWIDTH, ST7735_WHITE);
    ST7735_DrawFastHLine(0, ST7735_TFTHEIGHT - 1, ST7735_TFTWIDTH,
                         ST7735_WHITE);
    ST7735_DrawFastVLine(0, 0, ST7735_TFTHEIGHT, ST7735_WHITE);
    ST7735_DrawFastVLine(ST7735_TFTWIDTH - 1, 0, ST7735_TFTHEIGHT,
                         ST7735_WHITE);
    for (x = 0; x < ST7735_TFTWIDTH; x += 16) {
        ST7735_Line(ST7735_TFTWIDTH / 2, 100, x, 50, ST7735_GREEN);
    }
    ST7735_DrawCircle(20, 120, ST7735_RED);
    ST7735_DrawSmallCircle(60, 120, ST7735_YELLOW);
    ST7735_FillRect(90, 110, 25, 25, ST7735_BLUE);
    Clock_Delay1ms(3000);
}

int main(void)
{
    uint8_t button_status;
    uint8_t previous_status = 0x12;

    DisableInterrupts();
    Clock_Init48MHz();
    LED1_Init();
    Buttons_Init();
    EUSCI_A0_UART_Init_Printf();
    ST7735_InitR(INITR_REDTAB);
    EnableInterrupts();

    Character_Test();
    Graphics_Test();
    Shapes_Test();
    Display_Image(images[image_index], "Current: Original");
    LED1_Output(0);

    while (1) {
        button_status = Get_Buttons_Status();

        /* S1 is 0x10 and S2 is 0x02 when pressed. */
        if ((button_status == 0x10) && (previous_status != 0x10)) {
            image_index++;
            if (image_index >= NUMBER_OF_IMAGES) {
                image_index = 0;
            }
            showing = SHOWING_ORIGINAL;
            Display_Image(images[image_index], "Current: Original");
            LED1_Output(0);
        } else if ((button_status == 0x02) && (previous_status != 0x02)) {
            if (showing != SHOWING_EDGES) {
                printf("Applying Sobel edge detection\n");
                Edge_Detection_Sobel(images[image_index], edge_image,
                                     CAT_WIDTH, CAT_HEIGHT);
                Display_Image(edge_image, "Current: Edges");
                LED1_Output(1);
                showing = SHOWING_EDGES;
            } else {
                Display_Name_And_Color();
                showing = SHOWING_NAME;
            }
        }

        previous_status = button_status;
        Clock_Delay1ms(10);
    }
}
