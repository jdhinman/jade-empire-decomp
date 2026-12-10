// Function: je_crt_004efcc0
// Address:  0x004efcc0 (1731 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:05:37.363Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004efcc0
/*
 * Notes:
 * CCameraController::SetCameraMode (0x004efcc0, __thiscall, 1,731 bytes) transitions the active gameplay camera controller between camera modes (cutscene 0x1074, focus 0x1073, dialog 0x106d/0x1070, combat 0x106f, minigame 0x1071, and follow/default 0x106e/0x1072), managing camera blend timers, saved exploration camera snapshots, FOV updates, and player model camera-hook alpha restoration.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (CCameraController*, ECX -> ESI): `+0x00 m_nMode`, `+0x04 m_nPrevMode`, `+0x08 m_pCameraDef`, `+0x0d m_bExitingFocus`, `+0x0e m_bSnapToTarget`, `+0x10 m_pCombatCam`, `+0x14 m_pFollowCam`, `+0x18 m_pMiniGameCam`, `+0x1c m_pDialogCam`, `+0x20 m_pFocusCam`, `+0x24 m_pCutsceneCam`, `+0x28 m_pBlendCam`, `+0x2c m_pBlendTimer`, `+0x30 m_vSavedCamPos`, `+0x3c m_vSavedPlayerPos`, `+0x48 m_fSavedAlpha`, `+0x4c m_nRestoreReady`, `+0x50 m_bClearTimer`, `+0x58 m_bLocked`, `+0x5c m_bSkipTimer`.
 * - `nRequestedMode` (`[esp+0x84]`): requested mode ID validated via ResolveCameraMode(nRequestedMode, pPlayer).
 * - `pCameraDef` (`[esp+0x88]`): optional CCameraDef* (`+0x04 m_fFov`, `+0x18 m_nCombatProfile`); if null, looked up in the current CArea via FindCameraTrigger at `vPlayerPos` then `vCamPos`.
 * - `pPlayer` (CPlayer*, EBX): `+0x44 m_vPosition`, `+0x524 m_pModel`, `+0x588 m_bDisableRestoreOnExit`, `+0x7ec m_pCamState` (`+0x9c m_bBlendTransitionActive`), `+0x974 m_bUseBlendTimer`, `+0x994 m_bFocusCameraActive`.
 * - `pCamSys` (CCameraSystem*, EDI): loaded from `g_pGameEngine->m_pObjectTable->m_pCameraSystem` (`+0x124`), vtable slots `+0x04 GetCamera`, `+0x20 SetPosition`, `+0x28 GetPosition`, `+0x54 SetFov`, `+0x8c SetActiveCamera`.
 * 
 * Algorithm & Side Effects:
 * 1. Early-exits if `m_bLocked` is set or `ResolveCameraMode` returns `< 0`.
 * 2. Saves `m_nPrevMode = m_nMode`, sets `m_nMode` and `m_pCameraDef`, caches `vPlayerPos` and current camera `vCamPos`, and resolves a missing `m_pCameraDef` from area camera triggers (returning early if neither player nor camera position hits a trigger).
 * 3. Tears down any active blend camera (deleting `m_pBlendTimer` and marking `bWasBlending = 1`), deactivates focus camera when leaving mode `0x1073` (setting `m_bExitingFocus = 1` and clearing `pPlayer->m_bFocusCameraActive`), deactivates combat camera when leaving mode `0x106f`, and deletes `m_pBlendTimer` if `m_bClearTimer` is set.
 * 4. Dispatches through an 8-entry jump table (base `0x106d`):
 *    - `0x1074` (cutscene): hides the HUD reticle (`g_pGameEngine->m_pGuiMgr->m_pHudState->m_bShowTargetingReticle = 0`), activates `m_pCutsceneCam`, skips blending.
 *    - `0x1073` (focus): allocates `new CCameraBlendTimer(6)` (SEH state 0), computes `vCamPos = m_pFocusCam->ComputePos(g_pGameEngine->GetDeltaTime())`, starts blend flag `1`.
 *    - `0x106d`/`0x1070` (dialog): when coming from follow mode `0x106e`, snapshots camera position (from `m_pBlendCam->GetSavedPos()` if blending, else current camera position) and player position into `m_vSavedCamPos`/`m_vSavedPlayerPos`; binds `m_pDialogCam` to `m_pDialogTarget` (or `g_oidInvalid`) via `CObjectHandle`, activates `m_pDialogCam`, skips blending.
 *    - `0x106f` (combat): clears focus flag, allocates `new CCameraBlendTimer(6)` (SEH state 1) unless `m_bSkipTimer` or coming from `0x1073`, resets combat camera, copies `m_nCombatProfile`, and initializes combat camera position.
 *    - `0x1071` (minigame): computes minigame camera position and applies positive FOV.
 *    - `0x106e`/`0x1072`/default (follow): restores saved camera (skipping blend) when exiting dialog `0x1070` with `!m_bDisableRestoreOnExit && m_nRestoreReady == 1`, runs `OnExitCombat` when exiting `0x106f` with active targets, otherwise sets `m_bSkipTimer = 1` if `!m_bUseBlendTimer`; sets up `m_pFollowCam`, applies positive FOV, and computes target follow position.
 * 5. If blending is enabled and `!m_pBlendCam->m_bActive`, optionally snaps camera position when `m_bSnapToTarget` is set, activates `m_pBlendCam`, starts the blend transition (passing null hook in combat mode `0x106f`, else `pPlayer->m_pModel->GetCameraHook()`), and sets `pPlayer->m_pCamState->m_bBlendTransitionActive = 1`.
 * 6. Finalizes every completed transition by restoring the player camera-hook alpha to `m_fSavedAlpha` if modified, clearing `m_bExitingFocus`/`m_bSnapToTarget`, and setting `m_nRestoreReady = 1`.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc` with 0x64-byte frame, 2 SEH unwind states (the two `new CCameraBlendTimer(6)` allocations), EBX=pPlayer, EBP=0 (zero constant, temporarily reused during `delete m_pBlendTimer` blocks), ESI=this, EDI=pCamSys.
 * - Tracking `pActiveCam` across the switch and splitting `if (bApplyBlend) { if (m_pBlendCam->m_bActive) { FinalizeCamera; return; } ... FinalizeCamera; return; }` before `if (pActiveCam) SetActiveCamera; FinalizeCamera;` causes MSVC 7.1 to place the shared `SetActiveCamera` + `FinalizeCamera` + `ret 0x8` block immediately after `case 0x1074` and tail-merge `case 0x106d/0x1070` backward into it.
 * - Inline value-returning getters `CGameEngine::GetDeltaTime()` and `CBlendCamera::GetSavedPos()` reproduce the exact `[esp+0x8c]` temporary store in `case 0x1073` and the exact `eax/edx/ecx` tail-merge in `case 0x106d/0x1070`.
 */

