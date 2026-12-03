// Function: je_game_004e7f50
// Address:  0x004e7f50 (252 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:29:54.011Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e7f50
/*
 * Notes:
 * 2DA string-to-row-index lookup helper for 2DA table 0x54. It fetches the 2DA object via g_pRules->m_p2DA->Get2DA(0x54), resolves the target column index using a named column string, queries the total row count via virtual slot +0x08 on the embedded table interface at +0x1c, and linearly scans rows via virtual slot +0x0c into a local CExoString. For each non-empty cell it runs case-insensitive comparison psKey->CompareNoCase(sVal) and returns the matching 0-based row index, or -1 if the table is missing or no row matches. Modders adding custom entries to 2DA table 0x54 can rely on case-insensitive label matching.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    CExoString(const char* sz);
    ~CExoString();
    int32_t CompareNoCase(const CExoString& rhs) const;
};

struct C2DATable {
    virtual void V00();
    virtual void V04();
    virtual int32_t V08();
    virtual int32_t V0C(int32_t nRow, int32_t nCol, CExoString* psOut);
};

struct C2DA {
    char m_pad0[0x1c];
    C2DATable m_table1C;

    int32_t GetColumnIndex(const CExoString& sCol);
};

struct C2DAMgr {
    C2DA* Get2DA(int32_t nTable);
};

struct CRules {
    C2DAMgr* m_p2DA;
};

extern CRules* g_pRules;

int32_t __stdcall Lookup2DARow(const CExoString* psKey) {
    CExoString sVal;
    C2DA* p2DA = g_pRules->m_p2DA->Get2DA(0x54);
    if (p2DA != 0) {
        int32_t nCol;
        {
            CExoString sCol("col");
            nCol = p2DA->GetColumnIndex(sCol);
        }
        C2DATable* pTable = &p2DA->m_table1C;
        int32_t nRows = pTable->V08();
        for (int32_t i = 0; i < nRows; ++i) {
            if (pTable->V0C(i, nCol, &sVal) != 0) {
                if (psKey->CompareNoCase(sVal) != 0) {
                    return i;
                }
            }
        }
    }
    return -1;
}
