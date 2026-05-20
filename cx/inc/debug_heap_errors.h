/* Copyright 2016-2017 IAR Systems AB. */

#ifndef DEBUG_HEAP_ERRORS_H
#define DEBUG_HEAP_ERRORS_H

#include "iar_debug_heap_internal.h"

struct malloc_state;

/* dlmalloc heap errors

   These are errors that have somehow avoided detection by the IAR debug heap
   but have been caught by dlmalloc's inernal detection. This includes, but is
   not limited to, writes outside the IAR debug heap guards into the bookeeping
   structure of dlmalloc.

   Very little information can be given about such blocks, basically
   just the address.

 */ 
 void __as_heap_corruption(struct malloc_state * m);
 void __as_heap_usage_error(struct malloc_state * m, void * p);

/* dlmalloc debug heap errors */
 
void __as_heap_integrity_violation(heap_info_block const * ib, size_t ret_addr);
void __as_alloc_type_mismatch(heap_info_block const *, size_t);
void __as_write_after_free(heap_info_block const * ib, size_t offset, size_t ret_addr);
void __as_write_unallocated(void * start, size_t offset, size_t ret_addr);
void __as_too_large_allocation(size_t request, size_t ret_addr, size_t limit);
void __as_invalid_heap_object(const void *ptr, size_t ret_addr);
void __as_heap_integrity_multiple_fails(size_t ret_addr, size_t violations);
void __as_heap_integrity_at_limit(size_t ret_addr, size_t limit);
void __as_heap_leak_detected(size_t ret_addr, size_t start, size_t caller, size_t id);
void __as_heap_leak_final(size_t ret_addr, size_t leaks);
void __as_heap_out_of_memory(size_t ret_addr, size_t request, 
                             size_t allocated, size_t allocations);
void __as_realloc_type_mismatch(heap_info_block const *, size_t);
void __as_unable_to_call_leak_check(size_t ret_addr, size_t curr_stack, size_t end_stack);
void __as_leak_check_heap_corrupt(size_t ret_addr);
void __as_heap_single_block_corrupt(heap_info_block const * ib, size_t ret_addr);

typedef struct 
{
  size_t            ret_addr;
  size_t            violations;
} __iar_block_check_info;

size_t __iar_debug_check_dlmalloc_block(void * start,      void * end, 
                                        size_t used_bytes, void * arg);

#endif /* DEBUG_HEAP_ERRORS_H */
