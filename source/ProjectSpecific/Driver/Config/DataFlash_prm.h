/**
 *  @file
 *  @brief      Configuration file for the Dataflash Module for RX24T microcontroller
 *
 *
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//-------------------------------------- Include Files ----------------------------------------------------------------
#ifndef DATAFLASH_PRM_H
    #define DATAFLASH_PRM_H

#include "C_Extensions.h"
//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
//=====================================================================================================================
/**
 *    @brief  - Defines the lower and upper limits for EEPROM memory.
 *    @details- RX24T has 8k data Flash memory.In Block configuration each block has 1 K byte memory only.
 *    			Block can be configure upto 8 blocks .( 8*1= 8k)
 * Following table describes the EEPROM memory size for RX62T series of controllers
 * <pre>
 *  ---------------------------------------------
 * | EEPROM Memory | EEPROM Start | EEPROM End   |
 * |     Size      |   Address    |   Address    |
 * |---------------|--------------|--------------|
 * |   8K Bytes    |  0x00100400  |  0x00101FFF  |
 *  ---------------------------------------------
 *  </pre>
 *
 *    @note   - Following are the Examples\n
 *              #define DATAFLASH_LOW_LIMIT     0x00100400
 *              #define DATAFLASH_HIGH_LIMIT    0x00101FFF
 *
 *              Data flash low limit address should start with starting address of any BLOCK address only
 *              example: DATAFLASH_LOW_LIMIT  0x00100400        this menace starting address of BLOCK_1
 *                       DATAFLASH_LOW_LIMIT  0x00100080        this menace starting address of BLOCK_2
 */
//=====================================================================================================================
extern uint32 __DataFlash_Start;
extern uint32 __DataFlash_End;

#define DATAFLASH_LOW_LIMIT     (uint32)(&__DataFlash_Start)          // Flash lower boundary.
#define DATAFLASH_HIGH_LIMIT    (uint32)(&__DataFlash_End)          // Flash upper boundary.

//=====================================================================================================================
/**
 *    @brief  - Enables or disables the system to compile the Fill feature.
 *    @details- Fill feature fills the specific no of bytes of data into the Data Flash with specific value.
 *              Destination address is starting address of data flash where specific value to be filled.
 *
 *    @param  - ENABLED(1) - Enables fill feature
 *              DISABLED(0) – Disables fill feature
 *
 *    @note   - Following are the Examples\n
 *              "#define FILL_DATA_FEATURE   ENABLED"           Enables fill feature
 *              "#define FILL_DATA_FEATURE   DISABLED"          Disables fill feature
 */
//=====================================================================================================================
#define FILL_DATA_FEATURE               DISABLED

//=====================================================================================================================
/**
 *    Macro configures system to work with relative or absolute addresses
 *    ENABLED  -System works with relative address meaning 0x0000 is starting
 *              Address of flash
 *    DISABLED -System works with absolute address means address must be between
 *              DATAFLASH_LOW_LIMIT & DATAFLASH_HIGH_LIMIT
 *
 */
//=====================================================================================================================
#define DATAFLASH_RELATIVE_ADDRESS     ENABLED

//=====================================================================================================================
/**
 *    Macro configures if the system will do blocking writes/format or if it will uses the Background operation mode\n
 *    ENABLED  -The System will perform blocking operations.\n
 *    DISABLED -The system will use the back  ground operation mode, so it doesn't block the system but it requires the
 *    handler to be called every 1ms.
 */
//=====================================================================================================================
#define DATAFLASH_WRITE_BLOCKING_FEATURE    ENABLED

//=====================================================================================================================
/**
 *    @brief  - Defines the Start and End address for RAM memory block.
 *    @details-
 * Following table describes the RAM memory size for RX24T series of controllers
 * <pre>
 *  -------------------------------------------------------------
 * |               |  RAM Memory   |  RAM Memory  |  RAM Memory  |
 * | Rx24T Device  |     Size      |   Address    |   Address    |
 * |---------------|---------------|--------------|--------------|
 * |               |   16K Bytes   |  0x0000 0000 |  0x0000 3FFF |
 * | Rx24T  Device |               |              |              |
 * |---------------|---------------|--------------|--------------|
 * |               |   10K Bytes   |  0x0000 0000 |  0x0000 27FF |
 * | Rx24T  Device |               |              |              |
 * |---------------|---------------|--------------|--------------|
 * </pre>
 *
 *    Note -    Make sure the RAM Memory size from the specified controller data sheet
 *              This macro should be defined if ram size is 64k
 */
//=====================================================================================================================

extern uint32 __RAM_Start;
extern uint32 __RAM_End;

#define RAM_LOW_LIMIT     (uint32)(&__RAM_Start)          // Flash lower boundary.
#define RAM_HIGH_LIMIT    (uint32)(&__RAM_End)          // Flash upper boundary.


//=====================================================================================================================
// Setup for NVData

//=====================================================================================================================
/**
 * @brief definition of minimum page size that can be erased in one operation. This definition refers to a physical dataflash page.
 * @details DataFlash devices allows the system to write once in each position, after that if the system wants to
 * write over a position of memory again, the page that constrains the this memory has to be erase. This parameter defines
 * how big the erasing page is.
 * @note
 * <pre>
 *          For RX62T:                            #define NVDATA_PAGE_FORMAT_SIZE              0x800
 * </pre>
 */
#define NVDATA_PAGE_FORMAT_SIZE                             0x400

