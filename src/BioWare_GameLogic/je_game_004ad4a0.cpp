// Function: je_game_004ad4a0
// Address:  0x004ad4a0 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:00.599Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ad4a0
/*
 * Notes:
 * Compiler-generated MSVC .NET 2003 __thiscall vector deleting destructor (sub_004ad4a0, 87 bytes) for a 436-byte (0x1b4) BioWare_GameLogic.cpp class whose non-virtual destructor is je_game_00468560. ABI and parameters: receives `this` in ECX and an unsigned int bitmask `flags` at [esp+0x8] (callee cleanup `ret 0x4`). Memory layout: for array allocations created by `new[]`, MSVC prepends a 4-byte element count cookie at [this - 0x4] (`esi - 0x4`). Codegen and control flow: tests `flags & 2` (`test bl, 0x2`) to distinguish array teardown from scalar teardown. If bit 1 (`0x2`) is set, it loads the element count from `[esi-0x4]`, computes the allocation base `edi = esi - 0x4`, and calls `__ehvec_dtor` (je_crt_006b2816) with `(this, 0x1b4, count, &~CGameLogicObject)`, then tests `flags & 1` (`test bl, 0x1`) to conditionally call `operator delete` (je_crt_006b2306) on `edi` and returns `edi` in EAX. If bit 1 is clear, it invokes the scalar destructor `je_game_00468560` with `ECX = this`, conditionally frees `this` via `je_crt_006b2306` when `flags & 1` is set, and returns `this` in EAX. Edge cases: `flags=0` destructs in-place without freeing; `flags=1` destructs and frees a scalar object; `flags=2` runs array destructors without freeing the buffer; `flags=3` destructs all elements and frees the `[this-0x4]` allocation. Callers perform the null-pointer check before invoking this thunk.
 */

#include "je_common.h"

struct CGameLogicObject {
    uint8_t m_data[0x1b4];
    ~CGameLogicObject();
};

void sub_004ad4a0_trigger(CGameLogicObject* pArray) {
    delete[] pArray;
}
