/*
 * File:   EE2361_SDlib_rev1.c
 * Author: kiefer
 *
 * Created on November 30, 2026, 12:13 PM
 */


#include "xc.h"
#include "../include/EE2361_SDlib_rev1.h"


void SPI_init(void) {
    // configure SD module pins
    _LATB10 = 1;  // leave the SD module unselected for now
    _TRISB10 = 0; // SS is OUT
    _TRISB11 = 0; // SCLK is OUT 
    _TRISB12 = 0; // MOSI/SDO is OUT
    _TRISB13 = 1; // MISO/SDI is IN
    _CN13PUE = 1; // enable pullup resistor on pin RB13
        
    
    
    #ifndef SPI_PIN_SETUP
    #define SPI_PIN_SETUP

    IFS0bits.SPI1IF = 0; // Clear the Interrupt flag
    IEC0bits.SPI1IE = 0; // Disable the interrupt
     
    
    // configure PPS for SPI1 (MISO. MOSI, SCLK)
    __builtin_write_OSCCONL(OSCCON & 0xBF); // turn off "safety net"
    
    RPOR5bits.RP11R = 8; // set pin RB11 to SCLK/ SCK1OUT
    RPINR20bits.SCK1R = 11; // set pin RB11 to SCLK/SCK1IN
    RPOR6bits.RP12R = 7; // set pin RB12 as MOSI/SDO1    
    RPINR20bits.SDI1R = 13; // set pin RB13 as MISO/SDI1
    
    __builtin_write_OSCCONL(OSCCON | 0x40); // returns the "safety net" onto OSCCON register
    
    
    
    
    //SPI1 setup
    SPI1CON1 = 0; // reset SPI1 control register
    SPI1STAT = 0; // set LOW to safely change SPI settings
    
    SPI1CON1bits.MSTEN = 1; // enable PIC24 as master
    SPI1CON1bits.MODE16 = 0; // in 8 bit mode so we can send bytes instead of words
    SPI1CON1bits.CKP = 1; // clock polarity: idle clock is HIGH
    SPI1CON1bits.CKE = 0; // clock edge: data changes on falling edge
    SPI1CON1bits.SMP = 0; // received data is sampled in middle
    
    SPI1CON1bits.DISSCK = 0; // enable SCLK/SCK1 output 
    SPI1CON1bits.DISSDO = 0; // enable MOSI/SDO1 output
    
    // setting the peripheral (or slave) clock frequency (SCK1)
    // SPI1 has a primary and secondary clock prescalar (PPRE & SPRE)
    // for initialization, SD card SCLK must be at 100kHz to 400kHz; choose 250kHz
<<<<<<< HEAD
    //SPI1CON1bits.PPRE = 0b00; // PPRE = 64
    SPI1CON1bits.PPRE = 2;
=======
    SPI1CON1bits.PPRE = 0b10; // PPRE = 64
>>>>>>> b4a7b91 (Added ability to read entire NFC tag into a buffer)
    SPI1CON1bits.SPRE = 0b111; // SPRE = 1

    SPI1STATbits.SPIEN = 1; // enable SPI on PIC24
    #endif 
}

uint8_t SPI_transfer(uint8_t data) {
    SPI1STATbits.SPIROV = 0; // clear accidental overflows
    
    SPI1BUF = data; // place the sent data into the SPI 8-bit buffer
    while(!SPI1STATbits.SPIRBF); // waits until buffer is filled with received data 
    
    return SPI1BUF; // return the simultaneously received 8 bits from the peripheral
}

void SPI_fastMode(void) {
    SPI1STATbits.SPIEN = 0;      // Disable SPI1 briefly to change prescalers
    SPI1CON1bits.PPRE = 0b10;    // Primary prescaler 4:1 (16 MHz / 4 = 4 MHz)
    SPI1CON1bits.SPRE = 0b111;   // Secondary prescaler 1:1
    SPI1STATbits.SPIEN = 1;      // Re-enable SPI1
}

