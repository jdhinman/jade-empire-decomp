// Function: je_game_00682de0
// Address:  0x00682de0 (222 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:44:50.010Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00682de0
/*
 * Notes:
 * Updates the end-of-stage screen fade-out and optional outro movie handoff in the Jade Empire shooter minigame (`CShooterGame::UpdateFadeOut`, `BioWare_GameLogic.cpp`, `__thiscall`, `ret 0x4`, called by `0x00683e20`).
 * 
 * Parameters & key offsets:
 * - `this` (`ECX`): `CShooterGame` holding `float m_fFadeDuration` (`+0x310`), `uint8_t m_bFadeStarted` (`+0x2aae1`), `CResRef m_resOutroMovie` (`+0x2ac00`, 16 bytes), and `int m_bMovieFailed` (`+0x2ac10`).
 * - `fDeltaTime`: Frame time step in seconds accumulated into static `float s_fFadeTimer` (`0x008885e0`).
 * - `g_pAppManager` (`0x0076c924`): holds `CMoviePlayer*` at `+0xb0` (`PlayMovie` at `0x006801b0`) and `CGuiManager*` at `+0xb4` (`StartScreenFade` at `0x0055d840`).
 * 
 * Algorithm & side effects:
 * 1. On the first call while `m_bFadeStarted == 0`, starts a fade to black via `g_pAppManager->m_pGuiManager->StartScreenFade(0, 0, m_fFadeDuration, ColorVec(0.0f, 0.0f, 0.0f))` and sets `m_bFadeStarted = 1`.
 * 2. Advances `s_fFadeTimer += fDeltaTime` and returns early while `s_fFadeTimer < m_fFadeDuration`.
 * 3. Once the fade completes (`s_fFadeTimer >= m_fFadeDuration`):
 *    - If `m_resOutroMovie != ""` (`0x00654f00`) and `m_bMovieFailed == 0`, invokes `PlayMovie(m_resOutroMovie)` and stores `(result == -1)` into `m_bMovieFailed`. If `m_bMovieFailed == 0` (movie did not return `-1`), calls `FinishMinigame()` (`0x006828a0`).
 *    - Otherwise calls `FinishMinigame()` directly.
 *    - Resets `s_fFadeTimer = 0.0f`.
 * 
 * Compiler codegen notes:
 * - Constructing `ColorVec(0.0f, 0.0f, 0.0f)` in-place produces the exact 12-byte temporary frame (`sub esp, 0xc`) and per-component copy into the outgoing by-value parameter slot, and `s_fFadeTimer += fDeltaTime; if (s_fFadeTimer >= m_fFadeDuration)` emits `fld; fadd; fst; fcomp; fnstsw ax; test ah, 0x1; jne`.
 */

struct ColorVec {
    float r;
    float g;
    float b;

    ColorVec(float fr, float fg, float fb) : r(fr), g(fg), b(fb) {}
};

struct CResRefVal {
    char m_resRef[16];

    int operator!=(const char* pszOther);
};

struct CGuiManager {
    void StartScreenFade(int nParam1, int nParam2, float fDuration, ColorVec vColor);
};

struct CMoviePlayer {
    int PlayMovie(const CResRefVal& rMovieResRef);
};

struct CExoApp {
    uint8_t m_aPad00[0xb0];
    CMoviePlayer* m_pMoviePlayer; // +0xb0
    CGuiManager* m_pGuiManager;   // +0xb4
};

extern CExoApp* g_pAppManager;

struct CShooterGame {
    uint8_t m_aPad00[0x310];
    float m_fFadeDuration;        // +0x310
    uint8_t m_aPad314[0x2a7cd];
    uint8_t m_bFadeStarted;       // +0x2aae1
    uint8_t m_aPad2AAE2[0x11e];
    CResRefVal m_resOutroMovie;   // +0x2ac00
    int m_bMovieFailed;           // +0x2ac10

    void FinishMinigame();
    void UpdateFadeOut(float fDeltaTime);
};

void CShooterGame::UpdateFadeOut(float fDeltaTime)
{
    static float s_fFadeTimer = 0.0f;

    if (!m_bFadeStarted) {
        g_pAppManager->m_pGuiManager->StartScreenFade(
            0,
            0,
            m_fFadeDuration,
            ColorVec(0.0f, 0.0f, 0.0f));
        m_bFadeStarted = 1;
    }

    s_fFadeTimer += fDeltaTime;
    if (s_fFadeTimer >= m_fFadeDuration) {
        if (m_resOutroMovie != "" && !m_bMovieFailed) {
            m_bMovieFailed = (g_pAppManager->m_pMoviePlayer->PlayMovie(m_resOutroMovie) == -1);
            if (!m_bMovieFailed) {
                FinishMinigame();
            }
        } else {
            FinishMinigame();
        }
        s_fFadeTimer = 0.0f;
    }
}
