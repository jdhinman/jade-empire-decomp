// Function: je_ui_0051f8b0
// Address:  0x0051f8b0 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:16:09.244Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051f8b0
/*
 * Notes:
 * CGuiCompositeWidget::SetGroupVisible (0x0051f8b0, 51 bytes, UI_GUI_Menus.cpp) propagates a 32-bit state/visibility parameter to the composite GUI widget itself and then to two consecutive embedded child widget sub-objects via virtual dispatch.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, __thiscall): Pointer to the `CGuiCompositeWidget` instance.
 *   - `+0x00`: Primary vtable pointer; virtual slot 12 (`vtable + 0x30`, `OnVisibilityChanged(int)`).
 *   - `+0xa4` (`m_firstChild`): First embedded `CGuiChildWidget` sub-object (size `0xc4` bytes, `+0xa4`..`+0x167`); virtual slot 3 (`vtable + 0x0c`, `SetVisible(int)`).
 *   - `+0x168` (`m_secondChild`): Second embedded `CGuiChildWidget` sub-object; virtual slot 3 (`vtable + 0x0c`, `SetVisible(int)`).
 * - `bVisible` ([esp+0x4]): Integer flag or state value forwarded unchanged to all three virtual calls.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `this->OnVisibilityChanged(bVisible)` through the primary vtable at offset `+0x30`.
 * 2. Calls `(&m_firstChild)->SetVisible(bVisible)` through the embedded sub-object vtable at `[this+0xa4]` offset `+0x0c`.
 * 3. Calls `(&m_secondChild)->SetVisible(bVisible)` through the embedded sub-object vtable at `[this+0x168]` offset `+0x0c`.
 * 
 * Edge Cases & Codegen:
 * Because `this` and both embedded sub-objects are invoked through vtables, pointer-style dispatch (`(&m_firstChild)->SetVisible(...)`) prevents MSVC 7.1 `/O2` from devirtualizing the embedded member calls, producing the exact `mov edx, [esi+0xa4]; lea ecx, [esi+0xa4]; push edi; call [edx+0xc]` and `mov eax, [esi+0x168]; lea ecx, [esi+0x168]; push edi; call [eax+0xc]` sequence across all 18 instructions and 51 bytes.
 */

#include "je_common.h"

class CGuiChildWidget {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void SetVisible(int bVisible);

    uint8_t m_pad04[0xc0];
};

class CGuiCompositeWidget {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void OnVisibilityChanged(int bVisible);

    uint8_t         m_pad04[0xa0];
    CGuiChildWidget m_firstChild;
    CGuiChildWidget m_secondChild;

    void SetGroupVisible(int bVisible);
};

void CGuiCompositeWidget::SetGroupVisible(int bVisible) {
    OnVisibilityChanged(bVisible);
    (&m_firstChild)->SetVisible(bVisible);
    (&m_secondChild)->SetVisible(bVisible);
}
