// Function: je_anim_004febd0
// Address:  0x004febd0 (219 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:27:50.432Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004febd0
/*
 * Notes:
 * CAnimLookup::GetAnimResRef resolves an animation resource reference (CResRef) from 2DA table ID 0xa9 (169) using the row index stored at offset +0x5c (m_nRow5C). It fetches the 2DA pointer via g_pSingleton->m_pMgr->Get2DA(0xa9), default-constructs a 16-byte local CResRef (whose embedded char[16] triggers a /GS security cookie) and a 12-byte CExoString under EH state 0, and reads column 1 of row m_nRow5C via virtual slot +0x0c (GetStringEntry). If the lookup fails, it falls back to an empty string literal before assigning sName into resRef via by-value CResRef::operator=(const CExoString&). Finally, it copies the 16-byte resRef into the caller's hidden sret buffer, destroys sName, verifies the security cookie, and returns the sret pointer. Modders adding custom animations can edit column 1 of 2DA table 0xa9 to redirect the returned ResRef.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString();
    ~CExoString();
    CExoString& operator=(const char* sz);
};

class CResRef {
public:
    char m_resRef[16];
    CResRef();
    CResRef operator=(const CExoString& rhs);
};

class C2DASub {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual int32_t GetStringEntry(int32_t nRow, int32_t nCol, CExoString* pOut);
};

class C2DA {
public:
    uint8_t m_pad00[0x1c];
    C2DASub m_sub1C;
};

class C2DAMgr {
public:
    C2DA* Get2DA(int32_t nId);
};

class CSingleton {
public:
    C2DAMgr* m_pMgr;
};

extern CSingleton* g_pSingleton;

class CAnimLookup {
public:
    uint8_t m_pad00[0x5c];
    int32_t m_nRow5C;

    CResRef GetAnimResRef();
};

CResRef CAnimLookup::GetAnimResRef() {
    C2DA* p2DA = g_pSingleton->m_pMgr->Get2DA(0xa9);
    CResRef resRef;
    CExoString sName;
    if (!p2DA->m_sub1C.GetStringEntry(m_nRow5C, 1, &sName)) {
        sName = "";
    }
    resRef = sName;
    return resRef;
}
