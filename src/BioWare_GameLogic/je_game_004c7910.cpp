// Function: je_game_004c7910
// Address:  0x004c7910 (418 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:24:06.817Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c7910
/*
 * Notes:
 * CGameCreature::ResolveValidPosition queries the area pathfinder/collision solver to validate or adjust a target world position for a creature, optionally returning the resolved coordinate or directly applying it via `SetPosition`.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): `CGameCreature` (`+0x08` `CObjectId m_oidSelf`, `+0x44` `Vector3 m_vPosition`, `+0x400` embedded collision data, vtable `+0x28` `IsPlayer()`, vtable `+0xDC` `GetCollisionRadius()`).
 * - Args (`ret 0x8`): `vTargetPos` (`const Vector3&`), `pOutPos` (`Vector3*`, optional output pointer).
 * - Local `CPathQuery` (`0x90` bytes): `+0x0C` collision data ptr, `+0x1C` ignored object ID, `+0x30` radius, `+0x34` step height (`0.5f`), `+0x3C` start/resolved `Vector3`, `+0x48` target `Vector3`, `+0x84` query type (`4`), `+0x88` max iterations (`3`), `+0x8C` `m_bIsPlayer`.
 * 
 * Algorithm & Side Effects:
 * Returns `0` if `GetArea()` is NULL. Otherwise initializes `CPathQuery`, fills creature radius/position/target/ID, marks `m_bIsPlayer = 1` when `IsPlayer()` is non-zero, and executes a scoped `CPathFinder` query. On success (`bFound != 0`), writes `query.m_vStartPos` to `*pOutPos` if provided, or calls `SetPosition(vResult, 0)` and returns `1`.
 * 
 * Compiler Codegen:
 * `CObjectId`'s copy constructor delegates to `operator=` with a `this != &other` guard, producing the `cmp ecx, eax` branch at `esp+0x4`. A scoped `CPathFinder` with an inline empty non-virtual destructor emits SEH state `0 -> -1` without a vtable restore on normal exit and shares the `esp+0x4` slot with `vResult`.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_id;

    CObjectId() {}
    CObjectId(const CObjectId& other) {
        *this = other;
    }
    CObjectId& operator=(const CObjectId& other) {
        if (this != &other) {
            m_id = other.m_id;
        }
        return *this;
    }
};

class CGameArea;

struct CPathQuery {
    uint32_t m_pad00[3];
    void* m_pCollisionData;
    uint32_t m_pad10[3];
    uint32_t m_oidIgnore;
    uint32_t m_pad20[4];
    float m_fRadius;
    float m_fStepHeight;
    uint32_t m_pad38;
    Vector3 m_vStartPos;
    Vector3 m_vTargetPos;
    uint32_t m_pad54[12];
    int m_nQueryType;
    int m_nMaxIterations;
    int m_bIsPlayer;

    CPathQuery(CGameArea* pArea);
};

class CPathFinder {
public:
    void* m_pUserData;

    CPathFinder() : m_pUserData(0) {}
    ~CPathFinder() {}
    virtual void VFunc00();

    int Execute(CPathQuery* pQuery);
};

class CGameCreature {
public:
    uint8_t m_pad004[0x04];
    CObjectId m_oidSelf;
    uint8_t m_pad00c[0x38];
    Vector3 m_vPosition;
    uint8_t m_pad050[0x3b0];
    uint8_t m_collisionData[0x4];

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
    virtual int IsPlayer();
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
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual float GetCollisionRadius();

    CGameArea* GetArea();
    CObjectId GetObjectId() { return m_oidSelf; }
    void SetPosition(const Vector3& vPos, int bUpdateArea);

    int ResolveValidPosition(const Vector3& vTargetPos, Vector3* pOutPos);
};

int CGameCreature::ResolveValidPosition(const Vector3& vTargetPos, Vector3* pOutPos) {
    if (GetArea() != 0) {
        CPathQuery query(GetArea());
        query.m_nQueryType = 4;
        query.m_nMaxIterations = 3;
        query.m_pCollisionData = m_collisionData;
        query.m_fRadius = GetCollisionRadius();
        query.m_fStepHeight = 0.5f;
        query.m_oidIgnore = GetObjectId().m_id;
        query.m_vStartPos = m_vPosition;
        query.m_vTargetPos = vTargetPos;

        if (IsPlayer() != 0) {
            query.m_bIsPlayer = 1;
        }

        int bFound;
        {
            CPathFinder finder;
            bFound = finder.Execute(&query);
        }

        if (bFound != 0) {
            if (pOutPos != 0) {
                *pOutPos = query.m_vStartPos;
                return 1;
            }
            Vector3 vResult = query.m_vStartPos;
            SetPosition(vResult, 0);
            return 1;
        }
    }
    return 0;
}
