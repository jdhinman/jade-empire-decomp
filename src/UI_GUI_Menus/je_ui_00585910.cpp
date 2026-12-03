// Function: je_ui_00585910
// Address:  0x00585910 (1141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:14:05.883Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00585910
/*
 * Notes:
 * UI_GUI_Menus.cpp __thiscall menu tab-switching and fade-transition method (VA 0x00585910, 1141 bytes, 279 instructions, 2 stack args ret 0x8: int32_t mode, float delay). Snapshots the current alpha values from two tab-panel fade subobjects at +0x0d00 (m_panelA at +0x0bec, m_fade at +0x0c40, m_fAlpha at +0x0c0 inside FadeControl) and +0x124c (m_panelB at +0x1138, m_fade at +0x118c), initializing target alphas for both panels to 0.0f. Dispatches on mode via a 2-case switch (case 0 and case 1; any other mode skips the switch body and fades both panels to 0.0f). Each valid mode raises its panel's target alpha to 1.0f, invokes virtual slot +0x08 on this with &m_controlD8 (+0x00d8) and 0, updates TLK StrRefs on controls at +0x08ec, +0x0364, +0x39dc, +0x35fc, and +0x0628 (0x1fca8/0x19dba/0x1a8cf/0x1a8d7/0xa809 for mode 0; 0x19dba/0x19db9/0xd0ca/0xb088/0xa809 for mode 1), binds event 5 and 0x29 callbacks on +0x00d8, sets three implicit-constructed 12-byte GuiString labels on +0x3bcc/+0x3fac/+0x3dbc (producing MSVC /EHsc try states 0..2 for case 0 and 3..5 for case 1, plus LEA reload rather than reusing constructor EAX), calls SelectSlot(-1), resets the active panel selection (0, 0) and notifies its selected widget via virtual slot +0x18(0x1d, 1) if non-null, then assigns a local 16-byte CResRef-layout object (triggering VC7.1 /GS security cookie with 0x9c frame) and passes it to the menu handler (tail-merged across both cases). Finally schedules six fade animations across +0x0c40, +0x1e14, +0x118c, +0x2004 (duration 0.05f, delays 0.0f/delay) and +0x16d8 (alpha at +0x1798: fade-out to 0.0f over 0.1f, followed by queued fade-in from 0.0f to 1.0f over 0.1f using x87 (delay * 0.5f) * 2.0f -> fmul + fadd st(0),st).
 */

#include "je_common.h"

struct GuiString {
    uint32_t m_data[3];
    GuiString(const char *str);
    ~GuiString();
};

struct MenuResRef {
    char m_resRef[16];
    MenuResRef();
    MenuResRef operator=(const char *name);
};

typedef void (*MenuCallbackFn)();

extern void OnCallback0A();
extern void OnCallback0B();
extern void OnCallback1A();
extern void OnCallback1B();

struct GuiWidget {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18(int32_t eventId, int32_t flag);
};

struct CallbackControl {
    uint8_t m_pad[0x28c];
    void SetCallback(int32_t eventId, void *owner, MenuCallbackFn fn);
};

struct StrRefControl {
    uint8_t m_pad[0x2c4];
    void SetStrRef(int32_t strRef);
};

struct StrRefControl1F0 {
    uint8_t m_pad[0x1f0];
    void SetStrRef(int32_t strRef);
};

struct TextControl {
    uint8_t m_pad[0x1f0];
    void SetText(const GuiString &text);
};

struct FadeControl {
    uint8_t m_pad00[0xc0];
    float m_fAlpha;
    uint8_t m_padC4[0x12c];

    void StartFade(float startAlpha, float endAlpha, float duration, float delay, float hold, int32_t queue);
};

struct TabPanel {
    uint8_t m_pad00[0x54];
    FadeControl m_fade;
    uint8_t m_pad244[0x308];

    void SetSelected(int32_t index, int32_t flag);
    GuiWidget *GetSelectedWidget();
};

struct GuiMenu {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08(CallbackControl *ctrl, int32_t flag);

