#include "xc.h"
#include "../include/EE2361_SDlib_rev1.h"
#include "../include/SSD1351.h"
#include "../include/PN532.h"
#include "../include/delay.h"

#pragma config ICS = PGx1
 // Comm Channel Select (Emulator EMUC1/EMUD1 pins are shared with PGC1/PGD1)
#pragma config FWDTEN = OFF
 // Watchdog Timer Enable (Watchdog Timer is disabled)
#pragma config GWRP = OFF
 // General Code Segment Write Protect (Writes to program memory are allowed)
#pragma config GCP = OFF
 // General Code Segment Code Protect (Code protection is disabled)
#pragma config JTAGEN = OFF
 // JTAG Port Enable (JTAG port is disabled)
// CW2: FLASH CONFIGURATION WORD 2 (see PIC24 Family Reference Manual 24.1)
#pragma config I2C1SEL = PRI
 // I2C1 Pin Location Select (Use default SCL1/SDA1 pins)
#pragma config IOL1WAY = OFF
 // IOLOCK Protection (IOLOCK may be changed via unlocking seq)
#pragma config OSCIOFNC = ON
 // Primary Oscillator I/O Function (CLKO/RC15 functions as I/O pin)
#pragma config FCKSM = CSECME
 // Clock Switching and Monitor (Clock switching is enabled,
// Fail-Safe Clock Monitor is enabled)
#pragma config FNOSC = FRCPLL

// NFC data
static byte data[1024];
static byte blockData[16];
static byte uidLen = 0;
static byte uid[7];
static byte readSuccess = 0; // 0 if no data available, 1 if available data

//Screen variables
static color_t textColor;
static point_t firstLine;
static point_t thirdLine;
static point_t fourthLine;
static point_t fifthLine;
static point_t sixthLine;
static point_t seventhLine;

void readTag()
{
    // Read the data off of a NFC tag and store it in a buffer
    nfcError_t errBuf;
    readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLen);
    if(uidLen > 0)
    {
        if(uidLen == 4) 
        {
            startup();
            for (short int i = 0; i < 64; i++)
            {
                writeConDisplay("Reading...", firstLine, FONT_8x8, textColor);
                if(0 == i % 4 || errBuf) errBuf = mifareClassicAuthenticateBlock(uid, i, 0, defaultKeyA); // Authenticate on each sector
                if(!errBuf)
                {
                    errBuf = mifareClassicReadDataBlock(i, blockData);
                    if(!errBuf) 
                    {
                        for(short int j = 0; j < 16; j++) data[i*16+j] = blockData[j];
                        readSuccess = 1;
                    } else 
                    {
                        writeDisplay("Read Error:", firstLine, FONT_8x8, textColor);
                        writeConDisplay("Please scan tag again", thirdLine, FONT_8x8, textColor);
                        readSuccess = 0;
                        break;
                    }   
                } else 
                {
                    writeDisplay("Auth Error:", firstLine, FONT_8x8, textColor);
                    writeConDisplay("Please scan tag again", thirdLine, FONT_8x8, textColor);
                    readSuccess = 0;
                    break;
                }
            }
        }
        uidLen = 0;
        memset(uid, 0, sizeof(uid));
        sleep_ms(1000);
    }
}

void setup() 
{
    CLKDIVbits.RCDIV = 0; //Set Clock to correct speed
    AD1PCFG = 0xFFFF; //All digital
    i2cInit();
    
    TRISB &= 0x3FBF;
    _TRISB7 = 1; // Button 1
    _TRISB5 = 1; // Button 2
    LATB |= RST;
    chipEnable(0);
    setDC(0);
    
    
}


