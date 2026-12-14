// Function: je_crt_0058d760
// Address:  0x0058d760 (463 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:27:08.440Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058d760
/*
 * Notes:
 * Handles directional focus activation on a dual-mode CGuiListPanel (Engine_Runtime_CRT.cpp) when nDirection is +1 or -1, selecting and focusing either the previously saved entry or the first active entry in the current view.
 * 
 * Parameters & Class Layout:
 * - __thiscall member function taking (int nUnused, int nDirection), cleaning 8 bytes on return (ret 0x8).
 * - CGuiListPanel:
 *   - vtable +0x08: SetFocusItem(void* pControl, int bFlag).
 *   - int m_nViewMode at +0xd4 (1 = grid mode, other = list mode).
 *   - CCheckedArray<CUIItemControl*> m_aListControls at +0x898 (count at +0x898, data at +0x8a0).
 *   - CCheckedArray<CUIItemControl> m_aGridControls at +0x8a4 (count at +0x8a4, data at +0x8ac, stride 0x1f0; uint8_t m_nFlags at +0x38, CTextString m_sLabel at +0x140).
 *   - int m_nSavedListIndex at +0x2484, int m_nSavedGridIndex at +0x2488.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately unless nDirection == 1 or nDirection == -1.
 * 2. In grid mode (m_nViewMode == 1): scans m_aGridControls for the first element with (m_nFlags & 2) set. If found, prefers m_nSavedGridIndex when in bounds and also flagged with bit 2, calls SelectGridIndex(i) (0x58cb30), and calls SetFocusItem(&m_aGridControls[i], 0).
 * 3. In list mode: scans m_aListControls for the first element whose m_sLabel != "". If found, prefers m_nSavedListIndex when in bounds and non-empty, calls SelectListIndex(i) (0x58c900), and calls SetFocusItem(m_aListControls[i], 0).
 */

#include "je_common.h"

struct CDebugLog {
    void LogAssert(int nLine, const char* szFile, const char* szMessage);
};

struct CDebugSystem {
    unsigned char m_pad00[0x8];
    CDebugLog* m_pLog;
};

extern CDebugSystem* g_pDebugSystem;

struct CTextString {
    char* m_sString;
    uint32_t m_nBufferLength;

    int operator!=(const char* szOther) const;
};

struct CUIItemControl {
    unsigned char m_pad00[0x38];
    uint8_t m_nFlags;
    unsigned char m_pad39[0x107];
    CTextString m_sLabel;
    unsigned char m_pad148[0xa8];
};

template <typename T>
struct CCheckedArray {
    int m_nCount;
    int m_nAlloc;
    T* m_pData;

    __forceinline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pDebugSystem->m_pLog->LogAssert(0x72b, "../commoninclude\\exobase.h", NULL);
        }
        return m_pData[nIndex];
    }
};

class CGuiListPanel {
public:
    virtual void V00();
    virtual void V04();
    virtual void SetFocusItem(void* pControl, int bFlag);

    unsigned char m_pad04[0xd0];
    int m_nViewMode;
    unsigned char m_padD8[0x7c0];
    CCheckedArray<CUIItemControl*> m_aListControls;
    CCheckedArray<CUIItemControl> m_aGridControls;
    unsigned char m_pad8B0[0x1bd4];
    int m_nSavedListIndex;
    int m_nSavedGridIndex;

    void SelectListIndex(int nIndex);
    void SelectGridIndex(int nIndex);
    void HandleSelectionChange(int nUnused, int nDirection);
};

void CGuiListPanel::HandleSelectionChange(int nUnused, int nDirection) {
    if (nDirection != 1 && nDirection != -1) {
        return;
    }
    if (m_nViewMode == 1) {
        for (int i = 0; i < m_aGridControls.m_nCount; i++) {
            if (m_aGridControls[i].m_nFlags & 2) {
                if (m_nSavedGridIndex >= 0 && m_nSavedGridIndex < m_aGridControls.m_nCount &&
                    (m_aGridControls[m_nSavedGridIndex].m_nFlags & 2)) {
                    i = m_nSavedGridIndex;
                }
                SelectGridIndex(i);
                SetFocusItem(&m_aGridControls[i], 0);
                return;
            }
        }
    } else {
        for (int i = 0; i < m_aListControls.m_nCount; i++) {
            if (m_aListControls[i]->m_sLabel != "") {
                if (m_nSavedListIndex >= 0 && m_nSavedListIndex < m_aListControls.m_nCount &&
                    m_aListControls[m_nSavedListIndex]->m_sLabel != "") {
                    i = m_nSavedListIndex;
                }
                SelectListIndex(i);
                SetFocusItem(m_aListControls[i], 0);
                return;
            }
        }
    }
}
