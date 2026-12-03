// Function: je_anim_0056d6a0
// Address:  0x0056d6a0 (138 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:56:20.208Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0056d6a0
/*
 * Notes:
 * Purpose: Bounds/layout propagation method (`SetRect`) on a composite UI panel inheriting from `UIWidgetBase`. It first delegates the incoming 16-byte rectangle (`x, y, width, height`) to the base class implementation (`je_ui_0051b8c0`), then constructs a local parent-relative client rectangle by copying `*rect` and zeroing `x` and `y` while preserving `width` and `height`, and propagates `&localRect` to four embedded child widgets via virtual slot 1 (`[vtable+0x4]`). Struct layout: `0x00..0xd3` is `UIWidgetBase` (4-byte vptr + `0xd0` bytes base state); `+0xd4` (`UIControlChildA`, size `0x9c`), `+0x170` (`UIControlChildB`, size `0x8ac`), `+0xa1c` (`UIControlChildC`, size `0x3e0`), and `+0xdfc` (`UIControlChildD`) are direct embedded polymorphic child controls. ABI & codegen: `__thiscall` (`ecx` = `this`, `ret 0x4`, `sub esp, 0x10`, no SEH or `/GS` cookie since `UIRect` is a 16-byte POD struct). Performing a full struct copy `UIRect localRect = *rect;` followed by `localRect.x = 0; localRect.y = 0;` matches MSVC .NET 2003's exact 4-DWORD copy plus redundant zero-overwrites (retained because `&localRect` escapes) and instruction scheduling (`mov edx, [ecx]` on the first child while `edx` spills `[esp+0x10]`, then `mov edx, [esi+off]` for the rest). Edge cases: `rect` is dereferenced without a null check, so callers must provide a valid pointer; all four children receive the same stack address, so any child mutating the buffer would affect later children. Modders customizing panel layout or sub-control bounds can hook this method or override child vtable `+0x4`.
 */

#include "je_common.h"

struct UIRect {
    int32_t x;
    int32_t y;
    int32_t width;
    int32_t height;
};

class UIWidgetBase {
public:
    virtual ~UIWidgetBase();
    virtual void SetRect(const UIRect* rect);
    uint8_t m_baseData[0xd0];
};

class UIControlChildA {
public:
    virtual ~UIControlChildA();
    virtual void SetRect(const UIRect* rect);
    uint8_t m_data[0x98];
};

class UIControlChildB {
public:
    virtual ~UIControlChildB();
    virtual void SetRect(const UIRect* rect);
    uint8_t m_data[0x8a8];
};

class UIControlChildC {
public:
    virtual ~UIControlChildC();
    virtual void SetRect(const UIRect* rect);
    uint8_t m_data[0x3dc];
};

class UIControlChildD {
public:
    virtual ~UIControlChildD();
    virtual void SetRect(const UIRect* rect);
};

class UIAnimPanel : public UIWidgetBase {
public:
    UIControlChildA m_child0;
    UIControlChildB m_child1;
    UIControlChildC m_child2;
    UIControlChildD m_child3;

    void sub_0056d6a0(const UIRect* rect);
};

void UIAnimPanel::sub_0056d6a0(const UIRect* rect) {
    UIWidgetBase::SetRect(rect);
    UIRect localRect = *rect;
    localRect.x = 0;
    localRect.y = 0;
    m_child0.SetRect(&localRect);
    m_child1.SetRect(&localRect);
    m_child2.SetRect(&localRect);
    m_child3.SetRect(&localRect);
}
