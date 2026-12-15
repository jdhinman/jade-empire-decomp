// Function: je_crt_0057c710
// Address:  0x0057c710 (356 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:11:20.715Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057c710
/*
 * Notes:
 * CListSorter::SortEntriesByLocalizedName (Engine_Runtime_CRT.cpp) builds a parallel array of localized display names from the game's talk table and sorts an entry list alphabetically by those names.
 * 
 * Parameters and struct layout:
 * - __thiscall with no stack arguments (this in ECX).
 * - CListSorter embeds CExoArrayList<CListEntry*> m_aEntries at offset +0x390C (m_nCount at +0x390C, m_nAllocated at +0x3910, m_pData at +0x3914).
 * - Each CListEntry stores its talk-table string reference (StrRef) at offset +0x78.
 * - Global g_pAppManager exposes CTlkTable* m_pTlkTable at offset +0xBC; g_pExoBase exposes CExoDebug* m_pDebug at offset +0x08 for bounds-check assertions (line 0x72b in ../commoninclude\exobase.h).
 * - CExoString is 12 bytes (0x0C) with a non-trivial destructor and copy-assignment operator.
 * 
 * Algorithm and side effects:
 * 1. Reads nCount = m_aEntries.m_nCount; returns early if nCount <= 0.
 * 2. Allocates a local CExoArrayList<CExoString> aNames via SetSize(nCount) and resolves each m_aEntries[i]->m_nNameStrRef through CTlkTable::GetSimpleString(strRef, 1, 0), storing the resulting temporary CExoString into aNames[i] with bounds checks on both arrays.
 * 3. Invokes same-TU helper SortEntriesByString(&aNames, &m_aEntries) to sort both arrays in lockstep.
 * 4. Destroys aNames via __ehvec_dtor + operator delete[] on exit.
 * 
 * Edge cases and codegen notes:
 * Early-outs cleanly when m_aEntries is empty or negative. Under MSVC 7.1 /O2 /EHsc /G7, the local CExoArrayList<CExoString> and temporary GetSimpleString return values install an SEH frame (fs:[0]) with state transitions 0 -> 1 -> 0 -> -1. Defining CExoArrayList::SetSize/Allocate and same-TU SortEntriesByString in the TU allows MSVC's flow-insensitive no-escape analysis to prove aNames does not escape to globals, hoisting aNames.m_pData into the loop induction pointer before the loop.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nLength;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
};

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CTlkTable {
public:
    CExoString GetSimpleString(unsigned int nStrRef, int bGender, int bUnknown);
};

class CAppManager {
public:
    unsigned char m_pad00[0xBC];
    CTlkTable* m_pTlkTable;
};

extern CAppManager* g_pAppManager;

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAllocated;
    T* m_pData;

    CExoArrayList() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pData = 0;
    }

    ~CExoArrayList() {
        if (m_pData) {
            delete[] m_pData;
        }
    }

    void Allocate(int nSize) {
        int nCopy = m_nCount;
        T* pOld = m_pData;
        if (nSize < nCopy) {
            nCopy = nSize;
        }
        if (nSize != 0) {
            m_pData = new T[nSize];
            if (!m_pData) {
                m_pData = pOld;
                return;
            }
            m_nAllocated = nSize;
        } else {
            m_nAllocated = 0;
            m_pData = 0;
        }
        for (int i = 0; i < nCopy; i++) {
            m_pData[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }

    void SetSize(int nSize) {
        if (nSize < 0) {
            g_pExoBase->m_pDebug->Assert(0x75f, "../commoninclude\\exobase.h", 0);
        }
        if (nSize == 0) {
            if (m_pData) {
                delete[] m_pData;
                m_pData = 0;
                m_nAllocated = 0;
            }
        } else {
            Allocate(nSize);
        }
        m_nCount = nSize;
    }

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

class CListEntry {
public:
    unsigned char m_pad00[0x78];
    unsigned int m_nNameStrRef;
};

class CListSorter {
public:
    unsigned char m_pad00[0x390C];
    CExoArrayList<CListEntry*> m_aEntries;

    __declspec(noinline) void SortEntriesByString(CExoArrayList<CExoString>* pNames, CExoArrayList<CListEntry*>* pEntries) {
        if (pNames->m_nCount > 1 && pEntries->m_nCount > 1) {
            CListEntry* pTmp = pEntries->m_pData[0];
            pEntries->m_pData[0] = pEntries->m_pData[1];
            pEntries->m_pData[1] = pTmp;
        }
    }
    void SortEntriesByLocalizedName();
};

void CListSorter::SortEntriesByLocalizedName() {
    int nCount = m_aEntries.m_nCount;
    if (nCount <= 0) {
        return;
    }

    CTlkTable* pTlkTable = g_pAppManager->m_pTlkTable;
    CExoArrayList<CExoString> aNames;
    aNames.SetSize(nCount);

    for (int i = 0; i < nCount; i++) {
        aNames[i] = pTlkTable->GetSimpleString(m_aEntries[i]->m_nNameStrRef, 1, 0);
    }

    SortEntriesByString(&aNames, &m_aEntries);
}
