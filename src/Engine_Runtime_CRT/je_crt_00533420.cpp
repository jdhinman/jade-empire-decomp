// Function: je_crt_00533420
// Address:  0x00533420 (409 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:18:39.689Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00533420
/*
 * Notes:
 * CGuiActionButton::OnActivate(int32_t nUnused, int32_t nInput) handles activation of a menu/UI action button, playing confirmation sounds and dispatching to one of three configured actions: movie playback, sub-panel activation, or module loading.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CGuiActionButton* with widget flags byte m_nFlags at +0x5c0 (bit 0x02 = enabled/activatable), 16-byte CResRef m_resMovie at +0x850, 12-byte CExoString m_sModuleName at +0x860, 12-byte CExoString m_sEntryPoint at +0x86c, and CGuiSubPanel* m_pSubPanel at +0x87c (whose m_nState int32_t is at +0x1bc).
 * - nUnused ([esp+0x10]): unused first stack argument.
 * - nInput ([esp+0x14]): input direction/state; values -1 and 0 abort immediately while other values proceed.
 * - Global g_pClientExoApp provides m_pMovieSystem at +0x9c, m_pInternal at +0xa0, and m_pAudioManager at +0xb4.
 * 
 * Algorithm & Side Effects:
 * - Returns early if nInput is in [-1, 0] or (m_nFlags & 2) == 0.
 * - Plays GUI sound IDs 7 and 0x55 via g_pClientExoApp->m_pAudioManager->PlayGuiSound.
 * - Priority 1: if m_resMovie != "", constructs CExoString sMovieName(m_resMovie.GetResRefStr()) and calls g_pClientExoApp->GetMovieSystem()->PlayMovie(sMovieName, -1, 0), then returns.
 * - Priority 2: if m_pSubPanel != 0, sets m_pSubPanel->SetState(0) (+0x1bc = 0), calls m_pSubPanel->Activate(), and returns.
 * - Priority 3: if g_pClientExoApp->m_pInternal != 0 and neither m_sModuleName nor m_sEntryPoint is empty, calls pInternal->LoadModule(m_sModuleName.Trim(), m_sEntryPoint.Trim()).
 * 
 * Codegen Details:
 * - 0x24 stack frame holds three 12-byte CExoString slots under C++ EH (fs:0x0); edi and ebp are shrink-wrapped into the active paths, and inline GetMovieSystem() + SetState(0) align the scratch register phase to 109/109 exact instructions.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPoolId;

    CExoString();
    CExoString(const char* pszText);
    ~CExoString();
    int32_t IsEmpty() const;
    CExoString Trim() const;
};

class CResRef {
public:
    char m_resRef[16];

    int32_t operator!=(const char* pszOther) const;
    const char* GetResRefStr() const;
};

class CGuiSubPanel {
public:
    uint8_t m_pad00[0x1bc];
    int32_t m_nState;

    void SetState(int32_t nState) { m_nState = nState; }
    void Activate();
};

class CGuiAudioManager {
public:
    void PlayGuiSound(int32_t nSoundId);
};

class CMovieSystem {
public:
    void PlayMovie(const CExoString& sMovieName, int32_t nParam1, int32_t nParam2);
};

class CClientExoAppInternal {
public:
    void LoadModule(const CExoString& sModuleName, const CExoString& sEntryPoint);
};

class CClientExoApp {
public:
    uint8_t m_pad00[0x9c];
    CMovieSystem* m_pMovieSystem;
    CClientExoAppInternal* m_pInternal;
    uint8_t m_padA4[0x10];
    CGuiAudioManager* m_pAudioManager;

    CMovieSystem* GetMovieSystem() { return m_pMovieSystem; }
};

extern CClientExoApp* g_pClientExoApp;

class CGuiActionButton {
public:
    uint8_t m_pad00[0x5c0];
    uint8_t m_nFlags;
    uint8_t m_pad5C1[0x28f];
    CResRef m_resMovie;
    CExoString m_sModuleName;
    CExoString m_sEntryPoint;
    uint8_t m_pad878[0x4];
    CGuiSubPanel* m_pSubPanel;

    void OnActivate(int32_t nUnused, int32_t nInput);
};

void CGuiActionButton::OnActivate(int32_t nUnused, int32_t nInput) {
    (void)nUnused;
    if (nInput >= -1 && nInput <= 1) {
        if (nInput <= 0) {
            return;
        }
    }

    if ((m_nFlags & 2) == 0) {
        return;
    }

    g_pClientExoApp->m_pAudioManager->PlayGuiSound(7);
    g_pClientExoApp->m_pAudioManager->PlayGuiSound(0x55);

    if (m_resMovie != "") {
        CExoString sMovieName(m_resMovie.GetResRefStr());
        g_pClientExoApp->GetMovieSystem()->PlayMovie(sMovieName, -1, 0);
        return;
    }

    if (m_pSubPanel != 0) {
        m_pSubPanel->SetState(0);
        m_pSubPanel->Activate();
        return;
    }

    CClientExoAppInternal* pInternal = g_pClientExoApp->m_pInternal;
    if (pInternal != 0 && !m_sModuleName.IsEmpty() && !m_sEntryPoint.IsEmpty()) {
        pInternal->LoadModule(m_sModuleName.Trim(), m_sEntryPoint.Trim());
    }
}
