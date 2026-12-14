// Function: je_game_006868d0
// Address:  0x006868d0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:23:35.832Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006868d0
/*
 * Notes:
 * State-entry animation trigger CGameObjectState::StartAnimationState() in BioWare_GameLogic.cpp at VA 0x006868D0 (39 bytes).
 * 
 * Role & Subsystem:
 * Handles entering a game-object or minigame state by delegating to the base-state initializer and immediately starting the `"start"` animation sequence on the associated polymorphic animation controller.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, __thiscall, 0 stack arguments): pointer to a CGameObjectState instance:
 *   - `+0x10` (CAnimController* m_pAnimController): pointer to a polymorphic animation controller whose virtual method PlayAnimation resides at vtable offset `+0x18` (slot 6).
 * 
 * Algorithm & Side Effects:
 * 1. Saves ESI and caches `this` from ECX in ESI so it survives the base-state call.
 * 2. Calls `CGameObjectState::InitializeBaseState()` (0x00685E20, `__thiscall` on `this`).
 * 3. Loads `m_pAnimController` from `[esi+0x10]` into ECX and its vtable pointer `[ecx]` into EAX.
 * 4. Pushes six arguments right-to-left for `PlayAnimation`: `nFlags = 0`, `fDuration = -1.0f` (0xBF800000), `nLoop = 0`, `fBlendTime = 0.0f`, `fSpeed = 1.0f` (0x3F800000), and `sAnimName = "start"` (0x006E2D88).
 * 5. Invokes `call DWORD PTR [eax+0x18]` (callee-cleaned `__thiscall`), restores ESI, and returns.
 * 
 * Edge Cases & Codegen Notes:
 * - Assumes `m_pAnimController` at `+0x10` is non-null after `InitializeBaseState()` completes; no null check is emitted.
 * - Compiled under MSVC .NET 2003 (/O2 /Oy), passing float literals 1.0f, 0.0f, and -1.0f as immediate 32-bit pushes directly onto the stack without x87 FPU instructions.
 */

#include "je_common.h"

class CAnimController {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void PlayAnimation(const char* sAnimName, float fSpeed, float fBlendTime, int nLoop, float fDuration, int nFlags);
};

class CGameObjectState {
public:
    unsigned char m_pad000[0x10];
    CAnimController* m_pAnimController;

    void InitializeBaseState();
    void StartAnimationState();
};

void CGameObjectState::StartAnimationState() {
    InitializeBaseState();
    m_pAnimController->PlayAnimation("start", 1.0f, 0.0f, 0, -1.0f, 0);
}
