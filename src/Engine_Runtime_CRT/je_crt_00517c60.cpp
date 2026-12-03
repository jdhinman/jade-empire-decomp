// Function: je_crt_00517c60
// Address:  0x00517c60 (219 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:28:59.200Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00517c60
/*
 * Notes:
 * CGuiListSelect::SelectByName searches 2DA table index 0x14 (20) for a row whose column-1 string matches the by-value CExoString parameter sTarget (case-insensitively) and selects that row in the GUI list. It accesses the table via the inlined bounds-checked accessor C2DATableMgr::GetTable(0x14) (which asserts m_nCount > 0x14 at line 0x72b via g_pDebugRoot->GetAssert()->AssertFail), queries the row count through virtual slot +0x08 on m_sub1C, and constructs a reusable CExoString sRow under EH state 1. For each row i from 0 to nRows-1, it reads column 1 via virtual slot +0x0c (GetStringEntry) and compares it with sTarget via CompareNoCase; on the first match it calls SelectRow(i) and breaks out, destroying sRow and sTarget before returning. Modders extending 2DA table 0x14 can add entries that will automatically be matched by name here.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString();
    ~CExoString();
    int32_t CompareNoCase(const CExoString& rhs);
};

class CAssertMgr {
public:
    void AssertFail(int32_t line, const char* szFile, int32_t flag);
};

class CDebugRoot {
public:
    uint32_t m_pad00[2];
    CAssertMgr* m_pAssert;
    CAssertMgr* GetAssert() { return m_pAssert; }
};

extern CDebugRoot* g_pDebugRoot;

class C2DASub {
public:
    virtual void V0();
    virtual void V1();
    virtual int32_t GetRowCount();
    virtual int32_t GetStringEntry(int32_t nRow, int32_t nCol, CExoString* pOut);
};

class C2DA {
public:
    uint8_t m_pad00[0x1c];
    C2DASub m_sub1C;
};

class C2DATableMgr {
public:
    uint32_t m_pad00;
    int32_t m_nCount;
    uint32_t m_pad08;
    C2DA** m_ppTables;

    C2DA* GetTable(int32_t idx) {
        if (m_nCount <= idx) {
            g_pDebugRoot->GetAssert()->AssertFail(0x72b, "file.cpp", 0);
        }
        return m_ppTables[idx];
    }
};

class CSingleton {
public:
    C2DATableMgr* m_pMgr;
};

extern CSingleton* g_pSingleton;

class CGuiListSelect {
public:
    void SelectRow(int32_t nRow);
    void SelectByName(CExoString sTarget);
};

void CGuiListSelect::SelectByName(CExoString sTarget) {
    C2DA* p2DA = g_pSingleton->m_pMgr->GetTable(0x14);
    C2DASub* pSub = &p2DA->m_sub1C;
    int32_t nRows = pSub->GetRowCount();
    CExoString sRow;
    for (int32_t i = 0; i < nRows; ++i) {
        pSub->GetStringEntry(i, 1, &sRow);
        if (sRow.CompareNoCase(sTarget)) {
            SelectRow(i);
            break;
        }
    }
}
