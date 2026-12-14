// Function: je_render_00402db0
// Address:  0x00402db0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:41:04.753Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00402db0
/*
 * Notes:
 * CAuroraRenderEntryList::GetCurrentEntry (VA 0x00402db0, 29 bytes) is a zero-argument `__thiscall` bounds-checked element getter in `Aurora_Renderer_D3D9.cpp` (paired with `SetCurrentIndex` at 0x00402d90) that returns a pointer to the currently selected 196-byte (0xC4) `CAuroraRenderEntry` element, or NULL if `m_nCurrentIndex` is out of range.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the render entry list object. Offset +0x00 holds `CAuroraRenderEntry* m_pEntries` (stride 0xC4 = 196 bytes), offset +0x04 holds `int m_nCount`, and offset +0x08 holds `int m_nCurrentIndex`.
 * 
 * Algorithm and Side Effects:
 * 1. Loads `m_nCurrentIndex` from `this+0x08` into `eax` and validates `eax >= 0` (`test eax, eax; jl`) and `eax < m_nCount` (`cmp eax, [ecx+0x4]; jge`).
 * 2. If in range, computes `&m_pEntries[m_nCurrentIndex]` by scaling `eax` by 196 bytes (`((eax * 3) << 4 + eax) * 4`) and adding `m_pEntries` (`[ecx]`).
 * 3. If out of range, returns NULL (`xor eax, eax; ret`).
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, multiplication by the constant stride 196 (0xC4 = 49 * 4) is strength-reduced to `lea edx, [eax+eax*2]; shl edx, 4; add edx, eax; lea eax, [eax+edx*4]`, producing 13 compact instructions with no stack frame.
 */

struct CAuroraRenderEntry {
    unsigned char m_data[0xc4];
};

class CAuroraRenderEntryList {
public:
    CAuroraRenderEntry* m_pEntries; // +0x00
    int m_nCount;                   // +0x04
    int m_nCurrentIndex;            // +0x08

    CAuroraRenderEntry* GetCurrentEntry();
};

CAuroraRenderEntry* CAuroraRenderEntryList::GetCurrentEntry() {
    if (m_nCurrentIndex >= 0 && m_nCurrentIndex < m_nCount) {
        return &m_pEntries[m_nCurrentIndex];
    }
    return 0;
}
