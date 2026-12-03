// Function: je_crt_0053ac50
// Address:  0x0053ac50 (5674 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T17:54:50.456Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053ac50
/*
 * Notes:
 * GuiCharGenAttrPanel::GuiCharGenAttrPanel(void* mgr) (__thiscall, 5,674 bytes, 1,460 instructions, ret 0x4) constructs the character-creation attribute allocation screen derived from GuiPanelBase. Member layout spans 0x5c5c bytes: a 0x9c-byte header/container control at +0xdc, 35 0x1f0-byte label/button controls, 8 0x22c-byte slider/bar controls (+0x37c0..+0x3c18 and +0x5120..+0x59d0), a 0x54c-byte composite control at +0x4224, two 12-byte strings (+0x5c18, +0x5c28), and three 12-byte dynamic arrays (+0x5c34, +0x5c40, +0x5c4c). Starting attribute values are hardcoded in the initializer list: Body/Mind/Spirit (+0x5c08, +0x5c0c, +0x5c10) each default to 2, and unspent points (+0x5c14) default to 4; slider maximums are set to 6 via SetMax(6). Modders rebalancing character-creation starting stats, point pools, or slider caps can patch these constants directly. Screen layout coordinates are loaded from a 25-row 2DA table (allocated via TwoDaLoader, 0x84 bytes) into the array at +0x5c4c (24-byte LayoutRect entries reading columns 1-4 for x, y, w, h), with three stat controls (+0x16d0, +0x18c0, +0x1ab0) offset vertically by -22 pixels (0x16) from rows 6, 8, and 10. It binds 45 named GUI controls from the panel layout resource, clears bit 1 of control +0x4034 flags (+0x406c &= ~2), registers 10 UI event callbacks (IDs 5, 9, 6, 7, 25, 13, 18, 22, 26, 14), fetches localized format string 0x927 from the string table to format the remaining-points label (+0x31b8), sets control +0x178 text to StrRef 0xab84, configures animation timelines on controls +0xdc, +0x368, +0x558, +0x3e44, and +0x4224, and initializes six numeric attribute readouts (+0x2048, +0x1e58, +0x2238, +0x29f8, +0x2be8, +0x2dd8).
 */

#include "je_common.h"

struct GuiStr16 {
    uint32_t d[4];
    GuiStr16();
    ~GuiStr16();
};

struct GuiString {
    char* m_data;
    int32_t m_len;
    int32_t m_cap;

    GuiString();
    GuiString(const char* s);
    GuiString(int32_t val);
    ~GuiString();
    GuiString& operator=(const GuiStr16& rhs);
    const char* CStr() const;
};

extern "C" void FormatGuiStr(GuiString* dst, const char* fmt, ...);

struct GuiResRef {
    uint32_t m_name[4];
    GuiResRef(const char* s);
};

struct Rect4 {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
    Rect4(int32_t ax, int32_t ay, int32_t aw, int32_t ah) : x(ax), y(ay), w(aw), h(ah) {}
};

struct LayoutRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
    int32_t f10;
    int32_t f14;
};

struct LogSink {
    void Log(int32_t line, const char* file, const char* msg);
};

struct LogHolder {
    uint8_t pad[8];
    LogSink* m_sink;
    uint32_t pad_0c;
    struct StrTable* m_strTable;
};

struct StrTable {
    uint8_t pad[0xc];
    uint8_t m_flag0c;
    void GetString(int32_t strRef, GuiStr16* out, int32_t gender, int32_t flag);
};

extern LogHolder* g_logHolder;

template <typename T>
struct GuiArray {
    int32_t m_len;
    int32_t m_cap;
    T* m_data;

    GuiArray() : m_len(0), m_cap(0), m_data(0) {}
    ~GuiArray();
    void Allocate(int32_t n);
    T& operator[](int32_t i) {
        if (i < 0 || i >= m_len) {
            g_logHolder->m_sink->Log(0x72b, "array.h", 0);
        }
        return m_data[i];
    }
};

struct TwoDaLoader {
    uint8_t pad[0x80];
    TwoDaLoader(GuiResRef res, int32_t flag);
    virtual ~TwoDaLoader();
    void Load();
    void GetInt(int32_t row, int32_t col, int32_t* out);
};

struct GuiTextSub {
    void SetText(const GuiString* s);
    void SetStrRef(int32_t strRef);
};

struct GuiAnimSub {
    void SetAnim(float a, int32_t b, float c, int32_t d, int32_t e, int32_t f);
    void SetAnimRect(const LayoutRect* r0, const LayoutRect* r1, int32_t a, int32_t b, int32_t c);
};

struct GuiTooltipTarget {
    void SetTooltip(const GuiString* s);
};

