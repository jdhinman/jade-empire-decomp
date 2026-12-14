// Function: je_game_0068a2c0
// Address:  0x0068a2c0 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:24:21.386Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068a2c0
/*
 * Notes:
 * CMiniGameObject::ActivateAndRefresh enables the active flag on the embedded sub-component at offset +0xF4 and tail-calls RefreshObjectState on the parent object.
 * 
 * Subsystem & Parameters:
 * - Part of the minigame object subsystem (CMiniGameObject, __thiscall, takes no explicit arguments, returns void).
 * 
 * Key Struct Layout & Call Targets:
 * - +0xF4: embedded CSubComponent m_SubComponent; invokes CSubComponent::SetActiveFlag(1) (0x676460, __thiscall, callee-cleans 4 bytes).
 * - Tail-calls CMiniGameObject::RefreshObjectState() (0x685B90, __thiscall, 0 stack args).
 * 
 * Algorithm & Side Effects:
 * - Preserves esi, saves this in esi, pushes 1, computes &m_SubComponent via lea ecx, [esi+0xF4], calls SetActiveFlag(1), restores this into ecx and pops esi, and jumps directly to RefreshObjectState().
 * 
 * Compiler Codegen Notes:
 * - Because both ActivateAndRefresh and RefreshObjectState are zero-argument __thiscall methods, MSVC 7.1 (/O2) applies sibling tail-call optimization (pop esi; jmp 0x685B90), matching all 8 instructions identically.
 */

class CSubComponent {
public:
    void SetActiveFlag(int bActive);
};

class CMiniGameObject {
public:
    unsigned char m_pad00[0xF4];
    CSubComponent m_SubComponent;

    void RefreshObjectState();
    void ActivateAndRefresh();
};

void CMiniGameObject::ActivateAndRefresh()
{
    m_SubComponent.SetActiveFlag(1);
    RefreshObjectState();
}
