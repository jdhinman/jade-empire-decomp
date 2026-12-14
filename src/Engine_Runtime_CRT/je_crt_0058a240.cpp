// Function: je_crt_0058a240
// Address:  0x0058a240 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:58:07.194Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058a240
/*
 * Notes:
 * Derived controller action dispatch override (CGameController::DispatchResetAction) in the BioWare Aurora Engine runtime subsystem (Engine_Runtime_CRT). Checks a pending-reset flag before delegating to the base ProcessAction handler (0x0051c9c0).
 * 
 * Parameters & Layout:
 * Uses __thiscall (this in ECX, 1 stack argument nParam cleaned via ret 0x4, void return):
 * - 0x1a68: int32_t m_bPendingReset - boolean/integer latch indicating that overlay/render state must be flushed before processing the next action.
 * Callees:
 * - 0x00589f90: ResetOverlayState() (__thiscall on this, reusing ECX without reload).
 * - 0x005d4a60: FlushRenderQueue() (zero-argument render subsystem helper).
 * - 0x0051c9c0: CGameController::ProcessAction(int nParam) (base controller dispatch handler).
 * 
 * Algorithm & Side Effects:
 * Tests m_bPendingReset != 0. When set, clears m_bPendingReset to 0 first (preventing re-entrant reset loops if ResetOverlayState or FlushRenderQueue triggers nested callbacks), invokes ResetOverlayState() and FlushRenderQueue(), and then unconditionally forwards nParam to ProcessAction(nParam).
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy, ESI preserves this across all three calls. Because ECX is unmodified prior to the first callee (0x00589f90), no mov ecx, esi is emitted before it; ECX is only reloaded from ESI after the two reset calls before invoking ProcessAction.
 */

extern "C" void FlushRenderQueue();

class CGameController {
public:
    uint8_t m_pad00[0x1a68];
    int32_t m_bPendingReset; // 0x1a68

    void ResetOverlayState();
    void ProcessAction(int nParam);
    void DispatchResetAction(int nParam);
};

void CGameController::DispatchResetAction(int nParam) {
    if (m_bPendingReset != 0) {
        m_bPendingReset = 0;
        ResetOverlayState();
        FlushRenderQueue();
    }
    ProcessAction(nParam);
}
