// Function: je_crt_00550f30
// Address:  0x00550f30 (486 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:25:36.761Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00550f30
/*
 * Notes:
 * CPanelIntroSequence::AdvanceStage() (__thiscall, 568 B) advances the startup/intro splash-screen state machine on the intro GUI panel and transitions into the main menu once all 10 stages complete.
 * 
 * Key Struct Offsets and State:
 * - CPanelIntroSequence::m_pGuiManager (+0x28): CGuiManager* whose vtable slot 0 retrieves panel 0x63 (main menu panel) via GetPanel(0x63).
 * - CPanelIntroSequence::m_nStage (+0xd4): current stage index (incremented at entry; stages 0..9 handled via dense 10-entry jump table, stage 10 triggers completion).
 * - CPanelIntroSequence::m_fDelayTimer (+0x2cc): float timer set to 0.01f (0x3c23d70a) in stage 8.
 * - CAppManager::m_bIntroComplete (+0x34): set to 1 on completion; CAppManager::m_nLastFrameTime (+0x50..+0x57): 64-bit timestamp populated from g_pExoBase->m_pTimer (+0x04)->GetHighResTime().
 * 
 * Algorithm:
 * 1. Increments m_nStage (+0xd4) and dispatches via switch(m_nStage):
 *    - case 0: recursively calls AdvanceStage() to immediately step into stage 1.
 *    - cases 1, 2, 4, 5, 7: invoke dedicated stage initialization methods (StartStageOne..StartStageSeven).
 *    - cases 3 and 6: share StartStageThreeOrSix().
 *    - case 8: sets m_fDelayTimer = 0.01f.
 *    - case 9: invokes StartStageNine(), constructs a scoped CExoString("backgroundmenu"), and calls g_pAppManager->LoadArea(sBackground, 0).
 * 2. If m_nStage == 10, resets the application frame timer via g_pAppManager->ResetFrameTimer(), sets g_pAppManager->m_bIntroComplete = 1, and shows GUI panel 0x63.
 * 
 * Codegen notes: Compiled with #pragma inline_recursion(on) and #pragma inline_depth(1), causing MSVC 7.1 to inline case 0's recursive AdvanceStage() call once (emitting two 10-entry jump tables and two SEH states for the two CExoString temporaries) and inline CAppManager::ResetFrameTimer() at depth 1 while emitting a direct call at depth 2.
 */

#pragma inline_recursion(on)
#pragma inline_depth(1)

class CExoString {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nStringLength;

    CExoString(const char* pSource);
    ~CExoString();
};

class CExoTimer {
public:
    unsigned __int64 GetHighResTime();
};

class CExoBase {
public:
    int m_nPad00;
    CExoTimer* m_pTimer;
};

extern CExoBase* g_pExoBase;

class CAppManager {
public:
    unsigned char m_pad00[0x34];
    int m_bIntroComplete;
    unsigned char m_pad38[0x18];
    unsigned __int64 m_nLastFrameTime;

    void LoadArea(const CExoString& sAreaName, int bArg);
    inline void ResetFrameTimer() {
        m_nLastFrameTime = g_pExoBase->m_pTimer->GetHighResTime();
    }
};

extern CAppManager* g_pAppManager;

class CGuiPanel {
public:
    void Show();
};

class CGuiManager {
public:
    virtual CGuiPanel* GetPanel(int nPanelId);
};

class CPanelIntroSequence {
public:
    unsigned char m_pad00[0x28];
    CGuiManager* m_pGuiManager;
    unsigned char m_pad2C[0xa8];
    int m_nStage;
    unsigned char m_padD8[0x1f4];
    float m_fDelayTimer;

    void StartStageOne();
    void StartStageTwo();
    void StartStageThreeOrSix();
    void StartStageFour();
    void StartStageFive();
    void StartStageSeven();
    void StartStageNine();
    void AdvanceStage();
};

void CPanelIntroSequence::AdvanceStage() {
    m_nStage++;
    switch (m_nStage) {
        case 0:
            AdvanceStage();
            break;
        case 1:
            StartStageOne();
            break;
        case 2:
            StartStageTwo();
            break;
        case 3:
        case 6:
            StartStageThreeOrSix();
            break;
        case 4:
            StartStageFour();
            break;
        case 5:
            StartStageFive();
            break;
        case 7:
            StartStageSeven();
            break;
        case 8:
            m_fDelayTimer = 0.01f;
            break;
        case 9:
            StartStageNine();
            {
                CExoString sBackground("backgroundmenu");
                g_pAppManager->LoadArea(sBackground, 0);
            }
            break;
    }

    if (m_nStage == 10) {
        g_pAppManager->ResetFrameTimer();
        g_pAppManager->m_bIntroComplete = 1;
        m_pGuiManager->GetPanel(0x63)->Show();
    }
}
