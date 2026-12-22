# PIC24NFC

A project for a microcontroller class.  Uses a PIC24FJ64GA002 to control an NFC module and OLED display for the purposes of interfacing with NFC technology.

## SSD1351 driver - Lydia Schieffer

The SSD1351 communicates over SPI with the PIC24FJ64GA002 which should be configured to run at the maximum instruction frequency (16 MHz FCY) prescalers for the SPI clock may not work if at a different FCY.  The following functions are defined:

```C
/**
 * Draws a line from start to end in the given color.
 * @params point_t start, point_t end, color_t color
 */
void drawLine(point_t start, point_t end, color_t color);

/**
 * Writes an up to 16 character string from the given font (fontSelect) at start
 * point in the given color (Does not check for string length) start point is
 * the top left corner of the font.
 * @param str, string to print
 * @param start, point_t at the bottom left of the first character to be written to
 * the display
 * @param fontSelect, font_t to print in
 * @param color, color_t to print in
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
 * @param str, string to write to display
 * @param start, point_t at the starting x and y location, this will act as the
 * bottom left pixel
 * @param fontSelect, font_t to use when writing
 * @param color, color_t to write to the display in
 * @return Unimplemented Error Byte
 */
int writeConDisplay(const char *str, point_t start, font_t fontSelect, color_t color);

/**
 * Internal command which sets the chipEnable line
 * param x (on or off)
 */
void chipEnable(bool x);

/**
 * Internal command which sets the Data not Command line
 * param x (on or off)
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
 * Prints a single pixel to a given spot on the display
 * @param spot, point_t to print to
 * @param color, color_t for the pixel
 */
void setPixel(point_t spot, color_t color);

// Reset the display with the RST wire (DO NOT USE OUTSIDE OF LIBRARY, THIS WILL NOT BLANK OUT THE SCREEN)
void displayReset();

```

Reset, Chip-select, and Data not Command pins on the display are defined in the header file and can be changed in the header file.  The `point_t` struct consists of two unsigned 8 bit integers which denotes coordinates on the display which are calibrated to be the same as the first quadrant of the cartesian coordinates of a graph.  The `color_t` struct contains two unsigned 8 bit integers which represent the most significant byte and the least significant byte of a BGR 565 format 16 bit color.  Only one font is included in the enumeration.

When writing to the display the first command that should be run is `displaySetup()`, which sets PIC pins to a known state and initializes SPI presuming the SPI has not already been initialized.  The next command should be `startup()` to set the display to a known state and blank out the DRAM.  After those two commands any of the other high-level commands can be run such as `writeDisplay()`, `drawLine()`, etc.

So for example to display 'Hello World!' in green one would do the following:

```C
//Some code before this 

point_t line1;
line1.x = 0;
line1.y = 120; //This will put this up at the top line all the way to the left.
color_t green;
green.MSB = 0x07;
green.LSB = 0xE0;
displaySetup(); //Setup SPI
startup(); //Set display to known state with all 0s in DRAM 
writeDisplay("Hello World!", line1, FONT_8x8, green); 

//Some code after this
```

## PN532 Driver - Lydia Schieffer

The PN532 communicates over I2C to the PIC.  The connection does not contain an IRQ pin although the commands we send pretend there is an IRQ pin (It seemed to be required so I think the IRQ pin is used on the module we have internally).  The PN532 has much more formatted data than the SPI display has so it that is reflected in what initially may seem to be redundant function definitions where one is a Hardware Abstraction Layer or HAL and one is a function which actually properly formats a data-frame and handles ACK sequences with the PN532.  The functions are as follows:

