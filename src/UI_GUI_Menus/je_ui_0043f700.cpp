// Function: je_ui_0043f700
// Address:  0x0043f700 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:52.540Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f700
/*
 * Notes:
 * Purpose: Looks up a 32-bit value (at offset +0xBC) from a nested object reached through an indexed 0xBC-byte slot array on the menu owner (UI_GUI_Menus.cpp). Struct offsets: CGUIMenu+0x0C holds COwnerObj* m_pOwner; COwnerObj+0x4C holds CSlotEntry* m_pSlots (stride 0xBC / 188 bytes, where +0x00 is CSubObj* m_pSub) and COwnerObj+0x50 holds uint32_t m_nCount; CSubObj+0x0C holds CInnerMgr* m_pInner; CResResult+0xBC holds int32_t m_nResult. ABI/codegen rationale: __thiscall member taking (uint32_t key, uint32_t idx) with ret 0x8. Guarding with unsigned bounds and null-slot checks followed by an inlined GetSlot(idx) ternary reproduces MSVC 2003's redundant cmp [edx+0x50]/jae check, esi spill for [edx+0x4c], and CSE reuse of idx*0xBC. Assigning m_pInner to a local pointer before calling je_crt_0046a570 emits mov eax,[eax+0xc] followed by push edx and mov ecx,eax. Edge cases: returns 0 if idx >= m_nCount or m_pSlots[idx].m_pSub is null; assumes m_pOwner, m_pInner, and je_crt_0046a570 return value are non-null when the slot is populated.
 */

#include "je_common.h"

struct CResResult {
    uint8_t m_pad[0xBC];
    int32_t m_nResult;
};

struct CInnerMgr {
    CResResult* je_crt_0046a570(uint32_t key);
};

struct CSubObj {
    uint8_t m_pad[0x0C];
    CInnerMgr* m_pInner;
};

struct CSlotEntry {
    CSubObj* m_pSub;
    uint8_t m_pad[0xBC - 4];
};

struct COwnerObj {
    uint8_t m_pad[0x4C];
    CSlotEntry* m_pSlots;
    uint32_t m_nCount;

    CSubObj* GetSlot(uint32_t idx) {
        return (idx < m_nCount) ? m_pSlots[idx].m_pSub : 0;
    }
};

class CGUIMenu {
public:
    uint8_t m_pad[0x0C];
    COwnerObj* m_pOwner;

    int32_t sub_0043f700(uint32_t key, uint32_t idx);
};

int32_t CGUIMenu::sub_0043f700(uint32_t key, uint32_t idx) {
    if (idx >= m_pOwner->m_nCount || !m_pOwner->m_pSlots[idx].m_pSub) {
        return 0;
    }
    CInnerMgr* pInner = m_pOwner->GetSlot(idx)->m_pInner;
    return pInner->je_crt_0046a570(key)->m_nResult;
}
