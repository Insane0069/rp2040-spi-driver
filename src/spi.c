/******************************************************************************
 * @file    spi.c
 * @brief   RP2040 SPI Driver Implementation
 *
 * This driver implements a polling-based SPI Master driver for the RP2040.
 ******************************************************************************/

#include "include/spi.h"

/*=============================================================================
 * Initialize SPI Peripheral
 *===========================================================================*/

void SPI_Init(SPI_Instance_t instance, uint32_t baudrate)
{
    (void)baudrate;

    if(instance == SPI_INSTANCE_0)
    {
        /* Disable SPI before configuration */
        SPI0_CR1 &= ~(1U << SPI_CR1_SSE_BIT);

        /* Clock Prescaler */
        SPI0_CPSR = 2;

        /* 8-bit data
           Motorola SPI
           Mode 0 (CPOL = 0, CPHA = 0)
           SCR = 0
        */

        SPI0_CR0 =
            (7U << SPI_CR0_DSS_SHIFT);

        /* Master Mode */
        SPI0_CR1 &= ~(1U << SPI_CR1_MS_BIT);

        /* Enable SPI */
        SPI0_CR1 |= (1U << SPI_CR1_SSE_BIT);
    }
    else
    {
        SPI1_CR1 &= ~(1U << SPI_CR1_SSE_BIT);

        SPI1_CPSR = 2;

        SPI1_CR0 =
            (7U << SPI_CR0_DSS_SHIFT);

        SPI1_CR1 &= ~(1U << SPI_CR1_MS_BIT);

        SPI1_CR1 |= (1U << SPI_CR1_SSE_BIT);
    }
}

/*=============================================================================
 * Enable SPI
 *===========================================================================*/

void SPI_Enable(SPI_Instance_t instance)
{
    if(instance == SPI_INSTANCE_0)
    {
        SPI0_CR1 |= (1U << SPI_CR1_SSE_BIT);
    }
    else
    {
        SPI1_CR1 |= (1U << SPI_CR1_SSE_BIT);
    }
}

/*=============================================================================
 * Disable SPI
 *===========================================================================*/

void SPI_Disable(SPI_Instance_t instance)
{
    if(instance == SPI_INSTANCE_0)
    {
        SPI0_CR1 &= ~(1U << SPI_CR1_SSE_BIT);
    }
    else
    {
        SPI1_CR1 &= ~(1U << SPI_CR1_SSE_BIT);
    }
}

/*=============================================================================
 * Send One Byte
 *===========================================================================*/

void SPI_SendByte(SPI_Instance_t instance, uint8_t data)
{
    if(instance == SPI_INSTANCE_0)
    {
        while(!(SPI0_SR & (1U << SPI_SR_TNF_BIT)));

        SPI0_DR = data;

        while(SPI0_SR & (1U << SPI_SR_BSY_BIT));
    }
    else
    {
        while(!(SPI1_SR & (1U << SPI_SR_TNF_BIT)));

        SPI1_DR = data;

        while(SPI1_SR & (1U << SPI_SR_BSY_BIT));
    }
}

/*=============================================================================
 * Read One Byte
 *===========================================================================*/

uint8_t SPI_ReadByte(SPI_Instance_t instance)
{
    if(instance == SPI_INSTANCE_0)
    {
        /* Generate clock */
        SPI0_DR = 0xFF;

        while(!(SPI0_SR & (1U << SPI_SR_RNE_BIT)));

        return (uint8_t)SPI0_DR;
    }

    SPI1_DR = 0xFF;

    while(!(SPI1_SR & (1U << SPI_SR_RNE_BIT)));

    return (uint8_t)SPI1_DR;
}

/*=============================================================================
 * Full Duplex Transfer
 *===========================================================================*/

uint8_t SPI_Transfer(SPI_Instance_t instance, uint8_t data)
{
    if(instance == SPI_INSTANCE_0)
    {
        while(!(SPI0_SR & (1U << SPI_SR_TNF_BIT)));

        SPI0_DR = data;

        while(!(SPI0_SR & (1U << SPI_SR_RNE_BIT)));

        return (uint8_t)SPI0_DR;
    }

    while(!(SPI1_SR & (1U << SPI_SR_TNF_BIT)));

    SPI1_DR = data;

    while(!(SPI1_SR & (1U << SPI_SR_RNE_BIT)));

    return (uint8_t)SPI1_DR;
}

/*=============================================================================
 * Send Buffer
 *===========================================================================*/

void SPI_SendBuffer(SPI_Instance_t instance,
                    const uint8_t *buffer,
                    uint32_t length)
{
    while(length--)
    {
        SPI_SendByte(instance, *buffer++);
    }
}

/*=============================================================================
 * Read Buffer
 *===========================================================================*/

void SPI_ReadBuffer(SPI_Instance_t instance,
                    uint8_t *buffer,
                    uint32_t length)
{
    while(length--)
    {
        *buffer++ = SPI_ReadByte(instance);
    }
}

/*=============================================================================
 * Transfer Buffer
 *===========================================================================*/

void SPI_TransferBuffer(SPI_Instance_t instance,
                        const uint8_t *txBuffer,
                        uint8_t *rxBuffer,
                        uint32_t length)
{
    while(length--)
    {
        *rxBuffer++ = SPI_Transfer(instance, *txBuffer++);
    }
}