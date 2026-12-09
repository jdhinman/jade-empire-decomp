// Function: je_crt_004f2f70
// Address:  0x004f2f70 (1673 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:04:47.621Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f2f70
/*
 * Notes:
 * CPlayerCreature::SetCombatMode(int bCombatMode) transitions the player creature into or out of active combat mode, coordinating HUD state, renderer flags, event logging, input actions, martial-arts style cost validation, encounter combat music, and AI/combat cleanup.
 * 
 * Parameters and key struct offsets:
 * - this (CPlayerCreature*): m_cameraBlend (+0x528), m_pEncounterList (+0x550), m_nFallbackStyle (+0x584), m_bCombatMode (+0x588), m_targetTracker (+0x58c), m_nStyleSlot628 (+0x628), m_actionQueue (+0x698), m_combatStats (+0x998), m_bSavedStance (uint8 +0x1144), m_pCombatAI (+0x117c: m_pSubTarget +0x10, m_pTempObj +0x2c, m_bHasTempObj +0x50, m_nField5C +0x5c), m_soundController (+0x127c), m_nEffectHandle (+0x12d8), and m_nField12E0 (+0x12e0).
 * - Globals: g_pGameApp (0x76c924: m_pWorld +0xa0, m_pCameraMgr +0xac, m_pGuiMgr +0xb4, m_pEffectMgr +0xc4, m_pLogger +0xc8, m_nSpecialCombatId +0xeb88), g_pRules (0x76c928: m_pTwoDA +0x0), g_pAudioMgr (0x76c92c: m_wCombatTrack +0x2f2), and g_bExplorationFlag (0x76c9ac).
 * 
 * Algorithm and side effects:
 * 1. Stores m_bCombatMode = bCombatMode, resets m_targetTracker to an invalid CObjectId (0xffffffff) with flag 0, and updates HUD combat mode via g_pGameApp->SetCombatHUDMode (suppressing it to 0 if entering combat while m_pWorld->m_nCutsceneCount > 0).
 * 2. Entering combat (bCombatMode != 0):
 *    - Clears g_bExplorationFlag, disables renderer mode 3 and shadow flag (0) with FlushRenderQueue() between them, and logs "Player Combat Mode Activated" via g_pGameApp->GetLogger()->LogEvent(1, ...).
 *    - Updates input actions (0x12, 0x50, 0x51 with weight 2.0f), notifies game/camera/stats/controls, queries 2DA table 0x12 column "StyleCost" for GetActiveStyle(), and falls back to FindDefaultStyle(m_nStyleSlot628) if StyleCost > 0 and !CanUseStyle(nActiveStyle, 1).
 *    - Notifies current area OnCombatStart(), refreshes GUI panel 0x18 if present, calls UpdateCombatState(), and iterates m_pEncounterList (active only) to resolve each enabled encounter's combat music track (falling back to CArea::GetSoundEnvironment(), asserting line 0x142 of carea.h if m_pStaticResObj is NULL), start combat music, and trigger event 0x19.
 * 3. Leaving combat (bCombatMode == 0):
 *    - Checks m_actionQueue.GetCurrent(); if active, raises action 0x2a and either runs behavior (m_nField10, m_nField14, 0) if behavior 0x17 is active or cancels via OnActionCancelled and clears action 0x2a.
 *    - Re-enables renderer mode 3 and shadow flag (1), calls OnLeaveCombatWorld() when cutscene count is 0, stops sound controller, removes m_nEffectHandle (>= 0), refreshes GUI panel 0x18, scans non-muted encounters to blend camera state via m_cameraBlend.Blend(..., 1.0f, 0, 0, 0), ends special combat if active, stops combat music, resets combat timer, restores stance m_bSavedStance, notifies area OnCombatEnd(), resets m_pCombatAI sub-target and deletes m_pCombatAI->m_pTempObj if flagged.
 * 
 * Compiler codegen details (MSVC 7.1 /O2 /G7 /EHsc):
 * Five C++ EH unwind states manage the four temporary CExoString arguments for LogEvent (states 0..3) and the "StyleCost" CExoString (state 4) in a 0x40-byte frame. Authentic BioWare inline accessors (GetWorld, GetLogger, GetTwoDA, GetRenderer, GetStyleSlot/SetFallbackStyle, ResetSubTarget, ClearTempObj) reproduce exact MSVC 7.1 scratch-register round-robin phasing across all 470 instructions.
 */

