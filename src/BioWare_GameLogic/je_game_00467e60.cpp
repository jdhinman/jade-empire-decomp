// Function: je_game_00467e60
// Address:  0x00467e60 (192 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:57:11.513Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00467e60
/*
 * Notes:
 * Function: CAreaCollisionProxy::TestLineOfSight(Vector vStart, Vector vEnd, Vector* pOutHitPos)
 * Subsystem: Gameplay / Area Collision & Line-of-Sight Raycasting
 * 
 * Role: Tests whether an unobstructed line of sight exists between two 3D world positions vStart and vEnd in the currently loaded area, optionally writing the ray impact point to pOutHitPos when an obstruction is hit.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CAreaCollisionProxy:
 *   - +0x30: CAreaState* m_pAreaState (load state byte m_nLoadState at +0xf0; loaded when == 1).
 *   - +0x34: CCollisionWorld* m_pCollisionWorld (virtual GetLineOfSightMask() at vtable +0x54, CastRay() at 0x00469780).
 * - vStart, vEnd (Vector, passed by value, 12 bytes each): Ray start and end coordinates.
 * - pOutHitPos (Vector*): Optional output pointer populated with query.m_vHitPoint (+0x14 inside 0x24-byte CRaycastQuery) on hit.
 * 
 * Algorithm & Side Effects:
 * 1. Calls inline IsAreaLoaded(): if m_pAreaState is NULL or m_nLoadState != 1, treats line of sight as clear and returns 1.
 * 2. Constructs a local 0x24-byte CRaycastQuery(0xFFFFFFFF, 1) (0x004693b0), calls SetQueryFlags(0xFFFFFFFF, 1) (0x004691f0), and overwrites query.m_nCollisionMask (+0x00) with m_pCollisionWorld->GetLineOfSightMask().
 * 3. Calls m_pCollisionWorld->CastRay(vStart, vEnd, &query).
 * 4. If bHit is non-zero and pOutHitPos is non-NULL, copies query.m_vHitPoint to *pOutHitPos.
 * 5. Returns (bHit == 0) (1 if clear, 0 if blocked).
 * 
 * Compiler Notes:
 * MSVC 7.1 inlines IsAreaLoaded() with sete cl -> mov eax, ecx -> test eax, eax materialization, keeping the early return 1 inline before the 0x24-byte stack struct setup, and passes both Vector arguments by value via sub esp, 0xc copies.
 */

struct Vector {
    float x;
    float y;
    float z;
};

struct CRaycastQuery {
    unsigned int m_nCollisionMask;
    int m_nFlags;
    int m_nReserved08;
    int m_nReserved0C;
    int m_nHitIndex;
    Vector m_vHitPoint;
    int m_nHitMeta;

    CRaycastQuery(unsigned int nMask, int bFlag);
    void SetQueryFlags(unsigned int nMask, int bFlag);
};

struct CCollisionWorld {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual unsigned int GetLineOfSightMask();

    int CastRay(Vector vStart, Vector vEnd, CRaycastQuery* pQuery);
};

struct CAreaState {
    unsigned char m_pad00[0xf0];
    unsigned char m_nLoadState;

    int IsLoaded() const {
        return m_nLoadState == 1;
    }
};

class CAreaCollisionProxy {
public:
    unsigned char m_pad00[0x30];
    CAreaState* m_pAreaState;
    CCollisionWorld* m_pCollisionWorld;

    int IsAreaLoaded() const {
        if (!m_pAreaState) return 0;
        return m_pAreaState->m_nLoadState == 1;
    }

    int TestLineOfSight(Vector vStart, Vector vEnd, Vector* pOutHitPos);
};

int CAreaCollisionProxy::TestLineOfSight(Vector vStart, Vector vEnd, Vector* pOutHitPos) {
    if (!IsAreaLoaded()) {
        return 1;
    }

    CRaycastQuery query(0xFFFFFFFF, 1);
    query.SetQueryFlags(0xFFFFFFFF, 1);
    unsigned int nMask = m_pCollisionWorld->GetLineOfSightMask();
    query.m_nCollisionMask = nMask;

    int bHit = m_pCollisionWorld->CastRay(vStart, vEnd, &query);
    if (bHit && pOutHitPos) {
        *pOutHitPos = query.m_vHitPoint;
    }

    return bHit == 0;
}
