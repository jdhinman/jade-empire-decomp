// Function: je_ai_00567700
// Address:  0x00567700 (599 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:15:31.713Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00567700
/*
 * Notes:
 * Function sub_00567700 (je_ai_00567700) is a __thiscall HUD panel update method (1 stack argument, ret 0x4, 0x20-byte local stack frame) that updates the base widget while temporarily clearing a flag bit, then manages a contextual prompt sub-panel (panel ID 0x5d) positioned directly above this panel.
 * 
 * Struct Layout & Offsets:
 * - GuiPanel (this, ecx/esi): +0x00 vtable (+0x04 SetBounds(const GuiRect*)); +0x04 GuiRect m_rect (x, y, w, h); +0x28 HudProvider* m_provider (vfunc +0x00 returns HudRoot*); +0x74 int32_t m_n74; +0x80 Sub80 m_sub80 (je_crt_00529e30 visibility/active check); +0x10c Flags10C m_flags10c (bit 1 mask 0x2); +0x1c4 Sub1C4 m_sub1c4 (je_crt_00526b70 ResRef setter); +0x47c Sub47C m_sub47c (je_crt_005292f0 TLK StrRef setter); +0x658 secondary bitfield (bit 1 mask 0x2); +0xa04 uint32_t m_objId (tracked target object ID).
 * - HudRoot: +0x8c HudState* m_state; je_crt_005653b0 opens panel (id, param) and je_crt_005613a0 closes panel (id).
 * - HudState: +0xb0 SubB0* m_subB0 (+0xf4 int32_t m_flagF4); +0x174 GuiPanel* m_promptPanel.
 * - AppManager (global pointer): +0xa0 World* m_world (+0x2fc Sub2FC checked via je_res_00654ed0; je_game_00461950 looks up GameObject* by const uint32_t&). GameObject vtable +0x7c returns Creature*, whose je_ai_004d9f50 checks primary prompt eligibility.
 * 
 * ABI & Codegen Rationale (MSVC .NET 2003 /O2 /Ob2 /Oi /Oy /GS /EHsc):
 * - Local frame is exactly 0x20 bytes: 0x10 bytes for GuiRect and 0x10 bytes for the 16-byte ResRef16 (stored as uint32_t[4] rather than char[16] so /GS does not emit a stack security cookie). Both scopes in the primary and secondary branches share these slots.
 * - Calling World::GetGameObject(uint32_t id) inline over GetObjectByIdRef(const uint32_t&) lets MSVC coalesce the temporary ID into the dead incoming parameter slot [esp+0x30] without growing the frame and yields the exact edx/eax register assignment.
 * - Using Flags10C::SetBit1(savedBit) at +0x10c preserves the conservative alias edge against [esi+0xa04], keeping mov ecx,[esi+0xa04] scheduled immediately after xor [esi+0x10c],eax.
 * - Inlining World::CheckSub2FC() produces mov eax,[edx+0xa0]; lea ecx,[eax+0x2fc] instead of add ecx,0x2fc.
 * 
 * Edge Cases & Behavior:
 * - Saves bit 1 of +0x10c before checking m_sub80; clears bit 1 of +0x10c if active and unconditionally clears bit 1 of +0x658, calls BaseUpdate(arg1) if m_subB0 is null or m_subB0->m_flagF4 is non-zero, then restores +0x10c bit 1.
 * - If the tracked GameObject exists, resolves to a Creature via vtable +0x7c, and passes je_ai_004d9f50, panel 0x5d is lazily opened, configured once (only when !panel->m_sub80.IsVisible()) with m_n74 = 0, primary ResRef, and TLK StrRef 0x1bbbc, and repositioned to y = this->m_rect.y - rect.h.
 * - Otherwise, if World+0x2fc check passes, panel 0x5d is lazily opened, updated with the secondary ResRef and TLK StrRef 0x8561, and repositioned identically.
 * - If neither condition holds and panel 0x5d currently exists, it is closed via je_crt_005613a0(0x5d).
 */

#include "je_common.h"

struct GuiRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

struct ResRef16 {
    uint32_t data[4];
    ResRef16(const char* name);
};

struct Sub80 {
    int32_t IsVisible();
};

struct Flags10C {
    uint32_t m_bit0 : 1;
    uint32_t m_bit1 : 1;
    uint32_t GetBit1() const { return m_bit1; }
    void SetBit1(uint32_t v) { m_bit1 = v; }
};

