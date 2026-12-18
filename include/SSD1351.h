/* Microchip Technology Inc. and its subsidiaries.  You may use this software
 * and any derivatives exclusively with Microchip products.
 *
 * THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS".  NO WARRANTIES, WHETHER
 * EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED
 * WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A
 * PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION
 * WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION.
 *
 * IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
 * INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND
 * WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS
 * BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE.  TO THE
 * FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS
 * IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF
 * ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
 *
 * MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE
 * TERMS.
 */

/*
 * File:
 * Author:
 * Comments:
 * Revision history:
 */

// This is a guard condition so that contents of this file are not included
// more than once.
#ifndef XC_HEADER_TEMPLATE_H
#define XC_HEADER_TEMPLATE_H

#include "./commonDefs.h"
#include "./delay.h"
#include "math.h"
#include "stdbool.h"
#include "stdint.h"
#include <xc.h> // include processor files - each processor file is guarded.

// TODO Insert C++ class definitions if appropriate
#define CS 0x0040 // pin 6 active low
/*
 * Reset triggers the following values:
 * Display is Off
 * 128 MUX display mode
 * Normal segment and display data column address and row address mapping (SEG0
 * mapped to address 0x00 and COM0 mapped to address 0x00) Display start line is
 * set at DRAM address 0 Column address counter is set at 0 Normal scan
 * direction of the COM outputs Command 0xA2,0xB1,0xB3,0xBB,0xBE are locked by
 * command 0xFD
 */
#define RST 0x4000 // pin 7 active low

#define DC 0x8000 // pin 15

// List of commands
#define SET_COLUMN_ADDRESS 0x15
#define SET_ROW_ADDRESS 0x75
#define WRITE_RAM 0x5C
#define READ_RAM 0x5D
#define SET_CONFIG                                                             \
  0xA0 // In the data-sheet this is SET Re-map/Color Depth (Display RAM to
       // Panel)
#define SET_DISPLAY_START_LINE 0xA1 // Set vertical scroll by RAM from 0~127
#define SET_DISPLAY_OFFSET 0xA2     // Set Vertical scroll  by Row from 0-127
#define SET_DISPLAY_ALL_OFF 0xA4    // Sets all pixels off
#define SET_DISPLAY_ALL_ON 0xA5     // Sets all picels on (All picels have GS63)
#define SET_DISPLAY_NORMAL 0xA6     // Reset to normal display [reset]
#define SET_DISPLAY_INVERSE 0xA7    // Inverts all pixels on display
#define FUNCTION_SELECTION                                                     \
  0xAB // Allows for enabling or disabling internal V_dd reg and setting
       // interface (defaults to SPI)
#define DISPLAY_NOP 0xAD // NOP
#define DISPLAY_OFF 0xAE // Display Off
#define DISPLAY_ON 0xAF  // Display On
#define SET_RESET_PRECHARGE_PERIOD                                             \
  0xB1 // Set Reset (Phase 1)/Pre-charge (Phase 2) period
#define DISPLAY_ENHANCEMENT                                                    \
  0xB2 // Followed by three data bytes, engances performance (idk why I put this
       // here)
#define FRONT_CLOCK_DIVIDER_OSC_FREQ                                           \
  0xB3 // Followed by a data byte to select divider and internal oscillator
       // frequency This is locked by command 0xFD
#define SET_SEGMENT_LOW_VOLTAGE                                                \
  0xB4                // Followed by 3 data bytes idk that I'm gonna use this
#define SET_GPIO 0xB5 // GPIO command is probably not useful here
#define SET_SECOND_PRECHARGE_PERIOD 0xB6 // Set Second Pre-Charge Period
#define SET_GRAY_SCALE_TABLE                                                   \
  0xB8 // Followed by 63 data bytes of gamma settings for GS0-GS63
#define SET_GRAY_SCALE_LINEAR                                                  \
  0xB9 // Just use this for grayscale, this is the reset value as well
#define SET_PRE_CHARGE_VOLTAGE                                                 \
  0xBB // Set pre-charge voltage level I hope I don't have to edit reset value,
       // locked by 0xFD
