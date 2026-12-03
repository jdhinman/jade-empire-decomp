// Function: je_ui_00570390
// Address:  0x00570390 (291 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:02:53.546Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00570390
/*
 * Notes:
 * UI input handler for decrementing a cycling option value in a 5-entry settings list panel (such as graphics, audio, or gameplay options). After verifying the input event tag (either -1 or the expected action address) and confirming that the list control at +0x810 currently holds focus (m_pFocused at +0x2C), it reads the selected row index from the 16-bit field at +0xD2E. If the index is in [0, 4], it decrements m_nValues[nIdx] at +0x24A4 and wraps it around to g_ranges[nIdx].m_nMax whenever it falls below g_ranges[nIdx].m_nMin (each table entry is 16 bytes). It then zeroes a 128-byte stack buffer, formats the option value via 0x0056FD50, wraps it in a 12-byte CExoString, retrieves the list item via m_list2C4.GetItem(nIdx) -> vtable+0x40, and updates its text control at +0x1B8. UI modders customizing option ranges or adding new settings can adjust the 16-byte range descriptor table and the [0, 4] bounds check.
 */

#include <string.h>

typedef int int32_t;
typedef short int16_t;

struct CExoString {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    CExoString(const char* sz);
    ~CExoString();
};

struct CSub1B8 {
    void SetText(const CExoString* ps);
};

struct CLabel {
    char m_pad0[0x1b8];
    CSub1B8 m_sub1B8;
};

struct CListItem {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual CLabel* GetLabel();
};

struct CListCtrl {
    char m_pad[0x54c];
    CListItem* GetItem(int32_t nIdx);
};

struct SRange {
    int32_t m_nMin;
    int32_t m_nMax;
    int32_t m_n2;
    int32_t m_n3;
};

extern SRange g_ranges[];
extern char g_tag;

struct CSettingsPanel {
    char m_pad0[0x2c];
    void* m_pFocused;
    char m_pad30[0x294];
    CListCtrl m_list2C4;
    int32_t m_ctrl810;
    char m_pad814[0x51a];
    int16_t m_wSelected;
    char m_padD30[0x1774];
    int32_t m_nValues[5];

    void FormatValue(int32_t nIdx, char* szOut);
    void OnDecrease(int32_t nArg1, void* pArg2);
};

void CSettingsPanel::OnDecrease(int32_t nArg1, void* pArg2) {
    if (pArg2 != (void*)-1 && pArg2 != &g_tag) {
        return;
    }
    void* pFocused = m_pFocused;
    if (pFocused != &m_ctrl810) {
        return;
    }
    int32_t nIdx = m_wSelected;
    if (nIdx >= 0 && nIdx <= 4) {
        m_nValues[nIdx]--;
        if (m_nValues[nIdx] < g_ranges[nIdx].m_nMin) {
            m_nValues[nIdx] = g_ranges[nIdx].m_nMax;
        }
    }
    char szBuf[128];
    memset(szBuf, 0, sizeof(szBuf));
    FormatValue(m_wSelected, szBuf);
    CExoString sVal(szBuf);
    CLabel* pLabel = m_list2C4.GetItem(nIdx)->GetLabel();
    pLabel->m_sub1B8.SetText(&sVal);
}
