// Function: je_crt_00457290
// Address:  0x00457290 (885 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:37:38.886Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457290
/*
 * Notes:
 * CGameOptions::ResetToDefaults (VA 0x00457290, 885 bytes, Engine_Runtime_CRT.cpp) initializes Jade Empire's player configuration object to its default audio, display, gameplay, controller mapping, and flyer minigame settings.
 * 
 * Parameters & Key Struct Layout:
 * - `this` (ECX): `CGameOptions*` holding subtitle/tooltip flags (+0x24, +0x28), volume sliders (+0x90..+0x9c), camera/difficulty/gamma (+0xa0..+0xac), gameplay flags (+0xb0..+0xe4), two bidirectional 10-slot action/key binding tables (`m_anActionToKeyA` +0xe8, `m_anActionToKeyB` +0x110, `m_anKeyToActionA` +0x138, `m_anKeyToActionB` +0x158), and minigame arrays (`m_anMinigameSpecial[3]` +0x198, `m_anMinigameUnlocked[10]` +0x1a4, `m_anMinigameHighScore[20]` +0x1cc).
 * 
 * Algorithm & Side Effects:
 * 1. Sets all four volume levels (`+0x90..+0x9c`) to `80` (`0x50`), clears camera invert and difficulty flags to `0`, sets `m_fGamma = 1.0f`, and enables default gameplay toggles (`1`) with control scheme `2`.
 * 2. Enables `m_nDefaultVibration` (`+0xcc`) only when both `g_nControllerFlagA` and `g_nControllerFlagB` are zero, and enables `m_nWidescreen` (`+0xd4`) when `g_pEngineConfig->m_pVideo->m_pModeDesc` is non-null with `m_nWindowedFlag == 0`.
 * 3. Resets both action-to-key arrays (`+0x110` and `+0xe8`) to `-1` and populates default bidirectional bindings for control sets B and A.
 * 4. Reads persistent flyer minigame data from the `"Minigame"` INI section using a 32-byte stack key buffer formatted with `sprintf`: `Special0..2`, `Unlocked0..9`, and `HighScore0..19` (pre-initializing each high score slot to `-1` before reading).
 * 5. Clears trailing state flags (`+0xd8`, `+0x190`, `+0x21c`) to `0` and sets `m_nMinigameEnabled` (`+0x18c`) to `1`.
 * 
 * Compiler Codegen Notes:
 * The 32-byte `char szKey[32]` buffer activates MSVC 7.1 `/GS` stack cookie protection (`sub esp, 0x28`, `__security_check_cookie`), while the two 10-element `-1` initialization loops fully unroll into `edi = -1` stores.
 */

#include "je_common.h"

extern uint32_t g_nControllerFlagA;
extern uint32_t g_nControllerFlagB;

struct CVideoModeDesc {
    uint8_t m_pad00[0x24];
    uint32_t m_nWindowedFlag;
};

struct CVideoSubsystem {
    uint8_t m_pad00[0x4];
    CVideoModeDesc* m_pModeDesc;
};

struct CEngineConfig {
    uint8_t m_pad00[0x10];
    CVideoSubsystem* m_pVideo;
};

extern CEngineConfig* g_pEngineConfig;

extern "C" {
    int sprintf(char* pBuf, const char* pszFmt, ...);
    int ReadIniInt(const char* pszSection, const char* pszKey, int nDefault, int nUnused, int bFlag);
}

