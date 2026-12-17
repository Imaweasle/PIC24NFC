#include "../include/PN532.h"


const byte PN532_ACK[6] = {0, 0, 0xFF, 0, 0xFF, 0};
const byte PN532_NACK[6] = {0, 0, 0xFF, 0xFF, 0, 0};
const byte defaultKeyA[6] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };



volatile int elapsedTime_ms;

void __attribute__((__interrupt__, __auto_psv__)) _T1Interrupt(void) {
  IFS0bits.T1IF = 0;
  elapsedTime_ms++;
}

void startTimer() {
    elapsedTime_ms = 0;
    TMR1 = 0;
    T1CONbits.TON = 1;
}

void endTimer() {
    T1CONbits.TON = 0;
}





void sleep_ms(uint8_t val) {
    int i = 0;
    while(i < val) {
        delay1000();
        i++;
    }
}

nfcError_t nfcCmd(byte cmd) {
    return(nfcWrite(&cmd, 1));
}


void i2cInit() {
    I2C1STAT = 0;
    I2C1BRG = 157; //Set at 100 kHz
    I2C1CONbits.I2CEN = 1;
    
    // Set up timer 1 for a ~1 millesecond period
    T1CON = 0;
    TMR1 = 0;
    PR1 = 15999;
    T1CONbits.TCKPS = 0b00;
    T1CONbits.TON = 0; // Keep the timer off for now
    IEC0bits.T1IE = 1; // enable Timer 1 interrupts
}

nfcError_t nfcInit() {
    
    
}




nfcError_t mifareClassicAuthenticateBlock(byte* uid, uint32_t blockNumber, byte keyNumber, byte *keyData) {
    byte i;
    
    byte xBuf[64];
    
    // Prepare the authentication command //
    xBuf[0] = PN532_COMMAND_INDATAEXCHANGE;   // Data Exchange Header
    xBuf[1] = 1;                              // Logical number of the relevant target
    xBuf[2] = (keyNumber) ? MIFARE_CMD_AUTH_B : MIFARE_CMD_AUTH_A;
    xBuf[3] = blockNumber;     
    memcpy(xBuf + 4, keyData, 6); //This shouldn't de-reference hopefully
    xBuf[10] = uid[0];
    xBuf[11] = uid[1];
    xBuf[12] = uid[2];
    xBuf[13] = uid[3];
    nfcError_t status = nfcWrite(xBuf, 14);
    if(status != NO_ERROR) {
        return status;
    }
    status = nfcRead(xBuf);
    if(status != NO_ERROR) {
        return status;
    }
    if(xBuf[0] != 0x00) {
        return AUTH_FAILED;
    }
    
    return NO_ERROR;
    
    
}

nfcError_t mifareClassicWriteDataBlock(byte blockNumber, byte* data) {
    
    byte xBuf[64];
    xBuf[0] = PN532_COMMAND_INDATAEXCHANGE;
    xBuf[1] = 1;
    xBuf[2] = MIFARE_CMD_WRITE;
    xBuf[3] = blockNumber;
    memcpy(xBuf + 4, data, 16);
    
    
    nfcError_t status = nfcWrite(xBuf, 20);
    if(status != NO_ERROR) {
        return status;
    }
    status = nfcRead(xBuf);
    if(status != NO_ERROR) {
        return status;
    }
    
    return NO_ERROR;
}



nfcError_t mifareClassicReadDataBlock(byte blockNumber, byte* data) {
    byte xBuf[64];
    
    xBuf[0] = PN532_COMMAND_INDATAEXCHANGE;
    xBuf[1] = 1;    // Logical number of the relevant target
    xBuf[2] = MIFARE_CMD_READ;  //Mifare read command
    xBuf[3] = blockNumber;
    
    nfcError_t status = nfcWrite(xBuf, 4);
    if(status != NO_ERROR) {
        return status;
    }
    status  = nfcRead(xBuf); //This is probably gonna be 17 bytes
    if(status != NO_ERROR) {
        return status;
    }
    if(xBuf[0]) { //If this isn't zero we can assume we have an error
        return MIFARE_READ_ERROR;
    }
    //If I need to I can remove this for better performance
    memcpy(data, xBuf + 1, 16);
    return NO_ERROR;
    
    
}









