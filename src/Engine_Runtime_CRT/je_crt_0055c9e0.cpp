// Function: je_crt_0055c9e0
// Address:  0x0055c9e0 (548 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:17:07.787Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055c9e0
/*
 * Notes:
 * HUD target nameplate update method (VA 0x0055C9E0, 548 bytes, __thiscall, ret 0x4, local frame 0x2C with /EHsc SEH unwind states 0..2). Given a TargetObject* (or null when clearing the current target), it fetches the target's localized display name via vtable slot +0x48 (GetLocName() -> LocString::GetString(0) returning a 12-byte UiString by value) and reads the object ID at target+0x08 (falling back to global invalid ID when null). If the object ID differs from m_nTargetId (+0x120), it updates +0x120, copies the previous text from m_labelHost (+0xD4, vtable +0x40 -> widget+0x1B8), and sets the new text. When the new name is non-empty, it sets flag bit 0x2 at m_labelHost+0x38 (this+0x10C), fades m_animText (+0x128) from current alpha m_fAlpha (+0x1D0) to 1.0f over (1.0f - curAlpha) * 0.125f with step 0.1f, recomputes the bounding UiRect (+0x04..+0x13) anchored at its bottom edge using (m_paddingBox (+0x1C4)::GetPadding() >> 1) + m_textLayout (+0x230)::GetTextHeight(-1), invokes virtual SetRect (+0x04), snaps m_animBg (+0x80) to 1.0f, and clears m_nHidden (+0x2C4) to 0. When the new name is empty, if the previous name was non-empty it fades m_animText from curAlpha to 0.0f over 0.125f, snaps m_animBg to 0.0f, and sets m_nHidden to 1. ABI/codegen notes: GetLocName() takes 0 args while GetString(0) takes hidden sret and gender=0, placing EH state 1 immediately after L23; a jump-threaded bool show flag splits the basic block right after SetRect so MSVC restores shrink-wrapped EBP immediately at instruction 102.
 */

#include "je_common.h"

struct UiString {
    char *m_pData;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    UiString();
    UiString(const UiString &other);
    ~UiString();
    UiString &operator=(const UiString &other);
    void SetText(const UiString &other);
    int32_t GetLength() const;
};

struct LocString {
    uint32_t m_nDummy;
    UiString GetString(int32_t gender);
};

struct LabelWidget {
    uint8_t m_pad00[0x1b8];
    UiString m_text;
};

struct LabelHost {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual LabelWidget *GetWidget();

    uint8_t m_pad04[0x34];
    uint32_t m_nFlags;

    void MarkDirty() { m_nFlags |= 2; }
};

struct TargetObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual LocString *GetLocName();

    uint32_t m_nPad04;
    uint32_t m_nObjectId;
};

struct UiRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

struct AlphaAnimator {
    uint32_t m_nDummy;
    void StartFade(float startVal, float endVal, float step, float duration, int32_t flag1, int32_t flag2);
};

struct PaddingBox {
    uint32_t m_nDummy;
    int32_t GetPadding();
};

struct TextLayout {
    uint32_t m_nDummy;
    int32_t GetTextHeight(int32_t maxLines);
};

extern uint32_t g_nInvalidObjectId;

struct TargetNameplate {
    virtual void vfn_00();
    virtual void SetRect(const UiRect *rect);

    UiRect m_rect;
    uint8_t m_pad14[0x6c];
    AlphaAnimator m_animBg;
    uint8_t m_pad84[0x50];
    LabelHost m_labelHost;
    uint8_t m_pad110[0x10];
    uint32_t m_nTargetId;
    uint32_t m_nPad124;
    AlphaAnimator m_animText;
    uint8_t m_pad12c[0x98];
    PaddingBox m_paddingBox;
    uint8_t m_pad1c8[0x08];
    float m_fAlpha;
    uint8_t m_pad1d4[0x5c];
    TextLayout m_textLayout;
    uint8_t m_pad234[0x90];
    uint32_t m_nHidden;

    void sub_0055c9e0(TargetObject *target);
};

void TargetNameplate::sub_0055c9e0(TargetObject *target) {
    UiString name;
    uint32_t objId;
    if (target != 0) {
        name = target->GetLocName()->GetString(0);
        objId = target->m_nObjectId;
    } else {
        objId = g_nInvalidObjectId;
    }
    uint32_t prevId = m_nTargetId;
    if (objId != prevId) {
        m_nTargetId = objId;
        UiString oldName(m_labelHost.GetWidget()->m_text);
        LabelWidget *widget = m_labelHost.GetWidget();
        widget->m_text.SetText(name);
        bool show = false;
        if (name.GetLength() > 0) {
            m_labelHost.MarkDirty();
            float curAlpha = m_fAlpha;
            float dur = (1.0f - curAlpha) * 0.125f;
            m_animText.StartFade(curAlpha, 1.0f, 0.1f, dur, 0, 0);
            UiRect rect = m_rect;
            int32_t bottom = rect.h + rect.y;
            int32_t halfPad = m_paddingBox.GetPadding() >> 1;
            int32_t newH = m_textLayout.GetTextHeight(-1) + halfPad;
            rect.h = newH;
            rect.y = bottom - newH;
            SetRect(&rect);
            show = true;
        } else if (oldName.GetLength() > 0) {
            float curAlpha = m_fAlpha;
            m_animText.StartFade(curAlpha, 0.0f, 0.1f, 0.125f, 0, 0);
        }
        if (show) {
            m_animBg.StartFade(1.0f, 1.0f, 1.0f, 0.0f, 0, 0);
            m_nHidden = 0;
        } else {
            m_animBg.StartFade(0.0f, 0.0f, 1.0f, 0.0f, 0, 0);
            m_nHidden = 1;
        }
    }
}
