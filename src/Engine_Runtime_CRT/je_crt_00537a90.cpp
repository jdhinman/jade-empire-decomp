// Function: je_crt_00537a90
// Address:  0x00537a90 (520 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:44:03.905Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00537a90
/*
 * Notes:
 * CGuiJournalPanel::~CGuiJournalPanel() is the virtual destructor for a derived Aurora GUI panel containing five composite button widgets, a list box, and an owned pointer array of entry objects.
 * 
 * Struct layout and member offsets:
 * - Base class `CGuiPanelBase` (+0x00, size 0xD4 including vptr): destroyed last via base destructor.
 * - `m_btn0` (+0x0D4, size 0x1F0), `m_listBox` (+0x2C4, size 0x54C), `m_btn1` (+0x810), `m_btn2` (+0xA00), `m_btn3` (+0xBF0), `m_btn4` (+0xDE0): each `CGuiButton` derives from `CGuiControlBase` (0x98 bytes) and embeds two sub-components at +0x98 and +0x15C whose compiler-generated destructor unwinds inline.
 * - `m_aEntries` (+0xFD0): `CExoArrayList<CGuiEntry*>` storing `m_nCount` (+0xFD0), `m_nAllocated` (+0xFD4), and `m_pElements` (+0xFD8).
 * 
 * Algorithm and side effects:
 * 1. Restores the class vtable pointer and caches `nCount = m_aEntries.m_nCount`.
 * 2. Iterates `i = 0 .. nCount - 1`, indexing `m_aEntries[i]` with bounds-checked `exobase.h` line `0x72B` (`1835`) debug assertion (`g_pExoBase->m_pDebug->Assert`), calling each non-null entry's scalar deleting destructor (`vtable[0](1)`), and nulling the slot.
 * 3. Unwinds members in strict reverse declaration order via MSVC 7.1 `/EHsc` state transitions (`7 -> 6 -> 9/8/5 -> B/A/4 -> D/C/3 -> F/E/2 -> 1 -> 11/10/0 -> -1`): frees `m_pElements` via `delete[]`, tears down `m_btn4..m_btn1`, `m_listBox`, `m_btn0`, and invokes `CGuiPanelBase::~CGuiPanelBase()`.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* sFile, const char* sMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct CGuiEntry {
    virtual ~CGuiEntry();
};

template <typename T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    __forceinline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiControlBase {
    uint8_t m_pad00[0x98];
    ~CGuiControlBase();
};

struct CGuiSubComponentA {
    uint8_t m_pad00[0xC4];
    ~CGuiSubComponentA();
};

struct CGuiSubComponentB {
    uint8_t m_pad00[0x94];
    ~CGuiSubComponentB();
};

struct CGuiButton : public CGuiControlBase {
    CGuiSubComponentA m_compA; // +0x098
    CGuiSubComponentB m_compB; // +0x15C
};

struct CGuiListBox {
    uint8_t m_pad00[0x54C];
    ~CGuiListBox();
};

struct CGuiPanelBase {
    uint8_t m_pad00[0xD0];
    virtual ~CGuiPanelBase();
};

struct CGuiJournalPanel : public CGuiPanelBase {
    CGuiButton m_btn0;                    // +0x0D4
    CGuiListBox m_listBox;                // +0x2C4
    CGuiButton m_btn1;                    // +0x810
    CGuiButton m_btn2;                    // +0xA00
    CGuiButton m_btn3;                    // +0xBF0
    CGuiButton m_btn4;                    // +0xDE0
    CExoArrayList<CGuiEntry*> m_aEntries; // +0xFD0

    virtual ~CGuiJournalPanel();
};

CGuiJournalPanel::~CGuiJournalPanel() {
    int nCount = m_aEntries.m_nCount;
    for (int i = 0; i < nCount; ++i) {
        delete m_aEntries[i];
        m_aEntries[i] = 0;
    }
}
