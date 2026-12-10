// Function: je_game_004211e0
// Address:  0x004211e0 (252 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:44:51.428Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004211e0
/*
 * Notes:
 * CTrackingCamera::UpdateOrientation aligns the camera scene node to face the tracked look-at target and synchronizes the audio listener position with the followed node in the BioWare game logic subsystem.
 * 
 * Parameters and struct layout:
 * - `this` (`CTrackingCamera*`, 0 stack args):
 *   - `+0x38` (`CSceneNode* m_pFollowNode`): tracked target scene node providing `virtual CVector3 GetPosition()` (vtable `+0xac`) and `virtual CTransformTarget* GetAudioTarget()` (vtable `+0x180`).
 *   - `+0x3c` (`CSceneNode* m_pCameraNode`): camera scene node providing `virtual CVector3 GetPosition()` (vtable `+0xac`) and `virtual CQuaternion SetOrientation(CQuaternion)` (vtable `+0xa0`).
 *   - `+0x5c` (`CVector3 m_vLookAtPos`): world-space focus point the camera aims toward.
 *   - `+0x70` (`float m_fYaw`): computed camera yaw angle in degrees.
 *   - `+0x74` (`float m_fPitch`): computed camera pitch angle in degrees.
 * 
 * Algorithm and side effects:
 * When both `m_pFollowNode` and `m_pCameraNode` are non-null, computes `vDir = m_pCameraNode->GetPosition() - m_vLookAtPos`, normalizes `vDir` in place (`0x5c0a70`), and derives Euler angles `m_fYaw = VectorToYawDegrees(vDir) + 180.0f` (`0x5c1480`) and `m_fPitch = 90.0f - VectorToPitchDegrees(vDir)` (`0x5c14a0`). It converts `(m_fYaw, m_fPitch, 0.0f)` into a quaternion via `QuaternionFromEuler` (`0x5c4cc0`) and applies it to `m_pCameraNode->SetOrientation(...)`. Finally, it fetches `m_pFollowNode->GetAudioTarget()` and sets its position to `m_pFollowNode->GetPosition()` via virtual `SetPosition` (vtable `+0x40`).
 * 
 * Compiler codegen notes:
 * Defining `CQuaternion` with an empty default constructor `CQuaternion() {}` makes it non-POD so MSVC 7.1 copies the 16-byte argument to `SetOrientation` using `edi`/`ecx` without pushing `ebx` and preserves the exact `0x30`-byte stack frame. Caching `CSceneNode* pFollow = m_pFollowNode` allows MSVC to reuse `esi` for `pFollow` after `this` dies, matching all 84 instructions with `stack_delta == 0`.
 */

#include "je_common.h"

struct CVector3 {
    float x, y, z;

    CVector3() {}
    CVector3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    void Normalize();
};

inline CVector3 operator-(const CVector3& a, const CVector3& b) {
    return CVector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct CQuaternion {
    float x, y, z, w;
    CQuaternion() {}
};

extern float VectorToYawDegrees(const CVector3& v);
extern float VectorToPitchDegrees(const CVector3& v);
extern CQuaternion QuaternionFromEuler(float fYaw, float fPitch, float fRoll);

struct CTransformTarget {
    virtual void Method00();
    virtual void Method04();
    virtual void Method08();
    virtual void Method0c();
    virtual void Method10();
    virtual void Method14();
    virtual void Method18();
    virtual void Method1c();
    virtual void Method20();
    virtual void Method24();
    virtual void Method28();
    virtual void Method2c();
    virtual void Method30();
    virtual void Method34();
    virtual void Method38();
    virtual void Method3c();
    virtual void SetPosition(CVector3 vPos);
};

struct CSceneNode {
    virtual void Method00();
    virtual void Method04();
    virtual void Method08();
    virtual void Method0c();
    virtual void Method10();
    virtual void Method14();
    virtual void Method18();
    virtual void Method1c();
    virtual void Method20();
    virtual void Method24();
    virtual void Method28();
    virtual void Method2c();
    virtual void Method30();
    virtual void Method34();
    virtual void Method38();
    virtual void Method3c();
    virtual void Method40();
    virtual void Method44();
    virtual void Method48();
    virtual void Method4c();
    virtual void Method50();
    virtual void Method54();
    virtual void Method58();
    virtual void Method5c();
    virtual void Method60();
    virtual void Method64();
    virtual void Method68();
    virtual void Method6c();
    virtual void Method70();
    virtual void Method74();
    virtual void Method78();
    virtual void Method7c();
    virtual void Method80();
    virtual void Method84();
    virtual void Method88();
    virtual void Method8c();
    virtual void Method90();
    virtual void Method94();
    virtual void Method98();
    virtual void Method9c();
    virtual CQuaternion SetOrientation(CQuaternion qOrient);
    virtual void MethodA4();
    virtual void MethodA8();
    virtual CVector3 GetPosition();
    virtual void MethodB0();
    virtual void MethodB4();
    virtual void MethodB8();
    virtual void MethodBC();
    virtual void MethodC0();
    virtual void MethodC4();
    virtual void MethodC8();
    virtual void MethodCC();
    virtual void MethodD0();
    virtual void MethodD4();
    virtual void MethodD8();
    virtual void MethodDC();
    virtual void MethodE0();
    virtual void MethodE4();
    virtual void MethodE8();
    virtual void MethodEC();
    virtual void MethodF0();
    virtual void MethodF4();
    virtual void MethodF8();
    virtual void MethodFC();
    virtual void Method100();
    virtual void Method104();
    virtual void Method108();
    virtual void Method10C();
    virtual void Method110();
    virtual void Method114();
    virtual void Method118();
    virtual void Method11C();
    virtual void Method120();
    virtual void Method124();
    virtual void Method128();
    virtual void Method12C();
    virtual void Method130();
    virtual void Method134();
    virtual void Method138();
    virtual void Method13C();
    virtual void Method140();
    virtual void Method144();
    virtual void Method148();
    virtual void Method14C();
    virtual void Method150();
    virtual void Method154();
    virtual void Method158();
    virtual void Method15C();
    virtual void Method160();
    virtual void Method164();
    virtual void Method168();
    virtual void Method16C();
    virtual void Method170();
    virtual void Method174();
    virtual void Method178();
    virtual void Method17C();
    virtual CTransformTarget* GetAudioTarget();
};

struct CTrackingCamera {
    uint8_t m_pad00[0x38];
    CSceneNode* m_pFollowNode;
    CSceneNode* m_pCameraNode;
    uint8_t m_pad40[0x1c];
    CVector3 m_vLookAtPos;
    uint8_t m_pad68[0x8];
    float m_fYaw;
    float m_fPitch;

    void UpdateOrientation();
};

void CTrackingCamera::UpdateOrientation() {
    if (m_pFollowNode && m_pCameraNode) {
        CVector3 vDir = m_pCameraNode->GetPosition() - m_vLookAtPos;
        vDir.Normalize();
        m_fYaw = VectorToYawDegrees(vDir) + 180.0f;
        m_fPitch = 90.0f - VectorToPitchDegrees(vDir);
        m_pCameraNode->SetOrientation(QuaternionFromEuler(m_fYaw, m_fPitch, 0.0f));
        CSceneNode* pFollow = m_pFollowNode;
        pFollow->GetAudioTarget()->SetPosition(pFollow->GetPosition());
    }
}
