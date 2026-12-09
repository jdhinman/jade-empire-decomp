// Function: je_render_0067f160
// Address:  0x0067f160 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:32:37.178Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0067f160
/*
 * Notes:
 * CMovieUpdateState::UpdatePlayback polls the movie player and application state to determine whether movie playback should stop (0), continue running (1), or transition on completion while recording the stop timestamp (2).
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 0 stack args, saved in `edi`): `CMovieUpdateState*` containing `int m_bCheckVideo` at `+0x0` and `int m_bSkipAudioCheck` at `+0x4`.
 * - `g_pGameApp` (`0x76c924`, cached in `esi` after `IsPlaying()`): `CGameApp*` with `unsigned __int64 m_nLastMovieStopTime` at `+0x50`, embedded `CMoviePlayer m_moviePlayer` at `+0xDC` (`GetCurrentMovie` at `0x667610`, `IsPlaying` at `0x666420`), `int m_bMoviePaused` at `+0xD458`, and `int m_bForceContinue` at `+0xED48`.
 * - `CActiveMovieInfo` (saved in `ebx`): holds `unsigned int m_nVideoHandle` at `+0x0` and `unsigned int m_nAudioHandle` at `+0x1C`.
 * - `g_pExoBase->m_pTimer` (`+0x4`): `CExoTimer*` exposing 64-bit `GetHighResTime()` (`0x653190`).
 * - `g_bAppShuttingDown` (`0x76c921`): global shutdown byte; `g_nMovieFinishedSentinel` (`0x75b528`): sentinel address indicating finished stream handles.
 * 
 * Algorithm and Side Effects:
 * 1. Fetches `pInfo = g_pGameApp->m_moviePlayer.GetCurrentMovie()` and returns `0` if `g_bAppShuttingDown == 1`.
 * 2. Queries `IsPlaying()`; if not playing and `!pApp->m_bMoviePaused`, stores `g_pExoBase->m_pTimer->GetHighResTime()` into `pApp->m_nLastMovieStopTime` and returns `2`.
 * 3. If `m_bCheckVideo || pApp->m_bForceContinue` and `pInfo->m_nVideoHandle` is `0xFFFFFFFF` or `&g_nMovieFinishedSentinel`, returns `0`.
 * 4. If `(m_bCheckVideo && !m_bSkipAudioCheck) || pApp->m_bForceContinue` and `pInfo->m_nAudioHandle` is `1` or `&g_nMovieFinishedSentinel`, returns `0`.
 * 5. Otherwise returns `1`.
 * 
 * Edge Cases and Compiler Details:
 * - Caching `CGameApp* pApp = g_pGameApp;` immediately after `IsPlaying()` causes MSVC 7.1 to shrink-wrap `push esi` past the shutdown guard, allocate `esi = pApp`, `edi = this`, `ebx = pInfo`, and emit the exact 67-instruction zero-frame body.
 */

struct CExoTimer {
    unsigned __int64 GetHighResTime();
};

struct CExoBase {
    unsigned char m_pad00[0x4];
    CExoTimer* m_pTimer;
};

extern CExoBase* g_pExoBase;

struct CActiveMovieInfo {
    unsigned int m_nVideoHandle;
    unsigned char m_pad04[0x18];
    unsigned int m_nAudioHandle;
};

struct CMoviePlayer {
    CActiveMovieInfo* GetCurrentMovie();
    int IsPlaying();
};

struct CGameApp {
    unsigned char m_pad00[0x50];
    unsigned __int64 m_nLastMovieStopTime;
    unsigned char m_pad58[0x84];
    CMoviePlayer m_moviePlayer;
    unsigned char m_padDC_rest[0xd37b];
    int m_bMoviePaused;
    unsigned char m_padD45C[0x18ec];
    int m_bForceContinue;
};

extern CGameApp* g_pGameApp;
extern unsigned char g_bAppShuttingDown;
extern unsigned int g_nMovieFinishedSentinel;

class CMovieUpdateState {
public:
    int m_bCheckVideo;
    int m_bSkipAudioCheck;

    int UpdatePlayback();
};

int CMovieUpdateState::UpdatePlayback() {
    CActiveMovieInfo* pInfo = g_pGameApp->m_moviePlayer.GetCurrentMovie();
    if (g_bAppShuttingDown == 1) {
        return 0;
    }

    int bPlaying = g_pGameApp->m_moviePlayer.IsPlaying();
    CGameApp* pApp = g_pGameApp;
    if (!bPlaying && !pApp->m_bMoviePaused) {
        pApp->m_nLastMovieStopTime = g_pExoBase->m_pTimer->GetHighResTime();
        return 2;
    }

    if (m_bCheckVideo || pApp->m_bForceContinue) {
        if (pInfo->m_nVideoHandle == 0xffffffff || pInfo->m_nVideoHandle == (unsigned int)&g_nMovieFinishedSentinel) {
            return 0;
        }
    }

    if ((m_bCheckVideo && !m_bSkipAudioCheck) || pApp->m_bForceContinue) {
        if (pInfo->m_nAudioHandle == 1 || pInfo->m_nAudioHandle == (unsigned int)&g_nMovieFinishedSentinel) {
            return 0;
        }
    }

    return 1;
}
