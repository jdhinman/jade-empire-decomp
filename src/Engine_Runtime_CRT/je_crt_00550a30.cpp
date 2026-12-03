// Function: je_crt_00550a30
// Address:  0x00550a30 (307 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:53:19.214Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00550a30
/*
 * Notes:
 * UI menu panel transition handler at 0x00550a30 (Engine_Runtime_CRT.cpp) called from 0x00550f30. It constructs a 16-byte CResRef and loads it into the sub-control at this->m_p60+0x58 with flag 0, clears bit 1 (~2) on both m_pD8+0x38 and this+0x114, and hides panel 0x41 via g_pApp->GetUIMgr()->ShowPanel(0x41, 0). Next, within a scoped 12-byte engine string block, it fetches panel 0x41, builds a second CResRef from the string, and assigns it to panel+0x10a0. It then clears panel+0x1090 to 0, wraps a call to 0x004a34d0(0, 1) and panel 0x41 activation (0x005613a0) inside a g_pState+0xed48 = 1/0 guard, and sets this+0x2cc to 0.01f (0x3c23d70a). Modders customizing menu transitions or character/slot selection screens can inspect the resource strings loaded here and in its sister handlers 0x00550b70, 0x00550cb0, and 0x00550df0.
 */

struct CString0C {
    char* m_sString;
    uint32_t m_nLen;
    uint32_t m_nCap;
    CString0C(const char* psz);
    ~CString0C();
};

struct CResRef16 {
    int32_t m_data[4];
    CResRef16(const char* psz);
    CResRef16(const CString0C& s);
};

struct CSub58 {
    void Load(const CResRef16& res, int32_t nFlag);
};

struct CSub60 {
    int32_t m_pad[22];
    CSub58 m_sub58;
};

struct CSubD8 {
    int32_t m_pad[14];
    uint32_t m_u38;
};

struct CSub10A0 {
    void SetRes(const CResRef16& res);
};

struct CPanel41 {
    int32_t m_pad00[1060];
    int32_t m_n1090;
    int32_t m_pad1094[3];
    CSub10A0 m_sub10A0;
};

struct CUIMgr {
    void ShowPanel(int32_t nId, int32_t bShow);
    CPanel41* GetPanel(int32_t nId);
    void ActivatePanel(int32_t nId);
};

struct CApp {
    int32_t m_pad[45];
    CUIMgr* m_pB4;
    CUIMgr* GetUIMgr() { return m_pB4; }
};

struct CGlobalState {
    int32_t m_pad[15186];
    int32_t m_nED48;
};

extern CApp* g_pApp;
extern CGlobalState* g_pState;

void UpdateOverlay(int32_t a, int32_t b);

struct CMenuPanel {
    int32_t m_pad00[24];
    CSub60* m_p60;
    int32_t m_pad64[29];
    CSubD8* m_pD8;
    int32_t m_padDC[14];
    uint32_t m_u114;
    int32_t m_pad118[109];
    float m_f2CC;
    CSub60* GetSub60() { return m_p60; }
    void OnSelectSlot();
};

void CMenuPanel::OnSelectSlot() {
    CResRef16 res1("slot1");
    GetSub60()->m_sub58.Load(res1, 0);
    m_pD8->m_u38 &= ~2u;
    m_u114 &= ~2u;
    g_pApp->GetUIMgr()->ShowPanel(0x41, 0);
    {
        CString0C sRes("slot1_bg");
        CPanel41* pPanel = g_pApp->GetUIMgr()->GetPanel(0x41);
        CResRef16 res2(sRes);
        pPanel->m_sub10A0.SetRes(res2);
    }
    g_pApp->GetUIMgr()->GetPanel(0x41)->m_n1090 = 0;
    g_pState->m_nED48 = 1;
    UpdateOverlay(0, 1);
    g_pApp->GetUIMgr()->ActivatePanel(0x41);
    g_pState->m_nED48 = 0;
    m_f2CC = 0.01f;
}
