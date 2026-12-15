// Function: je_ui_0051f740
// Address:  0x0051f740 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:09:50.692Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051f740
/*
 * Notes:
 * CGuiControl::SetExtent (VA 0x0051f740, 15 bytes, UI_GUI_Menus.cpp) is a virtual __thiscall forwarding method occupying vtable slot 1 (offset +0x04) of the GUI control vtable rooted at 0x006f7360. It provides the single-argument convenience overload for updating a control's 16-byte bounding rectangle (`CGuiExtent`: left, top, width, height) without forcing a full layout rebuild.
 * 
 * Parameters & Virtual Dispatch:
 * - Implicit `this` pointer in ECX (`CGuiControl*`), preserved and passed directly to the virtual callee.
 * - `const CGuiExtent& extent` (`[esp+0x4]`): pointer/reference to the 16-byte extent rectangle (`4 x int32`).
 * - Dispatches through the object's vtable (`[ecx]`) to slot 27 (`[eax+0x6c]`), which in vtable 0x006f7360 resolves to the immediately following method at VA 0x0051f750 (`SetExtentWithFlag`), copying the 16-byte extent into `[this+0x04..0x10]` and updating the embedded sub-component at `[this+0xA4]`.
 * 
 * Algorithm & Codegen:
 * Loads `extent` into EDX and the vtable pointer into EAX, pushes `0` (`bForceUpdate = false`) followed by `extent`, performs an indirect virtual call to `[eax+0x6c]`, and cleans its own 4-byte stack argument with `ret 0x4`. Because the virtual callee cleans 8 bytes (`ret 0x8`), MSVC 7.1 emits a normal indirect call rather than a tail jump, with zero stack frame overhead.
 */

#include "je_common.h"

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiControl {
public:
    virtual ~CGuiControl();
    virtual void SetExtent(const CGuiExtent& extent);
    virtual void OnReservedSlot02();
    virtual void OnReservedSlot03();
    virtual void OnReservedSlot04();
    virtual void OnReservedSlot05();
    virtual void OnReservedSlot06();
    virtual void OnReservedSlot07();
    virtual void OnReservedSlot08();
    virtual void OnReservedSlot09();
    virtual void OnReservedSlot10();
    virtual void OnReservedSlot11();
    virtual void OnReservedSlot12();
    virtual void OnReservedSlot13();
    virtual void OnReservedSlot14();
    virtual void OnReservedSlot15();
    virtual void OnReservedSlot16();
    virtual void OnReservedSlot17();
    virtual void OnReservedSlot18();
    virtual void OnReservedSlot19();
    virtual void OnReservedSlot20();
    virtual void OnReservedSlot21();
    virtual void OnReservedSlot22();
    virtual void OnReservedSlot23();
    virtual void OnReservedSlot24();
    virtual void OnReservedSlot25();
    virtual void OnReservedSlot26();
    virtual void SetExtentWithFlag(const CGuiExtent& extent, int bForceUpdate);
};

void CGuiControl::SetExtent(const CGuiExtent& extent) {
    SetExtentWithFlag(extent, 0);
}
