// Function: je_crt_004e55e0
// Address:  0x004e55e0 (286 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:23:53.579Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e55e0
/*
 * Notes:
 * Indexed constructor for the 0x5C-byte polymorphic game record class (paired with CExoArrayList<CElem5C>::Allocate at 0x004E5460). It default-constructs its CResRef (+0x14), CExoString (+0x24), and 0x10-byte entry array (+0x44), then checks the global rules table at g_pRules->m_pTableD8 (+0xD8). If the table is non-null and nIdx < m_nCount, it copies the template entry via GetEntry(nIdx) (0x004E45A0) and operator= (0x004E52E0), then loops over m_list44 copying each entry initial/max field (+0x04) into its current field (+0x08) through bounds-checked operator[] (asserting line 0x72B). Modders inspecting stats, abilities, or combat style templates in g_pRules+0xD8 can trace how runtime instances clone and initialize their per-entry counters here.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CAssertSub {
    void AssertFail(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CAssertMgr {
    int32_t m_n00;
    int32_t m_n04;
    CAssertSub* m_pSub08;
};

extern CAssertMgr* g_pAssertMgr;

struct CResRef {
    uint32_t m_a[4];
    CResRef();
};

struct CExoString {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    CExoString();
    ~CExoString();
};

struct SEntry10 {
    int32_t m_n00;
    int32_t m_n04;
    int32_t m_n08;
    int32_t m_n0C;
};

struct CEntryList {
    int32_t m_nCount;
    int32_t m_nAlloc;
    SEntry10* m_pData;

    CEntryList() : m_nCount(0), m_nAlloc(0), m_pData(0) {}
    ~CEntryList();

    SEntry10& operator[](int32_t nIdx) {
        if (nIdx < 0 || nIdx >= m_nCount) {
            g_pAssertMgr->m_pSub08->AssertFail(0x72b, "array.h", 0);
        }
        return m_pData[nIdx];
    }
};

struct CElem5C;

struct CTableD8 {
    int32_t m_nCount;
    const CElem5C& GetEntry(int32_t nIdx);
};

struct CRules {
    char m_pad0[0xd8];
    CTableD8* m_pTableD8;
};

extern CRules* g_pRules;

struct CElem5C {
    char m_pad04[0x10];
    CResRef m_resRef14;
    CExoString m_s24;
    char m_pad30[0x14];
    CEntryList m_list44;
    char m_pad50[0x0c];

    CElem5C(int32_t nIdx);
    virtual ~CElem5C();
    CElem5C& operator=(const CElem5C& rhs);
};

CElem5C::CElem5C(int32_t nIdx) {
    CTableD8* pTable = g_pRules->m_pTableD8;
    if (pTable != 0 && nIdx < pTable->m_nCount) {
        *this = pTable->GetEntry(nIdx);
        for (int32_t i = 0; i < m_list44.m_nCount; i++) {
            m_list44[i].m_n08 = m_list44[i].m_n04;
        }
    }
}