struct CVector {
    float x;
    float y;
    float z;
};

struct CObjectHandle {
    unsigned long m_nId;

    CObjectHandle() {}
    CObjectHandle(unsigned long nId) : m_nId(nId) {}
    CObjectHandle(const CObjectHandle& r) {
        if (this != &r) {
            m_nId = r.m_nId;
        }
    }
};

extern unsigned long g_oidInvalid;

struct CCameraDef {
    unsigned char m_pad00[0x04];
    float m_fFov;                       // +0x04
    unsigned char m_pad08[0x10];
    int m_nCombatProfile;               // +0x18
};

struct CCameraTrigger {
    unsigned char m_pad00[0x19c];
    CCameraDef* m_pCameraDef;           // +0x19c
};

struct CArea {
    CCameraTrigger* FindCameraTrigger(const CVector* pPos, int nFlags, int bIncludeInactive);
};

struct CModelNode {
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
    virtual void VFunc28();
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
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void SetAlpha(float fAlpha);    // +0x114
    virtual float GetAlpha();               // +0x118
};

struct CModel {
    CModelNode* GetCameraHook();
};

struct CPlayerCameraState {
    unsigned char m_pad00[0x9c];
    int m_bBlendTransitionActive;       // +0x9c
};

struct CGameObject {
    unsigned char m_pad00[0x08];
    unsigned long m_oidSelf;            // +0x08
};

