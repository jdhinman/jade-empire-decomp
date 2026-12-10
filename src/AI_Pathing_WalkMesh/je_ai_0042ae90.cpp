// Function: je_ai_0042ae90
// Address:  0x0042ae90 (1316 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:00:24.621Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0042ae90
/*
 * Notes:
 * CClientExoAppInternal::EndCutscene(int bDecrementLetterbox, int bDecrement1F4, int bSkipResetAI) (AI_Pathing_WalkMesh / client cutscene teardown manager) decrements nested cutscene reference counts, fades letterbox/subtitle HUD panels, restores camera, audio, input, and renderer state, frees cutscene data, and clears headbone overrides on active creatures and the player party leader.
 * 
 * Parameters & Key Struct Offsets:
 * - Implicit this pointer (ECX) points to CClientExoAppInternal:
 *   - +0x11c: unsigned int m_nPlayerObjId
 *   - +0x124: CSoundController* m_pSoundCtrl (vtable +0x54 RestoreAudio)
 *   - +0x1e4: int m_nCameraMode
 *   - +0x1e8: int m_nSavedAudioState
 *   - +0x1ec: unsigned int m_nCutsceneDepth (nested cutscene counter)
 *   - +0x1f0: unsigned int m_nLetterboxDepth
 *   - +0x1f4: unsigned int m_nField1F4
 *   - +0x23c: CCutsceneData* m_pCutsceneData
 *   - +0x310: CCameraController* m_pCamera
 * - Stack args: bDecrementLetterbox ([esp+0x20]), bDecrement1F4 ([esp+0x24]), bSkipResetAI ([esp+0x28]).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_nCutsceneDepth <= 0.
 * 2. If none of panels 0x30, 0x14, 0x7, or 0x57 are open, resets the HUD via g_HudManager.ResetHud().
 * 3. Optionally decrements m_nLetterboxDepth, fetches letterbox (0x16) and subtitle (0x17) panels. When m_nCutsceneDepth == 1, resets m_nLetterboxDepth = 0, fades both panels out over 0.25f, calls SetCutsceneState(1), resolves m_nPlayerObjId via GetGameObject, and calls SetCutsceneMode(1) on the player creature. Otherwise, if m_nLetterboxDepth == 0, fades both panels in over 0.25f.
 * 4. Optionally decrements m_nField1F4, updates cutscene state, and restores camera mode on g_pApp->m_pInternal->m_pCamera if non-null. If m_nCutsceneDepth > 1, decrements m_nCutsceneDepth and returns early.
 * 5. On final exit (depth == 1): re-enables render flags, shows HUD (1, 2), unlocks input via temporary polymorphic CInputLock::SetInputLock(1, 2), clears player AI state flag unless bSkipResetAI is set, resets player cutscene state, restores audio, deletes m_pCutsceneData, clears combat state flag, closes panels 0x16 and 0x17, resets m_nCutsceneDepth = 0, refreshes g_pApp->m_nLastTime from g_pExoBase->m_pTimer->GetTime(), restores player camera and applies effect 0x50 (2.0f), then iterates all area creatures resetting animations (-1) and clearing "headbone" overrides on model parts 0xff and 0xfe for living creatures and the party leader.
 * 
 * Compiler & Codegen Notes:
 * - Zero-frame SEH function (no sub esp) under MSVC 7.1 /O2 /G7 /EHsc with 1 unwind state: the 4-byte local CInputLock (virtual dtor) coalesces into parameter slot bDecrement1F4 ([esp+0x24]), and pObj coalesces into bDecrementLetterbox ([esp+0x20]).
 * - Inline CClientApp::ResetLastTime() caches g_pApp in EDI across the 64-bit GetTime() call, yielding a 395/395 exact match.
 */

extern "C" void __cdecl SetCutsceneState(int bVal);
extern "C" void __cdecl SetRenderFlagA(int bVal);
extern "C" void __cdecl SetRenderFlagB(int bVal);

struct CExoTimer {
    unsigned __int64 GetTime();
};

struct CExoBase {
    unsigned char m_pad00[0x04];
    CExoTimer* m_pTimer;
};

extern CExoBase* g_pExoBase;

struct CHudManager {
    void ResetHud();
};

extern CHudManager g_HudManager;

struct CInputLock {
    virtual ~CInputLock() {}

    void SetInputLock(int bUnlock, int nMask);
};

struct CGuiLetterboxPanel {
    void SetFade(int bShow, float fDuration);
};

struct CGuiSubtitlePanel {
    void SetFade(int bShow, float fDuration);
};

struct CGuiManager {
    void* GetPanel(int nPanelId);
    void ShowHud(int nArg1, int nArg2);
    void ClosePanel(int nPanelId);
};

struct CCameraController {
    void SetCameraMode(int nMode);
};

struct CAnimState {
    void ResetAnim(int nVal);
};

