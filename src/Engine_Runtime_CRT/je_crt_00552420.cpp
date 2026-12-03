// Function: je_crt_00552420
// Address:  0x00552420 (607 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:05:58.777Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00552420
/*
 * Notes:
 * Function sub_00552420 (VA 0x00552420, 607 bytes, __thiscall returning this in EAX with callee stack cleanup ret 0x4) is the C++ constructor of a derived Jade Empire GUI panel class. Object layout: offset +0x000..+0x0D3 is the 0xd4-byte polymorphic base class GuiPanelBase (vtable installed at [this+0x0] immediately after base construction, EH state 0); +0x0D4 (size 0x4) is a non-trivial handle/state wrapper (EH state 1); +0x0D8 (size 0x54C) is the primary list/container control cached in EDI (EH state 2); and +0x624, +0x814, +0xA04, +0xBF4, +0xDE4 are five 0x1F0-byte sibling UI controls (EH states 3 through 7, with +0x624 cached in EBP and state byte 7 kept in BL). In the constructor body, the panel loads its GUI layout via an implicit const char* conversion to a 16-byte ResRef (no destructor), then binds all six child controls using implicit const char* conversions to a 12-byte non-trivially destructible string type (EH states 8 through 13, each unwound back to state 7 via BL). Crucially for MSVC .NET 2003 (/O2 /Oy /EHsc) codegen: implicit const char* conversion forces lea reg,[esp+0x18]; push reg instead of reusing ctor EAX, and the 12-byte string representation (buffer pointer, length, capacity) shares the 16-byte temporary overlay slot at [esp+0x14] without triggering VC7.1's 8-byte stack alignment prologue (and esp,-8) or /GS buffer cookies. Finally, it registers four callbacks for event IDs 0x5, 0x6, 0x23, and 0x25 targeting this, invokes a zero-argument refresh/populate method, and focuses the +0x0D8 control with flag 0. Edge cases: any exception thrown during subobject construction or control binding unwinds previously constructed subobjects and active string temporaries in reverse order via fs:0x0 SEH states 0..13.
 */

#include "je_common.h"

struct UiResRef {
    uint32_t m_resRef[4];
    UiResRef(const char* name);
};

struct UiString {
    char* m_data;
    uint32_t m_length;
    uint32_t m_capacity;
    UiString(const char* text);
    ~UiString();
};

struct PanelStateHandle {
    void* m_ptr;
    PanelStateHandle();
    ~PanelStateHandle();
};

struct UiListBox {
    uint8_t m_data[0x54c];
    UiListBox();
    ~UiListBox();
};

struct UiButton {
    uint8_t m_data[0x1f0];
    UiButton();
    ~UiButton();
};

typedef void (*PanelEventHandler)();

extern void OnPanelEvent5();
extern void OnPanelEvent6();
extern void OnPanelEvent35();
extern void OnPanelEvent37();

class GuiPanelBase {
public:
    uint8_t m_baseData[0xd0];

    GuiPanelBase(void* owner);
    virtual ~GuiPanelBase();

    void LoadLayout(const UiResRef& resRef);
    void BindControl(void* control, const UiString& name, int flag);
    void RegisterHandler(int eventId, void* target, PanelEventHandler handler);
    void RefreshLayout();
    void SetFocusControl(void* control, int flag);
};

class sub_00552420 : public GuiPanelBase {
public:
    PanelStateHandle m_stateHandle;
    UiListBox m_listBox;
    UiButton m_button0;
    UiButton m_button1;
    UiButton m_button2;
    UiButton m_button3;
    UiButton m_button4;

    sub_00552420(void* owner);
    virtual ~sub_00552420();
};

sub_00552420::sub_00552420(void* owner)
    : GuiPanelBase(owner)
{
    LoadLayout("panel_layout");
    BindControl(&m_listBox, "ctrl_list", 1);
    BindControl(&m_button0, "ctrl_btn0", 1);
    BindControl(&m_button1, "ctrl_btn1", 1);
    BindControl(&m_button2, "ctrl_btn2", 1);
    BindControl(&m_button3, "ctrl_btn3", 1);
    BindControl(&m_button4, "ctrl_btn4", 1);
    RegisterHandler(5, this, OnPanelEvent5);
    RegisterHandler(6, this, OnPanelEvent6);
    RegisterHandler(0x23, this, OnPanelEvent35);
    RegisterHandler(0x25, this, OnPanelEvent37);
    RefreshLayout();
    SetFocusControl(&m_listBox, 0);
}
