// Function: je_game_0068c920
// Address:  0x0068c920 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:24:22.265Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068c920
/*
 * Notes:
 * Derived GUI panel constructor (`CGuiSubPanel::CGuiSubPanel`) in `BioWare_GameLogic.cpp` (VA 0x0068c920, 39 bytes) that constructs a polymorphic UI sub-panel on top of `CGuiPanelBase` and an inlined intermediate base class `CGuiDialogBase`.
 * 
 * Calling convention & layout: Standard `__thiscall` constructor (`this` in `ECX`, returning `this` in `EAX`) with zero stack arguments (`ret`). The object begins with its polymorphic vtable pointer at `+0x0`, has a boolean visibility/active flag `m_bPanelVisible` at `+0xdc` inside `CGuiPanelBase`, and adds two 32-bit state fields (`m_nSelectedIndex` at `+0x150` and `m_nActiveState` at `+0x154`) in `CGuiDialogBase` (total size at least `0x158` bytes).
 * 
 * Algorithm & side effects: Saves `this` in `ESI` and invokes the out-of-line root base constructor `CGuiPanelBase::CGuiPanelBase()` (VA 0x0068a1d0). Next, the inlined intermediate base constructor zeroes `m_nSelectedIndex` (`[esi+0x150]`) and `m_nActiveState` (`[esi+0x154]`) using a shared `xor eax, eax`, and sets `m_bPanelVisible` (`BYTE PTR [esi+0xdc]`) to `1`. Finally, installs the derived class vtable (VA 0x00714510) at `[esi+0x0]`, restores `ESI`, and returns `this` in `EAX`.
 * 
 * Edge cases & invariants: Performs no heap allocations or throwing operations after the base constructor returns, so no local SEH frame is emitted. All base-class fields outside `+0xdc`, `+0x150`, and `+0x154` retain the defaults set by `0x0068a1d0`.
 * 
 * Compiler codegen: Under MSVC 7.1 (`/O2 /Ob2 /Oy`), inlining the intermediate base constructor places the field initializations (`+0x150`, `+0x154`, `+0xdc`) strictly before `mov DWORD PTR [esi], <vtable>`, and shares `xor eax, eax` across both 32-bit zero stores.
 */

#include "je_common.h"

class CGuiPanelBase {
public:
    uint8_t m_aPad004[0xd8];
    uint8_t m_bPanelVisible;
    uint8_t m_aPad0DD[0x73];

    CGuiPanelBase();
    virtual ~CGuiPanelBase();
};

class CGuiDialogBase : public CGuiPanelBase {
public:
    uint32_t m_nSelectedIndex;
    uint32_t m_nActiveState;

    CGuiDialogBase() : CGuiPanelBase() {
        m_nSelectedIndex = 0;
        m_nActiveState = 0;
        m_bPanelVisible = 1;
    }
};

class CGuiSubPanel : public CGuiDialogBase {
public:
    CGuiSubPanel();
    virtual ~CGuiSubPanel();
};

CGuiSubPanel::CGuiSubPanel()
    : CGuiDialogBase() {
}
