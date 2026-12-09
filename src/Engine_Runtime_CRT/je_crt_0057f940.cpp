// Function: je_crt_0057f940
// Address:  0x0057f940 (200 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:55:53.494Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057f940
/*
 * Notes:
 * Member function CGuiTextList::RemoveEntry(int nIndex) in the GUI text/journal list subsystem (0x0057f940, 200 bytes, __thiscall, 0-byte local frame).
 * 
 * Role and Algorithm:
 * Removes and destroys the STextEntry pointer at position nIndex in the embedded CEntryList m_Entries at offset 0x4B4 (fields: m_nCount at +0x00, m_nCapacity at +0x04, m_pData at +0x08). If nIndex < 0 or nIndex >= m_Entries.m_nCount, returns immediately without modifying state.
 * Otherwise, records whether the entry has m_nType == 7 (offset +0x00 of STextEntry) in bNeedsLayout, notifies the list via DetachEntryData(&m_Entries.GetAt(nIndex)->m_nData) (0x0051cbd0, passing entry offset +0x04), deletes the STextEntry object (invoking its non-trivial destructor 0x0057ebd0 and operator delete 0x006b2306 when non-null), and removes the slot via m_Entries.RemoveAt(nIndex) (0x0057ebe0). Finally, lowers m_nDirtyStartIndex (offset 0x538) to nIndex if nIndex < m_nDirtyStartIndex, and triggers RecalculateLayout() (0x0057f570) if bNeedsLayout is non-zero.
 * 
 * Compiler Codegen Notes:
 * All three accesses use the inline bounds-checked CEntryList::GetAt(int) returning STextEntry*& (asserting line 0x72b of ../commoninclude\exobase.h via g_pExoBase->m_pDebug->Assert at 0x006531f0). MSVC 7.1 optimizes out the first assert check (dominated by the entry guard) while retaining the second and third checks, spilling bNeedsLayout into the dead nIndex stack parameter slot [esp+0x10].
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct STextEntry {
    int m_nType;
    int m_nData;
    ~STextEntry();
};

class CEntryList {
public:
    int m_nCount;
    int m_nCapacity;
    STextEntry** m_pData;

    void RemoveAt(int nIndex);

    STextEntry*& GetAt(int nIndex) {
        if (nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

class CGuiTextList {
public:
    unsigned char m_pad00[0x4b4];
    CEntryList m_Entries;
    unsigned char m_pad4C0[0x78];
    int m_nDirtyStartIndex;

    void DetachEntryData(int* pData);
    void RecalculateLayout();
    void RemoveEntry(int nIndex);
};

void CGuiTextList::RemoveEntry(int nIndex) {
    if (nIndex < 0 || nIndex >= m_Entries.m_nCount) {
        return;
    }

    int bNeedsLayout = (m_Entries.GetAt(nIndex)->m_nType == 7);
    DetachEntryData(&m_Entries.GetAt(nIndex)->m_nData);
    delete m_Entries.GetAt(nIndex);
    m_Entries.RemoveAt(nIndex);

    if (nIndex < m_nDirtyStartIndex) {
        m_nDirtyStartIndex = nIndex;
    }
    if (bNeedsLayout) {
        RecalculateLayout();
    }
}
