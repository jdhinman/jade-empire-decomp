// Function: je_crt_0058d930
// Address:  0x0058d930 (367 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:57:24.539Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058d930
/*
 * Notes:
 * CStyleMenuPanel::OnCycleSelection advances the active menu selection forward with wrap-around when invoked with nDirection == -1, handling two distinct tabs controlled by m_nActiveTab (+0xd4). When m_nActiveTab == 1 and m_aStyleSlots (+0x8a4, CExoArrayList of 496-byte SStyleSlot entries) is non-empty, it scans circularly from m_nSelectedStyle + 1 (+0x2488) looking for the first slot whose m_nFlags byte (+0x38) has bit 0x02 set, calling SelectStyle(nIdx) and returning on match. When m_nActiveTab == 0 and m_aItemSlots (+0x898, CExoArrayList of CItemSlot pointers) is non-empty, it scans circularly from m_nSelectedItem + 1 (+0x2484) for the first slot whose CResRef at +0x140 is non-empty (operator!=("")), calls SelectItem(nIdx), and dispatches virtual OnItemFocused(m_aItemSlots[m_nSelectedItem], 0) via vtable slot +0x08.
 */

struct CAssertHandler {
    void ReportAssertionFailure(int nLine, const char* pFile, const char* pMessage);
};

struct CEngineGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};

extern CEngineGlobals* g_pEngineGlobals;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pEngineGlobals->m_pAssertHandler->ReportAssertionFailure(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct SStyleSlot {
    unsigned int m_pad00[14];
    unsigned char m_nFlags;
    unsigned char m_pad39[3];
    unsigned int m_pad3C[109];
};

struct CResRef {
    char m_szResRef[16];

    int operator!=(const char* pStr);
};

struct CItemSlot {
    unsigned int m_pad00[80];
    CResRef m_cResRef;
};

struct CStyleMenuPanel {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void OnItemFocused(CItemSlot* pItem, int nFlag);

    unsigned int m_pad04[52];
    int m_nActiveTab;
    unsigned int m_padD8[496];
    CExoArrayList<CItemSlot*> m_aItemSlots;
    CExoArrayList<SStyleSlot> m_aStyleSlots;
    unsigned int m_pad8B0[1781];
    int m_nSelectedItem;
    int m_nSelectedStyle;

    void SelectItem(int nIndex);
    void SelectStyle(int nIndex);
    void OnCycleSelection(int nUnused, int nDirection);
};

void CStyleMenuPanel::OnCycleSelection(int nUnused, int nDirection) {
    if (nDirection != -1) {
        return;
    }
    if (m_nActiveTab == 1 && m_aStyleSlots.m_nNum != 0) {
        int nIdx = m_nSelectedStyle + 1;
        for (int i = 0; i < m_aStyleSlots.m_nNum; ++i, ++nIdx) {
            if (nIdx >= m_aStyleSlots.m_nNum) {
                nIdx = 0;
            }
            if ((m_aStyleSlots[nIdx].m_nFlags & 2) != 0) {
                SelectStyle(nIdx);
                return;
            }
        }
    } else if (m_nActiveTab == 0 && m_aItemSlots.m_nNum != 0) {
        int nIdx = m_nSelectedItem + 1;
        for (int i = 0; i < m_aItemSlots.m_nNum; ++i, ++nIdx) {
            if (nIdx >= m_aItemSlots.m_nNum) {
                nIdx = 0;
            }
            if (m_aItemSlots[nIdx]->m_cResRef != "") {
                SelectItem(nIdx);
                OnItemFocused(m_aItemSlots[m_nSelectedItem], 0);
                return;
            }
        }
    }
}
