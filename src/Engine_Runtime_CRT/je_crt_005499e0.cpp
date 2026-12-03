// Function: je_crt_005499e0
// Address:  0x005499e0 (578 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:09:38.807Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005499e0
/*
 * Notes:
 * Constructor for a derived Jade Empire GUI panel class (sub_005499e0) inheriting from a 0xd4-byte base panel class (je_crt_0051d150). ABI & Frame: __thiscall constructor taking 1 stack argument (void* parent, ret 0x4) and returning `this` in eax. Uses standard MSVC .NET 2003 /EHsc unwinding (fs:0x0) with a 0x14-byte local frame: 4 bytes for the EH `this` save slot ([esp+0x10]) and 16 bytes ([esp+0x14]..[esp+0x23]) reused across a 16-byte CResRef (no destructor) and six scoped 12-byte string objects (ctor je_crt_006534b0, dtor je_render_005a1a50). Struct Layout & Offsets: Base panel (size 0xd4) has a vtable at +0x00 and a 6-float bounds/transform subobject at +0x80 configured with (1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f). Derived panel constructs six member controls in order (SEH states 0..6): three 0x1f0-byte controls (je_game_00513d20) at +0xd4 (m_ctrl1), +0x2c4 (m_ctrl2), and +0x4b4 (m_ctrl3); two 0x22c-byte controls (je_crt_00522080) at +0x6a4 (m_ctrl4) and +0x8d0 (m_ctrl5); and a sixth control (je_crt_005236e0) at +0xafc (m_ctrl6). Initialization & Flags: Loads its GUI layout resource via a 16-byte CResRef (je_res_00656c00 -> je_ui_0051b970), registers five controls (m_ctrl1, m_ctrl2, m_ctrl4, m_ctrl3, m_ctrl6; m_ctrl5 is constructed but not registered here) via je_crt_0051d3d0 with flag=1, clears bit 5 (~0x20) of m_ctrl4 flags at +0x880 (m_ctrl4 + 0x1dc), links m_ctrl3 to &m_ctrl1+0x04 ([esi+0xd8]) via vtable slot +0x04, finalizes controls, assigns a string to m_ctrl1->VFunc16() (+0x40 vslot) member at +0x1b8, sets base bounds at +0x80, and clears bit 1 (~0x2) of m_ctrl3 flags at +0x4ec (edi + 0x38). Codegen & Edge Cases: Using 12-byte scoped string locals avoids both MSVC 8-byte stack alignment (and esp, -8 triggered by repeated 8-byte locals) and dead-argument slot reuse ([esp+0x34] for 4-byte locals), matching all 13 SEH states (0..12) and bl=6 CSE. An inline helper on GuiCtrlA keeps the final flag clear addressed via [edi+0x38] so m_ctrl3 gets edi and m_ctrl1 gets ebp. If any constructor or registration throws, MSVC SEH unwinds active local strings and already-constructed member/base subobjects in reverse order.
 */

#include "je_common.h"

struct ResRef16 {
    uint32_t m_a, m_b, m_c, m_d;
    ResRef16(const char* name);
};

struct ExoStr {
    char* m_str;
    uint32_t m_len;
    uint32_t m_cap;
    ExoStr(const char* str);
    ~ExoStr();
    ExoStr& operator=(const ExoStr& other);
};

struct GuiSubText {
    uint8_t m_pad00[0x1b8];
    ExoStr m_text;
};

struct GuiControlBase {
    virtual void VFunc0();
    virtual void VFunc1(void* arg);
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual GuiSubText* VFunc16();
};

struct GuiCtrlA : public GuiControlBase {
    uint32_t m_field04;
    uint8_t m_pad08[0x30];
    uint32_t m_flags38;
    uint8_t m_pad3c[0x1b4];
    GuiCtrlA();
    ~GuiCtrlA();
    void SetFlag2(bool on) { if (on) m_flags38 |= 2u; else m_flags38 &= ~2u; }
};

struct GuiCtrlB : public GuiControlBase {
    uint8_t m_pad04[0x1d8];
    uint32_t m_flags1dc;
    uint8_t m_pad1e0[0x4c];
    GuiCtrlB();
    ~GuiCtrlB();
};

struct GuiCtrlC : public GuiControlBase {
    GuiCtrlC();
    ~GuiCtrlC();
};

struct GuiRect80 {
    uint8_t m_data[0x54];
    void SetBounds(float a, float b, float c, float d, float e, float f);
};

struct GuiPanelBase {
    virtual void VFunc0();
    uint8_t m_pad04[0x7c];
    GuiRect80 m_rect80;
    GuiPanelBase(void* parent);
    ~GuiPanelBase();
    void LoadLayout(const ResRef16& res);
    void RegisterControl(GuiControlBase* ctrl, const ExoStr& name, int flag);
    void FinalizeControls();
};

struct sub_005499e0 : public GuiPanelBase {
    GuiCtrlA m_ctrl1;
    GuiCtrlA m_ctrl2;
    GuiCtrlA m_ctrl3;
    GuiCtrlB m_ctrl4;
    GuiCtrlB m_ctrl5;
    GuiCtrlC m_ctrl6;
    sub_005499e0(void* parent);
};

sub_005499e0::sub_005499e0(void* parent)
    : GuiPanelBase(parent)
{
    {
        ResRef16 res("res");
        LoadLayout(res);
    }
    {
        ExoStr s("c1");
        RegisterControl(&m_ctrl1, s, 1);
    }
    {
        ExoStr s("c2");
        RegisterControl(&m_ctrl2, s, 1);
    }
    {
        ExoStr s("c4");
        RegisterControl(&m_ctrl4, s, 1);
    }
    m_ctrl4.m_flags1dc &= ~0x20u;
    {
        ExoStr s("c3");
        RegisterControl(&m_ctrl3, s, 1);
    }
    m_ctrl3.VFunc1(&m_ctrl1.m_field04);
    {
        ExoStr s("c6");
        RegisterControl(&m_ctrl6, s, 1);
    }
    FinalizeControls();
    {
        ExoStr txt("txt");
        GuiSubText* sub = m_ctrl1.VFunc16();
        sub->m_text = txt;
    }
    m_rect80.SetBounds(1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    m_ctrl3.SetFlag2(false);
}
