// Function: je_game_004200e0
// Address:  0x004200e0 (584 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:08:10.151Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004200e0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall camera-update method (VA 0x004200E0, 584 bytes, 152 instructions, ret 0x4, 0x30-byte local frame) that updates third-person camera yaw/pitch orientation and synchronizes the target object's transform position. Parameters: ecx = CameraController* this, stack arg +0x04 = unused 4-byte parameter (likely float dt from a virtual Update override, ignored in favor of the global frame timer at [g_pFrameTimer+0x20]). Struct layout on CameraController: +0x38 SceneObject* m_pTarget, +0x3C SceneObject* m_pCamera, +0x48..+0x50 CamVec3 m_vRefPos, +0x9C float m_fYaw, +0xA0 float m_fPitch, +0xA4 float m_fFieldA4 (reset to 0.0f on manual pitch input), +0xB0 float m_fInputA, and +0xB8 float m_fInputB. External/global state: g_pGameApp with an embedded InputController subobject at +0x604 (calls je_render_00594760 to check auto-centering), g_pFrameTimer with frame delta float at +0x20, file-local static int32_t s_bPitchInputActive gating manual pitch adjustments and cleared before orientation rebuild, and two float scale multipliers applied to (m_fInputB + m_fInputA). Vtable slots used: SceneObject::SetOrientation(Quaternion) at +0xA0 (returning Quaternion by value), SceneObject::GetPosition() at +0xAC (returning CamVec3 by value), SceneObject::GetTransform() at +0x180, and TargetTransform::SetPosition(CamVec3) at +0x40. Direct helpers: je_render_005c0a70 (CamVec3::Normalize), je_render_005c1480 (__cdecl CalcVectorYaw), and je_render_005c4cc0 (__cdecl void EulerToQuat(Quaternion*, float, float, float)). ABI/codegen rationale (MSVC .NET 2003 /O2 /Ob2): declaring EulerToQuat with an output pointer to a named local Quaternion q avoids by-value return-temp copying through [eax] and lets the compiler reuse the 16-byte stack argument area for SetOrientation; using a file-scope static flag s_bPitchInputActive removes aliasing against this->m_fYaw/m_fPitch so MSVC schedules the zero store right before calling EulerToQuat; accumulating total = m_fInputB; total += m_fInputA preserves fld [esi+0xB8]; fadd [esi+0xB0]; and caching SceneObject* target = m_pTarget keeps target in esi across both virtual calls. Edge cases: returns immediately if m_pTarget or m_pCamera is null; when both pitch inputs are 0.0f and auto-centering is enabled, smoothly moves m_fPitch toward 82.0f (0x42A40000, hoisted into edi) without overshooting; clamps final m_fPitch to [82.0f, 102.5f (0x42CD0000)] before converting (m_fYaw, m_fPitch, 0.0f) to a quaternion.
 */

#include "je_common.h"

