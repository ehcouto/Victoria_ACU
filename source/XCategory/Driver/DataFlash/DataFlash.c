/**
 *    @file
 *    @brief    The Data Flash GDM module for RX24T implements the Data Flash Standard
 *              API (Application Programming Interface) for write, read, fill or erase data
 *              from Data Flash of the RX24T family of microcontrollers
 *    @details  This module provides the interface to the application
 *              in order to write, read, fill or erase in to the Data Flash(EEPROM) of RX24T
 *
 *  $Header: DataFlash.c 1.7 2014/09/24 15:09:29EDT MANOEL GARBUIO DE SOUZA (SOUZAMG) Exp  $
 *
 *  @copyright  Copyright 2013-$Date: 2014/09/24 15:09:29EDT $. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "DataFlash.h"
#include "uc.h"
#include "Micro.h"
#include "String.h"

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
/*==== Wait Process definition ====*/
#define WAIT_TMS_HIGH                              (6)
#define WAIT_TDSTOP                                (6)

/* Delay function Setting */
#define WAIT_DIV_LOOP_CYCLE                        (5000) /* 4 cycle of 1 loop * 1000(us) */
#define WAIT_OVERHEAD_COUNT                        (4)    /* Overhead is reduced from a loop count.
                                                             overhead loop count = 20 cycle / 4 cycle of 1 loop */
#define MHZ                                        (1000000)
#define KHZ                                        (1000)

/*  flash mode definition (FENTRYR Register setting)*/
#define FENTRYR_DATAFLASH_PE_MODE                  (0xAA80)
#define FENTRYR_READ_MODE                          (0xAA00)

#define DATA_FLASH_PE_MAP_ADDRESS                  (0xFE000000)
#define DATA_FLASH_CLEAR_BIT_ACC_TO_PE_ADDRESS     (0xFE0FFFFF)

/*  flash mode definition (FPMCR Register setting)*/
#define DISCHARGE_1                                (0x12)
#define DISCHARGE_2                                (0x92)
#define DATAFLASH_PE_MODE                          (0x10)
#define READ_MODE                                  (0x08)
#define LVPE_MODE                                  (0x40)

/*  operation definition (FCR Register setting)*/
#define FCR_WRITE                                  (0x81)
#define FCR_ERASE                                  (0x84)
#define FCR_BLANKCHECK                             (0x83)
#define FCR_CLEAR                                  (0x00)
#define FLASH_DF_BLOCK_SIZE                        (1024)
#define FLASH_1K                                   (0x400)

#define OPCCR_HIGH_SPEED_MODE                      (0x00)
#define DATAFLASH_PROGRAM_SIZE_MIN                  1
#define DELAY_COUNT1                               15000
#define DELAY_COUNT2                               15000
#define DELAY_COUNT3                               300000
#define BYTES_PASS_ONE_TIME                        200
/*  According to HW Manual  the Max Programming Time for 4 bytes (ROM)
 is 490 us.  This is with a FCLK of 32MHz. The calculation below
 calculates the number of ICLK ticks needed for the timeout delay.
 The 490us number is adjusted linearly depending on the FCLK frequency.
 */
#define WAIT_MAX_DF_WRITE \
((uint32)(374 * (32.0/((Micro__GetClock()->FLASH_Frequency)/1000000)))*((Micro__GetClock()->SYSCLK_Frequency)/1000000))

/*  According to HW Manual  the Max Erasure Time for a 1KB block is
 around 214ms.  This is with a FCLK of 32MHz. The calculation below
 calculates the number of ICLK ticks needed for the timeout delay.
 The 214ms number is adjusted linearly depending on the FCLK frequency.
 */
#define WAIT_MAX_ERASE_DF_1K \
((uint32)(228000 * (32.0/((Micro__GetClock()->FLASH_Frequency)/1000000)))*((Micro__GetClock()->SYSCLK_Frequency)/1000000))
/*  According to HW Manual  the Max Blank Check time for 1 bytes
 (Data Flash) is 16 usec.  This is with a FCLK of 32MHz. The calculation
 below calculates the number of ICLK ticks needed for the timeout delay.
 The 16 usec number is adjusted linearly depending on the FCLK frequency.
 */