struct CPlayer {
    unsigned char m_pad00[0x44];
    CVector m_vPosition;                // +0x44
    unsigned char m_pad50[0x4d4];
    CModel* m_pModel;                   // +0x524
    unsigned char m_pad528[0x60];
    int m_bDisableRestoreOnExit;        // +0x588
    unsigned char m_pad58C[0x260];
    CPlayerCameraState* m_pCamState;    // +0x7ec
    unsigned char m_pad7F0[0x184];
    int m_bUseBlendTimer;               // +0x974
    unsigned char m_pad978[0x1c];
    int m_bFocusCameraActive;           // +0x994

    void ClearCameraTargets();
    int HasCombatTargets();
};

struct CCameraInstance;

struct CCameraSystem {
    virtual void VFunc00();
    virtual CCameraInstance* GetCamera();                   // +0x04
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual CVector SetPosition(CVector vPos);              // +0x20
    virtual void VFunc24();
    virtual CVector GetPosition();                          // +0x28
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
    virtual void SetFov(float fFov);                        // +0x54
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
    virtual void SetActiveCamera(void* pCam, int nFlag);    // +0x8c
};

struct CObjectTable {
    unsigned char m_pad00[0x124];
    CCameraSystem* m_pCameraSystem;     // +0x124
    unsigned char m_pad128[0xbc];
    CGameObject* m_pDialogTarget;       // +0x1e4

    CPlayer* GetPlayer();
    CArea* GetArea();
};

struct CGuiHudState {
    unsigned char m_pad00[0x98];
    int m_bShowTargetingReticle;        // +0x98
};

struct CGuiManager {
    unsigned char m_pad00[0x08];
    CGuiHudState* m_pHudState;          // +0x08
};

struct CGameEngine {
    unsigned char m_pad00[0x20];
    float m_fDeltaTime;                 // +0x20
    unsigned char m_pad24[0x7c];
    CObjectTable* m_pObjectTable;       // +0xa0
    unsigned char m_padA4[0x08];
    CGuiManager* m_pGuiMgr;             // +0xac

    __forceinline float GetDeltaTime() const { return m_fDeltaTime; }
    __forceinline CObjectTable* GetObjectTable() const { return m_pObjectTable; }
};

extern CGameEngine* g_pGameEngine;

struct CCombatCamera {
    unsigned char m_pad00[0x54];
    int m_nCombatProfile;               // +0x54

    void Deactivate();
    void Reset(int nFlag);
    void InitPosition(CVector* pCamPos, CVector* pPlayerPos);
};

struct CFollowCamera {
    void Setup(CCameraDef* pDef, CCameraInstance* pCam, CModelNode* pHook, int bFlag);
    CVector ComputeTargetPos(CVector vCurPos, int bFromFocus);
};

struct CMiniGameCamera {
    CVector ComputePos(CCameraDef* pDef, CCameraInstance* pCam, CModelNode* pHook);
};

struct CDialogCamera {
    void SetTarget(CCameraInstance* pCam, CObjectHandle oidTarget);
};

struct CFocusCamera {
    unsigned char m_pad00[0x50];
    int m_bActive;                      // +0x50

    void Deactivate();
    CVector ComputePos(float fDeltaTime);
};

struct CBlendCamera {
    unsigned char m_pad00[0x44];
    CVector m_vTargetPosition;          // +0x44
    int m_bActive;                      // +0x50

    void Deactivate();
    void StartBlend(int bFlag);
    __forceinline void BeginBlend(int bFlag) { StartBlend(bFlag); }
    __forceinline CVector GetSavedPos() const { return m_vTargetPosition; }
    void StartTransition(CVector vCamPos, CCameraDef* pDef, CVector* pPlayerPos,
                         CCameraInstance* pCam, CModelNode* pHook);
};

struct CCameraBlendTimer {
    int m_nType;

    CCameraBlendTimer(int nType);
    ~CCameraBlendTimer();
};

