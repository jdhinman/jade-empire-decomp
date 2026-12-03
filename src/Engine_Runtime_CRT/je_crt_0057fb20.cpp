// Function: je_crt_0057fb20
// Address:  0x0057fb20 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T15:31:45.552Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057fb20
/*
 * Notes:
 * Refreshes a 64-bit engine timestamp/counter (set via fastcall manager query at global+0xD4, returned edx:eax) into this subsystem object, then clamps a 16-bit-visible counter at +0x538: when below 0xFFFF, the current value is passed to an overflow/flush handler and the field is then set to the 0xFFFF sentinel; when already >= 0xFFFF the flush is skipped entirely. Lastly, if the subsystem registered listeners (signed count at +0x4B4 > 0), the handler m2 is invoked with the caller-supplied argument (event mask / delta). Mods disabling the flush must keep the clamp store inside the branch or event ordering changes; +0x538 at 0xFFFF means counter pinned.
 */

#include "je_common.h"

extern "C" unsigned long long __fastcall get64(void* mgr);

struct BigS {
    uint8_t raw[0x4b4];
    int32_t f4b4;
    uint8_t raw2[0x538 - 0x4b8];
    int32_t f538;

    void set64(unsigned long long v);
    void m1(unsigned v);
    void m2(unsigned v);
    void sub_0057fb20(unsigned arg);
};

struct MgrHolder {
    uint8_t raw[0xd4];
    void* mgr;
};
extern MgrHolder* g_app;

void BigS::sub_0057fb20(unsigned arg)
{
    unsigned long long v = get64(g_app->mgr);
    set64(v);
    if (f538 < 0xffff)
    {
        m1(f538);
        f538 = 0xffff;
    }
    if (f4b4 > 0)
        m2(arg);
}
