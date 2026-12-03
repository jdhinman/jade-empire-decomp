// Function: je_ui_0051f570
// Address:  0x0051f570 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T04:58:03.310Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051f570
/*
 * Notes:
 * Propagates an integer UI state or visibility transition code across a composite Jade Empire menu panel: applies the state to the parent panel via vtable +0x30, then forwards the exact same state code to two embedded 0x188-byte child sub-widgets at offsets +0xBC and +0x244 (vtable +0x0C). Modders subclassing composite menu screens should preserve both child updates when overriding panel-level enable, disable, or focus transitions.
 */

#include "je_common.h"

struct GuiSubWidget {
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void ApplyWidgetState(int stateFlags);
    uint8_t body[0x184];
};

struct GuiCompositePanel {
    virtual void vfn0();  virtual void vfn1();  virtual void vfn2();  virtual void vfn3();
    virtual void vfn4();  virtual void vfn5();  virtual void vfn6();  virtual void vfn7();
    virtual void vfn8();  virtual void vfn9();  virtual void vfn10(); virtual void vfn11();
    virtual void ApplyPanelState(int stateFlags);

    uint8_t pad04[0xB8];
    GuiSubWidget primaryWidget;
    GuiSubWidget secondaryWidget;

    void sub_0051f570(int stateFlags);
};

void GuiCompositePanel::sub_0051f570(int stateFlags) {
    ApplyPanelState(stateFlags);
    primaryWidget.ApplyWidgetState(stateFlags);
    secondaryWidget.ApplyWidgetState(stateFlags);
}
