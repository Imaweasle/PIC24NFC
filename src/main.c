#include "xc.h"
#include "./EE2361_SDlib_rev1.h"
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
    nfcError_t errBuf;
    readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLen);
    if(uidLen > 0)
    {
        if(uidLen == 4) 
        {
            for (short int i = 0; i < 64; i++)
            {
                writeConDisplay("Reading...", firstLine, FONT_8x8, textColor);
                do
                {
                    if(0 == i % 4 || errBuf) errBuf = mifareClassicAuthenticateBlock(uid, i, 0, defaultKeyA); // Authenticate on each sector
                    if(!errBuf)
                    { // we authenticate on the first sector to avoid manufacturer data
                        errBuf = mifareClassicReadDataBlock(i, blockData);
                        if(!errBuf) 
                        {
                            for(short int j = 0; j < 16; j++) data[i*16+j] = blockData[j];
                        } else 
                        {
                            writeConDisplay("Read Error  Please scan tag again", firstLine, FONT_8x8, textColor);
                        }   
                    } else 
                    {
                        writeConDisplay("Auth Error  Please scan tag again", firstLine, FONT_8x8, textColor);
                    }
                } while(errBuf);
            }
            readSuccess = 1;
        }
            
        //Reset this loop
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
    _TRISB7 = 1;
    LATB |= RST;
    chipEnable(0);
    setDC(0);
    
    
}


int main(void) 
{
    SPI_init();
    setup();
    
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
    writeDisplay("Continue  Press", seventhLine, FONT_8x8, textColor);
    
    SAMConfig();
    
    color_t red;
    red.MSB = 0x00;
    red.LSB = 0x1F;
    color_t blue;
    blue.MSB = 0xF8;
    blue.LSB = 0x00;
    
    char UIDLenString[16];
    char UIDString[32];
    char blockString[64];
    
    while(PORTBbits.RB7){}
    startup();
    writeConDisplay("Scan NFC Tag", firstLine, FONT_8x8, textColor);
    
    for (int i = 0; i < 1024; i++)
    {
        data[i] = 1;
    }
    while(1) {
        readTag();
        sleep_ms(250);
        if (readSuccess)
        {
            startup();
            writeDisplay("Read Complete", firstLine, FONT_8x8, textColor);
            writeDisplay("Btn 1: Read/Save", fifthLine, FONT_8x8, textColor);
            writeDisplay("Btn 2: Scan new", seventhLine, FONT_8x8, textColor);
            sleep_ms(1000);
            /*for (int i = 64; i < 1024; i++)
            {
                if (data[i] != 0)
                {
                    sprintf(blockString, "Read incorrect at block %d", i);
                    writeConDisplay(blockString, firstLine, FONT_8x8, textColor);
                }
            }*/
            for (int i = 0; i < 64; i++)
            {
                for (int j = 0; j < 16; j++)
                {
                    blockData[j] = data[i*16+j];
                }
                sprintf(blockString, "blk[%d] = %X %X %X %X %X %X %X %X %X %X %X %X %X %X %X %X" , i, blockData[0], blockData[1], blockData[2], blockData[3], blockData[4], blockData[5], blockData[6], blockData[7], blockData[8], blockData[9], blockData[10], blockData[11], blockData[12], blockData[13], blockData[14], blockData[15]);
                writeConDisplay("                ", thirdLine, FONT_8x8, textColor);
                writeConDisplay("                ", fourthLine, FONT_8x8, textColor);
                writeConDisplay(blockString, firstLine, FONT_8x8, textColor);
                while(PORTBbits.RB7);
                sleep_ms(100);
            }

            while(PORTBbits.RB7);
        }
    }
    return 0;
}
