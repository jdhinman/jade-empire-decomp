// Function: je_crt_00540c90
// Address:  0x00540c90 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:40:44.140Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00540c90
/*
 * Notes:
 * CUIPanelHandler::OnPanelEvent (0x00540c90, 19 B) guards a 2-argument UI panel event handler with a global application suspension check and tail-calls the implementation when active.
 * 
 * Subsystem & Role:
 * Part of the Aurora UI / application event dispatch layer. Prevents panel event processing at 0x0051c430 while `g_pGameApp->m_bSuspended` (`+0x38`) is non-zero.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): `CUIPanelHandler` instance preserved across the tail jump.
 * - `nEventId`, `nParam`: two 32-bit stack arguments forwarded via tail jump when active or cleaned via `ret 0x8` when suspended.
 * - `g_pGameApp + 0x38` (`m_bSuspended`): 32-bit flag blocking event dispatch when non-zero.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `g_pGameApp` and tests `[eax + 0x38] == 0`.
 * 2. If zero, tail-jumps directly to `HandlePanelEventImpl(nEventId, nParam)` (0x0051c430), which cleans the 8-byte argument frame.
 * 3. Otherwise returns immediately via `ret 0x8`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` applies sibling tail-call optimization (`jmp <rel>`), producing a 5-instruction, 19-byte wrapper with zero stack frame overhead.
 */

struct CGameApp {
    unsigned char m_pad00[0x38];
    int m_bSuspended;
};

extern CGameApp* g_pGameApp;

class CUIPanelHandler {
public:
    void HandlePanelEventImpl(int nEventId, int nParam);
    void OnPanelEvent(int nEventId, int nParam);
};

void CUIPanelHandler::OnPanelEvent(int nEventId, int nParam) {
    if (g_pGameApp->m_bSuspended == 0) {
        HandlePanelEventImpl(nEventId, nParam);
    }
}