struct GuiCtrl9C {
    virtual void V00();
    virtual void SetRect(const Rect4* r);
    uint8_t pad_04[0x50];
    GuiAnimSub m_anim; // +0x54 (0xdc + 0x54 = 0x130)
    uint8_t pad_55[0x43];
    GuiTooltipTarget* m_tip; // +0x98 (0xdc + 0x98 = 0x174)
    GuiCtrl9C();
    ~GuiCtrl9C();
};

struct GuiCtrl1F0 {
    virtual void V00();
    virtual void SetRect(const Rect4* r);
    uint8_t pad_04[0x34];
    uint32_t m_flags38;
    uint8_t pad_3c[0x18];
    GuiAnimSub m_anim; // +0x54 (0x368+0x54=0x3bc, 0x558+0x54=0x5ac, 0x3e44+0x54=0x3e98)
    uint8_t pad_55[0x163];
    GuiTextSub m_text; // +0x1b8 (0x1e90+0x1b8=0x2048? wait 0x1ca0+0x1b8=0x1e58, 0x1e90+0x1b8=0x2048, 0x2080+0x1b8=0x2238, 0x3000+0x1b8=0x31b8!)
    uint8_t pad_1b9[0x37];
    GuiCtrl1F0();
    ~GuiCtrl1F0();
};

struct GuiCtrl22C {
    uint8_t pad[0x22c];
    GuiCtrl22C();
    ~GuiCtrl22C();
    void SetMax(int32_t maxVal);
    void SetValue(int32_t val, int32_t notify);
};

struct GuiCtrl54C {
    uint8_t pad_00[0x54];
    GuiAnimSub m_anim; // +0x54 (0x4224 + 0x54 = 0x4278)
    uint8_t pad_55[0x4f7];
    GuiCtrl54C();
    ~GuiCtrl54C();
};

extern "C" void OnCb0();
extern "C" void OnCb1();
extern "C" void OnCb2();
extern "C" void OnCb3();
extern "C" void OnCb4();
extern "C" void OnCb5();
extern "C" void OnCb6();
extern "C" void OnCb7();
extern "C" void OnCb8();
extern "C" void OnCb9();

struct GuiPanelBase {
    uint8_t pad_00[0xd0];
    int32_t m_d4;
    uint8_t pad_d8[0x4];
    GuiPanelBase(void* mgr);
    virtual ~GuiPanelBase();
    void LoadGui(const GuiResRef* res);
    void BindControl(void* ctrl, const GuiString* name, int32_t flag);
    void RegisterCallback(int32_t id, void* obj, void (*fn)());
    void InitControls();
    void SetFocusCtrl(void* ctrl, int32_t flag);
    void UpdateState();
    void SetFlag(int32_t a, int32_t b);
    void Refresh();
    void SetActiveCtrl(void* ctrl);
    void Finalize();
    void SetMode(int32_t a, int32_t b);
};

struct GuiCharGenAttrPanel : public GuiPanelBase {
    GuiCtrl9C m_00dc;
    GuiCtrl1F0 m_0178;
    GuiCtrl1F0 m_0368;
    GuiCtrl1F0 m_0558;
    GuiCtrl1F0 m_0748;
    GuiCtrl1F0 m_0938;
    GuiCtrl1F0 m_0b28;
    GuiCtrl1F0 m_0d18;
    GuiCtrl1F0 m_0f08;
    GuiCtrl1F0 m_10f8;
    GuiCtrl1F0 m_12e8;
    GuiCtrl1F0 m_14d8;
    int32_t m_16c8;
    int32_t m_16cc;
    GuiCtrl1F0 m_16d0;
    GuiCtrl1F0 m_18c0;
    GuiCtrl1F0 m_1ab0;
    GuiCtrl1F0 m_1ca0;
    GuiCtrl1F0 m_1e90;
    GuiCtrl1F0 m_2080;
    GuiCtrl1F0 m_2270;
    GuiCtrl1F0 m_2460;
    GuiCtrl1F0 m_2650;
    GuiCtrl1F0 m_2840;
    GuiCtrl1F0 m_2a30;
    GuiCtrl1F0 m_2c20;
    GuiCtrl1F0 m_2e10;
    GuiCtrl1F0 m_3000;
    GuiCtrl1F0 m_31f0;
    GuiCtrl1F0 m_33e0;
    GuiCtrl1F0 m_35d0;
    GuiCtrl22C m_37c0;
    GuiCtrl22C m_39ec;
    GuiCtrl22C m_3c18;
    GuiCtrl1F0 m_3e44;
    GuiCtrl1F0 m_4034;
    GuiCtrl54C m_4224;
    GuiCtrl1F0 m_4770;
    GuiCtrl1F0 m_4960;
    GuiCtrl1F0 m_4b50;
    GuiCtrl1F0 m_4d40;
    GuiCtrl1F0 m_4f30;
    GuiCtrl22C m_5120;
    GuiCtrl22C m_534c;
    GuiCtrl22C m_5578;
    GuiCtrl22C m_57a4;
    GuiCtrl22C m_59d0;
    int32_t m_5bfc;
    int32_t m_5c00;
    int32_t m_5c04;
    int32_t m_5c08;
    int32_t m_5c0c;
    int32_t m_5c10;
    int32_t m_5c14;
    GuiString m_5c18;
    int32_t m_5c24;
    GuiString m_5c28;
    GuiArray<int32_t> m_5c34;
    GuiArray<int32_t> m_5c40;
    GuiArray<LayoutRect> m_5c4c;
    int32_t m_5c58;

