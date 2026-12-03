// Function: je_ui_0043f410
// Address:  0x0043f410 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:36:03.649Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f410
/*
 * Notes:
 * Purpose: UI menu helper in UI_GUI_Menus.cpp (`sub_0043f410`, `__thiscall` with 2 stack args, `ret 0x8`). Given a target index `a2` and lookup argument `a1`, it validates `a2` against the menu item table and delegates to two CRT/engine helpers (`je_crt_0046a570(a1)` followed by `je_crt_00653f10()`). Struct layout: `Outer+0x0c` holds `Container* m_pContainer`; `Container+0x4c` holds `ItemEntry* m_pItems` and `Container+0x50` holds `uint32_t m_nCount`. Each `ItemEntry` is 188 bytes (`0xbc`), with `InnerObj* m_pObj` at `+0x00`; `InnerObj+0x0c` holds `SubTarget* m_pSub`. ABI/codegen: Using `Container::IsValid` (`idx < m_nCount && m_pItems[idx].m_pObj != 0`) inside `if (IsValid(a2)) { ... } return 0;` produces the exact `cmp [eax+esi], 0` + forward branches to `L29`, and calling `InnerObj::GetSub()` forces MSVC 7.1 to load `m_pSub` into `eax` before pushing `a1` and moving `eax` into `ecx`.
 */

#include "je_common.h"

struct FinalObj {
    uint32_t je_crt_00653f10();
};

struct SubTarget {
    FinalObj* je_crt_0046a570(uint32_t a1);
};

struct InnerObj {
    uint8_t pad0[0x0c];
    SubTarget* m_pSub;
    SubTarget* GetSub() { return m_pSub; }
};

struct ItemEntry {
    InnerObj* m_pObj;
    uint8_t m_pad[184];
};

struct Container {
    uint8_t m_pad[0x4c];
    ItemEntry* m_pItems;
    uint32_t m_nCount;
    bool IsValid(uint32_t idx) {
        return (idx < m_nCount) && (m_pItems[idx].m_pObj != 0);
    }
    InnerObj* Get(uint32_t idx) {
        if (idx < m_nCount) {
            return m_pItems[idx].m_pObj;
        }
        return 0;
    }
};

struct Outer {
    uint8_t m_pad[0x0c];
    Container* m_pContainer;
    uint32_t sub_0043f410(uint32_t a1, uint32_t a2);
};

uint32_t Outer::sub_0043f410(uint32_t a1, uint32_t a2) {
    if (m_pContainer->IsValid(a2)) {
        return m_pContainer->Get(a2)->GetSub()->je_crt_0046a570(a1)->je_crt_00653f10();
    }
    return 0;
}
