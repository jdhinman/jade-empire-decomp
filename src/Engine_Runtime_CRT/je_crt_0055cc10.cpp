// Function: je_crt_0055cc10
// Address:  0x0055cc10 (235 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:12:35.407Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055cc10
/*
 * Notes:
 * This UI panel method drives the highlight-and-dim fade animation for a HUD or subtitle text widget (such as a notification banner or chat/journal readout). It queries the embedded text control at +0xd4 via virtual slot +0x40, copies the CExoString at +0x1b8, and checks GetLength() > 0. If text is present and the current alpha m_fAlpha1D0 (+0x1d0) is less than 1.0f, it schedules an immediate fade-in on m_anim128 (+0x128) from fAlpha to 1.0f with step 0.1f and duration proportional to (1.0f - fAlpha), setting bQueue = 1. It then schedules a follow-up dim animation from 1.0f to 0.7f (step 0.1f, duration 0.125f, hold delay 5.0f, queued if fade-in ran). Modders tuning HUD fade timing or idle opacity can adjust these constants.
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString(const CExoString& rhs);
    ~CExoString();
    int32_t GetLength() const;
};

struct CTextData {
    char m_pad0[0x1b8];
    CExoString m_sText1B8;
};

struct CSubD4 {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual CTextData* V40();

    char m_pad4[0x50];
};

struct CAnimator {
    char m_pad0[0xa8];

    void AddAnim(float fStart, float fEnd, float fStep, float fDur, float fDelay, int32_t bQueue);
};

struct CUIPanel {
    char m_pad0[0xd4];
    CSubD4 m_subD4;
    CAnimator m_anim128;
    float m_fAlpha1D0;

    void TriggerFade();
};

void CUIPanel::TriggerFade() {
    CExoString sText(m_subD4.V40()->m_sText1B8);
    if (sText.GetLength() > 0) {
        float fAlpha = m_fAlpha1D0;
        int32_t bQueue = 0;
        if (fAlpha < 1.0f) {
            float fDur = (1.0f - fAlpha) * 0.5f;
            m_anim128.AddAnim(fAlpha, 1.0f, 0.1f, fDur, 0.0f, 0);
            bQueue = 1;
        }
        m_anim128.AddAnim(1.0f, 0.7f, 0.1f, 0.125f, 5.0f, bQueue);
    }
}
