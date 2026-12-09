// Function: je_game_00412c90
// Address:  0x00412c90 (624 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:40:07.242Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00412c90
/*
 * Notes:
 * CCameraController::ComputeBlendRates determines the camera position and look-at interpolation rates for the current frame based on cutscene state, transition progress, player status modifiers, and combat camera mode (624 bytes, __thiscall with `this` in ECX, 3 stack parameters cleaned via `ret 0xc`).
 * 
 * Key Subsystem & Parameters:
 * - `pPrevPose` (`[esp+0x24]`): previous frame camera pose (`m_vPos` at `+0x00`, `m_vLookAt` at `+0x24`).
 * - `pOutLookRate` (`[esp+0x28]`): output pointer for look-at blend rate (default `0.5f`).
 * - `pOutPosRate` (`[esp+0x2c]`): output pointer for position blend rate (default `0.5f`).
 * - Early exit: returns immediately with both rates at `0.5f` if `m_bEnabledA` (`+0x18`) or `m_bEnabledB` (`+0x1c`) is zero.
 * - Distance & state evaluation: fetches the player creature via `g_pGameEngine->m_pObjectManager->GetPlayerCreature()` and computes `fCamDist = ComputeDistance(m_vCurrentPos, m_vCurrentLookAt)` (`+0x38`, `+0x5c`).
 *   - Instant snap (`m_pCameraOwner->m_bInstantSnap` at `[+0x08]+0xc8` or `g_pGameEngine->m_bCutsceneActive` at `+0x48`): sets both rates to `1.0f`.
 *   - Slow mode (`m_bSlowMode` at `+0x70`): sets `*pOutPosRate = 0.05f`.
 *   - Transitioning (`m_bIsTransitioning` at `+0x80`): measures position and look-at deltas against `pPrevPose`; while either exceeds `0.05f` and `m_nTransitionFrames` (`+0x84`) > 0, sets `*pOutPosRate = 0.1f` and decrements `m_nTransitionFrames`; otherwise clears both transition fields. Copies `*pOutPosRate` to `*pOutLookRate` unless the player has modifier `0x1b`.
 *   - Standard / combat camera: sets `0.25f` if player has modifier `(0x1b, 0)`, overrides to `0.5f` if player has modifier `(0x1b, 1)` or `7`, and otherwise uses `0.05f` when in combat camera (`0x412520`) without modifier `0x4b` or with `m_bCombatSlowPan` (`+0x94`) enabled, falling back to `0.25f`.
 * - Close-range override: if `fCamDist < 1.0f`, synchronizes `*pOutPosRate = *pOutLookRate`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oy) allocates a 16-byte stack frame (`fCamDist` + one shared 12-byte `CVec3` temporary); giving `CVec3` a user-defined constructor allows `const CVec3&` to bind directly to the hidden-pointer return value of `operator-` without emitting redundant temporary copies.
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;
    CVec3() {}
    CVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

CVec3 operator-(const CVec3& lhs, const CVec3& rhs);
extern "C" float ComputeVectorLength(const CVec3& v);

inline float ComputeDistance(const CVec3& a, const CVec3& b) {
    CVec3 d(a.x - b.x, a.y - b.y, a.z - b.z);
    return ComputeVectorLength(d);
}

struct CCameraPose {
    CVec3 m_vPos;                    // 0x00
    uint8_t m_pad0c[0x18];
    CVec3 m_vLookAt;                 // 0x24
};

struct CCreatureObj {
    uint8_t m_pad000[0x44];
    CVec3 m_vPosition;               // 0x44

    int32_t HasModifier(int32_t nModifierId);
    int32_t HasModifierFlag(int32_t nModifierId, int32_t nFlag);
};

struct CObjectManager {
    CCreatureObj* GetPlayerCreature();
};

struct CGameEngine {
    uint8_t m_pad00[0x48];
    int32_t m_bCutsceneActive;       // 0x48
    uint8_t m_pad4c[0x54];
    CObjectManager* m_pObjectManager; // 0xa0
};

extern CGameEngine* g_pGameEngine;

struct CCameraOwner {
    uint8_t m_pad00[0x94];
    int32_t m_bCombatSlowPan;        // 0x94
    uint8_t m_pad98[0x30];
    int32_t m_bInstantSnap;          // 0xc8

    int32_t IsInCombatCamera(CCreatureObj* pPlayer);
};

struct CCameraController {
    uint8_t m_pad00[0x8];
    CCameraOwner* m_pCameraOwner;    // 0x08
    uint8_t m_pad0c[0xc];
    int32_t m_bEnabledA;             // 0x18
    int32_t m_bEnabledB;             // 0x1c
    uint8_t m_pad20[0x18];
    CVec3 m_vCurrentPos;             // 0x38
    uint8_t m_pad44[0x18];
    CVec3 m_vCurrentLookAt;          // 0x5c
    uint8_t m_pad68[0x8];
    int32_t m_bSlowMode;             // 0x70
    uint8_t m_pad74[0xc];
    int32_t m_bIsTransitioning;      // 0x80
    int32_t m_nTransitionFrames;     // 0x84

    void ComputeBlendRates(const CCameraPose* pPrevPose, float* pOutLookRate, float* pOutPosRate);
};

void CCameraController::ComputeBlendRates(const CCameraPose* pPrevPose, float* pOutLookRate, float* pOutPosRate) {
    *pOutPosRate = 0.5f;
    *pOutLookRate = 0.5f;

    if (m_bEnabledA == 0 || m_bEnabledB == 0) {
        return;
    }

    CCreatureObj* pPlayer = g_pGameEngine->m_pObjectManager->GetPlayerCreature();
    float fCamDist = ComputeDistance(m_vCurrentPos, m_vCurrentLookAt);

    if (m_pCameraOwner->m_bInstantSnap != 0 || g_pGameEngine->m_bCutsceneActive != 0) {
        *pOutPosRate = 1.0f;
        *pOutLookRate = 1.0f;
    } else if (m_bSlowMode != 0) {
        *pOutPosRate = 0.05f;
    } else if (m_bIsTransitioning != 0) {
        float fPosDelta = ComputeVectorLength(pPrevPose->m_vPos - m_vCurrentPos);
        float fLookDelta = ComputeVectorLength(pPrevPose->m_vLookAt - m_vCurrentLookAt);

        if ((fPosDelta > 0.05f || fLookDelta > 0.05f) && m_nTransitionFrames > 0) {
            *pOutPosRate = 0.1f;
            m_nTransitionFrames--;
        } else {
            m_bIsTransitioning = 0;
            m_nTransitionFrames = 0;
        }

        if (!pPlayer->HasModifier(0x1b)) {
            *pOutLookRate = *pOutPosRate;
        }
    } else {
        if (pPlayer->HasModifierFlag(0x1b, 0)) {
            *pOutPosRate = 0.25f;
            *pOutLookRate = 0.25f;
        }
        if (pPlayer->HasModifierFlag(0x1b, 1) || pPlayer->HasModifier(7)) {
            *pOutLookRate = 0.5f;
            *pOutPosRate = 0.5f;
        } else {
            ComputeVectorLength(m_vCurrentPos - pPlayer->m_vPosition);
            if (m_pCameraOwner->IsInCombatCamera(pPlayer) && !pPlayer->HasModifier(0x4b)) {
                *pOutPosRate = 0.05f;
                *pOutLookRate = 0.05f;
            } else if (m_pCameraOwner->IsInCombatCamera(pPlayer) && m_pCameraOwner->m_bCombatSlowPan != 0) {
                *pOutPosRate = 0.05f;
                *pOutLookRate = 0.05f;
            } else {
                *pOutPosRate = 0.25f;
                *pOutLookRate = 0.25f;
            }
        }
    }

    if (fCamDist < 1.0f) {
        *pOutPosRate = *pOutLookRate;
    }
}