struct CExoAssertHandler {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x8];
    CExoAssertHandler* m_pAssertHandler;
};

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString(const char* szText);
    ~CExoString();
};

extern CExoBaseGlobals* g_pExoBase;
extern const unsigned int g_nInvalidObjectId;
extern unsigned int g_nDefaultObjectId;
extern unsigned char g_bExplorationFlag;

struct CObjectId {
    unsigned int m_nValue;

    CObjectId() {
        m_nValue = g_nInvalidObjectId;
    }

    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nValue = other.m_nValue;
        }
    }
};

static CObjectId MakeInvalidObjectId() {
    CObjectId id;
    return id;
}

struct CSoundEnvData {
    unsigned char m_pad00[0x10];
    unsigned short m_wEnvId;
};

struct CAreaStaticRes {
    unsigned char m_pad00[0x140];
    CSoundEnvData* m_pSoundEnv;
    int m_nSoundEnvCount;
};

struct CArea {
    unsigned char m_pad00[0x1c];
    CAreaStaticRes* m_pStaticResObj;

    void OnCombatStart();
    void OnCombatEnd();

    __forceinline unsigned short GetSoundEnvironment() {
        unsigned short wEnv = 0;
        if (!m_pStaticResObj) {
            g_pExoBase->m_pAssertHandler->Assert(
                0x142,
                "c:\\backup\\bioware\\jadepc\\warriors\\carea.h",
                "CArea::GetSoundEnvironment() Static CResObject NULL");
        }
        if (m_pStaticResObj->m_nSoundEnvCount > 0 && m_pStaticResObj->m_pSoundEnv) {
            wEnv = m_pStaticResObj->m_pSoundEnv->m_wEnvId;
        }
        return wEnv;
    }
};

struct CWorldManager {
    unsigned char m_pad00[0x1ec];
    unsigned int m_nCutsceneCount;

    CArea* GetCurrentArea();
};

struct CCameraManager {
    void OnEnterCombat();
};

struct CGuiPanel {
    void Refresh();
};

struct CGuiManager {
    CGuiPanel* GetPanel(int nPanelId);
};

struct CEffectManager {
    void RemoveEffect(int nHandle);
};

struct CEventLogger {
    void LogEvent(
        int nLevel,
        const CExoString& sMsg,
        const CExoString& sArg1,
        const CExoString& sArg2,
        const CExoString& sArg3);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorld;          // 0x0a0
    unsigned char m_padA4[0x08];
    CCameraManager* m_pCameraMgr;     // 0x0ac
    unsigned char m_padB0[0x04];
    CGuiManager* m_pGuiMgr;           // 0x0b4
    unsigned char m_padB8[0x0c];
    CEffectManager* m_pEffectMgr;     // 0x0c4
    CEventLogger* m_pLogger;          // 0x0c8
    unsigned char m_padCC[0xeabc];
    unsigned int m_nSpecialCombatId;  // 0xeb88

    CWorldManager* GetWorld() { return m_pWorld; }
    CEventLogger* GetLogger() { return m_pLogger; }
    void SetCombatHUDMode(int bCombat);
    void OnCombatStartedA();
    void OnCombatStartedB();
    void OnCombatEnded();
    void ResetCombatTimer();
    void EndSpecialCombat(int nArg1, int nArg2);
};

struct CTwoDATable {
    void GetINTEntry(int nRow, const CExoString& sColumn, int* pOut);
};

struct CTwoDAManager {
    CTwoDATable* GetTable(int nTableId);
};

struct CRulesManager {
    CTwoDAManager* m_pTwoDA;
    CTwoDAManager* GetTwoDA() { return m_pTwoDA; }
};

struct CAudioManager {
    unsigned char m_pad00[0x2f2];
    unsigned short m_wCombatTrack;    // 0x2f2

    void SetCombatMusic(unsigned short wTrackId);
    void PlayMusicTrack(unsigned short wTrack, int nArg2, int nArg3);
    void StartCombatMusic();
    void StopCombatMusic();
    void SetAmbientFlag(int bEnabled);
};

