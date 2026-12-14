/* 
 * File:   EE2361_SDlib_rev1.h
 * Author: kiefe
 *
 * Created on November 30, 2026, 12:12 PM
 */

#ifndef EE2361_SDLIB_REV1_H
#define	EE2361_SDLIB_REV1_H

#include <stdint.h>
#include "delay.h"

#ifdef	__cplusplus
extern "C" {
#endif

    void SPI_init(void);
    uint8_t SPI_transfer(uint8_t data);
    void SPI_fastMode(void);
    void SD_select(void);
    void SD_deselect(void);
    uint8_t SD_sendCommand(uint8_t cmd, uint32_t arg, uint8_t crc);
    uint8_t SD_init(void);
    uint8_t SD_readSector(uint32_t sectorAddress, uint8_t sectorBuffer[]);
    uint8_t SD_writeBlock(uint32_t blockAddress, uint8_t data[]);
    uint32_t SD_scan(uint8_t buffer[], const char goal[], uint16_t length, uint32_t startSector, uint32_t endSector);

#ifdef	__cplusplus
}
#endif

#endif	/* EE2361_SDLIB_REV1_H */

