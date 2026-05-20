/**
 *  @file       
 *
 *  @brief      Basic description of file contents
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>	
 *
 *  $Header: MicroExt_Defs.h 1.1 2015/01/19 04:03:24EST Manoj  Mane (MANEM) Exp  $
 *
 *  @copyright  Copyright 2014-$Date: 2015/01/19 04:03:24EST $. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef MICROEXT_DEFS_H_
#define MICROEXT_DEFS_H_

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
//Create a lib_init() function, for the C initialization. This function will copy the initial values for
//static and global initialized variables from ROM to RAM, and initialize zero-initialized data to 0
extern void __iar_data_init2(void);
#define RAM_DATA_INITIALIZE()   __iar_data_init2()

#endif // MICROEXT_DEFS_H_