```C
/**
 * Sets up I2C hardware, run this first
 */
void i2cInit();

/**
 * Low level HAL for I2C writing
 * @param data: an array of bytes to send over I2C
 * @param len: length of the above array
 * @param noStop: if nostop is enabled it will not send a stop case
 * @return error code
 */
nfcError_t i2cWrite(byte *data, byte len, bool noStop);

/**
 * Higher level function which handles massaging the data we send into the correct information packets
 * @param data: data to send to the PN532
 * @param len: Length of said data
 * @return Error Code
 */
nfcError_t nfcWrite(byte *data, byte len);

/**
 * Wrapper for nfcWrite for when we just wanna send one byte commands
 * @param cmd a single byte command
 * @return error codes
 */
nfcError_t nfcCmd(byte cmd);

/**
 * Low level function to read the input from the PN532
 * @param data: integer array size of data to read
 * @param len: expected length
 * @param noStop: if true no stop condition is initiated
 * @return error code
 */
nfcError_t i2cRead(byte *data, byte len, bool noStop);


/**
 * Uses the getFirmware command to get the model and firmware of the connected PN532
 * @param info: 4 byte array to be filled with data
 * @return error code
 */
nfcError_t readICInfo(byte *info);

/**
 * Higher level read function which handles the information frame
 * @param data: buffer to store data into.  If there is not enough space it will crash
 * @return Error code
 */
nfcError_t nfcRead(byte *data);

/**
 * Get the length of the next response by receiving it, counting it, and NACKing
 * @param len: integer variable to store the length into
 * @return error code
 */
nfcError_t nfcResponseLength(byte *len);

/**
 * Reads and checks the ACK frame
 * @return error code
 */
nfcError_t readAckFrame();

/**
 * Configure the Secure Access Module (basically just tells it to ignore it for now)
 * @return error code
 */
nfcError_t SAMConfig();

/**
 * Read UUID, ACQA and SAK of the target
 * @param cardBaudRate: a setting preset for baud rate to establish communication
 * @param uid: buffer to store a uid into.  Can be 7 or 4 bytes
 * @param len: length of the uid
 * @return error code
 */
nfcError_t readPassiveTargetID(byte cardBaudRate, byte* uid, byte* len);

/**
 * Attempts to authenticate data access with given key
 * @param uid: UID of the card one is trying to communicate with
 * @param blockNumber: Block number to authenticate
 * @param keyNumber: 0 for KEYA or 1 for KEYB
 * @param keyData: just put in defaultKeyA for now.  Should work on unlocked cards
 * @return error  code
 */
nfcError_t mifareClassicAuthenticateBlock(byte* uid, uint32_t blockNumber, byte keyNumber, byte *keyData);

/**
 * After checking authentication we can read a full block off of a mifare classic card
 * @param blockNumber block number to read
 * @param data array of at least 16 bytes to put the block data into
 * @return error code
 */
nfcError_t mifareClassicReadDataBlock(byte blockNumber, byte* data);

/**
 * After authentication has been completed on the sector in question we can write 16 bytes to a block in that sector
 * @param blockNumber: block number to write to.
 * @param data: array of 16 bytes which should be passed in and written to the
 * block return error code
 */
nfcError_t mifareClassicWriteDataBlock(byte blockNumber, byte *data);
```

This library has an `nfcError_t` enumeration which defines different errors which may be encountered in the code.  These are not directly taken from the error codes which the PN532 throws although they will often agree with each other.  Use of this library is far less linear and is only implemented for Mifare Classic cards.  Mifare Ultralight cards will scan and report a UID but nothing more.  To start using this library use `i2cInit()` to initialize I2C hardware then poll the function `readPassiveTargetID()` at an appropriate baud rate to try to communicate with NFC targets.  Upon successfully finding a card a uid and a uid length are returned.  When this happens one needs to authenticate any sector they read from or write to.  This is accomplished with the `mifareClassicAuthenticateBlock()` function which will use the provided key to authenticate the given block.  Once a block on one sector is authenticated, so is the rest of that sector. Then to read or write one simply uses the `mifareClassicReadDataBlock()` or the `mifareClassicWriteDataBlock()` functions.

An example of this all working together to copy data from one block to another is given below:

