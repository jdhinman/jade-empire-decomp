// Function: je_crt_00580110
// Address:  0x00580110 (778 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:39:25.720Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00580110
/*
 * Notes:
 * Role & Subsystem:
 * CGuiDualListPanel::~CGuiDualListPanel is the virtual destructor of a dual-list BioWare Aurora GUI panel subclass (Engine_Runtime_CRT.cpp / UI subsystem) derived from CGuiPanel. It clears both scroll list views, frees all dynamically allocated list item entries stored in two parallel CExoArrayList<CGuiListItem*> containers, and executes compiler-generated reverse-order destruction of all embedded GUI controls and base CGuiPanel.
 * 
 * Parameters & Key Struct Layout:
 * - __thiscall destructor taking `this` in ECX (saved to ESI and spilled at [esp+0x10]).
 * - Base CGuiPanel occupies +0x00..+0xd3.
 * - Embedded members in forward order: two CGuiScrollList controls at +0x00d4 and +0x0620 (size 0x54c each), a CGuiButton at +0x0b6c (size 0x2c4, base CGuiControlBase + two CGuiControlStyle + CGuiControlText), three CGuiLabel controls at +0x0e30/+0x1020/+0x1210 (size 0x1f0 each, base CGuiControlBase + CGuiControlStyle + CGuiControlText), two CExoArrayList<CGuiListItem*> arrays at +0x1400 and +0x140c (m_nNum +0x00, m_nAllocated +0x04, m_pElements +0x08), a CExoString at +0x1418, and a CExoSubObject at +0x1424.
 * 
 * Algorithm & Side Effects:
 * 1. Installs the derived vtable and initializes SEH unwind state to 0x0a.
 * 2. Calls m_lstLeft.ClearItems(), loops i from 0 to m_aLeft.GetNum() deleting and zeroing each bounds-checked element m_aLeft[i] (reporting assertion line 0x72b in "../commoninclude\exobase.h" via g_pExoBase->m_pAssertHandler if out of range), and calls m_aLeft.Clear() to release m_pElements and reset counts.
 * 3. Repeats the exact same ClearItems / element-delete / Clear sequence for m_lstRight and m_aRight.
 * 4. Tears down m_subObject (+0x1424), m_sPanelTag (+0x1418), both CExoArrayList buffers, the three CGuiLabel controls and CGuiButton via inlined compiler-generated destructors (nested SEH states 0x0b..0x13), both CGuiScrollList controls, and finally CGuiPanel::~CGuiPanel().
 * 
 * Compiler Codegen:
 * - Calling CExoArrayList::GetNum() inline emits `mov eax, [esi+0x1400]; cmp eax, ebx` before the first loop (matching exact 16-byte loop alignment padding), while relying on C++ `delete` for its implicit null check avoids duplicating the operator[] bounds check.
 */

struct CExoAssertHandler {
    void ReportAssertion(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoAssertHandler* m_pAssertHandler; // +0x08
};

extern CExoBase* g_pExoBase;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nStringLength;

    ~CExoString();
};

struct CExoSubObject {
    unsigned char m_data[0x10];
    ~CExoSubObject();
};

struct CGuiListItem {
    virtual ~CGuiListItem();
};

template <typename T>
struct CExoArrayList {
    int32_t m_nNum;       // +0x00
    int32_t m_nAllocated; // +0x04
    T* m_pElements;       // +0x08

    inline int32_t GetNum() const { return m_nNum; }

    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pAssertHandler->ReportAssertion(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void Clear() {
        if (m_pElements != 0) {
            delete[] m_pElements;
            m_pElements = 0;
            m_nAllocated = 0;
        }
        m_nNum = 0;
    }
};

struct CGuiControlBase {
    unsigned char m_data[0x98];
    ~CGuiControlBase();
};

struct CGuiControlStyle {
    unsigned char m_data[0xc4];
    ~CGuiControlStyle();
};

struct CGuiControlText {
    unsigned char m_data[0x94];
    ~CGuiControlText();
};

struct CGuiLabel : public CGuiControlBase {
    CGuiControlStyle m_style; // +0x98 (size 0xc4 -> +0x15c)
    CGuiControlText m_text;   // +0x15c (size 0x94 -> +0x1f0)
};

struct CGuiButton : public CGuiControlBase {
    unsigned char m_pad98[0x10];
    CGuiControlStyle m_styleNormal; // +0xa8 (size 0xc4 -> +0x16c)
    CGuiControlStyle m_styleHover;  // +0x16c (size 0xc4 -> +0x230)
    CGuiControlText m_text;         // +0x230 (size 0x94 -> +0x2c4)
};

struct CGuiScrollList {
    unsigned char m_data[0x54c];
    void ClearItems();
    ~CGuiScrollList();
};

struct CGuiPanel {
    unsigned char m_pad04[0xd0];
    virtual ~CGuiPanel();
};

struct CGuiDualListPanel : public CGuiPanel {
    CGuiScrollList m_lstLeft;                 // +0x00d4 (size 0x54c -> +0x0620)
    CGuiScrollList m_lstRight;                // +0x0620 (size 0x54c -> +0x0b6c)
    CGuiButton m_btnAction;                   // +0x0b6c (size 0x2c4 -> +0x0e30)
    CGuiLabel m_lblHeader0;                   // +0x0e30 (size 0x1f0 -> +0x1020)
    CGuiLabel m_lblHeader1;                   // +0x1020 (size 0x1f0 -> +0x1210)
    CGuiLabel m_lblHeader2;                   // +0x1210 (size 0x1f0 -> +0x1400)
    CExoArrayList<CGuiListItem*> m_aLeft;     // +0x1400 (size 0x0c -> +0x140c)
    CExoArrayList<CGuiListItem*> m_aRight;    // +0x140c (size 0x0c -> +0x1418)
    CExoString m_sPanelTag;                   // +0x1418 (size 0x0c -> +0x1424)
    CExoSubObject m_subObject;                // +0x1424

    virtual ~CGuiDualListPanel();
};

CGuiDualListPanel::~CGuiDualListPanel() {
    m_lstLeft.ClearItems();
    for (int32_t i = 0; i < m_aLeft.GetNum(); i++) {
        delete m_aLeft[i];
        m_aLeft[i] = 0;
    }
    m_aLeft.Clear();

    m_lstRight.ClearItems();
    for (int32_t j = 0; j < m_aRight.GetNum(); j++) {
        delete m_aRight[j];
        m_aRight[j] = 0;
    }
    m_aRight.Clear();
}
