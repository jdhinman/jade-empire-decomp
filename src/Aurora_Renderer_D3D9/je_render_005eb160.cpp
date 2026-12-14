// Function: je_render_005eb160
// Address:  0x005eb160 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:04:30.522Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb160
/*
 * Notes:
 * BioWare Aurora D3D9 renderer indexed container accessor (Aurora_Renderer_D3D9.cpp, VA 0x005eb160, 37 bytes): `void* CAuroraSplitArray::GetItemAt(int nIndex)`, a `__thiscall` method that exposes two contiguous pointer arrays as a single logically concatenated sequence.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CAuroraSplitArray`.
 * - `void** m_pSecondaryItems` (`this+0x7c`): backing pointer array for indices at or above `m_nPrimaryCount`.
 * - `void** m_pPrimaryItems` (`this+0x84`): backing pointer array for indices in `[0, m_nPrimaryCount)`.
 * - `int m_nPrimaryCount` (`this+0x88`): signed 32-bit element count of the primary array, serving as the split boundary.
 * - `int nIndex` (`[esp+0x04]`): signed 32-bit logical element index.
 * 
 * Algorithm & Side Effects:
 * - Compares `nIndex` against `m_nPrimaryCount` using a signed comparison (`cmp eax, edx; jge`).
 * - If `nIndex < m_nPrimaryCount`, returns `m_pPrimaryItems[nIndex]`.
 * - Otherwise, subtracts `m_nPrimaryCount` from `nIndex` and returns `m_pSecondaryItems[nIndex - m_nPrimaryCount]`.
 * - Pure read-only lookup with no bounds clamping or side effects; callers must ensure `nIndex` is within valid combined bounds.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Caches `m_nPrimaryCount` in `edx` and `nIndex` in `eax` once at entry, avoiding a redundant reload of `[ecx+0x88]` in the `else` path (`sub eax, edx`). Each branch performs scaled indexed addressing (`[reg+eax*4]`) and returns directly with an inline `ret 0x4`.
 */

class CAuroraSplitArray {
public:
    unsigned char m_pad00[0x7c];
    void** m_pSecondaryItems;
    unsigned char m_pad80[0x04];
    void** m_pPrimaryItems;
    int m_nPrimaryCount;

    void* GetItemAt(int nIndex);
};

void* CAuroraSplitArray::GetItemAt(int nIndex) {
    if (nIndex < m_nPrimaryCount) {
        return m_pPrimaryItems[nIndex];
    }
    return m_pSecondaryItems[nIndex - m_nPrimaryCount];
}