class CGameOptions {
public:
    uint8_t m_pad00[0x24];
    int m_nSubtitles;
    int m_nTooltips;
    uint8_t m_pad2c[0x64];
    int m_nMasterVolume;
    int m_nMusicVolume;
    int m_nVoiceVolume;
    int m_nSfxVolume;
    int m_nCameraInvertX;
    int m_nCameraInvertY;
    int m_nDifficulty;
    float m_fGamma;
    int m_nVibration;
    int m_nAutoPause;
    int m_nGore;
    int m_nBloodEffects;
    int m_nShowTutorials;
    int m_nControlScheme;
    int m_nAutoTarget;
    int m_nDefaultVibration;
    int m_nShowDamage;
    int m_nWidescreen;
    int m_nUnusedD8;
    int m_nInvertFlight;
    int m_nAutoLevel;
    int m_nInvertLook;
    int m_anActionToKeyA[10];
    int m_anActionToKeyB[10];
    int m_anKeyToActionA[8];
    int m_anKeyToActionB[10];
    int m_nUnused180;
    int m_nUnused184;
    int m_nUnused188;
    int m_nMinigameEnabled;
    int m_nMinigameMode;
    int m_nMinigameState;
    int m_anMinigameSpecial[3];
    int m_anMinigameUnlocked[10];
    int m_anMinigameHighScore[20];
    int m_nMinigameFooter;

    inline void BindControlA(int nAction, int nKey) {
        m_anActionToKeyA[nAction] = nKey;
        m_anKeyToActionA[nKey] = nAction;
    }

    inline void BindControlB(int nAction, int nKey) {
        m_anActionToKeyB[nAction] = nKey;
        m_anKeyToActionB[nKey] = nAction;
    }

    void ResetToDefaults();
};

void CGameOptions::ResetToDefaults() {
    m_nMasterVolume = 80;
    m_nMusicVolume = 80;
    m_nSfxVolume = 80;
    m_nVoiceVolume = 80;

    m_nCameraInvertX = 0;
    m_nCameraInvertY = 0;
    m_nDifficulty = 0;
    m_fGamma = 1.0f;

    m_nVibration = 1;
    m_nAutoPause = 1;
    m_nGore = 1;
    m_nSubtitles = 1;
    m_nTooltips = 1;
    m_nBloodEffects = 1;
    m_nShowTutorials = 1;
    m_nControlScheme = 2;

    if (g_nControllerFlagA == 0 && g_nControllerFlagB == 0) {
        m_nDefaultVibration = 1;
    } else {
        m_nDefaultVibration = 0;
    }

    m_nAutoTarget = 1;
    m_nShowDamage = 1;

    CVideoModeDesc* pMode = g_pEngineConfig->m_pVideo->m_pModeDesc;
    if (pMode && pMode->m_nWindowedFlag == 0) {
        m_nWidescreen = 1;
    } else {
        m_nWidescreen = 0;
    }

    m_nInvertFlight = 0;
    m_nUnused180 = 0;
    m_nUnused184 = 0;
    m_nAutoLevel = 0;
    m_nInvertLook = 0;

    for (int i = 0; i < 10; ++i) {
        m_anActionToKeyB[i] = -1;
    }

    BindControlB(0, 0);
    BindControlB(1, 2);
    BindControlB(2, 9);
    BindControlB(3, 7);
    BindControlB(5, 1);
    BindControlB(9, 3);
    BindControlB(6, 5);
    BindControlB(7, 6);

    for (int i = 0; i < 10; ++i) {
        m_anActionToKeyA[i] = -1;
    }

    BindControlA(0, 0);
    BindControlA(1, 2);
    BindControlA(2, 1);
    BindControlA(3, 5);
    BindControlA(5, 3);
    BindControlA(4, 4);
    BindControlA(6, 7);
    BindControlA(7, 6);

    m_nMinigameState = 0;

    char szKey[32];
    for (int i = 0; i < 3; ++i) {
        sprintf(szKey, "Special%i", i);
        m_anMinigameSpecial[i] = ReadIniInt("Minigame", szKey, -1, 0, 1);
    }

    for (int i = 0; i < 10; ++i) {
        sprintf(szKey, "Unlocked%i", i);
        m_anMinigameUnlocked[i] = ReadIniInt("Minigame", szKey, -1, 0, 1);
    }

    for (int i = 0; i < 20; ++i) {
        m_anMinigameHighScore[i] = -1;
        sprintf(szKey, "HighScore%i", i);
        m_anMinigameHighScore[i] = ReadIniInt("Minigame", szKey, -1, 0, 1);
    }

    m_nUnusedD8 = 0;
    m_nMinigameMode = 0;
    m_nMinigameFooter = 0;
    m_nMinigameEnabled = 1;
}