struct CCameraController {
    int m_nMode;                        // +0x00
    int m_nPrevMode;                    // +0x04
    CCameraDef* m_pCameraDef;           // +0x08
    unsigned char m_pad0C;              // +0x0c
    unsigned char m_bExitingFocus;      // +0x0d
    unsigned char m_bSnapToTarget;      // +0x0e
    unsigned char m_pad0F;              // +0x0f
    CCombatCamera* m_pCombatCam;        // +0x10
    CFollowCamera* m_pFollowCam;        // +0x14
    CMiniGameCamera* m_pMiniGameCam;    // +0x18
    CDialogCamera* m_pDialogCam;        // +0x1c
    CFocusCamera* m_pFocusCam;          // +0x20
    void* m_pCutsceneCam;               // +0x24
    CBlendCamera* m_pBlendCam;          // +0x28
    CCameraBlendTimer* m_pBlendTimer;   // +0x2c
    CVector m_vSavedCamPos;             // +0x30
    CVector m_vSavedPlayerPos;          // +0x3c
    float m_fSavedAlpha;                // +0x48
    int m_nRestoreReady;                // +0x4c
    int m_bClearTimer;                  // +0x50
    unsigned char m_pad54[0x04];
    int m_bLocked;                      // +0x58
    int m_bSkipTimer;                   // +0x5c

    int ResolveCameraMode(int nRequestedMode, CPlayer* pPlayer);
    void RestoreSavedCamera();
    void OnExitCombat(CPlayer* pPlayer);
    __forceinline void FinalizeCamera(CPlayer* pPlayer) {
        if (pPlayer->m_pModel->GetCameraHook()->GetAlpha() != m_fSavedAlpha) {
            pPlayer->m_pModel->GetCameraHook()->SetAlpha(m_fSavedAlpha);
        }
        m_bExitingFocus = 0;
        m_bSnapToTarget = 0;
        m_nRestoreReady = 1;
    }
    __forceinline int GetPrevMode() const { return m_nPrevMode; }
    void SetCameraMode(int nRequestedMode, CCameraDef* pCameraDef);
};

