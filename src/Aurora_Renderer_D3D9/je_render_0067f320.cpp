// Function: je_render_0067f320
// Address:  0x0067f320 (3534 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:18:13.432Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0067f320
/*
 * Notes:
 * Role & Subsystem:
 * CBinkMoviePlayer::PlayMovie(const CResRef& rMovie) in Aurora_Renderer_D3D9.cpp initiates Bink (.bik) cutscene video playback, loads localized subtitle tracks from movie.2da, configures DirectSound audio and non-linear movie volume scaling, and initializes the D3D9 presentation surface.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (CBinkMoviePlayer*):
 *   - `+0x00` m_nCutsceneFlag: skip permission flag queried from CAppManager::IsCutsceneSkippable
 *   - `+0x08` m_pSubtitles: heap-allocated array of CSubtitleEntry (20B each: CExoString m_sText +0x00, int m_nFrameStart +0x0c, int m_nFrameDuration +0x10)
 *   - `+0x0c` m_nSubtitleCount: valid subtitle entry count
 *   - `+0x10` m_nCurrentSubtitle: active subtitle index (reset to 0)
 *   - `+0x14` m_sSkipPrompt: localized skip-prompt text loaded from TLK StrRef 0x8561 (34145)
 *   - `+0x44` m_bIsPlaying: playback active flag (1 while playing, 0 on failure)
 *   - `+0x48` m_pBink: HBINK handle returned by BinkOpen (m_nWidth +0x00, m_nHeight +0x04)
 *   - `+0x4c` m_nCurrentFrame: current playback frame counter
 * - `rMovie`: CResRef identifying the movie row in movie.2da and base filename.
 * 
 * Algorithm & Side Effects:
 * 1. Guards against missing D3D device (g_pD3DDevice) or an active movie (m_pBink / m_bIsPlaying).
 * 2. Pauses engine audio, sleeps 100 ms, resets master volume to 1.0f, disables game input, binds Bink to DirectSound, and checks Sound/NoSound INI (setting Bink flag 0x4000 and clearing sound tracks if muted).
 * 3. Loads movie.2da: checks Appearance<id> column for player appearance-specific movie variants, frees prior subtitles, reads SubtitleNum, and populates CSubtitleEntry[] from Subtitle<i>StrRef, Subtitle<i>FrameStart, and Subtitle<i>FrameDuration using player gender for TLK lookup.
 * 4. Resolves LOCALIZEDMOVIES:<name> (ResType 0x80f) via CExoAliasList and calls BinkOpen; on error 1 falls back to HD0:MOVIES\<name>.
 * 5. On open, computes volume fVol = m_nMovieVolume * 0.01f; if fVol > 0.8 boosts base scale via (1.2 * fVol) * 32768 before multiplying by fVol, zeroes if NoSound, calls BinkSetVolume, creates the Bink D3D surface, notifies CMovieTracker::OnMovieStarted, and returns -1. On failure stops playback and maps error 1 to 0.
 * 
 * Modding Hooks & Codegen Notes:
 * Modders can add per-character cutscene overrides via Appearance<N> columns in movie.2da or replace localized movies via LOCALIZEDMOVIES: / HD0:MOVIES\. Exact codegen relies on implicit CResRef("movie") by-value construction, implicit int->CExoString in operator+, short-circuit conditional EH destructors, unsigned char GetGender(), and GetAliasList()/GetTlkTable()/GetOptions() inline getters.
 */

#include <stddef.h>

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    __declspec(dllimport) void* __stdcall BinkOpenDirectSound(unsigned long param);
    __declspec(dllimport) void __stdcall BinkSetSoundSystem(void* (__stdcall *open)(unsigned long), unsigned long param);
    __declspec(dllimport) void __stdcall BinkSetSoundTrack(unsigned long total_tracks, unsigned long* tracks);
    __declspec(dllimport) struct CBinkHandle* __stdcall BinkOpen(const char* name, unsigned long flags);
    __declspec(dllimport) void __stdcall BinkSetVolume(struct CBinkHandle* bnk, unsigned long trackid, int volume);
}

struct CBinkHandle {
    unsigned long m_nWidth;
    unsigned long m_nHeight;
};

void EnableGameInput(unsigned char bEnable);
unsigned long GetDirectSoundObject();
int ReadIniInt(const char* szSection, const char* szKey, int nDefault, int a4, int a5);
void LogMessage(const char* szFormat, ...);
void InitBinkSurface(unsigned long nWidth, unsigned long nHeight);

extern void* g_pD3DDevice;
extern void* g_pBinkSurface;

