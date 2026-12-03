// Function: je_crt_00551d20
// Address:  0x00551d20 (1034 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:19:52.818Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00551d20
/*
 * Notes:
 * GUI panel constructor (VA 0x00551D20, 1034 bytes, 264 instructions, Engine_Runtime_CRT.cpp) for a 0x14A0-byte polymorphic UI screen/panel class inheriting from a 0xD4-byte GuiPanelBase (constructed via je_crt_0051d150). Uses standard MSVC .NET 2003 __thiscall constructor ABI (this in ECX, 1 stack argument owner, ret 0x4, returns this in EAX) with /EHsc C++ exception handling (fs:0x0 frame, 0x18-byte local frame, EH states -1 through 0x18).
 * 
 * Object Layout & Offsets:
 * - +0x0000..+0x00D3: GuiPanelBase (vptr overwritten with derived vtable at +0x00, EH state 0)
 * - +0x00D4..+0x00D7: 4-byte helper member (je_crt_00457d30, EH state 1)
 * - +0x00D8..+0x02C7: GuiControlA #0 (0x1F0 B, je_game_00513d20, EH state 2; address cached in EBP)
 * - +0x02C8..+0x04F3: GuiControlB #1 (0x22C B, je_crt_00522080, EH state 3; flag bit 0x20 cleared at +0x4A4 = control +0x1DC)
 * - +0x04F4..+0x06E3: GuiControlA #2 (0x1F0 B, je_game_00513d20, EH state 4)
 * - +0x06E4..+0x06EF & +0x06F0..+0x06FB: Two 12-byte node lists (count, tail, head) whose inline non-throwing default constructors zero all six DWORDs while their out-of-line destructors advance EH states 4->5->6 (MSVC elides intermediate state writes 4 and 5)
 * - +0x06FC, +0x08EC, +0x0ADC, +0x0CCC, +0x0EBC, +0x10AC, +0x129C: Seven 0x1F0-byte GuiControlA controls (#3..#9, EH states 6..0xD)
 * - +0x148C: Pointer to heap-allocated 0x84-byte ResourceTable constructed via operator new (EH state 0xE) taking a 16-byte CResRef by value (implicitly constructed in place on the outgoing stack via je_res_00656c00) and flag 0, followed by Initialize() (je_res_00659a70)
 * - +0x1490..+0x149F: Four zero-initialized DWORDs (+0x1494..+0x149C initialized as an inline 3-DWORD subobject prior to operator new, +0x1490 zeroed in body)
 * 
 * Behavior, Codegen & Edge Cases:
 * After allocating and initializing the resource table, the constructor loads its GUI layout via a temporary 16-byte ResRefObj (je_ui_0051b970) and binds all 10 member controls via je_crt_0051d3d0 using implicit 12-byte ExoStrObj temporaries (je_crt_006534b0 / je_render_005a1a50, EH states 0x0F..0x18) that overlap the 16-byte ResRefObj stack slot at [esp+0x18] without triggering MSVC 7.1's 8-byte stack-realignment prologue. Control #1 has bit 0x20 cleared at +0x4A4 immediately after binding, and control #3 (+0x6FC) is bound before control #2 (+0x4F4). Finally it invokes post-bind setup, registers event callback ID 6 with this, runs two setup passes, asserts at source line 0x72B (1835) through [g_pAssertSystem+0x8] if m_list1.m_count (+0x6E4) <= 0, and selects m_list1.m_head (+0x6EC) with flag 0. Note that if operator new fails and returns NULL, Initialize() at +0x148C is still called with ECX=0 (matching original game behavior); similarly, if m_list1.m_count <= 0, execution continues past the assertion logger into SelectNode(m_list1.m_head, 0).
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char* file, const char* expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger* logger;
};

extern AssertSystem* g_pAssertSystem;
extern const char g_szAssertFile[];
extern const char g_szResLoader[];
extern const char g_szPanelRes[];
extern const char g_szCtrl0[];
extern const char g_szCtrl1[];
extern const char g_szCtrl2[];
extern const char g_szCtrl3[];
extern const char g_szCtrl4[];
extern const char g_szCtrl5[];
extern const char g_szCtrl6[];
extern const char g_szCtrl7[];
extern const char g_szCtrl8[];
extern const char g_szCtrl9[];
extern void OnPanelCallback(void*);

struct ResRefObj : public CResRef {
    ResRefObj(const char* name);
};

struct ExoStrObj {
    char* m_sString;
    uint32_t m_nLength;
    uint32_t m_nCapacity;
    ExoStrObj(const char* text);
    ~ExoStrObj();
};

struct ResourceTable {
    uint8_t m_data[0x84];
    ResourceTable(ResRefObj resRef, int32_t flags);
    void Initialize();
};

struct GuiControlBase {
};

struct GuiMemberD4 {
    uint32_t m_value;
    GuiMemberD4();
    ~GuiMemberD4();
};

struct GuiControlA : public GuiControlBase {
    uint8_t m_data[0x1f0];
    GuiControlA();
    ~GuiControlA();
};

struct GuiControlB : public GuiControlBase {
    uint8_t m_pad000[0x1dc];
    uint32_t m_flags;
    uint8_t m_pad1e0[0x4c];
    GuiControlB();
    ~GuiControlB();
};

struct GuiNodeList {
    int32_t m_count;
    void* m_tail;
    void* m_head;
    GuiNodeList() : m_count(0), m_tail(0), m_head(0) {}
    ~GuiNodeList();
};

struct GuiPanelBase {
    uint8_t m_baseData[0xd0];
    GuiPanelBase(void* owner);
    virtual ~GuiPanelBase();
    void LoadLayout(const ResRefObj& resRef);
    void BindControl(GuiControlBase* ctrl, const ExoStrObj& name, int32_t flag);
    void PostBindInit();
    void RegisterCallback(int32_t eventId, void* target, void (*cb)(void*));
    void SetupPhase1();
    void SetupPhase2();
    void SelectNode(void* node, int32_t flag);
};

struct sub_00551d20 : public GuiPanelBase {
    GuiMemberD4 m_memberD4;
    GuiControlA m_ctrl0;
    GuiControlB m_ctrl1;
    GuiControlA m_ctrl2;
    GuiNodeList m_list1;
    GuiNodeList m_list2;
    GuiControlA m_ctrl3;
    GuiControlA m_ctrl4;
    GuiControlA m_ctrl5;
    GuiControlA m_ctrl6;
    GuiControlA m_ctrl7;
    GuiControlA m_ctrl8;
    GuiControlA m_ctrl9;
    ResourceTable* m_pResourceTable;
    uint32_t m_field1490;
    struct TripleZero {
        uint32_t a, b, c;
        TripleZero() : a(0), b(0), c(0) {}
    } m_triple1494;

    sub_00551d20(void* owner);
    virtual ~sub_00551d20();
};

sub_00551d20::sub_00551d20(void* owner)
    : GuiPanelBase(owner)
{
    m_field1490 = 0;
    m_pResourceTable = new ResourceTable(g_szResLoader, 0);
    m_pResourceTable->Initialize();

    LoadLayout(g_szPanelRes);

    BindControl(&m_ctrl0, g_szCtrl0, 1);
    BindControl(&m_ctrl1, g_szCtrl1, 1);
    m_ctrl1.m_flags &= ~0x20u;
    BindControl(&m_ctrl3, g_szCtrl2, 1);
    BindControl(&m_ctrl2, g_szCtrl3, 1);
    BindControl(&m_ctrl4, g_szCtrl4, 1);
    BindControl(&m_ctrl5, g_szCtrl5, 1);
    BindControl(&m_ctrl6, g_szCtrl6, 1);
    BindControl(&m_ctrl7, g_szCtrl7, 1);
    BindControl(&m_ctrl8, g_szCtrl8, 1);
    BindControl(&m_ctrl9, g_szCtrl9, 1);

    PostBindInit();
    RegisterCallback(6, this, &OnPanelCallback);
    SetupPhase1();
    SetupPhase2();

    if (m_list1.m_count <= 0) {
        g_pAssertSystem->logger->Report(0x72b, g_szAssertFile, 0);
    }
    SelectNode(m_list1.m_head, 0);
}
