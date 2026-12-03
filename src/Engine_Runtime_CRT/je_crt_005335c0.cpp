// Function: je_crt_005335c0
// Address:  0x005335c0 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:36:15.634Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005335c0
/*
 * Notes:
 * Purpose: Centers a UI element within a 640x480 (0x280 x 0x1E0) base coordinate space by copying its current rectangle to a temporary stack UIRect, recalculating x = (640 - w) / 2 and y = (480 - h) / 2, and passing the result to virtual slot 1 (e.g., SetRect(const UIRect&)). Struct layout: this+0x00 holds the vptr (slot 1 at [vptr+0x04] takes a 4-byte const UIRect& argument via __thiscall), and this+0x04 holds a 16-byte UIRect with int32_t fields x (+0x04), y (+0x08), w (+0x0C), and h (+0x10). ABI/codegen rationale: Compiled as a __thiscall member function (this in ECX, 0 stack args, ret). Copy-initializing `UIRect rect = m_rect` causes MSVC 13.10 (/O2) to emit the 4-dword copy from [ecx+0x04] (keeping h in ESI and deferring its stack store past `push edx`) and signed division by 2 emits `cdq; sub eax, edx; sar eax, 1`. Edge cases: Width > 640 or height > 480 yields negative coordinates truncated toward zero; `this->m_rect` is only mutated if virtual slot 1 commits the new rectangle.
 */

#include "je_common.h"

struct UIRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

class CWindow {
public:
    UIRect m_rect;
    virtual void VFunc0() {}
    virtual void VFunc1(const UIRect& rect) {}
    void sub_005335c0();
};

void CWindow::sub_005335c0() {
    UIRect rect = m_rect;
    rect.x = (640 - rect.w) / 2;
    rect.y = (480 - rect.h) / 2;
    VFunc1(rect);
}