class CSoundManager {
public:
    void PauseAll(int bPause);
    void SetMasterVolume(float fVol);
};
extern CSoundManager* g_pSoundManager;

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nPoolId;

    CExoString();
    CExoString(const char* szSource);
    CExoString(int nValue);
    ~CExoString();

    CExoString& operator=(const CExoString& other);
    CExoString operator+(const CExoString& other) const;
    const char* CStr() const;
    void __cdecl Format(const char* szFormat, ...);
};

class CResRef {
public:
    char m_resRef[16];

    CResRef();
    CResRef(const char* szResRef);
    void GetResRef(CExoString* psOut) const;
    const char* GetResRefStr() const;
};

class C2DA {
public:
    int m_pad[32]; // 0x84 bytes with vtable
    virtual ~C2DA();
    C2DA(CResRef rName, int bLoad);
    int Load2DArray();
    int GetCExoStringEntry(const CExoString& sRow, const CExoString& sCol, CExoString* psOut);
    int GetINTEntry(const CExoString& sRow, const CExoString& sCol, int* pnOut);
};

class CExoAliasList {
public:
    CExoString ResolveFileName(const CExoString& sFileName, unsigned short nResType, int bCheck);
};

class CTlkTable {
public:
    CExoString GetString(unsigned long nStrRef, int bForceDefault, unsigned char nGender);
};

struct CExoBase {
    int m_pad00[3];
    CExoAliasList* m_pExoAliasList; // +0x0c
    CTlkTable* m_pTlkTable;         // +0x10

    CExoAliasList* GetAliasList() { return m_pExoAliasList; }
    CTlkTable* GetTlkTable() { return m_pTlkTable; }
};
extern CExoBase* g_pExoBase;

class CPlayerCreature {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0();
    virtual unsigned char GetGender(); // +0xc4

    int GetAppearanceId();
};

class CClientGame {
public:
    CPlayerCreature* GetPlayer();
};

struct CGameOptions {
    int m_pad00[38];
    unsigned long m_nMovieVolume; // +0x98
};

class CMovieTracker {
public:
    void OnMovieStarted(CExoString sMovie);
};

class CAppManager {
public:
    int m_pad00[40];
    CClientGame* m_pClient;       // +0xa0
    int m_padA4[5];
    CGameOptions* m_pOptions;     // +0xb8
    int m_padBC[2];
    CMovieTracker* m_pMovieTracker; // +0xc4

    int IsCutsceneSkippable(const CExoString& sMovie);
    CGameOptions* GetOptions() { return m_pOptions; }
};
extern CAppManager* g_pAppManager;

struct CSubtitleEntry {
    CExoString m_sText;
    int m_nFrameStart;
    int m_nFrameDuration;
};

class CBinkMoviePlayer {
public:
    int m_nCutsceneFlag;         // +0x00
    int m_pad04;                 // +0x04
    CSubtitleEntry* m_pSubtitles;// +0x08
    int m_nSubtitleCount;        // +0x0c
    int m_nCurrentSubtitle;      // +0x10
    CExoString m_sSkipPrompt;    // +0x14..0x1f
    int m_pad20[9];              // +0x20..0x43
    int m_bIsPlaying;            // +0x44
    CBinkHandle* m_pBink;        // +0x48
    int m_nCurrentFrame;         // +0x4c

    int CheckBinkError();
    void StopMovie();

    int PlayMovie(const CResRef& rMovie);
};

