// Function: je_crt_0055ec80
// Address:  0x0055ec80 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:08:06.900Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055ec80
/*
 * Notes:
 * CGuiPanelDerived::OnPanelUpdate forwards a single-argument update to its base panel handler only when the screen root's input-lock flag is clear.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`CGuiPanelDerived*`, passed in ECX): derived GUI panel object holding a polymorphic screen-provider pointer at offset `0x28`.
 * - `this + 0x28` (`CGuiScreenProvider* m_pScreenProvider`): provider whose vtable slot 0 (`+0x00`) is `virtual CGuiScreenRoot* GetScreenRoot()`.
 * - `CGuiScreenRoot + 0x8C` (`CGuiInputLockState* m_pInputLock`): pointer to the active input-lock state block.
 * - `CGuiInputLockState + 0x60` (`int m_bLocked`): nonzero when input/updates are locked.
 * - `nParam` (`uint32_t`, `[esp + 0x04]` at entry): 32-bit update parameter forwarded to `CGuiPanelBase::HandlePanelUpdate` (`0x0051c9c0`).
 * 
 * Algorithm and side effects:
 * 1. Saves `esi` and copies `this` into `esi`.
 * 2. Loads `m_pScreenProvider` from `[esi + 0x28]` into `ecx` and invokes virtual slot 0 (`GetScreenRoot()`).
 * 3. Follows `[eax + 0x8C]` to `m_pInputLock` and checks `[ecx + 0x60] == 0`.
 * 4. If nonzero, skips directly to restoring `esi` and returning (`ret 0x4`).
 * 5. Otherwise reads `nParam` from `[esp + 0x08]`, pushes it onto the stack, restores `ecx = esi`, and calls `CGuiPanelBase::HandlePanelUpdate(nParam)` (`0x0051c9c0`).
 * 6. Restores `esi` and cleans 4 stack bytes (`ret 0x4`).
 * 
 * Edge cases and invariants:
 * - Assumes `m_pScreenProvider`, `GetScreenRoot()`, and `m_pInputLock` are all non-null when invoked.
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2` saves `this` in `esi` across the virtual call, does not tail-call `HandlePanelUpdate` because `esi` must be popped afterward, and emits `mov edx, [esp+0x8]; push edx; mov ecx, esi; call <rel>; pop esi; ret 0x4` (38 bytes, 14 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

struct CGuiInputLockState {
    uint8_t m_pad000[0x60];
    int m_bLocked;
};

struct CGuiScreenRoot {
    uint8_t m_pad000[0x8C];
    CGuiInputLockState* m_pInputLock;
};

class CGuiScreenProvider {
public:
    virtual CGuiScreenRoot* GetScreenRoot();
};

class CGuiPanelBase {
public:
    void HandlePanelUpdate(uint32_t nParam);
};

class CGuiPanelDerived : public CGuiPanelBase {
public:
    uint8_t m_pad000[0x28];
    CGuiScreenProvider* m_pScreenProvider;

    void OnPanelUpdate(uint32_t nParam);
};

void CGuiPanelDerived::OnPanelUpdate(uint32_t nParam) {
    if (m_pScreenProvider->GetScreenRoot()->m_pInputLock->m_bLocked == 0) {
        HandlePanelUpdate(nParam);
    }
}
