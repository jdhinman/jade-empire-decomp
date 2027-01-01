// Function: je_crt_00457030
// Address:  0x00457030 (307 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:16:04.459Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457030
/*
 * Notes:
 * LoadFrom2DA fills three parallel 5-element integer tables at +0x2c, +0x40, and +0x54 from a named 2DA resource. It builds temporary column-name strings, heap-allocates a C2DA, assigns the table ResRef, loads the array, and copies five rows of integer cells. The temporary table is destroyed before the column strings unwind. Modders expanding the table beyond five rows must change the loop bound and the three destination arrays together. Changing a column header string retargets which 2DA column feeds that destination array. A failed load skips the copies but still deletes the temporary table.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nUnknown;

    CExoString(const char* sz);
    ~CExoString();
};

struct CResRef {
    char m_resRef[16];
    CResRef(const char* sz);
    CResRef(const CResRef& rhs);
};

struct C2DA {
    virtual ~C2DA();
    char m_pad4[0x80];

    C2DA(CResRef res, int nFlag);
    int Load();
    int GetINTEntry(int nRow, const CExoString& sCol, int* pOut);
};

extern const char g_szColA[];
extern const char g_szColB[];
extern const char g_szColC[];
extern const char g_szTable[];

struct CFiveRowTable {
    char m_pad00[0x2c];
    int m_aColA[5];
    int m_aColB[5];
    int m_aColC[5];

    void LoadFrom2DA();
};

void CFiveRowTable::LoadFrom2DA() {
    CExoString sColA(g_szColA);
    CExoString sColB(g_szColB);
    CExoString sColC(g_szColC);
    C2DA* pTable = new C2DA(CResRef(g_szTable), 0);
    if (pTable != 0) {
        if (pTable->Load() != 0) {
            for (int i = 0; i < 5; ++i) {
                pTable->GetINTEntry(i, sColA, &m_aColA[i]);
                pTable->GetINTEntry(i, sColB, &m_aColB[i]);
                pTable->GetINTEntry(i, sColC, &m_aColC[i]);
            }
        }
        delete pTable;
    }
}
