// Function: je_crt_004e1de0
// Address:  0x004e1de0 (272 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:17:08.567Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e1de0
/*
 * Notes:
 * Performs a linear name-to-row-index lookup in the global 2DA table stored at slot 12 (0xc, offset +0x30 in the pointer array) of the 2DA manager (g_p2DAMgr->m_pArr). On each iteration, it bounds-checks the 2DA array count against 12 (asserting at line 0x72b via g_pAssert->m_pLog08->je_res_006531f0 if out of range), queries the total row count from virtual slot +0x8 on the embedded table at entry+0x1c, reads column 0 of row i into a local CExoString via virtual slot +0xc, and compares it against the target string via CExoString::operator== (je_crt_00653860). On a match, it destroys the temporary string (je_render_005a1a50) and returns the 16-bit row index i; if no row matches, it returns sentinel 0xff. Modders adding rows to 2DA slot 12 should keep labels unique in column 0 and avoid relying on row index 255 (0xff), which collides with the not-found sentinel.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
    int32_t operator==(const CExoString& rhs) const;
};

struct CAssertLog {
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CAssertMgr {
    char m_pad0[0x8];
    CAssertLog* m_pLog08;
};

extern CAssertMgr* g_pAssert;

struct C2DATable {
    virtual void V00();
    virtual void V04();
    virtual int32_t GetNumRows();
    virtual void GetString(int32_t nRow, int32_t nCol, CExoString* pOut);
};

struct C2DAEntry {
    char m_pad0[0x1c];
    C2DATable m_table;
};

struct C2DAArray {
    int32_t m_n00;
    int32_t m_nCount;
    int32_t m_nAlloc;
    C2DAEntry** m_pData;

    C2DAEntry* operator[](int32_t nIdx) {
        if (m_nCount <= nIdx) {
            g_pAssert->m_pLog08->Assert(0x72b, "ExoArrayList.h", 0);
        }
        return m_pData[nIdx];
    }
};

struct C2DAMgr {
    C2DAArray* m_pArr;
};

extern C2DAMgr* g_p2DAMgr;

uint16_t __cdecl Find2DARow(const CExoString& sTarget) {
    CExoString sRow;
    for (uint16_t i = 0; i < (*g_p2DAMgr->m_pArr)[0xc]->m_table.GetNumRows(); i++) {
        (*g_p2DAMgr->m_pArr)[0xc]->m_table.GetString(i, 0, &sRow);
        if (sRow == sTarget) {
            return i;
        }
    }
    return 0xff;
}
