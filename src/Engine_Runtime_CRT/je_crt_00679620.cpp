// Function: je_crt_00679620
// Address:  0x00679620 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:50:44.059Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00679620
/*
 * Notes:
 * Purpose: Appends a 32-bit element passed by const reference (`const uint32_t&`) to a `CExoArrayList`-style dynamic array, growing capacity when full. Struct offsets on `this` (`ECX` saved in `ESI`): `+0x00` `int32_t num` (current element count), `+0x04` `int32_t array_size` (allocated capacity), `+0x08` `uint32_t* element` (heap buffer). Global assertion path reads `g_pDebug` (static pointer), dereferences `+0x08` to obtain `CDebugHelper*`, and calls `__thiscall` `Assert(0x77c, file, 0)` (`je_res_006531f0`). ABI and codegen rationale: Defining `sub_00679620` as a non-static member function yields MSVC `__thiscall` (`ECX` = `this`, `ret 0x4` cleaning the reference pointer at `[esp+0x8]`). Using the ternary `array_size ? (array_size * 2) : 16` emits `test eax, eax; je +0x4; add eax, eax; jmp +0x5; mov eax, 0x10` before `Allocate` (`je_crt_0066a8b0`), matching all 30 instructions exactly. Edge cases: If `num > array_size`, the assertion fires first; `Allocate` is only invoked when `num == array_size`, after which `element[num]` is written and `num` is incremented by 1.
 */

#include "je_common.h"

struct CDebugHelper {
    void Assert(int32_t line, const char* file, int32_t flags);
};

struct CGlobalDebug {
    int32_t pad0;
    int32_t pad1;
    CDebugHelper* m_pDebug;
};

extern CGlobalDebug* g_pDebug;

class CExoArrayList {
public:
    int32_t num;
    int32_t array_size;
    uint32_t* element;

    void Allocate(int32_t size);
    void sub_00679620(const uint32_t& item);
};

void CExoArrayList::sub_00679620(const uint32_t& item) {
    if (num > array_size) {
        g_pDebug->m_pDebug->Assert(0x77c, "Engine_Runtime_CRT.cpp", 0);
    }
    if (num == array_size) {
        Allocate(array_size ? (array_size * 2) : 16);
    }
    element[num] = item;
    num += 1;
}
