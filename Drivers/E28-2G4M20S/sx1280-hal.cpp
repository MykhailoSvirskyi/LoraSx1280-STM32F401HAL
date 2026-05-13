/*
Original File:"
  ______                              _
 / _____)             _              | |
( (____  _____ ____ _| |_ _____  ____| |__
 \____ \| ___ |    (_   _) ___ |/ ___)  _ \
 _____) ) ____| | | || |_| ____( (___| | | |
(______/|_____)_|_|_| \__)_____)\____)_| |_|
    (C)2016 Semtech

Description: Handling of the node configuration protocol

License: Revised BSD License, see LICENSE.TXT file include in the project

Maintainer: Miguel Luis and Gregory Cristian"

Modified by Lagoni 12022019
(c) Lagoni 2019
Not for commercial use
I downloaded the source code from Semtech website: "https://os.mbed.com/teams/Semtech/code/SX1280Lib/" But no LICENSE.TXT was included in the project.
*/
#include "sx1280-hal.h"
#include "gpio.h"
#include "main.h"
#include "spi.h"
#include <string.h>

extern void printt(const char *format, ...);


void delay_us_dwt(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t cycles = us * (SystemCoreClock / 1000000);
    while((DWT->CYCCNT - start) < cycles);
}

void delay_us(uint32_t us)
{
    uint32_t cycles = (SystemCoreClock / 1000000L) * us;
    uint32_t start = DWT->CYCCNT;

    while ((DWT->CYCCNT - start) < cycles);
}
/*!
 * \brief Helper macro to avoid duplicating code for setting dio pins parameters
 */
#if defined( TARGET_NUCLEO_L476RG )
#define DioAssignCallback( dio, pinMode, callback )                    \
            if( dio != NULL )                                          \
            {                                                          \
                dio->mode( pinMode );                                  \
                dio->rise( this, static_cast <Trigger>( callback ) );  \
            }
#else
#define DioAssignCallback( dio, pinMode, callback )                    \
            if( dio != NULL )                                          \
            {                                                          \
                dio->rise( this, static_cast <Trigger>( callback ) );  \
            }
#endif
/*!
 * \brief Used to block execution waiting for low state on radio busy pin.
 *        Essentially used in SPI communications
 */
#define WaitOnBusy() \
    do { \
        uint32_t _busy_start = HAL_GetTick(); \
        while(HAL_GPIO_ReadPin(BUSY_GPIO_Port, BUSY_Pin) == GPIO_PIN_SET) { \
            if((HAL_GetTick() - _busy_start) >= 1000) { \
                printt("[SX1280] ERROR: module too long busy! \r\n"); \
                break; \
            } \
        } \
    } while(0)


// This code handles cases where assert_param is undefined
#ifndef assert_param
#define assert_param( ... )
#endif

SX1280Hal::SX1280Hal()
        :   SX1280( )
{

    HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(RST_GPIO_Port, RST_Pin, GPIO_PIN_SET);

}

SX1280Hal::~SX1280Hal( void )
{
 
};
/*
void SX1280Hal::IoIrqInit( DioIrqHandler irqHandler )
{
    assert_param( RadioSpi != NULL || RadioUart != NULL );
    if( RadioSpi != NULL )
    {
        SpiInit( );
    }
    if( RadioUart != NULL )
    {
        UartInit( );
    }

    BUSY.mode( PullNone );

    DioAssignCallback( DIO1, PullNone, irqHandler );
    DioAssignCallback( DIO2, PullNone, irqHandler );
    DioAssignCallback( DIO3, PullNone, irqHandler );
}
*/
void SX1280Hal::Reset( void )
{
	__disable_irq( );//    noInterrupts();
	delay_us_dwt(20000); // 20ms
	/// pinMode(RadioReset, OUTPUT);
   HAL_GPIO_WritePin(RST_GPIO_Port, RST_Pin, GPIO_PIN_RESET);//digitalWrite(RadioReset, LOW);
   delay_us_dwt(50000); // 50ms
    HAL_GPIO_WritePin(RST_GPIO_Port, RST_Pin, GPIO_PIN_SET);// digitalWrite(RadioReset, HIGH);
   // pinMode(RadioReset, INPUT); // Using the internal pull-up
    delay_us_dwt(20000); // 20ms
    __enable_irq( );
//    interrupts();
}

void SX1280Hal::Wakeup( void )
{
//    noInterrupts();
	__disable_irq( );
    //Don't wait for BUSY	here
    extern SPI_HandleTypeDef hspi1;
    uint8_t cmd = RADIO_GET_STATUS;
    uint8_t dummy = 0x00;

    // Не чекаємо BUSY перед пробудженням — модуль ще сплить

    HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, GPIO_PIN_RESET);

    delay_us_dwt(150); // 50ms // замість delayMicroseconds(150) — мінімальна затримка

    HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);
    HAL_SPI_Transmit(&hspi1, &dummy, 1, HAL_MAX_DELAY);

    HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, GPIO_PIN_SET);

    WaitOnBusy();
    __enable_irq( );
}

