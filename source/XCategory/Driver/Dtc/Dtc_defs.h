/**
 *  @file       Dtc_defs.h
 *  @brief      Contains controller specific definition for RX62D
 *
 *---------------------------------------------------------------------------------------------------------------------
 *------------------- Copyright 2011.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL ---------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
#ifndef DTC_DEFS_H_
#define DTC_DEFS_H_

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
typedef struct
{
    uint8 reserved1;
    uint8 reserved2;
    uint8 MRB;
    uint8 MRA;
    uint32 SAR;
    uint32 DAR;
    uint16 CRB;
    uint16 CRA;
} DTC_DESCRIPTOR_TYPE;

typedef  enum_dtce_t DTC_PERIPHERAL_TYPE;

#endif // DTC_DEFS_H_
