// Function: je_ui_0043f560
// Address:  0x0043f560 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:01.029Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f560
/*
 * Notes:
 * UI_GUI_Menus.cpp __thiscall helper (VA 0x0043F560, 79 bytes, 2 stack args, ret 0x8) on a UI menu object whose MenuData pointer sits at offset +0x0C. MenuData stores an array of 188-byte (0xBC) MenuEntry structs at +0x4C and an unsigned element count at +0x50. The function first validates via an inline HasObj(idx) check (`idx < m_nCount && m_pEntries[idx].m_pObj != 0`) using unsigned `jae` bounds comparison and `cmp DWORD PTR [eax+esi], 0` with shrink-wrapped `esi` preservation, returning 0 if out of bounds or null. On success, it calls inline `GetObj(idx)` (`(idx < m_nCount) ? m_pEntries[idx].m_pObj : 0`), which preserves the redundant second bounds check while reusing the CSE-computed `idx * 188` offset in `eax`, reads `InnerObj*` at `EntryObj+0x0C` via `GetInner()` into a local (producing `mov eax, [eax+0xc]` before `mov ecx, eax`), invokes `je_crt_0046a570(arg1)` (`__thiscall`), and returns the 32-bit field at offset +0x9C of the returned object.
 */

#include "je_common.h"

struct RetObj {
    uint8_t pad00[0x9c];
    uint32_t m_nValue;
};

struct InnerObj {
    RetObj *Find(uint32_t arg1);
};

struct EntryObj {
    uint8_t pad00[0x0c];
    InnerObj *m_pInner;
    InnerObj *GetInner() { return m_pInner; }
};

struct MenuEntry {
    EntryObj *m_pObj;
    uint8_t pad04[184];
};

struct MenuData {
    uint8_t pad00[0x4c];
    MenuEntry *m_pEntries;
    uint32_t m_nCount;

    bool HasObj(uint32_t idx) {
        return idx < m_nCount && m_pEntries[idx].m_pObj != 0;
    }
    EntryObj *GetObj(uint32_t idx) {
        return (idx < m_nCount) ? m_pEntries[idx].m_pObj : 0;
    }
};

struct UIMenu {
    uint8_t pad00[0x0c];
    MenuData *m_pData;

    uint32_t sub_0043f560(uint32_t arg1, uint32_t idx);
};

uint32_t UIMenu::sub_0043f560(uint32_t arg1, uint32_t idx) {
    if (m_pData->HasObj(idx)) {
        InnerObj *inner = m_pData->GetObj(idx)->GetInner();
        return inner->Find(arg1)->m_nValue;
    }
    return 0;
}
