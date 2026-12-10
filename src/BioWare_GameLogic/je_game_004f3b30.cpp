// Function: je_game_004f3b30
// Address:  0x004f3b30 (4934 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:25:22.968Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f3b30
/*
 * Notes:
 * CPlayerCreature::ProcessInput (Player Action & Combat Input Dispatcher)
 * 
 * Role & Subsystem:
 * Core per-frame player input handler in BioWare game logic for CPlayerCreature. Iterates over 41 mapped input actions (SControlInput::m_aActions, stride 28 bytes) to dispatch combat, camera, quickbar, menu, pause, and quicksave/quickload actions, followed by directional dodge/strafe and analog movement updates.
 * 
 * Parameters & Key Offsets:
 * - this (CPlayerCreature*): +0x08 m_oid (CObjectId), +0x50 m_vOrientation, +0x48c m_fFocus, +0x528 m_animController, +0x588 m_bQuickbarLocked, +0x7ec m_pMoveCtrl, +0x97c m_bWalkMode, +0x990/+0x994 m_bFreeLookAlt/m_bFreeLook, +0x117c m_pControlState, +0x1230 m_bActionLocked, +0x1238..+0x1244 target-cycling fields.
 * - pInput (SControlInput*): Array of 41 SInputAction structs (+0x00 union m_nState/m_fValue, +0x14 m_nHeld). Actions 10 (+0x118) and 17 (+0x1dc) carry analog movement axes and hold counters.
 * 
 * Algorithm & Modding Hooks:
 * - Primary switch (0..40): Attack/dismiss panel 0x18 (0), dialog skip (16), emote anim 0xda (9), GUI panels 0x3d/0x1e (19, 38), tabbed menu panel 0x2c tabs 0x53/0x13/0x37 (36, 37, 35), QuickSave via TLK 0x1fe20, "SAVE:%s\\SaveImage", panel 0x41, and CSaveGameRequest (39), QuickLoad flag (40), walk toggle (34), free-look toggle for cameras 0x106e/0x1071/0x1073 (6), Focus Mode effect 0x12 & feedback 0xb5 (18), Block effect 0x28 (13), Chi Heal effect 5, health flash, feedback 0xb4, and tutorial hint 0x1bb42 (7), tactical pause toggle + VectorToFacing yaw sync (11), target cycling (14, 15), and quickbar alpha animation/D-pad/hotkey dispatch (20..33).
 * - Post-loop: Triggers StrafeOrDodge + 1000ms cooldown when axis hold >= 1 in control modes 0/2, then invokes ProcessMovement when input is enabled (mode != 1) or camera is 0x1074/0x106e. Exact codegen relies on 16-byte CTlkEntry, CObjectId copy constructor with self-check, CTutorialHelper virtual destructor, inline getters, and CServerApp::TogglePause.
 */

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nStringId;

    CExoString();
    CExoString(const char* szSource);
    CExoString(const CExoString& sOther);
    ~CExoString();

    CExoString& operator=(const CExoString& sOther);
    const char* CStr() const;
    void __cdecl Format(const char* szFormat, ...);
};

class CTlkEntry {
public:
    CExoString m_sText; // +0x00 (12 bytes)
    int m_nFlags;       // +0x0c (4 bytes -> 16 bytes total)
};

class CTlkTable {
public:
    int m_pad00[3];
    unsigned char m_bFlag; // +0x0c

    int GetStringInternal(int nStrRef, CTlkEntry* pOut, int nGender, int bFlag);
    int GetString(int nStrRef, CTlkEntry* pOut, int nGender, int bFlag) {
        m_bFlag = 0;
        return GetStringInternal(nStrRef, pOut, nGender, bFlag);
    }
};

class CExoAliasList {
public:
    CExoString ResolvePath(const CExoString& sPath, int nType, int bFlag);
};

class CExoBase {
public:
    int m_pad00[3];
    CExoAliasList* m_pAliasList; // +0x0c
    CTlkTable* m_pTlkTable;      // +0x10

    CExoAliasList* GetAliasList() { return m_pAliasList; }
    CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern CExoBase* g_pExoBase;

struct CObjectId {
    unsigned long m_nId;

