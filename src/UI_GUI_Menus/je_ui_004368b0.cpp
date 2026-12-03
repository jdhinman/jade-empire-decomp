// Function: je_ui_004368b0
// Address:  0x004368b0 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:44.484Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_004368b0
/*
 * Notes:
 * Purpose: UI menu getter in UI_GUI_Menus.cpp (81 B) that safely looks up an indexed item in the menu data array, invokes je_crt_0046a570 on its sub-object at +0x0c with arg1, and returns the float value at offset +0x14 of the returned object, or 0.0f if the index is out of range or the entry pointer is null. Struct offsets: MenuObj+0x0c = MenuData* m_pData; MenuData+0x4c = Entry188* m_pEntries (188-byte / 0xBC stride, Entry188+0x00 = ItemObj* m_pItem); MenuData+0x50 = uint32_t m_nCount; ItemObj+0x0c = SubObj* m_pSub; ResultObj+0x14 = float m_fVal. ABI & codegen: __thiscall (ECX = this, 2 stack args, ret 0x8) returning float in x87 ST(0). Calling GetItem(idx) twice (null guard then dereference) causes MSVC to CSE the idx * 188 address calculation and spill ESI around the first test while retaining the second bounds check (jae -> xor eax, eax) and loading m_pSub into EAX via a local before moving it to ECX for the call. Edge cases: unsigned comparison (jae) rejects out-of-bounds indices and null m_pItem entries with 0.0f; m_pData, m_pSub, and the GetResult return pointer are assumed non-null.
 */

#include "je_common.h"

struct ResultObj {
    uint8_t pad0[0x14];
    float m_fVal;
};

struct SubObj {
    ResultObj* GetResult(int arg1);
};

struct ItemObj {
    uint8_t pad0[0x0c];
    SubObj* m_pSub;
};

struct Entry188 {
    ItemObj* m_pItem;
    uint8_t pad4[188 - 4];
};

struct MenuData {
    uint8_t pad0[0x4c];
    Entry188* m_pEntries;
    uint32_t m_nCount;

    ItemObj* GetItem(uint32_t idx) const {
        return (idx < m_nCount) ? m_pEntries[idx].m_pItem : 0;
    }
};

struct MenuObj {
    uint8_t pad0[0x0c];
    MenuData* m_pData;

    float sub_004368b0(int arg1, uint32_t idx);
};

float MenuObj::sub_004368b0(int arg1, uint32_t idx) {
    if (m_pData->GetItem(idx) != 0) {
        SubObj* sub = m_pData->GetItem(idx)->m_pSub;
        return sub->GetResult(arg1)->m_fVal;
    }
    return 0.0f;
}
