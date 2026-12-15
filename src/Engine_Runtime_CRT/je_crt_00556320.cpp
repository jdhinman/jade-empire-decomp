// Function: je_crt_00556320
// Address:  0x00556320 (614 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:05:53.993Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00556320
/*
 * Notes:
 * CTransitionScreen::OnEvent handles GUI activation events (nEvent == 1 or &g_GuiEventActivate) to execute an area/module transition with a paced loading overlay in the Aurora Engine UI subsystem.
 * 
 * Key parameters & layout:
 * - this (CTransitionScreen*): m_sModuleName at +0x1AE0 (checked non-null and non-empty before loading), m_sModuleResRef at +0x1AEC (passed to CServerExoApp::LoadModule), and m_aTransition at +0x1AF0 (passed to CServerExoApp::RunTransition).
 * - g_pAppManager->m_pServerExoApp (+0xA0) and m_pGuiManager (+0xB4, accessed via inline CAppManager::GetGuiManager()).
 * - g_pExoBase->m_pTimer (+0x04) provides a 64-bit microsecond counter (GetMilliTime / unsigned __int64, divided by 1000 via __aulldiv).
 * 
 * Algorithm & side effects:
 * 1. Computes bIdle = (g_nPendingLoads == 0) up front.
 * 2. If g_pStreamThread is active, logs "My Pause\n" via OutputDebugStringA, pauses streaming, sleeps 250 ms, and logs "Post Pause\n".
 * 3. Optionally loads the target module if m_sModuleName is non-empty, hides GUI controls 0x2C and 4 (vtable +0x3C), closes panels 7 and 0x2C, and opens loading panel 0x41 (fade time 20, progress 0, non-cancelable, StrRef 0xFE1).
 * 4. Records start timestamp, pumps messages, runs the transition, and measures elapsed ms.
 * 5. Enforces a minimum 3000 ms display budget clamped to >= 0, stepping 17 iterations that tick panel 0x41, pump messages, and Sleep(nRemaining / nSteps) before decrementing both.
 * 6. Closes panel 0x41 and, if g_pStreamThread is active, logs "My Resume\n", resumes streaming, sleeps 50 ms, and logs "Post Resume\n".
 * 
 * Codegen notes: Compiled with MSVC 7.1 /O2 /G7. Using CAppManager::GetGuiManager() inline getter aligns /G7 register coloring so nRemaining stays in edi (with eax for setle/sub/and) and nWait in ebx.
 */

#include <windows.h>

#define PAD1(a) virtual void Pad##a();
#define PAD10(a) PAD1(a##0) PAD1(a##1) PAD1(a##2) PAD1(a##3) PAD1(a##4) PAD1(a##5) PAD1(a##6) PAD1(a##7) PAD1(a##8) PAD1(a##9)

struct CGuiControl
{
    PAD10(a) PAD1(b0) PAD1(b1) PAD1(b2) PAD1(b3) PAD1(b4)
    virtual void SetVisible(int bVisible);

    void SetFadeTime(int nTime);
    void SetProgress(int nValue);
    void SetCancelable(int bCancelable);
    void SetStrRef(int nStrRef, int nFlags);
    void Tick();
};

struct CGuiManager
{
    CGuiControl* GetControl(int nId);
    void         ClosePanel(int nId);
    void         OpenPanel(int nId, int nFlags);
};

struct CServerExoApp
{
    void LoadModule(const char* sModuleName);
    void RunTransition(void* pTransition, int nFlags);
};

struct CAppManager
{
    char           m_aData0[0xa0];
    CServerExoApp* m_pServerExoApp;
    char           m_aData1[0xb4 - 0xa4];
    CGuiManager*   m_pGuiManager;
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

struct CExoTimer
{
    unsigned __int64 GetMilliTime();
};

struct CExoBase
{
    char       m_aData[4];
    CExoTimer* m_pTimer;
};

struct CStreamThread
{
    void Pause(int bPause);
    void Resume();
};

extern CAppManager*   g_pAppManager;
extern CExoBase*      g_pExoBase;
extern CStreamThread* g_pStreamThread;
extern int            g_nPendingLoads;
extern char           g_GuiEventActivate;

void PumpMessages(int nFlags, int bIdle);

struct CTransitionScreen
{
    char        m_aData0[0x1ae0];
    const char* m_sModuleName;
    char        m_aData1[0x1aec - 0x1ae4];
    const char* m_sModuleResRef;
    char        m_aTransition[4];

    void OnEvent(void* pSender, int nEvent);
};

void CTransitionScreen::OnEvent(void* pSender, int nEvent)
{
    int bIdle = (g_nPendingLoads == 0);
    if (nEvent == 1 || nEvent == (int)&g_GuiEventActivate) {
        if (g_pStreamThread != 0) {
            OutputDebugStringA("My Pause\n");
            g_pStreamThread->Pause(1);
            Sleep(250);
            OutputDebugStringA("Post Pause\n");
        }

        CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
        if (m_sModuleName != 0 && *m_sModuleName != 0) {
            pServer->LoadModule(m_sModuleResRef);
        }

        g_pAppManager->GetGuiManager()->GetControl(0x2c)->SetVisible(0);
        g_pAppManager->GetGuiManager()->GetControl(4)->SetVisible(0);
        g_pAppManager->GetGuiManager()->ClosePanel(7);
        g_pAppManager->GetGuiManager()->ClosePanel(0x2c);
        g_pAppManager->GetGuiManager()->OpenPanel(0x41, 0);
        g_pAppManager->GetGuiManager()->GetControl(0x41)->SetFadeTime(0x14);
        g_pAppManager->GetGuiManager()->GetControl(0x41)->SetProgress(0);
        g_pAppManager->GetGuiManager()->GetControl(0x41)->SetCancelable(0);
        g_pAppManager->GetGuiManager()->GetControl(0x41)->SetStrRef(0xfe1, 0);

        unsigned __int64 nStart = g_pExoBase->m_pTimer->GetMilliTime();
        PumpMessages(0, bIdle);
        pServer->RunTransition(m_aTransition, 0);
        unsigned __int64 nEnd = g_pExoBase->m_pTimer->GetMilliTime();

        int nElapsed = (int)((nEnd - nStart) / 1000);
        int nRemaining = (3000 - nElapsed > 0) ? 3000 - nElapsed : 0;
        int nSteps = 17;
        while (nSteps > 0) {
            g_pAppManager->GetGuiManager()->GetControl(0x41)->Tick();
            PumpMessages(0, bIdle);
            int nWait = nRemaining / nSteps;
            Sleep(nWait);
            nSteps--;
            nRemaining -= nWait;
        }
        g_pAppManager->GetGuiManager()->ClosePanel(0x41);

        if (g_pStreamThread != 0) {
            OutputDebugStringA("My Resume\n");
            g_pStreamThread->Resume();
            Sleep(50);
            OutputDebugStringA("Post Resume\n");
        }
    }
}