extern CGameApp* g_pGameApp;
extern CRulesManager* g_pRules;
extern CAudioManager* g_pAudioMgr;
extern void __cdecl FlushRenderQueue();

struct CVisualRenderer {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36();
    virtual void SetShadowEnabled(int bEnabled); // +0x94 (slot 37)
    virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual void V58(); virtual void V59(); virtual void V60(); virtual void V61();
    virtual void V62(); virtual void V63();
    virtual void SetRenderMode(int nMode, int bEnabled); // +0x100 (slot 64)
};

struct CVisualObject {
    unsigned char m_pad00[0x1c8];
    CVisualRenderer* m_pRenderer;
    CVisualRenderer* GetRenderer() { return m_pRenderer; }
};

struct CCombatMusicInfo {
    int m_bEnabled;
    unsigned char m_pad04[0x98];
    int m_nCombatMusicId;             // 0x9c

    int IsMuted(int nFlag);
};

struct CEncounterStats {
    unsigned char m_pad00[0x34];
    int m_nField34;
    int m_nField38;
};

struct CEncounter {
    unsigned char m_pad00[0x1b8];
    CCombatMusicInfo* m_pMusicInfo;

    CEncounterStats* GetStats();
};

struct CEncounterList {
    int m_nCount;

    CEncounter* GetEntry(int nIndex, int bActiveOnly);
};

struct CTargetTracker {
    int m_nDummy;
    void SetTarget(CObjectId objId, int bFlag);
    void ClearTarget(CObjectId id) {
        SetTarget(id, 0);
    }
};

struct CCombatAction {
    unsigned char m_pad04[0x08];
    int m_nField0C;
    int m_nField10;
    int m_nField14;

    virtual void V00();
    virtual int IsActive(); // +0x04
};

struct CActionQueue {
    int m_nDummy;
    CCombatAction* GetCurrent();
};

struct CBehaviorManager {
    int HasBehavior(int nId, int nArg2);
    void RunBehavior(int nArg1, int nArg2, int nArg3);
};

struct CCameraBlend {
    int m_nDummy;
    void Blend(int nTarget, float fWeight, int a, int b, int c);
};

struct CCombatStats {
    int m_nDummy;
    void SetActive(int bActive);
};

struct CSoundController {
    int m_nDummy;
    void Stop(int bImmediate);
};

struct CSubTarget {
    void Reset(int a, int b, int c);
};

struct CTempCombatObj {
    ~CTempCombatObj();
};

struct CCombatAI {
    unsigned char m_pad00[0x10];
    CSubTarget* m_pSubTarget;         // 0x10
    unsigned char m_pad14[0x18];
    CTempCombatObj* m_pTempObj;       // 0x2c
    unsigned char m_pad30[0x20];
    int m_bHasTempObj;                // 0x50
    unsigned char m_pad54[0x08];
    int m_nField5C;                   // 0x5c

    void ResetSubTarget() {
        if (m_pSubTarget) {
            m_pSubTarget->Reset(0, 0, 0);
        }
    }
    void ClearTempObj() {
        if (m_pTempObj) {
            delete m_pTempObj;
            m_pTempObj = 0;
        }
    }
};

