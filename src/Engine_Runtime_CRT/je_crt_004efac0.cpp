// Function: je_crt_004efac0
// Address:  0x004efac0 (497 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:41:24.290Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004efac0
/*
 * Notes:
 * CNWSCreature::CheckForLevelUp checks whether the creature has accumulated enough experience to advance a level, applies all pending level-ups, notifies the HUD, plays the level-up sound effect, and dispatches the on-screen level-up notification banner.
 * 
 * Parameters & Struct Layout:
 * - this (CNWSCreature*): m_bInCutscene (+0x588), m_nExperience (uint32 +0x808), m_nLevel (uint8 +0x846), m_bShowLevelUpNotification (+0xA00), m_bHasLeveledUp (+0xA04), m_bDisableLevelUp (+0x1230).
 * - Globals: g_pClientExoApp (world timer +0xA0, GUI manager +0xB4), g_pRulesManager (2DA manager +0x00), g_pSoundManager.
 * 
 * Algorithm & Side Effects:
 * - Returns immediately if IsLevelUpDisabled() is non-zero or if GetExperienceForLevel(m_nLevel + 1) exceeds m_nExperience (unsigned comparison).
 * - Loops PerformLevelUp() until all earned levels are applied, then sets m_bShowLevelUpNotification and m_bHasLeveledUp to 1.
 * - If GUI panel 0x44 is active, notifies it with event 6 (0, 0, 0, -1).
 * - Queries 2DA resource 0xAE at row 4, column 4 into a 12-byte CExoString and plays the sound via PlaySoundEffect(-1).
 * - When not in a cutscene and neither panel 0x16 nor 0x17 is open, builds a 0x58-byte CNotificationMessage (duration 2.0s, fade-in 0.0s, fade-out 1.5s, StrRef 0x181D, flag 1), sends it via a temporary CMessageDispatcher, clears m_bShowLevelUpNotification, and calls ShowLevelUpIndicator(0).
 * 
 * Codegen: MSVC 7.1 (/O2 /EHsc /G7) with 3 SEH unwind states (CExoString -0x70, CNotificationMessage -0x64, CMessageDispatcher -0x74) and an inline getter emitting mov eax,[esi+0x1230]; test eax,eax.
 */

#include <stddef.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;

    CExoString();
    ~CExoString();
};

class C2DATable {
public:
    virtual void Destruct();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual int GetString(int nRow, int nColumn, CExoString* pOut);
};

class C2DAResource {
public:
    unsigned int m_nPad00[7];
    C2DATable m_table;
};

class C2DAManager {
public:
    C2DAResource* Get2DA(int nResId);
};

class CRulesManager {
public:
    C2DAManager* m_p2daManager;

    unsigned int GetExperienceForLevel(unsigned char nLevel);
};

class CGuiPanel {
public:
    void Notify(int nEvent, int nArg1, int nArg2, int nArg3, int nArg4);
};

class CGuiManager {
public:
    CGuiPanel* GetPanel(int nPanelId);
};

class CWorldTimer {
public:
    unsigned int GetCurrentTime();
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xA0];
    CWorldTimer* m_pWorldTimer;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager;
};

class CSoundManager {
public:
    void PlaySoundEffect(CExoString* pSoundName, int nChannel);
};

class CNotificationMessage {
public:
    unsigned int m_nField00;
    float m_fDuration;
    float m_fFadeIn;
    float m_fFadeOut;
    unsigned int m_nField10;
    int m_bFlag14;
    unsigned int m_nTimestamp;
    unsigned int m_nField1C;
    CExoString m_sCameraHook;
    CExoString m_sText;
    CExoString m_sSubtitle;
    unsigned int m_nField44;
    unsigned int m_nField48;
    unsigned int m_nField4C;
    unsigned int m_nField50;
    unsigned int m_nField54;

    CNotificationMessage();
    ~CNotificationMessage();
    void SetStringByStrRef(int nStrRef);
};

class CMessageDispatcher {
public:
    virtual ~CMessageDispatcher() {}
    void SendMessage(CNotificationMessage* pMsg);
};

extern CClientExoApp* g_pClientExoApp;
extern CRulesManager* g_pRulesManager;
extern CSoundManager* g_pSoundManager;

extern void ShowLevelUpIndicator(int bShow);

class CNWSCreature {
public:
    unsigned char m_pad00[0x588];
    int m_bInCutscene;
    unsigned char m_pad58C[0x27C];
    unsigned int m_nExperience;
    unsigned char m_pad80C[0x3A];
    unsigned char m_nLevel;
    unsigned char m_pad847[0x1B9];
    int m_bShowLevelUpNotification;
    int m_bHasLeveledUp;
    unsigned char m_padA08[0x828];
    int m_bDisableLevelUp;

    inline int IsLevelUpDisabled() const {
        return m_bDisableLevelUp;
    }

    int PerformLevelUp();
    void CheckForLevelUp();
};

void CNWSCreature::CheckForLevelUp() {
    if (IsLevelUpDisabled()) {
        return;
    }

    if (g_pRulesManager->GetExperienceForLevel((unsigned char)(m_nLevel + 1)) > m_nExperience) {
        return;
    }

    while (PerformLevelUp()) {
    }

    m_bShowLevelUpNotification = 1;
    m_bHasLeveledUp = 1;

    if (g_pClientExoApp->m_pGuiManager->GetPanel(0x44)) {
        g_pClientExoApp->m_pGuiManager->GetPanel(0x44)->Notify(6, 0, 0, 0, -1);
    }

    CExoString sSoundName;
    C2DAResource* p2DA = g_pRulesManager->m_p2daManager->Get2DA(0xAE);
    if (p2DA->m_table.GetString(4, 4, &sSoundName)) {
        g_pSoundManager->PlaySoundEffect(&sSoundName, -1);
    }

    if (!m_bInCutscene &&
        !g_pClientExoApp->m_pGuiManager->GetPanel(0x16) &&
        !g_pClientExoApp->m_pGuiManager->GetPanel(0x17) &&
        m_bShowLevelUpNotification) {
        CNotificationMessage msg;
        msg.m_nTimestamp = g_pClientExoApp->m_pWorldTimer->GetCurrentTime();
        msg.m_fDuration = 2.0f;
        msg.m_fFadeIn = 0.0f;
        msg.m_fFadeOut = 1.5f;
        msg.SetStringByStrRef(0x181D);
        msg.m_bFlag14 = 1;

        CMessageDispatcher().SendMessage(&msg);

        m_bShowLevelUpNotification = 0;
        ShowLevelUpIndicator(0);
    }
}
