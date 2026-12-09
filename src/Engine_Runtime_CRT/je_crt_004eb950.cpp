// Function: je_crt_004eb950
// Address:  0x004eb950 (589 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:04:21.435Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004eb950
/*
 * Notes:
 * Subsystem & Role:
 * `CGameArea::IsEntriesSorted` belongs to the BioWare Aurora Engine area management subsystem (`Engine_Runtime_CRT.cpp`) in Jade Empire: Special Edition. It verifies whether the area's `m_aEntries` list (`CExoArrayList<CAreaEntry*>` at `CGameArea+0xa10`) is sorted in ascending order by entry priority, with ties broken lexicographically by localized display name.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `CGameArea*`): area instance holding `m_aEntries` at offset `+0xa10` (`m_nNum` at `+0xa10`, `m_nArraySize` at `+0xa14`, `m_pElements` at `+0xa18`).
 * - `CAreaEntry`: entry record with localized TLK string reference `m_nNameStrRef` (`unsigned long`) at `+0x0c` and signed integer `m_nPriority` at `+0x30`.
 * - `g_pExoBase` (`CExoBase*`): global engine base object providing `m_pAssertHandler` (`+0x08`) and `m_pTlkTable` (`+0x10`).
 * 
 * Algorithm & Side Effects:
 * Iterates `i` from `0` while `i < m_aEntries.GetNum() - 1`. For each adjacent pair `(m_aEntries[i], m_aEntries[i + 1])`, checks whether `m_aEntries[i]->GetPriority() > m_aEntries[i + 1]->GetPriority()`, or whether priorities are equal and `g_pExoBase->GetTlkTable()->GetSimpleString(m_aEntries[i]->GetNameStrRef(), 1, 0) > g_pExoBase->GetTlkTable()->GetSimpleString(m_aEntries[i + 1]->GetNameStrRef(), 1, 0)`. If any adjacent pair violates the ordering, immediately returns `0`; otherwise returns `1` once the loop finishes (including when the array has 0 or 1 elements). Each `operator[]` access performs a bounds check (`nIndex < 0 || nIndex >= m_nNum`) and invokes `CExoAssertHandler::Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)` on failure.
 * 
 * Codegen Notes:
 * MSVC 7.1 emits SEH (`fs:[0]`) with conditional-temporary guard bitmask (`[esp+0x10]`) because the two `CExoString` temporaries returned by `CTlkTable::GetSimpleString` live inside the short-circuited `&&` branch and are destroyed conditionally via bitmask checks (`0x2` then `0x1`). Inline `GetPriority()`/`GetNameStrRef()` accessors evaluate the left operand's priority into `ebp` before indexing `i + 1`, while inline `GetNum()` emits `add eax, -1` on the loop entry guard and aligns the scratch register round-robin phase.
 */

// CGameArea::IsEntriesSorted - BioWare Aurora Engine Area Entry Sort Verification

class CExoAssertHandler {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    ~CExoString();
    int operator>(const CExoString& rOther) const;
};

class CTlkTable {
public:
    CExoString GetSimpleString(unsigned long nStrRef, int bArg2, int bArg3);
};

class CExoBase {
public:
    unsigned char m_nPad00[0x08];
    CExoAssertHandler* m_pAssertHandler;
    unsigned char m_nPad0c[0x04];
    CTlkTable* m_pTlkTable;

    CExoAssertHandler* GetAssertHandler() { return m_pAssertHandler; }
    CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    int GetNum() const { return m_nNum; }

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->GetAssertHandler()->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CAreaEntry {
    unsigned char m_nPad00[0x0c];
    unsigned long m_nNameStrRef;    // +0x0c
    unsigned char m_nPad10[0x20];
    int m_nPriority;                // +0x30

    int GetPriority() const { return m_nPriority; }
    unsigned long GetNameStrRef() const { return m_nNameStrRef; }
};

class CGameArea {
public:
    unsigned char m_nPad00[0xa10];
    CExoArrayList<CAreaEntry*> m_aEntries; // +0xa10

    int IsEntriesSorted();
};

int CGameArea::IsEntriesSorted() {
    for (int i = 0; i < m_aEntries.GetNum() - 1; i++) {
        if ((m_aEntries[i]->GetPriority() > m_aEntries[i + 1]->GetPriority()) ||
            (m_aEntries[i]->GetPriority() == m_aEntries[i + 1]->GetPriority() &&
             g_pExoBase->GetTlkTable()->GetSimpleString(m_aEntries[i]->GetNameStrRef(), 1, 0) >
             g_pExoBase->GetTlkTable()->GetSimpleString(m_aEntries[i + 1]->GetNameStrRef(), 1, 0))) {
            return 0;
        }
    }
    return 1;
}
