// Function: je_crt_00459470
// Address:  0x00459470 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:40:29.473Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459470
/*
 * Notes:
 * Second constructor-shape vptr setter in the same TU; each identifies a distinct class vtable for hierarchy reconstruction.
 */

#include "je_common.h"

extern uint8_t g_meta_459470[8];

struct Vptr_459470 {
    void* vptr;
    void sub_459470();
};

void Vptr_459470::sub_459470()
{
    vptr = (void*)&g_meta_459470;
}
