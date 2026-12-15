// Function: je_game_004091f0
// Address:  0x004091f0 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:09:20.756Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004091f0
/*
 * Notes:
 * CGameWidget::SetTargetFlag() (BioWare_GameLogic.cpp, __thiscall, 16 bytes) sets bitmask `0x20` on the target object referenced by `m_pTarget` at offset `+0xb4` by invoking `CGameFlagTarget::ModifyFlags(0, 0x20)`.
 * 
 * Parameters & Layout:
 * - `this` (`CGameWidget*`, passed in `ecx`): holds a pointer `CGameFlagTarget* m_pTarget` at byte offset `+0xb4` (assumed non-NULL by caller).
 * - Callee `CGameFlagTarget::ModifyFlags(int bClear, unsigned int nFlagMask)` (at 0x005600d0): when `bClear == 0`, performs `m_nFlags |= nFlagMask` on the 32-bit flag field at `m_pTarget + 0x94`; when `bClear != 0`, clears `nFlagMask`.
 * 
 * Behavior & Side Effects:
 * Dereferences `this->m_pTarget` without a null check and sets bit 5 (`0x20`) in `m_pTarget->m_nFlags` (plus any side effects performed after flag mutation inside `ModifyFlags`).
 * 
 * Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, because the callee takes 2 stack arguments (`ret 0x8`) while the caller takes 0 (`ret`), sibling tail-call elimination is not applicable; the compiler reloads `ecx` from `[ecx+0xb4]`, pushes `0x20` and `0x0`, calls `ModifyFlags`, and immediately returns.
 */

class CGameFlagTarget {
public:
    void ModifyFlags(int bClear, unsigned int nFlagMask);
};

class CGameWidget {
public:
    unsigned char m_pad00[0xb4];
    CGameFlagTarget* m_pTarget;

    void SetTargetFlag();
};

void CGameWidget::SetTargetFlag() {
    m_pTarget->ModifyFlags(0, 0x20);
}
