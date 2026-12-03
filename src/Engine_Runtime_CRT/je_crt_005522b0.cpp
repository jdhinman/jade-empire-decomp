// Function: je_crt_005522b0
// Address:  0x005522b0 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:07:50.053Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005522b0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp constructor (VA 0x005522B0, 176 bytes, __thiscall returning this in EAX with ret 0x4) for a derived UI panel class inheriting from a 0xD4-byte polymorphic base class (je_crt_0051d150). Layout and offsets: +0x00 holds the vtable pointer (overwritten with the derived panel vftable immediately after base construction), +0x04..+0xD3 belong to the base panel, and +0xD4 holds an embedded UI control member constructed by je_game_00513d20. ABI and EH codegen rationale: compiled with MSVC .NET 2003 /EHsc /O2 /Oy /GS, the function installs an fs:0x0 SEH frame with a 0x14-byte local frame holding the saved this pointer at [esp+0x00] (4 bytes) and two non-overlapping scoped stack objects overlaid at [esp+0x04] (16 bytes): first a trivial-destructor 16-byte ResRef (je_res_00656c00) passed by const reference to the GUI loader (je_ui_0051b970), then an 8-byte string object (je_crt_006534b0 / dtor je_render_005a1a50) passed with &this->m_control and flag 1 to the control binder (je_crt_0051d3d0), followed by panel finalization (je_crt_0051d390). EH unwind states transition -1 -> 0 after base construction, 0 -> 1 after member +0xD4 construction, 1 -> 2 while the scoped string is live, and 2 -> 1 before its destructor runs. Representing the 16-byte ResRef storage as uint32_t[4] avoids MSVC /GS buffer-cookie insertion (which fires for named char[] locals >= 8 bytes), while keeping both objects as named scoped locals matches the original lea+push addressing rather than compiler-temporary eax forwarding. Edge cases: if any step throws after base or +0xD4 construction, SEH unwinds active subobjects in strict reverse order (scoped string, +0xD4 control, base panel).
 */

#include "je_common.h"

struct ResRefTag {
    uint32_t m_words[4];
    ResRefTag(const char *str);
};

struct ExoStrTag {
    char *m_sString;
    uint32_t m_nBufferLength;
    ExoStrTag(const char *str);
    ~ExoStrTag();
};

struct GuiControl {
    uint32_t m_data;
    GuiControl();
    ~GuiControl();
};

struct BasePanel {
    uint8_t m_pad[0xd0];
    BasePanel(void *owner);
    virtual ~BasePanel();
    void LoadGui(const ResRefTag &resRef);
    void BindControl(GuiControl *ctrl, const ExoStrTag &name, int32_t flag);
    void InitPanel();
};

struct sub_005522b0 : BasePanel {
    GuiControl m_control;
    sub_005522b0(void *owner);
    virtual ~sub_005522b0();
};

sub_005522b0::sub_005522b0(void *owner)
    : BasePanel(owner)
    , m_control()
{
    {
        ResRefTag res("gui_panel");
        LoadGui(res);
    }
    {
        ExoStrTag name("ctrl_name");
        BindControl(&m_control, name, 1);
    }
    InitPanel();
}
