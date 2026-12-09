// Function: je_game_004f51a0
// Address:  0x004f51a0 (207 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:47:41.661Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f51a0
/*
 * Notes:
 * CSpellProjectile::LoadGff deserializes a saved spell projectile game object from a GFF struct and schedules it for removal from the active world. Key offsets on CSpellProjectile are m_nObjectId (+0x08, inherited from CGameObjectBase), m_nSpellId (+0x2ec), m_vDesiredPos (+0x2f0, 12-byte CVector), and m_nDesiredTarget (+0x2fc).
 * 
 * It first delegates to CGameObjectBase::LoadGff(pGff, pStruct). If base loading succeeds, it initializes a local bSuccess flag to 1 and reads three GFF fields from pStruct: "SpellId" (default 0) into m_nSpellId, "DesiredPos" (default zero CVector) into m_vDesiredPos, and "DesiredTarget" (default g_nInvalidObjectId, 0xffffffff) into m_nDesiredTarget. It then calls g_pGameApp->m_pWorld->DestroyObject(&m_nObjectId) so in-flight projectiles are cleaned up rather than persisted across save reloads, and returns 1. If base loading fails, it returns 0 without reading projectile fields. Using a local bResult = 0 initialized before the if-block causes MSVC 7.1 to allocate ebp as the zero register, matching the exact stack layout and dual-epilogue codegen.
 */

struct CVector {
    float x, y, z;
};

extern int g_nInvalidObjectId;

class CResStruct;

class CResGff {
public:
    int ReadFieldINT(CResStruct* pStruct, const char* pField, int* pSuccess, int nDefault);
    CVector ReadFieldVECTOR(CResStruct* pStruct, const char* pField, int* pSuccess, const CVector& vDefault);
};

class CGameWorld {
public:
    void DestroyObject(int* pObjectId);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pWorld;
};

extern CGameApp* g_pGameApp;

class CGameObjectBase {
public:
    unsigned char m_pad00[0x8];
    int m_nObjectId;
    int LoadGff(CResGff* pGff, CResStruct* pStruct);
};

class CSpellProjectile : public CGameObjectBase {
public:
    unsigned char m_pad0c[0x2e0];
    int m_nSpellId;
    CVector m_vDesiredPos;
    int m_nDesiredTarget;

    int LoadGff(CResGff* pGff, CResStruct* pStruct);
};

int CSpellProjectile::LoadGff(CResGff* pGff, CResStruct* pStruct) {
    int bResult = 0;
    if (CGameObjectBase::LoadGff(pGff, pStruct)) {
        int bSuccess = 1;
        m_nSpellId = pGff->ReadFieldINT(pStruct, "SpellId", &bSuccess, 0);

        CVector vZero;
        vZero.x = 0.0f;
        vZero.y = 0.0f;
        vZero.z = 0.0f;
        m_vDesiredPos = pGff->ReadFieldVECTOR(pStruct, "DesiredPos", &bSuccess, vZero);

        m_nDesiredTarget = pGff->ReadFieldINT(pStruct, "DesiredTarget", &bSuccess, g_nInvalidObjectId);
        g_pGameApp->m_pWorld->DestroyObject(&m_nObjectId);
        bResult = 1;
    }
    return bResult;
}