struct CamVec3 {
    float x, y, z;
    CamVec3() {}
    CamVec3(float vx, float vy, float vz) : x(vx), y(vy), z(vz) {}
    void Normalize();
    CamVec3 operator-(const CamVec3 &rhs) const {
        return CamVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct TargetTransform {
    virtual void vfn_00();
    virtual void vfn_01();
    virtual void vfn_02();
    virtual void vfn_03();
    virtual void vfn_04();
    virtual void vfn_05();
    virtual void vfn_06();
    virtual void vfn_07();
    virtual void vfn_08();
    virtual void vfn_09();
    virtual void vfn_10();
    virtual void vfn_11();
    virtual void vfn_12();
    virtual void vfn_13();
    virtual void vfn_14();
    virtual void vfn_15();
    virtual void SetPosition(CamVec3 pos);
};

struct SceneObject {
    virtual void vfn_00();
    virtual void vfn_01();
    virtual void vfn_02();
    virtual void vfn_03();
    virtual void vfn_04();
    virtual void vfn_05();
    virtual void vfn_06();
    virtual void vfn_07();
    virtual void vfn_08();
    virtual void vfn_09();
    virtual void vfn_10();
    virtual void vfn_11();
    virtual void vfn_12();
    virtual void vfn_13();
    virtual void vfn_14();
    virtual void vfn_15();
    virtual void vfn_16();
    virtual void vfn_17();
    virtual void vfn_18();
    virtual void vfn_19();
    virtual void vfn_20();
    virtual void vfn_21();
    virtual void vfn_22();
    virtual void vfn_23();
    virtual void vfn_24();
    virtual void vfn_25();
    virtual void vfn_26();
    virtual void vfn_27();
    virtual void vfn_28();
    virtual void vfn_29();
    virtual void vfn_30();
    virtual void vfn_31();
    virtual void vfn_32();
    virtual void vfn_33();
    virtual void vfn_34();
    virtual void vfn_35();
    virtual void vfn_36();
    virtual void vfn_37();
    virtual void vfn_38();
    virtual void vfn_39();
    virtual Quaternion SetOrientation(Quaternion q);
    virtual void vfn_41();
    virtual void vfn_42();
    virtual CamVec3 GetPosition();
    virtual void vfn_44();
    virtual void vfn_45();
    virtual void vfn_46();
    virtual void vfn_47();
    virtual void vfn_48();
    virtual void vfn_49();
    virtual void vfn_50();
    virtual void vfn_51();
    virtual void vfn_52();
    virtual void vfn_53();
    virtual void vfn_54();
    virtual void vfn_55();
    virtual void vfn_56();
    virtual void vfn_57();
    virtual void vfn_58();
    virtual void vfn_59();
    virtual void vfn_60();
    virtual void vfn_61();
    virtual void vfn_62();
    virtual void vfn_63();
    virtual void vfn_64();
    virtual void vfn_65();
    virtual void vfn_66();
    virtual void vfn_67();
    virtual void vfn_68();
    virtual void vfn_69();
    virtual void vfn_70();
    virtual void vfn_71();
    virtual void vfn_72();
    virtual void vfn_73();
    virtual void vfn_74();
    virtual void vfn_75();
    virtual void vfn_76();
    virtual void vfn_77();
    virtual void vfn_78();
    virtual void vfn_79();
    virtual void vfn_80();
    virtual void vfn_81();
    virtual void vfn_82();
    virtual void vfn_83();
    virtual void vfn_84();
    virtual void vfn_85();
    virtual void vfn_86();
    virtual void vfn_87();
    virtual void vfn_88();
    virtual void vfn_89();
    virtual void vfn_90();
    virtual void vfn_91();
    virtual void vfn_92();
    virtual void vfn_93();
    virtual void vfn_94();
    virtual void vfn_95();
    virtual TargetTransform *GetTransform();
};

struct InputController {
    int32_t IsAutoCenterEnabled();
};

struct GameApp {
    uint8_t m_pad00[0x604];
    InputController m_inputController;
};

struct FrameTimer {
    uint8_t m_pad00[0x20];
    float m_fDeltaTime;
};

extern float __cdecl CalcVectorYaw(CamVec3 *dir);
extern void __cdecl EulerToQuat(Quaternion *out, float yaw, float pitch, float roll);
extern GameApp *g_pGameApp;
extern FrameTimer *g_pFrameTimer;
extern float g_fPitchScaleA;
extern float g_fPitchScaleB;

static int32_t s_bPitchInputActive;

struct CameraController {
    uint8_t m_pad00[0x38];
    SceneObject *m_pTarget;
    SceneObject *m_pCamera;
    uint8_t m_pad40[0x08];
    CamVec3 m_vRefPos;
    uint8_t m_pad54[0x48];
    float m_fYaw;
    float m_fPitch;
    float m_fFieldA4;
    uint8_t m_padA8[0x08];
    float m_fInputA;
    uint32_t m_nFieldB4;
    float m_fInputB;

    void sub_004200e0(float dt);
};

void CameraController::sub_004200e0(float dt) {
    if (m_pTarget == 0 || m_pCamera == 0) {
        return;
    }

    CamVec3 dir = m_pCamera->GetPosition() - m_vRefPos;
    dir.Normalize();
    m_fYaw = CalcVectorYaw(&dir) + 180.0f;

    float total = m_fInputB;
    total += m_fInputA;
    float pitchDelta = total * g_fPitchScaleA * g_fPitchScaleB;
    if (m_fInputA == 0.0f && m_fInputB == 0.0f) {
        if (g_pGameApp->m_inputController.IsAutoCenterEnabled()) {
            if (m_fPitch < 82.0f) {
                m_fPitch += g_pFrameTimer->m_fDeltaTime * 30.0f;
                if (m_fPitch > 82.0f) {
                    m_fPitch = 82.0f;
                }
            } else if (m_fPitch > 82.0f) {
                m_fPitch -= g_pFrameTimer->m_fDeltaTime * 30.0f;
                if (m_fPitch < 82.0f) {
                    m_fPitch = 82.0f;
                }
            }
        }
    } else if (s_bPitchInputActive != 0) {
        m_fFieldA4 = 0.0f;
        m_fPitch -= pitchDelta;
    }

    if (m_fPitch < 82.0f) {
        m_fPitch = 82.0f;
    } else if (m_fPitch > 102.5f) {
        m_fPitch = 102.5f;
    }

    s_bPitchInputActive = 0;
    Quaternion q;
    EulerToQuat(&q, m_fYaw, m_fPitch, 0.0f);
    m_pCamera->SetOrientation(q);
    SceneObject *target = m_pTarget;
    target->GetTransform()->SetPosition(target->GetPosition());
}
