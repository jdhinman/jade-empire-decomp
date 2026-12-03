// Function: je_crt_00457230
// Address:  0x00457230 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:50:50.816Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457230
/*
 * Notes:
 * Purpose: sub_00457230 queries whether a 32-bit feature or state flag at offset +0x194 on the target object (this+0x194, m_flags) is set for the given bit index (0..31), after first consulting the 5-argument __cdecl override helper je_render_00597fd0(addr, addr, 0, 0, 1). Struct layout & ABI: uses __thiscall with `this` passed in ECX (preserved in ESI across the call) and a single 32-bit signed int argument at [esp+0x8] cleaned by callee (`ret 0x4`). The helper je_render_00597fd0 uses __cdecl, pushing 5 dwords cleaned by `add esp, 0x14`. Codegen & edge cases: if je_render_00597fd0 returns non-zero, the method immediately returns 1. Otherwise it validates `bit < 0` (signed `jl`) and `bit >= 32u` (unsigned `jae`, triggered by unsigned right-hand operand or unsigned comparison), returning 0 on out-of-range indices to avoid undefined shift behavior. For valid indices 0..31, `(m_flags & (1 << bit)) != 0` produces `neg eax; sbb eax, eax; neg eax` to normalize the tested bit to 0 or 1.
 */

#include "je_common.h"

extern "C" int __cdecl je_render_00597fd0(const char* a, const char* b, int c, int d, int e);

struct CRuntimeCheck {
    uint8_t pad[0x194];
    uint32_t m_flags;

    int sub_00457230(int bit);
};

int CRuntimeCheck::sub_00457230(int bit) {
    if (je_render_00597fd0("a", "b", 0, 0, 1)) {
        return 1;
    }
    if (bit < 0 || bit >= 32u) {
        return 0;
    }
    return (m_flags & (1 << bit)) != 0;
}
