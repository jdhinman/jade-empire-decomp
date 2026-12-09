// Function: je_crt_00521090
// Address:  0x00521090 (158 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:53:22.902Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00521090
/*
 * Notes:
 * Subsystem: GUI List Box Viewport Scrolling (`CGuiListBox`, `CGuiListItem`, `CExoArrayList`).
 * 
 * Role: `CGuiListBox::FindTopVisibleItem(short nBottomIndex)` (`__thiscall`, 1 stack parameter, returns `short`) computes the first visible item index above `nBottomIndex` that fits inside the list box viewport by subtracting item heights and inter-item spacing backward from `nBottomIndex`.
 * 
 * Parameters & Key Struct Offsets (`CGuiListBox`):
 * - `this` (`ecx`, preserved in `edi`): List box control instance.
 *   - `+0x4ec`: `int m_nViewHeight` — usable viewport height in pixels.
 *   - `+0x4f0`: `CExoArrayList<CGuiListItem*> m_aItems` (`m_nNum` at `+0x4f0`, `m_nAllocated` at `+0x4f4`, `m_pElements` at `+0x4f8`).
 *   - `+0x515`: `unsigned char m_nListFlags` — bit 1 (`0x2`) enables clamping back up when an item overflows the top edge.
 *   - `+0x518`: `unsigned char m_nItemSpacing` — vertical spacing between items.
 * - `CGuiListItem`: `int m_nHeight` at `+0x10`.
 * - `nBottomIndex` (`[esp+0xc]`, copied to `si` and reloaded from `[esp+0x14]` on overflow): Starting bottom item index.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nRemaining = m_nViewHeight - m_nItemSpacing + 2` (`ebx`) and `short nIndex = nBottomIndex` (`si`).
 * 2. While `nIndex >= 0`:
 *    - Indexes `m_aItems[nIndex]` (with inlined `CExoArrayList::operator[]` bounds assertion at `../commoninclude\exobase.h` line `0x72b`) and subtracts `m_aItems[nIndex]->m_nHeight + m_nItemSpacing` from `nRemaining`.
 *    - If `nRemaining <= -5`, checks `(m_nListFlags & 2) && nRemaining < 0 && nIndex < nBottomIndex`; if true, increments `nIndex` to exclude the partially clipped top item, then breaks.
 *    - If `nIndex == 0`, breaks; otherwise decrements `nIndex`.
 * 3. Returns `nIndex` in `ax`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` shrink-wraps `push ebp` inside `nIndex >= 0`, sign-extends `si` to `ebp` (`movsx ebp, si`) for `operator[]`, and zero-extends `m_nItemSpacing` via `movzx`.
 */

struct CExoDebug {
    void AssertFailure(int nLine, const char* szFile, int bFatal);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiListItem {
    unsigned char m_pad00[0x10];
    int m_nHeight;
};

class CGuiListBox {
public:
    unsigned char m_pad00[0x4ec];
    int m_nViewHeight;
    CExoArrayList<CGuiListItem*> m_aItems;
    unsigned char m_pad4FC[0x19];
    unsigned char m_nListFlags;
    unsigned char m_pad516[0x2];
    unsigned char m_nItemSpacing;

    short FindTopVisibleItem(short nBottomIndex);
};

short CGuiListBox::FindTopVisibleItem(short nBottomIndex) {
    int nRemaining = m_nViewHeight - m_nItemSpacing + 2;
    short nIndex = nBottomIndex;
    while (nIndex >= 0) {
        nRemaining -= m_aItems[nIndex]->m_nHeight + m_nItemSpacing;
        if (nRemaining <= -5) {
            if ((m_nListFlags & 2) && nRemaining < 0 && nIndex < nBottomIndex) {
                ++nIndex;
            }
            break;
        }
        if (nIndex == 0) {
            break;
        }
        --nIndex;
    }
    return nIndex;
}
