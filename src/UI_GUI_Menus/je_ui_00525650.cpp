// Function: je_ui_00525650
// Address:  0x00525650 (166 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:50.671Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00525650
/*
 * Notes:
 * Function je_ui_00525650 (sub_00525650, UI_GUI_Menus.cpp, 166 bytes) is a __thiscall member of a Jade Empire GUI menu object that updates two adjacent 0xc4-byte embedded UI icon/panel widgets located at offsets +0x31c (m_primaryIcon) and +0x3e0 (m_secondaryIcon). It accepts two 12-byte string objects passed by value (destroyed in the callee via je_render_005a1a50) and one 32-bit state/mode argument (total stack cleanup ret 0x1c). For each widget, it converts the string into a 16-byte resource reference (je_res_00656be0) in a reused 0x10-byte local stack slot and applies it via je_crt_00526b70(resRef, 0). It then reuses the computed pointer (this + 0x3e0 in esi) to configure the secondary widget via je_crt_00526c50(state, 0, 1). ABI and codegen notes: under MSVC .NET 2003 /EHsc, passing two non-trivially destructible 12-byte strings by value installs a standard fs:0 SEH frame with initial state 1, transitioning to state 0 (byte write) and -1 as primaryTex then secondaryTex are destroyed in left-to-right order. Representing the 16-byte resource reference without a char array prevents /GS from emitting a stack security cookie, matching the exact 0x10-byte local frame. Modders hooking this method to reskin menu icons should note that passing empty or invalid texture names is handled inside je_res_00656be0 and je_crt_00526b70, and that both by-value string arguments are destroyed before returning.
 */

#include "je_common.h"

struct GuiString {
    char* data;
    uint32_t length;
    uint32_t capacity;
    ~GuiString();
};

struct ResRef16 {
    uint32_t w0;
    uint32_t w1;
    uint32_t w2;
    uint32_t w3;
    ResRef16(const GuiString& str);
};

struct GuiIconWidget {
    uint8_t pad[0xc4];
    void SetTextureResRef(const ResRef16& resRef, int flag);
    void SetTexture(const GuiString& name) {
        ResRef16 res(name);
        SetTextureResRef(res, 0);
    }
    void SetState(uint32_t value, int a, int b);
};

struct GuiMenu {
    uint8_t pad_0[0x31c];
    GuiIconWidget m_primaryIcon;
    GuiIconWidget m_secondaryIcon;
    void sub_00525650(GuiString primaryTex, GuiString secondaryTex, uint32_t state);
};

void GuiMenu::sub_00525650(GuiString primaryTex, GuiString secondaryTex, uint32_t state) {
    m_primaryIcon.SetTexture(primaryTex);
    m_secondaryIcon.SetTexture(secondaryTex);
    m_secondaryIcon.SetState(state, 0, 1);
}
