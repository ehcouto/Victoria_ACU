/* RX-specific DLib configuration. */
/* Copyright 2009-2018 IAR Systems AB. */

#ifndef _DLIB_PRODUCT_H
#define _DLIB_PRODUCT_H

/*
 * Use long for time_t, since int may be 16 bits.
 */
#define _DLIB_TIME_USES_LONG 1

#define _DLIB_SMALL_FP_HELPERS 0

/*
 * This is the RX-specific configuration file for DLib.
 *
 * This file is included right after the _DLIB_CONFIG_FILE (like
 * DLib_Config.h) file that the user can use to configure the library.
 * The file DLib_Defaults.h is then included to set up defaults for
 * all configuration variables that haven't got a value.
 */

#ifndef _DLIB_SECTION_ATTR
#if __RWPI__
#define _DLIB_SECTION_ATTR __sbrel
#else
#define _DLIB_SECTION_ATTR
#endif
#endif

#ifndef _DLIB_DATA_ATTR
#if __RWPI__
#define _DLIB_DATA_ATTR _Pragma("type_attribute=__sbrel")
#else
#define _DLIB_DATA_ATTR _Pragma("type_attribute=__data32")
#endif
#endif

#ifndef _DLIB_DATA_ATTR_RO
#define _DLIB_DATA_ATTR_RO _Pragma("type_attribute=__data32")
#endif

#ifndef _DLIB_CONST_ATTR
#define _DLIB_CONST_ATTR _Pragma("type_attribute=__data32")
#endif

/*
 * The "difunc" table contains information about C++ objects that
 * should be dynamically initialized, where each entry in the table
 * represents an initialization function that should be called. When
 * the symbol _DLIB_RXABI_DIFUNC_CONTAINS_OFFSETS is true, each
 * entry in the table is encoded as an offset from the entry
 * location. When false, the entries contain the actual addresses to
 * call.
 */

#define _DLIB_RXABI_DIFUNC_CONTAINS_OFFSETS 0

#define _DLIB_STRTOD_HEX_FLOAT 1

#define _DLIB_ELF_INIT_INTERFACE_VERSION 2
#define _DLIB_ELF_INIT_TABLE_MEMORY __data32
#define _DLIB_ELF_INIT_SOURCE_MEMORY __data32
#define _DLIB_ELF_INIT_DESTINATION_MEMORY __data32
#define _DLIB_ELF_INIT_REGION_COUNT_TYPE unsigned long
#define _DLIB_ELF_INIT_FUNC_RELATIVE_ROM_ADDRESSES 0
#define _DLIB_ELF_INIT_SRC_RELATIVE_ROM_ADDRESSES __ROPI__
#define _DLIB_ELF_INIT_FUNCTION_ATTRIBUTES
#define _DLIB_ELF_INIT_STATIC_BASE_DECLARATION int __dummy
#if __RWPI__
#define _DLIB_ELF_INIT_STATIC_BASE __s_base()
#else
#define _DLIB_ELF_INIT_STATIC_BASE 0
#endif
#if __ROPI__
#define _DLIB_ELF_INIT_COMPUTE_SRC_ADDRESS(X,Y) ((src_ptr_t)__c_base() + (Y))
#define _LOCALE_PLACEMENT_
#define _DLIB_TLS_INIT_DATA_MEM const
#define _ENCODING_NAME_PLACEMENT_
#define _SYSERROR_PLACEMENT_
#define _LGAMMA_PLACEMENT_
#endif


  /* Thread support, library supports threaded variables in a user specified
     memory area, locks on heap and on FILE */
  
#define _TLS_CONST_DEFINITION


#endif /* _DLIB_PRODUCT_H */
