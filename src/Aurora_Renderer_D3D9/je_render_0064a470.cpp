// Function: je_render_0064a470
// Address:  0x0064a470 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:37:21.400Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a470
/*
 * Notes:
 * Follows the indirection slot at +0x8 of the render object and returns the dword it points at (live value behind an allocation, e.g. shared frame stats block). Object must be constructed with a valid target pointer; no NULL check. Hook to intercept all readers of the pointed-to dword without touching its writer.
 */

#include "je_common.h"

struct IndirectHolder {
    uint8_t pad00[0x8];
    uint32_t* target;
    uint32_t sub_0064a470();
};

uint32_t IndirectHolder::sub_0064a470()
{
    return *target;
}
