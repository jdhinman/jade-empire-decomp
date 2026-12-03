// Function: je_game_0041c0a0
// Address:  0x0041c0a0 (621 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:57:32.481Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041c0a0
/*
 * Notes:
 * Purpose: GameCamera::sub_0041c0a0 transitions the active game camera to a target object specified by ObjectID, either by delegating to the camera target controller (when useController != 0) or by directly snapping/interpolating position, orientation, and FOV from the target GameObject camera data.
 * 
 * Struct & Offset Layout:
 * - GameCamera (this in ECX, __thiscall, ret 0x10): +0x20 m_fYawOffset (float), +0x24 m_fPitchOffset (float), +0x38 m_pView (CameraView*, vtable +0x58 GetFov), +0x1fc m_pTargetController (CameraTargetController*), +0x20c m_nField20C (uint32_t, cleared to 0), +0x210 m_nField210 (uint32_t, cleared to 0), +0x214 m_nField214 (uint32_t, reset to g_nDefaultCameraTarget).
 * - AppManager (g_pAppManager): +0xa0 m_pObjectManager (ObjectManager*).
 * - GameObject: vtable +0x44 GetCameraData() -> CameraData*.
 * - CameraData: +0x40 m_fFov (float), +0x44 m_nField44 (copied to g_pCameraState +0x28c), +0x4c m_vPosition (Vector3), +0x58 m_vOrientation (Vector3).
 * 
 * ABI & Codegen Rationale:
 * - ObjectID is a 4-byte handle passed by value with a self-assignment-guarded copy constructor (if (this != &other) m_nId = other.m_nId), producing the in-place stack construction with cmp eax, edx before SetTarget.
 * - Writing the offset guard as !(m_fYawOffset == 0.0f && m_fPitchOffset == 0.0f) together with a local ObjectManager* prevents MSVC 7.1 from hoisting lea edx, [esp+0x30] above the useController branch, preserving exact branch-local address computation and register selection.
 * - The orientation vector is zero-initialized on the 0x1c-byte local frame, copied from CameraData+0x58, normalized, converted via VectorToYaw (+90.0f degree offset) and VectorToPitch, and packed via EulerToQuaternion(pitch, yaw, 0.0f).
 * 
 * Edge Cases:
 * - Before branching on useController, non-zero pitch/yaw offsets are temporarily unwound via AdjustPitch(m_fPitchOffset, ...) and AdjustYaw(-m_fYawOffset, ...) and reapplied in reverse at the end of the direct-camera path.
 * - If useController != 0, the function returns immediately after SetTarget without reapplying offsets or clearing fields +0x20c..+0x214.
 * - If GetCameraData() returns NULL, position/orientation/FOV updates are skipped, offsets are still restored, and state fields +0x20c..+0x214 are reset. FOV is only updated when the target FOV differs from m_pView->GetFov().
 */

#include "je_common.h"

struct ObjectID {
    uint32_t m_nId;
    ObjectID(const ObjectID& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CameraData {
    uint8_t m_pad00[0x40];
    float m_fFov;
    uint32_t m_nField44;
    uint32_t m_nPad48;
    Vector3 m_vPosition;
    Vector3 m_vOrientation;
};

struct GameObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual CameraData* GetCameraData();
};

struct CameraView {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual float GetFov();
};

struct CameraTargetController {
    void SetTarget(ObjectID targetId, float duration);
};

struct ObjectManager {
    GameObject* GetObjectById(const ObjectID& id);
};

struct AppManager {
    uint8_t m_pad00[0xa0];
    ObjectManager* m_pObjectManager;
};

struct CameraState {
    uint8_t m_pad00[0x28c];
    uint32_t m_nField28C;
};

extern AppManager* g_pAppManager;
extern CameraState* g_pCameraState;
extern uint32_t g_nDefaultCameraTarget;

extern void __cdecl ResetCameraInterpolation();
extern Vector3 __cdecl NormalizeVector(const Vector3& v);
extern float __cdecl VectorToYaw(const Vector3& v);
extern float __cdecl VectorToPitch(const Vector3& v);
extern Quaternion __cdecl EulerToQuaternion(float pitch, float yaw, float roll);

struct GameCamera {
    uint8_t m_pad00[0x20];
    float m_fYawOffset;
    float m_fPitchOffset;
    uint8_t m_pad28[0x10];
    CameraView* m_pView;
    uint8_t m_pad3c[0x1c0];
    CameraTargetController* m_pTargetController;
    uint8_t m_pad200[0x0c];
    uint32_t m_nField20C;
    uint32_t m_nField210;
    uint32_t m_nField214;

    void AdjustPitch(float pitch, int32_t a, int32_t b, int32_t c, int32_t d);
    void AdjustYaw(float yaw, int32_t a, int32_t b, int32_t c);
    void ClearState(int32_t flag);
    void SetPosition(Vector3 pos, int32_t a, float duration, int32_t b, int32_t mode);
    void SetOrientation(Quaternion orient, float duration, int32_t flag);
    void SetFov(float fov, float duration, int32_t flag, int32_t mode);

    void sub_0041c0a0(ObjectID targetId, float duration, int32_t useController, int32_t mode);
};

void GameCamera::sub_0041c0a0(ObjectID targetId, float duration, int32_t useController, int32_t mode) {
    if (!(m_fYawOffset == 0.0f && m_fPitchOffset == 0.0f)) {
        AdjustPitch(m_fPitchOffset, 0, 0, 1, 0);
        AdjustYaw(-m_fYawOffset, 0, 0, 0);
    }
    if (useController != 0) {
        m_pTargetController->SetTarget(targetId, duration);
        return;
    }
    ObjectManager* objMgr = g_pAppManager->m_pObjectManager;
    GameObject* obj = objMgr->GetObjectById(targetId);
    if (obj->GetCameraData() != 0) {
        ClearState(0);
        ResetCameraInterpolation();
        Vector3 dir;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        obj->GetCameraData();
        dir = obj->GetCameraData()->m_vOrientation;
        g_pCameraState->m_nField28C = obj->GetCameraData()->m_nField44;
        CameraData* camPos = obj->GetCameraData();
        SetPosition(camPos->m_vPosition, 0, duration, 0, mode);
        dir = NormalizeVector(dir);
        float yaw = VectorToYaw(dir) + 90.0f;
        SetOrientation(EulerToQuaternion(VectorToPitch(dir), yaw, 0.0f), duration, 0);
        CameraData* camFov = obj->GetCameraData();
        float targetFov = camFov->m_fFov;
        if (targetFov != m_pView->GetFov()) {
            CameraData* camFov2 = obj->GetCameraData();
            SetFov(camFov2->m_fFov, duration, 0, mode);
        }
    }
    if (!(m_fYawOffset == 0.0f && m_fPitchOffset == 0.0f)) {
        AdjustPitch(-m_fPitchOffset, 0, 0, 1, 0);
        AdjustYaw(m_fYawOffset, 0, 0, 0);
    }
    m_nField20C = 0;
    m_nField210 = 0;
    m_nField214 = g_nDefaultCameraTarget;
}
