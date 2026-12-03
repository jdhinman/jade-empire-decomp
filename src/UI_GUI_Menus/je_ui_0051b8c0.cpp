// Function: je_ui_0051b8c0
// Address:  0x0051b8c0 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:46.707Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051b8c0
/*
 * Notes:
 * Purpose: Sets this UI control's 16-byte bounds rectangle at +0x4 from the passed rectangle pointer/reference, then constructs a local zero-origin rectangle (0, 0, w, h) using the input's +0x8 and +0xc fields and dispatches it to the child object's virtual method at vtable+0x4. Struct offsets on this (ECX): +0x04 is a 16-byte UIRect (four int32_t fields), and +0x60 is UIChild* m_child whose vtable slot 1 (+0x04) takes const UIRect* (__thiscall, ret 0x4). ABI/codegen rationale: __thiscall member function with one 4-byte stack argument and a 16-byte local stack frame (sub esp, 0x10). Using int32_t fields rather than floats causes MSVC 2003 /O2 to zero local.x and local.y via xor edx, edx plus register stores, matching all 30 target instructions. Edge cases: both rect and this->m_child (+0x60) are dereferenced unconditionally without null checks.
 */

#include "je_common.h"
struct UIRect { int32_t x, y, w, h; };
struct UIChild {
    virtual void V0();
    virtual void SetBounds(const UIRect* rect);
};
class UIControl {
public:
    uint8_t pad0[4];
    UIRect m_bounds;
    uint8_t pad1[0x60 - 0x14];
    UIChild* m_child;
    void je_ui_0051b8c0(const UIRect* rect);
};
void UIControl::je_ui_0051b8c0(const UIRect* rect) {
    m_bounds = *rect;
    UIRect local;
    local.x = 0;
    local.y = 0;
    local.w = rect->w;
    local.h = rect->h;
    m_child->SetBounds(&local);
}
