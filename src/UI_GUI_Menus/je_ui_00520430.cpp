// Function: je_ui_00520430
// Address:  0x00520430 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:38:08.208Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00520430
/*
 * Notes:
 * Purpose: CGUIMenu::sub_00520430 (je_ui_00520430, UI_GUI_Menus.cpp) reads three 16-bit unsigned fields and bit 6 (mask 0x40) of a 32-bit flags field from `this`, returning them packed into a 12-byte struct by value. Struct offsets: `this+0x514` holds `uint32_t m_nFlags`, while `this+0x51e`, `this+0x520`, and `this+0x522` hold three `uint16_t` members (`m_nValue0`, `m_nValue1`, `m_nValue2`). The returned `GUIMenuData` struct lays out the three `uint16_t` fields at `+0x0`, `+0x2`, and `+0x4`, followed by 2 bytes of natural alignment padding at `+0x6..+0x7`, and the extracted flag `(m_nFlags >> 6) & 1` as a `uint32_t` at `+0x8`. ABI and codegen rationale: Because `sizeof(GUIMenuData) == 12` (not 1, 2, 4, or 8 bytes), MSVC `__thiscall` passes a hidden `sret` pointer as the sole stack parameter (`ret 0x4`) and returns that pointer in `eax`. Assigning the three `uint16_t` fields individually prevents MSVC 7.1 from emitting a `lea` + `DWORD`/`WORD` struct copy and reproduces the exact `movzx`/`mov` word loads, 12-byte local frame (`sub esp, 0xc`), deferred `push esi` two-dword copy to `[edx]`/`[edx+0x4]`, and direct `shr ecx, 0x6; and ecx, 0x1` write to `[edx+0x8]`. Edge cases: `this` must be non-null; all bits in `m_nFlags` except bit 6 are masked off, and the 2-byte padding at `+0x6` in the returned struct remains uninitialized.
 */

#include "je_common.h"

struct GUIMenuData {
    uint16_t value0;
    uint16_t value1;
    uint16_t value2;
    uint32_t flag;
};

class CGUIMenu {
public:
    uint8_t pad0[0x514];
    uint32_t m_nFlags;
    uint8_t pad1[0x51e - 0x518];
    uint16_t m_nValue0;
    uint16_t m_nValue1;
    uint16_t m_nValue2;

    GUIMenuData sub_00520430();
};

GUIMenuData CGUIMenu::sub_00520430() {
    GUIMenuData result;
    result.value0 = m_nValue0;
    result.value1 = m_nValue1;
    result.value2 = m_nValue2;
    result.flag = (m_nFlags >> 6) & 1;
    return result;
}
