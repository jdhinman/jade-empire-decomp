// Function: je_crt_00643570
// Address:  0x00643570 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:39:50.807Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643570
/*
 * Notes:
 * Role & Subsystem:
 * Backward-copying utility routine (`CopyBackwardU32`, VA 0x00643570, 34 bytes) in `Engine_Runtime_CRT.cpp`. It implements a 32-bit word (`uint32_t` / pointer-sized) equivalent of `std::copy_backward`, shifting an overlapping or non-overlapping range `[first, last)` backward into the destination range ending at `dest`. It is called from a 32-bit element vector insertion path (`je_render_00645849`) when shifting existing elements rightward in place without reallocating the backing buffer.
 * 
 * Parameters & Return Value:
 * - `first` (`[esp+0x4]`, `uint32_t*`): Inclusive start pointer of the source range.
 * - `last` (`[esp+0x8]`, `uint32_t*`): Exclusive end pointer of the source range.
 * - `dest` (`[esp+0xC]`, `uint32_t*`): Exclusive end pointer of the destination range.
 * - Returns (`eax`, `uint32_t*`): Pointer to the first written destination element (`dest - (last - first)`), or `dest` unchanged when `first == last`.
 * 
 * Algorithm & Edge Cases:
 * - Copies `last` into a working pointer `cur` and checks `first != cur` before entering the loop. If the range is empty (`first == last`), it skips saving `esi` and returns `dest` immediately.
 * - Otherwise, it preserves `esi` and iterates backward from `cur` down to `first`, pre-decrementing both `cur` and `dest` by 4 bytes per iteration (`*--dest = *--cur`), safely handling overlapping ranges where `dest > last` (e.g., inserting elements into a contiguous array).
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__cdecl`, frame-pointer omitted).
 * - Copying `last` into a local `cur` variable causes MSVC 7.1 to load `last` (`[esp+0x8]`) into `ecx` before loading `first` (`[esp+0x4]`) into `edx`, while preserving `cmp edx, ecx` (`first != cur`) at the loop guard and `cmp ecx, edx` at the loop back-edge.
 */

#include "je_common.h"

uint32_t* CopyBackwardU32(uint32_t* first, uint32_t* last, uint32_t* dest) {
    uint32_t* cur = last;
    while (first != cur) {
        *--dest = *--cur;
    }
    return dest;
}