```C
//Some code presumably before this 
uint8_t uid[7]; //Do this so we don't have a memory leak if a Mifare Ultralight is scanned 
uint8_t uidLen;
uint8_t blockData[16];
nfcError_t status;
while(1) {
  status = readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLen);
  if(uidLen > 4) {
    //This isn't a mifare classic, do not allow the loop to execute the following functions.
  }
  if(!status) {
    //We read successfully continue on
    status = mifareClassicAuthenticateBlock(uid, 4, 0, defaultKeyA); //KEY A may be different if it has been changed from manufacturer default.  This function should otherwise authenticate block 4
    if(!status) {
      //Again we are are doing well, there is no error
      status = mifareClassicReadDataBlock(4, blockData); //read block 4 into blockData
      if(!status) {
        //We read successfully!
        break;
      } else {
        //We failed to read, this is an error,
      }
    } else {

      //There was an auth error, deal with it.
    }

  } else {
    //We have an error figure out what to do
  }
}

//Now we have read the data lets scan for a card to write to (in case it got moved by now)
while(1) {
  status = readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLen);
  if(uidLen > 4) {
    //Not a mifare classic not good
  }
  if(!status) {
    status = mifareClassicAuthenticateBlock(uid, 14, 0, defaultKeyA); //we need to authenticate a new sector
    if(!status) {
      //So far so good
      status = mifareClassicWriteDataBlock(14, data); 
      if(!status) {
        //Hooray we succeeded!
        break;
      } else {
        //Error writing to card
      }
    }else {
      //You know the drill, this is an error
    }
  } else {
    //There was an error 
  }
}

//Some code presumably after this
```

The PN532 library does again, rely on an FCY of 16 MHz.  Errors are defined in the enumeration which has been copied here for your convenience.

```C
enum nfcError {
  NO_ERROR = 0,
  I2C_ACK_FAILURE = 1,
  I2C_TX_TIMEOUT = 2,
  I2C_RX_TIMEOUT = 3,
  I2C_BUS_NOT_PRESENT = 4,
  I2C_TARGET_ADDR_NOT_FOUND = 5,
  PN532_INVALID_ACK = 6,
  PN532_INVALID_FRAME = 7,
  I2C_ACK_NOT_RECIEVED = 8,
  INCORRECT_CARD_NUMBER = 9,
  AUTH_FAILED = 10,
  MIFARE_READ_ERROR = 11,
  MIFARE_WRITE_ERROR = 12
};

```

The library does not support NDEF formatted Mifare Classic cards.  



## SD Card Driver - Kiefer 

As part of this project, the functionality included storing important data like NFC UID onto a storage system like an SD card. To use the SD card, an SD card-breadboard adapter module was used, which communicated with the PIC24 using SPI communication protocol. 
The SD card driver contains functions for initializing SPI communication and SD card specific commands via SPI data transfer, as well as reading and writing data on the SD card. The `SD_sendCommand()` function and read/write functions are added here:

```C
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
```

There are a lot of these specific 48-bit SD commands like CMD0, CMD8, CMD55, CMD58, and many many more. Each command contains bits telling the specific command,  the 32 bit address for the command, and the CRC which contains all the information. 

```C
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
```

These are the reading and writing functionalities of the SD driver that use the `SD_sendCommand()` to start the read/write process. It reads all the data into a buffer to be used, or for writing, writes information from a buffer onto the SD card sectors specified by argument. 

The SD card is made up of these sectors of 512 bytes each that the PIC24 can read and write to via these functions, but the SD card **must be contiguous**, which means the data that makes up each file is in order linearly on the SD card. This makes it so we know exactly where all the data is for anything we write to the SD card without needing to implement a complex FAT32 filesystem in C for the PIC24. 

On our SD card is a bin file that stores all the NFC data gathered from the NFC module. This data should be written to the bin file directly because on the contiguity of the SD card. In the SD card driver, there is a `SD_scan()` function to scan for a specific data sequence on the SD card. Using this, the location of the bin file was determined to be sector 40992 on the SD card, so all data should be written to that location or linearly after per NFC read. 

```C
uint32_t SD_scan(uint8_t buffer[], const char goal[], uint16_t length, uint32_t startSector, uint32_t endSector);
    // buffer is an array of size 512 (size of SD sector) that will hold the values you read in each iteration
    // goal is an array of size length containing a sequence of bits that you are searching for
    // IMPORTANT: This function assumes the sequence is starting at byte zero of a sector
```



## Main functionality

Communicates between the display, PN532 NFC reader/writer, and SD card module to allow reading of NFC tag data and saving to a microSD card. It uses two buttons wired with pull-up resistors to allow for user interaction for scanning, reading, and saving tag data.
