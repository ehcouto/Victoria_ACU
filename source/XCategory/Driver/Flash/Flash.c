/**
 *    @file
 *    @brief    The Flash GDM module for RX130 implements the Flash Standard
 *              API (Application Programming Interface) for write, read, fill or erase data
 *              from Data Flash of the RX130 family of micro controllers
 *    @details  This module provides the interface to the application
 *              in order to write, read & erase in to the Flash of Rx130
 *
 *    @copyright  Copyright 2016. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "Flash.h"
#include "uc.h"
#include "SRMicro.h"

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
typedef enum
{
    FLASH_BUSY = 1,                                   //!< FLASH_BUSY
    FLASH_ERROR_CMD_SEQ,                              //!< FLASH_ERROR_CMD_SEQ
    FLASH_ERROR_PROGRAM,                              //!< FLASH_ERROR_PROGRAM
    FLASH_ERROR_BLANK_CHECK,                          //!< FLASH_ERROR_BLANK_CHECK
    FLASH_COMPLETE,                                   //!< FLASH_COMPLETE
    FLASH_TIMEOUT                                     //!< FLASH_TIMEOUT
} FLASH_STATUS;

static FLASH_STATE_TYPE Flash_Status;
static uint8			Flash_Pkca;
static uint32			Flash_System_Clock;

/*==== Wait Process definition ====*/
#define WAIT_TDIS                                  (3)
#define WAIT_TMS_MID                               (4)
#define WAIT_TMS_HIGH                              (6)
#define WAIT_TDSTOP                                (6)

/* Delay function Setting */
#define WAIT_DIV_LOOP_CYCLE                        (5000) /* 4 cycle of 1 loop * 1000(us) */
#define WAIT_OVERHEAD_COUNT                        (4)    /* Overhead is reduced from a loop count.
                                                             overhead loop count = 20 cycle / 4 cycle of 1 loop */
#define MHZ                                        (1000000)
#define KHZ                                        (1000)

/*  flash mode definition (FENTRYR Register setting)*/
#define FENTRYR_CODEFLASH_PE_MODE                  (0xAA01)
#define FENTRYR_READ_MODE                          (0xAA00)

/*  flash mode definition (FPMCR Register setting)*/
#define DISCHARGE_1                                (0x12)
#define DISCHARGE_2                                (0x92)
#define CODEFLASH_PE_MODE                          (0x82)
#define READ_MODE                                  (0x08)
#define LVPE_MODE                                  (0x40)

/*  operation definition (FCR Register setting)*/
#define FCR_WRITE                                  (0x81)
#define FCR_ERASE                                  (0x84)
#define FCR_BLANKCHECK                             (0x83)
#define FCR_CLEAR                                  (0x00)

/* Delay counts*/
#define DELAY_COUNT_ONE                            150
#define DELAY_COUNT_TWO                            300
#define DELAY_COUNT_THREE                          1500
#define DELAY_COUNT_FOUR                           25000

/*Clock frequencies used for the micro*/
#define SYSTEM_CLK_FREQUENCY                       80000000
#define FLASH_CLK_FREQUENCY                        20000000

#define OPCCR_HIGH_SPEED_MODE                      (0x00)
#define CODEFLASH_READ_BASE_END_ADDR               (0xFFFFFFFF)
#define CODEFLASH_WRITE_BASE_END_ADDR              (0xFC1FFFFF)
#define CODEFLASH_ADDR_OFFSET                      (CODEFLASH_READ_BASE_END_ADDR - CODEFLASH_WRITE_BASE_END_ADDR)
/*  According to HW Manual (Table 39.50) the Max Programming Time for 8 bytes (ROM)
 is 490 us.  This is with a FCLK of 32MHz. The calculation below
 calculates the number of ICLK ticks needed for the timeout delay.
 The 490us number is adjusted linearly depending on the FCLK frequency.
 */
#define WAIT_MAX_ROM_WRITE \
        ((uint32)(967 * (20.0/((FLASH_CLK_FREQUENCY)/1000000)))*((SYSTEM_CLK_FREQUENCY)/1000000))

/*  According to HW Manual (Table 39.50) the Max Erasure Time for a 2KB block is
 around 214ms.  This is with a FCLK of 32MHz. The calculation below
 calculates the number of ICLK ticks needed for the timeout delay.
 The 214ms number is adjusted linearly depending on the FCLK frequency.
 */
#define WAIT_MAX_ERASE_CF_1K \
        ((uint32)(278100 * (20.0/((FLASH_CLK_FREQUENCY)/1000000)))*((SYSTEM_CLK_FREQUENCY)/1000000))

