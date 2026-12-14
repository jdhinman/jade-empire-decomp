// Function: je_crt_00530950
// Address:  0x00530950 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:09:30.257Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00530950
/*
 * Notes:
 * CGameMenuPanel::OnMenuAction (0x00530950, 15 B) dispatches a menu action callback by forwarding the address of an embedded sub-state field to a member helper.
 * 
 * Subsystem & Role:
 * Part of the Aurora UI panel event dispatch layer (sibling to 0x00530cf0). Implements a 2-parameter `__thiscall` handler signature (`ret 0x8`) that ignores its event parameters and delegates directly to the internal state synchronization routine at 0x0052fb50.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): pointer to the owning UI panel instance.
 * - `nActionId` (`[esp+0x04]`), `nParam` (`[esp+0x08]`): unused callback parameters cleaned on return (`ret 0x8`).
 * - `this + 0x1748` (`m_nSubState`): embedded member field whose address is passed to `SyncSubState`.
 * 
 * Algorithm & Side Effects:
 * 1. Computes `lea eax, [ecx + 0x1748]` to obtain `&m_nSubState`.
 * 2. Pushes `eax` and invokes `SyncSubState(&m_nSubState)` via `__thiscall` (preserving `ecx` as `this`; callee cleans 4 bytes).
 * 3. Returns the callee's result in `eax` and cleans 8 bytes of caller arguments (`ret 0x8`).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits a minimal 4-instruction `__thiscall` trampoline with no stack frame and no register saves.
 */

class CGameMenuPanel {
public:
    unsigned char m_pad00[0x1748];
    int m_nSubState;

    int SyncSubState(int* pState);
    int OnMenuAction(int nActionId, int nParam);
};

int CGameMenuPanel::OnMenuAction(int nActionId, int nParam) {
    return SyncSubState(&m_nSubState);
}
