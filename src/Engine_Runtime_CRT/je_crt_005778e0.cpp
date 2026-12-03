// Function: je_crt_005778e0
// Address:  0x005778e0 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:42.827Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005778e0
/*
 * Notes:
 * Derived GUI panel __thiscall constructor (VA 0x005778E0, 176 bytes, ret 0x4, returns this in eax) in Engine_Runtime_CRT.cpp. Struct layout: +0x00 holds the polymorphic vftable pointer (set to the derived vtable immediately after base construction and before member construction); +0x04..+0xD3 is the 0xD0-byte base panel state constructed by je_crt_0051d150(parent); +0xD4 holds an embedded control subobject constructed by je_game_00513d20() with a non-trivial destructor. The constructor body loads a GUI layout resource via je_ui_0051b970 using an implicit 16-byte CResRef temporary (je_res_00656c00, trivial destructor), binds the +0xD4 control by name with flag 1 via je_crt_0051d3d0 using an implicit 8-byte CExoString temporary (je_crt_006534b0 / je_render_005a1a50), and finishes setup via je_crt_0051d390(). ABI/codegen rationale: MSVC 2003 /EHsc allocates a 0x14-byte local frame (4-byte spilled this for EH unwinding plus a 16-byte temporary slot shared between the sequential ResRef and ExoString temporaries). Implicit conversion from const char* to const T& prevents eax-reuse of constructor return values and emits exact lea+push sequences, while non-char fields avoid /GS security cookie insertion. Exception safety: fs:0x0 EH states transition -1->0 (base live), 0->1 (+0xD4 live), 1->2 (string temp live), and 2->1 (string temp destroyed) so any throw unwinds constructed members in strict reverse order.
 */

#include "je_common.h"

struct GuiResRef {
    GuiResRef(const char* name);
    uint32_t m_w0;
    uint32_t m_w1;
    uint32_t m_w2;
    uint32_t m_w3;
};

struct GuiString {
    GuiString(const char* text);
    ~GuiString();
    char* m_str;
    uint32_t m_len;
};

struct PanelControl {
    PanelControl();
    ~PanelControl();
    uint32_t m_data;
};

class BaseGuiPanel {
public:
    BaseGuiPanel(void* parent);
    virtual ~BaseGuiPanel();
    void LoadLayout(const GuiResRef& resRef);
    void BindControl(PanelControl* ctrl, const GuiString& name, int flag);
    void PostInit();
    uint8_t m_basePad[0xd0];
};

class sub_005778e0 : public BaseGuiPanel {
public:
    sub_005778e0(void* parent);
    virtual ~sub_005778e0();
    PanelControl m_control;
};

sub_005778e0::sub_005778e0(void* parent)
    : BaseGuiPanel(parent)
    , m_control()
{
    LoadLayout("layout");
    BindControl(&m_control, "control", 1);
    PostInit();
}
