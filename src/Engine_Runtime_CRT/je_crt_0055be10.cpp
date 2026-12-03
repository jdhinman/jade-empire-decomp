// Function: je_crt_0055be10
// Address:  0x0055be10 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:18:29.559Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055be10
/*
 * Notes:
 * Derived UI screen/panel constructor (VA 0x0055BE10, 186 bytes, Engine_Runtime_CRT.cpp) using MSVC __thiscall (1 stack argument, ret 0x4, returning `this` in `eax`). Struct layout: inherits a 0xD4-byte polymorphic base screen (+0x00 vtable pointer, +0x04..+0xD3 base state) and embeds a child UI control object at offset +0xD4. Execution flow: constructs the base class via je_crt_0051d150(parent), updates the vtable pointer at [this+0x00] to the derived vtable, and constructs the embedded +0xD4 control via je_game_00513d20(). It then enters a lexical scope to construct a 16-byte trivially destructible resource reference (je_res_00656c00) and pass it by const reference to je_ui_0051b970() to load the GUI layout, followed by a second lexical scope constructing an 8-byte non-trivially destructible string (je_crt_006534b0) bound to the +0xD4 control via je_crt_0051d3d0(&m_control, str, 1) and destroyed via je_render_005a1a50(). Finally it calls je_crt_0051d390() to finalize layout and je_crt_0051c970(&m_control, 0) to configure the control. ABI/SEH details: /EHsc creates a 0x14-byte local frame holding spilled `this` at FRAME+0x00 and overlapping the two scoped locals at FRAME+0x04, with unwind states 0 (base), 1 (+0xD4 member), and 2 (scoped string) ensuring reverse-order cleanup on exception; disjoint named scopes emit lea+push rather than reusing constructor eax, and 32-bit storage in the 16-byte ref avoids /GS char-buffer cookie emission.
 */

#include "je_common.h"

struct ResRefLocal {
    uint32_t m_resRef[4];
    ResRefLocal(const char *name);
};

struct ExoStringLocal {
    char *m_sString;
    uint32_t m_nBufferLength;
    ExoStringLocal(const char *text);
    ~ExoStringLocal();
};

struct MemberControl {
    uint32_t m_data[4];
    MemberControl();
    ~MemberControl();
};

struct BaseScreen {
    uint32_t m_pad[0x34];
    BaseScreen(void *parent);
    virtual ~BaseScreen();
    void LoadLayout(const ResRefLocal &resRef);
    void BindControl(MemberControl *ctrl, const ExoStringLocal &name, int32_t flag);
    void FinalizeLayout();
    void SetFocusControl(MemberControl *ctrl, int32_t flag);
};

struct sub_0055be10 : public BaseScreen {
    MemberControl m_control;
    sub_0055be10(void *parent);
    virtual ~sub_0055be10();
};

sub_0055be10::sub_0055be10(void *parent)
    : BaseScreen(parent)
    , m_control()
{
    {
        ResRefLocal res("layout");
        LoadLayout(res);
    }
    {
        ExoStringLocal str("control");
        BindControl(&m_control, str, 1);
    }
    FinalizeLayout();
    SetFocusControl(&m_control, 0);
}
