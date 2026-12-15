// Function: je_crt_0057efa0
// Address:  0x0057efa0 (436 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:36:57.219Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057efa0
/*
 * Notes:
 * Virtual destructor for a dynamic-label GUI panel (`CGuiDynamicLabelPanel::~CGuiDynamicLabelPanel`, vtable `0x6ffff8`, derived from `CGuiPanel` at `0x0000`..`0x00d3`).
 * 
 * Member layout & teardown sequence (SEH states `0x4`..`-1` plus inlined sub-states):
 * - Destructor body (`state 0x4`): caches `nCount = m_aEntries.m_nNumElements` (`+0x4b4`) and iterates `i = 0 .. nCount - 1`, deleting each non-null `SGuiLabelEntry*` in `m_aEntries[i]` and setting the slot to `0`. Each `m_aEntries[i]` access includes the `CExoArrayList` bounds-check assertion (`../commoninclude\exobase.h`, line `1835`). Deleting an `SGuiLabelEntry` inlines `~CGuiLabel()` on `entry+0x04` (`~CGuiBorder` at `+0x15c`, `~CGuiTextBlock` at `+0x98`, `~CGuiControl` at `+0x00`, SEH states `6..4`) before calling `operator delete(entry)`.
 * - `m_aSlotNames[10]` (`+0x4c0`, `state 0x3`): 10 `CExoString` elements (`0x0c` B each), torn down via `__ehvec_dtor` calling `CExoString::~CExoString` (`0x5a1a50`).
 * - `m_aEntries` (`+0x4b4`, `state 0x2`): `CExoArrayList<SGuiLabelEntry*>`, frees its pointer array (`+0x4bc`) if non-null.
 * - `m_lblSecondary` (`+0x2c4`, `state 0x1`, sub-states `8, 7`) and `m_lblPrimary` (`+0x0d4`, `state 0x0`, sub-states `10, 9`): two embedded `CGuiLabel` members (`0x1f0` B each) whose compiler-generated destructors inline directly into the panel destructor.
 * - Base class (`state -1`): invokes `CGuiPanel::~CGuiPanel()` (`0x51e490`).
 */

#include <stddef.h>

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    ~CExoString();
};

template <class T>
class CExoArrayList {
public:
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElements;

    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGuiPanel {
public:
    unsigned char m_pad04[0xd0];
    virtual ~CGuiPanel();
};

class CGuiControl {
public:
    unsigned char m_data[0x98];
    ~CGuiControl();
};

class CGuiTextBlock {
public:
    unsigned char m_data[0xc4];
    ~CGuiTextBlock();
};

class CGuiBorder {
public:
    unsigned char m_data[0x94];
    ~CGuiBorder();
};

class CGuiLabel : public CGuiControl {
public:
    CGuiTextBlock m_text;
    CGuiBorder m_border;
};

struct SGuiLabelEntry {
    int m_nEntryId;
    CGuiLabel m_label;
};

class CGuiDynamicLabelPanel : public CGuiPanel {
public:
    CGuiLabel m_lblPrimary;
    CGuiLabel m_lblSecondary;
    CExoArrayList<SGuiLabelEntry*> m_aEntries;
    CExoString m_aSlotNames[10];

    virtual ~CGuiDynamicLabelPanel();
};

CGuiDynamicLabelPanel::~CGuiDynamicLabelPanel() {
    int nCount = m_aEntries.m_nNumElements;
    for (int i = 0; i < nCount; ++i) {
        delete m_aEntries[i];
        m_aEntries[i] = 0;
    }
}
