// Function: je_crt_00541740
// Address:  0x00541740 (467 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:25:54.395Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00541740
/*
 * Notes:
 * CHudPanel::SetHudMode(int bEnable) toggles bit 0x02 in the per-slot flags across the HUD panel's dynamic and fixed slot arrays and triggers a panel refresh. It first stores bEnable into the global g_bHudModeEnabled flag, forcing it to 0 whenever g_pGameApp->m_nState (+0x5a8) is 0. If g_bHudModeEnabled is non-zero, it clears flag bit 2 on every CHudSlot (stride 0x1f0, m_nFlags at +0x38) in both m_aPrimarySlots (+0x4b4) and m_aSecondarySlots (+0x4c0) via bounds-checked CHudSlotArray::operator[] (which asserts at exobase.h line 0x72b through g_pExoBase->m_pDebug). Otherwise, it sets bit 2 on all elements of m_aPrimarySlots and m_aSecondarySlots, and clears bit 2 across the 10 fixed CHudSlot members at m_aFixedSlots (+0x4cc..+0x1674, fully unrolled by MSVC 7.1). Both branches finish by calling virtual RefreshPanel(1) at vtable slot 26 (+0x68). Inlining CHudSlot::SetFlag and ClearFlag reproduces the hoisted mov ebp, 2 / 0xfffffffd masks and add eax, ebx address arithmetic under /G7.
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

struct CGameApp {
    unsigned char m_pad00[0x5a8];
    int m_nState;
};

extern CExoBase* g_pExoBase;
extern CGameApp* g_pGameApp;
extern int g_bHudModeEnabled;

struct CHudSlot {
    unsigned char m_pad00[0x38];
    unsigned int m_nFlags;
    unsigned char m_pad3c[0x1b4];

    inline void SetFlag(unsigned int nFlag) { m_nFlags |= nFlag; }
    inline void ClearFlag(unsigned int nFlag) { m_nFlags &= ~nFlag; }
};

class CHudSlotArray {
public:
    int m_nCount;
    int m_nCapacity;
    CHudSlot* m_pElements;

    inline CHudSlot& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CHudPanel {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void RefreshPanel(int bImmediate);

    unsigned char m_pad04[0x4b0];
    CHudSlotArray m_aPrimarySlots;
    CHudSlotArray m_aSecondarySlots;
    CHudSlot m_aFixedSlots[10];

    void SetHudMode(int bEnable);
};

void CHudPanel::SetHudMode(int bEnable) {
    g_bHudModeEnabled = bEnable;
    if (g_pGameApp->m_nState == 0) {
        g_bHudModeEnabled = 0;
    }
    if (g_bHudModeEnabled) {
        for (int i = 0; i < m_aPrimarySlots.m_nCount; ++i) {
            m_aPrimarySlots[i].ClearFlag(2);
        }
        for (int i = 0; i < m_aSecondarySlots.m_nCount; ++i) {
            m_aSecondarySlots[i].ClearFlag(2);
        }
    } else {
        for (int i = 0; i < m_aPrimarySlots.m_nCount; ++i) {
            m_aPrimarySlots[i].SetFlag(2);
        }
        for (int i = 0; i < m_aSecondarySlots.m_nCount; ++i) {
            m_aSecondarySlots[i].SetFlag(2);
        }
        for (int i = 0; i < 10; ++i) {
            m_aFixedSlots[i].ClearFlag(2);
        }
    }
    RefreshPanel(1);
}
