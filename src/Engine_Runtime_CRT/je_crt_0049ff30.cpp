// Function: je_crt_0049ff30
// Address:  0x0049ff30 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:40:40.157Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049ff30
/*
 * Notes:
 * Constructor-shape vptr setter; ties this class to its static vtable. Construction-only semantics.
 */

#include "je_common.h"

extern uint8_t g_meta_49ff30[8];

struct Vptr_49ff30 {
    void* vptr;
    void sub_49ff30();
};

void Vptr_49ff30::sub_49ff30()
{
    vptr = (void*)&g_meta_49ff30;
}