struct CModelNode {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void VFunc0E();
    virtual void VFunc0F();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc1A();
    virtual void VFunc1B();
    virtual void VFunc1C();
    virtual void VFunc1D();
    virtual void VFunc1E();
    virtual void VFunc1F();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc2A();
    virtual void VFunc2B();
    virtual void VFunc2C();
    virtual void VFunc2D();
    virtual void VFunc2E();
    virtual void VFunc2F();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc3A();
    virtual void VFunc3B();
    virtual void VFunc3C();
    virtual void VFunc3D();
    virtual void VFunc3E();
    virtual void VFunc3F();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc4A();
    virtual void VFunc4B();
    virtual void VFunc4C();
    virtual void VFunc4D();
    virtual void VFunc4E();
    virtual void VFunc4F();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void VFunc5A();
    virtual void VFunc5B();
    virtual void VFunc5C();
    virtual void VFunc5D();
    virtual void VFunc5E();
    virtual void VFunc5F();
    virtual void VFunc60();
    virtual void VFunc61();
    virtual void VFunc62();
    virtual void VFunc63();
    virtual void VFunc64();
    virtual void VFunc65();
    virtual void VFunc66();
    virtual void VFunc67();
    virtual void VFunc68();
    virtual void VFunc69();
    virtual void VFunc6A();
    virtual void VFunc6B();
    virtual void ClearBoneOverride(const char* szBone, int nFlag); // 0x1b0 (0x6c * 4)
};

struct CModel {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual CModelNode* GetPartNode(int nPartId); // +0x0c
};

struct CCreatureCombatData {
    unsigned char m_pad00[0xa0];
    int m_nFieldA0;
};

struct CCreatureAIState {
    unsigned char m_pad00[0x4c];
    int m_nField4C;
};

struct CGameCreature {
    unsigned char m_pad04[0x584];
    int m_nField588;                // +0x588
    unsigned char m_pad58C[0x260];
    CCreatureCombatData* m_pCombat; // +0x7ec
    unsigned char m_pad7F0[0x98c];
    CCreatureAIState* m_pAIState;   // +0x117c

    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void VFunc0E();
    virtual void VFunc0F();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc1A();
    virtual void VFunc1B();
    virtual void VFunc1C();
    virtual void VFunc1D();
    virtual void VFunc1E();
    virtual void VFunc1F();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual CAnimState* GetAnimState(); // +0x88 (0x22 * 4)
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc2A();
    virtual void VFunc2B();
    virtual void VFunc2C();
    virtual void VFunc2D();
    virtual void VFunc2E();
    virtual void VFunc2F();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual CModel* GetModel(); // +0xcc (0x33 * 4)

    void SetCutsceneMode(int bVal);
    void ResetAfterCutscene();
    void RestoreCameraState();
    void ApplyEffect(int nId, int bArg2, int nArg3, float fDuration);
    int IsDead();
};

struct CGameObject {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0A();
    virtual CGameCreature* AsCreature(); // +0x2c (0xb * 4)
};

struct CSoundController {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void VFunc0E();
    virtual void VFunc0F();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void RestoreAudio(int nArg); // +0x54 (0x15 * 4)
};

struct CCutsceneData {
    ~CCutsceneData();
};

struct CClientExoAppInternal;

struct CClientApp {
    unsigned char m_pad00[0x50];
    unsigned __int64 m_nLastTime;       // +0x50
    unsigned char m_pad58[0x48];
    CClientExoAppInternal* m_pInternal; // +0xa0
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiMgr;             // +0xb4

    void SetAppFlag(int bVal);
    void ResetLastTime() { m_nLastTime = g_pExoBase->m_pTimer->GetTime(); }
};

extern CClientApp* g_pApp;

struct CClientExoAppInternal {
    unsigned char m_pad00[0x11c];
    unsigned int m_nPlayerObjId;        // +0x11c
    unsigned char m_pad120[0x04];
    CSoundController* m_pSoundCtrl;     // +0x124
    unsigned char m_pad128[0xbc];
    int m_nCameraMode;                  // +0x1e4
    int m_nSavedAudioState;             // +0x1e8
    unsigned int m_nCutsceneDepth;      // +0x1ec
    unsigned int m_nLetterboxDepth;     // +0x1f0
    unsigned int m_nField1F4;           // +0x1f4
    unsigned char m_pad1F8[0x44];
    CCutsceneData* m_pCutsceneData;     // +0x23c
    unsigned char m_pad240[0xd0];
    CCameraController* m_pCamera;       // +0x310

    void GetGameObject(unsigned int* pId, CGameObject** ppOut);
    void UpdateCutsceneState();
    CGameCreature* GetPartyMember(int nArg1, int nArg2, int nArg3, int nArg4);
    int GetCreatureCount();
    CGameCreature* GetCreature(int nIndex);

    void EndCutscene(int bDecrementLetterbox, int bDecrement1F4, int bSkipResetAI);
};

