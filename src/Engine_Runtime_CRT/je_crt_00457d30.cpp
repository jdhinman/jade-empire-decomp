// Function: je_crt_00457d30
// Address:  0x00457d30 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:10:24.910Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457d30
/*
 * Notes:
 * CGamePauseGuard::CGamePauseGuard (Engine_Runtime_CRT.cpp) is the constructor for a reference-counted RAII pause guard used across UI panels and runtime modal flows to pause gameplay cleanly while allowing nested pause scopes.
 * 
 * Parameters and state:
 * - Implicit __thiscall receiver (this in ECX): 4-byte polymorphic object containing only its vtable pointer at +0x00 (virtual destructor at slot 0 decrements s_nLockCount and unpauses via SetPauseState(0, 0) when the count reaches zero).
 * - Static global CGamePauseGuard::s_nLockCount (int): active nesting depth of pause guards.
 * - Global g_pClientExoApp (CClientExoApp*): client application singleton owning SetPauseState(int bPause, int bForce).
 * 
 * Algorithm and side effects:
 * - Initializes the object's vtable pointer to the CGamePauseGuard vtable.
 * - Tests s_nLockCount == 0; on the first active guard, invokes g_pClientExoApp->SetPauseState(1, 0) to enter the paused state without forcing an override flag.
 * - Increments s_nLockCount unconditionally and returns this in EAX.
 * 
 * Edge cases and codegen notes:
 * - Assumes g_pClientExoApp is non-NULL whenever s_nLockCount transitions from 0 to 1.
 * - Compiled under MSVC 7.1 (/O2 /G7 /Oy), preserving this in ESI across the SetPauseState call and emitting "add DWORD PTR ds:<s_nLockCount>, 1" (Pentium 4 tuning avoids inc on memory operands) before restoring ESI and returning this in EAX.
 */

#include "je_common.h"

class CClientExoApp {
public:
    void SetPauseState(int bPause, int bForce);
};

extern CClientExoApp* g_pClientExoApp;

class CGamePauseGuard {
public:
    CGamePauseGuard();
    virtual ~CGamePauseGuard();

    static int s_nLockCount;
};

int CGamePauseGuard::s_nLockCount = 0;

CGamePauseGuard::CGamePauseGuard() {
    if (s_nLockCount == 0) {
        g_pClientExoApp->SetPauseState(1, 0);
    }
    ++s_nLockCount;
}
