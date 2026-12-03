// Function: je_ui_00436850
// Address:  0x00436850 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:13.509Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00436850
/*
 * Notes:
 * UI_GUI_Menus.cpp __thiscall getter method (VA 0x00436850, 81 bytes, ret 0x8) returning a float on x87 ST(0). Reads the container pointer at this+0x0C, which holds an array pointer at +0x4C and an unsigned element count at +0x50 of 188-byte (0xBC) entry structs (indexed via lea/shl/sub/add stride expansion, with the item pointer at entry+0x00). Uses an inline bounds-checked GetItem(idx) accessor called twice: first to guard against out-of-range idx or null item pointer (returning 0.0f from global data on failure), and second to retrieve the item before calling GetInner() (+0x0C) into a local pointer, invoking je_crt_0046a570(arg1) on that inner object, and returning the float at result+0x10. Storing the inner object pointer in a local variable prevents MSVC from tail-duplicating the call/fld/ret epilogue across the inline bounds-check branches, matching the exact jmp/xor join and ecx setup. Edge cases: out-of-bounds arg2 (>= count) or null entry item safely returns 0.0f; if arg2 were modified concurrently between checks, the fallback null pointer would be dereferenced at +0x0C.
 */

#include "je_common.h"

struct ValueObj {
    uint32_t pad00[4];
    float m_fValue;
};

struct InnerObj {
    ValueObj* GetValue(uint32_t arg1);
};

struct ItemObj {
    uint32_t pad00[3];
    InnerObj* m_pInner;
    InnerObj* GetInner() { return m_pInner; }
};

struct Entry {
    ItemObj* m_pItem;
    uint8_t pad04[184];
};

struct Container {
    uint8_t pad00[0x4c];
    Entry* m_pEntries;
    uint32_t m_nCount;

    ItemObj* GetItem(uint32_t idx) {
        if (idx < m_nCount) {
            return m_pEntries[idx].m_pItem;
        }
        return 0;
    }
};

struct MenuClass {
    uint32_t pad00[3];
    Container* m_pContainer;

    float sub_00436850(uint32_t arg1, uint32_t arg2);
};

float MenuClass::sub_00436850(uint32_t arg1, uint32_t arg2) {
    if (m_pContainer->GetItem(arg2) != 0) {
        InnerObj* pInner = m_pContainer->GetItem(arg2)->GetInner();
        return pInner->GetValue(arg1)->m_fValue;
    }
    return 0.0f;
}
