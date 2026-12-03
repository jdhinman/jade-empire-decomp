// Function: je_ui_0043f510
// Address:  0x0043f510 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:24.527Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f510
/*
 * Notes:
 * UI_GUI_Menus.cpp __thiscall method (VA 0x0043F510, 79 bytes, 2 stack args, ret 0x8). Dereferences this+0x0C (MenuData*), which stores a pointer at +0x4C to an array of 188-byte (0xBC) entries (stride computed as (idx*3*16 - idx)*4 = idx*188) and an unsigned entry count at +0x50. First checks HasEntry(idx) (idx < count && entries[idx].m_pControl != 0), returning 0 if out of range or null. Otherwise calls GetEntry(idx) (performing a second bounds check that reuses the CSE'd idx*188 offset and yields NULL if out of bounds), reads m_pInner at ControlObj+0x0C via an inlined getter (producing mov eax,[eax+0xC] followed by mov ecx,eax after pushing arg1), calls InnerObj::je_crt_0046a570(arg1), and returns the uint32_t value at ResultObj+0x8C. Edge cases: returns 0 when idx >= count or the slot control pointer is NULL; assumes this+0x0C and the je_crt_0046a570 return pointer are non-null.
 */

#include "je_common.h"

struct ResultObj {
    uint8_t pad00[0x8C];
    uint32_t m_nValue;
};

struct InnerObj {
    ResultObj* je_crt_0046a570(uint32_t arg1);
};

struct ControlObj {
    uint8_t pad00[0x0C];
    InnerObj* m_pInner;
    InnerObj* GetInner() const { return m_pInner; }
};

struct ControlEntry {
    ControlObj* m_pControl;
    uint8_t pad04[0xBC - 4];
};

struct MenuData {
    uint8_t pad00[0x4C];
    ControlEntry* m_pEntries;
    uint32_t m_nCount;

    bool HasEntry(uint32_t idx) const {
        return idx < m_nCount && m_pEntries[idx].m_pControl != 0;
    }
    ControlObj* GetEntry(uint32_t idx) const {
        if (idx < m_nCount) {
            return m_pEntries[idx].m_pControl;
        }
        return 0;
    }
};

struct GuiMenu {
    uint8_t pad00[0x0C];
    MenuData* m_pData;

    uint32_t sub_0043f510(uint32_t arg1, uint32_t idx);
};

uint32_t GuiMenu::sub_0043f510(uint32_t arg1, uint32_t idx) {
    if (m_pData->HasEntry(idx)) {
        return m_pData->GetEntry(idx)->GetInner()->je_crt_0046a570(arg1)->m_nValue;
    }
    return 0;
}