#define WAIT_MAX_BLANK_CHECK \
((uint32)(16 * (32.0/((Micro__GetClock()->FLASH_Frequency)/1000000)))*((Micro__GetClock()->SYSCLK_Frequency)/1000000))

typedef enum
{
    FLASH_BUSY = 1,                                   //!< FLASH_BUSY
    FLASH_ERROR_CMD_SEQ,                              //!< FLASH_ERROR_CMD_SEQ
    FLASH_ERROR_PROGRAM,                              //!< FLASH_ERROR_PROGRAM
    FLASH_ERROR_BLANK_CHECK,                          //!< FLASH_ERROR_BLANK_CHECK
    FLASH_COMPLETE,                                   //!< FLASH_COMPLETE
    FLASH_TIMEOUT                                     //!< FLASH_TIMEOUT
} FLASH_STATUS;
typedef enum
{
    DATAFLASH_TASK_FREE, DATAFLASH_TASK_RUNNUNG, DATAFLASH_TASK_STARTUP

} DATAFLASH_TASK_TYPE;
#define DATAFLASH_SIZE          (DATAFLASH_HIGH_LIMIT - DATAFLASH_LOW_LIMIT)
#ifndef DATAFLASH_RELATIVE_ADDRESS
#define DATAFLASH_RELATIVE_ADDRESS              ENABLED
#endif

#define DATAFLASH_PROGRAMING_BLOCK_SIZE         8
#define DATAFLASH_PROGRAMING_LOOPS              4

volatile uint16 Dataflash_Buffer[DATAFLASH_PROGRAMING_LOOPS];
static DATAFLASH_STATE_TYPE DataFlash_Status;
typedef void (*MEM_FLASH_CMD)(volatile uint8 * address ,uint8 ,uint8 );

//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
#if (DATAFLASH_RELATIVE_ADDRESS == DISABLED)
static uint8 ValidDataAddressRange(ADDRESS_TYPE address ,SIZE_TYPE size );
#endif
static FLASH_STATUS DataFlashWrite(ADDRESS_TYPE destination ,uint8 * source ,uint32 bytes );
static FLASH_STATUS DataFlashErase(ADDRESS_TYPE block );
static void DataFlashDelayUs(uint32 us ,uint32 khz );
static void DataFlashWriteFpmcr(uint8 value );
static BOOL_TYPE EnterDataPEMode(void );
static BOOL_TYPE ExitDataPEMode(void );
static void DataFlashStatusClr(void );
static void DataFlashDelay(uint32 loop_cnt );

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method initializes the Data flash module
 *    @details  This method initializes data flash related variables and registers
 */
void DataFlash__Initialize(void )
{
    FLASH.DFLCTL.BIT.DFLEN = 1;     // E2 DataFlash Access enable
    if (1 == FLASH.DFLCTL.BIT.DFLEN)
    {
        NOP();
    }
    DataFlashDelay(DELAY_COUNT1);
    DataFlash_Status = DATAFLASH_STATE_FREE;
}
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method writes data from source (RAM) to destination (Data Flash) as per the size
 *              and returns the response for the write operation
 *    @details  Before proceeding the write operation DataFlash__GetStatus() should be called
 *              which returns the status of the Data Flash Driver
 *    @param    destination : Defines the address of the Data flash where data to be written
 *    @param    source      : Defines the address of RAM from where data to be written to flash
 *    @param    size        : Number of bytes to be written
 *    @return
 *      @retval DATAFLASH_RESPONSE_DONE(0)                  : If the write command is accepted
 *      @retval DATAFLASH_RESPONSE_WRITE_ERROR(3)           : If the DataFlash write error occurs
 *      @retval DATAFLASH_RESPONSE_ERROR_OUT_OF_RANGE(4)    : If the requested memory is out of range
 */
