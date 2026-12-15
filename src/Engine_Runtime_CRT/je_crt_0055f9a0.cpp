// Function: je_crt_0055f9a0
// Address:  0x0055f9a0 (312 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:57:16.493Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055f9a0
/*
 * Notes:
 * Constructor for CGuiPausedPanel (derived from CGuiPanel), the Jade Empire pause-screen GUI overlay.
 * 
 * Signature: __thiscall CGuiPausedPanel::CGuiPausedPanel(uint32_t nParentId), forwarding nParentId to base CGuiPanel::CGuiPanel (0x0051d150).
 * 
 * Layout & Offsets:
 * - +0x00..+0xd3: CGuiPanel base (vftable 0x006fdc20, m_nField50 at +0x50, CGuiFadeController m_fadeController at +0x80, m_nFieldD0 at +0xd0).
 * - +0xd4, +0x2c4, +0x4b4, +0x6a4, +0x894: five embedded CGuiLabel controls (0x1f0 bytes each, constructed via 0x00513d20, SEH states 1..5).
 * - +0xa84: CGamePauseLock m_pauseLock (0x00457d30, increments global pause lock refcount and triggers engine pause on first lock, SEH state 6).
 * 
 * Behavior:
 * 1. Constructs CGuiPanel base, installs vftable, and initializes all five CGuiLabel members and m_pauseLock.
 * 2. Loads layout "paused" via StartLoadFromLayout (0x0051b970), binds m_label1 to "Label1" via LoadControl (0x0051d3d0, SEH state 7->6 for temporary CExoString), and calls FinishLoadFromLayout (0x0051d390).
 * 3. Resets m_nFieldD0 and m_nField50 to 0, starts fade-in on m_fadeController (0.0f->1.0f, 0.02f fade, 0.75f hold, 0.0f delay, reset=1 via 0x0052a640), and invokes UpdateLayout (0x0055d6c0).
 * 
 * Codegen: MSVC 7.1 (/O2 /EHsc) uses a 0x14-byte frame (SEH `this` spill + shared 16-byte slot reused by scoped CResRef and CExoString). Scoping both locals emits lea+push instead of pushing ctor eax returns, and 4-dword CResRef storage avoids a /GS cookie.
 */

#include "je_common.h"

class CExoStringObj {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocId;

    CExoStringObj(const char* szText);
    ~CExoStringObj();
};

class CResRefObj {
public:
    uint32_t m_resRef[4];

    CResRefObj(const char* szName);
};

class CGuiFadeController {
public:
    unsigned char m_data[0x50];

    void StartFade(float fStartAlpha, float fEndAlpha, float fFadeInDuration, float fHoldDuration, float fDelay, int bReset);
};

class CGuiLabel {
public:
    unsigned char m_data[0x1f0];

    CGuiLabel();
    ~CGuiLabel();
};

class CGamePauseLock {
public:
    void* m_vtable;

    CGamePauseLock();
    ~CGamePauseLock();
};

class CGuiPanel {
public:
    unsigned char m_pad04[0x4c];
    uint32_t m_nField50;
    unsigned char m_pad54[0x2c];
    CGuiFadeController m_fadeController;
    uint32_t m_nFieldD0;

    CGuiPanel(uint32_t nParentId);
    virtual ~CGuiPanel();

    void StartLoadFromLayout(const CResRefObj& resRef);
    void LoadControl(CGuiLabel* pControl, const CExoStringObj& sName, int bRequired);
    void FinishLoadFromLayout();
};

class CGuiPausedPanel : public CGuiPanel {
public:
    CGuiLabel m_label1;
    CGuiLabel m_label2;
    CGuiLabel m_label3;
    CGuiLabel m_label4;
    CGuiLabel m_label5;
    CGamePauseLock m_pauseLock;

    CGuiPausedPanel(uint32_t nParentId);
    virtual ~CGuiPausedPanel();

    void UpdateLayout();
};

CGuiPausedPanel::CGuiPausedPanel(uint32_t nParentId)
    : CGuiPanel(nParentId)
{
    {
        CResRefObj resRef("paused");
        StartLoadFromLayout(resRef);
    }
    {
        CExoStringObj sName("Label1");
        LoadControl(&m_label1, sName, 1);
    }
    FinishLoadFromLayout();

    m_nFieldD0 = 0;
    m_nField50 = 0;
    m_fadeController.StartFade(0.0f, 1.0f, 0.02f, 0.75f, 0.0f, 1);
    UpdateLayout();
}