    CObjectId() {}
    CObjectId(const CObjectId& other) { *this = other; }
    CObjectId& operator=(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
        return *this;
    }
};

struct CVector {
    float x;
    float y;
    float z;
};

extern "C" float VectorToFacing(const CVector* pOrientation);
extern "C" int CaptureSaveImage(CExoString* pImagePath, int nFlag);
extern "C" int WriteQuickSave(CExoString* pSaveDir, int nFlag);
extern "C" void UpdateLoadingScreen(int nArg0, int bFlag);
extern "C" int IsFeedbackActive(CObjectId oid, int nFeedbackId, int nFlag);
extern "C" void TriggerFeedback(int nFeedbackId, CObjectId oid, int a, int b, int c, int d, int e);

class CCamera {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual int GetCameraType(); // +0x10
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void SnapToTarget(); // +0x24

    int m_pad04[47];
    float m_fYaw; // +0xc0

    void ResetZoom();
    void SetYaw(float fYaw) { m_fYaw = fYaw; }
};

class CCameraManager {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual CCamera* GetActiveCamera(int nIndex); // +0x90 (slot 36)
};

class CModule {
public:
    int m_pad00[73];
    CCameraManager* m_pCameraMgr; // +0x124

    void SetDialogSkip(int bSkip, int nFlag);
    int GetCurrentAreaId();
};

class CAlphaAnimator {
public:
    void AddKey(float fFrom, float fTo, float fStep, float fDuration, float fDelay, int bQueue);
};

class CGuiPanel {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void SetVisible(int bVisible); // +0x3c (slot 15)
    virtual int IsVisible();               // +0x40 (slot 16)
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void OnDirUp(int a, int b);    // +0x54 (slot 21)
    virtual void OnDirLeft(int a, int b);  // +0x58 (slot 22)
    virtual void OnDirRight(int a, int b); // +0x5c (slot 23)
    virtual void OnDirDown(int a, int b);  // +0x60 (slot 24)
    virtual void OnSlotKey(int nSlot, int nState); // +0x64 (slot 25)

    int m_pad04[19];
    float m_fAlpha;             // +0x50
    int m_pad54[11];
    CAlphaAnimator m_alphaAnim; // +0x80
    int m_pad84[1029];
    int m_nSaveField04;         // +0x1098
    int m_nSaveField60;         // +0x109c

    void HandleActionA();
    void HandleActionB();
    void SelectTab(int nTabId);
    void SetFade(int nFade);
    void SetPanelVisible(int bVis);
    void SetProgress(int nVal, int bFlag);
    void SetMessage(int nStrRef);
    void FlashHealthBar(float fDuration);
    void OnRelease(int nState);
    int GetSaveField04() { return m_nSaveField04; }
    int GetSaveField60() { return m_nSaveField60; }
};

class CGuiManager {
public:
    int m_pad00[27];
    CGuiPanel* m_pQuickbar; // +0x6c

    CGuiPanel* GetPanel(int nPanelId);
    void OpenPanel(int nPanelId, int nFlag);
    void ClosePanel(int nPanelId);
    void NotifyPause(int nMode);
};

class CSoundManager {
public:
    void PauseAll();
};

class CEventQueue {
public:
    void SetCooldown(int nMilliseconds);
};

class CSaveGameRequest {
public:
    int m_pad00;
    int m_nField04;   // +0x04
    int m_nAreaId;    // +0x08
    int m_pad0c[21];
    int m_nField60;   // +0x60
    int m_nPlayTime;  // +0x64
    int m_pad68[11];
    int m_nSlot;      // +0x94
    int m_pad98[24];  // total 0xf8 bytes

    CSaveGameRequest();
    void SetSaveName(CExoString sName);
};

class CServerApp {
public:
    int m_pad00[14];
    int m_nGameMode;              // +0x38
    int m_bPaused;                // +0x3c
    int m_bPauseTarget;           // +0x40
    int m_bPauseChanged;          // +0x44
    int m_pad48;                  // +0x48
    int m_bInputEnabled;          // +0x4c
    int m_pad50[20];
    CModule* m_pModule;           // +0xa0
    int m_padA4;
    CEventQueue* m_pEventQueue;   // +0xa8
    int m_padAC[2];
    CGuiManager* m_pGuiManager;   // +0xb4
    CSoundManager* m_pSoundMgr;   // +0xb8
    int m_padBC[449];
    int m_nControlMode;           // +0x7c0
    int m_pad7c4[13215];
    int m_nPlayTime;              // +0xd640
    int m_padD644[1398];
    int m_bSkipPressed;           // +0xec1c

