// Function: je_crt_00582b40
// Address:  0x00582b40 (455 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:57:24.804Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00582b40
/*
 * Notes:
 * CGuiSplashScreen::LoadCurrentSplash loads the active splash screen entry from the 2DA table (m_pSplash2DA at this+0xe8) indexed by m_nCurrentSplash (this+0xd4) and applies the splash background texture.
 * 
 * Key fields on CGuiSplashScreen:
 * - +0xd4 (int m_nCurrentSplash): zero-based row index into the splash 2DA.
 * - +0xd8 (unsigned __int64 m_nEndTime): 64-bit tick timestamp when the current splash expires.
 * - +0xe0 (int m_bSkippable): read from 2DA col 2; checked by the input handler.
 * - +0xe8 (C2DA* m_pSplash2DA): multiple-inheritance 2DA with C2DATable vtable at +0x1c (GetNumRows at +0x08, GetCExoStringEntry at +0x0c).
 * 
 * Behavior:
 * If m_nCurrentSplash >= m_pSplash2DA->GetNumRows(), reloads row (m_nCurrentSplash - 1, col 0), assigns to CResRef, calls SetSplashTexture, allocates a 0x6c-byte CGameStateTransition(1) (embedded CStateSubInfo at +0x10), queues it via g_pClientExoApp->SetNextGameState(pTransition, 0), and returns. Otherwise reads col 0 (texture), col 1 (duration in seconds), and col 2 (skippable), sets m_nEndTime = g_nCurrentTime + (int)(1.0f / g_pClientExoApp->GetTickPeriod()) * nDuration, and applies the texture.
 * 
 * Codegen:
 * CResRef[16] triggers /GS cookie, local CExoString installs SEH unwind, CResRef::operator= returns by value via a 16-byte stack temp, and caching nLastSplash prevents MSVC 7.1 from hoisting GetCExoStringEntry setup above the branch.
 */

#include <stddef.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nUnknown;

    CExoString();
    ~CExoString();
};

class CResRef {
public:
    char m_resRef[16];

    CResRef();
    CResRef operator=(const CExoString& sString);
};

class C2DATable {
public:
    virtual ~C2DATable();
    virtual void Unknown04();
    virtual int GetNumRows();
    virtual int GetCExoStringEntry(int nRow, int nCol, CExoString* pOut);
};

class CResHelper {
public:
    virtual ~CResHelper();
    unsigned char m_pad04[0x18];
};

class C2DA : public CResHelper, public C2DATable {
public:
    int GetINTEntry(int nRow, int nCol, int* pOut);
};

struct CStateSubInfo {
    int m_nField00;
    int m_nField04;
    int m_nField08;
    int m_nField0c;
    unsigned char m_bField10;
    unsigned char m_pad11[3];

    CStateSubInfo()
        : m_nField00(-1)
        , m_nField04(0)
        , m_nField08(0)
        , m_nField0c(0)
        , m_bField10(0)
    {}
};

struct CGameStateTransition {
    int m_nState;
    int m_nField04;
    int m_nField08;
    int m_nField0c;
    CStateSubInfo m_subInfo;
    unsigned char m_pad24[0x3c];
    int m_nField60;
    int m_nField64;
    int m_nField68;

    CGameStateTransition(int nState) {
        m_nField04 = -1;
        m_nField08 = -1;
        m_nField0c = 0;
        m_nField60 = -1;
        m_nState = nState;
        m_nField64 = 0;
        m_nField68 = 0;
    }
};

class CClientExoApp {
public:
    unsigned char m_pad00[0x20];
    float m_fTickPeriod;

    float GetTickPeriod() const { return m_fTickPeriod; }
    void SetNextGameState(CGameStateTransition* pTransition, int nParam);
};

extern CClientExoApp* g_pClientExoApp;
extern unsigned __int64 g_nCurrentTime;

class CGuiSplashScreen {
public:
    unsigned char m_pad00[0xd4];
    int m_nCurrentSplash;
    unsigned __int64 m_nEndTime;
    int m_bSkippable;
    int m_bMusicStarted;
    C2DA* m_pSplash2DA;

    void SetSplashTexture(const CResRef* pResRef);
    void LoadCurrentSplash();
};

void CGuiSplashScreen::LoadCurrentSplash() {
    int nDuration;
    CResRef resRef;
    CExoString sResRef;

    if (m_nCurrentSplash >= m_pSplash2DA->GetNumRows()) {
        int nLastSplash = m_nCurrentSplash - 1;
        m_pSplash2DA->GetCExoStringEntry(nLastSplash, 0, &sResRef);
        resRef = sResRef;
        SetSplashTexture(&resRef);
        CGameStateTransition* pTransition = new CGameStateTransition(1);
        g_pClientExoApp->SetNextGameState(pTransition, 0);
        return;
    }

    m_pSplash2DA->GetCExoStringEntry(m_nCurrentSplash, 0, &sResRef);
    m_pSplash2DA->GetINTEntry(m_nCurrentSplash, 1, &nDuration);
    m_pSplash2DA->GetINTEntry(m_nCurrentSplash, 2, &m_bSkippable);
    float fPeriod = g_pClientExoApp->GetTickPeriod();
    m_nEndTime = g_nCurrentTime + (int)(1.0f / fPeriod) * nDuration;
    resRef = sResRef;
    SetSplashTexture(&resRef);
}