#define FLASH_PROGRAM_SIZE_MIN                      8
#define FLASH_FENTRYR_TIMEOUT   					4
#define FLASH_CF_BLOCK_SIZE                         (2048)

//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
static BOOL_TYPE ValidAddressRange(FLASH_ADDRESS_TYPE address ,FLASH_SIZE_TYPE size );
__ramfunc void FlashDelayUs(unsigned long us);
__ramfunc static void FlashWriteFpmcr(uint8 value );
__ramfunc static BOOL_TYPE EnterPEMode(void);
__ramfunc static BOOL_TYPE ExitPEMode(void);
__ramfunc static FLASH_STATUS FlashWrite(FLASH_ADDRESS_TYPE destination ,uint32 * source ,FLASH_SIZE_TYPE size );
__ramfunc static FLASH_STATUS FlashErase(FLASH_ADDRESS_TYPE block );
__ramfunc static void FlashDelay(unsigned long loop_cnt );
//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method initializes the flash module
 *    @details  This method initializes flash related variables and registers
 */
void Flash__Initialize(void )
{
    Flash_Status = FLASH_STATE_FREE;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method writes data from source (RAM) to destination (Flash) as per the size
 *              and returns the response for the write operation
 *    @details  Before proceeding the write operation Flash__GetStatus() should be called
 *              which returns the status of the Flash Driver
 *    @param    destination : Defines the address of the flash where data to be written
 *    @param    source      : Defines the address of RAM from where data to be written to flash
 *    @param    size        : Number of bytes to be written
 *    @return
 *      @retval FLASH_RESPONSE_DONE                  		: If the write command is accepted .
 *      @retval FLASH_RESPONSE_WRITE_ERROR           		: If the FLASH write error occurs
 *      @retval DATAFLASH_RESPONSE_ERROR_OUT_OF_RANGE    	: If the requested memory is out of range
 *      @retval FLASH_RESPONSE_INVALID_SIZE					: If Size =0
 *      @retval	FLASH_RESPONSE_ERROR_BUSY					: if commend does not accepted from flash module
 */
FLASH_RESPONSE_TYPE Flash__Write(FLASH_ADDRESS_TYPE destination ,uint8 * source ,FLASH_SIZE_TYPE size )
{
    MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();
    FLASH_RESPONSE_TYPE response;
    FLASH_STATUS status;

    response = FLASH_RESPONSE_ERROR_BUSY;

    if ((size == 0) ||
		(destination & (FLASH_PROGRAM_SIZE_MIN - 1) != 0))
    {
        response = FLASH_RESPONSE_INVALID_SIZE;
    }
    else if (ValidAddressRange(destination, size) != TRUE)
    {
    	response = FLASH_RESPONSE_ERROR_OUT_OF_RANGE;
    }
    else if (Flash_Status != FLASH_STATE_BUSY)
    {
	    if (Flash_Status == FLASH_STATE_ERROR)
	    {
	        FLASH.FRESETR.BIT.FRESET = 1;
	        FLASH.FRESETR.BIT.FRESET = 0;
	    }
        Flash_Status = FLASH_STATE_BUSY;
        Flash_System_Clock = Micro__GetClock()->SYSCLK_Frequency;
        Flash_Pkca = (Micro__GetClock()->FLASH_Frequency / MHZ) - 1;

    	MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
        SERVICE_WATCHDOG();
        status = FlashWrite(destination, (uint32 *) source, size); /* Set the start and end and do first write */
        SERVICE_WATCHDOG();
        MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();

        if (status != FLASH_COMPLETE)
        {
            response = FLASH_RESPONSE_WRITE_ERROR;
            Flash_Status = FLASH_STATE_ERROR;
        }

        if (response != FLASH_RESPONSE_WRITE_ERROR)
        {
            response = FLASH_RESPONSE_DONE;
            Flash_Status = FLASH_STATE_FREE;
        }
    }
    return (response);

}
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method performs erase/format operation
 *    @details  This method erases a specific block of memory
 *    @param    page_init : starting address from where erase operation is performed
 *    @return   enum FLASH_RESPONSE_TYPE
 *      @retval FLASH_RESPONSE_ACCEPTED		          : If the format operation is accepted.
 *      @retval FLASH_RESPONSE_DONE                    : If the format operation is successful.
 *      @retval FLASH_RESPONSE_WRITE_ERROR             : If the format operation is unsuccessful.
 *      @retval FLASH_RESPONSE_ERROR_BUSY              : If the flash module is busy in other operation
 */
FLASH_RESPONSE_TYPE Flash__FormatPage(FLASH_ADDRESS_TYPE page_init )
{
    MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();
    FLASH_RESPONSE_TYPE response;
    FLASH_STATUS status;

    status = FLASH_COMPLETE;
    response = FLASH_RESPONSE_ACCEPTED;

    if (page_init & (FLASH_CF_BLOCK_SIZE - 1)  != 0)
	{
		response = FLASH_RESPONSE_INVALID_SIZE;
	}
    else if(ValidAddressRange(page_init, 1) != TRUE)
    {
    	response = FLASH_RESPONSE_ERROR_OUT_OF_RANGE;
    }
	else if (Flash_Status != FLASH_STATE_BUSY)
    {
	    if (Flash_Status == FLASH_STATE_ERROR)
	    {
	        FLASH.FRESETR.BIT.FRESET = 1;
	        FLASH.FRESETR.BIT.FRESET = 0;
	    }
        Flash_System_Clock = Micro__GetClock()->SYSCLK_Frequency;
        Flash_Pkca = (Micro__GetClock()->FLASH_Frequency / MHZ) - 1;
        Flash_Status = FLASH_STATE_BUSY;
        MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
        SERVICE_WATCHDOG();
        status = FlashErase(page_init);
        SERVICE_WATCHDOG();
        MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();
        if (status == FLASH_COMPLETE)
        {
            response = FLASH_RESPONSE_DONE;
            Flash_Status = FLASH_STATE_FREE;
        }
        else
        {
            response = FLASH_RESPONSE_WRITE_ERROR;
            Flash_Status = FLASH_STATE_ERROR;
        }
    }
    else
    {
        response = FLASH_RESPONSE_ERROR_BUSY;
    }
    return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *
 * @param start_address
 * @param end_address
 * @return
 */
FLASH_RESPONSE_TYPE Flash__Format(FLASH_ADDRESS_TYPE start_address ,FLASH_ADDRESS_TYPE end_address )
{
    FLASH_RESPONSE_TYPE response;
    response = FLASH_RESPONSE_DONE;

	// Flash memory addresses must be 2K-byte aligned
	start_address &= ~(FLASH_CF_BLOCK_SIZE - 1);
	end_address &=  ~(FLASH_CF_BLOCK_SIZE - 1);
	end_address += (FLASH_CF_BLOCK_SIZE - 1);
	while ((start_address < end_address) && (response == FLASH_RESPONSE_DONE))
	{
		response = Flash__FormatPage(start_address);
		start_address += FLASH_CF_BLOCK_SIZE;
	}

    return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief This methoid erases the whole chip defined within the allowed range
 * @return
 */
FLASH_RESPONSE_TYPE Flash__FormatChip(void )
{
    return (Flash__Format(FLASH_LOW_LIMIT, FLASH_HIGH_LIMIT));
}
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method reads data from source (Flash) and copies to destination (RAM) as per the size
 *              and returns the response for the read operation
 *    @param    destination : Defines the address of the RAM where data to copied
 *    @param    source      : Defines the address of Flash from where data to be read
 *    @param    size        : Number of bytes to be read
 *    @return	enum	FLASH_RESPONSE_TYPE
 *      @retval FLASH_RESPONSE_DONE                 	: Read operation is performed successfully
 *      @retval FLASH_RESPONSE_ERROR_OUT_OF_RANGE       : If the requested memory is out of range
 *      @retval FLASH_RESPONSE_ERROR_BUSY 				: If the flash module is busy in other operation
 */
FLASH_RESPONSE_TYPE Flash__Read(uint8 * destination ,FLASH_ADDRESS_TYPE source ,FLASH_SIZE_TYPE size )
{
    FLASH_RESPONSE_TYPE response;
    FLASH_SIZE_TYPE count;
    volatile uint8 * ptrd;

    response = FLASH_RESPONSE_ERROR_OUT_OF_RANGE;
    count = 0;
    ptrd = NULL;
    if ((source >= FLASH_LOW_LIMIT) && ((source + size - 1) <= FLASH_HIGH_LIMIT))
    {
        if (Flash_Status != FLASH_STATE_BUSY)
        {
            Flash_Status = FLASH_STATE_BUSY;
            ptrd = (volatile uint8 *) source;
            for (count = 0; count < size; count++)
            {
                destination[count] = *ptrd;
                ptrd++;
            }
            response = FLASH_RESPONSE_DONE;
            Flash_Status = FLASH_STATE_FREE;
        }
        else
        {
            response = FLASH_RESPONSE_ERROR_BUSY;
        }
    }

    return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method provides status of Flash whether busy/free/error
 *    @details  This method returns the current state of the flash module
 *    @return   enum FLASH_STATE_TYPE
 *      @retval FLASH_STATE_BUSY    : Flash is busy
 *      @retval FLASH_STATE_FREE    : Flash is free for read write
 *      @retval FLASH_STATE_ERROR   : Flash error while write
 */
FLASH_STATE_TYPE Flash__GetStatus(void )
{
    return (Flash_Status);
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================
/**
 *    @brief    This method  checks the valid address range of the Flash memory & actual writing the flash memory
 *    @details  This method  must call from Flash__Write when need to do write operation
 *    @return   FLASH_STATUS
 *      @retval FLASH_COMPLETE			: Write operation is performed successfully
 *      @retval FLASH_ERROR_CMD_SEQ 	: Write operation is not performed successfully
 */
__ramfunc static FLASH_STATUS FlashWrite(FLASH_ADDRESS_TYPE destination ,uint32 * source ,FLASH_SIZE_TYPE bytes )
{
    FLASH_STATUS status;
    FLASH_SIZE_TYPE write_count;
    uint32 dest_addr_index;
    uint32 data_to_write;
    uint8 bytes_to_pad;

    volatile uint32 wait_cnt;
    status = FLASH_ERROR_PROGRAM;

    // Flash memory address must be 8-byte aligned
    if((EnterPEMode() == TRUE) &&
		(FLASH.FENTRYR.WORD == 0x0001))
    {
	    write_count = (bytes + (FLASH_PROGRAM_SIZE_MIN -1)) / FLASH_PROGRAM_SIZE_MIN;
	    bytes_to_pad = (write_count * FLASH_PROGRAM_SIZE_MIN) - bytes;
        dest_addr_index = destination - CODEFLASH_ADDR_OFFSET; /* Conversion to the P/E address from the read address */
        FLASH.FASR.BIT.EXS = 0;
        /* Write start address setting - it will be updated writing contiguous areas */
        FLASH.FSARH = (uint16) (dest_addr_index >> 16);
        FLASH.FSARL = (uint16) (dest_addr_index & 0xFFFF);

        do
        {
    		data_to_write = *source;
    		source++;
    		// Padding last 8 bytes if needed
        	if((bytes_to_pad > 0) &&
				(write_count == 1))
        	{
        		if(bytes_to_pad == 7)
        		{
            		data_to_write |= 0xFFFFFF00;
        		}
        		else if(bytes_to_pad == 6)
        		{
            		data_to_write |= 0xFFFF0000;
        		}
        		else if(bytes_to_pad == 5)
        		{
            		data_to_write |= 0xFF000000;
        		}
        	}
			/// Write data setting
			FLASH.FWB0 = (uint16) (data_to_write & 0xFFFF);
			FLASH.FWB1 = (uint16) (data_to_write >> 16);
    		data_to_write = *source;
    		source++;
    		// Padding last 8 bytes if needed
        	if((bytes_to_pad > 0) &&
				(write_count == 1))
        	{
        		if(bytes_to_pad > 3)
				{
					data_to_write |= 0xFFFFFFFF;
				}
        		else if(bytes_to_pad == 3)
        		{
            		data_to_write |= 0xFFFFFF00;
        		}
        		else if(bytes_to_pad == 2)
        		{
            		data_to_write |= 0xFFFF0000;
        		}
        		else if(bytes_to_pad == 1)
        		{
            		data_to_write |= 0xFF000000;
        		}
        	}
			FLASH.FWB2 = (uint16) (data_to_write & 0xFFFF);
			FLASH.FWB3 = (uint16) (data_to_write >> 16);
			/* Execute Write command */
		    wait_cnt = WAIT_MAX_ROM_WRITE;
			FLASH.FCR.BYTE = FCR_WRITE;

			while(1 != FLASH.FSTATR1.BIT.FRDY)
			{
				/* Check that execute command is completed. */
				/* Wait until FRDY is 0 unless timeout occurs. */
				wait_cnt--;

				if (wait_cnt <= 0)
				{
					/* if FRDY is not set to 1 after max timeout, return error*/
					status = FLASH_TIMEOUT;
					break;
				}
				//status = FLASH_BUSY;
			}

			/* Clear FCR register */
			wait_cnt = WAIT_MAX_ROM_WRITE;
			FLASH.FCR.BYTE = FCR_CLEAR;

			while (0 != FLASH.FSTATR1.BIT.FRDY)
			{
				/* Check that execute command is completed. */
				/* Wait until FRDY is 1 unless timeout occurs. */
				wait_cnt--;

				if (wait_cnt <= 0)
				{
					/* if FRDY is not set to 1 after max timeout, return error*/
					status = FLASH_TIMEOUT;
					break;
				}
			}

			if ((status == FLASH_TIMEOUT) ||
				(0 != FLASH.FSTATR0.BIT.ILGLERR) ||
				(0 != FLASH.FSTATR0.BIT.PRGERR))
			{
				FLASH.FRESETR.BIT.FRESET = 1;
				FLASH.FRESETR.BIT.FRESET = 0;
				if(status != FLASH_TIMEOUT)
				{
					status = FLASH_ERROR_PROGRAM;
				}
				write_count = 0;
			}
			else
			{
				write_count--;
				status = FLASH_COMPLETE;
			}
		}
		while (write_count > 0);
    }

    if (ExitPEMode() != TRUE)
    {
        FLASH.FRESETR.BIT.FRESET = 1;
        FLASH.FRESETR.BIT.FRESET = 0;
		if(status != FLASH_TIMEOUT)
		{
			status = FLASH_ERROR_PROGRAM;
		}
    }

    return (status);
}
//--------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method perform actual erasing the flash memory
 *    @details  This method  calls from Flash__Erase()
 *    @return   FLASH_STATUS
 *      @retval FLASH_COMPLETE			: erase operation is performed successfully
 *      @retval FLASH_ERROR_CMD_SEQ 	: erase operation is not performed successfully
 *      @retval FLASH_ERROR_PROGRAM		: enter in command mode have an error
 */
__ramfunc static FLASH_STATUS FlashErase(FLASH_ADDRESS_TYPE block )
{
    FLASH_STATUS result;
    volatile uint32 wait_cnt;
    uint32 start_addr;
    uint32 end_addr;

    /* Select User Area */
    result = FLASH_ERROR_PROGRAM;
    wait_cnt = WAIT_MAX_ERASE_CF_1K;

    if ((EnterPEMode() == TRUE) &&
		(FLASH.FENTRYR.WORD == 0x0001))
    {
        start_addr = block - CODEFLASH_ADDR_OFFSET; /* Conversion to the P/E address from the read address */
        end_addr = ((block + FLASH_CF_BLOCK_SIZE) - CODEFLASH_ADDR_OFFSET) - 1;
        FLASH.FASR.BIT.EXS = 0;
        FLASH.FSARH = (uint16) (start_addr >> 16);
        FLASH.FSARL = (uint16) (start_addr & 0xFFFF);

        // Erase end address setting
        FLASH.FEARH = (uint16) (end_addr >> 16);
        FLASH.FEARL = (uint16) (end_addr & 0xFFF8);

        // Execute Erase command
        FLASH.FCR.BYTE = FCR_ERASE;

		while(1 != FLASH.FSTATR1.BIT.FRDY)
		{
			/* Check that execute command is completed. */
			/* Wait until FRDY is 0 unless timeout occurs. */
			wait_cnt--;

			if (wait_cnt <= 0)
			{
				/* if FRDY is not set to 1 after max timeout, return error*/
				result = FLASH_TIMEOUT;
				break;
			}
		}

		// Clear FCR register 
		wait_cnt = WAIT_MAX_ERASE_CF_1K;
		FLASH.FCR.BYTE = FCR_CLEAR;

		while(0 != FLASH.FSTATR1.BIT.FRDY)
		{
			// Check that execute command is completed.
			// Wait until FRDY is 0 unless timeout occurs.
			wait_cnt--;

			if (wait_cnt <= 0)
			{
				// if FRDY is not set to 1 after max timeout, return error
				result = FLASH_TIMEOUT;
				break;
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

    if (ExitPEMode() != TRUE)
    {
        FLASH.FRESETR.BIT.FRESET = 1;
        FLASH.FRESETR.BIT.FRESET = 0;
        if(result == FLASH_COMPLETE)
		{
        	result = FLASH_ERROR_PROGRAM;
		}
    }
    return (result);
}

//--------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method  checks the valid address range of the Flash memory
 *    @details  This method should be called when need to do read / write operation
 *              in order to avoid unintentional read / write operation
 *    @return   BOOL_TYPE
 *      @retval TRUE:  flash limit is within the range     (FLASH_LOW_LIMIT & FLASH_HIGH_LIMIT)
 *      @retval FALSE : flash limit is outside the range   (FLASH_LOW_LIMIT & FLASH_HIGH_LIMIT)
 */
static BOOL_TYPE ValidAddressRange(FLASH_ADDRESS_TYPE address ,FLASH_SIZE_TYPE size )
{
    BOOL_TYPE response;
    response = FALSE;
    if ((address >= FLASH_LOW_LIMIT))
    {
        if ((size - 1 + (address) > (uint32) FLASH_HIGH_LIMIT) || (size - 1 + (address) < (uint32) FLASH_LOW_LIMIT)) /* Overflowed */
        {
            response = FALSE;
        }
        else
        {
            response = TRUE;
        }
    }

    return (response);
}
//--------------------------------------------------------------------------------------------------------------------------------------------
/**
 * @brief This method moves the FLASH to programming mode.
 * @return TRUE means programming mode engaged, FALSE means fail entering in programming mode.
 */
__ramfunc static BOOL_TYPE EnterPEMode(void)
{
    BOOL_TYPE response = TRUE;
    FLASH.FENTRYR.WORD = FENTRYR_CODEFLASH_PE_MODE;
    FlashDelay(DELAY_COUNT_THREE);

    FlashWriteFpmcr(DISCHARGE_1);

    // Wait for 2us over (tDIS)
    FlashDelayUs(WAIT_TDIS);

    if (OPCCR_HIGH_SPEED_MODE == SYSTEM.OPCCR.BIT.OPCM)
    {
        FlashWriteFpmcr(DISCHARGE_2);
        FlashWriteFpmcr(CODEFLASH_PE_MODE);

        /* Wait for 5us over (tMS) */
        FlashDelayUs(WAIT_TMS_HIGH);
    }
    else
    {
        FlashWriteFpmcr(DISCHARGE_2 | LVPE_MODE);
        FlashWriteFpmcr(CODEFLASH_PE_MODE | LVPE_MODE);

        /* Wait for 3us over (tMS) */
        FlashDelayUs(WAIT_TMS_MID);
    }

    FLASH.FISR.BIT.PCKA = Flash_Pkca;
    return (response);

}

//--------------------------------------------------------------------------------------------------------------------------------------------
/**
 * @brief Exiting from programming mode
 */
__ramfunc static BOOL_TYPE ExitPEMode(void)
{
    BOOL_TYPE response = FALSE;
    if (FLASH.FENTRYR.WORD == 0x0001)
    {
    	FlashWriteFpmcr(DISCHARGE_2);

        /* Wait for 2us over (tDIS) */
        FlashDelayUs(WAIT_TDIS);

        FlashWriteFpmcr(DISCHARGE_1);
        FlashWriteFpmcr(READ_MODE);

        /* Wait for 5us over (tMS) */
        FlashDelayUs(WAIT_TMS_HIGH);

        FLASH.FENTRYR.WORD = FENTRYR_READ_MODE;

        while (0x0000 != FLASH.FENTRYR.WORD)
        {
            /* Confirm that the written value can be read correctly. */
        }

        response = TRUE;

    }
    return (response);
}
//--------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    Function that specifies the execution time
 *    @details  The number of loops is calculated based on the execution time (μs)
 *              and the sytem clock (ICLK) frequency, and the intrinsic function
 *              that specifies the number of loops is called.
 *    @param us  : Execution time
 *    @param khz : ICLK frequency when calling the function
 */
__ramfunc void FlashDelayUs(unsigned long us)
{
    uint32 loop_cnt;

    /* Calculation of a loop count */
    loop_cnt = us * (Flash_System_Clock / KHZ);
    loop_cnt = (loop_cnt / WAIT_DIV_LOOP_CYCLE); 	// Division about cycle of 1 loop
    loop_cnt = loop_cnt - WAIT_OVERHEAD_COUNT; 		// Overhead is reduced from a loop count.
    FlashDelay(loop_cnt);
}
//--------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    Setting the FPMCR register
 *    @details  Specifies the argument set to the FPMCR register by the program sequence.
 *    @param     value     : Setting value for the FPMCR register
 */
__ramfunc static void FlashWriteFpmcr(uint8 value )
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
__ramfunc static void FlashDelay(unsigned long loop_cnt )
{
    while (loop_cnt > 0)
    {
    	NOP();
    	NOP();
        loop_cnt--;
    }
}
