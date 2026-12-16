// Function: je_crt_004ed2b0
// Address:  0x004ed2b0 (240 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:41:05.866Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ed2b0
/*
 * Notes:
 * CCameraManager::RestoreCameraMode (VA 0x004ED2B0, 458 bytes including 32-byte jump table, Engine_Runtime_CRT.cpp; called from je_crt_0040c140 and je_game_004f2880) activates the camera behavior controller matching the current camera mode enumeration (0x106D..0x1074), attaches it to the active area's CAuroraCamera, and releases any temporary camera transition object.
 * 
 * Calling Convention & ABI:
 * - MSVC __thiscall (`this` in ECX, saved in ESI; 0 stack args, plain `ret`, void return).
 * - Stack frame is 0x14 bytes (`sub esp, 0x14`): holds two spilled x87 floats (`fPitch` at +0x00, `fYaw` at +0x04) and a 12-byte hidden sret `Vector3` temporary (+0x08..+0x13) for the by-value return of `CCameraTrackFollower::Activate` (je_game_00422fd0). Preserves EBX, ESI, EDI.
 * 
 * Struct Layouts & Callees:
 * - CCameraManager: +0x00 `m_nCameraMode`, +0x08 `m_nFocusParam` (CCameraParameters*), +0x10 `m_pCam10` (combat/encounter mode controller), +0x14 `m_pCam14` (default camera controller), +0x18 `m_pCam18` (CCameraTrackFollower), +0x20 `m_pCam20` (CCameraFirstPerson), +0x2C `m_pTempObj` (destroyed via je_crt_00459970 + operator delete je_crt_006b2306), +0x50 `m_bKeepTempObj`.
 * - Global `g_pAppManager`: +0xA0 `CWorld* m_pWorld` (+0x124 `CAuroraCamera* m_pCamera`, vtable +0x8C `SetController(ctrl, 0)`; je_game_00424700 returns active area/target).
 * - Switch modes (0x106D..0x1074): mode group 1 selects `m_pCam10` and invokes je_crt_004ece30 (`CAreaEncounterManager::DisableGroupEffects`) if target non-null; mode group 2 queries target orientation twice (je_game_00412410), extracts yaw/pitch via je_render_005c1480 and je_render_005c14a0, activates `m_pCam20` (je_game_0041f280, `CCameraFirstPerson::Activate`), and selects `m_pCam20`; mode group 3 activates `m_pCam18` via je_game_00422fd0 (`CCameraTrackFollower::Activate(m_nFocusParam, 0, 0)`); default selects `m_pCam14`.
 * 
 * Edge Cases & Invariants:
 * - Null-checks `pTarget` in mode group 1, `pController` before invoking `CAuroraCamera::SetController(pController, 0)`, and `m_pTempObj` plus `m_bKeepTempObj == 0` before deleting and nulling `m_pTempObj`.
 * 
 * MSVC .NET 2003 Codegen Rationale:
 * - Under `/O2 /Ob2 /Oy`, the dense 8-case switch (`0x106D..0x1074`) emits `add ecx, 0xffffef93; cmp ecx, 0x7; ja default; jmp [ecx*4+table]`, declaring `ComputeFocus` as returning 12-byte `Vector3` by value emits the exact hidden sret pointer at `[esp+0x20]` (`0x14` frame), and calling `delete m_pTempObj` calls destructor je_crt_00459970 followed by `operator delete` je_crt_006b2306, matching all 78/78 instructions (458 bytes) on the first try.
 */

#include "je_common.h"

class CCameraTarget {
public:
    void* GetOrientation();
    void ResetCameraState();
};

class CCameraController {
public:
    void SetAngles(float fYaw, float fPitch);
    Vector3 ComputeFocus(int32_t nParam, int32_t a2, int32_t a3);
};

class CAuroraCamera {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88();
    virtual void SetController(CCameraController* pController, int32_t bBlend);
};

class CWorld {
public:
    uint8_t m_pad00[0x124];
    CAuroraCamera* m_pCamera;

    CCameraTarget* GetActiveTarget();
};

class CAppManager {
public:
    uint8_t m_pad00[0xa0];
    CWorld* m_pWorld;
};

class CTempCameraObj {
public:
    ~CTempCameraObj();
};

extern CAppManager* g_pAppManager;
extern "C" float __cdecl ExtractYaw(void* pOrient);
extern "C" float __cdecl ExtractPitch(void* pOrient);

class CCameraManager {
public:
    int32_t m_nCameraMode;           // +0x00
    int32_t m_nPad04;                // +0x04
    int32_t m_nFocusParam;           // +0x08
    int32_t m_nPad0C;                // +0x0c
    CCameraController* m_pCam10;     // +0x10
    CCameraController* m_pCam14;     // +0x14
    CCameraController* m_pCam18;     // +0x18
    int32_t m_nPad1C;                // +0x1c
    CCameraController* m_pCam20;     // +0x20
    uint8_t m_pad24[0x08];           // +0x24
    CTempCameraObj* m_pTempObj;      // +0x2c
    uint8_t m_pad30[0x20];           // +0x30
    int32_t m_bKeepTempObj;          // +0x50

    void RestoreCameraMode();
};

void CCameraManager::RestoreCameraMode() {
    CAuroraCamera* pCamera = g_pAppManager->m_pWorld->m_pCamera;
    CCameraController* pController;

    switch (m_nCameraMode) {
        case 0x106d:
        case 0x106e: {
            pController = m_pCam10;
            CCameraTarget* pTarget = g_pAppManager->m_pWorld->GetActiveTarget();
            if (pTarget != 0) {
                pTarget->ResetCameraState();
            }
            break;
        }
        case 0x106f:
        case 0x1070: {
            CCameraTarget* pTarget = g_pAppManager->m_pWorld->GetActiveTarget();
            float fYaw = ExtractYaw(pTarget->GetOrientation());
            float fPitch = ExtractPitch(pTarget->GetOrientation());
            m_pCam20->SetAngles(fYaw, fPitch);
            pController = m_pCam20;
            break;
        }
        case 0x1071:
        case 0x1074: {
            pController = m_pCam18;
            pController->ComputeFocus(m_nFocusParam, 0, 0);
            break;
        }
        default: {
            pController = m_pCam14;
            break;
        }
    }

    if (pController != 0) {
        pCamera->SetController(pController, 0);
    }

    if (m_pTempObj != 0 && m_bKeepTempObj == 0) {
        delete m_pTempObj;
        m_pTempObj = 0;
    }
}