#define SET_COM_DESELECT_VOLTAGE                                               \
  0xBE // Set COM deselect voltage level, locked by 0xFD
#define SET_CONTRAST_CURRENT                                                   \
  0xC1 // Followed by 3 data bytes of contrast values for colors A. B, and C
#define SET_MASTER_CONTRAST                                                    \
  0xC7                     // Master Contrast Current Control (defaults to max)
#define SET_MUX_RATIO 0xCA // Set MUX RATIO (default at highest)
#define SET_COMMAND_LOCK 0xFD  // Configure OLED driver IC MCU interface lock.
#define HORIZONTAL_SCROLL 0x96 // Horizontal Scroll setting
#define STOP_MOVING                                                            \
  0x9E // Stop Horizontal Scroll (ram data needs to be rewritten after this
       // command)
#define START_MOVING 0x9F // Start Horizontal scroll

<<<<<<< HEAD
#define SPI_LEADER_DATA RPOR6bits.RP12R = 7; // set pin RB12 as MOSI/SDO1   RPOR5bits.RP11R = 7 // Less messed up term for MOSI
=======
#define SPI_LEADER_DATA RPOR6bits.RP12R = 7 // Less messed up term for MOSI
>>>>>>> b4a7b91 (Added ability to read entire NFC tag into a buffer)
#define SPI_CLOCK RPOR5bits.RP11R = 8       // SCLK

// Color definitions (16 bit integers):

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

struct color { // RGB -565 format
  byte MSB;
  byte LSB;
};

// first quadrant of a cartesian graph, i.e. up is posisitive y, right is
// positive x, 0,0 is the bottom left corner of the screen.
struct point {
  uint8_t x;
  uint8_t y;
};
enum font { FONT_8x8 };

typedef struct color color_t;
typedef struct point point_t;
typedef enum font font_t;

/**
 * Draws a line from start to end in the given color.
 * @params point_t start, point_t end, color_t color
 */
void drawLine(point_t start, point_t end, color_t color);

/**
 * Writes an up to 16 character string from the given font (fontSelect) at start
 * point in the given color (Does not check for string length) start point is
 * the top left corner of the font.
 * @params const char* str, point_t start, font_t fontSelect, color_t color
 * @returns an unimplemented integer error code, ignore it.
 */
int writeDisplay(const char *str, point_t start, font_t fontSelect, color_t color);

/*
 * Internal command to run a for loop of blocking NOP instructions for a given
 * number of ms
 * @params int time
 */
void delay_ms(int time);
/**
 * Initialize SPI hardware and GPIO pins
 */
void displaySetup();

/**
 * Send some default settings commands to the display to ensure it is in a known
 * state.  This needs to run after setup and before drawing to the display.
 * This also zeros out the DRAM of the display.
 */
void startup();

/*
 * Internal HAL command with unimplemented error return
 * @params byte* data, uint16_t len
 * @return unimplemented error byte
 */
byte spiWrite(byte *data, uint16_t len);

/**
 * Writes display in consecutive wrapping lines from the start point
 * @param str
 * @param start
 * @param fontSelect
 * @param color
 * @return 
 */
int writeConDisplay(const char *str, point_t start, font_t fontSelect, color_t color);

/**
 * Internal command which sets the chipEnable line
 * params bool x (on or off)
 */
void chipEnable(bool x);
/**
 * Internal command which sets the Data not Command line
 * params bool x (on or off)
 */
void setDC(bool x);


/**
 * Sets the column range to write to
 * @param start first consecutive column to write to
 * @param stop last consecutive column to write to
 */
void setColumn(byte start, byte stop);

/**
 * Sets the row range to write to
 * @param start first consecutive row to write to
 * @param stop last consecutive column to write to
 */
void setRow(byte start, byte stop);

/**
 * 
 * @param spot
 * @param color
 */
void setPixel(point_t spot, color_t color);

// Reset the display with the RST wire
void displayReset();

// TODO If C++ is being used, regular C code needs function names to have C
// linkage so the functions can be used by the c code.

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* XC_HEADER_TEMPLATE_H */