struct CPlayerCreature {
    unsigned char m_pad04[0x524];
    CCameraBlend m_cameraBlend;       // 0x528
    unsigned char m_pad52C[0x24];
    CEncounterList* m_pEncounterList; // 0x550
    unsigned char m_pad554[0x30];
    int m_nFallbackStyle;             // 0x584
    int m_bCombatMode;                // 0x588
    CTargetTracker m_targetTracker;   // 0x58c
    unsigned char m_pad590[0x98];
    int m_nStyleSlot628;              // 0x628
    unsigned char m_pad62C[0x6c];
    CActionQueue m_actionQueue;       // 0x698
    unsigned char m_pad69C[0x2fc];
    CCombatStats m_combatStats;       // 0x998
    unsigned char m_pad99C[0x7a8];
    unsigned char m_bSavedStance;     // 0x1144
    unsigned char m_pad1145[0x37];
    CCombatAI* m_pCombatAI;           // 0x117c
    unsigned char m_pad1180[0xfc];
    CSoundController m_soundController; // 0x127c
    unsigned char m_pad1280[0x58];
    int m_nEffectHandle;              // 0x12d8
    unsigned char m_pad12DC[0x04];
    int m_nField12E0;                 // 0x12e0

    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual CBehaviorManager* GetBehaviorMgr(); // +0x80 (slot 32)
    virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36();
    virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48();
    virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52();
    virtual void V53(); virtual void V54(); virtual void V55(); virtual void V56();
    virtual void V57(); virtual void V58(); virtual void V59(); virtual void V60();
    virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void V68();
    virtual void V69(); virtual void V70();
    virtual int GetActiveStyle(); // +0x11c (slot 71)
    virtual void V72(); virtual void V73();
    virtual void OnActionCancelled(int nActionId, int nArg2, int nArg3); // +0x128 (slot 74)
    virtual void V75(); virtual void V76(); virtual void V77();
    virtual int CanUseStyle(int nStyleId, int bCheck); // +0x138 (slot 78)

    CVisualObject* GetVisualObject();
    void SetInputAction(int nActionId, int nArg2, int nArg3, float fWeight);
    void SetCombatStanceFlag(int bEnabled);
    void EnableCombatControls(int bEnabled);
    int FindDefaultStyle(int nSlot);
    void UpdateCombatState();
    void TriggerCombatEvent(int nEventId);
    void OnLeaveCombatWorld();
    void RestoreStance(int nStance, int nArg2);
    void CleanupCombatState();

    int GetStyleSlot() const { return m_nStyleSlot628; }
    void SetFallbackStyle(int nStyle) { m_nFallbackStyle = nStyle; }
    void SetCombatMode(int bCombatMode);
};

