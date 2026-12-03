// Function: je_crt_00473570
// Address:  0x00473570 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:30.356Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00473570
/*
 * Notes:
 * sub_00473570 (VA 0x00473570, 85 bytes) reads a global manager pointer (g_pInner) and fetches its sub-object pointer at offset +0xa0. If the sub-object pointer is null or its non-inline __thiscall check method (je_game_004246d0) returns 0, the function returns -1 (0xFFFFFFFF). Writing the two guard checks as separate early returns matches the middle 'or eax, 0xffffffff; ret' block instead of sinking it to the function tail. After the call, the sub-object pointer at +0xa0 is reloaded from g_pInner, and an inline helper on the FlagWord member at offset +0x11c computes the sub-object address (add eax, 0x11c) and reads its 32-bit word three times without a scalar local variable. MSVC CSEs the repeated dereference into eax, yielding 'test ds:<addr>, eax' and 'and eax, ds:<addr>' followed by unsigned right shift by the selected global shift count. Edge cases: null sub-object or failed check returns -1; bit-test on g_mask1 selects between (g_mask2, g_shift1) and (g_mask3, g_shift2).
 */

#include "je_common.h"

extern uint32_t g_mask1;
extern uint32_t g_mask2;
extern uint32_t g_shift1;
extern uint32_t g_mask3;
extern uint32_t g_shift2;

struct FlagWord {
    uint32_t val;
    uint32_t Decode() const {
        if (val & g_mask1)
            return (val & g_mask2) >> g_shift1;
        return (val & g_mask3) >> g_shift2;
    }
};

struct Sub {
    uint8_t pad[0x11c];
    FlagWord flags;
    int Check();
};

struct Inner {
    uint8_t pad[0xa0];
    Sub* sub;
};

extern Inner* g_pInner;

uint32_t sub_00473570()
{
    Sub* s = g_pInner->sub;
    if (!s)
        return (uint32_t)-1;
    if (!s->Check())
        return (uint32_t)-1;
    return g_pInner->sub->flags.Decode();
}