void SD_select(void) {
    _LATB10 = 1; // sets SS LOW to select
    SPI_transfer(0xFF); // allow 8 clock cycles to pass to settle
}

void SD_deselect(void) {
    _LATB10 = 0; // sets SS HIGH to deselect
    SPI_transfer(0xFF); // send 8 clock cycles to fully select
}

uint8_t SD_sendCommand(uint8_t cmd, uint32_t arg, uint8_t crc) {
    uint8_t response = 0xFF; // bit 7 has to be 1
    uint8_t timeout = 0;
    
    SD_select();
    
    // writes sequences of byes
    SPI_transfer(0x40 | cmd); // start bit (0), Host bit (1), 6-bit command
    SPI_transfer((uint8_t)(arg >> 24)); // only sends the first 8 bits in the sent argument
    SPI_transfer((uint8_t)(arg >> 16));
    SPI_transfer((uint8_t)(arg >> 8)); 
    SPI_transfer((uint8_t)arg); // only sends the last 8 bits
    SPI_transfer(crc); 
    // the SD card is left selected because some commands need to write multiple times
    
    while((response & 0x80) && timeout < 10) {
        // after 10 attempts to receive data, it gives up
        response = SPI_transfer(0xFF); // gives codes that show what happened when talking to SD
        timeout++; 
    }
    return response; // return the received bytes from the SPI transaction    
}

uint8_t SD_init(void) {
    // this function is a sequence of commands sent to the SD card
    // the responses are the important part and gives information to handle the SD card
    // send 80 clock cycles with SD card deselected
    // send CMD0 (reset) --> CMD8 (interface conditions) --> CMD55 & ACMD41 loop (wait for initialization) --> CMD58 (operating conditions) 
    uint8_t response = 0;
    uint16_t timeout = 0;
    uint8_t OCR[4]; // Operating Conditions register on SD card - captures multi-byte responses
    uint8_t isSDHC;
        
    SD_deselect(); // deselect SD card 
    delay100(); // short delay before sending clock cycles
    
    for (int i = 0; i < 10; i++) {
        SPI_transfer(0xFF); // sends 8 bits, 10 times
    }
    
    while ((response != 0x01) && (timeout < 20)) {
        response = SD_sendCommand(0, 0x00000000, 0x95); // CMD0
        SD_deselect();
        timeout++; 
    }
    if (response != 0x01) return 1; // SD did not enter idle state
    
    response = SD_sendCommand(8, 0x000001AA, 0x87); // CMD8
    if (response == 0x01) {
        // CMD8 is not a single byte response, so we need to capture the other bytes
        for (int i = 0; i < 4; i++) {
            OCR[i] = SPI_transfer(0xFF); // send clock cycles to capture the other response bytes
        }
        SD_deselect();
        
        if ((OCR[2] != 0x01) || (OCR[3] != 0xAA)) {
            return 2; // "voltage mismatch or bad CMD8 echo
        }
        
        timeout = 0;
        // CMD55 & ACMD41 loop
        while ((response != 0x00) && (timeout < 1000)) {
            SD_sendCommand(55, 0x00000000, 0x65); // CMD55 - next command is application specific
            SD_deselect();

            response = SD_sendCommand(41, 0x40000000, 0x77); // ACMD41 - check initialization status
            SD_deselect();
            timeout++;
            
            delay100();
        }
        if (response != 0x00) {
            return 3; // card initialization timed out
        }

        response = SD_sendCommand(58, 0x00000000, 0xFD); // CMD58
        if (response == 0x00) {
            // capture other response bytes, similar to above
            for (int i = 0; i < 4; i++) {
                OCR[i] = SPI_transfer(0xFF);
            }
            
            // if bit 6 of OCR[0] is 1, then we know the SD is SDHC
            if ((OCR[0] & 0x40) != 0) {
                isSDHC = 1; // this means that its block addressing
            }
            else {
                isSDHC = 0; // this means its byte addressing 
            }
        }
        else {
            SD_deselect();
            return 4; // error code idk
        }
        SD_deselect();
    }
    else {
        SD_deselect();
        return 5; // legacy card, so I don't care about it because we won't use one}
    }
    return 0; // everything worked and SD card is ready!
}

