// Function: je_crt_00530d00
// Address:  0x00530d00 (1309 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:12:12.948Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00530d00
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall derived UI panel constructor (VA 0x00530D00, 1309 bytes, 2 stack args, ret 0x8, returns this in EAX) constructing a 0x1778+-byte polymorphic GUI screen derived from a 0xD4-byte base panel (je_crt_0051d150). Struct layout & offsets: +0x00 vtable pointer (overwritten after base ctor), +0x28 host/manager pointer (vtable slot +0x00 queried with resource/StrRef ID 0x1FCE0 = 130272 and activated), +0xD4/+0x2C4/+0x4B4 three 0x1F0-byte WidgetA controls (je_game_00513d20; m_wA1 has a nested sub-object at +0x1B8, i.e. this+0x47C, initialized with arg2), +0x6A4/+0x968/+0xC2C/+0xEF0/+0x11B4/+0x1478 six 0x2C4-byte WidgetB controls (je_crt_00517ef0), +0x173C and +0x1748 two 12-byte string members (je_crt_00653480), +0x1754..+0x176C seven 32-bit state fields zero-initialized in body order (+0x1760,+0x175C,+0x1758,+0x1754,+0x1764,+0x1768,+0x176C), +0x1770 enable flag set to 1 (guarded before registering event 0x0C), and +0x1774 trailing member (je_game_00680950). ABI & codegen rationale: under MSVC .NET 2003 /O2 /EHsc, a standard fs:0x0 SEH frame with 0x20-byte local frame holds saved this ([esp+0x10]), a reused 16-byte temporary slot ([esp+0x14]) for the implicit ResRef16 (je_res_00656c00) and seven implicit ExoString12 (je_crt_006534b0) control names, and an unused 12-byte local string ([esp+0x24], EH state 0x0D..0x0C). Using implicit const char* conversions for LoadLayout and BindControl causes MSVC 7.1 to materialize each temporary at [esp+0x14] and reload its address via lea+push rather than reusing constructor return EAX, matching all 355/355 instructions and register assignments (edi=+0x6A4, ebp=+0xC2C, ebx=+0xEF0). Edge cases: because LoadLayout and earlier RegisterCallback calls are opaque and receive this, MSVC reloads [esi+0x1770] before event 0x0C; if any member or temporary constructor throws, EH states 0x00..0x14 unwind constructed members and temporaries in exact reverse order.
 */

#include "je_common.h"

typedef void (*UiCallback)();

extern void cb_01();
extern void cb_02();
extern void cb_03();
extern void cb_04();
extern void cb_05();
extern void cb_06();
extern void cb_07();
extern void cb_08();
extern void cb_09();
extern void cb_10();
extern void cb_11();
extern void cb_12();
extern void cb_13();
extern void cb_14();
extern void cb_15();
extern void cb_16();
extern void cb_17();
extern void cb_18();
extern void cb_19();
extern void cb_20();
extern void cb_21();
extern void cb_22();
extern void cb_23();
extern void cb_24();
extern void cb_25();
extern void cb_26();
extern void cb_27();
extern void cb_28();
extern void cb_29();
extern void cb_30();
extern void cb_31();

struct ExoString12 {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    ExoString12();
    ExoString12(const char* s);
    ~ExoString12();
};

struct ResRef16 {
    char m_resRef[16];
    ResRef16(const char* s);
};

struct SubTarget {
    void Activate();
};

struct ResourceHost {
    virtual SubTarget* GetEntry(int32_t id);
};

struct SubProp {
    uint8_t m_pad[0x38];
    void SetParam(int32_t val);
};

struct WidgetA {
    uint8_t m_pad00[0x1b8];
    SubProp m_sub1b8;
    WidgetA();
    ~WidgetA();
    void RegisterCallback(int32_t eventId, void* target, UiCallback cb);
};

struct WidgetB {
    uint8_t m_pad00[0x2c4];
    WidgetB();
    ~WidgetB();
    void RegisterCallback(int32_t eventId, void* target, UiCallback cb);
};

struct TailMember {
    uint32_t m_data;
    TailMember();
    ~TailMember();
};

struct GuiPanelBase {
    uint8_t m_pad04[0x24];
    ResourceHost* m_pHost;
    uint8_t m_pad2c[0xa8];

    GuiPanelBase(void* pArg);
    virtual ~GuiPanelBase();

