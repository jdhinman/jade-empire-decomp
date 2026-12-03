// Function: je_render_0055a610
// Address:  0x0055a610 (234 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:26:05.423Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0055a610
/*
 * Notes:
 * This UI screen state transition method initializes a modal or sub-mode when m_nState10D8 (+0x10d8) is -1 (inactive). It heap-allocates a 4-byte helper object into m_pObj10D0 (+0x10d0), sets global UI flag g_pUIState->m_nFlagEBAC (+0xebac) to 1, and clears visibility/interactive flag bit 0x02 on five child widget bitfields at offsets +0xce8, +0x718, +0x528, +0x338, and +0x10c. It then clears the icon/texture control at m_pSub60 (+0x60) -> m_ctrl58 (+0x58) by passing a blank CResRef constructed from an empty CExoString, and marks both m_nField10D4 (+0x10d4) and m_nState10D8 (+0x10d8) as 1.
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    ~CExoString();
};

struct CResRef {
    int32_t m_nData[4];

    CResRef(const CExoString& s);
};

struct CObj4 {
    int32_t m_nVal;

    CObj4();
};

struct CUIState {
    char m_pad0[0xebac];
    int32_t m_nFlagEBAC;
};

extern CUIState* g_pUIState;

struct CControl58 {
    void SetResRef(const CResRef& resRef, int32_t nFlag);
};

struct CSub60 {
    char m_pad0[0x58];
    CControl58 m_ctrl58;
};

struct CUIScreen {
    char m_pad0[0x60];
    CSub60* m_pSub60;
    char m_pad64[0x10c - 0x64];
    int32_t m_nFlags10C;
    char m_pad110[0x338 - 0x110];
    int32_t m_nFlags338;
    char m_pad33C[0x528 - 0x33c];
    int32_t m_nFlags528;
    char m_pad52C[0x718 - 0x52c];
    int32_t m_nFlags718;
    char m_pad71C[0xce8 - 0x71c];
    int32_t m_nFlagsCE8;
    char m_padCEC[0x10d0 - 0xcec];
    CObj4* m_pObj10D0;
    int32_t m_nField10D4;
    int32_t m_nState10D8;

    CSub60* GetSub60() { return m_pSub60; }
    void EnterMode();
};

void CUIScreen::EnterMode() {
    if (m_nState10D8 == -1) {
        m_pObj10D0 = new CObj4();
        g_pUIState->m_nFlagEBAC = 1;
        m_nFlagsCE8 &= ~2;
        m_nFlags718 &= ~2;
        m_nFlags528 &= ~2;
        m_nFlags338 &= ~2;
        m_nFlags10C &= ~2;
        CExoString sEmpty;
        CResRef resRef(sEmpty);
        GetSub60()->m_ctrl58.SetResRef(resRef, 0);
        m_nField10D4 = 1;
        m_nState10D8 = 1;
    }
}