    CModule* GetModule() { return m_pModule; }
    CEventQueue* GetEventQueue() { return m_pEventQueue; }
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
    CSoundManager* GetSoundMgr() { return m_pSoundMgr; }

    int GetPlayTime() { return m_nPlayTime; }
    void TogglePause() { m_bPauseChanged = 1; m_bPauseTarget = !m_bPaused; }
    void UpdateCombatState();
    void QueueSaveGame(CSaveGameRequest* pReq, int nFlag);
};

extern CServerApp* g_pServer;

class CRenderer {
public:
    void BeginFrame(int a, int b, int c);
    void RenderFrame();
    void EndFrame();
};

extern CRenderer* g_pRenderer;
extern int g_nCurrentSlot;       // 0x76c58c
extern int g_nSaveFlag;          // 0x76c654
extern int g_bQuickLoadRequested;// 0x76c9a8
extern int g_bQuickbarWasHidden; // 0x75b4a4

class CCreatureAI {
public:
    int m_pad00[42];
    void* m_pTarget; // +0xa8
};

class CMoveController {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void ResetHoriz(int nVal); // +0x0c
    virtual void ResetVert(int nVal);  // +0x10
};

class CAnimController {
public:
    void PlayAnim(int nAnimId, float fSpeed, int a, int b, int c);
};

class CCameraMode {
public:
    int m_pad00[20];
    int m_bLocked; // +0x50
};

class CControlState {
public:
    int m_nMode;               // +0x00
    int m_pad04[4];
    CCamera* m_pCamera;        // +0x14
    int m_pad18[2];
    CCameraMode* m_pCameraMode;// +0x20
};

struct SInputAction {
    union {
        int m_nState;
        float m_fValue;
    };
    int m_pad04[4];
    int m_nHeld; // +0x14
    int m_pad18;
};

struct SControlInput {
    SInputAction m_aActions[41];
};

class CPlayerCreature;

class CTutorialHelper {
public:
    virtual ~CTutorialHelper() {}
    void ShowHint(CPlayerCreature* pCreature, int nType, int nStrRef);
};

class CPlayerCreature {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual CCreatureAI* GetAI(); // +0x7c (slot 31)
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void VFunc42() {}
    virtual void VFunc43() {}
    virtual void VFunc44() {}
    virtual void VFunc45() {}
    virtual void VFunc46() {}
    virtual void VFunc47() {}
    virtual void VFunc48() {}
    virtual void VFunc49() {}
    virtual void VFunc50() {}
    virtual void VFunc51() {}
    virtual void VFunc52() {}
    virtual void VFunc53() {}
    virtual void VFunc54() {}
    virtual void VFunc55() {}
    virtual unsigned int GetMaxHealth(); // +0xe0 (slot 56)

    int m_pad04;
    CObjectId m_oid;                  // +0x08
    int m_pad0c[17];
    CVector m_vOrientation;           // +0x50..+0x5b
    int m_pad5c[268];
    float m_fFocus;                   // +0x48c
    int m_pad490[38];
    CAnimController m_animController; // +0x528
    int m_pad52c[23];
    int m_bQuickbarLocked;            // +0x588
    int m_pad58c[152];
    CMoveController* m_pMoveCtrl;     // +0x7ec
    int m_pad7f0[99];
    int m_bWalkMode;                  // +0x97c
    int m_pad980[4];
    int m_bFreeLookAlt;               // +0x990
    int m_bFreeLook;                  // +0x994
    int m_pad998[505];
    CControlState* m_pControlState;   // +0x117c
    int m_pad1180[44];
    int m_bActionLocked;              // +0x1230
    int m_pad1234;
    int m_nTargetIndex;               // +0x1238
    int m_bCyclingTarget;             // +0x123c
    int m_nCycleDir;                  // +0x1240
    int m_nCycleTimer;                // +0x1244

