// Function: je_crt_0045a500
// Address:  0x0045a500 (198 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:40:06.345Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045a500
/*
 * Notes:
 * Function: CJournalQuest::CompleteQuest()
 * Subsystem: Gameplay / Quest Journal System (cjournal.cpp)
 * 
 * Role: Marks a CJournalQuest as completed by deactivating every CJournalTaskLink in m_aTaskLinks via SetActive(false), then clearing the active flag bit (0x04) and setting the completed flag bit (0x08) on the quest's m_nFlags byte.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CJournalQuest:
 *   - +0x38: unsigned char m_nFlags (bit 2 = active/0x04, bit 3 = completed/0x08).
 *   - +0x54: CExoArrayList<CJournalTaskLink*> m_aTaskLinks (m_nCount at +0x54, m_pElements at +0x5c).
 * - CJournalTaskLink (SetActive at 0x0045a280, GetTask at 0x0045a230):
 *   - +0x10: CJournalTaskGroup* m_pTaskGroup (GetTask(int) at 0x00459df0, SetLabel at 0x00459a00, m_sLabel at +0x14, m_nFlags at +0x38).
 *   - +0x16 bit 1 (0x02): unsigned char m_bActive : 1.
 *   - +0x18: CExoArrayList<char> m_aTaskIds.
 * - CJournalTask +0x28: CJournalText m_sLabel (CExoString at +0x00, m_nStrRef at +0x0c, m_nTokenId at +0x10; CExoString::operator= at 0x00653700).
 * 
 * Algorithm & Side Effects:
 * 1. Loops i = 0 .. m_aTaskLinks.m_nCount - 1 using bounds-checked operator[] (exobase.h line 0x72b) and calls m_aTaskLinks[i]->SetActive(false).
 * 2. Clears bit 2 (0x04) and sets bit 3 (0x08) of this->m_nFlags.
 * 
 * Compiler Notes:
 * MSVC 7.1 fully inlines SetActive(false), GetTask(0), IsValid(), and SetLabel() into CompleteQuest(). Because m_bActive is a bitfield, MSVC emits and BYTE PTR [esi+0x16], 0xfd followed by test BYTE PTR [esi+0x16], 0x2 without constant-folding away the unreachable active branch, and constant-folds the 0 < 0 bounds assert inside GetTask(0).
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;

    int IsEmpty() const {
        return (m_sString == 0 || m_sString[0] == '\0');
    }

    CExoString& operator=(const CExoString& sOther);
};

struct CJournalText {
    CExoString m_sText;
    unsigned int m_nReserved08;
    int m_nStrRef;
    int m_nTokenId;

    int IsValid() const {
        return (m_nStrRef != -1 || !m_sText.IsEmpty());
    }

    CJournalText& operator=(const CJournalText& rhs) {
        m_nStrRef = rhs.m_nStrRef;
        m_sText = rhs.m_sText;
        m_nTokenId = rhs.m_nTokenId;
        return *this;
    }
};

template <class T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CJournalTask {
    unsigned char m_pad00[0x28];
    CJournalText m_sLabel;
};

struct CJournalTaskGroup {
    unsigned char m_pad00[0x14];
    CJournalText m_sLabel;
    unsigned char m_pad28[0x10];
    unsigned char m_nFlags;

    void SetLabel(const CJournalText& rhs) {
        m_sLabel = rhs;
    }

    CJournalTask* GetTask(int nTaskId);
};

struct CJournalTaskLink {
    unsigned char m_pad00[0x10];
    CJournalTaskGroup* m_pTaskGroup;
    unsigned char m_pad14[0x2];
    unsigned char m_bBit0 : 1;
    unsigned char m_bActive : 1;
    unsigned char m_bRest : 6;
    unsigned char m_pad17;
    CExoArrayList<char> m_aTaskIds;

    CJournalTask* GetTask(int nIndex) {
        if (nIndex >= m_aTaskIds.m_nCount) {
            return 0;
        }
        return m_pTaskGroup->GetTask(m_aTaskIds[nIndex]);
    }

    void SetActive(bool bActive) {
        m_bActive = bActive;
        if (m_bActive && m_pTaskGroup && !(m_pTaskGroup->m_nFlags & 4)) {
            CJournalTask* pTask = GetTask(0);
            if (pTask && pTask->m_sLabel.IsValid()) {
                m_pTaskGroup->SetLabel(pTask->m_sLabel);
            }
            m_pTaskGroup->m_nFlags |= 0x10;
        }
    }
};

class CJournalQuest {
public:
    unsigned char m_pad00[0x38];
    unsigned char m_nFlags;
    unsigned char m_pad39[0x1b];
    CExoArrayList<CJournalTaskLink*> m_aTaskLinks;

    void CompleteQuest();
};

void CJournalQuest::CompleteQuest() {
    for (int i = 0; i < m_aTaskLinks.m_nCount; i++) {
        m_aTaskLinks[i]->SetActive(false);
    }

    m_nFlags &= ~4;
    m_nFlags |= 8;
}