void SX1280Hal::WriteCommand( RadioCommands_t command, uint8_t *buffer, uint16_t size )
{
    uint8_t cmd = (uint8_t)command;

    WaitOnBusy();

    HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, GPIO_PIN_RESET);

    HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);

    if(size > 0 && buffer != NULL)
    {
        HAL_SPI_Transmit(&hspi1, buffer, size, HAL_MAX_DELAY);
    }

    HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, GPIO_PIN_SET);

    if(command != RADIO_SET_SLEEP)
    {
        WaitOnBusy();
    }
}

void SX1280Hal::ReadCommand( RadioCommands_t command, uint8_t *buffer, uint16_t size )
{
    uint8_t cmd = (uint8_t)command;
    uint8_t dummy = 0x00;
    uint8_t status;

    WaitOnBusy();

    HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, GPIO_PIN_RESET);

    if (command == RADIO_GET_STATUS)
    {
        // Передаємо команду і отримуємо статус у відповідь
        HAL_SPI_TransmitReceive(&hspi1, &cmd, &status, 1, HAL_MAX_DELAY);
        buffer[0] = status;

        // Два dummy байти
        HAL_SPI_Transmit(&hspi1, &dummy, 1, HAL_MAX_DELAY);
        HAL_SPI_Transmit(&hspi1, &dummy, 1, HAL_MAX_DELAY);
    }
    else
    {
        HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);
        HAL_SPI_Transmit(&hspi1, &dummy, 1, HAL_MAX_DELAY);

        for(uint16_t i = 0; i < size; i++)
        {
            HAL_SPI_TransmitReceive(&hspi1, &dummy, &buffer[i], 1, HAL_MAX_DELAY);
        }
    }

    HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, GPIO_PIN_SET);

    WaitOnBusy();
}

void SX1280Hal::WriteRegister( uint16_t address, uint8_t *buffer, uint16_t size )
{
        uint8_t header[3] = {
            RADIO_WRITE_REGISTER,
			(uint8_t)((address & 0xFF00U) >> 8U),
			(uint8_t)(address & 0x00FFU)
        };

        WaitOnBusy();

        HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, GPIO_PIN_RESET);

        HAL_SPI_Transmit(&hspi1, header, 3, HAL_MAX_DELAY);
        HAL_SPI_Transmit(&hspi1, buffer, size, HAL_MAX_DELAY);

        HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, GPIO_PIN_SET);

        WaitOnBusy();
}

void SX1280Hal::WriteRegister( uint16_t address, uint8_t value )
{
    WriteRegister( address, &value, 1 );
}

void SX1280Hal::ReadRegister( uint16_t address, uint8_t *buffer, uint16_t size )
{
	 uint8_t header[4] = {
	        RADIO_READ_REGISTER,
			(uint8_t)((address & 0xFF00) >> 8),
			(uint8_t)(address & 0x00FF),
	        0x00  // dummy байт
	    };
	    uint8_t dummyBuf[size];
	    memset(dummyBuf, 0x00, size);

	    WaitOnBusy();

	    HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, GPIO_PIN_RESET);

	    HAL_SPI_Transmit(&hspi1, header, 4, HAL_MAX_DELAY);
	    HAL_SPI_TransmitReceive(&hspi1, dummyBuf, buffer, size, HAL_MAX_DELAY);

	    HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, GPIO_PIN_SET);

	    WaitOnBusy();
}

uint8_t SX1280Hal::ReadRegister( uint16_t address )
{
    uint8_t data;

    ReadRegister( address, &data, 1 );
    return data;
}

void SX1280Hal::WriteBuffer( uint8_t offset, uint8_t *buffer, uint8_t size )
{
    uint8_t header[2] = {
        RADIO_WRITE_BUFFER,
        offset
    };

    WaitOnBusy();

    HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, GPIO_PIN_RESET);

    HAL_SPI_Transmit(&hspi1, header, 2, HAL_MAX_DELAY);
    HAL_SPI_Transmit(&hspi1, buffer, size, HAL_MAX_DELAY);

    HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, GPIO_PIN_SET);

    WaitOnBusy();
}

void SX1280Hal::ReadBuffer(uint8_t offset, uint8_t *buffer, uint8_t size)
{
    uint8_t header[3] = {
        RADIO_READ_BUFFER,
        offset,
        0x00  // dummy байт
    };

    WaitOnBusy();

    HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, GPIO_PIN_RESET);

    HAL_SPI_Transmit(&hspi1, header, 3, HAL_MAX_DELAY);

    // Байт за байтом замість VLA
    uint8_t dummy = 0x00;
    for(uint16_t i = 0; i < size; i++)
    {
        HAL_SPI_TransmitReceive(&hspi1, &dummy, &buffer[i], 1, HAL_MAX_DELAY);
    }

    HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, GPIO_PIN_SET);

    WaitOnBusy();
}
/*
uint8_t SX1280Hal::GetDioStatus( void )
{
    return ( *DIO3 << 3 ) | ( *DIO2 << 2 ) | ( *DIO1 << 1 ) | ( BUSY << 0 );
}*/
