// Function: je_render_005ff9d0
// Address:  0x005ff9d0 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:43:06.435Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff9d0
/*
 * Notes:
 * Subsystem & Role:
 * CAuroraFadeController::CancelFade() is a state-transition method in the Aurora D3D9 renderer subsystem (Aurora_Renderer_D3D9.cpp). It aborts or finalizes an active fade transition (states 1 and 2) by moving the controller into state 3 (completed/settled) and resetting the current alpha and elapsed timer when cancelling from state 2.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (this pointer in ECX, 0 stack arguments, plain ret, void return).
 * - CAuroraFadeController layout:
 *   - +0x20: float m_fAlpha (IEEE-754 single-precision float; reset to 1.0f / 0x3f800000 on case 2).
 *   - +0x30: int m_nFadeState (discrete fade state enum; transitions from 1 or 2 to 3).
 *   - +0x34: float m_fElapsedTime (reset to 0.0f / 0x00000000 on case 2).
 * 
 * Algorithm & Side Effects:
 * Dispatches on this->m_nFadeState:
 * - State 1: transitions m_nFadeState directly to 3 without modifying m_fAlpha or m_fElapsedTime.
 * - State 2: sets m_fAlpha = 1.0f, sets m_fElapsedTime = 0.0f, and transitions m_nFadeState to 3.
 * - All other states (0, 3, etc.): no-op; leaves all fields untouched.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) lowers the two-case switch into a subtraction chain on EAX (sub eax, 1; je -> state-3 store; sub eax, 1; jne -> ret), using immediate 32-bit integer stores (mov dword ptr [ecx+0x20], 0x3f800000 and mov dword ptr [ecx+0x34], 0) for the float constants 1.0f and 0.0f without touching the x87 FPU.
 */

class CAuroraFadeController {
public:
    void CancelFade();

    unsigned char m_pad00[0x20];
    float m_fAlpha;
    unsigned char m_pad24[0x0c];
    int m_nFadeState;
    float m_fElapsedTime;
};

void CAuroraFadeController::CancelFade() {
    switch (m_nFadeState) {
        case 2:
            m_fAlpha = 1.0f;
            m_fElapsedTime = 0.0f;
            // fall through
        case 1:
            m_nFadeState = 3;
            break;
    }
}
