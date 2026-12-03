// Function: je_ui_0044c3c0
// Address:  0x0044c3c0 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:44:50.809Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0044c3c0
/*
 * Notes:
 * Purpose: CUIMenu::sub_0044c3c0 (UI_GUI_Menus.cpp) prepares a 12-byte descriptor struct on the stack and dispatches it via je_ui_0044bf40 alongside a target pointer, then resets two menu state fields. Struct Offsets: Global manager pointer holds a sub-object pointer at +0xa0 passed as ECX to je_game_00424700. On CUIMenu (this), +0x04 and +0x0c are cleared to 0 after the dispatch call (in order +0x0c then +0x04), while +0x08 is read into the second dword of the 12-byte local struct. Local SMenuItemData layout (12 bytes): +0x00 receives arg1, +0x04 receives this->m_field8, and +0x08 is set to -1 (0xffffffff). ABI & Codegen: Non-static member method provides implicit __thiscall (ECX=this, 2 stack args, ret 0x8) without explicit __thiscall (avoiding C4234). Declaring callees throw() matches /EHsc without SEH frame overhead, and assigning m_a, m_c = -1, m_b produces the exact interleaved push/lea/store schedule. Edge Cases: When arg2 is NULL, the target is fetched dynamically via global->+0xa0->je_game_00424700(); when non-null, that lookup is bypassed via jne.
 */

#include "je_common.h"

struct CSubTarget {
    void* GetDefault() throw();
};

struct CGlobalMgr {
    uint8_t pad[0xa0];
    CSubTarget* m_pSub;
};

extern CGlobalMgr* g_pGlobalMgr;

struct SMenuItemData {
    uint32_t m_a;
    uint32_t m_b;
    int32_t m_c;
};

class CUIMenu {
public:
    uint32_t m_field0;
    uint32_t m_field4;
    uint32_t m_field8;
    uint32_t m_fieldC;

    void Dispatch(SMenuItemData* data, void* target) throw();
    void sub_0044c3c0(uint32_t arg1, void* arg2);
};

void CUIMenu::sub_0044c3c0(uint32_t arg1, void* arg2) {
    if (arg2 == 0) {
        arg2 = g_pGlobalMgr->m_pSub->GetDefault();
    }
    SMenuItemData data;
    data.m_a = arg1;
    data.m_c = -1;
    data.m_b = m_field8;
    Dispatch(&data, arg2);
    m_fieldC = 0;
    m_field4 = 0;
}
