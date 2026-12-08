// Function: je_crt_004578a0
// Address:  0x004578a0 (520 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:26:49.551Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004578a0
/*
 * Notes:
 * CGameOptions::LoadFromIni (0x004578a0) initializes player preferences by first resetting defaults via CGameOptions::LoadDefaults (0x00457290) and then reading 14 integer INI settings via ReadIniInt (0x00597fd0).
 * 
 * Object layout (CGameOptions):
 * - +0x24: m_nActiveCombatDifficulty (synced from m_nCombatDifficulty at the end of the function)
 * - +0x28: m_nActiveMinigameDifficulty (synced from m_nMinigameDifficulty immediately after read)
 * - +0x90..+0x9c: [Sound] SoundFXVolume, MusicVolume, MovieVolume, VoiceVolume
 * - +0xb0, +0xb8: [Difficulty] Combat, Minigame
 * - +0xc4, +0xcc, +0xd0, +0xd4: [Feedback] Subtitles, Rumble, MiniMapMode, Gore
 * - +0x18c, +0x190: [Game] ShellChapter, SaveGameSortAscending
 * - +0x194: [Minigame] MGStatus
 * 
 * Behavior & modding notes:
 * - Gore gating: [Feedback] Gore is only read from the INI if g_pAppGlobals->m_pSubSystem->m_pPlatformConfig is non-null and its m_bLowGoreLocale flag (+0x24) is 0 (allowing regional low-gore builds to lock gore off regardless of JadeEmpire.ini).
 * - NoSound override: if [Sound] NoSound is non-zero, m_nSubtitles (+0xc4) is forced to 0 (note: disabling subtitles when NoSound=1).
 * - Modders can add new INI-backed gameplay toggles by extending CGameOptions and adding ReadIniInt calls here, or unlock Gore on regional SKUs by bypassing the m_bLowGoreLocale check.
 */

struct CPlatformConfig {
    unsigned char m_Pad00[0x24];
    int m_bLowGoreLocale;
};

struct CAppSubSystem {
    void* m_pReserved;
    CPlatformConfig* m_pPlatformConfig;
};

struct CAppGlobals {
    unsigned char m_Pad00[0x10];
    CAppSubSystem* m_pSubSystem;
};

extern CAppGlobals* g_pAppGlobals;

extern int ReadIniInt(const char* szSection, const char* szKey, int nDefault, int nArg4, int nArg5);

class CGameOptions {
public:
    unsigned char m_Pad00[0x24];
    int m_nActiveCombatDifficulty;   // +0x24
    int m_nActiveMinigameDifficulty; // +0x28
    unsigned char m_Pad2c[0x64];
    int m_nSoundFXVolume;            // +0x90
    int m_nMusicVolume;              // +0x94
    int m_nMovieVolume;              // +0x98
    int m_nVoiceVolume;              // +0x9c
    unsigned char m_PadA0[0x10];
    int m_nCombatDifficulty;         // +0xb0
    int m_nPadB4;
    int m_nMinigameDifficulty;       // +0xb8
    unsigned char m_PadBc[0x8];
    int m_nSubtitles;                // +0xc4
    int m_nPadC8;
    int m_nRumble;                   // +0xcc
    int m_nMiniMapMode;              // +0xd0
    int m_nGore;            // +0xd4
    unsigned char m_PadD8[0xb4];
    int m_nShellChapter;             // +0x18c
    int m_nSaveGameSortAscending;    // +0x190
    int m_nMGStatus;                 // +0x194

    void LoadDefaults();
    void LoadFromIni();
};

void CGameOptions::LoadFromIni() {
    LoadDefaults();

    m_nSoundFXVolume = ReadIniInt("Sound", "SoundFXVolume", m_nSoundFXVolume, 0, 1);
    m_nMusicVolume = ReadIniInt("Sound", "MusicVolume", m_nMusicVolume, 0, 1);
    m_nMovieVolume = ReadIniInt("Sound", "MovieVolume", m_nMovieVolume, 0, 1);
    m_nVoiceVolume = ReadIniInt("Sound", "VoiceVolume", m_nVoiceVolume, 0, 1);
    m_nCombatDifficulty = ReadIniInt("Difficulty", "Combat", m_nCombatDifficulty, 0, 1);
    m_nMinigameDifficulty = ReadIniInt("Difficulty", "Minigame", m_nMinigameDifficulty, 0, 1);
    m_nActiveMinigameDifficulty = m_nMinigameDifficulty;
    m_nSubtitles = ReadIniInt("Feedback", "Subtitles", m_nSubtitles, 0, 1);
    m_nRumble = ReadIniInt("Feedback", "Rumble", m_nRumble, 0, 1);
    m_nMiniMapMode = ReadIniInt("Feedback", "MiniMapMode", m_nMiniMapMode, 0, 1);

    CAppSubSystem* pSub = g_pAppGlobals->m_pSubSystem;
    if (pSub->m_pPlatformConfig != 0 && pSub->m_pPlatformConfig->m_bLowGoreLocale == 0) {
        m_nGore = ReadIniInt("Feedback", "Gore", m_nGore, 0, 1);
    }

    m_nShellChapter = ReadIniInt("Game", "ShellChapter", m_nShellChapter, 0, 1);
    m_nSaveGameSortAscending = ReadIniInt("Game", "SaveGameSortAscending", m_nSaveGameSortAscending, 0, 1);
    m_nMGStatus = ReadIniInt("Minigame", "MGStatus", m_nMGStatus, 0, 1);

    if (ReadIniInt("Sound", "NoSound", 0, 0, 1) != 0) {
        m_nSubtitles = 0;
    }
    m_nActiveCombatDifficulty = m_nCombatDifficulty;
}
