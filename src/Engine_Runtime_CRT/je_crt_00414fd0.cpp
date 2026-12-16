// Function: je_crt_00414fd0
// Address:  0x00414fd0 (905 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:43:51.439Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00414fd0
/*
 * Notes:
 * Subsystem & Purpose:
 * CCameraCombat::UpdateAngle (VA 0x00414fd0, 905 bytes, Engine_Runtime_CRT / BioWare combat camera subsystem) computes the desired horizontal angular velocity (`m_fYawSpeed` at `+0xA4`) for the combat camera controller around the player character. If the camera controller is locked (`m_bLocked` at `+0xC8 != 0`), it returns immediately. If the player object or its model/part `0xFF` is unavailable, it resets `m_fYawSpeed` to `5.0f`.
 * 
 * Calling Convention & Registers:
 * Uses MSVC `__thiscall` (`this` in `ECX`, callee-cleaned `ret 0xC` for 3 stack arguments: `fParam1` at `[esp+0x6C]`, `bFlag2` at `[esp+0x70]`, `bForceTrack` at `[esp+0x74]`, local frame `sub esp, 0x58`). Returns `void`.
 * 
 * Struct Layouts, Callees & Callers:
 * - `CCameraController` (`CCameraCombat`): `+0x10` `m_pCamera` (`CCameraNode*`, vtable `+0xAC` `GetPosition(CVec3*)`, `+0xB0` `GetOrientation()`), `+0x38`/`+0x3C` `m_idFocusA`/`m_idFocusB` (`CObjectID`), `+0x78` `m_bCombatMode`, `+0xA4` `m_fYawSpeed`, `+0xC4` `m_pCamData` (`CCameraData*`, `+0x20` `m_vFocusStart`, `+0x2C` `m_vFocusEnd`, `+0x80` `m_bFlag80`), `+0xC8` `m_bLocked`, `+0xCC` `m_bFlagCC`, `+0xD0` `m_bFlagD0`.
 * - `CGameObject`: vtable `+0xCC` `GetModel()` (`CModelNode*`, vtable `+0x0C` `GetPart(0xFF)`), `+0x50` `m_vOrientation`, `+0x58C` `m_CombatComp` (`GetTargetIDRaw` `0x0046f240`).
 * - Callees: `CGameWorld::GetPlayer` (`0x00424700`), `CGameObject::GetTargetID` (`0x00408b00`), `CGameWorld::GetObjectById` (`0x004611b0`), `CCameraData::GetObjectFocusPos` (`0x00412f00`), `VecSub` (`0x00402ce0`), `CVec3::Normalize` (`0x005c0a70`), `CQuat::GetForward` (`0x00412380`), `FindNewAngle`/`ComputeYawRate` (`0x004125b0`), `ConstraintAngle`/`ComputeAltYawRate` (`0x00413ea0`), `VecLength` (`0x005c0960`), and `FindTarget1Orientation`/`DetermineTurnSide` (`0x004129e0`).
 * - Callers: `0x00415880`, `0x00415bf0`, `0x004162f0`, `0x00417420`, `0x00417de0`.
 * 
 * Edge Cases & Invariants:
 * - When combat/tracking flags are set and the player has a valid combat target, desired heading points from the player focus point to the target focus point flattened on XY; otherwise if both focus object IDs (`m_idFocusA`/`m_idFocusB`) are valid, it uses `m_vFocusEnd - m_vFocusStart` flattened on XY; otherwise it falls back to `pPlayer->m_vOrientation`.
 * - Clamps `m_fYawSpeed` below by `1.0f`, optionally caps it by `ConstraintAngle(1)`, nudges `vCamPos` backward by `vCamDir` if the horizontal camera-to-focus distance is under `0.26f`, and negates `m_fYawSpeed` when `FindTarget1Orientation` returns `2` (left turn).
 * 
 * MSVC .NET 2003 Codegen Rationale:
 * Declaring `CCameraNode::GetPosition` as `virtual void GetPosition(CVec3* pOut) = 0;` (matching its sret/out-param ABI without emitting a copy on assignment) allows `vCamPos` (`[esp+0x28]`) and `vFlatDelta` (`[esp+0x5C]`) to be declared in the outer `if` scope while `vFocus` is initialized inside a nested lexical block so MSVC 7.1 stack-slot coloring overlays `vFocus` onto the dead 16-byte `CQuat` temporary slot at `[esp+0x40]`. Direct component writes (`vFlatDelta.x`, `vFlatDelta.y`, `vFlatDelta.z = 0.0f`) match the exact x87 `fld`/`fsub`/`fstp` schedule and `0x58`-byte frame for a 100% byte-for-byte match.
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;

    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    __forceinline CVec3 operator-(const CVec3& rhs) const {
        return CVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    __forceinline CVec3 operator-() const { return CVec3(-x, -y, -z); }
    void Normalize();
};

struct CQuat {
    float x, y, z, w;

    CVec3 GetForward();
};

struct CObjectID {
    uint32_t m_nID;

    CObjectID() {}
    CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_nID = rhs.m_nID;
        }
    }
    bool operator!=(const CObjectID& rhs) const { return m_nID != rhs.m_nID; }
};

extern CObjectID g_InvalidObjectID;

struct CModelNode {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void* GetPart(int nIndex) = 0; // +0x0C
};

struct CCombatComponent {
    void GetTargetIDRaw(CObjectID* pOut);
    __forceinline bool HasTarget() {
        CObjectID id;
        GetTargetIDRaw(&id);
        return id != g_InvalidObjectID;
    }
};

struct CGameObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB4() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC4() = 0;
    virtual void VFuncC8() = 0;
    virtual CModelNode* GetModel() = 0; // +0xCC

    uint8_t m_pad04[0x4C];
    CVec3 m_vOrientation;               // +0x50
    uint8_t m_pad5C[0x530];
    CCombatComponent m_CombatComp;      // +0x58C

    CObjectID GetTargetID();
};

struct CGameWorld {
    CGameObject* GetPlayer();
    CGameObject* GetObjectById(const CObjectID& id);
};

struct CAppManager {
    uint8_t m_pad00[0xA0];
    CGameWorld* m_pWorld; // +0xA0
};

struct CCameraNode {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void GetPosition(CVec3* pOut) = 0; // +0xAC
    virtual CQuat GetOrientation() = 0; // +0xB0
};

struct CCameraData {
    uint8_t m_pad00[0x20];
    CVec3 m_vFocusStart; // +0x20
    CVec3 m_vFocusEnd;   // +0x2C
    uint8_t m_pad38[0x48];
    int m_bFlag80;       // +0x80

    CVec3 GetFocusStart() { return m_vFocusStart; }
    CVec3 GetFocusEnd() { return m_vFocusEnd; }
    CVec3 GetObjectFocusPos(CGameObject* pObj, int bFlag);
};

extern CAppManager* g_pAppManager;

extern "C" {
CVec3* VecSub(CVec3* pOut, const CVec3* a, const CVec3* b);
float VecLength(const CVec3* pVec);
}

struct CCameraController {
    uint8_t m_pad00[0x10];
    CCameraNode* m_pCamera; // +0x10
    uint8_t m_pad14[0x24];
    CObjectID m_idFocusA;   // +0x38
    CObjectID m_idFocusB;   // +0x3C
    uint8_t m_pad40[0x38];
    int m_bCombatMode;      // +0x78
    uint8_t m_pad7C[0x28];
    float m_fYawSpeed;      // +0xA4
    uint8_t m_padA8[0x1C];
    CCameraData* m_pCamData; // +0xC4
    int m_bLocked;          // +0xC8
    int m_bFlagCC;          // +0xCC
    int m_bFlagD0;          // +0xD0

    float ComputeYawRate(CVec3 vDesired, CVec3 vCurrent, float fParam1, int bFlag2);
    float ComputeAltYawRate(int bFlag);
    int DetermineTurnSide(CVec3* pDesired, CVec3* pFocus, CVec3* pCamPos, int bFlag);
    void UpdateHeading(float fParam1, int bFlag2, int bForceTrack);
};

void CCameraController::UpdateHeading(float fParam1, int bFlag2, int bForceTrack) {
    if (m_bLocked != 0) {
        return;
    }

    CGameObject* pPlayer = g_pAppManager->m_pWorld->GetPlayer();
    if (pPlayer != 0 && pPlayer->GetModel() != 0 && pPlayer->GetModel()->GetPart(0xFF) != 0) {

    CVec3 vDesiredDir = pPlayer->m_vOrientation;
    if ((m_bCombatMode != 0 || m_bFlagCC != 0 || m_bFlagD0 != 0 || bForceTrack != 0) &&
        pPlayer->m_CombatComp.HasTarget()) {
        CGameWorld* pWorld = g_pAppManager->m_pWorld;
        CGameObject* pTarget = pWorld->GetObjectById(pPlayer->GetTargetID());
        if (pTarget != 0) {
            vDesiredDir = *VecSub(&CVec3(), &m_pCamData->GetObjectFocusPos(pTarget, 1), &m_pCamData->GetObjectFocusPos(pPlayer, 1));
            vDesiredDir.z = 0.0f;
            vDesiredDir.Normalize();
        }
    } else if (m_idFocusA != g_InvalidObjectID && m_idFocusB != g_InvalidObjectID) {
        vDesiredDir = m_pCamData->GetFocusEnd() - m_pCamData->GetFocusStart();
        vDesiredDir.z = 0.0f;
        vDesiredDir.Normalize();
    }

    CVec3 vCamDir = -m_pCamera->GetOrientation().GetForward();
    vCamDir.z = 0.0f;
    vCamDir.Normalize();

    float fRate = ComputeYawRate(vDesiredDir, vCamDir, fParam1, bFlag2);
    m_fYawSpeed = fRate;
    m_fYawSpeed = (1.0f > fRate) ? 1.0f : fRate;

    float fAltRate = ComputeAltYawRate(1);
    if (m_bCombatMode != 0 || m_pCamData->m_bFlag80 != 0 || bForceTrack != 0 || bFlag2 != 0) {
        if (fAltRate < m_fYawSpeed) {
            m_fYawSpeed = fAltRate;
        }
    }

    CVec3 vCamPos;
    CVec3 vFlatDelta;
    {
        CVec3 vFocus = m_pCamData->GetObjectFocusPos(pPlayer, 0);
        m_pCamera->GetPosition(&vCamPos);
        vFlatDelta.x = vFocus.x - vCamPos.x;
        vFlatDelta.y = vFocus.y - vCamPos.y;
        vFlatDelta.z = 0.0f;
        if (VecLength(&vFlatDelta) < 0.26f) {
            vCamPos = vCamPos - vCamDir;
        }
        if (DetermineTurnSide(&vDesiredDir, &vFocus, &vCamPos, 1) == 2) {
            m_fYawSpeed = -m_fYawSpeed;
        }
    }
    } else {
        m_fYawSpeed = 5.0f;
    }
}
