// Function: je_game_0049c370
// Address:  0x0049c370 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:44:44.952Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049c370
/*
 * Notes:
 * BioWare_GameLogic.cpp __stdcall callback/command handler (VA 0x0049C370, 83 bytes, 2 unused 32-bit stack arguments, ret 0x8). On entry, it allocates a 4-byte local uint32_t initialized to 0 and retrieves a manager pointer at offset +0x9C from the global application singleton (via inline getter GetMgr9c), passing &val to __thiscall je_crt_006948f0. If that lookup returns 0 (failure or missing entry), the function returns -100 (0xFFFFFF9C). Otherwise it reloads the global singleton, fetches the secondary manager at offset +0xA0 (via inline getter GetMgrA0), calls __thiscall je_game_00424700 with arguments (0x36, val, -1, 2.0f), invokes __thiscall je_crt_004be030 on the returned object pointer, and returns 0. Using inline getters on GlobalApp causes MSVC .NET 2003 (/O2 /Ob2) to allocate eax for the singleton pointer and edx for &val in the prologue, matching all 25 instructions identically.
 */

#include "je_common.h"

struct SubObj {
    void Method004be030();
};

struct Mgr9c {
    int32_t Method006948f0(uint32_t *outVal);
};

struct MgrA0 {
    SubObj *Method00424700(int32_t a, uint32_t b, int32_t c, float d);
};

struct GlobalApp {
    uint8_t pad00[0x9c];
    Mgr9c *mgr9c;
    MgrA0 *mgrA0;
    Mgr9c *GetMgr9c() { return mgr9c; }
    MgrA0 *GetMgrA0() { return mgrA0; }
};

extern GlobalApp *g_pApp;

int32_t __stdcall sub_0049c370(int32_t arg1, int32_t arg2) {
    uint32_t val = 0;
    if (!g_pApp->GetMgr9c()->Method006948f0(&val)) {
        return -100;
    }
    g_pApp->GetMgrA0()->Method00424700(0x36, val, -1, 2.0f)->Method004be030();
    return 0;
}
