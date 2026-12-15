// Function: je_render_0061d580
// Address:  0x0061d580 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:52:16.122Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061d580
/*
 * Notes:
 * Removes an element by index from a `CExoArrayList` of 12-byte renderer entries (`CExoArrayListRenderEntry::DelIndex(int nIndex)`) in `Aurora_Renderer_D3D9.cpp`.
 * 
 * Role and Subsystem:
 * Standard BioWare Aurora Engine `CExoArrayList<T>::DelIndex` template instantiation for a 12-byte renderer struct (`CAuroraRenderEntry`) with a user-defined copy assignment operator. Decrements the active element count and shifts all subsequent elements down by one slot to preserve contiguous order.
 * 
 * Object Layout and Field Offsets:
 * - `CExoArrayListRenderEntry` (`this` in `ECX`):
 *   - `0x00`: `CAuroraRenderEntry* m_pElement` (heap-allocated contiguous array)
 *   - `0x04`: `int m_nNum` (current active element count)
 *   - `0x08`: `int m_nArraySize` (allocated capacity)
 * - `CAuroraRenderEntry` (12 bytes / `0x0C` bytes): three 32-bit fields (`+0x00`, `+0x04`, `+0x08`) copied in `operator=` guarded by `if (&rhs != this)`.
 * 
 * Algorithm and Edge Cases:
 * 1. Decrements `m_nNum` in place (`add DWORD PTR [ecx+0x4], -1`).
 * 2. Checks `nIndex < m_nNum` (signed comparison); if `nIndex` was the last element (or out of range above the new count), exits immediately without pushing `ebx`/`esi`.
 * 3. Iterates `i = nIndex` while `i < m_nNum`, assigning `m_pElement[i] = m_pElement[i + 1]` via the inlined `CAuroraRenderEntry::operator=`, copying all three 32-bit words when `&rhs != this`.
 * 4. Cleans the 4-byte `nIndex` argument on return (`ret 0x4`).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (`/O2 /Ob2`) shrink-wraps `push ebx` and `push esi` inside the loop-entry guard, strength-reduces the 12-byte element offset (`lea esi, [edi+edi*2]; add esi, esi; add esi, esi`, stepping by `add esi, 0xc`), aligns the loop header with `lea esp, [esp+0x0]`, retains the inlined self-assignment check (`cmp edx, eax; je`), and reloads `m_pElement` and `m_nNum` each iteration because pointer writes to `m_pElement[i]` may alias `this`.
 */

struct CAuroraRenderEntry {
    uint32_t m_nKey;
    uint32_t m_nValue;
    uint32_t m_nFlags;

    CAuroraRenderEntry& operator=(const CAuroraRenderEntry& rhs) {
        if (&rhs != this) {
            m_nKey = rhs.m_nKey;
            m_nValue = rhs.m_nValue;
            m_nFlags = rhs.m_nFlags;
        }
        return *this;
    }
};

class CExoArrayListRenderEntry {
public:
    CAuroraRenderEntry* m_pElement;
    int m_nNum;
    int m_nArraySize;

    void DelIndex(int nIndex);
};

void CExoArrayListRenderEntry::DelIndex(int nIndex) {
    m_nNum--;
    for (int i = nIndex; i < m_nNum; i++) {
        m_pElement[i] = m_pElement[i + 1];
    }
}
