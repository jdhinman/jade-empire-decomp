// Function: je_game_004d8410
// Address:  0x004d8410 (290 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:06:45.779Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d8410
/*
 * Notes:
 * Implements CGameObject::GetLocation() (called by NWScript GetLocation at 0x004855C0), returning a 28-byte CLocation by value (Vector3 m_vPos, Vector3 m_vOrient, uint32_t m_oArea). It queries the object spatial transform through vtable slot +0x74; if null, it triggers assertion 0x1A3 through the global assertion manager and returns the default-initialized CLocation. Otherwise it copies the position vector (+0x04) and orientation vector (+0x10) from the transform, extracts the area index bits from m_oArea (+0x08) using the global bitmask and shift constants, repacks them via CObjectId::Set (0x004237B0, type 7), stores the resulting area ID in loc.m_oArea, and returns loc. Modders working with object coordinates or custom areas can use these exact transform (+0x04/+0x10) and CLocation offsets.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct Vector3 {
    float x, y, z;
};

struct CLocation {
    Vector3 m_vPos;
    Vector3 m_vOrient;
    uint32_t m_oArea;

    CLocation();
    ~CLocation();
};

extern uint32_t g_nMask;
extern uint32_t g_nInit;
extern uint32_t g_nShift;

struct CObjectId {
    uint32_t m_nId;

    void Set(uint32_t a, int32_t b, uint32_t c, int32_t d, int32_t e, int32_t f) throw();

    CObjectId(const CObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
        uint32_t nIdx = (m_nId & g_nMask) >> g_nShift;
        m_nId = g_nInit;
        Set(nIdx, 7, nIdx, 0, 1, 1);
    }
};

struct CTransform {
    int32_t m_n00;
    Vector3 m_vPos;
    Vector3 m_vOrient;
};

struct CAssertSub {
    void AssertFail(int32_t nLine, const char* szFile, int32_t nFlag);
};

struct CAssertMgr {
    int32_t m_n00;
    int32_t m_n04;
    CAssertSub* m_pSub08;
};

extern CAssertMgr* g_pAssertMgr;

struct CGameObject {
    int32_t m_n04;
    CObjectId m_oArea;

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
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual CTransform* GetTransform();

    CLocation GetLocation();
};

CLocation CGameObject::GetLocation() {
    CLocation loc;
    CTransform* pTrans = GetTransform();
    if (pTrans == 0) {
        g_pAssertMgr->m_pSub08->AssertFail(0x1a3, "object.cpp", 0);
        return loc;
    }
    loc.m_vPos = pTrans->m_vPos;
    loc.m_vOrient = pTrans->m_vOrient;
    loc.m_oArea = CObjectId(m_oArea).m_nId;
    return loc;
}
