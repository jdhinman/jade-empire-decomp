// Function: je_crt_00457b10
// Address:  0x00457b10 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:58:26.523Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457b10
/*
 * Notes:
 * Subsystem: Flyer Minigame High-Score Persistence (`CMinigameProfile::RecordHighScore`, Engine_Runtime_CRT.cpp).
 * Role: Checks whether a newly achieved minigame stage score beats the stored record for `nStage` (`0..19`); if so, updates `m_aHighScores[nStage]` and persists the entry `"HighScore%i"` under the `"Minigame"` INI section before saving the profile and returning whether a new high score was set.
 * 
 * Parameters & Key Struct Offsets (`CMinigameProfile*` in `ecx`):
 * - `+0x1cc`: `int m_aHighScores[20]` (20-entry per-stage high-score table).
 * - `nStage` (`int`, `[esp+0x4]`): zero-based minigame stage index (bounds-checked to `0 <= nStage < 20`).
 * - `nScore` (`int`, `[esp+0x8]`): candidate score to record (`ret 0x8`).
 * 
 * Algorithm & Codegen Details:
 * Allocates a 32-byte stack buffer `char szKey[32]` protected by an MSVC `/GS` security cookie (`sub esp, 0x24`, cookie at `[esp+0x20]`, verified via `__security_check_cookie` at `0x6b2a40`). If `0 <= nStage < 20` and `m_aHighScores[nStage] < nScore`, updates `m_aHighScores[nStage]`, formats `sprintf(szKey, "HighScore%i", nStage)` (`0x6b2f2b`), calls `WriteProfileInt("Minigame", szKey, nScore, 0)` (`0x597ef0`), and sets the return flag `bNewHigh = 1`; otherwise `bNewHigh = 0`. Unconditionally calls `SaveProfile()` (`0x457610`) before returning `bNewHigh`. Modders supporting more than 20 Flyer stages can hook this bounds check and the `"Minigame"` profile keys.
 */

#include <stdio.h>

extern "C" void WriteProfileInt(const char* sSection, const char* sKey, int nValue, int nFlags);

class CMinigameProfile {
public:
    unsigned char m_pad00[0x1cc];
    int m_aHighScores[20];            // +0x1cc

    void SaveProfile();
    int RecordHighScore(int nStage, int nScore);
};

int CMinigameProfile::RecordHighScore(int nStage, int nScore) {
    int bNewHigh;
    if (nStage >= 0 && nStage < 20 && m_aHighScores[nStage] < nScore) {
        m_aHighScores[nStage] = nScore;
        char szKey[32];
        sprintf(szKey, "HighScore%i", nStage);
        WriteProfileInt("Minigame", szKey, nScore, 0);
        bNewHigh = 1;
    } else {
        bNewHigh = 0;
    }
    SaveProfile();
    return bNewHigh;
}
