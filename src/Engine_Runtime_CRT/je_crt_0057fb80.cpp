// Function: je_crt_0057fb80
// Address:  0x0057fb80 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:52:52.511Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057fb80
/*
 * Notes:
 * Role & Subsystem:
 * CGuiScriptPanel::OnPanelEvent is a UI event handler in the Aurora Engine menu subsystem (Engine_Runtime_CRT / GUI panels) that reacts to confirmation input events by playing a standard menu audio cue and executing an optional associated NWScript callback on the primary player object.
 * 
 * Parameters & Key Struct Layout:
 * - this (CGuiScriptPanel*, ecx): GUI panel object storing CExoString m_sConfirmScript at +0x1418 (12 bytes).
 * - pSender (void*): Originating UI control pointer (unused in this handler).
 * - pEvent (void*): Event identifier or event token pointer; accepted when equal to (void*)1 or &g_ConfirmEventToken.
 * - Global g_pAppManager (CAppManager*): Provides CVirtualMachine* (+0x9c), CClientExoApp* (+0xa0), and CAudioManager* (+0xb4).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately unless pEvent equals (void*)1 or the confirm event token address.
 * 2. Plays GUI sound ID 67 (0x43) via g_pAppManager->m_pAudioManager->PlayGuiSound(67).
 * 3. Checks m_sConfirmScript.GetLength() > 0.
 * 4. When non-empty, retrieves the primary player character from CClientExoApp::GetPrimaryPlayer(), reads its object ID at +0x08, and invokes CVirtualMachine::RunScript(&m_sConfirmScript, pPlayer->m_nObjectId, 1).
 * 
 * Compiler Codegen Details:
 * Caching CClientExoApp* and CVirtualMachine* from g_pAppManager before calling GetPrimaryPlayer() keeps CVirtualMachine* in esi across the call, producing an exact 30/30 instruction match under MSVC 7.1 (/O2) with stack_delta == 0.
 */

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nAllocTag;

    int GetLength();
};

class CAudioManager {
public:
    void PlayGuiSound(int nSoundId);
};

class CPlayerCharacter {
public:
    int m_nPad0[2];
    unsigned long m_nObjectId;
};

class CClientExoApp {
public:
    CPlayerCharacter* GetPrimaryPlayer();
};

class CVirtualMachine {
public:
    void RunScript(CExoString* psScript, unsigned long nObjectId, int bValid);
};

class CAppManager {
public:
    int m_nPad0[39];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientApp;
    int m_nPadA4[4];
    CAudioManager* m_pAudioManager;
};

extern CAppManager* g_pAppManager;
extern int g_ConfirmEventToken;

class CGuiScriptPanel {
public:
    int m_nPad0[1286];
    CExoString m_sConfirmScript;

    void OnPanelEvent(void* pSender, void* pEvent);
};

void CGuiScriptPanel::OnPanelEvent(void* pSender, void* pEvent) {
    if (pEvent == (void*)1 || pEvent == (void*)&g_ConfirmEventToken) {
        g_pAppManager->m_pAudioManager->PlayGuiSound(67);
        if (m_sConfirmScript.GetLength() > 0) {
            CClientExoApp* pClient = g_pAppManager->m_pClientApp;
            CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
            CPlayerCharacter* pPlayer = pClient->GetPrimaryPlayer();
            pVM->RunScript(&m_sConfirmScript, pPlayer->m_nObjectId, 1);
        }
    }
}
