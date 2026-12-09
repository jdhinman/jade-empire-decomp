// Function: je_render_005b8b70
// Address:  0x005b8b70 (187 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:42:38.709Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b8b70
/*
 * Notes:
 * Resets a render material state object to its empty default state, clearing texture name strings and flags, deleting all owned heap payload entries, and freeing the dynamic array storage.
 * 
 * Subsystem & Role:
 * Part of the rendering material/shader state subsystem (`CRenderMaterialState::ClearAndReset`). Cleans up a material descriptor prior to destruction or reuse without leaking either the owned payload entries or the backing array buffer.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CRenderMaterialState*` containing:
 *   - `+0x00`, `+0x04`: `int m_nFlags0`, `m_nFlags4` (cleared to `0`)
 *   - `+0x08`, `+0x48`, `+0x88`, `+0xc8`: four 64-byte texture name strings (NUL-terminated at byte 0)
 *   - `+0x108`: `int m_nShaderIndex` (`0`)
 *   - `+0x10c`: `unsigned char m_bIsLoaded` (`0`)
 *   - `+0x110`: `int m_nMaterialId` (`-1`)
 *   - `+0x114`: `CRenderOwnedPtrArray<SRenderEntryPayload*> m_aEntries` (`+0x114` data, `+0x118` count, `+0x11c` capacity)
 * 
 * Algorithm & Side Effects:
 * 1. Resets scalar flags, sets `m_nMaterialId = -1`, and clears the first character of all four texture name buffers.
 * 2. Iterates `i = 0 .. m_aEntries.m_nCount - 1` and calls `operator delete` (`0x6b2306`) on each non-NULL entry pointer.
 * 3. Invokes inlined `m_aEntries.Allocate(0)` to release the backing array via `delete[]` and zero `m_nCapacity` and `m_pData`, then sets `m_aEntries.m_nCount = 0`.
 * 
 * Edge Cases & Invariants:
 * - Empty arrays (`m_nCount <= 0`) skip the element deletion loop while still freeing any allocated backing buffer.
 * 
 * Compiler Codegen:
 * MSVC 7.1 caches `0` in `ebx` across all zero stores and NULL checks, and inlines `Allocate(0)` with the branchless `(m_nCount <= 0) ? m_nCount : 0` copy-count computation (`setg cl; sub ecx, 1; and ecx, eax`) and residual copy loop.
 */

template <typename T>
class CRenderOwnedPtrArray {
public:
    T* m_pData;
    int m_nCount;
    int m_nCapacity;

    void Allocate(int nNewCapacity) {
        T* pOldData = m_pData;
        m_nCapacity = nNewCapacity;
        if (nNewCapacity > 0) {
            m_pData = new T[nNewCapacity];
        } else {
            m_pData = 0;
        }
        int nCopyCount = (m_nCount <= nNewCapacity) ? m_nCount : nNewCapacity;
        for (int i = 0; i < nCopyCount; ++i) {
            m_pData[i] = pOldData[i];
        }
        if (pOldData) {
            delete[] pOldData;
        }
    }
};

struct SRenderEntryPayload {
    int m_nDummy;
};

class CRenderMaterialState {
public:
    int m_nFlags0;
    int m_nFlags4;
    char m_szTextureName0[0x40];
    char m_szTextureName1[0x40];
    char m_szTextureName2[0x40];
    char m_szTextureName3[0x40];
    int m_nShaderIndex;
    unsigned char m_bIsLoaded;
    unsigned char m_pad10D[3];
    int m_nMaterialId;
    CRenderOwnedPtrArray<SRenderEntryPayload*> m_aEntries;

    void ClearAndReset();
};

void CRenderMaterialState::ClearAndReset() {
    m_nFlags0 = 0;
    m_nFlags4 = 0;
    m_nShaderIndex = 0;
    m_bIsLoaded = 0;
    m_nMaterialId = -1;
    m_szTextureName0[0] = 0;
    m_szTextureName1[0] = 0;
    m_szTextureName2[0] = 0;
    m_szTextureName3[0] = 0;

    for (int i = 0; i < m_aEntries.m_nCount; ++i) {
        if (m_aEntries.m_pData[i]) {
            delete m_aEntries.m_pData[i];
        }
    }

    m_aEntries.Allocate(0);
    m_aEntries.m_nCount = 0;
}
