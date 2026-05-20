/*
 * MclSpecificTypes.h
 *
 *  Created on: 13 apr 2018
 *      Author: lab.motori
 */

#ifndef MCLSPECIFICTYPES_H_
#define MCLSPECIFICTYPES_H_
//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "MclBasicTypes.h"


//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

typedef enum CONTROL_MODE
{
    ALIGNMENT = 0,                  // [ 0 ]
    STARTUP_OBSERVER = 1,           // [ 1 ]
    IRP_DETECTION  = 2,             // [ 2 ]
    INJECTION_ALIGNEMT  = 3,        // [ 3 ]
    INJECTION_STARTUP   = 4,        // [ 4 ]
    BEMF_OBSERVER = 5,              // [ 5 ]
    STOPPING = 6,                   // [ 6 ]
    CM_DUMMY  = 255
} CONTROL_MODE_ENUM_TYPE;

typedef union
{
    struct
    {
        uint32 params_loaded               :  1;    //!< parameters are loaded
        uint32 params_ready				   :  1;    //!< parameters are ready to be loaded
        uint32 commutation                 :  1;    //!< Open loop / closed loop commutation
        uint32 speed_sign                  :  1;    //!< if set, negative speed reference
        uint32 startup_failed              :  1;    //!< if set, startup has failed
        uint32 reserved                    : 27;    //!< Reserved bits
    } bit;
    uint32 all;                                     //!< Mcl Flags
} MCL_FLAGS_TYPE;                                   //!< Type containing flags for control specific purposes


typedef struct
{
    MCL_FLAGS_TYPE Flags;
    CONTROL_MODE_ENUM_TYPE Control_Mode;
    float32 Ctrl_Period_Perc;
} MCL_CS_TYPE;



//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================




#endif /* MCLSPECIFICTYPES_H_ */

