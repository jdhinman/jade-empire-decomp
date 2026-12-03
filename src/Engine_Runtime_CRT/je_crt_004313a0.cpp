// Function: je_crt_004313a0
// Address:  0x004313a0 (249 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:52:42.347Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004313a0
/*
 * Notes:
 * CAppearanceObj::GetModelResRef (0x004313a0, 249 bytes) resolves a 16-byte CResRef from 2DA table 0 using an object appearance/model index. It default-constructs a local CResRef (whose char[16] array triggers the MSVC /GS security cookie), invokes the virtual method at vtable offset +0x60 with nArg, right-shifts the unsigned result by 4 bits to obtain the 2DA row index, and retrieves table 0 from the global 2DA table manager (g_p2DARoot->m_pMgr->Get2DA(0)). When the 2DA is loaded, it reads the column entry via GetCExoStringEntry(row, sCol, &sVal) using a block-scoped 12-byte CExoString column name, assigns sVal into resRef via value-returning CResRef::operator=(const CExoString&), destroys sVal, and copies the 16-byte CResRef into the caller sret buffer. Modders editing appearance 2DA rows should keep the shifted row index aligned with the upper bits returned by vtable +0x60.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    CExoString(const char* szVal);
    ~CExoString();
};

struct CResRef {
    char m_szResRef[16];

    CResRef();
    CResRef operator=(const CExoString& rhs);
};

struct C2DA {
    void GetCExoStringEntry(uint32_t nRow, const CExoString& sCol, CExoString* pOut);
};

struct C2DAMgr {
    C2DA* Get2DA(int32_t nIndex);
};

struct C2DARoot {
    C2DAMgr* m_pMgr;
};

extern C2DARoot* g_p2DARoot;

struct CAppearanceObj {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual uint32_t GetAppearanceBits(int32_t nArg);

    CResRef GetModelResRef(int32_t nArg);
};

CResRef CAppearanceObj::GetModelResRef(int32_t nArg) {
    CResRef resRef;
    uint32_t nRow = GetAppearanceBits(nArg) >> 4;
    C2DA* p2DA = g_p2DARoot->m_pMgr->Get2DA(0);
    if (p2DA != 0) {
        CExoString sVal;
        {
            CExoString sCol("model");
            p2DA->GetCExoStringEntry(nRow, sCol, &sVal);
        }
        resRef = sVal;
    }
    return resRef;
}