void CPlayerCreature::SetCombatMode(int bCombatMode) {
    m_bCombatMode = bCombatMode;
    m_targetTracker.ClearTarget(CObjectId());

    if (bCombatMode && g_pGameApp->GetWorld()->m_nCutsceneCount > 0) {
        g_pGameApp->SetCombatHUDMode(0);
    } else {
        g_pGameApp->SetCombatHUDMode(bCombatMode);
    }

    if (bCombatMode) {
        g_bExplorationFlag = 0;
        GetVisualObject()->GetRenderer()->SetRenderMode(3, 0);
        FlushRenderQueue();
        GetVisualObject()->GetRenderer()->SetShadowEnabled(0);

        g_pGameApp->GetLogger()->LogEvent(1, "Player Combat Mode Activated", "", "", "");

        SetInputAction(0x12, 0, -1, 2.0f);
        g_pGameApp->OnCombatStartedA();
        g_pGameApp->OnCombatStartedB();
        SetInputAction(0x50, 0, -1, 2.0f);
        SetInputAction(0x51, 0, -1, 2.0f);
        SetCombatStanceFlag(1);
        g_pGameApp->m_pCameraMgr->OnEnterCombat();
        m_combatStats.SetActive(1);
        EnableCombatControls(1);

        int nActiveStyle = GetActiveStyle();
        int nStyleCost = 0;
        g_pRules->GetTwoDA()->GetTable(0x12)->GetINTEntry(nActiveStyle, "StyleCost", &nStyleCost);
        if (nStyleCost > 0 && !CanUseStyle(nActiveStyle, 1)) {
            SetFallbackStyle(FindDefaultStyle(GetStyleSlot()));
        }

        g_pGameApp->GetWorld()->GetCurrentArea()->OnCombatStart();
        if (g_pGameApp->m_pGuiMgr->GetPanel(0x18)) {
            g_pGameApp->m_pGuiMgr->GetPanel(0x18)->Refresh();
        }
        UpdateCombatState();

        for (int i = 0; i < m_pEncounterList->m_nCount; ++i) {
            CEncounter* pEnc = m_pEncounterList->GetEntry(i, 1);
            if (pEnc && pEnc->m_pMusicInfo && pEnc->m_pMusicInfo->m_bEnabled) {
                int nMusicId = pEnc->m_pMusicInfo->m_nCombatMusicId;
                unsigned short wTrack = 0;
                if (nMusicId != 0) {
                    wTrack = (unsigned short)nMusicId;
                } else {
                    CArea* pArea = g_pGameApp->GetWorld()->GetCurrentArea();
                    if (!pArea->m_pStaticResObj) {
                        g_pExoBase->m_pAssertHandler->Assert(
                            0x142,
                            "c:\\backup\\bioware\\jadepc\\warriors\\carea.h",
                            "CArea::GetSoundEnvironment() Static CResObject NULL");
                    }
                    if (pArea->m_pStaticResObj->m_nSoundEnvCount > 0 && pArea->m_pStaticResObj->m_pSoundEnv) {
                        wTrack = pArea->m_pStaticResObj->m_pSoundEnv->m_wEnvId;
                    }
                }
                g_pAudioMgr->SetCombatMusic(wTrack);
                g_pAudioMgr->PlayMusicTrack(g_pAudioMgr->m_wCombatTrack, 0, 0);
                g_pAudioMgr->StartCombatMusic();
                TriggerCombatEvent(0x19);
            }
        }
    } else {
        CCombatAction* pAct = m_actionQueue.GetCurrent();
        if (pAct && pAct->IsActive()) {
            SetInputAction(0x2a, 1, 1, 2.0f);
            if (GetBehaviorMgr()->HasBehavior(0x17, -1)) {
                int nA = pAct->m_nField10;
                int nB = pAct->m_nField14;
                GetBehaviorMgr()->RunBehavior(nA, nB, 0);
            } else {
                OnActionCancelled(pAct->m_nField0C, 0, 1);
                SetInputAction(0x2a, 0, -1, 2.0f);
            }
        }

        GetVisualObject()->GetRenderer()->SetRenderMode(3, 1);
        FlushRenderQueue();
        GetVisualObject()->GetRenderer()->SetShadowEnabled(1);

        int nMusicA = -2;
        int nMusicB = -2;
        if (g_pGameApp->GetWorld()->m_nCutsceneCount <= 0) {
            OnLeaveCombatWorld();
        }

        g_pGameApp->OnCombatEnded();
        m_soundController.Stop(1);
        if (m_nEffectHandle >= 0) {
            g_pGameApp->m_pEffectMgr->RemoveEffect(m_nEffectHandle);
            m_nEffectHandle = -1;
        }
        if (g_pGameApp->m_pGuiMgr->GetPanel(0x18)) {
            g_pGameApp->m_pGuiMgr->GetPanel(0x18)->Refresh();
        }

        for (int i = 0; i < m_pEncounterList->m_nCount; ++i) {
            CEncounter* pEnc = m_pEncounterList->GetEntry(i, 0);
            if (pEnc && !pEnc->m_pMusicInfo->IsMuted(0)) {
                if (nMusicA < 0 && pEnc->GetStats()->m_nField34 > nMusicA) {
                    nMusicA = pEnc->GetStats()->m_nField34;
                    m_cameraBlend.Blend(nMusicA, 1.0f, 0, 0, 0);
                }
                if (nMusicB < 0 && pEnc->GetStats()->m_nField38 > nMusicB) {
                    nMusicB = pEnc->GetStats()->m_nField38;
                }
            }
        }

        if (g_pGameApp->m_nSpecialCombatId != g_nDefaultObjectId) {
            g_pGameApp->EndSpecialCombat(1, 0);
        }

        SetInputAction(0x50, 1, -1, 2.0f);
        SetInputAction(0x51, 1, -1, 2.0f);
        g_pAudioMgr->SetAmbientFlag(0);
        g_pAudioMgr->StopCombatMusic();
        g_pGameApp->ResetCombatTimer();
        RestoreStance(m_bSavedStance, 0);
        g_pGameApp->GetWorld()->GetCurrentArea()->OnCombatEnd();

        m_nField12E0 = 0;
        m_pCombatAI->ResetSubTarget();
        m_pCombatAI->m_nField5C = 0;
        CleanupCombatState();
        if (m_pCombatAI->m_bHasTempObj) {
            m_pCombatAI->ClearTempObj();
            m_pCombatAI->m_bHasTempObj = 0;
        }
    }
}
