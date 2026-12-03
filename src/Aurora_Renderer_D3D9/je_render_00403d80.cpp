// Function: je_render_00403d80
// Address:  0x00403d80 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:03:30.370Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403d80
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall reallocation method (VA 0x00403D80, 160 bytes, 1 stack arg `int32_t count`, `ret 0x4`) on the D3D9 renderer object. Manages a heap-allocated array of 16-byte objects (`sizeof(RenderEntry) == 0x10`) stored at `+0xBC` (`m_pEntries`) with its element count stored at `+0xC0` (`m_nEntryCount`). If `count <= 0`, it leaves both fields untouched and returns 0. For `count > 0`, it unconditionally frees the previous buffer via `delete[]` (no element destructor or array cookie, showing `RenderEntry` has a trivial destructor), allocates `count << 4` bytes via `operator new[]`, and constructs elements with the 4-argument `vector constructor iterator` (`je_ai_004010d0`) under an `/EHsc` SEH frame (`fs:0x0`) so an exception from `RenderEntry::RenderEntry()` frees the raw allocation. On allocation failure (`m_pEntries == 0`), `+0xBC` is cleared to null while `+0xC0` retains its prior value and 0 is returned; on success, `+0xC0` is updated to `count` and 1 is returned. Using a single-exit `int32_t result = 0;` pattern triggers `xor ebp, ebp` zero-register hoisting and tail-duplicated epilogues matching MSVC 13.10.3077 `/O2 /EHsc` codegen.
 */

#include "je_common.h"

struct RenderEntry {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    uint32_t m_d;
    RenderEntry();
};

struct AuroraRendererD3D9 {
    uint8_t m_pad00[0xbc];
    RenderEntry *m_pEntries;
    int32_t m_nEntryCount;

    int32_t sub_00403d80(int32_t count);
};

int32_t AuroraRendererD3D9::sub_00403d80(int32_t count) {
    int32_t result = 0;
    if (count > 0) {
        delete[] m_pEntries;
        m_pEntries = new RenderEntry[count];
        if (m_pEntries != 0) {
            m_nEntryCount = count;
            result = 1;
        }
    }
    return result;
}
