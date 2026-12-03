// Function: je_ui_0043f460
// Address:  0x0043f460 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:09.716Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f460
/*
 * Notes:
 * UI_GUI_Menus.cpp __thiscall lookup method (VA 0x0043F460, 81 bytes, ret 0x8) that retrieves a UI element property via a two-level table indirection. From this+0x0c (UIMenu::m_pData), it accesses a MenuData object holding a 188-byte (0xBC) stride slot array at +0x4c (m_pSlots) and an unsigned element count at +0x50 (m_nCount). First, HasEntry(index) checks index < m_nCount && m_pSlots[index].m_pEntry != 0 using a direct memory comparison (cmp DWORD PTR [eax+esi], 0), returning 0 if out of range or null. Otherwise, GetEntry(index) retrieves the MenuEntry* (reusing the computed index * 188 offset), reads MenuEntry::m_pSubMgr at +0x0c via inline GetSubMgr(), calls SubManager::Find(arg1) (je_crt_0046a570), takes the embedded SubObj2C subobject at +0x2c via inline GetSub2C(), and tail-calls SubObj2C::GetResult() (je_crt_00653f10). Modeling GetSubMgr() and GetSub2C() as inline member getters makes MSVC 2003 emit the exact mov eax,[eax+0xc]/mov ecx,eax sequence and lea ecx,[eax+0x2c] instruction.
 */

#include "je_common.h"

struct SubObj2C {
    int32_t GetResult();
};

struct LookupResult {
    uint8_t pad00[0x2c];
    SubObj2C m_sub2c;
    SubObj2C *GetSub2C() { return &m_sub2c; }
};

struct SubManager {
    LookupResult *Find(int32_t arg1);
};

struct MenuEntry {
    uint8_t pad00[0x0c];
    SubManager *m_pSubMgr;
    SubManager *GetSubMgr() { return m_pSubMgr; }
};

struct ArraySlot {
    MenuEntry *m_pEntry;
    uint32_t pad[46];
};

struct MenuData {
    uint8_t pad00[0x4c];
    ArraySlot *m_pSlots;
    uint32_t m_nCount;

    bool HasEntry(uint32_t index) {
        return (index < m_nCount && m_pSlots[index].m_pEntry != 0);
    }

    MenuEntry *GetEntry(uint32_t index) {
        if (index < m_nCount) {
            return m_pSlots[index].m_pEntry;
        }
        return 0;
    }
};

struct UIMenu {
    uint8_t pad00[0x0c];
    MenuData *m_pData;

    int32_t sub_0043f460(int32_t arg1, uint32_t index);
};

int32_t UIMenu::sub_0043f460(int32_t arg1, uint32_t index) {
    if (m_pData->HasEntry(index)) {
        return m_pData->GetEntry(index)->GetSubMgr()->Find(arg1)->GetSub2C()->GetResult();
    }
    return 0;
}
