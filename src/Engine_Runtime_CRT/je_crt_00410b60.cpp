// Function: je_crt_00410b60
// Address:  0x00410b60 (464 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:36:00.043Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00410b60
/*
 * Notes:
 * CNavSystem::TestTriggerIntersection(Vector vStart, Vector vEnd, CObjectIdArray* pOutIds, int bCollectIds) tests a 2D line segment against all active type-4 trigger polygons in the current area and optionally collects the intersecting object IDs. It extracts the current area index from g_pGameApp->m_pWorld->m_AreaId (+0xa0 -> +0x11c) using the Aurora CObjectId extended/standard bitmask and shift globals, then computes an axis-aligned 2D bounding box around (vStart, vEnd) expanded by 1.0f on all four sides (fMinX, fMaxX, fMinY, fMaxY). Iterating i from 0 to pWorld->GetObjectCount(nAreaIndex, 4), it fetches each CNWSTrigger* via GetObjectByIndex(nAreaIndex, 4, i), skips entries with the invalid object ID bit set (+0x08), performs a 2D AABB overlap reject against m_fMinX/m_fMaxX/m_fMinY/m_fMaxY (+0x1a4..+0x1b0), checks virtual IsActive() (vtable slot 37, +0x94), and tests exact polygon intersection via m_Polygon.IntersectsSegment(&vStart, &vEnd, 0, 0) (+0x198). Any hit sets bHit = 1 and, when pOutIds and bCollectIds are non-zero, appends m_ObjectId via AddUnique. Using !(a < b) for the AABB bounds produces MSVC 7.1's exact test ah, 0x5 / jnp codegen.
 */

struct Vector {
    float x;
    float y;
    float z;
};

extern unsigned int g_nObjIdExtendedFlag;
extern unsigned int g_nObjIdExtIndexMask;
extern unsigned int g_nObjIdExtIndexShift;
extern unsigned int g_nObjIdStdIndexMask;
extern unsigned int g_nObjIdStdIndexShift;
extern unsigned int g_nObjIdInvalidFlag;

struct CObjectId {
    unsigned int m_nBits;

    inline unsigned int GetIndex() const {
        if (m_nBits & g_nObjIdExtendedFlag) {
            return (m_nBits & g_nObjIdExtIndexMask) >> g_nObjIdExtIndexShift;
        }
        return (m_nBits & g_nObjIdStdIndexMask) >> g_nObjIdStdIndexShift;
    }

    inline int IsInvalid() const {
        return (m_nBits & g_nObjIdInvalidFlag) != 0;
    }
};

class CObjectIdArray {
public:
    void AddUnique(const CObjectId& id);
};

class CPolygon2D {
public:
    int IntersectsSegment(const Vector* pStart, const Vector* pEnd, int nArg3, int nArg4);
};

class CNWSTrigger {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual int IsActive();

    unsigned char m_pad04[0x04];
    CObjectId m_ObjectId;
    unsigned char m_pad0c[0x18c];
    CPolygon2D m_Polygon;
    unsigned char m_pad199[0x0b];
    float m_fMinX;
    float m_fMaxX;
    float m_fMinY;
    float m_fMaxY;
};

class CWorldManager {
public:
    unsigned char m_pad00[0x11c];
    CObjectId m_AreaId;

    unsigned int GetObjectCount(unsigned int nAreaIndex, int nType);
    CNWSTrigger* GetObjectByIndex(unsigned int nAreaIndex, int nType, unsigned int nIndex);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorld;
};

extern CGameApp* g_pGameApp;

class CNavSystem {
public:
    int TestTriggerIntersection(Vector vStart, Vector vEnd, CObjectIdArray* pOutIds, int bCollectIds);
};

int CNavSystem::TestTriggerIntersection(Vector vStart, Vector vEnd, CObjectIdArray* pOutIds, int bCollectIds) {
    CWorldManager* pWorld = g_pGameApp->m_pWorld;
    int bHit = 0;
    unsigned int nAreaIndex = pWorld->m_AreaId.GetIndex();

    float fMinX = (vStart.x < vEnd.x ? vStart.x : vEnd.x) - 1.0f;
    float fMaxX = (vStart.x > vEnd.x ? vStart.x : vEnd.x) + 1.0f;
    float fMinY = (vStart.y < vEnd.y ? vStart.y : vEnd.y) - 1.0f;
    float fMaxY = (vStart.y > vEnd.y ? vStart.y : vEnd.y) + 1.0f;

    for (unsigned int i = 0; i < pWorld->GetObjectCount(nAreaIndex, 4); ++i) {
        CNWSTrigger* pTrigger = pWorld->GetObjectByIndex(nAreaIndex, 4, i);
        if (!pTrigger->m_ObjectId.IsInvalid() &&
            !(fMaxX < pTrigger->m_fMinX) &&
            !(pTrigger->m_fMaxX < fMinX) &&
            !(fMaxY < pTrigger->m_fMinY) &&
            !(pTrigger->m_fMaxY < fMinY) &&
            pTrigger->IsActive() &&
            pTrigger->m_Polygon.IntersectsSegment(&vStart, &vEnd, 0, 0)) {
            bHit = 1;
            if (pOutIds != 0 && bCollectIds != 0) {
                pOutIds->AddUnique(pTrigger->m_ObjectId);
            }
        }
    }
    return bHit;
}