    uint8_t m_pad0004[0xd4];
    CallbackControl m_controlD8;      // 0x00d8
    StrRefControl m_label364;         // 0x0364
    StrRefControl m_label628;         // 0x0628
    StrRefControl m_label8EC;         // 0x08ec
    uint8_t m_pad0BB0[0x3c];
    TabPanel m_panelA;                // 0x0bec (fade at 0x0c40, alpha at 0x0d00)
    TabPanel m_panelB;                // 0x1138 (fade at 0x118c, alpha at 0x124c)
    uint8_t m_pad1684[0x54];
    FadeControl m_fade16D8;           // 0x16d8 (alpha at 0x1798)
    uint8_t m_pad18C8[0x54c];
    FadeControl m_fade1E14;           // 0x1e14
    FadeControl m_fade2004;           // 0x2004
    uint8_t m_pad21F4[0x1408];
    StrRefControl m_label35FC;        // 0x35fc
    uint8_t m_pad38C0[0x11c];
    StrRefControl1F0 m_label39DC;     // 0x39dc (size 0x1f0 -> next is 0x3bcc)
    TextControl m_text3BCC;           // 0x3bcc
    TextControl m_text3DBC;           // 0x3dbc
    TextControl m_text3FAC;           // 0x3fac

    void SelectSlot(int32_t slot);
    void ApplyTabResRef(const MenuResRef &res);
    void sub_00585910(int32_t mode, float delay);
};

void GuiMenu::sub_00585910(int32_t mode, float delay) {
    float startAlphaA = m_panelA.m_fade.m_fAlpha;
    float targetAlphaA = 0.0f;
    float startAlphaB = m_panelB.m_fade.m_fAlpha;
    float targetAlphaB = 0.0f;

    switch (mode) {
    case 0:
        {
            targetAlphaA = 1.0f;
            vfn_08(&m_controlD8, 0);
            m_label8EC.SetStrRef(0x1fca8);
            m_label364.SetStrRef(0x19dba);
            m_controlD8.SetCallback(5, this, OnCallback0A);
            m_controlD8.SetCallback(0x29, this, OnCallback0B);
            m_label39DC.SetStrRef(0x1a8cf);
            m_label35FC.SetStrRef(0x1a8d7);
            m_label628.SetStrRef(0xa809);
            m_text3BCC.SetText("tex_0_a");
            m_text3FAC.SetText("tex_0_b");
            m_text3DBC.SetText("tex_0_c");
            SelectSlot(-1);
            m_panelA.SetSelected(0, 0);
            GuiWidget *w = m_panelA.GetSelectedWidget();
            if (w != 0) {
                w->vfn_18(0x1d, 1);
            }
            MenuResRef res;
            res = "res_0";
            ApplyTabResRef(res);
        }
        break;
    case 1:
        {
            targetAlphaB = 1.0f;
            vfn_08(&m_controlD8, 0);
            m_label8EC.SetStrRef(0x19dba);
            m_label364.SetStrRef(0x19db9);
            m_controlD8.SetCallback(5, this, OnCallback1A);
            m_controlD8.SetCallback(0x29, this, OnCallback1B);
            m_label39DC.SetStrRef(0xd0ca);
            m_label35FC.SetStrRef(0xb088);
            m_label628.SetStrRef(0xa809);
            m_text3BCC.SetText("tex_1_a");
            m_text3FAC.SetText("tex_1_b");
            m_text3DBC.SetText("tex_1_c");
            SelectSlot(-1);
            m_panelB.SetSelected(0, 0);
            GuiWidget *w = m_panelB.GetSelectedWidget();
            if (w != 0) {
                w->vfn_18(0x1d, 1);
            }
            MenuResRef res;
            res = "res_1";
            ApplyTabResRef(res);
        }
        break;
    }

    m_panelA.m_fade.StartFade(startAlphaA, targetAlphaA, 0.05f, 0.0f, 0.0f, 0);
    m_fade1E14.StartFade(startAlphaA, targetAlphaA, 0.05f, delay, 0.0f, 0);
    m_panelB.m_fade.StartFade(startAlphaB, targetAlphaB, 0.05f, 0.0f, 0.0f, 0);
    m_fade2004.StartFade(startAlphaB, targetAlphaB, 0.05f, delay, 0.0f, 0);
    m_fade16D8.StartFade(m_fade16D8.m_fAlpha, 0.0f, 0.1f, 0.0f, 0.0f, 0);
    m_fade16D8.StartFade(0.0f, 1.0f, 0.1f, (delay * 0.5f) * 2.0f, delay, 1);
}