struct Sub1C4 {
    void SetResRef(const ResRef16& ref, int32_t flag);
};

struct Sub47C {
    void SetStrRef(int32_t strRef);
};

struct Sub2FC {
    int32_t m_val;
    int32_t Check();
};

struct Creature {
    int32_t CheckState();
};

struct GameObject {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual Creature* AsCreature();
};

struct World {
    uint8_t pad00[0x2fc];
    Sub2FC m_sub2fc;
    GameObject* GetObjectByIdRef(const uint32_t& id);
    GameObject* GetGameObject(uint32_t id) { return GetObjectByIdRef(id); }
    int32_t CheckSub2FC() { return m_sub2fc.Check(); }
};

struct AppManager {
    uint8_t pad00[0xa0];
    World* m_world;
};

extern AppManager* g_pAppManager;

struct GuiPanel;

struct SubB0 {
    uint8_t pad00[0xf4];
    int32_t m_flagF4;
};

struct HudState {
    uint8_t pad00[0xb0];
    SubB0* m_subB0;
    uint8_t padB4[0xc0];
    GuiPanel* m_promptPanel;
};

struct HudRoot {
    uint8_t pad00[0x8c];
    HudState* m_state;
    void OpenPanel(int32_t id, int32_t param);
    void ClosePanel(int32_t id);
};

struct HudProvider {
    virtual HudRoot* GetRoot();
};

struct GuiPanel {
    virtual void v0();
    virtual void SetBounds(const GuiRect* rect);
    GuiRect m_rect;
    uint8_t pad14[0x14];
    HudProvider* m_provider;
    uint8_t pad2c[0x48];
    int32_t m_n74;
    uint8_t pad78[0x8];
    Sub80 m_sub80;
    uint8_t pad81[0x8b];
    Flags10C m_flags10c;
    uint8_t pad110[0xb4];
    Sub1C4 m_sub1c4;
    uint8_t pad1c5[0x2b7];
    Sub47C m_sub47c;
    uint8_t pad47d[0x1db];
    uint32_t m_otherBit0 : 1;
    uint32_t m_otherBit1 : 1;
    uint8_t pad65c[0x3a8];
    uint32_t m_objId;

    void BaseUpdate(int32_t arg1);
    void sub_00567700(int32_t arg1);
};

void GuiPanel::sub_00567700(int32_t arg1) {
    uint32_t savedBit = m_flags10c.GetBit1();
    if (m_sub80.IsVisible()) {
        m_flags10c.SetBit1(0);
    }
    m_otherBit1 = 0;

    if (!m_provider->GetRoot()->m_state->m_subB0 || m_provider->GetRoot()->m_state->m_subB0->m_flagF4) {
        BaseUpdate(arg1);
    }

    m_flags10c.SetBit1(savedBit);

    GameObject* obj = g_pAppManager->m_world->GetGameObject(m_objId);
    int32_t showPrimary = (obj && obj->AsCreature()) ? obj->AsCreature()->CheckState() : 0;

    GuiPanel* panel = m_provider->GetRoot()->m_state->m_promptPanel;
    if (showPrimary) {
        if (!panel) {
            m_provider->GetRoot()->OpenPanel(0x5d, 0);
            panel = m_provider->GetRoot()->m_state->m_promptPanel;
        }
        if (!panel->m_sub80.IsVisible()) {
            panel->m_n74 = 0;
            ResRef16 ref("gui_prompt_primary");
            panel->m_sub1c4.SetResRef(ref, 0);
            panel->m_sub47c.SetStrRef(0x1bbbc);
        }
        GuiRect rect = panel->m_rect;
        rect.y = m_rect.y - rect.h;
        panel->SetBounds(&rect);
    } else if (g_pAppManager->m_world->CheckSub2FC()) {
        if (!panel) {
            m_provider->GetRoot()->OpenPanel(0x5d, 0);
            panel = m_provider->GetRoot()->m_state->m_promptPanel;
        }
        ResRef16 ref("gui_prompt_secondary");
        panel->m_sub1c4.SetResRef(ref, 0);
        panel->m_sub47c.SetStrRef(0x8561);
        GuiRect rect = panel->m_rect;
        rect.y = m_rect.y - rect.h;
        panel->SetBounds(&rect);
    } else if (panel) {
        m_provider->GetRoot()->ClosePanel(0x5d);
    }
}
