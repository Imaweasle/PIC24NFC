#pragma once
#include "commonDefs.h"
#include "delay.h"
#include <xc.h>

// #ifndef PN532LIB
// #define PN532LIB

#define PN532_ADDR 0x24

// I did copy the command definitions from the adafruit library, the datasheet
// doesn't seem to have a nice table of all commands and realistically it would
// still be copying data from the datasheet anyways.

// PN532 Commands
#define PN532_COMMAND_DIAGNOSE (0x00)
#define PN532_COMMAND_GETFIRMWAREVERSION (0x02)
#define PN532_COMMAND_GETGENERALSTATUS (0x04)
#define PN532_COMMAND_READREGISTER (0x06)
#define PN532_COMMAND_WRITEREGISTER (0x08)
#define PN532_COMMAND_READGPIO (0x0C)
#define PN532_COMMAND_WRITEGPIO (0x0E)
#define PN532_COMMAND_SETSERIALBAUDRATE (0x10)
#define PN532_COMMAND_SETPARAMETERS (0x12)
#define PN532_COMMAND_SAMCONFIGURATION (0x14)
#define PN532_COMMAND_POWERDOWN (0x16)
#define PN532_COMMAND_RFCONFIGURATION (0x32)
#define PN532_COMMAND_RFREGULATIONTEST (0x58)
#define PN532_COMMAND_INJUMPFORDEP (0x56)
#define PN532_COMMAND_INJUMPFORPSL (0x46)
#define PN532_COMMAND_INLISTPASSIVETARGET (0x4A)
#define PN532_COMMAND_INATR (0x50)
#define PN532_COMMAND_INPSL (0x4E)
#define PN532_COMMAND_INDATAEXCHANGE (0x40)
#define PN532_COMMAND_INCOMMUNICATETHRU (0x42)
#define PN532_COMMAND_INDESELECT (0x44)
#define PN532_COMMAND_INRELEASE (0x52)
#define PN532_COMMAND_INSELECT (0x54)
#define PN532_COMMAND_INAUTOPOLL (0x60)
#define PN532_COMMAND_TGINITASTARGET (0x8C)
#define PN532_COMMAND_TGSETGENERALBYTES (0x92)
#define PN532_COMMAND_TGGETDATA (0x86)
#define PN532_COMMAND_TGSETDATA (0x8E)
#define PN532_COMMAND_TGSETMETADATA (0x94)
#define PN532_COMMAND_TGGETINITIATORCOMMAND (0x88)
#define PN532_COMMAND_TGRESPONSETOINITIATOR (0x90)
#define PN532_COMMAND_TGGETTARGETSTATUS (0x8A)

#define PN532_RESPONSE_INDATAEXCHANGE (0x41)
#define PN532_RESPONSE_INLISTPASSIVETARGET (0x4B)

#define PN532_MIFARE_ISO14443A (0x00)

#define PN532_PREAMBLE 0x00
#define PN532_START_CODE_ONE 0x00
#define PN532_START_CODE_TWO 0xFF
#define PN532_POSTAMBLE 0x00

// Mifare Commands
#define MIFARE_CMD_AUTH_A (0x60)
#define MIFARE_CMD_AUTH_B (0x61)
#define MIFARE_CMD_READ (0x30)
#define MIFARE_CMD_WRITE (0xA0)
#define MIFARE_CMD_WRITE_ULTRALIGHT (0xA2)
#define MIFARE_CMD_TRANSFER (0xB0)
#define MIFARE_CMD_DECREMENT (0xC0)
#define MIFARE_CMD_INCREMENT (0xC1)
#define MIFARE_CMD_STORE (0xC2)

// FeliCa Commands
#define FELICA_CMD_POLLING (0x00)
#define FELICA_CMD_REQUEST_SERVICE (0x02)
#define FELICA_CMD_REQUEST_RESPONSE (0x04)
#define FELICA_CMD_READ_WITHOUT_ENCRYPTION (0x06)
#define FELICA_CMD_WRITE_WITHOUT_ENCRYPTION (0x08)
#define FELICA_CMD_REQUEST_SYSTEM_CODE (0x0C)

// Prefixes for NDEF Records (to identify record type)
#define NDEF_URIPREFIX_NONE (0x00)
#define NDEF_URIPREFIX_HTTP_WWWDOT (0x01)
#define NDEF_URIPREFIX_HTTPS_WWWDOT (0x02)
#define NDEF_URIPREFIX_HTTP (0x03)
#define NDEF_URIPREFIX_HTTPS (0x04)
#define NDEF_URIPREFIX_TEL (0x05)
#define NDEF_URIPREFIX_MAILTO (0x06)
#define NDEF_URIPREFIX_FTP_ANONAT (0x07)
#define NDEF_URIPREFIX_FTP_FTPDOT (0x08)
#define NDEF_URIPREFIX_FTPS (0x09)
#define NDEF_URIPREFIX_SFTP (0x0A)
#define NDEF_URIPREFIX_SMB (0x0B)
#define NDEF_URIPREFIX_NFS (0x0C)
#define NDEF_URIPREFIX_FTP (0x0D)
#define NDEF_URIPREFIX_DAV (0x0E)
#define NDEF_URIPREFIX_NEWS (0x0F)
#define NDEF_URIPREFIX_TELNET (0x10)
#define NDEF_URIPREFIX_IMAP (0x11)
#define NDEF_URIPREFIX_RTSP (0x12)
#define NDEF_URIPREFIX_URN (0x13)
#define NDEF_URIPREFIX_POP (0x14)
#define NDEF_URIPREFIX_SIP (0x15)
#define NDEF_URIPREFIX_SIPS (0x16)
#define NDEF_URIPREFIX_TFTP (0x17)
#define NDEF_URIPREFIX_BTSPP (0x18)
#define NDEF_URIPREFIX_BTL2CAP (0x19)
#define NDEF_URIPREFIX_BTGOEP (0x1A)
#define NDEF_URIPREFIX_TCPOBEX (0x1B)
#define NDEF_URIPREFIX_IRDAOBEX (0x1C)
#define NDEF_URIPREFIX_FILE (0x1D)
#define NDEF_URIPREFIX_URN_EPC_ID (0x1E)
#define NDEF_URIPREFIX_URN_EPC_TAG (0x1F)
#define NDEF_URIPREFIX_URN_EPC_PAT (0x20)
#define NDEF_URIPREFIX_URN_EPC_RAW (0x21)
#define NDEF_URIPREFIX_URN_EPC (0x22)
#define NDEF_URIPREFIX_URN_NFC (0x23)

