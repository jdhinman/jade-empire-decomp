// Function: je_ui_0051f3f0
// Address:  0x0051f3f0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T04:59:53.523Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051f3f0
/*
 * Notes:
 * Forwards three embedded UI sub-component pointers from a GuiDialogLayout instance (header region at +0x114, scrollable content body region at +0x1D8, and footer button strip at +0x2B0) together with slotId into virtual slot 28 (vtable +0x70). Note that the layout pointer is offset-adjusted directly without a null guard, so callers must pass a valid allocated layout container when binding Jade Empire menu screens.
 */

#include "je_common.h"

struct GuiDialogLayout {
    uint8_t pad00[0x114];
    uint8_t headerSection[0xC4];
    uint8_t contentSection[0xD8];
    uint8_t footerSection[0x40];
};

struct GuiDialogBinder {
    virtual void vfn0();  virtual void vfn1();  virtual void vfn2();  virtual void vfn3();
    virtual void vfn4();  virtual void vfn5();  virtual void vfn6();  virtual void vfn7();
    virtual void vfn8();  virtual void vfn9();  virtual void vfn10(); virtual void vfn11();
    virtual void vfn12(); virtual void vfn13(); virtual void vfn14(); virtual void vfn15();
    virtual void vfn16(); virtual void vfn17(); virtual void vfn18(); virtual void vfn19();
    virtual void vfn20(); virtual void vfn21(); virtual void vfn22(); virtual void vfn23();
    virtual void vfn24(); virtual void vfn25(); virtual void vfn26(); virtual void vfn27();
    virtual int BindSections(int slotId, void* header, void* content, void* footer);

    int sub_0051f3f0(int slotId, GuiDialogLayout* layout);
};

int GuiDialogBinder::sub_0051f3f0(int slotId, GuiDialogLayout* layout) {
    return BindSections(slotId, layout->headerSection, layout->contentSection, layout->footerSection);
}
