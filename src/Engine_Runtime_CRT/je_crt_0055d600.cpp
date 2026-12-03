// Function: je_crt_0055d600
// Address:  0x0055d600 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:46.251Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055d600
/*
 * Notes:
 * Purpose: Constructor for a derived UI panel class (je_crt_0055d600) in Jade Empire SE. It constructs its polymorphic base panel (je_crt_0051d150) using the single stack argument (parent/owner pointer), installs its derived vftable pointer at offset 0x0, default-constructs an embedded UI control member at offset 0xd4 (je_game_00513d20), loads the panel layout using a 16-byte resource reference constructed from a literal (je_res_00656c00 -> je_ui_0051b970), binds the embedded control at +0xd4 by name using an 8-byte ref-counted/heap string (je_crt_006534b0 -> je_crt_0051d3d0 with flag=1, then destroyed via je_render_005a1a50), and runs final panel setup (je_crt_0051d390) before returning this in eax.
 * 
 * Struct layout & offsets: +0x00 vftable pointer (4 bytes), +0x04..+0xd3 base panel fields (0xd0 bytes, total base size 0xd4), +0xd4 embedded control object (PanelControl, constructed and passed by pointer via preserved edi register).
 * 
 * ABI & codegen rationale: Standard MSVC 2003 __thiscall constructor (ecx=this, 1 stack arg, ret 0x4, returns this in eax) compiled with /EHsc and /GS. The 0x14-byte local frame holds saved this at [esp+0x8] (for EH unwinding) and a shared 16-byte slot at [esp+0xc] reused across two disjoint inner scopes: first the 16-byte ResRef (no destructor, EH state stays 1) and then the 8-byte ExoString (has destructor, advances EH state 1->2->1 via byte writes). Named scoped locals are required so MSVC emits lea+push rather than forwarding ctor return register eax; non-char array storage in ResRef prevents /GS from emitting a stack security cookie.
 * 
 * Edge cases & modding notes: If an exception is thrown during member construction or layout loading, the MSVC /EHsc frame unwinds only already-constructed subobjects (state 0 destroys BasePanel, state 1 also destroys the control at +0xd4, state 2 also destroys the local ExoString). When hooking or extending this panel class, preserve the +0xd4 control offset and the registration order (layout load must precede control binding and finalization).
 */

#include "je_common.h"

struct ResRef16 {
    uint32_t words[4];
    ResRef16(const char* s);
};

struct ExoStr8 {
    char* str;
    uint32_t len;
    ExoStr8(const char* s);
    ~ExoStr8();
};

struct PanelControl {
    PanelControl();
    ~PanelControl();
    uint32_t data;
};

struct BasePanel {
    BasePanel(void* parent);
    virtual ~BasePanel();
    void LoadLayout(const ResRef16& res);
    void BindControl(PanelControl* ctrl, const ExoStr8& name, int flag);
    void Finalize();
    uint8_t pad[0xd0];
};

struct sub_0055d600 : public BasePanel {
    PanelControl m_control;
    sub_0055d600(void* parent);
    virtual ~sub_0055d600();
};

sub_0055d600::sub_0055d600(void* parent)
    : BasePanel(parent), m_control()
{
    {
        ResRef16 res("a");
        LoadLayout(res);
    }
    {
        ExoStr8 name("b");
        BindControl(&m_control, name, 1);
    }
    Finalize();
}
