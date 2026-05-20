/* Copyright 2016-2017 IAR Systems AB. */

#ifndef __IAR_DEBUG_HEAP_INTERNAL__
#define __IAR_DEBUG_HEAP_INTERNAL__

#include <ysizet.h>   /* for size_t */
#include <yvals.h>    /* for locks */

/* Locking mechanisms (PRE must return 0) */
#define PREACTION(M)  (__iar_Locksyslock_Malloc(), 0)
#define POSTACTION(M) __iar_Unlocksyslock_Malloc()

#include "__dbg_rtc_report.h"

#ifndef __RTC_FUNCTION_ATTRIBUTES__
#define __RTC_FUNCTION_ATTRIBUTES__
#endif // !__RTC_FUNCTION_ATTRIBUTES__

typedef enum { kMallocAllocated = 0, /* allocated by malloc */
               kNewAllocated,        /* allocated by new    */
               kNewArrayAllocated,   /* allocated by new[]  */
               kDelayed              /* delayed element */
} DhAllocType;

#define GUARD_SIZE (4)
#define FILL_SIZE  (4)
#define HEADER_ALIGNMENT (8)
#define CRC_SIZE   (2)

#define kHeaderUnits     (  sizeof(struct heap_info_block) / HEADER_ALIGNMENT \
                          + sizeof(struct heap_info_block) % HEADER_ALIGNMENT)
#define kHeaderSize      (kHeaderUnits * HEADER_ALIGNMENT)
#define kFooterUnits     (1)
#define kFooterSize      (kFooterUnits * HEADER_ALIGNMENT)
#define kAdditionalSpace (kHeaderSize + kFooterSize)

/* *************************************************************************

   size is either 32 or 64 bits

   4 x size bits of header data

 size bits     address of caller
  2-bit        allocation type
 size-2 bits   block ID-number
  1-bit        flag to mark block as ignored by leak checker
  1-bit        flag to mark block as queued by leak checker
 size-2 bits   offset to footer
 16-bit        half guard (stores crc16 for above)
 16-bit        half guard

  Payload (8-byte aligned), pointer returned to user points here

  X bits       payload

 32-bits        guard (at least 4 bytes, but looped until the end of the block,
                       the guard is not aligned, size can be unaligned)
  Y bits        guard looped

  2 x 32 bits of footer data (possibly more due to dlmalloc internal strucutre)

   ************************************************************************* */

#pragma language=save
#pragma language=extended

typedef struct heap_info_block
{
  /* all but 2 bits, 30 for 32-bit size_t, 62 for 64-bit */
  #define AB2B (sizeof(size_t) * 8 - 2)
  size_t      caller_address;          /* who allocated this? */
  size_t      alloc_type       : 2;    /* malloc, new, new[] or special? */
  size_t      block_id_number  : AB2B; /* id number */
  size_t      leak_ignore_mark : 1;    /* ignored by leak checker */
  size_t      leak_queued      : 1;    /* queued for leak checker */
  size_t      offset_to_footer : AB2B; /* from start of struct, not the payload*/
  char        guard[GUARD_SIZE];
  #undef AB2B
} heap_info_block;

#pragma language=restore

#define LINKER_IMPORT(x,t) extern int __iar_##x; \
                           static __inited t x = (t)(&__iar_##x)

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

size_t __iar_debug_check_dlmalloc_block(void * start,      void * end,
                                        size_t used_bytes, void * arg);

extern void __iar_debug_dlmalloc_inspect_all(size_t(*h)(void*,void *,size_t,void*),void*a);
extern void __iar_debug_dlfree(void *, size_t, DhAllocType, char);

extern size_t __iar_debug_check_heap_integrity(void);
extern size_t __iar_debug_check_heap_integrity_work(size_t ret_addr);

struct malloc_state;
extern int __iar_debug_address_is_ok(struct malloc_state * m, void * addr);
extern size_t __iar_debug_heap_block_size(heap_info_block const * ib);

extern char const * __iar_debug_get_guard(void);

extern size_t __iar_debug_delayed_free_limit(void);
extern size_t __iar_debug_delayed_current_count(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* __IAR_DEBUG_HEAP_INTERNAL__ */