nfcError_t SAMConfig() {
    uint8_t xBuf[64]; //Can change later just easier when I don't know how much space is needed
    xBuf[0] = PN532_COMMAND_SAMCONFIGURATION;
    xBuf[1] = 0x01; // normal mode, aka don't use SAM
    xBuf[2] = 0x14; // timeout 50ms * 20 = 1 second
    xBuf[3] = 0x01; // use IRQ pin!
    
    nfcError_t status = nfcWrite(xBuf, 4);
    if(status != NO_ERROR) {
        return status;
    }
    memset(xBuf, 0, sizeof(xBuf));
    status = nfcRead(xBuf);
    return(status);
    
}
nfcError_t readPassiveTargetID(byte cardBaudRate, byte* uid, byte* len) {
    byte xBuf[15]; // eight should accomodate reading later too
    xBuf[0] = PN532_COMMAND_INLISTPASSIVETARGET;
    xBuf[1] = 1; //Sets the max number of cards
    xBuf[2] = cardBaudRate;
    
    nfcError_t status = nfcWrite(xBuf, 3);
    if(status != NO_ERROR) {
        return status;
    }
    status = nfcRead(xBuf);
    if(status != NO_ERROR) {
        return status;
    }
    
    //The command we sent should return the Tags Found in byte 0 and we set that expectation to 1
    if(xBuf[0] != 1) {
        return INCORRECT_CARD_NUMBER;
    }
    //Byte 1 seems to just contain a tag number which is not super useful rn
    //Bytes 2-4 are kinda unimportant right now they are the ATQA (bytes 2 and 3) and the SAK which say what card we have and what it supports, we are just gonna guess though
    *len = xBuf[5];
    byte i;
    for(i = 0; i < xBuf[5]; i++) {
        uid[i] = xBuf[6+i];
    }
    
    return NO_ERROR;
    
}

nfcError_t nfcRead(byte* data) {
    byte nfcPacketBuffer[64];
    byte length;
    nfcError_t status = nfcResponseLength(&length);
    if(status) {
        return status;
    }
    
    while(1) {
        status = i2cRead(nfcPacketBuffer, 9+length, false);
        if(status) {
            return status;
        }
        if (nfcPacketBuffer[0] & 1) {
           break; 
        }
    }
    if(nfcPacketBuffer[1] != PN532_PREAMBLE || nfcPacketBuffer[2] != PN532_START_CODE_ONE || nfcPacketBuffer[3] != PN532_START_CODE_TWO) {
        return PN532_INVALID_FRAME;
    }
    length = nfcPacketBuffer[4];
    if(0 != ((length+nfcPacketBuffer[5]) & 0xFF) || PN532_MISO != nfcPacketBuffer[6]) {
        return PN532_INVALID_FRAME;
    }
    
    //We are gonna assume the response code is the 7th bit (response code is last sent command + 1)
    byte command = nfcPacketBuffer[7];
    byte sum = PN532_MISO + command;
    int i;
    for(i = 0; i < length - 2; i++) { //Length includes TFI + command + data.
        data[i] = nfcPacketBuffer[8+i];
        sum += data[i];
    }

    sum += nfcPacketBuffer[8+i];
    
    byte checksum = nfcPacketBuffer[i + 8 + 1];
    if(0 != ((checksum + sum) & 0xFF )){ // This auto casts to an integer for some reason so I need to make sure it stays within byre bounds
        return PN532_INVALID_FRAME;
    }
    return NO_ERROR;
   
}

