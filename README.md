# ECE 528/L - Robotics and Embedded Systems with Lab

**California State University, Northridge**

**Department of Electrical and Computer Engineering**

## Image Processing Lab

**Authors:** Jose Flores and Erendira Miranda

This lab configures the MSP432P401R LaunchPad to communicate with an Adafruit 1.8-inch ST7735R color TFT display using SPI. The project displays test graphics, cycles through Cat and Pikachu images, applies Sobel edge detection, and displays the team names with a favorite-color screen.

## Hardware

The project uses:

* MSP432P401R LaunchPad
* Adafruit 1.8-inch ST7735R TFT LCD
* Breadboard and jumper wires
* USB-A to Micro-USB cable

## LCD Wiring

| LCD pin | MSP432P401R pin |
|---|---|
| LITE | 3.3V |
| MISO | Not connected |
| SCK | P9.5 / UCA3CLK |
| MOSI | P9.7 / UCA3SIMO |
| TFT_CS | P9.4 |
| CARD_CS | Not connected |
| D/C | P9.6 |
| RESET | P9.3 |
| VCC | 3.3V |
| GND | GND |

## Project Structure

```text
ECE_528L_Image_Processing/
├── README.md
├── img/
│   ├── cat.jpg
│   └── pikachu.png
├── tools/
│   └── image_to_st7735.py
└── ece528L_image_processing/
    └── Image_Processing/
        ├── .project
        ├── .cproject
        ├── main.c
        ├── inc/
        └── src/
```

## Software Implementation

The `Image_Processing` CCS project contains the ST7735 SPI driver, image arrays, and Sobel edge-detection driver. The images are 128 by 142 pixel BGR565 arrays stored in flash memory.

### LCD Initialization and Tests

At startup, the program initializes the 48 MHz clock, LED1, user buttons, UART, and ST7735 display. It then runs the character, graphics, and shapes tests before displaying the first original image.

### Multiple Image Selection

S1 on P1.1 cycles through the original images:

```text
Cat -> Pikachu -> Cat -> ...
```

The program detects only the first press of S1, so holding the button does not continuously cycle through images.

### Sobel Edge Detection

S2 on P1.4 applies `Edge_Detection_Sobel` to the currently selected image and displays the result with the label `Current: Edges`. LED1 turns on while the edge image is displayed.

### Name and Color Screen

After the edge image is displayed, pressing S2 again displays a white upper screen with:

```text
Jose
Flores
Erendira
Miranda
```

The lower half of the screen is blue. Pressing S2 again returns to the edge-detected image. Pressing S1 always returns to the next original image and resets the S2 sequence.

## Expected Demonstration Sequence

1. The character, graphics, and shapes tests appear after reset.
2. The Cat original image appears with `Current: Original` and LED1 off.
3. Press S2 to display the Cat edge image and turn LED1 on.
4. Press S2 again to display the Jose Flores and Erendira Miranda name screen.
5. Press S1 to display the Pikachu original image and turn LED1 off.
6. Press S2 to display the Pikachu edge image.
7. Press S2 again to display the name and color screen.
8. Press S1 to return to the Cat original image.

## Build and Run

1. Clone this repository.
2. In Code Composer Studio, select **File > Import**.
3. Select **Code Composer Studio > CCS Projects**.
4. Choose the `ece528L_image_processing/Image_Processing` project folder.
5. Build the project with the hammer icon.
6. Connect the MSP432 LaunchPad by USB.
7. Load the generated `.out` file onto the LaunchPad.
8. Reset the LaunchPad and observe the LCD.

## Verification

The implementation was verified by checking the following behavior:

* The ST7735 display initializes and runs the three LCD tests.
* The Cat original image appears after startup.
* S1 changes the selected original image between Cat and Pikachu.
* S2 computes and displays the Sobel edge image for the selected image.
* A second S2 press displays the team-name screen and blue color panel.
* LED1 is off for original images and on for edge and name screens.
* Repeated button presses are debounced through previous-button-state tracking.

## Demonstration Images

The following photographs document the completed hardware setup and LCD output.

### Robot and LCD Wiring

![Robot and LCD wiring](images/robot_and_lcd_wiring.webp)

### Pikachu Original Image

![Pikachu original image](images/pikachu_original.webp)

### Cat Original Image

![Cat original image](images/cat_original.webp)

### Sobel Edge-Detected Image

![Cat Sobel edge image](images/cat_edges.webp)

### Name and Favorite Color Screen

![Name and favorite color screen](images/name_color_screen.webp)

## Authors

**Jose Flores and Erendira Miranda**

ECE 528/L - Robotics and Embedded Systems with Lab
