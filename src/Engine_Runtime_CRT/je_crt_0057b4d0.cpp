// Function: je_crt_0057b4d0
// Address:  0x0057b4d0 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:18:04.492Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057b4d0
/*
 * Notes:
 * CGuiDeferredPanel::UpdatePanel is a per-frame GUI panel update method in Engine_Runtime_CRT.cpp that runs base panel updates, inspects the active player's pending state, and triggers a deferred panel action once a static frame countdown reaches zero.
 * 
 * Calling convention and layout: __thiscall member function taking `this` (CGuiDeferredPanel*) in ECX with no stack parameters and void return. It reads the global application manager pointer `g_pAppManager` (0x76C924), fetches `m_pClientExoApp` at +0xA0, and calls `GetActivePlayer()` (0x424700). On the returned `CPlayerCharacter*`, it inspects `unsigned int m_nPendingCount` at +0x83C and `int m_bSuppressAction` at +0x1230. A static 32-bit signed countdown variable `s_nDelayCountdown` resides in `.data` at 0x75B8E8, initialized to 4.
 * 
 * Algorithm and invariants: Invokes `CGuiPanelBase::Update()` (0x51C390) on `this`. Next retrieves the active player; if non-NULL, `m_nPendingCount > 0`, and `m_bSuppressAction == 0`, it decrements `s_nDelayCountdown`. If the decremented counter is `<= 0`, it invokes `this->TriggerDeferredAction()` (0x57B330). Notice the countdown is not reset inside this method; either the callee resets it or the action fires every subsequent eligible frame once elapsed.
 * 
 * Codegen details: Compiled under MSVC 7.1 /O2 /G7 (Pentium 4 tuning). `this` is preserved in ESI across the base update and player query. The unsigned `> 0` check emits `cmp [eax+0x83c], 0; jbe`, and under `/G7` the pre-decrement emits `sub eax, 1; test eax, eax; mov ds:..., eax; jg` instead of `dec`. The final void member call is tail-call optimized (`mov ecx, esi; pop esi; jmp TriggerDeferredAction`).
 */

struct CPlayerCharacter {
    unsigned char m_pad0000[0x83c];
    unsigned int m_nPendingCount;
    unsigned char m_pad0840[0x1230 - 0x840];
    int m_bSuppressAction;
};

class CClientExoAppInternal {
public:
    CPlayerCharacter* GetActivePlayer();
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CClientExoAppInternal* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CGuiPanelBase {
public:
    void Update();
};

class CGuiDeferredPanel : public CGuiPanelBase {
public:
    void TriggerDeferredAction();
    void UpdatePanel();
};

void CGuiDeferredPanel::UpdatePanel() {
    CGuiPanelBase::Update();
    CPlayerCharacter* pPlayer = g_pAppManager->m_pClientExoApp->GetActivePlayer();
    if (pPlayer != 0 && pPlayer->m_nPendingCount > 0 && pPlayer->m_bSuppressAction == 0) {
        static int s_nDelayCountdown = 4;
        if (--s_nDelayCountdown <= 0) {
            TriggerDeferredAction();
        }
    }
}