    GuiCharGenAttrPanel(void* mgr);
};

GuiCharGenAttrPanel::GuiCharGenAttrPanel(void* mgr)
    : GuiPanelBase(mgr),
      m_16c8(0),
      m_16cc(-1),
      m_5bfc(0),
      m_5c04(0),
      m_5c08(2),
      m_5c0c(2),
      m_5c10(2),
      m_5c14(4),
      m_5c24(0)
{
    m_5c00 = 0;
    TwoDaLoader* tda = new TwoDaLoader("layout2da", 0);
    tda->Load();
    m_5c4c.Allocate(25);
    m_5c4c.m_len = 25;
    for (int32_t i = 0; i < 25; ++i) {
        tda->GetInt(i, 1, &m_5c4c[i].x);
        tda->GetInt(i, 2, &m_5c4c[i].y);
        tda->GetInt(i, 3, &m_5c4c[i].w);
        tda->GetInt(i, 4, &m_5c4c[i].h);
        m_5c4c[i].f10 = 0;
        m_5c4c[i].f14 = 0;
    }
    if (tda != 0) {
        delete tda;
    }

    { GuiResRef guiRes("panelgui"); LoadGui(&guiRes); }

    { GuiString s("c0"); BindControl(&m_00dc, &s, 1); }
    { GuiString s("c1"); BindControl(&m_0178, &s, 1); }
    { GuiString s("c2"); BindControl(&m_0368, &s, 1); }
    { GuiString s("c3"); BindControl(&m_0558, &s, 1); }
    { GuiString s("c4"); BindControl(&m_33e0, &s, 1); }
    { GuiString s("c5"); BindControl(&m_35d0, &s, 1); }
    { GuiString s("c6"); BindControl(&m_0748, &s, 1); }
    { GuiString s("c7"); BindControl(&m_0938, &s, 1); }
    { GuiString s("c8"); BindControl(&m_0b28, &s, 1); }
    { GuiString s("c9"); BindControl(&m_0d18, &s, 1); }
    { GuiString s("c10"); BindControl(&m_0f08, &s, 1); }
    { GuiString s("c11"); BindControl(&m_10f8, &s, 1); }
    { GuiString s("c12"); BindControl(&m_12e8, &s, 1); }
    { GuiString s("c13"); BindControl(&m_14d8, &s, 1); }
    { GuiString s("c14"); BindControl(&m_2e10, &s, 1); }
    { GuiString s("c15"); BindControl(&m_16d0, &s, 1); }
    { GuiString s("c16"); BindControl(&m_18c0, &s, 1); }
    { GuiString s("c17"); BindControl(&m_1ab0, &s, 1); }
    { GuiString s("c18"); BindControl(&m_3000, &s, 1); }
    { GuiString s("c19"); BindControl(&m_31f0, &s, 1); }
    { GuiString s("c20"); BindControl(&m_37c0, &s, 1); }
    { GuiString s("c21"); BindControl(&m_39ec, &s, 1); }
    { GuiString s("c22"); BindControl(&m_3c18, &s, 1); }
    { GuiString s("c23"); BindControl(&m_1ca0, &s, 1); }
    { GuiString s("c24"); BindControl(&m_1e90, &s, 1); }
    { GuiString s("c25"); BindControl(&m_2080, &s, 1); }
    { GuiString s("c26"); BindControl(&m_2270, &s, 1); }
    { GuiString s("c27"); BindControl(&m_2460, &s, 1); }
    { GuiString s("c28"); BindControl(&m_2650, &s, 1); }
    { GuiString s("c29"); BindControl(&m_2840, &s, 1); }
    { GuiString s("c30"); BindControl(&m_2a30, &s, 1); }
    { GuiString s("c31"); BindControl(&m_2c20, &s, 1); }
    { GuiString s("c32"); BindControl(&m_3e44, &s, 1); }
    { GuiString s("c33"); BindControl(&m_4034, &s, 1); }
    { GuiString s("c34"); BindControl(&m_4224, &s, 1); }
    m_4034.m_flags38 &= ~2;
    { GuiString s("c35"); BindControl(&m_4770, &s, 1); }
    { GuiString s("c36"); BindControl(&m_4960, &s, 1); }
    { GuiString s("c37"); BindControl(&m_4b50, &s, 1); }
    { GuiString s("c38"); BindControl(&m_4d40, &s, 1); }
    { GuiString s("c39"); BindControl(&m_4f30, &s, 1); }
    { GuiString s("c40"); BindControl(&m_5120, &s, 1); }
    { GuiString s("c41"); BindControl(&m_534c, &s, 1); }
    { GuiString s("c42"); BindControl(&m_5578, &s, 1); }
    { GuiString s("c43"); BindControl(&m_57a4, &s, 1); }
    { GuiString s("c44"); BindControl(&m_59d0, &s, 1); }

    RegisterCallback(5, this, &OnCb0);
    RegisterCallback(9, this, &OnCb1);
    RegisterCallback(6, this, &OnCb2);
    RegisterCallback(7, this, &OnCb3);
    RegisterCallback(25, this, &OnCb4);
    RegisterCallback(13, this, &OnCb5);
    RegisterCallback(18, this, &OnCb6);
    RegisterCallback(22, this, &OnCb7);
    RegisterCallback(26, this, &OnCb8);
    RegisterCallback(14, this, &OnCb9);

    InitControls();

    GuiStr16 str1;
    StrTable* st = g_logHolder->m_strTable;
    st->m_flag0c = 0;
    st->GetString(0x927, &str1, 0, 1);
    m_5c18 = str1;

    m_00dc.SetRect((const Rect4*)&m_5c4c[0]);
    m_0368.SetRect((const Rect4*)&m_5c4c[2]);
    m_0558.SetRect((const Rect4*)&m_5c4c[4]);
    m_3000.SetRect((const Rect4*)&m_5c4c[12]);

    m_16d0.SetRect(&Rect4(m_5c4c[6].x, m_5c4c[6].y - 0x16, m_5c4c[6].w, m_5c4c[6].h));
    m_18c0.SetRect(&Rect4(m_5c4c[8].x, m_5c4c[8].y - 0x16, m_5c4c[8].w, m_5c4c[8].h));
    m_1ab0.SetRect(&Rect4(m_5c4c[10].x, m_5c4c[10].y - 0x16, m_5c4c[10].w, m_5c4c[10].h));

    GuiString str2;
    FormatGuiStr(&str2, m_5c18.CStr(), m_5c14);
    m_3000.m_text.SetText(&str2);

    m_37c0.SetMax(6);
    m_37c0.SetValue(m_5c08, 0);
    m_39ec.SetMax(6);
    m_39ec.SetValue(m_5c0c, 0);
    m_3c18.SetMax(6);
    m_3c18.SetValue(m_5c10, 0);

    SetFocusCtrl(&m_37c0, 0);

    m_3e44.m_anim.SetAnim(0.0f, 0, 1.0f, 0, 0, 0);
    m_4224.m_anim.SetAnim(0.0f, 0, 1.0f, 0, 0, 0);

    UpdateState();
    SetFlag(0, 1);
    Refresh();

    { GuiString tip("tip"); GuiTooltipTarget* t = m_00dc.m_tip; t->SetTooltip(&tip); }
    SetActiveCtrl(&m_00dc);

    m_00dc.m_anim.SetAnimRect(&m_5c4c[0], &m_5c4c[1], 0, 0, 1);
    m_0368.m_anim.SetAnim(1.0f, 0, 1.0f, 0, 0, 1);
    m_0558.m_anim.SetAnim(1.0f, 0, 1.0f, 0, 0, 1);

    // 0x330 = 0x178 + 0x1b8 = m_0178.m_text
    m_0178.m_text.SetStrRef(0xab84);
    Finalize();
    m_d4 = 0;
    SetMode(0, 0);
    m_5c58 = 0;

    m_1e90.m_text.SetText(&GuiString(m_5c0c));
    m_1ca0.m_text.SetText(&GuiString(m_5c08));
    m_2080.m_text.SetText(&GuiString(m_5c10));
    m_2840.m_text.SetText(&GuiString(m_5c0c));
    m_2a30.m_text.SetText(&GuiString(m_5c08));
    m_2c20.m_text.SetText(&GuiString(m_5c10));
}
