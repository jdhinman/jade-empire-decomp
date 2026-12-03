// Function: je_crt_00458190
// Address:  0x00458190 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:40:26.843Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00458190
/*
 * Notes:
 * Constructor-shape vptr setter in the CRT-region TU (stream/allocator class style). Anchors the owning class vtable; call only at construction time.
 */

#include "je_common.h"

extern uint8_t g_meta_458190[8];

struct Vptr_458190 {
    void* vptr;
    void sub_458190();
};

void Vptr_458190::sub_458190()
{
    vptr = (void*)&g_meta_458190;
}
