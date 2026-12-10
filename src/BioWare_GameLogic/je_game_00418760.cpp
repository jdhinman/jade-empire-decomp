// Function: je_game_00418760
// Address:  0x00418760 (286 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:47:56.814Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00418760
/*
 * Notes:
 * `CCameraTracker::LookAtPoint` (at `0x00418760`, 286 bytes) computes and stores a target camera orientation quaternion (`m_qTargetOrient`) facing a world-space point `vTarget`, supporting three locking modes (`0` = full look-at, `1` = preserve current yaw, `2` = preserve current pitch).
 * 
 * ### Parameters & Key Fields
 * - `this` (`CCameraTracker*`):
 *   - `+0x38`: `CSceneNode* m_pNode` — tracked scene node exposing virtual `GetPosition()` at `+0x28` (slot 10) and `GetOrientation()` at `+0x2c` (slot 11), both returning structs by value.
 *   - `+0x48`: `CQuaternion m_qTargetOrient` — 16-byte destination quaternion updated with the computed look-at rotation.
 *   - `+0x8c`: `CFloatVec3 m_vLookTarget` — 12-byte cached world target position (`vTarget`).
 * - `vTarget` (`CFloatVec3`, passed by value): World-space point to look toward.
 * - `nMode` (`int32_t`): Orientation constraint mode (`0` = unconstrained `LookAtQuaternion`, `1` = lock yaw to current node orientation, `2` = lock pitch to current node orientation).
 * 
 * ### Algorithm & Side Effects
 * 1. Queries `vPos = m_pNode->GetPosition()`, computes `vDir = vTarget - vPos`, and caches `m_vLookTarget = vTarget`.
 * 2. Determines `fPitch`: if `nMode == 2`, extracts pitch from `m_pNode->GetOrientation()` via `GetPitchFromQuaternion` (`0x005c1370`); otherwise normalizes `vDir` (`0x005c0b50`) and computes `VectorToPitch` (`0x005c1480`).
 * 3. Determines `fYaw`: if `nMode == 1`, extracts yaw from `m_pNode->GetOrientation()` via `GetYawFromQuaternion` (`0x005c13b0`); otherwise computes `VectorToYaw(vDir) + 90.0f` (`0x005c14a0`, `0x006e3200`).
 * 4. If `nMode == 0`, sets `m_qTargetOrient = LookAtQuaternion(vDir, g_vWorldUp)` (`0x005dfbe0`, `0x0075d0e4`); otherwise sets `m_qTargetOrient = EulerToQuaternion(fPitch, fYaw, 0.0f)` (`0x005c4cc0`).
 * 
 * ### Compiler Codegen Notes
 * Passing temporary `const CQuaternion&` and `const CFloatVec3&` directly lets MSVC 7.1 `/O2` forward `eax` returned from sret callees without extra `lea` instructions, overlap the four 16-byte quaternion temporaries into one shared `-0x10` stack slot (`sub esp, 0x28`), jump-thread the three `nMode` checks (`2`, `1`, `0`), and tail-merge the 4-DWORD `m_qTargetOrient` store.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {}
};

extern CFloatVec3 __cdecl NormalizeVector(const CFloatVec3& vVec);
extern float __cdecl GetPitchFromQuaternion(const CQuaternion& qQuat);
extern float __cdecl GetYawFromQuaternion(const CQuaternion& qQuat);
extern float __cdecl VectorToPitch(const CFloatVec3& vVec);
extern float __cdecl VectorToYaw(const CFloatVec3& vVec);
extern CQuaternion __cdecl LookAtQuaternion(const CFloatVec3& vDir, const CFloatVec3& vUp);
extern CQuaternion __cdecl EulerToQuaternion(float fPitch, float fYaw, float fRoll);

extern CFloatVec3 g_vWorldUp;

class CSceneNode {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {}
    virtual CFloatVec3 GetPosition() { return CFloatVec3(); }
    virtual CQuaternion GetOrientation() { return CQuaternion(); }
};

class CCameraTracker {
public:
    uint8_t m_pad00[0x38];
    CSceneNode* m_pNode;
    uint8_t m_pad3C[0x0C];
    CQuaternion m_qTargetOrient;
    uint8_t m_pad58[0x34];
    CFloatVec3 m_vLookTarget;

    void LookAtPoint(CFloatVec3 vTarget, int32_t nMode);
};

void CCameraTracker::LookAtPoint(CFloatVec3 vTarget, int32_t nMode) {
    CFloatVec3 vPos = m_pNode->GetPosition();
    CFloatVec3 vDir(vTarget.x - vPos.x, vTarget.y - vPos.y, vTarget.z - vPos.z);
    m_vLookTarget = vTarget;

    float fPitch;
    if (nMode == 2) {
        fPitch = GetPitchFromQuaternion(m_pNode->GetOrientation());
    } else {
        fPitch = VectorToPitch(NormalizeVector(vDir));
    }

    float fYaw;
    if (nMode == 1) {
        fYaw = GetYawFromQuaternion(m_pNode->GetOrientation());
    } else {
        fYaw = VectorToYaw(vDir) + 90.0f;
    }

    if (nMode == 0) {
        m_qTargetOrient = LookAtQuaternion(vDir, g_vWorldUp);
    } else {
        m_qTargetOrient = EulerToQuaternion(fPitch, fYaw, 0.0f);
    }
}
