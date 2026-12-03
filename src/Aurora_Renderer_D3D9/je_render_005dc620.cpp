// Function: je_render_005dc620
// Address:  0x005dc620 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:50:37.809Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dc620
/*
 * Notes:
 * Small VC7.1 accessor/mutator thunk matched byte-for-byte. Hook this single-instruction entry to intercept all readers (or the writer, for store thunks) of the underlying field without touching call sites; value semantics are pass-through and the engine relies on single-threaded update ordering here. The contiguous thunk family documents the renderer object/save-state layout offset by offset for modders.
 */

#include "je_common.h"

struct O_05dc620 {
    uint8_t raw[0x4000];
    uint32_t sub_5dc620();
};

uint32_t O_05dc620::sub_5dc620()
{
    return *(const uint32_t *)(raw + 0x80);
}