uint8_t SD_readSector(uint32_t sectorAddress, uint8_t sectorBuffer[]) {
    // this sends CMD17 to SD card, in which it should respond with R1 response (0x00)
    // once it does, we send dummy clock cycles until it sends 0xFE token
    // after that, the SD card will send the sector of 512 bytes to PIC24
    // it will be captured in a buffer
    
    uint8_t response = SD_sendCommand(17, sectorAddress, 0x01); // send CMD17 to read a sector of data (512 bytes)
    if (!response) {
        // if response is 0x00...
        uint8_t token = 0xFF;
        uint16_t timeout = 0;
        while ((token != 0xFE) && (timeout < 10000)) {
            // looking for token of 0xFE to continue
            token = SPI_transfer(0xFF); // send 8 dummy clock cycles to wait 
            timeout++;
        }
        if (token != 0xFE) {
            SD_deselect();
            return 1; // error code 1: did not retrieve correct token
        }
        
        for (int i = 0; i < 512; i++) {
            sectorBuffer[i] = SPI_transfer(0xFF); // allows the transfer of data into buffer
        }
        
        SPI_transfer(0xFF);
        SPI_transfer(0xFF);
        
//        uint8_t crcHigh = SPI_transfer(0xFF);
//        uint8_t crcLow = SPI_transfer(0xFF); 
//        uint16_t receivedCRC = ((uint16_t)crcHigh << 8) | crcLow;
        
        SD_deselect();
    }
    else {
        SD_deselect();
        return 2; // error code 2: CMD17 did not respond with 0x00
    }
    
    return 0; // 0 = success
}

uint8_t SD_writeBlock(uint32_t blockAddress, uint8_t data[]) {
    // literally the opposite of reading. Send CMD24 to write to SD card
    // remember, do not write to blockAddress 0. That is the boot address
    uint8_t response = SD_sendCommand(24, blockAddress, 0xFF); // send CMD17 to read a sector of data (512 bytes)
    if (!response) {
        // if response is 0x00...
        SPI_transfer(0xFF);
        SPI_transfer(0xFE); // this time we send the token to the SD
        
        // send data
        for (int i = 0; i < 512; i++) {
            SPI_transfer(data[i]); // allows the transfer of data into buffer
        }
        
        // send 2 dummy bytes to transmit CRC 
        SPI_transfer(0xFF); // CRC high bits
        SPI_transfer(0xFF); // CRC low bits
        
        // now read the data response from the SD card; if the lower 5 bits are 0x05, it accepted the data
        response = SPI_transfer(0xFF);
        if ((response & 0x1F) != 0x05) {
            return 1; // error code 1: SD did not accept the data
        }
        
        uint16_t timeout = 0;
        while ((SPI_transfer(0xFF) == 0) && (timeout < 50000)) {
            timeout++;
            if (timeout >= 50000) return 2; // error code 2: SD card timed out
        }
        
        SD_deselect();
    }
    else {
        SD_deselect();
        return 3; // error code 3: CMD24 did not respond with 0x00
    }
    
    return 0; // 0 = success
}

uint32_t SD_scan(uint8_t buffer[], const char goal[], uint16_t length, uint32_t startSector, uint32_t endSector) {
    // buffer is an array of size 512 (size of SD sector) that will hold the values you read in each iteration
    // goal is an array of size length containing a sequence of bits that you are searching for
    // IMPORTANT: This function assumes the sequence is starting at byte zero of a sector
    for (uint32_t j = startSector; j < endSector; j++) {
        SD_readSector(j, buffer);

        if (buffer[0] == goal[0]) {
            int k;
            for (k = 1; k < length; k++) {
                if (buffer[k] != goal[k]) {
                    break;
                }
            }
            if (k == length) {
                return j; // sector                
            }
        }
    }
    
    return -1; // did not find sequence
}