nfcError_t readICInfo(byte* info) {
    nfcError_t status = NO_ERROR;
    status = nfcCmd(PN532_COMMAND_GETFIRMWAREVERSION);
    if(status) {
        return status;
    }
    return(nfcRead(info));
    
}

nfcError_t nfcResponseLength(byte* len) {
    byte xBuf[7];
    while(1) {
        nfcError_t status = i2cRead(xBuf, 7, false);
        if(status) {
            return status;
        }
        if(xBuf[0] & 1) {
            break; //This checks status of the PN532
        }
    }
    if(xBuf[1] != PN532_PREAMBLE || xBuf[2] != PN532_START_CODE_ONE || xBuf[3] != PN532_START_CODE_TWO) {
        return PN532_INVALID_FRAME;
    }
    
    memcpy(len, &xBuf[4], 1); 
    return (i2cWrite(&PN532_NACK, 6, false));
    
}

//Write data to the PN532
nfcError_t nfcWrite(byte *data, byte len) {
    byte nfcPacketBuffer[64];
    
    
    nfcPacketBuffer[0] = PN532_PREAMBLE;
    nfcPacketBuffer[1] = PN532_START_CODE_ONE;
    nfcPacketBuffer[2] = PN532_START_CODE_TWO;
    nfcPacketBuffer[3] = len + 1; //Packet length (TFI + DATA)
    nfcPacketBuffer[4] = ~(len+1) + 1; //Packet length checksum such that len+lcs = 0x00
    nfcPacketBuffer[5] = PN532_MOSI;
    
    byte sum = PN532_MOSI;
    
    //This will embed the main data of the frame
    int i;
    for(i = 0; i < len; i++) {
        nfcPacketBuffer[6+i] = data[i];
        sum += data[i];
    }
    nfcPacketBuffer[6+len] = ~sum + 1;//next we need a data checksum (DCS) satisfying the lower byte of [TFI + DATA + DCS] = 0x00
    
    
    nfcPacketBuffer[7+len] = PN532_POSTAMBLE; //Last thing we need is a postamble
    
    nfcError_t potentialError = i2cWrite(nfcPacketBuffer, len+8, false);
    if(potentialError) {
        return potentialError;
    }
    
    return(readAckFrame());
    
}

//Read the acknowledge frame
nfcError_t readAckFrame() {
    byte nfcPacketBuffer[64];
    nfcError_t status;
    byte tries = 0;
    byte xBuf[6] = {0, 0, 0, 0, 0, 0}; //This is for cmp later
    while(tries < ACK_TRIES) { //Too lazy to setup another hardware timer rn
        status = i2cRead(nfcPacketBuffer, 7, false);
        if(nfcPacketBuffer[0] & 1) {
            break;
        }
        if(status != NO_ERROR && status != I2C_ACK_NOT_RECIEVED) {
            break;
        }
        sleep_ms(5);
        tries++;
    }
    if(status) {
        return status;
    }
    int i;
    for(i = 0; i < 6; i++) {
        xBuf[i] = nfcPacketBuffer[i+1];
    }
    if(memcmp(xBuf, &PN532_ACK, 6 )) {
        return PN532_INVALID_ACK;
    }
    return NO_ERROR;
}




nfcError_t i2cWrite(byte* data, byte len, bool noStop) {
    _MI2C1IF = 0;
    I2C1CONbits.SEN = 1; // Initiate START condition
    startTimer();
    while(I2C1CONbits.SEN) {
        if(elapsedTime_ms > TIMEOUT_MS) {
            return(I2C_BUS_NOT_PRESENT);
        }
    }
    endTimer();
    byte address = PN532_ADDR;
    _MI2C1IF = 0;
    I2C1TRN = address << 1;
    startTimer();
    while(!_MI2C1IF && _TRSTAT) {
        if(elapsedTime_ms > TIMEOUT_MS) {
            return (I2C_TARGET_ADDR_NOT_FOUND);
        }
    }
    endTimer();
    
    
    unsigned char i = 0;
    while(i < len) {        
        
        _MI2C1IF = 0;
        I2C1TRN = *(data + i);
        i++;
        startTimer();
        while (!_MI2C1IF && _TRSTAT) {
            if(elapsedTime_ms > TIMEOUT_MS) {
                return (I2C_TX_TIMEOUT);
            }
        }
        endTimer();
    }    


    
    if(!noStop){
        _MI2C1IF = 0;
        I2C1CONbits.PEN = 1;
        startTimer();
        while(I2C1CONbits.PEN) {
            if(elapsedTime_ms > TIMEOUT_MS) {
                return (I2C_BUS_NOT_PRESENT);
            }
        }
        endTimer();
    }
    return 0;
}

