// Function: je_crt_0054fa30
// Address:  0x0054fa30 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:42.561Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054fa30
/*
 * Notes:
 * Subsystem & Role:
 * Overlay UI panel visibility guard CPanelOverlay::SetVisible. Suppresses visibility updates whenever either of two global CAppManager state flags (+0x3C or +0x48, e.g., cutscene or pause state) is non-zero; otherwise tail-calls CUIDialogBase::SetVisible (0x0051C9C0).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelOverlay* panel instance.
 * - bVisible ([esp+0x04]): int visibility flag forwarded via sibling tail call.
 * - g_pAppManager (0x0076C924): CAppManager* with int flags at +0x3C and +0x48.
 * 
 * Algorithm & Side Effects:
 * 1. Loads g_pAppManager into EAX and checks both [eax+0x3C] == 0 and [eax+0x48] == 0.
 * 2. If either flag is non-zero, returns early without changing visibility (ret 0x4).
 * 3. Otherwise tail-calls CUIDialogBase::SetVisible(bVisible).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 applies sibling tail-call optimization (jmp 0x0051C9C0), matching all 7 instructions cleanly with zero stack delta.
 */

struct CAppManager {
    unsigned char m_pad00[0x3c];
    int m_bInCutscene;
    unsigned char m_pad40[0x8];
    int m_bPaused;
};

extern CAppManager* g_pAppManager;

class CUIDialogBase {
public:
    void SetVisible(int bVisible);
};

class CPanelOverlay : public CUIDialogBase {
public:
    void SetVisible(int bVisible);
};

void CPanelOverlay::SetVisible(int bVisible) {
    if (g_pAppManager->m_bInCutscene == 0 && g_pAppManager->m_bPaused == 0) {
        CUIDialogBase::SetVisible(bVisible);
    }
}
