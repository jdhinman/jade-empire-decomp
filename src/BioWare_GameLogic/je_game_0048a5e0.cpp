// Function: je_game_0048a5e0
// Address:  0x0048a5e0 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:29.449Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048a5e0
/*
 * Notes:
 * Purpose: Reads a signed 32-bit integer option/setting from the global application manager's input/config subsystem, clamps values above 4 down to 4, and applies the clamped value to a subsystem inside the active game object. Struct offsets: g_pAppManager->m_pInputHandler at +0x9c (je_crt_006948f0 takes int32_t* outVal and returns non-zero on success), g_pAppManager->m_pGameContext at +0xa0 (je_game_00424700 returns the target game object pointer), and m_subSystem at +0x998 on that returned object (je_game_004acc30 consumes the clamped int32_t). ABI & codegen: Compiled as __stdcall with two unused 32-bit stack arguments (ret 0x8). A 4-byte stack slot for val is allocated/freed via push ecx / pop ecx. Assigning intermediate local pointers (app, input, ctx, obj) causes MSVC 2003 /O2 to load g_pAppManager into EAX at both reads and pass &val via EDX, matching the exact register allocation. Edge cases: Returns -100 (0xffffff9c) immediately if the read call returns 0; negative or zero values are not lower-clamped and pass straight through to the +0x998 subobject method, while values > 4 are capped at 4.
 */

#include "je_common.h"

struct CInputHandler {
    int32_t ReadOption(int32_t* outVal);
};

struct CSubSystem {
    void SetValue(int32_t val);
};

struct CGameSubObj {
    uint8_t pad_0[0x998];
    CSubSystem m_subSystem;
};

struct CGameContext {
    CGameSubObj* GetGameSubObj();
};

struct CAppManager {
    uint8_t pad_0[0x9c];
    CInputHandler* m_pInputHandler;
    CGameContext* m_pGameContext;
};

extern CAppManager* g_pAppManager;

int32_t __stdcall sub_0048a5e0(int32_t arg0, int32_t arg1) {
    int32_t val;
    CAppManager* app = g_pAppManager;
    CInputHandler* input = app->m_pInputHandler;
    if (!input->ReadOption(&val)) {
        return -100;
    }
    if (val > 4) {
        val = 4;
    }
    CGameContext* ctx = g_pAppManager->m_pGameContext;
    CGameSubObj* obj = ctx->GetGameSubObj();
    obj->m_subSystem.SetValue(val);
    return 0;
}
