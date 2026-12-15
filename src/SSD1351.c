#include "../include/SSD1351.h"
#include "../include/font8x8.h"


byte param;


void displaySetup() {

    /* The following code sequence shows SPI register configuration for Master mode */
    IFS0bits.SPI1IF = 0; // Clear the Interrupt flag
    IEC0bits.SPI1IE = 0; // Disable the interrupt
    
    
    // SPI1CON1 Register Settings
    SPI1CON1bits.DISSCK = 0;    // Internal serial clock is enabled
    SPI1CON1bits.DISSDO = 0;    // SDOx pin is controlled by the module
    SPI1CON1bits.MODE16 = 0;    // Communication is byte-wide (8 bits)
    SPI1CON1bits.MSTEN = 1;     // Master mode enabled
    SPI1CON1bits.SMP = 0;       // Input data is sampled at the middle of data output time
    SPI1CON1bits.CKE = 0;       // Serial output data changes on transition from
                                // Idle clock state to active clock state
    SPI1CON1bits.CKP = 1;       // Idle state for clock is a high level;
                                // active state is a low level
    SPI1CON1bits.PPRE = 2;     //4 to 1 decrease
    SPI1CON1bits.SPRE = 7;      //1:1
    SPI1STATbits.SPIROV = 0;
    SPI1STATbits.SPIEN = 1;     // Enable SPI module
    
    
    

    #ifndef SPI_PIN_SETUP
    #define SPI_PIN_SETUP
    SPI_LEADER_DATA;
    SPI_CLOCK;
    #endif

    
    
    
    
    // Interrupt Controller Settings
    //IFS0bits.SPI1IF = 0; // Clear the Interrupt flag
    //IEC0bits.SPI1IE = 1; // Enable the interrupt
    _TRISB7 = 0;
    _TRISB11 = 0;
    _TRISB12 = 0;
    _TRISB13 = 1;
    _TRISB14 = 0;
    _TRISB15 = 0;
    LATB |= RST;
    chipEnable(0);
    setDC(0);
    
    
}





 int writeDisplay(const char* str, point_t start, font_t fontSelect, color_t color) {
     switch(fontSelect) {
         case FONT_8x8:
             ;
         default:
             ;
            byte rows = 0;
            byte columns;
            byte i = 0;
            byte characterRow;
            byte data[17];
            char nextChar = str[0];
            while(nextChar != '\0') {
                rows = 0;
                while(rows < 8) {
                    characterRow = fontTable8x8[str[i]][rows];
                    for(columns=0; columns < 8; columns++) {
                        if(characterRow & 128) {
                            data[columns*2] = color.MSB;
                            data[columns*2+1] = color.LSB;
                        } else {
                            data[columns*2] = 0;
                            data[columns*2+1] = 0;
                        }
                        characterRow = characterRow << 1;
                    }
                    
                    setColumn(start.x+(8*i), start.x+(8*i)+7);
                    setRow(start.y-rows, start.y-rows+1);
                    chipEnable(1);
                    setDC(0);

                    param = WRITE_RAM;
                    spiWrite(&param, 1);

                    setDC(1);
                    
                    spiWrite(data, 16);
                    
                    
                    setDC(0);
                    chipEnable(0);
                    rows++;

                }
                i++;
                nextChar = str[i];
            }
     }
     
     
     return 0;    
     
 }




//Set DC (command is low)
void setDC(bool x) {
    if(x) {
        LATB |= DC;
    } else {
        LATB &= ~DC;
    }
}

//Set chip select accordingly
void chipEnable(bool x){
    if(!x){
        LATB |= CS;
    }else {
        LATB &= ~CS;
    }
    
}

void delay_ms(int time) {
    while(time > 0) {
        delay1000();
        time--;
    }
}

void displayReset() {
    
    LATB &= ~RST; //set RST Low
    delay100();
    LATB |= RST;
    delay_ms(5); //minimum 2 ms but eh we'll not build to tolerance
}
byte spiWrite(byte* data, uint16_t len){
    unsigned int accumulator = 0;
    volatile int rec = 0; //To clear received bits
    while(accumulator < len) {
        SPI1BUF = data[accumulator];
        while(!SPI1STATbits.SPIRBF){
            
        }
        rec = SPI1BUF;
        accumulator++;
    }
    
    return 0;
}

