// Function: je_game_004ae330
// Address:  0x004ae330 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:49:18.642Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ae330
/*
 * Notes:
 * Purpose: Releases a dynamically allocated array of heap-allocated pointers and resets the array pointer on the owning game-logic object (je_game_004ae330 / sub_004ae330). Struct Offsets: `0x190` (`m_items`, `void**`) holds the base pointer to the array of element pointers; `0x194` (`m_unk194`, 4 bytes) sits between the pointer and count (unused here, consistent with a capacity or state field); `0x198` (`m_count`, signed `int32_t`) stores the active element count. ABI & Codegen: Non-static `__thiscall` member function (`this` in `ECX`, saved in `ESI`, 0 stack args, callee `ret`). `je_crt_006b2306` is declared `extern "C" void __cdecl je_crt_006b2306(void*) throw()` so MSVC 2003 emits `push`/`call`/`add esp,4` without SEH frames (`fs:0x0`). With `/O2`, `for (int32_t i = 0; i < m_count; ++i)` produces the exact `xor edi,edi`, signed `jle`/`jl` loop, `lea esp,[esp+0x0]` 16-byte loop alignment, and per-iteration reload of `[esi+0x190]` and `[esi+0x198]` due to potential aliasing across the call. Edge Cases: Returns immediately when `m_items` (`[esi+0x190]`) is null. If `m_items` is non-null and `m_count <= 0`, skips the element loop and still frees `m_items` before clearing `[esi+0x190]` to `0` (`m_count` at `0x198` is left unmodified).
 */

#include "je_common.h"

extern "C" void __cdecl je_crt_006b2306(void* ptr) throw();

struct CGameLogicList {
    uint8_t pad_000[0x190];
    void** m_items;
    uint32_t m_unk194;
    int32_t m_count;

    void sub_004ae330();
};

void CGameLogicList::sub_004ae330() {
    if (m_items != 0) {
        for (int32_t i = 0; i < m_count; ++i) {
            je_crt_006b2306(m_items[i]);
        }
        je_crt_006b2306(m_items);
        m_items = 0;
    }
}