//=====================================================================================================================
/**
 * @brief definition of the size of a logical page in the storage device (the logical page is composed of 1 or more physical pages)
 * @details When using Dataflash module over Flash, this configuration has to match the size of a data flash page or multiple of that.
  * The size of a page has to be big enough to hold at least one copy of each segment plus header of each segment
 * (6 bytes including header and CRC).\n
 * For E2prom usage this number is not really used.\n
 * @note
 * <pre>
 *      consider a RX62T as examples..
 *      Each physical page has 0x800 bytes
 *      The microcontroller has 16 pages of 0x800 each.
 *      We can take the first 8 physical pages to compose each logical page.
 *
 *      #define NVDATA_PAGE_FORMAT_SIZE                             0x400
 *      #define NVDATA_PAGE_SIZE                                    (NVDATA_PAGE_FORMAT_SIZE * 8)
 *
 *      In this case the system will consider a big page of the size = (NVDATA_PAGE_FORMAT_SIZE * 8) but when it needs to erase the page it will to
 *      in chunks of 0x400.
 *
 * </pre>
 * <pre>
 *          #define NVDATA_PAGE_SIZE                            (NVDATA_PAGE_FORMAT_SIZE * 3)
 * </pre>
 */
#define NVDATA_PAGE_SIZE                                    (NVDATA_PAGE_FORMAT_SIZE * 3)
#define NVDATA_STATIC_PAGE_SIZE                             (NVDATA_PAGE_FORMAT_SIZE)

#define NVDATA_STATIC_DATA_LOCATION                         (NVDATA_PAGE_SIZE * 2)

//=====================================================================================================================
/**
 * @brief List of initial address of the data storage pages.
 * @details The addresses used here are the addresses accepted by the storage device, When using Eeprom it would be
 * the physical address of the memory within the eeprom.
 * When using DataFlash normally there are two ways: When the DataFlash module is set to operate with relative address
 * it consider that the address always start in 0 and them the DataFlash module takes care of calculate the physical
 * address in the Data Flash memory.
 * If the DataFlash mode is configured not to use relative address them the address here should match the physical
 * address of the Data Flash.
 * @note
 * <pre>
 *          considering 2 pages using relative addressing
 *          #define NVDATA_LOCATION_LIST                                0,NVDATA_PAGE_SIZE
 * </pre>
 */
#define NVDATA_LOCATION_LIST                                0,NVDATA_PAGE_SIZE



#define NVDATA__INITIALIZEDEVICE()                      DataFlash__Initialize()
//=====================================================================================================================
/**
 * @brief Macro that defines the method used to write into the storage system.
 * @details Normally it's a call to NVData__Write or EepromI2c__Write
 * @note
 * <pre>
 *          For RX62T:                      #define NVDATA__WRITE(destination,source,size)              DataFlash__Write(destination,source,size)
 * </pre>
 */
#define NVDATA__WRITE(destination,source,size)              DataFlash__Write(destination,source,size)

//=====================================================================================================================
/**
 * @brief Macro that defines the method used to read from the storage system.
 * @details Normally it's a call to NVData__Read or EepromI2c__Read
 * @note
 * <pre>
 *          For RX62T:                     #define NVDATA__READ(destination,source,size)              DataFlash__Read(destination,source,size)
 * </pre>
 */
#define NVDATA__READ(destination,source,size)               DataFlash__Read(destination,source,size)

//=====================================================================================================================
/**
 * @brief Macro that defines what value is consider that a write or read operation is completed.
 * @note
 * <pre>
 *          For RX62T:                  #define NVDATA_PROCESS_OKAY                                DATAFLASH_RESPONSE_DONE
 * </pre>
 */
#define NVDATA_PROCESS_OKAY                                 DATAFLASH_RESPONSE_DONE

//=====================================================================================================================
/**
 * @brief Macro that defines the condition used to define if the storage device is free (nor performing any writing or reading).
 * @details This define should contains a boolean result, so normally it's defined as a comparison in between 2 elements.
 * @note
 * <pre>
 *          For RX62T:                      #define NVDATA__ISFREE()                                   (DataFlash__GetStatus() != DATAFLASH_STATE_BUSY)
 * </pre>
 */
#define NVDATA__ISFREE()                                    (DataFlash__GetStatus() != DATAFLASH_STATE_BUSY)

//=====================================================================================================================
/**
 * @brief Command used to erase a page of the target device.
 * @details Only required when the storage device doesn't allow the system to overwrite data before the position have been erased.
 * This macro is only used when the directive NVDATA_MEMORY_STRIPING is defined as ENABLED
 * @note
 * <pre>
 *          For RX62T:                     #define NVDATA__PAGEERASE(page_address)                     DataFlash__FormatPage(page_address)
 * </pre>
 */
#define NVDATA__PAGEERASE(page_address)                     DataFlash__FormatPage(page_address)

//=====================================================================================================================
/**
 * @brief Command used to execute the handler of the storage device.
 * @details The handler of the storage device should be called so it performs the actual reading or writing.
 * @note
 * <pre>
 *          For RX62T:          #define NVDATA__DEVICEBLOCKINGHANDLER()                     DataFlash__Handler()
 * </pre>
 */
#define NVDATA__DEVICEBLOCKINGHANDLER()                     DataFlash__Handler()

//=====================================================================================================================
/**
 * @brief Memory alignment is related to the fact that some devices have constrains in terms of the smallest memory cell that allow writing.
 * @details For most device there's no constrains so this directive should be defined as 1. In some cases thre's a constrains which can be
 * managed in the Storage device module like the Cortex microcontroller
 * @note
 * <pre>
 *          For RX62T:                     #define NVDATA_MEMORY_ALIGMENT                              8
 * </pre>
 */
#define NVDATA_MEMORY_ALIGMENT                              8



#endif
