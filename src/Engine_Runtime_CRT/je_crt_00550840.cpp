// Function: je_crt_00550840
// Address:  0x00550840 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:52:10.337Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00550840
/*
 * Notes:
 * Subsystem & Role:
 * State-dependent timer/duration reset callback in Engine_Runtime_CRT.cpp. Inspects the controller's current state enum at offset `+0xd4` and updates the floating-point timer/duration field at offset `+0x2cc` to `3.0f` for state `1` or `5.0f` for state `9`, leaving it unchanged for all other states.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): Pointer to the `CTimerStateController` instance.
 *   - Offset `+0xd4` (`int m_nCurrentState`): Current state enum value.
 *   - Offset `+0x2cc` (`float m_fStateDuration`): State timer/duration value in seconds.
 * - `nEventType` (`[esp+0x4]`, `int`): Unused callback parameter.
 * - `nEventParam` (`[esp+0x8]`, `int`): Unused callback parameter.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_nCurrentState` (`[ecx+0xd4]`).
 * 2. Switches on `m_nCurrentState`:
 *    - `case 1`: sets `m_fStateDuration = 3.0f` (`0x40400000`).
 *    - `case 9`: sets `m_fStateDuration = 5.0f` (`0x40a00000`).
 *    - Any other state: no-op.
 * 3. Returns cleanly with `ret 0x8`.
 * 
 * Edge Cases & Codegen Details:
 * - MSVC 7.1 (/O2) lowers the two-case `switch` into a `sub eax, 1; je` / `sub eax, 8; jne` chain, placing the `case 9` store (`0x40a00000`) inline before its `ret 8` and the `case 1` store (`0x40400000`) at the branch target falling through to the final `ret 8`.
 */

class CTimerStateController {
public:
    unsigned char m_pad00[0xd4];
    int m_nCurrentState;
    unsigned char m_padD8[0x1f4];
    float m_fStateDuration;

    void OnStateEvent(int nEventType, int nEventParam);
};

void CTimerStateController::OnStateEvent(int nEventType, int nEventParam) {
    switch (m_nCurrentState) {
    case 1:
        m_fStateDuration = 3.0f;
        break;
    case 9:
        m_fStateDuration = 5.0f;
        break;
    }
}
