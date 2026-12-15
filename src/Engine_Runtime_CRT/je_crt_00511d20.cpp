// Function: je_crt_00511d20
// Address:  0x00511d20 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:45:30.967Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00511d20
/*
 * Notes:
 * CGuiOverlayController::DestroyActivePanel() (0x00511d20, 63 B) tears down, hides, and deletes the active polymorphic UI panel owned by an overlay/controller object in the Aurora engine runtime.
 * 
 * Parameters & Key Struct Offsets (`CGuiOverlayController`, `this` in ECX via `__thiscall`, 0 stack args):
 * - `+0x50` (`CGuiComponent* m_pActivePanel`): Pointer to the owned polymorphic component/panel instance.
 * - `CGuiComponent` virtual table slots invoked:
 *   - `+0x00` (slot 0): Virtual scalar deleting destructor (`~CGuiComponent()`), invoked with flag `1` via `delete`.
 *   - `+0x8c` (slot 35): `SetVisible(int bVisible, int nMode)` called with `(0, 3)`.
 *   - `+0x90` (slot 36): `ResetLayout(int nArg0, int nArg1, int nArg2, int nMode)` called with `(0, 0, 0, 3)`.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_pActivePanel != NULL`; if null, returns immediately.
 * 2. Calls `m_pActivePanel->ResetLayout(0, 0, 0, 3)` via vtable `+0x90`.
 * 3. Reloads `m_pActivePanel` from `[esi+0x50]` and calls `SetVisible(0, 3)` via vtable `+0x8c`.
 * 4. Reloads `m_pActivePanel`, invokes `delete m_pActivePanel` (which emits a null check and scalar deleting destructor call `push 1; call [eax]`), and sets `m_pActivePanel = NULL`.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 `/O2 /Oy` preserves `this` in `esi` across all three virtual calls and reloads `m_pActivePanel` after each virtual call since virtual methods may mutate member state.
 * - `delete` emits the standard null guard before calling vtable slot 0 with `1`, matching all 25 instructions with 0 stack delta.
 */

#include "je_common.h"

class CGuiComponent {
public:
    virtual ~CGuiComponent();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void SetVisible(int bVisible, int nMode);
    virtual void ResetLayout(int nArg0, int nArg1, int nArg2, int nMode);
};

class CGuiOverlayController {
public:
    uint8_t m_pad00[0x50];
    CGuiComponent* m_pActivePanel;

    void DestroyActivePanel();
};

void CGuiOverlayController::DestroyActivePanel() {
    if (m_pActivePanel != 0) {
        m_pActivePanel->ResetLayout(0, 0, 0, 3);
        m_pActivePanel->SetVisible(0, 3);
        delete m_pActivePanel;
        m_pActivePanel = 0;
    }
}
