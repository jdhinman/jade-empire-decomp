// Function: je_game_00488dc0
// Address:  0x00488dc0 (158 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:03:44.825Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488dc0
/*
 * Notes:
 * Purpose: sub_00488dc0 (BioWare_GameLogic.cpp) is a 2-argument __stdcall callback (both stack arguments unused, matching a script/engine command handler signature) that constructs a temporary 12-byte RAII object (LocalData, ctor je_crt_00653480, dtor je_render_005a1a50), copies a field from offset +0x9f4 of the active GameState returned by g_pAppManager->m_subA0->GetState() (je_game_00424700) into it via je_crt_00653700, and submits it to g_pAppManager->m_sub9c->Process(&local) (je_crt_00694b40). Struct offsets: g_pAppManager holds m_sub9c at +0x9c and m_subA0 at +0xa0; GameState holds the copied member at +0x9f4; LocalData is 12 bytes (0xc) allocated at [esp] with SEH state 0 active across the body and reset to -1 before destruction. ABI/Codegen rationale: Under MSVC .NET 2003 /O2 /EHsc, caching g_pAppManager->m_sub9c in a local before calling m_subA0->GetState() keeps m_sub9c in esi across both calls, and returning -99 (0xffffff9d) on !Process() and 0 otherwise emits the exact duplicated ~LocalData() epilogues with jne jumping to the zero-return path. Edge cases: Assumes g_pAppManager, m_subA0, m_sub9c, and GetState() are non-null; exceptions thrown during GetState, CopyFrom, or Process unwind LocalData via the fs:0 SEH handler.
 */

#include "je_common.h"

struct LocalData {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;

    LocalData();
    ~LocalData();
    void CopyFrom(const void* src);
};

struct GameState {
    uint8_t m_pad[0x9f4];
    uint32_t m_field9f4;
};

struct SubSystemA0 {
    GameState* GetState();
};

struct SubSystem9C {
    int32_t Process(LocalData* data);
};

struct AppManager {
    uint8_t m_pad[0x9c];
    SubSystem9C* m_sub9c;
    SubSystemA0* m_subA0;
};

extern AppManager* g_pAppManager;

int32_t __stdcall sub_00488dc0(int32_t unusedA, int32_t unusedB) {
    LocalData local;
    SubSystem9C* sub9c = g_pAppManager->m_sub9c;
    GameState* state = g_pAppManager->m_subA0->GetState();
    local.CopyFrom(&state->m_field9f4);
    if (!sub9c->Process(&local)) {
        return -99;
    }
    return 0;
}