int CBinkMoviePlayer::PlayMovie(const CResRef& rMovie) {
    unsigned long nBinkFlags = 0;
    if (g_pD3DDevice == 0 || m_pBink != 0 || m_bIsPlaying != 0) {
        return 0;
    }

    g_pSoundManager->PauseAll(1);
    Sleep(100);
    g_pSoundManager->SetMasterVolume(1.0f);
    EnableGameInput(0);
    BinkSetSoundSystem(BinkOpenDirectSound, GetDirectSoundObject());
    if (ReadIniInt("Sound", "NoSound", 0, 0, 1)) {
        BinkSetSoundTrack(0, 0);
        nBinkFlags = 0x4000;
    }

    CExoString sMovieName;
    CExoString sMoviePath;
    rMovie.GetResRef(&sMovieName);

    C2DA* p2DA = new C2DA("movie", 0);
    if (p2DA->Load2DArray()) {
        if (g_pAppManager->m_pClient != 0 && g_pAppManager->m_pClient->GetPlayer() != 0 && g_pAppManager->m_pClient->GetPlayer()->GetAppearanceId() != -1) {
            if (!p2DA->GetCExoStringEntry(rMovie.GetResRefStr(), CExoString("Appearance") + g_pAppManager->m_pClient->GetPlayer()->GetAppearanceId(), &sMovieName)) {
                rMovie.GetResRef(&sMovieName);
            }
        }

        if (m_pSubtitles != 0) {
            delete[] m_pSubtitles;
            m_pSubtitles = 0;
        }
        m_nCurrentSubtitle = 0;

        if (!p2DA->GetINTEntry(rMovie.GetResRefStr(), CExoString("SubtitleNum"), &m_nSubtitleCount) || m_nSubtitleCount < 0) {
            m_nSubtitleCount = 0;
        }

        if (m_nSubtitleCount > 0) {
            m_pSubtitles = new CSubtitleEntry[m_nSubtitleCount];
            int nTotal = m_nSubtitleCount;
            int nValid = 0;
            for (int i = 0; i < nTotal; ++i) {
                int nStrRef;
                if (!p2DA->GetINTEntry(rMovie.GetResRefStr(), CExoString("Subtitle") + i + "StrRef", &nStrRef) || nStrRef < 0) {
                    m_nSubtitleCount--;
                    continue;
                }
                if (g_pAppManager->m_pClient != 0 && g_pAppManager->m_pClient->GetPlayer() != 0) {
                    m_pSubtitles[nValid].m_sText = g_pExoBase->GetTlkTable()->GetString(nStrRef, 0, g_pAppManager->m_pClient->GetPlayer()->GetGender());
                } else {
                    m_pSubtitles[nValid].m_sText = g_pExoBase->GetTlkTable()->GetString(nStrRef, 0, 0);
                }
                if (!p2DA->GetINTEntry(rMovie.GetResRefStr(), CExoString("Subtitle") + i + "FrameStart", &m_pSubtitles[nValid].m_nFrameStart) || m_pSubtitles[nValid].m_nFrameStart < 0) {
                    m_nSubtitleCount--;
                    continue;
                }
                if (!p2DA->GetINTEntry(rMovie.GetResRefStr(), CExoString("Subtitle") + i + "FrameDuration", &m_pSubtitles[nValid].m_nFrameDuration) || m_pSubtitles[nValid].m_nFrameDuration <= 0) {
                    m_nSubtitleCount--;
                    continue;
                }
                nValid++;
            }
        }
    }

    if (p2DA) {
        delete p2DA;
    }

    m_nCutsceneFlag = g_pAppManager->IsCutsceneSkippable(rMovie.GetResRefStr());
    m_sSkipPrompt = g_pExoBase->GetTlkTable()->GetString(0x8561, 0, 0);

    sMoviePath = sMovieName;
    sMoviePath.Format("LOCALIZEDMOVIES:%s", sMoviePath.CStr());
    sMoviePath = g_pExoBase->GetAliasList()->ResolveFileName(sMoviePath, 0x80f, 0);
    m_pBink = BinkOpen(sMoviePath.CStr(), nBinkFlags);
    int nErr = CheckBinkError();

    if (m_pBink == 0 && nErr == 1) {
        sMoviePath = sMovieName;
        sMoviePath.Format("HD0:MOVIES\\%s", sMoviePath.CStr());
        sMoviePath = g_pExoBase->GetAliasList()->ResolveFileName(sMoviePath, 0x80f, 0);
        m_pBink = BinkOpen(sMoviePath.CStr(), 0);
        nErr = CheckBinkError();
    }

    LogMessage("Playing Movie: %s\n", sMoviePath.CStr());

    if (m_pBink != 0) {
        m_bIsPlaying = 1;
        int nBaseVol = 0x8000;
        unsigned long nMovieVol = g_pAppManager->GetOptions()->m_nMovieVolume;
        float fVolume = nMovieVol * 0.01f;
        if (fVolume > 0.8) {
            nBaseVol = (int)((1.2 * fVolume) * nBaseVol);
        }
        int nFinalVol = (int)(nBaseVol * fVolume);
        if (ReadIniInt("Sound", "NoSound", 0, 0, 1)) {
            nFinalVol = 0;
        }
        BinkSetVolume(m_pBink, 0, nFinalVol);
        m_nCurrentFrame = 0;
        InitBinkSurface(m_pBink->m_nWidth, m_pBink->m_nHeight);
        if (g_pBinkSurface != 0) {
            g_pAppManager->m_pMovieTracker->OnMovieStarted(rMovie.GetResRefStr());
            return -1;
        }
    }

    StopMovie();
    m_bIsPlaying = 0;
    if (nErr == 1) {
        nErr = 0;
    } else if (nErr == 0x11a44) {
        sMoviePath.CStr();
    }
    return nErr;
}
