// Function: je_ui_0043f360
// Address:  0x0043f360 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:44:30.359Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f360
/*
 * Notes:
 * Purpose: CMenu::sub_0043f360 (UI_GUI_Menus.cpp, 0x0043F360, 84 bytes) decrements a reference/state counter on an indexed menu entry and returns 1 if the decremented value remains strictly positive (> 0), or clamps the counter to 0 and returns 0 if it reaches 0 or below or if the entry is missing. Struct offsets: CMenu+0x4C holds a CExoArrayList<MenuEntry> (element pointer at +0x4C, uint32_t count num at +0x50, uint32_t array_size at +0x54). Each MenuEntry is 0xBC (188) bytes, with a signed int32_t field at MenuEntry+0x98. ABI and codegen rationale: __thiscall member method taking one uint32_t index on the stack (ret 0x4). Calling CExoArrayList<MenuEntry>::GetAt(index) for the null check and again to obtain the entry pointer reproduces the two unsigned bounds checks (cmp esi, [ecx+0x50]; jae) and the shift-add multiplication by 0xBC (lea/shl/sub/add/add) as well as the in-place memory add -1 and cmp 0 emitted under /O2 /G7. Edge cases: Unsigned comparison safely rejects out-of-range or negative indices, and clamping to 0 prevents negative counter values.
 */

#include "je_common.h"

template <class T>
struct CExoArrayList {
    T* element;
    uint32_t num;
    uint32_t array_size;

    T* GetAt(uint32_t index) {
        if (index < num) {
            return &element[index];
        }
        return 0;
    }
};

struct MenuEntry {
    uint8_t pad0[0x98];
    int32_t m_nValue;
    uint8_t pad1[0x20];
};

struct CMenu {
    uint8_t pad0[0x4c];
    CExoArrayList<MenuEntry> m_entries;

    int sub_0043f360(uint32_t index);
};

int CMenu::sub_0043f360(uint32_t index) {
    if (!m_entries.GetAt(index)) {
        return 0;
    }
    MenuEntry* entry = m_entries.GetAt(index);
    if (--entry->m_nValue <= 0) {
        entry->m_nValue = 0;
        return 0;
    }
    return 1;
}