    int HasStatusEffect(int nEffectId);
    void DoPrimaryAttack();
    void SetStatusEffect(int nEffectId, int bEnable, int nParam, float fDuration);
    int HasTarget();
    int GetChi();
    unsigned int GetCurrentHealth();
    void PlayFullHealthSound();
    void UpdateTargetCycle(int nDir);
    void StrafeOrDodge(float fVert, float fHoriz, int nFlag);
    void ProcessMovement(float fHoriz, float fVert, SControlInput* pInput, int nFlag);

    void ProcessInput(SControlInput* pInput);
};

void CPlayerCreature::ProcessInput(SControlInput* pInput) {
    int bAllowMenu = 1;

    for (int nAction = 0; nAction < 41; nAction++) {
        int nState = pInput->m_aActions[nAction].m_nState;
        if (nState != 0) {
        switch (nAction) {
        case 0:
            if (nState == 1) {
                if (g_pServer->GetGuiManager()->GetPanel(0x18) && g_pServer->GetGuiManager()->GetPanel(0x18)->IsVisible()) {
                    g_pServer->GetGuiManager()->ClosePanel(0x18);
                    break;
                }
            } else if (nState <= 0) {
                break;
            }
            if (!HasStatusEffect(0x1b) && !g_pServer->m_bPaused) {
                DoPrimaryAttack();
            }
            break;

        case 4:
        case 8:
            break;

        case 16:
            if (nState == 1) {
                g_pServer->GetModule()->SetDialogSkip(1, 0);
                g_pServer->m_bSkipPressed = 1;
            }
            break;

        case 9:
            if (nState > 0) {
                m_animController.PlayAnim(0xda, 1.0f, 0, 0, 0);
            }
            break;

        case 19:
            if (nState > 0) {
                if (g_pServer->GetGuiManager()->GetPanel(0x3d)) {
                    if (nState == 1) {
                        g_pServer->GetGuiManager()->GetPanel(0x3d)->HandleActionA();
                    }
                } else if (g_pServer->GetGuiManager()->GetPanel(0x1e)) {
                    g_pServer->GetGuiManager()->GetPanel(0x1e)->HandleActionB();
                }
            }
            break;

        case 36:
            if (bAllowMenu && !m_pControlState->m_pCameraMode->m_bLocked) {
                g_pServer->GetModule()->SetDialogSkip(1, 0);
                if (!g_pServer->GetGuiManager()->GetPanel(0x5b) && !g_pServer->GetGuiManager()->GetPanel(0x17)) {
                    g_pServer->GetGuiManager()->OpenPanel(0x2c, 0);
                    if (g_pServer->GetGuiManager()->GetPanel(0x2c)) {
                        g_pServer->GetGuiManager()->GetPanel(0x2c)->SelectTab(0x53);
                    }
                }
            }
            break;

        case 37:
            if (bAllowMenu && !m_pControlState->m_pCameraMode->m_bLocked) {
                g_pServer->GetModule()->SetDialogSkip(1, 0);
                if (!g_pServer->GetGuiManager()->GetPanel(0x5b) && !g_pServer->GetGuiManager()->GetPanel(0x17)) {
                    g_pServer->GetGuiManager()->OpenPanel(0x2c, 0);
                    if (g_pServer->GetGuiManager()->GetPanel(0x2c)) {
                        g_pServer->GetGuiManager()->GetPanel(0x2c)->SelectTab(0x13);
                    }
                }
            }
            break;

        case 38:
            if (nState > 0) {
                if (g_pServer->GetGuiManager()->GetPanel(0x3d)) {
                    if (nState == 1) {
                        g_pServer->GetGuiManager()->GetPanel(0x3d)->HandleActionA();
                    }
                } else if (g_pServer->GetGuiManager()->GetPanel(0x1e)) {
                    g_pServer->GetGuiManager()->GetPanel(0x1e)->HandleActionB();
                }
            }
            break;

        case 39: {
            CTlkEntry sSaveName;
            g_pExoBase->GetTlkTable()->GetString(0x1fe20, &sSaveName, 0, 1);

            CExoString sImagePath;
            CExoString sSaveDir(sSaveName.m_sText.CStr());
            sImagePath.Format("SAVE:%s\\SaveImage", sSaveDir.CStr());
            sImagePath = g_pExoBase->GetAliasList()->ResolvePath(sImagePath, 3, 0);

            if (!CaptureSaveImage(&sImagePath, 0) && !WriteQuickSave(&sSaveDir, 0)) {
                g_pServer->GetSoundMgr()->PauseAll();
                g_pRenderer->BeginFrame(0, 0, 1);
                g_pRenderer->RenderFrame();

                int bFlag = (g_nSaveFlag == 0);
                g_pServer->GetGuiManager()->OpenPanel(0x41, 0);
                g_pServer->GetGuiManager()->GetPanel(0x41)->SetFade(0x1e);
                g_pServer->GetGuiManager()->GetPanel(0x41)->SetPanelVisible(0);
                g_pServer->GetGuiManager()->GetPanel(0x41)->SetProgress(-1, 1);
                g_pServer->GetGuiManager()->GetPanel(0x41)->SetMessage(0x29b);
                if (g_pServer->GetGuiManager()->GetPanel(0x41)) {
                    UpdateLoadingScreen(0, bFlag);
                }

                CSaveGameRequest* pReq = new CSaveGameRequest();
                pReq->SetSaveName(sSaveDir);
                pReq->m_nSlot = g_nCurrentSlot;
                pReq->m_nPlayTime = g_pServer->GetPlayTime();
                pReq->m_nAreaId = g_pServer->GetModule()->GetCurrentAreaId();
                pReq->m_nField04 = g_pServer->GetGuiManager()->GetPanel(0x41)->GetSaveField04();
                pReq->m_nField60 = g_pServer->GetGuiManager()->GetPanel(0x41)->GetSaveField60();
                g_pServer->QueueSaveGame(pReq, 0);

                g_pServer->GetGuiManager()->GetPanel(0x41)->SetPanelVisible(1);
                g_pServer->GetGuiManager()->ClosePanel(0x2c);
                if (g_pServer->GetGuiManager()->GetPanel(0x41)) {
                    UpdateLoadingScreen(0, bFlag);
                }
            } else {
                g_pServer->GetGuiManager()->ClosePanel(0x41);
            }
            g_pRenderer->EndFrame();
            break;
        }

        case 40:
            g_bQuickLoadRequested = 1;
            break;

        case 35:
            if (bAllowMenu && !m_pControlState->m_pCameraMode->m_bLocked) {
                g_pServer->GetModule()->SetDialogSkip(1, 0);
                if (!g_pServer->GetGuiManager()->GetPanel(0x5b) && !g_pServer->GetGuiManager()->GetPanel(0x17)) {
                    g_pServer->GetGuiManager()->OpenPanel(0x2c, 0);
                    if (g_pServer->GetGuiManager()->GetPanel(0x2c)) {
                        g_pServer->GetGuiManager()->GetPanel(0x2c)->SelectTab(0x37);
                    }
                }
            }
            break;

        case 34:
            if (nState == 1 && g_pServer->m_nGameMode == 5 && g_nCurrentSlot != 1 &&
                !HasStatusEffect(0x1b) && !g_pServer->m_bPaused) {
                m_bWalkMode = !m_bWalkMode;
            }
            break;

        case 6:
            if (g_pServer->m_nGameMode == 5 && g_nCurrentSlot != 1 &&
                !HasStatusEffect(0x1b) && !g_pServer->m_bPaused) {
                int nCamType = g_pServer->GetModule()->m_pCameraMgr->GetActiveCamera(-1)->GetCameraType();
                if (nState == 1) {
                    if (nCamType == 0x106e || nCamType == 0x1071 || nCamType == 0x1073) {
                        m_bFreeLook = !m_bFreeLook;
                        m_bFreeLookAlt = m_bFreeLook;
                    }
                    bAllowMenu = 0;
                }
            }
            break;

        case 18:
            if ((!m_bFreeLook || HasStatusEffect(0x12)) &&
                !g_pServer->m_bPaused && !m_bActionLocked &&
                !HasStatusEffect(0x28) && nState == 1) {
                if (m_fFocus > 0.0f) {
                    if (HasStatusEffect(0x12)) {
                        SetStatusEffect(0x12, 0, -1, 2.0f);
                    } else {
                        SetStatusEffect(0x12, 1, -1, 2.0f);
                    }
                    g_pServer->UpdateCombatState();
                } else {
                    SetStatusEffect(0x12, 0, -1, 2.0f);
                    if (!IsFeedbackActive(m_oid, 0xb5, 0)) {
                        TriggerFeedback(0xb5, m_oid, 1, -1, 1, 0, 1);
                    }
                    g_pServer->UpdateCombatState();
                }
            }
            break;

        case 13:
            if (nState == 1) {
                if (g_pServer->GetGuiManager()->GetPanel(0x18) && g_pServer->GetGuiManager()->GetPanel(0x18)->IsVisible()) {
                    g_pServer->GetGuiManager()->ClosePanel(0x18);
                    break;
                }
                if (!g_pServer->m_bPaused && !HasStatusEffect(0x12) && HasTarget()) {
                    int nMode = g_pServer->m_nControlMode;
                    if (nMode == 1 || nMode == 2) {
                        SetStatusEffect(0x28, 1, -1, 2.0f);
                    }
                } else {
                    SetStatusEffect(0x28, 0, -1, 2.0f);
                }
            } else {
                SetStatusEffect(0x28, 0, -1, 2.0f);
            }
            m_bFreeLook = 0;
            m_bFreeLookAlt = 0;
            break;

        case 7:
            if (!m_bFreeLook && (nState == 1 || nState == 3)) {
                if (GetChi() > 0 && GetCurrentHealth() < GetMaxHealth()) {
                    SetStatusEffect(5, 1, -1, 2.0f);
                } else if (GetCurrentHealth() >= GetMaxHealth()) {
                    if (nState == 1) {
                        PlayFullHealthSound();
                    }
                    g_pServer->GetGuiManager()->GetPanel(0x27)->FlashHealthBar(0.5f);
                } else if (GetChi() <= 0) {
                    if (!IsFeedbackActive(m_oid, 0xb4, 0)) {
                        TriggerFeedback(0xb4, m_oid, 1, 1000, 1, 0, 1);
                        CTutorialHelper().ShowHint(this, 0xe, 0x1bb42);
                    }
                }
            } else {
                SetStatusEffect(5, 0, -1, 2.0f);
            }
            break;

        case 5:
            if (nState == 1 && g_nCurrentSlot != 1) {
                g_pServer->GetGuiManager()->GetPanel(0x3d);
            }
            break;

        case 11:
            if (bAllowMenu && !m_pControlState->m_pCameraMode->m_bLocked && nState == 1) {
                if (g_pServer->m_bPaused) {
                    if (m_pControlState->m_nMode == 0x106e) {
                        m_pControlState->m_pCamera->ResetZoom();
                        m_pControlState->m_pCamera->SnapToTarget();
                    }
                } else {
                    CCamera* pCam = m_pControlState->m_pCamera;
                    pCam->m_fYaw = VectorToFacing(&m_vOrientation);
                }
                g_pServer->GetGuiManager()->NotifyPause(3);
                g_pServer->TogglePause();
            }
            break;

        case 14:
            if (nState == 1 && !g_pServer->m_bPaused && !m_bCyclingTarget) {
                m_nTargetIndex++;
                m_bCyclingTarget = 1;
                m_nCycleDir = 0;
                m_nCycleTimer = 0;
                UpdateTargetCycle(1);
            }
            break;

        case 15:
            if (nState == 1 && !g_pServer->m_bPaused && !m_bCyclingTarget) {
                m_nTargetIndex--;
                m_bCyclingTarget = 1;
                m_nCycleDir = 1;
                m_nCycleTimer = 0;
                UpdateTargetCycle(1);
            }
            break;

        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33: {
            CGuiPanel* pQuickbar = g_pServer->GetGuiManager()->m_pQuickbar;
            if (pQuickbar) {
                int nSlot = nAction - 24;
                if (pQuickbar->m_fAlpha == 0.0f) {
                    g_bQuickbarWasHidden = 1;
                }
                if (nState == 1 || nState == -1) {
                    if (pQuickbar->m_fAlpha < 1.0f || !pQuickbar->IsVisible()) {
                        pQuickbar->SetVisible(1);
                        pQuickbar->m_alphaAnim.AddKey(1.0f, pQuickbar->m_fAlpha, 1.0f, 0.0f, 0.0f, 0);
                        pQuickbar->m_alphaAnim.AddKey(pQuickbar->m_fAlpha, 1.0f, 0.05f, 0.5f, 0.0f, 1);
                        pQuickbar->m_alphaAnim.AddKey(1.0f, 0.0f, 0.05f, 0.5f, 5.0f, 1);
                    } else if (pQuickbar->m_fAlpha >= 1.0f) {
                        pQuickbar->m_alphaAnim.AddKey(1.0f, 0.0f, 0.05f, 0.5f, 5.0f, 0);
                    }
                    switch (nAction) {
                    case 20:
                        pQuickbar->OnDirDown(0, -1);
                        pQuickbar->OnDirDown(0, -2);
                        break;
                    case 21:
                        pQuickbar->OnDirLeft(0, -1);
                        pQuickbar->OnDirLeft(0, -2);
                        break;
                    case 22:
                        pQuickbar->OnDirUp(0, 1);
                        pQuickbar->OnDirUp(0, 2);
                        break;
                    case 23:
                        pQuickbar->OnDirRight(0, 1);
                        pQuickbar->OnDirRight(0, 2);
                        break;
                    default:
                        pQuickbar->OnSlotKey(nSlot, 1);
                        pQuickbar->OnSlotKey(nSlot, 2);
                        break;
                    }
                } else if (nState == 3 || nState == -3) {
                    if (!m_bQuickbarLocked) {
                        switch (nAction) {
                        case 20:
                            pQuickbar->OnDirDown(0, -nState);
                            break;
                        case 21:
                            pQuickbar->OnDirLeft(0, -nState);
                            break;
                        case 22:
                            pQuickbar->OnDirUp(0, nState);
                            break;
                        case 23:
                            pQuickbar->OnDirRight(0, nState);
                            break;
                        default:
                            pQuickbar->OnSlotKey(nSlot, nState);
                            break;
                        }
                    }
                } else if (nState == 2 || nState == -2) {
                    g_bQuickbarWasHidden = 0;
                    pQuickbar->OnRelease(nState);
                }
            }
            break;
        }
        }
        }
    }

    int nControlMode = g_pServer->m_nControlMode;
    if (nControlMode == 0 || nControlMode == 2) {
        if (pInput->m_aActions[10].m_nHeld >= 1) {
            if (!g_pServer->m_bPaused && GetAI() && GetAI()->m_pTarget && !HasStatusEffect(0x12)) {
                StrafeOrDodge(pInput->m_aActions[17].m_fValue, -pInput->m_aActions[10].m_fValue, 0);
                pInput->m_aActions[10].m_nHeld = 0;
                m_pMoveCtrl->ResetHoriz(0);
                m_pMoveCtrl->ResetVert(0);
                if (!m_bQuickbarLocked) {
                    g_pServer->GetEventQueue()->SetCooldown(1000);
                }
            }
        } else if (pInput->m_aActions[17].m_nHeld >= 1) {
            if (!g_pServer->m_bPaused && GetAI() && GetAI()->m_pTarget && !HasStatusEffect(0x12)) {
                StrafeOrDodge(pInput->m_aActions[17].m_fValue, -pInput->m_aActions[10].m_fValue, 0);
                pInput->m_aActions[17].m_nHeld = 0;
                m_pMoveCtrl->ResetHoriz(0);
                m_pMoveCtrl->ResetVert(0);
                if (!m_bQuickbarLocked) {
                    g_pServer->GetEventQueue()->SetCooldown(1000);
                }
            }
        }
    }

    if (g_pServer->m_bInputEnabled && g_pServer->m_nGameMode != 1) {
        ProcessMovement(-pInput->m_aActions[10].m_fValue, pInput->m_aActions[17].m_fValue, pInput, 0);
    } else if (g_pServer->GetModule()->m_pCameraMgr->GetActiveCamera(-1)->GetCameraType() == 0x1074 ||
               g_pServer->GetModule()->m_pCameraMgr->GetActiveCamera(-1)->GetCameraType() == 0x106e) {
        ProcessMovement(-pInput->m_aActions[10].m_fValue, pInput->m_aActions[17].m_fValue, pInput, 0);
    }
}