#define PN532_GPIO_VALIDATIONBIT (0x80)
#define PN532_GPIO_P30 (0)
#define PN532_GPIO_P31 (1)
#define PN532_GPIO_P32 (2)
#define PN532_GPIO_P33 (3)
#define PN532_GPIO_P34 (4)
#define PN532_GPIO_P35 (5)

// FeliCa consts
#define FELICA_READ_MAX_SERVICE_NUM 16
#define FELICA_READ_MAX_BLOCK_NUM 12 // for typical FeliCa card
#define FELICA_WRITE_MAX_SERVICE_NUM 16
#define FELICA_WRITE_MAX_BLOCK_NUM 10 // for typical FeliCa card
#define FELICA_REQ_SERVICE_MAX_NODE_NUM 32

// Bytes for determining data directionality
#define PN532_MOSI 0xD4
#define PN532_MISO 0xD5

#define TIMEOUT_MS 100

#define ACK_TRIES 10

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

extern const byte defaultKeyA[6]; // Manufacturer default KeyA for
                                  // authentication

// I was prototyping something but realized it may be too complicated to do rn
/*

struct mifareClassic {


    byte uid[4];

    byte ATQA[2]; //Says what type of card it is
    byte SAK; //Says what protocols are supported

    byte* data;
    byte dataSize; //This is measured in sectors
    byte sectorSize; //This is measured in blocks
    byte blockSize; //This is measured in bytes

};
struct mifareUltralight {


    byte uid[7]; //I would do this better if this was C++, alas we have no
polymorphism or inheretance in C

    byte ATQA[2]; //Says what type of card it is
    byte SAK; //Says what protocols are supported

    byte* data;
    byte dataSize; //This is measured in sectors
    byte sectorSize; //This is measured in blocks
    byte blockSize; //This is measured in bytes

};

typedef struct mifareClassic mifareClassic_t;

typedef struct mifareUltralight mifareUltralight_t;


*/

// Typedef error code custom type
typedef enum nfcError nfcError_t;

/**
 * Unimplemented
 * @return
 */
nfcError_t nfcInit();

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
 * Higher level function which handles massaging the data we send into the
 * correct information packets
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
 * Uses the getFirmware command to get the model and firmware of the connected
 * PN532
 * @param info: 4 byte array to be filled with data
 * @return error code
 */
nfcError_t readICInfo(byte *info);

/**
 * Higher level read function which handles the information frame
 * @param data: buffer to store data into.  If there is not enough space it will
 * crash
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
 * Configure the Secure Access Module (basically just tells it to ignore it for
 * now)
 * @return error code
 */
nfcError_t SAMConfig();

// Unimplemented
nfcError_t getStatus();

/**
 * Read UUID, ACQA and SAK of the target
 * @param cardBaudRate: a setting preset for baud rate to establish
 * communication
 * @param uid: buffer to store a uid into.  Can be 7 or 4 bytes
 * @param len: length of the uid
 * @return error code
 */
nfcError_t readPassiveTargetID(byte cardBaudRate, byte *uid, byte *len);

/**
 * Attempts to authenticate data access with given key
 * @param uid: UID of the card one is trying to communicate with
 * @param blockNumber: Block number to authenticate
 * @param keyNumber: 0 for KEYA or 1 for KEYB
 * @param keyData: just put in defaultKeyA for now.  Should work on unlocked
 * cards
 * @return error  code
 */
nfcError_t mifareClassicAuthenticateBlock(byte *uid, uint32_t blockNumber,
                                          byte keyNumber, byte *keyData);

/**
 * After checking authentication we can read a full block off of a mifare
 * classic card
 * @param blockNumber block number to read
 * @param data array of at least 16 bytes to put the block data into
 * @return error code
 */
nfcError_t mifareClassicReadDataBlock(byte blockNumber, byte *data);

// Not yet implemented
nfcError_t readCard();

/**
 * After authentication has been completed on the sector in question we can
 * write 16 bytes to a block in that sector
 * @param blockNumber: block number to write to.
 * @param data: array of 16 bytes which should be passed in and written to the
 * block return error code
 */
nfcError_t mifareClassicWriteDataBlock(byte blockNumber, byte *data);

// #endif
