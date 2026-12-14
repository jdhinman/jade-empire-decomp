// Function: je_crt_005852a0
// Address:  0x005852a0 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:23:51.050Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005852a0
/*
 * Notes:
 * Subsystem & Role:
 * Options menu confirmation handler CPanelOptions::OnConfirmReset. Executes ApplyResetDefaults() (0x00585160) on this and then dismisses panel ID 7 via the global CAppManager's panel system at offset +0xB4 (0x005613A0).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelOptions* panel instance.
 * - pSender, nEvent: Unused UI event callback parameters (8 bytes cleaned via ret 0x8).
 * - g_pAppManager->m_pPanelSystem (+0xB4): CUIPanelSystem* receiving ClosePanel(7).
 * 
 * Algorithm & Side Effects:
 * 1. Invokes ApplyResetDefaults() on this.
 * 2. Loads g_pAppManager->m_pPanelSystem into ECX, pushes 7, calls ClosePanel(7), and returns via ret 0x8.
 * 
 * Compiler Codegen Notes:
 * Matches all 6 instructions of the MSVC 7.1 /O2 zero-frame callback cleanly.
 */

class CUIPanelSystem {
public:
    void ClosePanel(int nPanelId);
};

struct CAppManager {
    unsigned char m_pad00[0xb4];
    CUIPanelSystem* m_pPanelSystem;
};

extern CAppManager* g_pAppManager;

class CPanelOptions {
public:
    void ApplyResetDefaults();
    void OnConfirmReset(void* pSender, int nEvent);
};

void CPanelOptions::OnConfirmReset(void* pSender, int nEvent) {
    ApplyResetDefaults();
    g_pAppManager->m_pPanelSystem->ClosePanel(7);
}
