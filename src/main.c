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

void setup() {
    CLKDIVbits.RCDIV = 0; //Set Clock to correct speed
    AD1PCFG = 0xFFFF; //All digital
    i2cInit();
    
    TRISB &= 0x3FBF;
    _TRISB7 = 1;
    LATB |= RST;
    chipEnable(0);
    setDC(0);
    
    
}


int main(void) {
    SPI_init();
    setup();
    
    displaySetup();
    
    startup();
    point_t start;
    start.x = 0;
    start.y = 120;
    point_t end;
    end.x = 0;
    end.y = 112;
    color_t line;
    line.MSB = 0x07;
    line.LSB = 0xE0;
    point_t thirdLine;
    thirdLine.x = 0;
    thirdLine.y = 104;
    point_t fourthLine;
    fourthLine.x = 0;
    fourthLine.y = 96;
    point_t fifthLine;
    fifthLine.x = 0;
    fifthLine.y = 88;
    point_t sixthLine;
    sixthLine.x = 0;
    sixthLine.y = 50;
    point_t seventhLine;
    seventhLine.x = 0;
    seventhLine.y = 34;
    point_t limitTest;
    limitTest.x = 127;
    limitTest.y = 127;
    //drawLine(start, end, line);
    char nfcidreg[32];
    char nfcErrPrint[20];
    setPixel(limitTest,line);
    /*writeConDisplay("ABCDEFGHIJKLMNO", start, FONT_8x8,line);
    writeDisplay("PQRSTUVWXYZabcd", end, FONT_8x8, line);
    writeDisplay("efghijklmnopqrs", thirdLine, FONT_8x8, line);
    writeDisplay("tuvwxyz12345678", fourthLine, FONT_8x8, line);
    writeDisplay("90",fifthLine, FONT_8x8, line); */
    writeConDisplay("Hello World!", start, FONT_8x8,line);
    byte idInfo[4] = {0,0,0,0};
    
    int nfcErrCode = 0;
    nfcErrCode = readICInfo(&idInfo);
    
    sprintf(nfcidreg, "NFC ID:%X %X %X %X ",idInfo[0], idInfo[1], idInfo[2], idInfo [3]);
    
    sprintf(nfcErrPrint, "Err Code:%d", nfcErrCode);
    
    writeConDisplay(nfcidreg, sixthLine, FONT_8x8, line);
    writeDisplay(nfcErrPrint, seventhLine, FONT_8x8, line);
    
    SAMConfig();
    
    byte uidLen = 0;
    byte uid[7];
    
    color_t red;
    red.MSB = 0x00;
    red.LSB = 0x1F;
    color_t blue;
    blue.MSB = 0xF8;
    blue.LSB = 0x00;
    
    byte blockData[16];
    
    char UIDLenString[16];
    char UIDString[32];
    char blockString[48];
    byte defaultKeyA[6] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }; //Manufacturer default KeyA for authentication
    
    nfcError_t errBuf;
    
    while(1) {
        readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLen);
        if(uidLen > 0){
            startup();
            sprintf(UIDLenString, "UID Len: %d", uidLen);
            sprintf(UIDString, "UID: %X %X %X %X", uid[0], uid[1], uid[2], uid[3]);
            writeDisplay(UIDLenString, thirdLine, FONT_8x8, red);
            writeConDisplay(UIDString, fourthLine, FONT_8x8, blue);
            if(uidLen == 4) {
                errBuf = mifareClassicAuthenticateBlock(uid, 4, 0, defaultKeyA);
                if(!errBuf){ // we authenticate on the first sector to avoid manufacturer data
                    errBuf = mifareClassicReadDataBlock(4, blockData);
                    if(!errBuf) {
                        sprintf(blockString, "blk[%d] = %X %X %X %X %X %X %X %X %X %X %X %X %X %X %X %X" , 4, blockData[0], blockData[1], blockData[2], blockData[3], blockData[4], blockData[5], blockData[6], blockData[7], blockData[8], blockData[9], blockData[10], blockData[11], blockData[12], blockData[13], blockData[14], blockData[15]);
                        
                    } else {
                        sprintf(blockString, "READ ERROR: %d", errBuf);
                    }
                        
                } else {
                    sprintf(blockString, "AUTH ERROR: %d", errBuf);
                }
                writeConDisplay(blockString, fifthLine, FONT_8x8, line);
            }
            
            //Reset this loop
            uidLen = 0;
            memset(uid, 0, sizeof(uid));
            sleep_ms(1000);
            
        }
        sleep_ms(10);
    }
    return 0;
}