int main(void) 
{
    setup();
    SPI_init();
    SD_init();
    
    displaySetup();
    
    startup();
    
    firstLine.x = 0;
    firstLine.y = 120;
    textColor.MSB = 0x07;
    textColor.LSB = 0xE0;
    thirdLine.x = 0;
    thirdLine.y = 104;
    fourthLine.x = 0;
    fourthLine.y = 96;
    fifthLine.x = 0;
    fifthLine.y = 88;
    sixthLine.x = 0;
    sixthLine.y = 50;
    seventhLine.x = 0;
    seventhLine.y = 34;
    
    char nfcidreg[32];
    char nfcErrPrint[20];
    
    writeConDisplay("Hello World!", firstLine, FONT_8x8, textColor);
    byte idInfo[4] = {0,0,0,0};
    
    int nfcErrCode = 0;
    nfcErrCode = readICInfo(&idInfo);
    
    sprintf(nfcidreg, "NFC ID:%X:%X:%X:%X",idInfo[0], idInfo[1], idInfo[2], idInfo [3]);
    
    sprintf(nfcErrPrint, "Err Code:%d", nfcErrCode);
    
    writeConDisplay(nfcidreg, fifthLine, FONT_8x8, textColor);
    writeDisplay(nfcErrPrint, sixthLine, FONT_8x8, textColor);
    writeDisplay("Btn 1: Continue", seventhLine, FONT_8x8, textColor);
    
    SAMConfig();
    
    color_t red;
    red.MSB = 0x00;
    red.LSB = 0x1F;
    color_t blue;
    blue.MSB = 0xF8;
    blue.LSB = 0x00;
    
    char headingString[32];
    char blockString[64];
    
    while(PORTBbits.RB7){}
    startup();
    writeConDisplay("Scan NFC Tag", firstLine, FONT_8x8, textColor);
    
    while(1) {
        readTag();
        sleep_ms(250);
        while (readSuccess)
        {
            startup();
            writeDisplay("Read Complete", firstLine, FONT_8x8, textColor);
            writeDisplay("Btn 1: Read/Save", sixthLine, FONT_8x8, textColor);
            writeDisplay("Btn 2: Scan new", seventhLine, FONT_8x8, textColor);
            sleep_ms(1000);
            while (PORTBbits.RB7 && PORTBbits.RB5);
            if (PORTBbits.RB5) // Button 1 press
            {
                startup();
                writeDisplay("Btn 1:Next Block", sixthLine, FONT_8x8, textColor);
                writeDisplay("Btn 2:Write data", seventhLine, FONT_8x8, textColor);
                sleep_ms(250);
                for (int i = 0; i < 64; i++)
                {
                    for (int j = 0; j < 16; j++)
                    {
                        blockData[j] = data[i*16+j];
                    }
                    sprintf(headingString, "blk[%d]:", i);
                    sprintf(blockString, "%X %X %X %X %X %X %X %X %X %X %X %X %X %X %X %X" , blockData[0], blockData[1], blockData[2], blockData[3], blockData[4], blockData[5], blockData[6], blockData[7], blockData[8], blockData[9], blockData[10], blockData[11], blockData[12], blockData[13], blockData[14], blockData[15]);
                    writeConDisplay("                ", fourthLine, FONT_8x8, textColor);
                    writeConDisplay("                ", fifthLine, FONT_8x8, textColor);
                    writeDisplay(headingString, firstLine, FONT_8x8, textColor);
                    writeConDisplay(blockString, thirdLine, FONT_8x8, textColor);
                    while(PORTBbits.RB7 && PORTBbits.RB5);
                    if (PORTBbits.RB7) 
                    {
                        int sdErrCode;
                        startup();
                        writeDisplay("Saving...", firstLine, FONT_8x8,textColor);
                        sdErrCode = SD_writeBlock(1, data); // Write first half
                        if (!sdErrCode)
                        {
                            sdErrCode = SD_writeBlock(2, data[512]); // Write second half
                        }
                        if(sdErrCode)
                        {
                            sprintf(headingString, "Write Error:%d", sdErrCode);
                            writeDisplay(headingString, firstLine, FONT_8x8, textColor);
                            writeDisplay("Btn 1: Continue", seventhLine, FONT_8x8, textColor);
                        } else
                        {
                            writeDisplay("Data Written!", firstLine, FONT_8x8, textColor);
                            writeDisplay("Btn 1: Continue", seventhLine, FONT_8x8, textColor);
                        }
                        while(PORTBbits.RB7);
                        break;
                    }
                    sleep_ms(250);
                }
            } else // Button 2 press
            {
                startup();
                writeDisplay("Scan NFC Tag", firstLine, FONT_8x8, textColor);
                readSuccess = 0;
                for (int i = 0; i < 1024; i++) data[i] = 0;
            }  

        }
    }
    return 0;
}
