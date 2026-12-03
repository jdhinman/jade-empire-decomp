// Function: je_ai_004010a0
// Address:  0x004010a0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:37:26.719Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004010a0
/*
 * Notes:
 * Sets the object vtable pointer at +0 to a fixed static (this is the class constructor emitted as its own symbol). One-shot initialization; calling it on a live object reverts the vptr, which is a classic re-init/polymorphic-downgrade trick for mods. The stored address identifies the vtable block owned by the AI subsystem TU.
 */

#include "je_common.h"

extern uint8_t g_meta_4010a0[8];

struct VptrHolder {
    void* vptr;
    void sub_4010a0();
};

void VptrHolder::sub_4010a0()
{
    vptr = (void*)&g_meta_4010a0;
}
