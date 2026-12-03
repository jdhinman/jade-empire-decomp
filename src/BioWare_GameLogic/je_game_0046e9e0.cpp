// Function: je_game_0046e9e0
// Address:  0x0046e9e0 (1534 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T19:21:21.950Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046e9e0
/*
 * Notes:
 * CStyleTable::LoadFrom2DA retrieves 2DA table index 0x12 (18) from the global 2DA manager, queries its row count via the embedded C2DATable vtable (+0x1c, slot +0x08), stores the count at +0x04, and allocates an array of 0xbc-byte CStyleEntry objects at +0x00. For each row, it first checks integer column 0x0f and skips the row entirely if its value equals 3 (disabled/reserved entry). Active rows read 29 columns: integers (0x01, 0x02, 0x04, 0x05, 0x07, 0x09, 0x0a, 0x0c, 0x0d, 0x10, 0x11, 0x14, 0x15, 0x16, 0x19, 0x1a, 0x1b, 0x25), floats (0x0e, 0x17, 0x18), and strings (0x03, 0x06, 0x08, 0x13, 0x26, 0x27, 0x28). Float column 0x0e is clamped to a default of 2.0f whenever it is less than or equal to 0.0f. Six string columns (0x03, 0x06, 0x08, 0x26, 0x27, 0x28) are implicitly converted to 16-byte CResRef values and passed along with column 0x13 (as CExoString) and all scalar fields into CStyleEntry::Init (30 arguments total). Finally, it allocates a 0x10-byte CStyleHashTable with 33 (0x21) buckets at +0x08. Modders adding custom styles to 2DA table 18 should ensure column 0x0f is not set to 3 and that column 0x0e is positive if a value other than 2.0f is desired.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    ~CExoString();
};

struct CResRef {
    char m_resRef[16];
    CResRef(const CExoString& s);
};

struct C2DATable {
    virtual void Slot00();
    virtual void Slot04();
    virtual uint32_t GetNumRows();
    virtual void GetCExoStringEntry(uint32_t nRow, uint32_t nCol, CExoString* pOut);
};

struct C2DA {
    uint8_t m_pad[0x1c];
    C2DATable m_table;
    void GetINTEntry(uint32_t nRow, uint32_t nCol, int32_t* pOut);
    void GetFLOATEntry(uint32_t nRow, uint32_t nCol, float* pOut);
};

struct C2DAManager {
    C2DA* Get2DA(int32_t nId);
};

struct C2DAHolder {
    C2DAManager* m_pMgr;
};

extern C2DAHolder* g_p2DAHolder;

struct CStyleEntry {
    uint8_t m_data[0xbc];
    CStyleEntry();
    ~CStyleEntry();
    void Init(
        int32_t a1, int32_t a2, int32_t a3, const CResRef& a4, uint32_t a5,
        int32_t a6, const CResRef& a7, int32_t a8, float a9, float a10,
        const CResRef& a11, int32_t a12, int32_t a13, int32_t a14, int32_t a15,
        float a16, int32_t a17, int32_t a18, int32_t a19, int32_t a20,
        const CExoString& a21, int32_t a22, int32_t a23, int32_t a24,
        int32_t a25, int32_t a26, int32_t a27,
        const CResRef& a28, const CResRef& a29, const CResRef& a30
    );
};

struct CStyleHashTable {
    uint8_t m_data[0x10];
    CStyleHashTable(int32_t nBuckets, int32_t bFlag);
};

struct CStyleTable {
    CStyleEntry* m_pEntries;
    uint32_t m_nCount;
    CStyleHashTable* m_pHash;

    void LoadFrom2DA();
};

void CStyleTable::LoadFrom2DA() {
    CExoString s0;
    CExoString s1;
    CExoString s2;
    CExoString s3;
    CExoString s4;
    CExoString s5;
    CExoString s6;
    CExoString s7;
    CExoString s8;
    CExoString s9;
    CExoString s10;

    int32_t v_0x1b = 0;
    int32_t v_0x19 = 0;
    int32_t v_0x1a = 0;
    int32_t v_0x4 = 0;
    int32_t v_0x2 = 0;
    int32_t v_0x7 = 0;
    float v_0x17 = 0.0f;
    float v_0x18 = 0.0f;

    int32_t v_0xf;
    int32_t v_0x1;
    int32_t v_0x5;
    int32_t v_0x25;
    int32_t v_0x9;
    int32_t v_0xa;
    int32_t v_0xc;
    int32_t v_0xd;
    float v_0xe;
    int32_t v_0x10;
    int32_t v_0x11;
    int32_t v_0x14;
    int32_t v_0x15;
    int32_t v_0x16;

    C2DA* p2DA = g_p2DAHolder->m_pMgr->Get2DA(0x12);
    uint32_t nRows = p2DA->m_table.GetNumRows();
    m_nCount = nRows;
    m_pEntries = new CStyleEntry[nRows];

    for (uint32_t i = 0; i < m_nCount; ++i) {
        p2DA->GetINTEntry(i, 0xf, &v_0xf);
        if (v_0xf == 3) {
            continue;
        }
        p2DA->GetINTEntry(i, 0x2, &v_0x2);
        p2DA->m_table.GetCExoStringEntry(i, 0x3, &s9);
        p2DA->GetINTEntry(i, 0x4, &v_0x4);
        p2DA->GetINTEntry(i, 0x1, &v_0x1);
        p2DA->GetINTEntry(i, 0x5, &v_0x5);
        p2DA->m_table.GetCExoStringEntry(i, 0x6, &s10);
        p2DA->GetINTEntry(i, 0x25, &v_0x25);
        p2DA->m_table.GetCExoStringEntry(i, 0x26, &s3);
        p2DA->GetINTEntry(i, 0x7, &v_0x7);
        p2DA->GetFLOATEntry(i, 0x17, &v_0x17);
        p2DA->GetFLOATEntry(i, 0x18, &v_0x18);
        p2DA->m_table.GetCExoStringEntry(i, 0x8, &s4);
        p2DA->GetINTEntry(i, 0x9, &v_0x9);
        p2DA->GetINTEntry(i, 0xa, &v_0xa);
        p2DA->GetINTEntry(i, 0xc, &v_0xc);
        p2DA->GetINTEntry(i, 0xd, &v_0xd);
        p2DA->GetFLOATEntry(i, 0xe, &v_0xe);
        p2DA->GetINTEntry(i, 0x10, &v_0x10);
        p2DA->GetINTEntry(i, 0x11, &v_0x11);
        p2DA->m_table.GetCExoStringEntry(i, 0x13, &s5);
        p2DA->GetINTEntry(i, 0x14, &v_0x14);
        p2DA->GetINTEntry(i, 0x15, &v_0x15);
        p2DA->GetINTEntry(i, 0x16, &v_0x16);
        p2DA->GetINTEntry(i, 0x19, &v_0x19);
        p2DA->GetINTEntry(i, 0x1a, &v_0x1a);
        p2DA->GetINTEntry(i, 0x1b, &v_0x1b);
        p2DA->m_table.GetCExoStringEntry(i, 0x28, &s6);
        p2DA->m_table.GetCExoStringEntry(i, 0x27, &s7);

        if (v_0xe <= 0.0f) {
            v_0xe = 2.0f;
        }

        m_pEntries[i].Init(
            v_0x4, v_0x1, v_0x2, s9, m_nCount,
            v_0x5, s10, v_0x7, v_0x17, v_0x18,
            s4, v_0x9, v_0xa, v_0xc, v_0xd,
            v_0xe, v_0xf, v_0x1b, v_0x10, v_0x11,
            s5, v_0x14, v_0x15, v_0x16,
            v_0x19, v_0x1a, v_0x25,
            s3, s6, s7
        );
    }

    m_pHash = new CStyleHashTable(0x21, 0);
}
