// Function: je_ui_0052cd30
// Address:  0x0052cd30 (547 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:04:39.497Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052cd30
/*
 * Notes:
 * UI_GUI_Menus.cpp virtual destructor sub_0052cd30::~sub_0052cd30 (VA 0x0052CD30, 547 bytes, __thiscall, 0 stack args, /EHsc frame with 8-byte local spill area for outer and inlined-member `this` pointers). Tears down a derived GUI menu screen inheriting from a 0xE4-byte polymorphic BaseMenu (whose vftable is restored at +0x00 on entry and whose owner interface pointer resides at +0x28). During the destructor body (EH state 0xA): (1) invokes m_pOwner->GetManager() via vtable slot 0 and unregisters menu/panel ID 0x4B via je_crt_005613a0; (2) iterates over a global array of 0x30-byte entry structs using a signed int loop counter (emitting signed `jl` after strength reduction) and invokes scalar deleting destructor (vtable slot 0 with flag 1) on each non-null entry object pointer; (3) queries the length of the ResourceKey member at +0xE8 via je_game_006540a0 and, if > 0, releases it through [g_pApp+0x9C]->ReleaseKey(&m_e8, -1, 0) (je_res_00697840); (4) if the subsystem pointer at [g_pApp+0xA0] is non-null, resets its field at +0x320 to a global default value; and (5) caches m_pOwner->GetManager() in a local pointer (preserving call-before-push argument evaluation order) to check HasId(0x6A) (je_crt_0055d9f0) and, if present, calls m_pOwner->GetManager()->UnregisterId(0x6A). Member teardown then unwinds in reverse declaration order: a 9-element array of 0x2C4-byte PanelItem objects at +0xB8C via eh vector destructor iterator (je_crt_006b2816, state 0x9), a standalone 0x2C4-byte PanelItem at +0x8C8 (je_crt_00517f60, state 0x8), four 0x1F0-byte SlotEntry members at +0x6D8, +0x4E8, +0x2F8, and +0x108 whose compiler-generated implicit destructors inline under /Ob2 (allocating nested EH states 0xC/0xB, 0xE/0xD, 0x10/0xF, 0x12/0x11 while destroying sub-members at +0x15C via je_ui_005276e0, +0x98 via je_crt_00526c80, and SlotBase at +0x00 via je_crt_00520810), followed by ResourceKey at +0xFC (je_render_005a1a50, state 0x3), MemberF8 at +0xF8 (je_render_004047f0, state 0x2), ResourceKey at +0xE8 (je_render_005a1a50, state 0x1), MemberE4 at +0xE4 (je_crt_00457d60, state 0x0), and finally BaseMenu::~BaseMenu at +0x00 (je_crt_0051e490, state -1). Edge cases: null pointers in the global entry array and null [g_pApp+0xA0] are safely skipped; releasing +0xE8 is guarded by a signed `> 0` length check.
 */

#include "je_common.h"

struct MenuManager {
    void UnregisterId(int32_t id);
    int32_t HasId(int32_t id);
};

struct MenuOwner {
    virtual MenuManager *GetManager();
};

struct GlobalEntryObj {
    virtual ~GlobalEntryObj();
};

struct GlobalEntry {
    GlobalEntryObj *m_pObj;
    uint8_t m_pad[0x2c];
};

struct ResourceKey {
    uint8_t m_data[0x0c];
    ~ResourceKey();
    int32_t GetLength();
};

struct ResourceSystem {
    void ReleaseKey(ResourceKey *key, int32_t flags, int32_t param);
};

struct SubSystemA0 {
    uint8_t m_pad[0x320];
    uint32_t m_nValue320;
};

struct AppSingleton {
    uint8_t m_pad[0x9c];
    ResourceSystem *m_pResSys;
    SubSystemA0 *m_pSubA0;
};

extern GlobalEntry g_aEntries[10];
extern AppSingleton *g_pApp;
extern uint32_t g_nDefaultVal;

struct MemberE4 {
    uint32_t m_val;
    ~MemberE4();
};

struct MemberF8 {
    uint32_t m_val;
    ~MemberF8();
};

struct SlotBase {
    uint8_t m_data[0x98];
    ~SlotBase();
};

struct SlotPartA {
    uint8_t m_data[0xc4];
    ~SlotPartA();
};

struct SlotPartB {
    uint8_t m_data[0x94];
    ~SlotPartB();
};

struct SlotEntry : public SlotBase {
    SlotPartA m_partA;
    SlotPartB m_partB;
};

struct PanelItem {
    uint8_t m_data[0x2c4];
    ~PanelItem();
};

class BaseMenu {
public:
    virtual ~BaseMenu();
    uint8_t m_pad04[0x24];
    MenuOwner *m_pOwner;
    uint8_t m_pad2c[0xb8];
};

class sub_0052cd30 : public BaseMenu {
public:
    MemberE4 m_e4;
    ResourceKey m_e8;
    uint32_t m_padF4;
    MemberF8 m_f8;
    ResourceKey m_fc;
    SlotEntry m_slot1;
    SlotEntry m_slot2;
    SlotEntry m_slot3;
    SlotEntry m_slot4;
    PanelItem m_panel;
    PanelItem m_panels[9];

    virtual ~sub_0052cd30();
};

sub_0052cd30::~sub_0052cd30() {
    m_pOwner->GetManager()->UnregisterId(0x4b);
    for (int i = 0; i < 10; ++i) {
        delete g_aEntries[i].m_pObj;
    }
    if (m_e8.GetLength() > 0) {
        g_pApp->m_pResSys->ReleaseKey(&m_e8, -1, 0);
    }
    if (g_pApp->m_pSubA0 != 0) {
        g_pApp->m_pSubA0->m_nValue320 = g_nDefaultVal;
    }
    MenuManager *mgr = m_pOwner->GetManager();
    if (mgr->HasId(0x6a)) {
        m_pOwner->GetManager()->UnregisterId(0x6a);
    }
}
