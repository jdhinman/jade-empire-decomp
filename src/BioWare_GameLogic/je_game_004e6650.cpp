// Function: je_game_004e6650
// Address:  0x004e6650 (590 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T04:04:57.027Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e6650
/*
 * Notes:
 * CCreature::SetSilver (VA 0x004e6650, BioWare_GameLogic.cpp) updates a creature currency/stat field at +0x960 and dispatches audio, HUD, visual, and journal-log feedback whenever the value changes.
 * 
 * Behavior: computes nDelta = nNewValue - m_nSilver and returns early if zero. Otherwise stores m_nSilver = nNewValue and formats a signed delta string ("+%d" for gains, "%d" for losses) into a local CExoString.
 * 
 * Audio lookup: for both positive (nDelta > 0) and negative (nDelta < 0) deltas, queries 2DA table 0xae at row 10, column 4 via the embedded table interface at +0x1c; if a sound name is found, plays it on channel -1 through the global sound manager.
 * 
 * HUD and feedback hooks: if GUI panel 0x30 is not currently open, adds nDelta to the deferred accumulator at +0x11ec. If the player-controlled flag at +0x588 is non-zero and bShowFeedback is set, queries panel 0x44 and triggers a 10.0-second type-7 popup notification with nDelta; otherwise, if bShowFeedback is set, triggers visual feedback effect 0x50 for 2.0 seconds.
 * 
 * Journal logging: emits event ID 0x0f through the application logger at +0xc8 (accessed via inline GetLogger()) with the formatted delta string and three empty CExoString arguments. Modders can adjust the sound effect in 2DA 0xae row 10 col 4 or customize popup duration (10.0f) and effect ID (0x50).
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
};

class C2DATable {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual int32_t GetCExoStringEntry(int32_t nRow, int32_t nCol, CExoString* pOut);
};

class C2DAResource {
public:
    uint8_t m_pad00[0x1c];
    C2DATable m_Table;
};

class C2DAManager {
public:
    C2DAResource* GetTable(int32_t nTableId);
};

class C2DAManagerHolder {
public:
    C2DAManager* m_pManager;
};

class CSoundManager {
public:
    void PlaySound(CExoString* pSoundName, int32_t nChannel);
};

class CGuiPopup {
public:
    void ShowNotification(int32_t nType, float fDuration, int32_t nFlag1, int32_t nFlag2, int32_t nDelta);
};

class CGuiManager {
public:
    CGuiPopup* FindPanel(int32_t nPanelId);
};

class CJournalLogger {
public:
    void LogEvent(int32_t nEventId, const CExoString& sArg1, const CExoString& sArg2, const CExoString& sArg3, const CExoString& sArg4);
};

class CGameApp {
public:
    uint8_t m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
    uint8_t m_padB8[0x10];
    CJournalLogger* m_pLogger;

    CJournalLogger* GetLogger() { return m_pLogger; }
};

extern C2DAManagerHolder* g_p2DAHolder;
extern CSoundManager* g_pSoundManager;
extern CGameApp* g_pGameApp;

void __cdecl FormatExoString(CExoString* pOut, const char* szFormat, ...);

class CCreature {
public:
    uint8_t m_pad000[0x588];
    int32_t m_nIsPlayerControlled;
    uint8_t m_pad58C[0x3d4];
    int32_t m_nSilver;
    uint8_t m_pad964[0x888];
    int32_t m_nPendingSilverDelta;

    void TriggerFeedbackEffect(int32_t nEffectId, int32_t nFlag, int32_t nTarget, float fDuration);
    void SetSilver(int32_t nNewValue, int32_t bShowFeedback);
};

void CCreature::SetSilver(int32_t nNewValue, int32_t bShowFeedback) {
    int32_t nDelta = nNewValue - m_nSilver;
    if (nDelta == 0) {
        return;
    }

    m_nSilver = nNewValue;
    CExoString sDelta;

    if (nDelta > 0) {
        CExoString sSound;
        if (g_p2DAHolder->m_pManager->GetTable(0xae)->m_Table.GetCExoStringEntry(10, 4, &sSound)) {
            g_pSoundManager->PlaySound(&sSound, -1);
        }
        FormatExoString(&sDelta, "+%d", nDelta);
    } else {
        if (nDelta < 0) {
            CExoString sSound;
            if (g_p2DAHolder->m_pManager->GetTable(0xae)->m_Table.GetCExoStringEntry(10, 4, &sSound)) {
                g_pSoundManager->PlaySound(&sSound, -1);
            }
        }
        FormatExoString(&sDelta, "%d", nDelta);
    }

    if (!g_pGameApp->m_pGuiManager->FindPanel(0x30)) {
        m_nPendingSilverDelta += nDelta;
    }

    if (m_nIsPlayerControlled != 0) {
        if (bShowFeedback != 0 && g_pGameApp->m_pGuiManager->FindPanel(0x44)) {
            g_pGameApp->m_pGuiManager->FindPanel(0x44)->ShowNotification(7, 10.0f, 1, 0, nDelta);
        }
    } else if (bShowFeedback != 0) {
        TriggerFeedbackEffect(0x50, 1, -1, 2.0f);
    }

    g_pGameApp->GetLogger()->LogEvent(0xf, sDelta, "", "", "");
}
