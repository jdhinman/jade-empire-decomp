// Function: je_game_004d0ea0
// Address:  0x004d0ea0 (274 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:38:03.642Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d0ea0
/*
 * Notes:
 * CNWSObject::AddInteractWithObjectAction validates a target game object and queues action `0x1D` (group `0xFFFE`) on `this` (`ret 0xc`). It takes an integer parameter `nParam`, a 32-bit target object ID `oidTarget`, and a byte flag `bFlag` widened immediately into a 32-bit local `nFlag`.
 * 
 * After zero-initializing a local 3D vector `vTargetPos` and rejecting invalid `oidTarget == 0xFFFFFFFF`, it resolves `oidTarget` through `g_pAppManager->m_pServerExoApp->GetGameObject(oid)` (`m_pServerExoApp` at `+0xa0` on `g_pAppManager` 0x0076c924, calling `GetGameObjectByRef` at 0x00461950). It then verifies that `pTarget` is non-null, passes virtual `AsNWSObject()` (vtable `+0x18`), and shares the same area as `this` (`pTarget->GetArea() == GetArea()`, 0x004d8180).
 * 
 * On success, it copies `pTarget->GetPosition()` (0x004123d0) into `vTargetPos`, confirms `GetArea()` is non-null and `CanQueueAction()` (0x00479bc0) succeeds, and calls `AddAction` (0x00479be0) with 6 typed parameter pairs `(1, &nParam)`, `(3, &oidTarget)`, `(2, &vTargetPos.x)`, `(2, &vTargetPos.y)`, `(2, &vTargetPos.z)`, `(1, &nFlag)` followed by 12 zero-filled parameter slots, returning 1 (or 0 on any validation failure).
 * 
 * Under MSVC 7.1 `/O2`, using the inline `GetGameObject(CObjectId)` wrapper with a user-defined `CObjectId` copy constructor reuses the dead `bFlag` argument slot (`[esp+0x24]`) for the temporary copy and matches all 99 instructions identically.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CObjectId {
    uint32_t m_nId;

    CObjectId() {}
    CObjectId(const CObjectId& o) : m_nId(o.m_nId) {}
};

class CNWSObject {
public:
    virtual void V00() {}
    virtual void V04() {}
    virtual void V08() {}
    virtual void V0C() {}
    virtual void V10() {}
    virtual void V14() {}
    virtual CNWSObject* AsNWSObject() { return 0; }

    void* GetArea();
    const CFloatVec3& GetPosition();
    int32_t CanQueueAction();
    void AddAction(uint32_t nActionId, uint16_t nGroupId,
                   uint32_t nType1, void* pVal1,
                   uint32_t nType2, void* pVal2,
                   uint32_t nType3, void* pVal3,
                   uint32_t nType4, void* pVal4,
                   uint32_t nType5, void* pVal5,
                   uint32_t nType6, void* pVal6,
                   uint32_t nType7, void* pVal7,
                   uint32_t nType8, void* pVal8,
                   uint32_t nType9, void* pVal9,
                   uint32_t nType10, void* pVal10,
                   uint32_t nType11, void* pVal11,
                   uint32_t nType12, void* pVal12);

    int32_t AddInteractWithObjectAction(int32_t nParam, uint32_t oidTarget, uint8_t bFlag);
};

class CServerExoApp {
public:
    CNWSObject* GetGameObjectByRef(const CObjectId& oid);

    CNWSObject* GetGameObject(CObjectId oid) {
        return GetGameObjectByRef(oid);
    }
};

struct CAppManager {
    uint8_t m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

int32_t CNWSObject::AddInteractWithObjectAction(int32_t nParam, uint32_t oidTarget, uint8_t bFlag) {
    int32_t nFlag = bFlag;
    CFloatVec3 vTargetPos;

    if (oidTarget == 0xFFFFFFFF) {
        return 0;
    }

    CObjectId oid;
    oid.m_nId = oidTarget;
    CNWSObject* pTarget = g_pAppManager->m_pServerExoApp->GetGameObject(oid);
    if (!pTarget) {
        return 0;
    }

    if (!pTarget->AsNWSObject()) {
        return 0;
    }

    if (pTarget->GetArea() != GetArea()) {
        return 0;
    }

    vTargetPos = pTarget->GetPosition();

    if (!GetArea()) {
        return 0;
    }

    if (!CanQueueAction()) {
        return 0;
    }

    AddAction(0x1D, 0xFFFE,
              1, &nParam,
              3, &oidTarget,
              2, &vTargetPos.x,
              2, &vTargetPos.y,
              2, &vTargetPos.z,
              1, &nFlag,
              0, 0,
              0, 0,
              0, 0,
              0, 0,
              0, 0,
              0, 0);

    return 1;
}
