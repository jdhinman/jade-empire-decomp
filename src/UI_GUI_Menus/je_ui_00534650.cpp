// Function: je_ui_00534650
// Address:  0x00534650 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:43:09.916Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534650
/*
 * Notes:
 * Role & Subsystem:
 * Composite GUI control state propagator (CGuiCompositeControl::ApplyCompositeState) in the BioWare Aurora GUI menu subsystem (UI_GUI_Menus.cpp). Applies a display state parameter to the base control class and then propagates the same state to an embedded polymorphic sub-widget located at offset +0x514.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the owning CGuiCompositeControl instance (derived from CGuiBaseControl).
 *   - Offset +0x514 (m_subWidget): Embedded polymorphic CGuiSubWidget whose vtable pointer is at [this + 0x514] and whose virtual slot 3 (vtable offset +0x0c) implements ApplyDisplayState(int).
 * - nState ([esp+0x4]): Integer state/visibility/alpha parameter forwarded to both base and child widgets.
 * 
 * Algorithm & Side Effects:
 * Invokes CGuiBaseControl::ApplyDisplayState(nState) (0x5258b0) on this, then loads the vtable pointer of the embedded m_subWidget at [this + 0x514] and dispatches virtual slot +0x0c with nState on &m_subWidget.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) saves ESI (this) and EDI (nState), pushes EDI and calls 0x5258b0, then loads the embedded sub-object vtable from [esi+0x514], computes lea ecx,[esi+0x514], pushes EDI, calls DWORD PTR [eax+0xc], restores EDI/ESI, and returns via ret 0x4.
 */

class CGuiSubWidget {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void VSlot2();
    virtual void ApplyDisplayState(int nState);
};

class CGuiBaseControl {
public:
    unsigned char m_pad00[0x514];

    void ApplyDisplayState(int nState);
};

class CGuiCompositeControl : public CGuiBaseControl {
public:
    CGuiSubWidget m_subWidget;

    void ApplyCompositeState(int nState);
};

void CGuiCompositeControl::ApplyCompositeState(int nState) {
    CGuiBaseControl::ApplyDisplayState(nState);
    m_subWidget.ApplyDisplayState(nState);
}
