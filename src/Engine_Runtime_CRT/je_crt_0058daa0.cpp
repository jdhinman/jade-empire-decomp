// Function: je_crt_0058daa0
// Address:  0x0058daa0 (369 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:06:29.479Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058daa0
/*
 * Notes:
 * Role & Subsystem:
 * CPanelJournal::OnPreviousEntryEvent handles "scroll/select previous entry" navigation input on a two-tab GUI journal/lore panel in the Aurora Engine UI subsystem (Engine_Runtime_CRT / GUI panels). It wraps backward through the active tab's entry array to select the previous unlocked or non-empty item.
 * 
 * Parameters & Key Struct Layout:
 * - this (CPanelJournal*, ecx): Panel object with vtable +0x08 OnSecondarySelected(CSecondaryEntry*, int), +0xd4 m_nActiveTab (0 = secondary list, 1 = primary list), +0x898 CExoArrayList<CSecondaryEntry*> m_aSecondaryEntries, +0x8a4 CExoArrayList<SCategoryEntry> m_aPrimaryEntries (496-byte stride = 0x1f0, m_nFlags at +0x38), +0x2484 m_nSelectedSecondary, +0x2488 m_nSelectedPrimary.
 * - pSender (void*): Originating control (unused).
 * - nEvent (int): Event code; handler returns immediately unless nEvent == 1.
 * 
 * Algorithm & Side Effects:
 * 1. Returns if nEvent != 1.
 * 2. When m_nActiveTab == 1 && m_aPrimaryEntries.m_nNum != 0, starts at nIdx = m_nSelectedPrimary - 1 and scans up to m_aPrimaryEntries.m_nNum entries backward (wrapping nIdx < 0 to m_nNum - 1). On the first entry with (m_nFlags & 2) != 0, calls SelectPrimaryEntry(nIdx) and returns.
 * 3. Otherwise when m_nActiveTab == 0 && m_aSecondaryEntries.m_nNum != 0, scans backward from m_nSelectedSecondary - 1 looking for an entry with m_sLabel != "". On match, calls SelectSecondaryEntry(nIdx) and invokes virtual OnSecondarySelected(m_aSecondaryEntries[m_nSelectedSecondary], 0).
 * 
 * Compiler Codegen Details:
 * Force-inlining CExoArrayList::operator[] (bounds assert exobase.h:1835) inlines all three array accesses without spilling &m_aSecondaryEntries. Combining m_nActiveTab == 1 && m_aPrimaryEntries.m_nNum != 0 keeps m_nActiveTab live in ecx across the empty-list check so the else-if branch can test ecx directly and MSVC 7.1 (/O2 /G7) CSEs sub edi, 1 into sub edi, ecx, matching all 122 instructions.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nAllocTag;

    int operator!=(const char* szOther);
};

struct SCategoryEntry {
    int m_nPad0[14];
    unsigned char m_nFlags;
    unsigned char m_nPad39[439];
};

class CSecondaryEntry {
public:
    int m_nPad0[80];
    CExoString m_sLabel;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    __forceinline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pErrorHandler->AssertFailed(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CPanelJournal {
public:
    virtual void V00();
    virtual void V04();
    virtual void OnSecondarySelected(CSecondaryEntry* pEntry, int nFlag);

    int m_nPad4[52];
    int m_nActiveTab;
    int m_nPadD8[496];
    CExoArrayList<CSecondaryEntry*> m_aSecondaryEntries;
    CExoArrayList<SCategoryEntry> m_aPrimaryEntries;
    int m_nPad8B0[1781];
    int m_nSelectedSecondary;
    int m_nSelectedPrimary;

    void SelectPrimaryEntry(int nIndex);
    void SelectSecondaryEntry(int nIndex);
    void OnPreviousEntryEvent(void* pSender, int nEvent);
};

void CPanelJournal::OnPreviousEntryEvent(void* pSender, int nEvent) {
    if (nEvent != 1) {
        return;
    }
    if (m_nActiveTab == 1 && m_aPrimaryEntries.m_nNum != 0) {
        int nIdx = m_nSelectedPrimary - 1;
        for (int i = 0; i < m_aPrimaryEntries.m_nNum; ++i) {
            if (nIdx < 0) {
                nIdx = m_aPrimaryEntries.m_nNum - 1;
            }
            if ((m_aPrimaryEntries[nIdx].m_nFlags & 2) != 0) {
                SelectPrimaryEntry(nIdx);
                return;
            }
            --nIdx;
        }
    } else if (m_nActiveTab == 0 && m_aSecondaryEntries.m_nNum != 0) {
        int nIdx = m_nSelectedSecondary - 1;
        for (int i = 0; i < m_aSecondaryEntries.m_nNum; ++i) {
            if (nIdx < 0) {
                nIdx = m_aSecondaryEntries.m_nNum - 1;
            }
            if (m_aSecondaryEntries[nIdx]->m_sLabel != "") {
                SelectSecondaryEntry(nIdx);
                OnSecondarySelected(m_aSecondaryEntries[m_nSelectedSecondary], 0);
                return;
            }
            --nIdx;
        }
    }
}