DATAFLASH_RESPONSE_TYPE DataFlash__Write(ADDRESS_TYPE destination ,uint8 * source ,SIZE_TYPE size )
{
	MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();
    DATAFLASH_RESPONSE_TYPE response = DATAFLASH_RESPONSE_ERROR_OUT_OF_RANGE;
    FLASH_STATUS status;

    if (DataFlash_Status == DATAFLASH_STATE_ERROR)
    {
        FLASH.FRESETR.BIT.FRESET = 1;
        FLASH.FRESETR.BIT.FRESET = 0;
        FLASH.DFLCTL.BIT.DFLEN = 1;
        DataFlash_Status = DATAFLASH_STATE_FREE;
    }

    if(size == 0)
    {
    	response = DATAFLASH_RESPONSE_INVALID_SIZE;
    }
    else
    #if (DATAFLASH_RELATIVE_ADDRESS == ENABLED)
        if (((uint32) source >= RAM_LOW_LIMIT ) && (((uint32) source + (uint32) size - (uint32) 1) <= RAM_HIGH_LIMIT )
        && ((destination + size - 1) <= DATAFLASH_SIZE))
        {
            destination += DATAFLASH_LOW_LIMIT;
    #else
        if ((ValidDataAddressRange(destination, size)&&((uint32)source >= RAM_LOW_LIMIT) && ((uint32)source + (uint32)size)<= RAM_HIGH_LIMIT -(uint32)1 ))
        {
    #endif
        if (DataFlash_Status != DATAFLASH_STATE_BUSY)
        {
            MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
            DataFlash_Status = DATAFLASH_STATE_BUSY;
            status = DataFlashWrite(destination, source, size); /* Set the start and end and do first write */

            if (status != FLASH_COMPLETE)
			{
				response = DATAFLASH_RESPONSE_WRITE_ERROR;
				DataFlash_Status = DATAFLASH_STATE_ERROR;
			}

			if (response != DATAFLASH_RESPONSE_WRITE_ERROR)
			{
				response = DATAFLASH_RESPONSE_DONE;
				DataFlash_Status = DATAFLASH_STATE_FREE;
			}
	        MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();
        }
        else
        {
            response = DATAFLASH_RESPONSE_ERROR_BUSY;
        }
    }
    return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method reads data from source (Data Flash) and copies to destination (RAM) as per the size
 *              and returns the response for the read operation
 *    @param    destination : Defines the address of the RAM where data to copied
 *    @param    source      : Defines the address of Data Flash from where data to be read
 *    @param    size        : Number of bytes to be read
 *    @return
 *      @retval DATAFLASH_RESPONSE_DONE(0)                 : Read operation is performed successfully
 *      @retval DATAFLASH_RESPONSE_ERROR_OUT_OF_RANGE(4)   : If the requested memory is out of range
 */
DATAFLASH_RESPONSE_TYPE DataFlash__Read(uint8 * destination ,ADDRESS_TYPE source ,SIZE_TYPE size )
{
    DATAFLASH_RESPONSE_TYPE response;
    SIZE_TYPE count;
    volatile uint8 * ptrd;
    response = DATAFLASH_RESPONSE_ERROR_OUT_OF_RANGE;
    DataFlash_Status = DATAFLASH_STATE_FREE;
    count = 0;
    ptrd = NULL;
    #if (DATAFLASH_RELATIVE_ADDRESS == ENABLED)
        if (((uint32) destination >= RAM_LOW_LIMIT )
        && (((uint32) destination + (uint32) size - (uint32) 1) <= RAM_HIGH_LIMIT )
        && ((source + size - 1) <= DATAFLASH_SIZE))
        {

            source += DATAFLASH_LOW_LIMIT;
    #else
            if ((ValidDataAddressRange(source, size)))
            {
    #endif
        if (DataFlash_Status != DATAFLASH_STATE_BUSY)
        {
            DataFlash_Status = DATAFLASH_STATE_BUSY;
            ptrd = (volatile uint8 *) source;
            for (count = 0; count < size; count++, ptrd++)
            {
                destination[count] = *ptrd;
            }
            response = DATAFLASH_RESPONSE_DONE;
            DataFlash_Status = DATAFLASH_STATE_FREE;
        }
        else
        {
            response = DATAFLASH_RESPONSE_ERROR_BUSY;
        }
    }

    return (response);
}
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method fills the Data Flash with specific value as per the size and returns the response of fill operation
 *    @details  This method fills the specific no of bytes of data into the Data Flash with specific value.
 *              Destination address is starting address of data flash where specific value to be filled.
 *              It returns the Data flash response for write operation
 *    @param    destination : Defines the address of the Data flash where data to be written
 *    @param    size        : Number of bytes to be written
 *    @param    value       : Defines the specific value which should be filled into Data Flash
 *    @return   enum DATAFLASH_RESPONSE_TYPE
 *      @retval DATAFLASH_RESPONSE_DONE(0)                 : If the write operation is complete.
 *      @retval DATAFLASH_RESPONSE_WRITE_ERROR(3)          : If the write operation is unsuccessful.
 *      @retval DATAFLASH_RESPONSE_ERROR_OUT_OF_RANGE(4)   : If the requested memory is out of range
 */
#if (FILL_DATA_FEATURE == ENABLED)
DATAFLASH_RESPONSE_TYPE DataFlash__Fill(ADDRESS_TYPE destination ,SIZE_TYPE size ,uint8 value )
{
    DATAFLASH_RESPONSE_TYPE response;
    uint8 data_buffer[BYTES_PASS_ONE_TIME];
    uint8 count;
    SIZE_TYPE partial_size;
    #if (DATAFLASH_RELATIVE_ADDRESS == ENABLED)
        if ((destination + size - 1) <= DATAFLASH_SIZE)
        {
    #else
        if (ValidDataAddressRange(destination, size))
        {
    #endif
            while (size > BYTES_PASS_ONE_TIME)
            {
                partial_size = BYTES_PASS_ONE_TIME;
                size = size - BYTES_PASS_ONE_TIME;

                for (count = 0; count < partial_size; count++)
                {
                    data_buffer[count] = value;
                }

                response = DataFlash__Write(destination, data_buffer, partial_size);
                destination += BYTES_PASS_ONE_TIME;
            }

            for (count = 0; count < size; count++)
            {
                data_buffer[count] = value;
            }

            response = DataFlash__Write(destination, data_buffer, size);
        }

    return (response);
}
#endif
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method performs erase/format operation
 *    @details  This method erases a specific block of memory
 *    @param    page_init : starting address from where erase operation is performed
 *    @return   enum DATAFLASH_RESPONSE_TYPE
 *      @retval DATAFLASH_RESPONSE_ACCEPTED(1)            : If the write operation is accepted.
 *      @retval DATAFLASH_RESPONSE_ERROR_BUSY(2)          : If the write operation is unsuccessful.
 *      @retval DATAFLASH_RESPONSE_ERROR_OUT_OF_RANGE(4)  : If the requested memory is out of range
 */
DATAFLASH_RESPONSE_TYPE DataFlash__FormatPage(ADDRESS_TYPE page_init )
{
    DATAFLASH_RESPONSE_TYPE response;
    FLASH_STATUS status;
    status = FLASH_COMPLETE;
    response = DATAFLASH_RESPONSE_ACCEPTED;
    MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();

    if (DataFlash_Status == DATAFLASH_STATE_ERROR)
    {
        FLASH.FRESETR.BIT.FRESET = 1;
        FLASH.FRESETR.BIT.FRESET = 0;
        FLASH.DFLCTL.BIT.DFLEN = 1;
        DataFlash_Status = DATAFLASH_STATE_FREE;
    }
    
    if (DataFlash_Status != DATAFLASH_STATE_BUSY)
    {
        MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
        DataFlash_Status = DATAFLASH_STATE_BUSY;
        #if (DATAFLASH_RELATIVE_ADDRESS == ENABLED)
            page_init = page_init + DATAFLASH_LOW_LIMIT;
        #endif
        status = DataFlashErase(page_init);
        if (status == FLASH_COMPLETE)
        {
            response = DATAFLASH_RESPONSE_DONE;
            DataFlash_Status = DATAFLASH_STATE_FREE;

        }
        else
        {
            response = DATAFLASH_RESPONSE_WRITE_ERROR;
            DataFlash_Status = DATAFLASH_STATE_ERROR;
        }
        MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();
    }
    else
    {
        response = DATAFLASH_RESPONSE_ERROR_BUSY;
   }
    return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      DataFlash Handler handled the background operation for Write Data and Format page.
 *  @details    This procedure shall be executed every 1ms.
 */
void DataFlash__Handler(void )
{

}
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method provides status of Data flash whether busy/free/error
 *    @details  This method returns the current state of the Data flash module
 *    @return   enum DATAFLASH_STATE_TYPE
 *      @retval DATAFLASH_STATE_BUSY    : Data Flash is busy
 *      @retval DATAFLASH_STATE_FREE    : Data Flash is free for read write
 *      @retval DATAFLASH_STATE_ERROR   : Data Flash error while write
 */
DATAFLASH_STATE_TYPE DataFlash__GetStatus(void )
{
    return (DataFlash_Status);

}

////=====================================================================================================================
////-------------------------------------- Private Functions ------------------------------------------------------------
////=====================================================================================================================
//
//
#if (DATAFLASH_RELATIVE_ADDRESS == DISABLED)
//--------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method  checks the valid address range of the Data Flash memory
 *    @details  This method should be called when need to do read / write operation
 *              in order to avoid unintentional read / write operation
 *    @return   uint8
 *      @retval TRUE: Data flash limit is within the range     (DATAFLASH_LOW_LIMIT & DATAFLASH_HIGH_LIMIT)
 *      @retval FALSE : Data flash limit is outside the range  (DATAFLASH_LOW_LIMIT & DATAFLASH_HIGH_LIMIT)
 */
static uint8 ValidDataAddressRange(ADDRESS_TYPE address ,SIZE_TYPE size )
{
    uint8 response;

    response = FALSE;

    if ((address >= DATAFLASH_LOW_LIMIT ) && ((address + size - 1) <= DATAFLASH_HIGH_LIMIT ))
    {
        response = TRUE;
    }

    return (response);
}
#endif
/**
 *    @brief    This method  checks the valid address range of the Flash memory & actual writing the flash memory
 *    @details  This method  must call from Flash__Write when need to do write operation
 *    @return   FLASH_STATUS
 *      @retval FLASH_COMPLETE          : Write operation is performed successfully
 *      @retval FLASH_ERROR_CMD_SEQ     : Write operation is not performed successfully
 */
FLASH_STATUS DataFlashWrite(ADDRESS_TYPE destination ,uint8 * source ,uint32 bytes )
{
    uint32 loop_cnt;
    FLASH_STATUS status;
    uint32 write_count;
    uint32 dest_addr_index;
    volatile uint32 wait_cnt;
    loop_cnt = WAIT_MAX_DF_WRITE;
    status = FLASH_COMPLETE;

    if (EnterDataPEMode() != TRUE)
    {
        status = FLASH_ERROR_PROGRAM;
    }
    else if (FLASH.FENTRYR.WORD == 0x0080)
    {
        dest_addr_index = (destination | DATA_FLASH_PE_MAP_ADDRESS) & DATA_FLASH_CLEAR_BIT_ACC_TO_PE_ADDRESS; // Conversion to the P/E address from the read address
        write_count = bytes / DATAFLASH_PROGRAM_SIZE_MIN;
        FLASH.FASR.BIT.EXS = 0;

        /* Write start address setting - it will be updated writing contiguous areas */
        FLASH.FSARH = (uint16) ((dest_addr_index >> 16));
        FLASH.FSARL = (uint16) (dest_addr_index & 0xFFFF);
        FLASH.FWB3 = (uint16) 0x0000;
        FLASH.FWB2 = (uint16) 0x0000;
        FLASH.FWB1 = (uint16) 0x0000;
        do
        {
            SERVICE_WATCHDOG();

            // Write data setting
            FLASH.FWB0 = (uint16) (*source);
            wait_cnt = loop_cnt;

            // Execute Write command
            FLASH.FCR.BYTE = FCR_WRITE;

            while(1 != FLASH.FSTATR1.BIT.FRDY)
            {
                // Check that execute command is completed.
                // Wait until FRDY is 0 unless timeout occurs.
                wait_cnt--;

                if (wait_cnt <= 0)
                {
                    // if FRDY is not set to 1 after max timeout, return error
                    status = FLASH_TIMEOUT;
                    write_count = 0;
                    break;
                }
            }

            // Clear FCR register
            wait_cnt = loop_cnt;
            FLASH.FCR.BYTE = FCR_CLEAR;

            while (0 != FLASH.FSTATR1.BIT.FRDY)
            {
                // Check that execute command is completed.
                // Wait until FRDY is 1 unless timeout occurs.
                wait_cnt--;

                if (wait_cnt <= 0)
                {
                    // if FRDY is not set to 1 after max timeout, return error
                    status = FLASH_TIMEOUT;
                    write_count = 0;
                    break;
                }
            }

            if ((status == FLASH_TIMEOUT) ||
				(0 != FLASH.FSTATR0.BIT.ILGLERR) ||
				(0 != FLASH.FSTATR0.BIT.BCERR))
            {
                FLASH.FRESETR.BIT.FRESET = 1;
                FLASH.FRESETR.BIT.FRESET = 0;
                write_count = 0;
                status = FLASH_ERROR_PROGRAM;
            }
            else
            {
                source += 1;
                write_count--;
			}

        }
        while (write_count > 0);
	}

    if (ExitDataPEMode() != TRUE)
    {
        FLASH.FRESETR.BIT.FRESET = 1;
        FLASH.FRESETR.BIT.FRESET = 0;
		status = FLASH_ERROR_PROGRAM;
    }

    return (status);
}
//--------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method perform actual erasing the flash memory
 *    @details  This method  calls from Flash__Erase()
 *    @return   FLASH_STATUS
 *      @retval FLASH_COMPLETE          : erase operation is performed successfully
 *      @retval FLASH_ERROR_CMD_SEQ     : erase operation is not performed successfully
 *      @retval FLASH_ERROR_PROGRAM     : enter in command mode have an error
 */
FLASH_STATUS DataFlashErase(ADDRESS_TYPE block )
{
    uint32 loop_cnt;
    FLASH_STATUS result;
    volatile uint32 wait_cnt;
    uint32 start_addr;
    uint32 end_addr;
    // Select User Area
    result = FLASH_ERROR_PROGRAM;
    loop_cnt = WAIT_MAX_ERASE_DF_1K;

    if (EnterDataPEMode() != TRUE)
    {
        result = FLASH_ERROR_PROGRAM;
    }
    else if (FLASH.FENTRYR.WORD == 0x0080)
    {
        start_addr = (block | DATA_FLASH_PE_MAP_ADDRESS) & DATA_FLASH_CLEAR_BIT_ACC_TO_PE_ADDRESS; // Conversion to the P/E address from the read address
        end_addr = (((block + FLASH_DF_BLOCK_SIZE)| DATA_FLASH_PE_MAP_ADDRESS) & DATA_FLASH_CLEAR_BIT_ACC_TO_PE_ADDRESS) - 1;
        wait_cnt = loop_cnt;
        FLASH.FASR.BIT.EXS = 0;

        FLASH.FSARH = (uint16) ((start_addr >> 16));
        FLASH.FSARL = (uint16) (start_addr & 0xFFFF);

        // Erase end address setting
        FLASH.FEARH = (uint16) ((end_addr >> 16));
        FLASH.FEARL = (uint16) (end_addr & 0xFFFF);

        // Execute Erase command
        FLASH.FCR.BYTE = FCR_ERASE;
        DataFlashDelay(DELAY_COUNT2);

		//Refresh the watchdog
		SERVICE_WATCHDOG();

		while (1 != FLASH.FSTATR1.BIT.FRDY)
		{
			// Check that execute command is completed.
			// Wait until FRDY is 0 unless timeout occurs.
			wait_cnt--;

			if (wait_cnt <= 0)
			{
				// if FRDY is not set to 1 after max timeout, return error
				result = FLASH_TIMEOUT;
			}

		}

		// Clear FCR register
        wait_cnt = loop_cnt;
		FLASH.FCR.BYTE = FCR_CLEAR;

		// 0 != is correct
		while (0 != FLASH.FSTATR1.BIT.FRDY)
		{
			// Check that execute command is completed.
			// Wait until FRDY is 1 unless timeout occurs.
			wait_cnt--;

			if (wait_cnt <= 0)
			{
				// if FRDY is not set to 1 after max timeout, return error
				result = FLASH_TIMEOUT;
			}
		}

		if ((result == FLASH_TIMEOUT) ||
			(0 != FLASH.FSTATR0.BIT.ILGLERR) ||
			(0 != FLASH.FSTATR0.BIT.ERERR))
		{
			FLASH.FRESETR.BIT.FRESET = 1;
			FLASH.FRESETR.BIT.FRESET = 0;
			if(result != FLASH_TIMEOUT)
			{
				result = FLASH_ERROR_CMD_SEQ;
			}
		}
		else
		{
			result = FLASH_COMPLETE;
		}
    }

	if (ExitDataPEMode() != TRUE)
	{
		FLASH.FRESETR.BIT.FRESET = 1;
		FLASH.FRESETR.BIT.FRESET = 0;
		result = FLASH_ERROR_PROGRAM;
	}
    return (result);
}
//--------------------------------------------------------------------------------------------------------------------------------------------
/**
 * @brief This method moves the FLASH to programming mode.
 * @return TRUE means programming mode engaged, FALSE means fail entering in programming mode.
 */
 BOOL_TYPE EnterDataPEMode(void )
{
    uint32 loop_cnt;
    BOOL_TYPE response = TRUE;
    FLASH.FENTRYR.WORD = FENTRYR_DATAFLASH_PE_MODE;
    if (OPCCR_HIGH_SPEED_MODE == SYSTEM.OPCCR.BIT.OPCM)   //TODO make changes As per RX24T
    {
        DataFlashWriteFpmcr(DATAFLASH_PE_MODE);
    }
    else
    {
        DataFlashWriteFpmcr(DATAFLASH_PE_MODE | LVPE_MODE);
    }
    FLASH.FISR.BIT.PCKA = ((Micro__GetClock()->FLASH_Frequency) / MHZ) - 1;
    return (response);
}
//--------------------------------------------------------------------------------------------------------------------------------------------
/**
 * @brief Exiting from programming mode
 */
BOOL_TYPE ExitDataPEMode(void )
{
    BOOL_TYPE response = FALSE;

    if (FLASH.FENTRYR.WORD == 0x0080)
    {
        DataFlashWriteFpmcr(READ_MODE);
        DataFlashDelayUs(WAIT_TMS_HIGH, ((Micro__GetClock()->SYSCLK_Frequency) / KHZ));
        FLASH.FENTRYR.WORD = FENTRYR_READ_MODE;
        DataFlashDelay(DELAY_COUNT1);
        while (0x0000 != FLASH.FENTRYR.WORD)
        {
            // Confirm that the written value can be read correctly
        }
        response = TRUE;
    }
    return (response);
}
//--------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    Function that specifies the execution time
 *    @details  The number of loops is calculated based on the execution time (µs)
 *              and the sytem clock (ICLK) frequency, and the intrinsic function
 *              that specifies the number of loops is called.
 *    @param us  : Execution time
 *    @param khz : ICLK frequency when calling the function
 */
void DataFlashDelayUs(uint32 us ,uint32 khz )
{
    uint32 loop_cnt; // Argument of R_DELAY function
    // Calculation of a loop count
    loop_cnt = us * khz;
    loop_cnt = (loop_cnt / WAIT_DIV_LOOP_CYCLE);      // Division about cycle of 1 loop
    loop_cnt = loop_cnt - WAIT_OVERHEAD_COUNT;         // Overhead is reduced from a loop count.

    //Refresh the watchdog
    SERVICE_WATCHDOG();

    while (loop_cnt > 0)
    {
        asm("NOP");
        asm("NOP");
        asm("NOP");
        asm("NOP");
        asm("NOP");
        loop_cnt--;
    }

    //Refresh the watchdog
    SERVICE_WATCHDOG();
}
//--------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    Setting the FPMCR register
 *    @details  Specifies the argument set to the FPMCR register by the program sequence.
 *    @param     value     : Setting value for the FPMCR register
 */
void DataFlashWriteFpmcr(uint8 value )
{
    FLASH.FPR = 0xA5;
    FLASH.FPMCR.BYTE = value;
    FLASH.FPMCR.BYTE = (uint8) ~value;
    FLASH.FPMCR.BYTE = value;
    if (value == FLASH.FPMCR.BYTE)
    {
        NOP();
    }
}
//--------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    Used for giving delay
 *    @details  Flash takes some time for write and erase so  this function is using for giving delay
 *    @param    loop_cnt  :this variable contains how many times the loop will run
 */
void DataFlashDelay(uint32 loop_cnt )
{
    while (loop_cnt > 0)
    {
        loop_cnt--;
    }
}
