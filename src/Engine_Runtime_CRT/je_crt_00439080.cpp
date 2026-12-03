// Function: je_crt_00439080
// Address:  0x00439080 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:40:22.018Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00439080
/*
 * Notes:
 * Clears the first dword of the object (handle/state slot) to 0. Called during teardown/reset: -1 or stale ids become 0 meaning uninitialized. Void contract: no value returned; pair with the vptr-store thunks that re-init the same class.
 */

#include "je_common.h"

struct ZeroInit_439080 {
    uint32_t field;
    void sub_00439080();
};

void ZeroInit_439080::sub_00439080()
{
    field = 0;
}
