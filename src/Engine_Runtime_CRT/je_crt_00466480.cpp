// Function: je_crt_00466480
// Address:  0x00466480 (324 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:16:21.795Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00466480
/*
 * Notes:
 * CPlayerStats::CPlayerStats() is the constructor for the player statistics container (originally in .\cplayerstats.cpp, line 122), initializing its dynamic arrays and populating the stat entry table from 2DA table 0x35.
 * 
 * Object layout of CPlayerStats (0x40 bytes, non-virtual):
 * - +0x00: int m_nField00 (zeroed before 2DA load)
 * - +0x04..+0x0F: CExoArrayList<CPlayerStatEntry*> m_lstStats (EH state 0)
 * - +0x10..+0x1B: CExoArrayList<void*> m_lstField10 (EH state 1)
 * - +0x1C..+0x2F: five 32-bit counters/fields (m_nField1C..m_nField2C, zeroed after the 2DA loop)
 * - +0x30..+0x3B: CExoArrayList<void*> m_lstField30 (EH state 2)
 * - +0x3C: int m_nField3C (zeroed before 2DA load)
 * 
 * Algorithm and side effects:
 * 1. Default-constructs all three CExoArrayList members under MSVC SEH states 0..2 and zeros m_nField00 and m_nField3C.
 * 2. Fetches 2DA table 0x35 via g_pRules->m_p2DAManager->Get2DA(0x35). If NULL, asserts via CExoDebug::Assert(122, ".\\cplayerstats.cpp", NULL).
 * 3. Iterates row index i from 0 to p2DA->m_table.GetNumRows() - 1 (virtual slot +0x08 on the embedded table at +0x1C). For each row, allocates an 8-byte POD CPlayerStatEntry (m_nId, m_nValue), reads integer column 0 via C2DA::GetINTEntry(i, 0, &nValue) (defaulting to 0 if the lookup fails), sets m_nValue = 0, and appends the entry to m_lstStats via CExoArrayList::Add (asserting at exobase.h line 1916 and growing capacity from 16 by doubling).
 * 4. Zeros m_nField1C through m_nField2C and returns this.
 * 
 * Codegen notes:
 * - Under MSVC 7.1 (/O2 /EHsc), the ternary GetINTEntry(i, 0, &nValue) ? nValue : 0 compiles to branchless neg/sbb/and, and the compiler elides the intermediate EH state 1 write between trivial zero-initializations of m_lstField10 and m_lstField30.
 */

#include <stddef.h>

class CExoDebug {
public:
    void Assert(int nLine, const char* sFileName, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    CExoArrayList() : m_nNum(0), m_nArraySize(0), m_pElement(0) {}
    ~CExoArrayList();

    void Allocate(int nSize);
    void Add(T elem) {
        if (m_nNum > m_nArraySize) {
            g_pExoBase->m_pExoDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 16);
        }
        m_pElement[m_nNum] = elem;
        m_nNum++;
    }
};

class C2DATable {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual int GetNumRows();
};

class C2DA {
public:
    unsigned char m_pad00[0x1c];
    C2DATable m_table;

    int GetINTEntry(int nRow, int nCol, int* pValue);
};

class C2DAManager {
public:
    C2DA* Get2DA(int nTableId);
};

class CRules {
public:
    C2DAManager* m_p2DAManager;
};

extern CRules* g_pRules;

struct CPlayerStatEntry {
    int m_nId;
    int m_nValue;
};

class CPlayerStats {
public:
    int m_nField00;
    CExoArrayList<CPlayerStatEntry*> m_lstStats;
    CExoArrayList<void*> m_lstField10;
    int m_nField1C;
    int m_nField20;
    int m_nField24;
    int m_nField28;
    int m_nField2C;
    CExoArrayList<void*> m_lstField30;
    int m_nField3C;

    CPlayerStats();
};

CPlayerStats::CPlayerStats() {
    m_nField00 = 0;
    m_nField3C = 0;

    C2DA* p2DA = g_pRules->m_p2DAManager->Get2DA(0x35);
    if (p2DA == NULL) {
        g_pExoBase->m_pExoDebug->Assert(0x7a, ".\\cplayerstats.cpp", 0);
    }

    for (int i = 0; i < p2DA->m_table.GetNumRows(); i++) {
        CPlayerStatEntry* pEntry = new CPlayerStatEntry;
        int nValue;
        pEntry->m_nId = p2DA->GetINTEntry(i, 0, &nValue) ? nValue : 0;
        pEntry->m_nValue = 0;
        m_lstStats.Add(pEntry);
    }

    m_nField1C = 0;
    m_nField20 = 0;
    m_nField24 = 0;
    m_nField28 = 0;
    m_nField2C = 0;
}