void CCameraController::SetCameraMode(int nRequestedMode, CCameraDef* pCameraDef) {
    CPlayer* pPlayer = g_pGameEngine->m_pObjectTable->GetPlayer();
    if (m_bLocked) {
        return;
    }

    int nNewMode = ResolveCameraMode(nRequestedMode, pPlayer);
    if (nNewMode < 0) {
        return;
    }

    int bApplyBlend = 1;
    m_nPrevMode = m_nMode;
    m_nMode = nNewMode;
    m_pCameraDef = pCameraDef;

    CObjectTable* pOT = g_pGameEngine->m_pObjectTable;
    CCameraSystem* pCamSys = pOT->m_pCameraSystem;
    CVector vPlayerPos = pPlayer->m_vPosition;
    int bWasBlending = 0;
    CVector vCamPos = pCamSys->GetPosition();

    if (!m_pCameraDef) {
        CCameraTrigger* pTrig = g_pGameEngine->GetObjectTable()->GetArea()->FindCameraTrigger(&vPlayerPos, 0, 0);
        if (pTrig) {
            m_pCameraDef = pTrig->m_pCameraDef;
        } else {
            CCameraTrigger* pTrig2 = g_pGameEngine->GetObjectTable()->GetArea()->FindCameraTrigger(&vCamPos, 0, 0);
            if (!pTrig2) {
                return;
            }
            m_pCameraDef = pTrig2->m_pCameraDef;
        }
    }

    if (m_pBlendCam->m_bActive) {
        m_pBlendCam->Deactivate();
        if (m_pBlendTimer) {
            delete m_pBlendTimer;
            m_pBlendTimer = 0;
        }
        bWasBlending = 1;
    }

    if (m_nPrevMode == 0x1073 && m_pFocusCam->m_bActive) {
        m_bExitingFocus = 1;
        m_pFocusCam->Deactivate();
        pPlayer->m_bFocusCameraActive = 0;
    }

    if (m_nPrevMode == 0x106f && m_nMode != 0x106f) {
        m_pCombatCam->Deactivate();
    }

    if (m_bClearTimer) {
        if (m_pBlendTimer) {
            delete m_pBlendTimer;
            m_pBlendTimer = 0;
        }
        m_bClearTimer = 0;
    }

    void* pActiveCam = 0;
    switch (m_nMode) {
    case 0x1074:
        g_pGameEngine->m_pGuiMgr->m_pHudState->m_bShowTargetingReticle = 0;
        pActiveCam = m_pCutsceneCam;
        bApplyBlend = 0;
        break;

    case 0x1073:
        m_pBlendTimer = new CCameraBlendTimer(6);
        vCamPos = m_pFocusCam->ComputePos(g_pGameEngine->GetDeltaTime());
        m_pBlendCam->BeginBlend(1);
        break;

    case 0x106d:
    case 0x1070:
        if (GetPrevMode() == 0x106e) {
            if (bWasBlending) {
                m_vSavedCamPos = m_pBlendCam->GetSavedPos();
            } else {
                m_vSavedCamPos = g_pGameEngine->m_pObjectTable->m_pCameraSystem->GetPosition();
            }
            m_vSavedPlayerPos = g_pGameEngine->m_pObjectTable->GetPlayer()->m_vPosition;
        }
        {
            unsigned long nOid = g_oidInvalid;
            CGameObject* pTarget = g_pGameEngine->m_pObjectTable->m_pDialogTarget;
            if (pTarget) {
                nOid = pTarget->m_oidSelf;
            }
            CObjectHandle oidTarget(nOid);
            m_pDialogCam->SetTarget(pCamSys->GetCamera(), oidTarget);
            pActiveCam = m_pDialogCam;
        }
        bApplyBlend = 0;
        break;

    case 0x106f:
        if (m_pCameraDef) {
            pPlayer->m_bFocusCameraActive = 0;
            if (!m_bSkipTimer && m_nPrevMode != 0x1073) {
                m_pBlendTimer = new CCameraBlendTimer(6);
            }
            m_bSkipTimer = 0;
            pPlayer->ClearCameraTargets();
            m_pCombatCam->Reset(0);
            m_pCombatCam->m_nCombatProfile = m_pCameraDef->m_nCombatProfile;
            m_pCombatCam->InitPosition(&vCamPos, &vPlayerPos);
        }
        break;

    case 0x1071:
        if (m_pCameraDef) {
            vCamPos = m_pMiniGameCam->ComputePos(m_pCameraDef, pCamSys->GetCamera(),
                                                 pPlayer->m_pModel->GetCameraHook());
            if (m_pCameraDef->m_fFov > 0.0f) {
                pCamSys->SetFov(m_pCameraDef->m_fFov);
            }
        }
        break;

    case 0x106e:
    case 0x1072:
    default:
        if (m_pCameraDef) {
            if (m_nPrevMode == 0x1070 && !pPlayer->m_bDisableRestoreOnExit && m_nRestoreReady == 1) {
                RestoreSavedCamera();
                bApplyBlend = 0;
            } else if (m_nPrevMode == 0x106f && pPlayer->HasCombatTargets()) {
                OnExitCombat(pPlayer);
            } else if (!pPlayer->m_bUseBlendTimer) {
                m_bSkipTimer = 1;
            }

            m_pFollowCam->Setup(m_pCameraDef, pCamSys->GetCamera(),
                                pPlayer->m_pModel->GetCameraHook(), 1);
            if (m_pCameraDef->m_fFov > 0.0f) {
                pCamSys->SetFov(m_pCameraDef->m_fFov);
            }
            vCamPos = m_pFollowCam->ComputeTargetPos(pCamSys->GetPosition(), m_bExitingFocus);
        }
        break;
    }

    if (bApplyBlend) {
        if (m_pBlendCam->m_bActive) {
            FinalizeCamera(pPlayer);
            return;
        }
        if (m_bSnapToTarget) {
            pCamSys->SetPosition(vCamPos);
        }
        pCamSys->SetActiveCamera(m_pBlendCam, 0);
        if (m_nMode != 0x106f) {
            m_pBlendCam->StartTransition(vCamPos, m_pCameraDef, &vPlayerPos, pCamSys->GetCamera(), pPlayer->m_pModel->GetCameraHook());
        } else {
            m_pBlendCam->StartTransition(vCamPos, m_pCameraDef, &vPlayerPos, pCamSys->GetCamera(), 0);
        }
        if (pPlayer->m_pCamState) {
            pPlayer->m_pCamState->m_bBlendTransitionActive = 1;
        }
        FinalizeCamera(pPlayer);
        return;
    }
    if (pActiveCam) {
        pCamSys->SetActiveCamera(pActiveCam, 0);
    }
    FinalizeCamera(pPlayer);
}
