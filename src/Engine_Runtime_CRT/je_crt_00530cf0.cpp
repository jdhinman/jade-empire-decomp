// Function: je_crt_00530cf0
// Address:  0x00530cf0 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:09:31.221Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00530cf0
/*
 * Notes:
 * CGameMenuPanel::OnDetailAction (0x00530cf0, 15 B) dispatches a menu detail callback by forwarding the address of an embedded detail-state field to a member helper.
 * 
 * Subsystem & Role:
 * Part of the Aurora UI panel event dispatch layer (direct twin of 0x00530950). Implements a 2-parameter `__thiscall` handler (`ret 0x8`) that ignores its callback arguments and delegates directly to the internal synchronization helper at 0x005303d0.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): pointer to the owning UI panel instance.
 * - `nActionId` (`[esp+0x04]`), `nParam` (`[esp+0x08]`): unused callback parameters cleaned by `ret 0x8`.
 * - `this + 0xe3f0` (`m_nDetailState`): embedded member field whose address is passed to `SyncDetailState`.
 * 
 * Algorithm & Side Effects:
 * 1. Computes `lea eax, [ecx + 0xe3f0]` to obtain `&m_nDetailState`.
 * 2. Pushes `eax` and calls `SyncDetailState(&m_nDetailState)` via `__thiscall` (preserving `ecx`; callee cleans 4 bytes).
 * 3. Propagates `eax` to the caller and cleans 8 bytes of arguments (`ret 0x8`).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` produces an exact 4-instruction `__thiscall` forwarding thunk identical in shape to 0x00530950.
 */

class CGameMenuPanel {
public:
    unsigned char m_pad00[0xe3f0];
    int m_nDetailState;

    int SyncDetailState(int* pState);
    int OnDetailAction(int nActionId, int nParam);
};

int CGameMenuPanel::OnDetailAction(int nActionId, int nParam) {
    return SyncDetailState(&m_nDetailState);
}