void drawLine( point_t start, point_t end, color_t color) {
    int xDelta = end.x - start.x;
    int yDelta = end.y - start.y;
    
    
    point_t pixel;
    
    if(xDelta != 0) {
        float slope = (float)yDelta / (float)xDelta;
        if(fabs(slope) > 1) {
            //Paramaterize as x= (y-b)/m
            slope = (float)xDelta / (float) yDelta;
            if(yDelta < 0) {
                
                for(pixel.y = start.y; pixel.y > end.y; pixel.y--) {
                    pixel.x = (abs(pixel.y - start.y) * slope) + start.x;
                    
                    setPixel(pixel, color);
                }
            } else {
                for(pixel.y = start.y; pixel.y < end.y; pixel.y++) {
                    pixel.x = (abs(pixel.y - start.y) * slope) + start.x;
                    
                    setPixel(pixel, color);
                }
                
                
            }
            
        } else {
            
            if(xDelta < 0) {
                for(pixel.x = start.x; pixel.x > end.x; pixel.x--) {
                    pixel.y = (abs(pixel.x-start.x) * slope) + start.y;
                    
                    setPixel(pixel, color);
                    
                    
                }
            } else {
                for(pixel.x = start.x; pixel.x < end.x; pixel.x++) {
                    pixel.y = (abs(pixel.x-start.x) * slope) + start.y;
                    
                    setPixel(pixel, color);
                }
            }
        }
       
    }
    
}

int writeConDisplay(const char *str, point_t start, font_t fontSelect, color_t color) {
    char partialString[17];
    byte fullIndex = 0;
    byte partialIndex = 1;
    byte remainingChars;
    byte yStep;  //yStep is the pixel height of the font
    byte xStep;
    if(fontSelect == FONT_8x8) {
        
        yStep = 8;
        xStep = 8;
    }
    remainingChars = (128-start.x) / xStep;
    point_t newPoint;
    newPoint.x = start.x;
    newPoint.y = start.y;
    partialString[0] = str[fullIndex];
    remainingChars--;
    for(fullIndex = 1; str[fullIndex - 1] != '\0'; fullIndex++) { 
        if(remainingChars > 0 && str[fullIndex] != '\0') {
            partialString[partialIndex] = str[fullIndex];
            remainingChars--;
            partialIndex++;
        } else {
            partialString[partialIndex] = '\0';
            writeDisplay(partialString, newPoint, fontSelect, color);
            remainingChars = 128 / xStep;
            partialIndex = 0;
            partialString[partialIndex] = str[fullIndex];
            partialIndex++;
            remainingChars--;
            newPoint.x = 0;
            newPoint.y -= yStep;
        }
    }
    return 0;
}


void setPixel(point_t spot, color_t color) {
    setColumn(spot.x, spot.x+1);
    setRow(spot.y, spot.y+1);
    
    chipEnable(1);
    
    setDC(0);
    
    param = WRITE_RAM;
    spiWrite(&param, 1);

    setDC(1);
    byte data[2] = {color.MSB, color.LSB};
    spiWrite(data, 2);
    setDC(0);
    chipEnable(0);
         
   
    
}







void setRow(byte start, byte stop) {
    chipEnable(1);
            
    
    setDC(0);
    param = SET_ROW_ADDRESS;
    spiWrite(&param, 1);
    
    setDC(1);
    byte data[2] = {start, stop};
    spiWrite(data, 2);
    
    setDC(0);
    
    chipEnable(0);
    
}

void setColumn(byte start, byte stop) {
    chipEnable(1);
    setDC(0);
    param = SET_COLUMN_ADDRESS;
    spiWrite(&param, 1);
    
    setDC(1);
    byte data[2] = {start, stop};
    spiWrite(data, 2);
    setDC(0);
    chipEnable(0);
        
}


void startup() {
    chipEnable(1);
    delay100(); //Just in case
    displayReset();
    
    byte color[2] = {0x00, 0x00};
    
    
    
    byte data[2];
    
    
    
    
    
    
    param = DISPLAY_ON;
    spiWrite(&param, 1);
    
    
    param = SET_COMMAND_LOCK;
    spiWrite(&param, 1);
    
    setDC(1);
    data[0] = 0xB1; //Unlock extra commands
    spiWrite(data, 1);
    
    setDC(0);
    
    
    
    param = SET_DISPLAY_OFFSET;
    spiWrite(&param, 1);
    
    
    setDC(1);
    data[0] = 0x00;
    spiWrite(data, 1);
    
    setDC(0);
    
    
    
    
    // Column address
    setColumn(0, 0x7F);


    // Row address
    setRow(0x00, 0x7F);
    chipEnable(1);
    
    setDC(0);
    param = WRITE_RAM;
    spiWrite(&param, 1);
    
    setDC(1);// Set data high to send GDDRAM info
    uint16_t i = 0;
    for(i = 0; i < 32768; i++) {
        spiWrite(color, 2);
    }
    setDC(0);
}
