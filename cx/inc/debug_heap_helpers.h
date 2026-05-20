/* Copyright 2016-2017 IAR Systems AB. */

#ifndef DEBUG_HEAP_HELPERS_H
#define DEBUG_HEAP_HELPERS_H

#include <ysizet.h>   /* for size_t */

/* ********************************************************************** */
/* integrity control functions                                            */
/* ********************************************************************** */

/* check the guards, returns 0 if there was a mismatch, 1 otherwise */
int __iar_debug_heap_check_guard(char const * ptr, char const * end, 
                                 char const * guard);

/* check the guards with an offset, returns 0 if there was a mismatch,
   1 otherwise */
int __iar_debug_heap_check_guard_offset(char const * ptr, char const * end, 
                                        char const * guard, size_t offset);

/* returns 0 if there was a mismatch, 1 otherwise */
int __iar_debug_heap_check_header_guard(char const * ptr, 
                                        char const * guard);

/* returns 0 if a problem was detected, 1 otherwise */

int __iar_debug_heap_verify_block_integrity(heap_info_block const * ib, 
                                            size_t size, 
                                            char const * guard);

/* Sets the check frequency, returns old */
size_t __iar_debug_set_heap_check_frequency(size_t freq);

/* Perform heap check if needed */
void __iar_perhaps_check_heap_integrity(size_t ret_addr);

/* ********************************************************************** */
/* utility functions that have knowledge about the debug heap structures,  
   but know nothing about the underlying heap                             */
/* ********************************************************************** */

/* adjust a pointer to account for bookkepping in a heap block */
void * __iar_dh_add_header_offset(void const * ptr);

/* adjust a pointer to account for bookkepping in a heap block */
void * __iar_dh_subtract_header_offset(void const * ptr);

/* fill a heap block (not the header, the footer or the alignment
   spill at the end) with a specific fill value  */
void __iar_dh_fill_heap_block(heap_info_block * ib, size_t fill_value);

/* fill size bytes in a heap block with a specific fill value */
void __iar_dh_wipe_heap_block(heap_info_block * ib, size_t size, size_t fill_value);

/* set the caller field of the heap block struct */
void __iar_dh_update_caller(void * mem, size_t ret_addr);

/* compute a crc16 checksum on the debug heap part of the block */
unsigned short __iar_dh_crc16(heap_info_block const * ib);

/* compute a crc16 checksum for a block and store it there */
void __iar_dh_store_crc16(heap_info_block * b);

/* compute the checksum for a block and verify it against the stored crc 
   returns 1 if the checksums match, 0 if not */
int __iar_dh_verify_crc16(heap_info_block const * b);


/* ********************************************************************** */
/* functions for the delay list                                           */
/* ********************************************************************** */

/* get the first delayed heap block */
heap_info_block * __iar_dh_get_first_delayed_block(void);

/* return the current max length of the delay list */
size_t __iar_dh_get_delayed_max_length(void);

/* get the next delayed heap block from a heap block in the delayed list */
heap_info_block ** __iar_dh_get_delayed_next_pointer_pointer(heap_info_block*);

/* publically visible */
void __iar_debug_heap_insert_delayed_element(heap_info_block * ib);
heap_info_block * __iar_debug_heap_free_delayed_element(void);


/* ********************************************************************** */
/* utility functions that have no knowledge of the debug heap structure   */
/* ********************************************************************** */

/* store size bytes of val in buf (least significant byte first) */
void __iar_dh_fill_buffer(char * buf, size_t val, size_t size);

/* copy cnt bytes from src (starting on index 0) to dst, reset index
   to 0 every rep bytes */
void __iar_dh_repeating_buffer_copy(char * dst, char const * src, 
                                    size_t cnt, size_t rep);

/* copy cnt bytes from src (starting on a specific offset) to dst,
   reset index to 0 when index rep is reach */
void __iar_dh_repeating_buffer_copy_offset(
  char * dst, char const * src, size_t offset, size_t cnt, size_t rep);

/* fill n 32-bit words and rest (<4) bytes, start must be 4-byte aligned */

void __iar_dh_fill_memory(size_t * start, size_t n, size_t rest, size_t fill);

/* fill n 32-bit words, start must be 4-byte aligned */
void __iar_dh_aligned_fill_memory(size_t * start, size_t n, size_t fill);

/* returns 0 if no missmatch was detected, problem offset+1 otherwise */
size_t __iar_dh_compare_memory(size_t const * start, size_t n, size_t fill);


#endif /* DEBUG_HEAP_HELPERS_H */
