// Function: je_crt_00550950
// Address:  0x00550950 (222 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:17:26.764Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00550950
/*
 * Notes:
 * CGuiSplashPanel::OnShow configures a GUI panel/overlay when displayed. It constructs a 16-byte CResRef and applies it to GetSub60()->m_tex58 (+0x60 -> +0x58) via SetTexture(res, 0), clears bit 1 of m_pSubD8->m_flags38 (+0xd8 -> +0x38), sets bit 1 of m_flags114 (+0x114), sets localized StrRef 0x5702 on m_lbl294 (+0x294), sets a 5.0f-second timer at +0x2cc (0x40a00000), and marks +0x2d0 active (1). It then checks the application mode object at g_pApp->m_pModeEB94 (+0xeb94): if non-null and its leading state word equals 5, it plays a sound cue via g_pSoundMgr->Play(s, 0) (using a scoped CExoString under EH state 0) and calls g_pAudioMgr->SetMute(1); otherwise it calls g_pAudioMgr->SetMute(0). Modders adjusting splash/overlay durations can patch the 5.0f timer at +0x2cc or StrRef 0x5702.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CResRef {
public:
    uint32_t m_data[4];
    CResRef(const char* sz);
};

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString(const char* sz);
    ~CExoString();
};

class CTexSlot {
public:
    void SetTexture(const CResRef& res, int32_t flag);
};

class CSub60 {
public:
    uint8_t m_pad00[0x58];
    CTexSlot m_tex58;
};

class CSubD8 {
public:
    uint8_t m_pad00[0x38];
    uint32_t m_flags38;
};

class CGuiLabel {
public:
    uint32_t m_pad;
    void SetStrRef(int32_t nStrRef);
};

class CModeObj {
public:
    int32_t m_nState;
};

class CApp {
public:
    uint8_t m_pad00[0xeb94];
    CModeObj* m_pModeEB94;
};

class CSoundMgr {
public:
    void Play(const CExoString& sName, int32_t flag);
};

class CAudioMgr {
public:
    void SetMute(int32_t bMute);
};

extern CApp* g_pApp;
extern CSoundMgr* g_pSoundMgr;
extern CAudioMgr* g_pAudioMgr;

class CGuiSplashPanel {
public:
    uint8_t m_pad00[0x60];
    CSub60* m_pSub60;
    uint8_t m_pad64[0x74];
    CSubD8* m_pSubD8;
    uint8_t m_padDC[0x38];
    uint32_t m_flags114;
    uint8_t m_pad118[0x17c];
    CGuiLabel m_lbl294;
    uint8_t m_pad298[0x34];
    float m_f2CC;
    int32_t m_n2D0;

    CSub60* GetSub60() { return m_pSub60; }
    void OnShow();
};

void CGuiSplashPanel::OnShow() {
    CResRef res("tex");
    GetSub60()->m_tex58.SetTexture(res, 0);
    m_pSubD8->m_flags38 &= ~2u;
    m_flags114 |= 2u;
    m_lbl294.SetStrRef(0x5702);
    m_f2CC = 5.0f;
    m_n2D0 = 1;
    CModeObj* pMode = g_pApp->m_pModeEB94;
    if (pMode != 0 && pMode->m_nState == 5) {
        {
            CExoString s("snd");
            g_pSoundMgr->Play(s, 0);
        }
        g_pAudioMgr->SetMute(1);
    } else {
        g_pAudioMgr->SetMute(0);
    }
}
