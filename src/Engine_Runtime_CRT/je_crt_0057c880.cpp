// Function: je_crt_0057c880
// Address:  0x0057c880 (449 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T10:20:37.588Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057c880
/*
 * Notes:
 * Refreshes the display names for the entry list at this+0x390c and then sorts the list by name. __thiscall, no stack arguments. If the list is empty it returns at once. Otherwise it calls a list preparation method, builds a temporary array of 12-byte strings, and for each entry looks up a 188-byte rule record by id in the table at app manager +0xac, +0xc, +0x4c. Record field +0x74 is a row number in 2DA table 0x2b; column 0 of that row is a string reference, or 0 when the cell lookup fails, and the talk table turns it into a string. An id outside the table uses row 0. The names and entries are then passed together to the sort routine at 0057c530. Class, member and method names are inferred, and the sort and array bodies in this file are reconstructions, not verified matches. Compiler note: the element pointer of the temporary array is only kept in a stack slot across the loop when the compiler can see the bodies of the array and sort methods in the same file.
 */

struct CExoDebug {
    void AssertFail(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;

    CExoString();
    ~CExoString();
    CExoString(const CExoString& rhs);
    CExoString& operator=(const CExoString& rhs);
    int operator>(const CExoString& rhs) const;
};

template <class T>
struct CExoArray {
    int m_nSize;
    int m_nAlloc;
    T* m_pElements;

    CExoArray() {
        m_nSize = 0;
        m_nAlloc = 0;
        m_pElements = 0;
    }

    ~CExoArray() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void SetSize(int nSize);

    void DelIndex(int nIndex);
    void Insert(const T& item, int nIndex);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nSize) {
            g_pExoBase->m_pDebug->AssertFail(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

template <class T>
void CExoArray<T>::SetSize(int nSize) {
    if (nSize > m_nAlloc) {
        m_nAlloc = nSize;
        T* pOld = m_pElements;
        m_pElements = new T[nSize];
        for (int i = 0; i < m_nSize; i++) {
            m_pElements[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }
    m_nSize = nSize;
}

template <class T>
void CExoArray<T>::DelIndex(int nIndex) {
    if (nIndex < 0 || nIndex >= m_nSize) {
        g_pExoBase->m_pDebug->AssertFail(0x7ee, "../commoninclude\\exobase.h", 0);
    }
    m_nSize--;
    for (; nIndex < m_nSize; nIndex++) {
        m_pElements[nIndex] = m_pElements[nIndex + 1];
    }
    if (m_nSize < 0) {
        g_pExoBase->m_pDebug->AssertFail(0x7f5, "../commoninclude\\exobase.h", 0);
    }
}

template <class T>
void CExoArray<T>::Insert(const T& item, int nIndex) {
    SetSize(m_nSize + 1);
    for (int i = m_nSize - 1; i > nIndex; i--) {
        m_pElements[i] = m_pElements[i - 1];
    }
    m_pElements[nIndex] = item;
}

struct C2DA {
    int GetINTEntry(int nRow, int nColumn, int* pValue);
};

struct C2DAManager {
    C2DA* Get2DA(int nTableId);
};

struct CRulesGlobal {
    C2DAManager* m_p2DAManager;
};

extern CRulesGlobal* g_pRules;

struct CTlkTable {
    CExoString GetString(int nStrRef, int bGender, int bFlag);
};

struct CRuleRecord {
    unsigned char m_pad00[0x74];
    int m_n2DARow;
    unsigned char m_pad78[0x44];
};

struct CRuleTable {
    CRuleRecord* m_pRecords;
    unsigned int m_nNumRecords;

    CRuleRecord* GetRecord(unsigned int nIndex) {
        if (nIndex < m_nNumRecords) {
            return &m_pRecords[nIndex];
        }
        return 0;
    }
};

struct CRuleTableHolder {
    unsigned char m_pad00[0x4c];
    CRuleTable m_table;
};

struct CGameDatabase {
    unsigned char m_pad00[0xc];
    CRuleTableHolder* m_pTableHolder;
};

struct CAppManager {
    unsigned char m_pad00[0xac];
    CGameDatabase* m_pDatabase;
    unsigned char m_padb0[0xc];
    CTlkTable* m_pTlkTable;

    CGameDatabase* GetDatabase() { return m_pDatabase; }
};

extern CAppManager* g_pAppManager;

struct CListEntry {
    unsigned int m_nRecordId;
};

static inline int ReadIntOrZero(C2DA* p2DA, int nRow, int nCol) {
    int nVal;
    return p2DA->GetINTEntry(nRow, nCol, &nVal) ? nVal : 0;
}

class CGuiStylesPanel {
public:
    unsigned char m_pad00[0x390c];
    CExoArray<CListEntry*> m_aItems;

    void PrepareList();
    void SortByName(CExoArray<CExoString>& aNames, CExoArray<CListEntry*>& aItems);
    void RefreshEntryNames();
};

void CGuiStylesPanel::SortByName(CExoArray<CExoString>& aNames, CExoArray<CListEntry*>& aItems) {
    int nCount = aNames.m_nSize;
    for (int i = 0; i < nCount; i++) {
        int nFirst = i;
        for (int j = i + 1; j < nCount; j++) {
            if (aNames[nFirst] > aNames[j]) {
                nFirst = j;
            }
        }
        if (nFirst > i) {
            CExoString sName = aNames[nFirst];
            aNames.DelIndex(nFirst);
            aNames.Insert(sName, i);

            CListEntry* pItem = aItems[nFirst];
            aItems.DelIndex(nFirst);
            aItems.Insert(pItem, i);
        }
    }
}

void CGuiStylesPanel::RefreshEntryNames() {
    int nCount = m_aItems.m_nSize;
    if (nCount <= 0) {
        return;
    }

    PrepareList();

    CExoArray<CExoString> aNames;
    aNames.SetSize(nCount);

    C2DA* p2DA = g_pRules->m_p2DAManager->Get2DA(0x2b);
    CTlkTable* pTlkTable = g_pAppManager->m_pTlkTable;

    for (int i = 0; i < nCount; i++) {
        CRuleRecord* pRecord = g_pAppManager->GetDatabase()->m_pTableHolder->m_table.GetRecord(m_aItems[i]->m_nRecordId);
        int nRow = 0;
        if (pRecord) {
            nRow = pRecord->m_n2DARow;
        }
        int nStrRef = ReadIntOrZero(p2DA, nRow, 0);
        aNames[i] = pTlkTable->GetString(nStrRef, 1, 0);
    }

    SortByName(aNames, m_aItems);
}
