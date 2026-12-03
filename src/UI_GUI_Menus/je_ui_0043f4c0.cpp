// Function: je_ui_0043f4c0
// Address:  0x0043f4c0 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:20.937Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f4c0
/*
 * Notes:
 * UI_GUI_Menus.cpp __thiscall method (VA 0x0043F4C0, 79 bytes, ret 0x8) taking (uint32_t arg1, uint32_t idx) in stack slots +0x4 and +0x8 with `this` in ECX. Reads the manager pointer at `this+0x0C` (`UIManager*`), which holds an array of 188-byte (`0xBC`) `SlotEntry` structs at `+0x4C` and its unsigned element count at `+0x50`. First verifies `idx < m_nCount` (unsigned `jae`) and `m_pEntries[idx].m_pObj != NULL`, returning 0 otherwise. Inside the valid branch, MSVC 2003 inlines `GetEntry(idx)` (preserving the redundant bounds check while reusing the `idx * 188` offset in EAX) and `GetInner()` (`SubObj+0x0C` loaded into EAX before `mov ecx, eax`), calls `je_crt_0046a570(arg1)` (`__thiscall`, 1 stack arg), and returns `*(uint32_t*)(result + 0x84)`. Edge cases: out-of-range `idx` or null `m_pObj` safely short-circuits to 0, whereas `m_pManager`, `m_pInner`, and the `Lookup` return pointer are dereferenced without null checks.
 */

#include "je_common.h"

struct ResultObj {
    uint8_t pad00[0x84];
    uint32_t m_nValue;
};

struct InnerObj {
    ResultObj* Lookup(uint32_t key);
};

struct SubObj {
    uint8_t pad00[0x0c];
    InnerObj* m_pInner;
    InnerObj* GetInner() { return m_pInner; }
};

struct SlotEntry {
    SubObj* m_pObj;
    uint8_t pad04[0xb8];
};

struct UIManager {
    uint8_t pad00[0x4c];
    SlotEntry* m_pEntries;
    uint32_t m_nCount;

    SubObj* GetEntry(uint32_t idx) {
        if (idx < m_nCount) {
            return m_pEntries[idx].m_pObj;
        }
        return 0;
    }
};

struct UIMenu {
    uint8_t pad00[0x0c];
    UIManager* m_pManager;

    uint32_t sub_0043f4c0(uint32_t arg1, uint32_t idx);
};

uint32_t UIMenu::sub_0043f4c0(uint32_t arg1, uint32_t idx) {
    if (idx < m_pManager->m_nCount && m_pManager->m_pEntries[idx].m_pObj != 0) {
        InnerObj* inner = m_pManager->GetEntry(idx)->GetInner();
        return inner->Lookup(arg1)->m_nValue;
    }
    return 0;
}