void CClientExoAppInternal::EndCutscene(int bDecrementLetterbox, int bDecrement1F4, int bSkipResetAI) {
    if (m_nCutsceneDepth <= 0) {
        return;
    }

    if (!g_pApp->m_pGuiMgr->GetPanel(0x30) &&
        !g_pApp->m_pGuiMgr->GetPanel(0x14) &&
        !g_pApp->m_pGuiMgr->GetPanel(0x7) &&
        !g_pApp->m_pGuiMgr->GetPanel(0x57)) {
        g_HudManager.ResetHud();
    }

    if (bDecrementLetterbox && m_nLetterboxDepth > 0) {
        m_nLetterboxDepth--;
    }

    CGuiLetterboxPanel* pLetterbox = (CGuiLetterboxPanel*)g_pApp->m_pGuiMgr->GetPanel(0x16);
    CGuiSubtitlePanel* pSubtitle = (CGuiSubtitlePanel*)g_pApp->m_pGuiMgr->GetPanel(0x17);

    if (m_nCutsceneDepth == 1) {
        m_nLetterboxDepth = 0;
        pLetterbox->SetFade(0, 0.25f);
        pSubtitle->SetFade(0, 0.25f);
        SetCutsceneState(1);

        CGameObject* pObj = 0;
        GetGameObject(&m_nPlayerObjId, &pObj);
        CGameCreature* pCreature = (!pObj) ? 0 : pObj->AsCreature();
        pCreature->SetCutsceneMode(1);
    } else if (m_nLetterboxDepth == 0) {
        pLetterbox->SetFade(1, 0.25f);
        pSubtitle->SetFade(1, 0.25f);
    }

    if (bDecrement1F4) {
        m_nField1F4--;
    }

    UpdateCutsceneState();

    CClientExoAppInternal* pInternal = g_pApp->m_pInternal;
    if (pInternal->m_pCamera) {
        pInternal->m_pCamera->SetCameraMode(pInternal->m_nCameraMode);
    }

    if (m_nCutsceneDepth > 1) {
        m_nCutsceneDepth--;
        return;
    }

    SetRenderFlagA(1);
    SetRenderFlagB(1);
    g_pApp->m_pGuiMgr->ShowHud(1, 2);

    {
        CInputLock lock;
        lock.SetInputLock(1, 2);
    }

    if (!bSkipResetAI) {
        GetPartyMember(0, 5, 0, 1)->m_pAIState->m_nField4C = 0;
    }

    GetPartyMember(0, 5, 0, 1)->ResetAfterCutscene();
    m_pSoundCtrl->RestoreAudio(m_nSavedAudioState);

    if (m_pCutsceneData) {
        delete m_pCutsceneData;
    }
    m_pCutsceneData = 0;

    g_pApp->SetAppFlag(1);

    CCreatureCombatData* pCombat = g_pApp->m_pInternal->GetPartyMember(0, 5, 0, 1)->m_pCombat;
    if (pCombat) {
        pCombat->m_nFieldA0 = 0;
    }

    g_pApp->m_pGuiMgr->ClosePanel(0x16);
    g_pApp->m_pGuiMgr->ClosePanel(0x17);

    m_nCutsceneDepth = 0;
    g_pApp->ResetLastTime();

    GetPartyMember(0, 5, 0, 1)->RestoreCameraState();
    GetPartyMember(0, 5, 0, 1)->ApplyEffect(0x50, 1, -1, 2.0f);

    int nCount = GetCreatureCount();
    for (int i = 0; i < nCount; i++) {
        CGameCreature* pCreature = GetCreature(i);
        if (pCreature) {
            pCreature->GetAnimState()->ResetAnim(-1);
            if (pCreature->m_nField588 && !pCreature->IsDead()) {
                if (pCreature->GetModel() && pCreature->GetModel()->GetPartNode(0xff)) {
                    pCreature->GetModel()->GetPartNode(0xff)->ClearBoneOverride("headbone", 0);
                    if (pCreature->GetModel()->GetPartNode(0xfe)) {
                        pCreature->GetModel()->GetPartNode(0xfe)->ClearBoneOverride("headbone", 0);
                    }
                }
            }
        }
    }

    if (GetPartyMember(0, 5, 0, 1)->m_nField588 &&
        GetPartyMember(0, 5, 0, 1)->GetModel() &&
        GetPartyMember(0, 5, 0, 1)->GetModel()->GetPartNode(0xff)) {
        GetPartyMember(0, 5, 0, 1)->GetModel()->GetPartNode(0xff)->ClearBoneOverride("headbone", 0);
        if (GetPartyMember(0, 5, 0, 1)->GetModel()->GetPartNode(0xfe)) {
            GetPartyMember(0, 5, 0, 1)->GetModel()->GetPartNode(0xfe)->ClearBoneOverride("headbone", 0);
        }
    }
}
