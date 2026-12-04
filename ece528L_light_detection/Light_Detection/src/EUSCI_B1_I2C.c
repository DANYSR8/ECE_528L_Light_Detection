/**
 * @file EUSCI_B1_I2C.c
 * @brief Source code for the EUSCI_B1_I2C driver.
 *
 * This file contains the function definitions for the EUSCI_B1_I2C driver.
 * The EUSCI_B1_I2C driver uses busy-wait implementation.
 *
 * @note This function assumes that the necessary pin configurations for I2C communication have been performed
 *       on the corresponding pins. The output from the pins will be observed using an oscilloscope.
 *       - P6.4 (SDA)
 *       - P6.5 (SCL)
 *
 * For more information regarding the Enhanced Universal Serial Communication Interface (eUSCI),
 * refer to the MSP432Pxx Microcontrollers Technical Reference Manual
 *
 * @author
 *
 */

#include "../inc/EUSCI_B1_I2C.h"



/**
 * EUSCI_B1_I2C_Init
 * -----------------
 * Initializes EUSCI_B1 as an I2C master on P6.4 (SDA) and P6.5 (SCL).
 *
 * Configuration summary:
 *   - Mode:          I2C (UCMODEx = 11b), synchronous (UCSYNC = 1)
 *   - Role:          Single master (UCMST = 1, UCMM = 0)
 *   - Addressing:    7-bit own and slave addresses (UCA10 = 0, UCSLA10 = 0)
 *   - Direction:     Master receiver by default (UCTR = 0)
 *   - Clock source:  SMCLK = 12 MHz (UCSSELx = 11b)
 *   - SCL frequency: 400 kHz (Fast Mode), BRW = 12 MHz / 400 kHz = 30
 *   - CTLW1:         Advanced features off (bits 8-0 cleared)
 *   - Start/Stop:    No START, STOP, or NACK generated on init
 *   - Interrupts:    All EUSCI_B1 I2C interrupts disabled (polling)
 *   - Pins:          P6.4/P6.5 set to primary module function
 *                    (SEL0 = 1, SEL1 = 0)
 *
 * The module is held in reset (UCSWRST = 1) during configuration
 * and released as the final step.
 */
void EUSCI_B1_I2C_Init()
{

    EUSCI_B1->CTLW0 |= 0x0001; // Putting register in reset for config

    EUSCI_B1->CTLW0 = 0x0FC1; // Configuring Control Word 0 while keeping reset enabled
                                       // CTLW0 = 0000 1111 1100 0001b:
                                       //   Bits 15-14 = 00: 7-bit own/slave addressing
                                       //   Bit 13     = 0 : single-master environment
                                       //   Bit 11     = 1 : master mode
                                       //   Bits 10-9  = 11: I2C mode
                                       //   Bit 8      = 1 : synchronous mode
                                       //   Bits 7-6   = 11: SMCLK clock source
                                       //   Bits 5-1   = 0 : no ACK/NACK, receiver mode, no STOP/START
                                       //   Bit 0      = 1 : stay in reset

    EUSCI_B1->CTLW1 &= ~0x01FF;  // Clear CTLW1 bits 8-0: advanced I2C features not used

    EUSCI_B1->BRW = 30;          // Prescaler: 12 MHz SMCLK / 30 = 400 kHz SCL


    P6->SEL0 |= 0x30;           // Setting Pins 6.4 and 6.5 to Primary Function
    P6->SEL1 &= ~0x30;

    EUSCI_B1->IE &= ~0x7FFF;   // Disable all EUSCI_B1 I2C interrupts (bits 14-0)

    EUSCI_B1->CTLW0 &= ~0x0001; // Disableing Reset to Allow the reigste to operate


}

void EUSCI_B1_I2C_Send_A_Byte(uint8_t slave_address, uint8_t data)
{

    while((EUSCI_B1->STATW & 0x0010) != 0);

    EUSCI_B1->I2CSA = slave_address;

    EUSCI_B1->CTLW0 = (EUSCI_B1->CTLW0 & ~0x0004) | 0x0012;

    while((EUSCI_B1->IFG & 0x0002) == 0 );

    EUSCI_B1->TXBUF = data;


    while((EUSCI_B1->IFG & 0x0002) == 0);

    EUSCI_B1->CTLW0 |= 0x0004;

    EUSCI_B1->IFG &= ~0x0002;


}

void EUSCI_B1_I2C_Send_Multiple_Bytes(uint8_t slave_address, uint8_t *data_buffer, uint32_t packet_length)
{

    while((EUSCI_B1->STATW & 0x0010) != 0);

    EUSCI_B1->I2CSA = slave_address;

    EUSCI_B1->CTLW0 = (EUSCI_B1->CTLW0 & ~0x0004) | 0x0012;

    for(int i = 0 ; i< packet_length ; i++)
    {

        while((EUSCI_B1->IFG & 0x0002) == 0 );

            EUSCI_B1->TXBUF = data_buffer[i];

    }


    while((EUSCI_B1->IFG & 0x0002) == 0);

    EUSCI_B1->CTLW0 |= 0x0004;

    EUSCI_B1->IFG &= ~0x0002;


}

uint8_t EUSCI_B1_I2C_Receive_A_Byte(uint8_t slave_address)
{
    while((EUSCI_B1->STATW & 0x0010) != 0);

    EUSCI_B1->CTLW0 |= 0x0001;

    EUSCI_B1->TBCNT |= 0x0001;

    EUSCI_B1->CTLW0 &= ~0x0001;

    EUSCI_B1->I2CSA = slave_address;

    EUSCI_B1->CTLW0 = (EUSCI_B1->CTLW0 & ~0x0010) | 0x0006;

    while((EUSCI_B1->IFG & 0x0001) == 0);

    return ((uint8_t)(EUSCI_B1->RXBUF));
}

void EUSCI_B1_I2C_Receive_Multiple_Bytes(uint8_t slave_address, uint8_t *data_buffer, uint16_t packet_length)
{

    EUSCI_B1->I2CSA = slave_address;

        EUSCI_B1->CTLW0 = (EUSCI_B1->CTLW0 & ~0x0010) | 0x0002;

        for (int i = 0; i < packet_length; i++)
        {
            if (i == (packet_length - 1))
            {
                EUSCI_B1->CTLW0 |= 0x0004;
            }

            while((EUSCI_B1->IFG & 0x0001) == 0);

            data_buffer[i] = EUSCI_B1->RXBUF;
        }

        while((EUSCI_B1->CTLW0 & 0x0004) != 0);


}
