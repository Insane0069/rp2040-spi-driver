#ifndef SPI_H
#define SPI_H

/******************************************************************************
 * @file    spi.h
 * @brief   RP2040 SPI Driver Interface
 *
 * This file provides the public APIs for the RP2040 SPI driver.
 *
 * The driver supports:
 *  - SPI0 Peripheral
 *  - Polling Mode
 *  - Master Mode
 *  - 8-bit Data Transfers
 *
 ******************************************************************************/   

#include <stdint.h>
#include "rp2040.h"

/*=============================================================================
 * SPI Instance
 *===========================================================================*/   

typedef enum
{
    SPI_INSTANCE_0 = 0,
    SPI_INSTANCE_1 = 1

} SPI_Instance_t;     

/*=============================================================================
 * SPI Clock Polarity (CPOL)
 *===========================================================================*/

typedef enum
{
    SPI_CPOL_LOW = 0,
    SPI_CPOL_HIGH = 1

} SPI_CPOL_t;

/*=============================================================================
 * SPI Clock Phase (CPHA)
 *===========================================================================*/

typedef enum
{
    SPI_CPHA_FIRST_EDGE = 0,
    SPI_CPHA_SECOND_EDGE = 1

} SPI_CPHA_t;

/*=============================================================================
 * SPI Driver APIs
 *===========================================================================*/

/**
 * @brief Initialize SPI Peripheral.
 *
 * @param instance SPI0 or SPI1
 * @param baudrate Desired SPI Clock
 */
void SPI_Init(SPI_Instance_t instance, uint32_t baudrate);

/**
 * @brief Enable SPI Peripheral.
 *
 * @param instance SPI Instance
 */
void SPI_Enable(SPI_Instance_t instance);

/**
 * @brief Disable SPI Peripheral.
 *
 * @param instance SPI Instance
 */
void SPI_Disable(SPI_Instance_t instance);

/**
 * @brief Send one byte.
 *
 * @param instance SPI Instance
 * @param data Data to transmit
 */
void SPI_SendByte(SPI_Instance_t instance, uint8_t data);

/**
 * @brief Read one byte.
 *
 * @param instance SPI Instance
 *
 * @return Received data
 */
uint8_t SPI_ReadByte(SPI_Instance_t instance);

/**
 * @brief Perform full-duplex transfer.
 *
 * @param instance SPI Instance
 * @param data Data to transmit
 *
 * @return Received byte
 */
uint8_t SPI_Transfer(SPI_Instance_t instance, uint8_t data);

/**
 * @brief Send a data buffer.
 *
 * @param instance SPI Instance
 * @param buffer Pointer to transmit buffer
 * @param length Number of bytes
 */
void SPI_SendBuffer(SPI_Instance_t instance,
                    const uint8_t *buffer,
                    uint32_t length);

/**
 * @brief Receive a data buffer.
 *
 * @param instance SPI Instance
 * @param buffer Receive buffer
 * @param length Number of bytes
 */
void SPI_ReadBuffer(SPI_Instance_t instance,
                    uint8_t *buffer,
                    uint32_t length);

/**
 * @brief Full-duplex buffer transfer.
 *
 * @param instance SPI Instance
 * @param txBuffer Transmit buffer
 * @param rxBuffer Receive buffer
 * @param length Number of bytes
 */
void SPI_TransferBuffer(SPI_Instance_t instance,
                        const uint8_t *txBuffer,
                        uint8_t *rxBuffer,
                        uint32_t length);

#endif /* SPI_H */