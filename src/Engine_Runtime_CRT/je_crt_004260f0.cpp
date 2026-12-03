// Function: je_crt_004260f0
// Address:  0x004260f0 (268 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:37:31.225Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004260f0
/*
 * Notes:
 * Processes a pending 2DA row index stored at offset +0x2f8 on the module/controller object. When +0x2f8 is not -1, it allocates a 0x84-byte C2DA instance via operator new (je_crt_006b27aa) and je_res_00658aa0, passing a 16-byte CResRef constructed via je_res_00656c00 and flag 0. If allocation succeeds and je_res_00659a70 loads the 2DA table, it constructs two local CExoString instances (je_crt_00653480), reads column 1 of row m_nRow2F8 from the embedded table at C2DA+0x1c (virtual slot +0xc), passes both strings to g_pMgr->je_crt_0040e6c0, and destroys both strings (je_render_005a1a50). It then deletes the C2DA via its virtual scalar deleting destructor (slot 0 with flag 1), resets +0x2f8 to -1, and returns +0x2f8 (which is always -1 upon exit). Modders editing the referenced 2DA table should place the target identifier or script name in column 1.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
};

struct CResRef {
    char m_resRef[16];
    CResRef(const char* sz);
    CResRef(const CResRef& rhs);
};

struct C2DATable {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void GetString(int32_t nRow, int32_t nCol, CExoString* pOut);
};

struct C2DA {
    virtual ~C2DA();
    char m_pad4[0x18];
    C2DATable m_table;
    char m_pad20[0x84 - 0x20];

    C2DA(CResRef res, int32_t nFlag);
    int32_t Load();
};

struct CMgr {
    void Process(const CExoString& s1, const CExoString& s2);
};

extern CMgr* g_pMgr;

struct CModule {
    char m_pad0[0x2f8];
    int32_t m_nRow2F8;

    int32_t Resolve2DA();
};

int32_t CModule::Resolve2DA() {
    if (m_nRow2F8 != -1) {
        C2DA* p2DA = new C2DA(CResRef("table"), 0);
        if (p2DA != 0) {
            if (p2DA->Load()) {
                CExoString sCol1;
                CExoString sCol2;
                p2DA->m_table.GetString(m_nRow2F8, 1, &sCol1);
                g_pMgr->Process(sCol1, sCol2);
            }
            delete p2DA;
        }
        m_nRow2F8 = -1;
    }
    return m_nRow2F8;
}
