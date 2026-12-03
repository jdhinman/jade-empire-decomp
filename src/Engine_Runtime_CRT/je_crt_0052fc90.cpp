// Function: je_crt_0052fc90
// Address:  0x0052fc90 (255 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:14:00.874Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052fc90
/*
 * Notes:
 * UI focus/hover tooltip dispatcher for a menu screen containing seven embedded 0x2c4-byte button/control widgets at +0xd088, +0xd34c, +0xd610, +0xd8d4, +0xdb98, +0xde5c, and +0xe120. When a control is hovered or focused, it queries the tooltip/help-bar helper via m_pSub28->V00() (+0x28) and updates its text using TLK string references: 0x1fc0b (+0xd610), 0x12e (+0xde5c), 0x1fc4e (+0xd34c), 0x101a1 (+0xd088), 0x1fcdd (+0xe120), and 0x1fcde (+0xd8d4), or a direct CExoString literal for +0xdb98. Modders customizing tooltips on this screen can edit those TLK StrRefs directly.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString(const char* sz);
    ~CExoString();
};

struct CHelpBox {
    void SetHelpText(const CExoString& s);
    void SetHelpStrRef(int32_t nStrRef);
};

struct CSub28 {
    virtual CHelpBox* V00();
};

struct CScreen {
    char m_pad0[0x28];
    CSub28* m_pSub28;
    char m_pad2C[0xd088 - 0x2c];
    char m_wD088[0xd34c - 0xd088];
    char m_wD34C[0xd610 - 0xd34c];
    char m_wD610[0xd8d4 - 0xd610];
    char m_wD8D4[0xdb98 - 0xd8d4];
    char m_wDB98[0xde5c - 0xdb98];
    char m_wDE5C[0xe120 - 0xde5c];
    char m_wE120[0x2c4];

    void OnHover(void* pControl, int32_t nUnused);
};

void CScreen::OnHover(void* pControl, int32_t nUnused) {
    if (pControl == &m_wD610) {
        m_pSub28->V00()->SetHelpStrRef(0x1fc0b);
    } else if (pControl == &m_wDE5C) {
        m_pSub28->V00()->SetHelpStrRef(0x12e);
    } else if (pControl == &m_wDB98) {
        CExoString s("help");
        m_pSub28->V00()->SetHelpText(s);
    } else if (pControl == &m_wD34C) {
        m_pSub28->V00()->SetHelpStrRef(0x1fc4e);
    } else if (pControl == &m_wD088) {
        m_pSub28->V00()->SetHelpStrRef(0x101a1);
    } else if (pControl == &m_wE120) {
        m_pSub28->V00()->SetHelpStrRef(0x1fcdd);
    } else if (pControl == &m_wD8D4) {
        m_pSub28->V00()->SetHelpStrRef(0x1fcde);
    }
}
