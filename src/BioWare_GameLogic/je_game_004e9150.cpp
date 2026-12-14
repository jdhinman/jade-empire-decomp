// Function: je_game_004e9150
// Address:  0x004e9150 (166 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:55:22.812Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e9150
/*
 * Notes:
 * Subsystem: Game Idle / Activity Timer Monitor (`CIdleStateMonitor::UpdateIdleFlag`).
 * 
 * Role:
 * Monitors elapsed player-inactivity time while the client application is in active gameplay state (`m_nAppState == 5`). Computes elapsed microseconds since `g_pClientExoApp->m_nLastActivityTime` using the high-resolution timer, converts to seconds, and sets the owner's `m_bIdleActive` flag when inactivity exceeds `7.0` seconds and the monitor is in state `0x106e` (or clears `m_bIdleActive` once activity resumes within 7 seconds).
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX` saved in `EBX`, `CIdleStateMonitor*`):
 *   - `+0x00`: `int m_nCurrentState` — compared against `0x106e` before enabling idle mode.
 *   - `+0x14`: `CIdleOwner* m_pOwner` (`+0xf8` = `int m_bIdleActive`).
 * - Global `g_pClientExoApp` (`0x76c924`):
 *   - `+0x38`: `int m_nAppState` — early returns unless equal to `5`.
 *   - `+0x50`: `unsigned __int64 m_nLastActivityTime` — last input/activity timestamp in microseconds.
 * - Global `g_pExoBase` (`0x76c588`): `+0x04` -> `CExoTimers::GetHighResolutionTimer()` (`0x653190`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `g_pClientExoApp->m_nAppState != 5`.
 * 2. Loads `nLast = g_pClientExoApp->m_nLastActivityTime` into `ESI:EDI`, queries `GetHighResolutionTimer()`, and computes `nElapsed = now - nLast`.
 * 3. Converts `unsigned __int64 nElapsed` to `float`, scales by `1e-6f` (`0x358637bd`), and compares against `7.0f`.
 * 4. If `> 7.0f`: sets `m_pOwner->m_bIdleActive = 1` when `m_nCurrentState == 0x106e && m_pOwner->m_bIdleActive == 0`. Otherwise clears `m_pOwner->m_bIdleActive = 0` when non-zero.
 * 
 * Edge Cases & Codegen:
 * - Hoisting `nLast` before `GetHighResolutionTimer()` preserves `ESI:EDI` for the 64-bit timestamp and `EBX` for `this`, matching MSVC 7.1's inline `unsigned __int64 -> float` conversion (`fild` + sign-bit adjustment + `fchs` + `faddp`).
 */

class CExoTimers {
public:
    unsigned __int64 GetHighResolutionTimer();
};

struct CExoBase {
    unsigned char m_pad00[0x04];
    CExoTimers* m_pTimers;
};

struct CClientExoApp {
    unsigned char m_pad00[0x38];
    int m_nAppState;
    unsigned char m_pad3c[0x14];
    unsigned __int64 m_nLastActivityTime;
};

extern CExoBase* g_pExoBase;
extern CClientExoApp* g_pClientExoApp;

struct CIdleOwner {
    unsigned char m_pad00[0xf8];
    int m_bIdleActive;
};

class CIdleStateMonitor {
public:
    int m_nCurrentState;
    unsigned char m_pad04[0x10];
    CIdleOwner* m_pOwner;

    void UpdateIdleFlag();
};

void CIdleStateMonitor::UpdateIdleFlag() {
    if (g_pClientExoApp->m_nAppState != 5) {
        return;
    }

    unsigned __int64 nLast = g_pClientExoApp->m_nLastActivityTime;
    unsigned __int64 nElapsed = g_pExoBase->m_pTimers->GetHighResolutionTimer() - nLast;
    if ((float)nElapsed * 0.000001f > 7.0f) {
        if (this->m_nCurrentState == 0x106e && this->m_pOwner->m_bIdleActive == 0) {
            this->m_pOwner->m_bIdleActive = 1;
        }
    } else if (this->m_pOwner->m_bIdleActive != 0) {
        this->m_pOwner->m_bIdleActive = 0;
    }
}
