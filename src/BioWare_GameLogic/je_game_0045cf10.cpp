// Function: je_game_0045cf10
// Address:  0x0045cf10 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:44:39.346Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045cf10
/*
 * Notes:
 * CGuiPanelHost::ForwardEvent (0x0045cf10, 19 bytes) forwards the first integer event argument to the child CGuiSubPanel pointer stored at offset +0x90, ignoring the two trailing parameters.
 * 
 * Parameters & Key Fields:
 * - this (CGuiPanelHost*): Host GUI panel holding CGuiSubPanel* m_pSubPanel at offset +0x90.
 * - nEventId (int), nUnused1 (int), nUnused2 (int): Three stack arguments (cleaned via ret 0xc); only nEventId is forwarded to CGuiSubPanel::OnEvent (0x004583c0).
 * 
 * Algorithm & Side Effects:
 * 1. Loads nEventId from [esp+0x4], loads m_pSubPanel from [ecx+0x90], pushes nEventId, calls OnEvent (0x004583c0), and returns its result in eax.
 * 
 * Compiler & Codegen Notes:
 * - 5-instruction forwarding wrapper with zero local stack frame and no callee-saved registers; cannot tail-call because the callee cleans 4 bytes while the caller cleans 12 bytes (ret 0xc).
 */

#include "je_common.h"

class CGuiSubPanel {
public:
    int OnEvent(int nEventId);
};

class CGuiPanelHost {
public:
    unsigned char m_pad00[0x90];
    CGuiSubPanel* m_pSubPanel;

    int ForwardEvent(int nEventId, int nUnused1, int nUnused2);
};

int CGuiPanelHost::ForwardEvent(int nEventId, int nUnused1, int nUnused2) {
    return m_pSubPanel->OnEvent(nEventId);
}
