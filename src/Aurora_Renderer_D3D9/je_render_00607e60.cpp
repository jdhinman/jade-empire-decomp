// Function: je_render_00607e60
// Address:  0x00607e60 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:06:11.828Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00607e60
/*
 * Notes:
 * CAurRenderBucket::AdjustLastEntryOffset (VA 0x00607e60, 43 bytes) is a __thiscall method in the Direct3D 9 Aurora renderer (`Aurora_Renderer_D3D9.cpp`) that adjusts an integer offset or pointer field at +0x14 on the final element of an internal pointer array.
 * 
 * Parameters and Layout:
 * - `this` (ECX): Pointer to the owning renderer bucket or scene list object (`CAurRenderBucket`).
 * - `nDelta` (`[esp+0x4]`): 32-bit unsigned delta value to subtract; cleaned by the callee via `ret 0x4`.
 * - `this + 0x268`: Pointer to the dynamically allocated array of `CAurRenderListEntry*` pointers (`m_pEntries`).
 * - `this + 0x26c`: Signed 32-bit element count (`m_nEntryCount`).
 * - `CAurRenderListEntry + 0x14`: 32-bit offset/address field (`m_nBaseOffset`) to decrement.
 * 
 * Algorithm and Side Effects:
 * 1. Computes `nLastIndex = m_nEntryCount - 1`. If negative (array empty), returns immediately.
 * 2. Fetches `pEntry = m_pEntries[nLastIndex]` and reads `pEntry->m_nBaseOffset`.
 * 3. If both `pEntry->m_nBaseOffset` and `nDelta` are non-zero, subtracts `nDelta` from `pEntry->m_nBaseOffset` in place.
 * 
 * Edge Cases and Codegen:
 * - Both zero-guards (`m_nBaseOffset != 0` and `nDelta != 0`) short-circuit straight to `ret 0x4`, avoiding writes when the entry is unset or the delta is zero.
 * - Under MSVC 7.1 `/O2 /G7`, `m_nEntryCount - 1 >= 0` compiles to `sub eax, 1; js` rather than `dec eax`, matching all 14 instructions with zero stack frame overhead.
 */

struct CAurRenderListEntry {
    unsigned char m_pad00[0x14];
    unsigned int m_nBaseOffset;
};

class CAurRenderBucket {
public:
    unsigned char m_pad0000[0x268];
    CAurRenderListEntry** m_pEntries;
    int m_nEntryCount;

    void AdjustLastEntryOffset(unsigned int nDelta);
};

void CAurRenderBucket::AdjustLastEntryOffset(unsigned int nDelta) {
    int nLastIndex = m_nEntryCount - 1;
    if (nLastIndex >= 0) {
        CAurRenderListEntry* pEntry = m_pEntries[nLastIndex];
        if (pEntry->m_nBaseOffset != 0 && nDelta != 0) {
            pEntry->m_nBaseOffset -= nDelta;
        }
    }
}
