// Function: je_game_00686720
// Address:  0x00686720 (261 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:49:47.194Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00686720
/*
 * Notes:
 * Initializes and loads a game object instance from a source descriptor (pSrc) at world position *pPos with two extra configuration arguments (nArg3, nArg4). First it delegates to pSrc->Method25(...) using source parameters at +0x14, +0x18, and +0x1c and passes the result to Method28. When initialization succeeds, it caches source fields +0x0c and +0x10 into object offsets +0xd8 and +0xd4, saves pSrc at +0xec, invokes virtual slot +0x148 on the subsystem at +0x10 with (pSrc->m_n74, 1), and registers the object name at +0xdc together with its 3D position and flag -1 in the global manager. Regardless of success or failure, any temporary helper object at +0xf0 is deleted via its virtual scalar deleting destructor and cleared to null before returning the boolean result.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString(const char* sz);
    ~CExoString();
};

struct CVector {
    float x, y, z;
};

struct CObjF0 {
    virtual ~CObjF0();
};

struct CSub10 {
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0(); virtual void VC4(); virtual void VC8(); virtual void VCC();
    virtual void VD0(); virtual void VD4(); virtual void VD8(); virtual void VDC();
    virtual void VE0(); virtual void VE4(); virtual void VE8(); virtual void VEC();
    virtual void VF0(); virtual void VF4(); virtual void VF8(); virtual void VFC();
    virtual void V100(); virtual void V104(); virtual void V108(); virtual void V10C();
    virtual void V110(); virtual void V114(); virtual void V118(); virtual void V11C();
    virtual void V120(); virtual void V124(); virtual void V128(); virtual void V12C();
    virtual void V130(); virtual void V134(); virtual void V138(); virtual void V13C();
    virtual void V140(); virtual void V144();
    virtual void V148(int32_t a, int32_t b);
};

struct CSource {
    char m_pad0[0x0c];
    int32_t m_n0C;
    int32_t m_n10;
    int32_t m_n14;
    int32_t m_n18;
    int32_t m_n1C;
    char m_pad20[0x74 - 0x20];
    int32_t m_n74;

    void* Method25(CVector* pPos, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
};

struct CMgr {
    void Register(const CExoString& sName, CVector vPos, int32_t nFlag);
};

extern CMgr* g_pMgr;

struct CGameObj {
    char m_pad0[0x10];
    CSub10* m_pSub10;
    char m_pad14[0xd4 - 0x14];
    int32_t m_nD4;
    int32_t m_nD8;
    const char* m_szDC;
    char m_padE0[0xec - 0xe0];
    CSource* m_pSrcEC;
    CObjF0* m_pObjF0;

    int32_t Method28(void* pArg);
    int32_t Load(CSource* pSrc, CVector* pPos, int32_t nArg3, int32_t nArg4);
};

int32_t CGameObj::Load(CSource* pSrc, CVector* pPos, int32_t nArg3, int32_t nArg4) {
    int32_t bResult;
    if (Method28(pSrc->Method25(pPos, pSrc->m_n14, pSrc->m_n18, pSrc->m_n1C, nArg3, nArg4))) {
        m_nD8 = pSrc->m_n0C;
        m_nD4 = pSrc->m_n10;
        m_pSrcEC = pSrc;
        m_pSub10->V148(pSrc->m_n74, 1);
        {
            CExoString sName(m_szDC);
            g_pMgr->Register(sName, *pPos, -1);
        }
        bResult = 1;
    } else {
        bResult = 0;
    }
    if (m_pObjF0 != 0) {
        delete m_pObjF0;
    }
    m_pObjF0 = 0;
    return bResult;
}