    void LoadLayout(const ResRef16& res);
    void RegisterCallback(int32_t eventId, void* target, UiCallback cb);
    void BindControl(void* ctrl, const ExoString12& name, int32_t flag);
    void UpdatePanel();
    void SetFocusControl(void* ctrl, int32_t flag);
};

struct sub_00530d00 : public GuiPanelBase {
    WidgetA m_wA0;
    WidgetA m_wA1;
    WidgetA m_wA2;
    WidgetB m_wB0;
    WidgetB m_wB1;
    WidgetB m_wB2;
    WidgetB m_wB3;
    WidgetB m_wB4;
    WidgetB m_wB5;
    ExoString12 m_str0;
    ExoString12 m_str1;
    int32_t m_field1754;
    int32_t m_field1758;
    int32_t m_field175c;
    int32_t m_field1760;
    int32_t m_field1764;
    int32_t m_field1768;
    int32_t m_field176c;
    int32_t m_field1770;
    TailMember m_tail;

    sub_00530d00(void* pArg1, int32_t nArg2);
    virtual ~sub_00530d00();
};

sub_00530d00::sub_00530d00(void* pArg1, int32_t nArg2)
    : GuiPanelBase(pArg1)
    , m_wA0()
    , m_wA1()
    , m_wA2()
    , m_wB0()
    , m_wB1()
    , m_wB2()
    , m_wB3()
    , m_wB4()
    , m_wB5()
    , m_str0()
    , m_str1()
    , m_tail()
{
    ExoString12 localUnused;
    m_field1760 = 0;
    m_field175c = 0;
    m_field1758 = 0;
    m_field1754 = 0;
    m_field1764 = 0;
    m_field1768 = 0;
    m_field176c = 0;
    m_field1770 = 1;

    LoadLayout("layout_gui");

    RegisterCallback(0x6, this, cb_01);
    RegisterCallback(0x7, this, cb_02);
    RegisterCallback(0xb, this, cb_03);
    if (m_field1770 != 0) {
        RegisterCallback(0xc, this, cb_04);
    }
    RegisterCallback(0x14, this, cb_05);
    RegisterCallback(0x18, this, cb_06);

    BindControl(&m_wB5, "ctrl_b5", 1);
    RegisterCallback(0x25, this, cb_07);
    m_wB5.RegisterCallback(0x5, this, cb_08);
    m_wB5.RegisterCallback(0x29, this, cb_09);
    m_wB5.RegisterCallback(0x1d, this, cb_10);
    m_wB5.RegisterCallback(0x1e, this, cb_11);

    m_pHost->GetEntry(0x1fce0)->Activate();

    BindControl(&m_wA1, "ctrl_a1", 1);
    m_wA1.m_sub1b8.SetParam(nArg2);
    BindControl(&m_wA2, "ctrl_a2", 1);

    BindControl(&m_wB0, "ctrl_b0", 1);
    m_wB0.RegisterCallback(0x5, this, cb_12);
    m_wB0.RegisterCallback(0x9, this, cb_13);

    BindControl(&m_wB3, "ctrl_b3", 1);
    m_wB3.RegisterCallback(0x5, this, cb_14);
    m_wB3.RegisterCallback(0x9, this, cb_15);

    BindControl(&m_wB4, "ctrl_b4", 1);
    m_wB4.RegisterCallback(0x5, this, cb_16);
    m_wB4.RegisterCallback(0x9, this, cb_17);

    BindControl(&m_wB2, "ctrl_b2", 1);
    m_wB2.RegisterCallback(0x5, this, cb_18);
    m_wB2.RegisterCallback(0x9, this, cb_19);

    m_wB0.RegisterCallback(0x29, this, cb_20);
    m_wB3.RegisterCallback(0x29, this, cb_21);
    m_wB4.RegisterCallback(0x29, this, cb_22);
    m_wB2.RegisterCallback(0x29, this, cb_23);

    m_wB0.RegisterCallback(0x1d, this, cb_24);
    m_wB2.RegisterCallback(0x1d, this, cb_25);
    m_wB3.RegisterCallback(0x1d, this, cb_26);
    m_wB4.RegisterCallback(0x1d, this, cb_27);

    m_wB0.RegisterCallback(0x1e, this, cb_28);
    m_wB2.RegisterCallback(0x1e, this, cb_29);
    m_wB3.RegisterCallback(0x1e, this, cb_30);
    m_wB4.RegisterCallback(0x1e, this, cb_31);

    UpdatePanel();
    SetFocusControl(&m_wB0, 0);
}
