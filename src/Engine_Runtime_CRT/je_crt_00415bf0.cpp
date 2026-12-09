// Function: je_crt_00415bf0
// Address:  0x00415bf0 (1783 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:26:12.574Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00415bf0
/*
 * Notes:
 * CCameraController::UpdateFreeOrbitCamera (VA 0x00415bf0, 1,783 B) updates manual horizontal camera orbiting around the controlled creature in response to horizontal camera stick/mouse input.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CCameraController*` in ECX): `+0x10` `m_pCameraNode` (vtable `+0x9c` `SetPosition`, `+0xac` `GetPosition`), `+0x40`/`+0x44` primary/secondary `CCameraTarget*` (vtable `+0xdc` `GetRadius`), `+0x4c` `m_fDecayTimer`, `+0x60` `m_fPitchCurrent`, `+0x74` `m_fTargetZ`, `+0x94` `m_bFlag94`, `+0xa4` `m_fPitchDesired`, `+0xb4` `m_fPitchTarget`, `+0xc4` `m_pFocusCtrl`, `+0xc8` `m_bManualOrbit`, `+0xdc` `m_fDefaultDist`, `+0xe0` `m_fSpeedScale`, `+0xe4` `m_fCurrentDist`, `+0xf4` `m_nFieldF4`.
 * - `pInput` (`CCameraInput*`): `+0x38` `m_fStickX` horizontal camera input sample.
 * - Globals: `g_pApp` (`+0xa0` `m_pWorld`, `+0xac` `m_pInputFlags` with `+0x08` bitmask byte tested against `0x10`), `g_fPrevStickX` (previous raw stick sample), `g_vUnitZ` (world Z-axis rotation vector).
 * 
 * Algorithm & Side Effects:
 * 1. Averages `g_fPrevStickX` and `pInput->m_fStickX` (`* 0.5f * 0.1f`) and clamps `fDeltaYaw` to `[-89.5f, 89.5f]`.
 * 2. When free-orbit input bit `0x10` is enabled, the controlled creature does not have state `0x1b`, and `fDeltaYaw != 0.0f`: activates `m_bManualOrbit = 1`, initializes `m_fCurrentDist` from `max(m_fDefaultDist, 1.0f + primaryRadius + secondaryRadius)` if `<= 0.0f`, nudges `m_fSpeedScale` down from `10.0f` when `m_bFlag94` is set, builds Z-axis rotation quaternion `GameQuat(g_vUnitZ, fDeltaYaw * m_fSpeedScale * -0.033f)`, increments `m_fSpeedScale` up to `10.0f`, and arms `m_fDecayTimer = -11.0f`.
 * 3. Otherwise runs the release-decay state machine: transitions `<= -10.0f` to `0.5f`, decrements `> 0.0f` by `0.033f`, and once `<= 0.0f` clears `m_bManualOrbit = 0`, coasts down `m_fSpeedScale` toward `1.0f` using `g_fPrevStickX`, calls `ResetOrbitState(0, 0, 0)`, syncs `m_fPitchTarget` and `m_fPitchCurrent` to `m_fPitchDesired`, and sets `m_nFieldF4 = 1`.
 * 4. While `m_fSpeedScale > 1.0f`, computes the 2D planar direction from camera to focus target, enforces `m_fCurrentDist`, lerps `m_fTargetZ` with factor `0.25f`, rotates the camera offset by `qRot`, resolves collision/avoidance (`ComputeSafePosition`, `UpdateCameraCollision`), smooths and commits the camera node position (`SmoothCameraPosition`, `SetPosition`), and calls `FinalizeCameraOrbit`. Otherwise clears `m_bManualOrbit` and `m_fCurrentDist`.
 * 
 * Compiler Codegen Notes (MSVC 7.1):
 * - Separate `fDeltaYaw *= 0.1f;` prevents constant-folding `0.5f * 0.1f`.
 * - Assigning float member `m_fPitchDesired` independently to `m_fPitchTarget` and `m_fPitchCurrent` emits integer-register `mov` copies (`eax`/`ecx`) rather than x87 `fld/fst/fstp`, preserving scratch-register phasing across the entire second half.
 * - A shared trailing `return m_bManualOrbit;` after `if/else` causes tail-duplication that forwards zeroed `ebx` via `mov eax, ebx` instead of `xor eax, eax`.
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    void Normalize();
};

inline GameVec3 operator+(const GameVec3& a, const GameVec3& b) {
    return GameVec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline GameVec3 operator-(const GameVec3& a, const GameVec3& b) {
    return GameVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline GameVec3 operator*(const GameVec3& v, float s) {
    return GameVec3(v.x * s, v.y * s, v.z * s);
}

struct GameQuat {
    float w;
    float x;
    float y;
    float z;

    GameQuat() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
    GameQuat(GameVec3 vAxis, float fAngle);

    __forceinline GameVec3 Rotate(const GameVec3& v) const {
        if (w != 1.0f && w != -1.0f) {
            float xx = x * x;
            float yy = y * y;
            float zz = z * z;
            float xy = x * y;
            float xz = x * z;
            float xw = x * w;
            float yz = y * z;
            float yw = y * w;
            float zw = z * w;
            return GameVec3(
                ((xy - zw) * v.y - (zz + yy) * v.x + (yw + xz) * v.z) * 2.0f + v.x,
                ((yz - xw) * v.z - (zz + xx) * v.y + (zw + xy) * v.x) * 2.0f + v.y,
                ((yz + xw) * v.y - (xx + yy) * v.z + (xz - yw) * v.x) * 2.0f + v.z
            );
        }
        return v;
    }
};

struct CCameraNode {
    virtual void Stub00();
    virtual void Stub01();
    virtual void Stub02();
    virtual void Stub03();
    virtual void Stub04();
    virtual void Stub05();
    virtual void Stub06();
    virtual void Stub07();
    virtual void Stub08();
    virtual void Stub09();
    virtual void Stub0A();
    virtual void Stub0B();
    virtual void Stub0C();
    virtual void Stub0D();
    virtual void Stub0E();
    virtual void Stub0F();
    virtual void Stub10();
    virtual void Stub11();
    virtual void Stub12();
    virtual void Stub13();
    virtual void Stub14();
    virtual void Stub15();
    virtual void Stub16();
    virtual void Stub17();
    virtual void Stub18();
    virtual void Stub19();
    virtual void Stub1A();
    virtual void Stub1B();
    virtual void Stub1C();
    virtual void Stub1D();
    virtual void Stub1E();
    virtual void Stub1F();
    virtual void Stub20();
    virtual void Stub21();
    virtual void Stub22();
    virtual void Stub23();
    virtual void Stub24();
    virtual void Stub25();
    virtual void Stub26();
    virtual GameVec3 SetPosition(GameVec3 vPos); // vtable +0x9c (slot 39)
    virtual void Stub28();
    virtual void Stub29();
    virtual void Stub2A();
    virtual GameVec3 GetPosition();              // vtable +0xac (slot 43)
};

struct CCameraTarget {
    virtual void Stub00();
    virtual void Stub01();
    virtual void Stub02();
    virtual void Stub03();
    virtual void Stub04();
    virtual void Stub05();
    virtual void Stub06();
    virtual void Stub07();
    virtual void Stub08();
    virtual void Stub09();
    virtual void Stub0A();
    virtual void Stub0B();
    virtual void Stub0C();
    virtual void Stub0D();
    virtual void Stub0E();
    virtual void Stub0F();
    virtual void Stub10();
    virtual void Stub11();
    virtual void Stub12();
    virtual void Stub13();
    virtual void Stub14();
    virtual void Stub15();
    virtual void Stub16();
    virtual void Stub17();
    virtual void Stub18();
    virtual void Stub19();
    virtual void Stub1A();
    virtual void Stub1B();
    virtual void Stub1C();
    virtual void Stub1D();
    virtual void Stub1E();
    virtual void Stub1F();
    virtual void Stub20();
    virtual void Stub21();
    virtual void Stub22();
    virtual void Stub23();
    virtual void Stub24();
    virtual void Stub25();
    virtual void Stub26();
    virtual void Stub27();
    virtual void Stub28();
    virtual void Stub29();
    virtual void Stub2A();
    virtual void Stub2B();
    virtual void Stub2C();
    virtual void Stub2D();
    virtual void Stub2E();
    virtual void Stub2F();
    virtual void Stub30();
    virtual void Stub31();
    virtual void Stub32();
    virtual void Stub33();
    virtual void Stub34();
    virtual void Stub35();
    virtual void Stub36();
    virtual float GetRadius(); // vtable +0xdc (slot 55)
};

struct CCreatureObject {
    int HasState(int nState);
};

struct CWorldManager {
    CCreatureObject* GetControlledCreature();
};

struct CInputStateFlags {
    uint8_t m_pad00[8];
    uint8_t* m_pBits; // +0x08
};

struct CGameApplication {
    uint8_t m_pad00[0xa0];
    CWorldManager* m_pWorld;          // +0xa0
    uint8_t m_padA4[8];
    CInputStateFlags* m_pInputFlags;  // +0xac
};

struct CCameraInput {
    uint8_t m_pad00[0x38];
    float m_fStickX; // +0x38
};

struct CFocusController {
    GameVec3 GetTargetPosition(CCreatureObject* pCreature, int nMode);
};

extern CGameApplication* g_pApp;
extern float g_fPrevStickX;
extern GameVec3 g_vUnitZ;

class CCameraController {
public:
    uint8_t m_pad00[0x10];
    CCameraNode* m_pCameraNode;       // +0x10
    uint8_t m_pad14[0x2c];
    CCameraTarget* m_pPrimaryTarget;  // +0x40
    CCameraTarget* m_pSecondaryTarget;// +0x44
    uint8_t m_pad48[0x04];
    float m_fDecayTimer;              // +0x4c
    uint8_t m_pad50[0x10];
    float m_fPitchCurrent;            // +0x60
    uint8_t m_pad64[0x10];
    float m_fTargetZ;                 // +0x74
    uint8_t m_pad78[0x1c];
    int m_bFlag94;                    // +0x94
    uint8_t m_pad98[0x0c];
    float m_fPitchDesired;            // +0xa4
    uint8_t m_padA8[0x0c];
    float m_fPitchTarget;             // +0xb4
    uint8_t m_padB8[0x0c];
    CFocusController* m_pFocusCtrl;   // +0xc4
    int m_bManualOrbit;               // +0xc8
    uint8_t m_padCC[0x10];
    float m_fDefaultDist;             // +0xdc
    float m_fSpeedScale;              // +0xe0
    float m_fCurrentDist;             // +0xe4
    uint8_t m_padE8[0x0c];
    int m_nFieldF4;                   // +0xf4

    void ResetOrbitState(int a, int b, int c);
    GameVec3 ComputeSafePosition(const GameVec3& vDesiredPos, const GameVec3& vTargetPos);
    void UpdateCameraCollision(GameVec3 vPos);
    GameVec3 SmoothCameraPosition(float fDt, GameVec3 vPos, float fParam1, float fParam2);
    void FinalizeCameraOrbit(GameVec3 vCamPos, GameVec3 vTargetPos, float fDt, CCreatureObject* pTarget);

    int UpdateFreeOrbitCamera(CCameraInput* pInput);
};

int CCameraController::UpdateFreeOrbitCamera(CCameraInput* pInput) {
    float fRawStick = pInput->m_fStickX;
    GameQuat qRot;
    g_pApp->m_pWorld->GetControlledCreature();

    float fDeltaYaw = (g_fPrevStickX + fRawStick) * 0.5f;
    fDeltaYaw *= 0.1f;
    if (fDeltaYaw < -89.5f) {
        fDeltaYaw = -89.5f;
    } else if (fDeltaYaw > 89.5f) {
        fDeltaYaw = 89.5f;
    }

    CGameApplication* pApp = g_pApp;
    if (pApp->m_pInputFlags != NULL &&
        (*pApp->m_pInputFlags->m_pBits & 0x10) != 0 &&
        !pApp->m_pWorld->GetControlledCreature()->HasState(0x1b) &&
        fDeltaYaw != 0.0f) {
        m_bManualOrbit = 1;
        if (m_fCurrentDist <= 0.0f) {
            m_fCurrentDist = m_fDefaultDist;
            float fMinDist = 1.0f;
            if (m_pPrimaryTarget != NULL) {
                fMinDist = m_pPrimaryTarget->GetRadius() + 1.0f;
            }
            if (m_pSecondaryTarget != NULL) {
                fMinDist += m_pSecondaryTarget->GetRadius();
            }
            m_fCurrentDist = (m_fCurrentDist > fMinDist) ? m_fCurrentDist : fMinDist;
        }

        if (m_bFlag94 != 0 && m_fSpeedScale == 10.0f) {
            float fReduced = m_fSpeedScale - 1.0f;
            m_fSpeedScale = (1.0f > fReduced) ? 1.0f : fReduced;
        }

        fDeltaYaw = fDeltaYaw * m_fSpeedScale * -0.033f;
        g_fPrevStickX = fRawStick;
        qRot = GameQuat(g_vUnitZ, fDeltaYaw);
        m_fSpeedScale += 1.0f;
        if (m_fSpeedScale > 10.0f) {
            m_fSpeedScale = 10.0f;
        }
        m_fDecayTimer = -11.0f;
    } else {
        if (m_fDecayTimer <= -10.0f) {
            m_fDecayTimer = 0.5f;
        } else if (m_fDecayTimer > 0.0f) {
            m_fDecayTimer -= 0.033f;
        } else if (m_fDecayTimer <= 0.0f) {
            m_bManualOrbit = 0;
            if (m_fSpeedScale > 1.0f) {
                float fAngle = g_fPrevStickX * m_fSpeedScale * -0.033f;
                qRot = GameQuat(g_vUnitZ, fAngle);
                m_fSpeedScale -= 1.0f;
                if (m_fSpeedScale < 1.0f) {
                    m_fSpeedScale = 1.0f;
                }
                ResetOrbitState(0, 0, 0);
                m_fPitchTarget = m_fPitchDesired;
                m_fPitchCurrent = m_fPitchDesired;
                m_nFieldF4 = 1;
            }
        }
    }

    if (m_fSpeedScale > 1.0f) {
        CCreatureObject* pTarget = g_pApp->m_pWorld->GetControlledCreature();
        GameVec3 vTargetPos = m_pFocusCtrl->GetTargetPosition(pTarget, 0);
        float fOrigTargetZ = vTargetPos.z;
        vTargetPos.z = 0.0f;

        GameVec3 vCamPos = m_pCameraNode->GetPosition();
        vCamPos.z = 0.0f;
        GameVec3 vDir = vTargetPos - vCamPos;
        vDir.Normalize();

        vCamPos = vTargetPos - vDir * m_fCurrentDist;
        vCamPos.z = m_pCameraNode->GetPosition().z;

        vTargetPos.z = (fOrigTargetZ - m_fTargetZ) * 0.25f + m_fTargetZ;
        m_fTargetZ = vTargetPos.z;

        GameVec3 vOffset = vCamPos - vTargetPos;
        GameVec3 vFinalCamPos = qRot.Rotate(vOffset) + vTargetPos;

        vFinalCamPos = ComputeSafePosition(vFinalCamPos, vTargetPos);
        UpdateCameraCollision(vFinalCamPos);
        vFinalCamPos = SmoothCameraPosition(0.033f, vFinalCamPos, 225.0f, 30.0f);
        m_pCameraNode->SetPosition(vFinalCamPos);
        FinalizeCameraOrbit(vFinalCamPos, vTargetPos, 0.033f, pTarget);
    } else {
        m_bManualOrbit = 0;
        m_fCurrentDist = 0.0f;
    }

    return m_bManualOrbit;
}
