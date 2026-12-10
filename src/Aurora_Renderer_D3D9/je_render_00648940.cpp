// Function: je_render_00648940
// Address:  0x00648940 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:20:37.738Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648940
/*
 * Notes:
 * Subsystem: Renderer Batch Group Cleanup (Aurora_Renderer_D3D9.cpp).
 * Role: Iterates backward through a `CExoArrayList` of heap-allocated polymorphic `CRenderSubItem*` entries, deleting each non-null item via its virtual deleting destructor and removing it from the list, then clears two trailing state fields.
 * 
 * Parameters & Key Struct Offsets (`CRenderBatchGroup*` in `ecx`):
 * - `+0x2c0`: `CRenderSubItem** m_aItems.m_pElements` (pointer array of owned polymorphic items; virtual `+0x00` = scalar deleting destructor called with flag `1`).
 * - `+0x2c4`: `int m_aItems.m_nNum` (current item count, decremented in `RemoveAt`).
 * - `+0x2e0`, `+0x2e4`: two integer state/count fields reset to `0` after all items are cleared.
 * 
 * Algorithm & Compiler Codegen Details:
 * Walks `i = m_aItems.m_nNum - 1` down to `0` (`sub edi, 1; js done`). For each slot, checks `m_pElements[i] != 0` and invokes `delete m_pElements[i]` (virtual deleting dtor with `push 1`), then calls inline `CExoArrayList::RemoveAt(i)` which decrements `m_nNum` (`add [esi+0x2c4], -1`) and includes the standard shift-down loop `for (int j = i; j < m_nNum; j++) m_pElements[j] = m_pElements[j + 1];` (skipped in practice during reverse traversal since `i == m_nNum`, yet emitted by MSVC because `RemoveAt` is inlined verbatim). Finishes by clearing `+0x2e0` and `+0x2e4`. Modders inspecting render-group lifecycles can hook this teardown to verify custom sub-items are freed cleanly.
 */

class CRenderSubItem {
public:
    virtual ~CRenderSubItem();
};

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNum;
    int m_nAlloc;

    void RemoveAt(int nIndex) {
        m_nNum--;
        while (nIndex < m_nNum) {
            m_pElements[nIndex] = m_pElements[nIndex + 1];
            nIndex++;
        }
    }
};

class CRenderBatchGroup {
public:
    unsigned char m_pad00[0x2c0];
    CExoArrayList<CRenderSubItem*> m_aItems; // +0x2c0 (m_pElements +0x2c0, m_nNum +0x2c4)
    unsigned char m_pad2cc[0x14];
    int m_nField2e0;                  // +0x2e0
    int m_nField2e4;                  // +0x2e4

    void ClearAllItems();
};

void CRenderBatchGroup::ClearAllItems() {
    for (int i = m_aItems.m_nNum - 1; i >= 0; i--) {
        delete m_aItems.m_pElements[i];
        m_aItems.RemoveAt(i);
    }
    m_nField2e0 = 0;
    m_nField2e4 = 0;
}
