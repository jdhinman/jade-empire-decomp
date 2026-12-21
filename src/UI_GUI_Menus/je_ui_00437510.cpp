// Function: je_ui_00437510
// Address:  0x00437510 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T00:34:19.642Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00437510
/*
 * Notes:
 * Cumulative prefix-sum helper from the UI/menu translation unit (UI_GUI_Menus.cpp). ABI: __thiscall member method, three stack arguments (float* src, float* dst, int count), callee pops 12 bytes (ret 0xc), ECX (this) is never used. Semantics: dst[0] is assigned src[0] unconditionally before any loop, then for i = 1..count-1, dst[i] = dst[i-1] + src[i]. Edge cases: for count == 0 or count < 0 the early sequence still writes dst[0] = src[0], the unrolled loop is skipped because (count - 1) < 4 is signed, and the tail loop is skipped because 1 >= count, so no other elements are touched. For count in 1..4 only the scalar tail runs. For count >= 5 the main loop runs floor((count-1)/4) times handling four elements per iteration, followed by 0-3 tail elements. Source and destination may alias in principle because the last destination value is reloaded from memory at each unrolled block boundary. Typical engine role: building cumulative offsets or running totals from a list of per-step deltas.
 */

#include "je_common.h"

class CCumulative {
public:
    void Accumulate(float* src, float* dst, int count);
};

void CCumulative::Accumulate(float* src, float* dst, int count)
{
    dst[0] = src[0];
    for (int i = 1; i < count; i++) {
        dst[i] = dst[i - 1] + src[i];
    }
}
