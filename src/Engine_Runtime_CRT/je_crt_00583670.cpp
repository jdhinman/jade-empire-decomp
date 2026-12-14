// Function: je_crt_00583670
// Address:  0x00583670 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:32:14.294Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00583670
/*
 * Notes:
 * Subsystem & Role:
 * Options menu cancel callback CPanelOptions::OnCancelButton. Dismisses modal panel ID 7 via g_pAppManager->m_pPanelSystem->ClosePanel(7) (0x005613A0) whenever the incoming event code is strictly positive.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelOptions* panel instance (unused).
 * - pSender ([esp+0x04]): void* unused UI event source.
 * - nEventType ([esp+0x08]): int event code; must be > 0 to close the panel.
 * - g_pAppManager->m_pPanelSystem (+0xB4): CUIPanelSystem* singleton.
 * 
 * Algorithm & Side Effects:
 * 1. Compares nEventType against 0 (jle returns early if <= 0).
 * 2. Calls g_pAppManager->m_pPanelSystem->ClosePanel(7) and returns via ret 0x8.
 * 
 * Compiler Codegen Notes:
 * Matches all 7 instructions of the MSVC 7.1 /O2 zero-frame guarded UI callback cleanly.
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
    void OnCancelButton(void* pSender, int nEventType);
};

void CPanelOptions::OnCancelButton(void* pSender, int nEventType) {
    if (nEventType > 0) {
        g_pAppManager->m_pPanelSystem->ClosePanel(7);
    }
}
