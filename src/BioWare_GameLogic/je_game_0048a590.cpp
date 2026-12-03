// Function: je_game_0048a590
// Address:  0x0048a590 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:39.095Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048a590
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method (VA 0x0048A590, 79 bytes, ret 0x8) taking two unused 32-bit stack arguments and ignoring the incoming this pointer. Purpose: allocates a 4-byte stack local handle (via push ecx) and calls the query helper je_crt_00694970 (__thiscall on global engine field +0x9C) with &handle. Edge case: if QueryHandle returns 0, the method returns -100 (0xFFFFFF9C) immediately without touching the render subsystem. Otherwise, it calls je_game_004246d0 (__thiscall on global engine field +0xA0) to retrieve an object pointer, loads its device interface pointer at offset +0x1C8, invokes virtual slot +0x04 (second vtable entry), passes the retrieved handle to __cdecl je_render_005d4bf0 (caller cleans 4 bytes), and returns 0. ABI/codegen rationale: binding subA, subB, and sub to local variables guides MSVC register allocation to load the global pointer into EAX, this pointers directly into ECX, and &handle/vtable into EDX without extra EAX->ECX register copies.
 */

#include "je_common.h"

struct RenderDeviceVtbl {
    virtual void vfn_00();
    virtual void vfn_04();
};

struct EngineSubsystem {
    uint8_t pad00[0x1c8];
    RenderDeviceVtbl *m_pDevice;
};

struct SubSystemA {
    int32_t QueryHandle(void **outHandle);
};

struct SubSystemB {
    EngineSubsystem *GetSubsystem();
};

struct GlobalEngine {
    uint8_t pad00[0x9c];
    SubSystemA *m_pSubA;
    SubSystemB *m_pSubB;
};

extern GlobalEngine *g_pEngine;
extern "C" void RenderCleanup(void *handle);

struct GameLogicHandler {
    int32_t sub_0048a590(int32_t arg1, int32_t arg2);
};

int32_t GameLogicHandler::sub_0048a590(int32_t arg1, int32_t arg2) {
    void *handle;
    SubSystemA *subA = g_pEngine->m_pSubA;
    if (!subA->QueryHandle(&handle)) {
        return -100;
    }
    SubSystemB *subB = g_pEngine->m_pSubB;
    EngineSubsystem *sub = subB->GetSubsystem();
    sub->m_pDevice->vfn_04();
    RenderCleanup(handle);
    return 0;
}