nfcError_t i2cRead(byte *data, byte len, bool noStop) {
    _MI2C1IF = 0;
    I2C1CONbits.SEN = 1; // Initiate START condition
    startTimer();
    while(I2C1CONbits.SEN) {
        if(elapsedTime_ms > TIMEOUT_MS) {
            return(I2C_BUS_NOT_PRESENT);
        }
    }
    endTimer();
    byte address = PN532_ADDR;
    _MI2C1IF = 0;
    I2C1TRN = (address << 1) | 0x01;
    startTimer();
    while(!_MI2C1IF && _TRSTAT) {
        if(elapsedTime_ms > TIMEOUT_MS) {
            return (I2C_TARGET_ADDR_NOT_FOUND);
        }
    }
    endTimer();
    
    if(I2C1STATbits.ACKSTAT) { //NACK was sent last, need ACK
        
        
        _MI2C1IF = 0;

        I2C1CONbits.PEN = 1;
        startTimer();
        while(I2C1CONbits.PEN) {
            if(elapsedTime_ms > TIMEOUT_MS) {
                return (I2C_BUS_NOT_PRESENT);
            }
        }
        endTimer();
        
        
        
        return I2C_ACK_NOT_RECIEVED;
    }
    
    
    int i;
    I2C1CONbits.ACKDT = 0;
    for(i = 0; i < (len - 1); i++) {    
        //Now we set up read
        _MI2C1IF=0;
        I2C1CONbits.RCEN = 1;
        startTimer();
        while(!_MI2C1IF | !I2C1STATbits.RBF) {
            if(elapsedTime_ms > TIMEOUT_MS) {
                return (I2C_RX_TIMEOUT);
            }
        }
        endTimer();


        data[i] = I2C1RCV;
        
        
        _MI2C1IF = 0;
        I2C1CONbits.ACKEN = 1;
        startTimer();
        while(I2C1CONbits.ACKEN) {
            if(elapsedTime_ms > TIMEOUT_MS) {
                return (I2C_ACK_FAILURE);
            }
        }
        endTimer();
    }
    
    //Ensure NACK on last byte
    _MI2C1IF=0;
    I2C1CONbits.RCEN = 1;
    startTimer();
    while(!_MI2C1IF | !I2C1STATbits.RBF) {
        if(elapsedTime_ms > TIMEOUT_MS) {I2C1CONbits.ACKDT = 1;
            return (I2C_RX_TIMEOUT);
        }
    }
    endTimer();


    data[i] = I2C1RCV;
    
    _MI2C1IF = 0;
    I2C1CONbits.ACKDT = 1;
    I2C1CONbits.ACKEN = 1;
    startTimer();
    while(I2C1CONbits.ACKEN) {
        if(elapsedTime_ms > TIMEOUT_MS) {
            return (I2C_ACK_FAILURE);
        }
    }
    endTimer();
    
    
    if(!noStop) {
        _MI2C1IF = 0;

        I2C1CONbits.PEN = 1;
        startTimer();
        while(I2C1CONbits.PEN) {
            if(elapsedTime_ms > TIMEOUT_MS) {
                return (I2C_BUS_NOT_PRESENT);
            }
        }
        endTimer();

        
    }

    return (0);
}