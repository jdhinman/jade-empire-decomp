// Function: je_render_00402d90
// Address:  0x00402d90 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:40:33.076Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00402d90
/*
 * Notes:
 * CAuroraRenderEntryList::SetCurrentIndex (VA 0x00402d90, 29 bytes) is a bounds-checked `__thiscall` index setter in `Aurora_Renderer_D3D9.cpp` (paired with `GetCurrentEntry` at 0x00402db0) that updates the list's active index at offset +0x08 when the requested index lies in `[0, m_nCount - 1]`.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the render entry list object. Offset +0x00 stores the backing array pointer `CAuroraRenderEntry* m_pEntries` (element stride 0xC4 = 196 bytes), offset +0x04 stores `int m_nCount`, and offset +0x08 stores `int m_nCurrentIndex`.
 * - `nIndex` (`[esp+0x4]`, `int`): Candidate 0-based index to select.
 * 
 * Algorithm and Side Effects:
 * 1. Validates `nIndex >= 0` (`test eax, eax; jl`) and `nIndex < m_nCount` (`cmp eax, [ecx+0x4]; jge`).
 * 2. If valid, stores `nIndex` into `m_nCurrentIndex` at `this+0x08` and returns `1`.
 * 3. If out of range, leaves `m_nCurrentIndex` unmodified and returns `0`.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy`, it produces 10 compact instructions with two `ret 0x4` exit paths and no stack frame.
 */

struct CAuroraRenderEntry {
    unsigned char m_data[0xc4];
};

class CAuroraRenderEntryList {
public:
    CAuroraRenderEntry* m_pEntries; // +0x00
    int m_nCount;                   // +0x04
    int m_nCurrentIndex;            // +0x08

    int SetCurrentIndex(int nIndex);
};

int CAuroraRenderEntryList::SetCurrentIndex(int nIndex) {
    if (nIndex >= 0 && nIndex < m_nCount) {
        m_nCurrentIndex = nIndex;
        return 1;
    }
    return 0;
}
