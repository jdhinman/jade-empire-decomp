// Function: je_game_004845c0
// Address:  0x004845c0 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:35.708Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004845c0
/*
 * Notes:
 * Purpose: Game-logic / script-command bridge in BioWare_GameLogic.cpp that pops/reads a 32-bit argument via je_crt_006948f0, dispatches it to the target object returned by je_game_00424700 via je_game_004e6c90, and pushes/writes the return value back via je_crt_00694940.
 * 
 * Struct Offsets: Global pointer g_pGameGlobal exposes CStream9C* at +0x9c (with __thiscall methods ReadInt(int*) and WriteInt(int)) and CContextA0* at +0xa0 (with __thiscall method GetObj() returning CTargetObj*).
 * 
 * ABI & Codegen Rationale: Uses __stdcall with two unused 4-byte parameters (ret 0x8). Caching m_pA0 and m_p9c into local variables before calling GetObj() prevents MSVC 7.1 from reloading the global pointer across the call, pinning stream in esi and obj in edi while allocating the 4-byte local val via push ecx at [esp+0x8]. The conditional return value (0 vs -99) lowers to branchless neg/sbb/and 0x63/add 0xffffff9d.
 * 
 * Edge Cases: Returns -100 (0xffffff9c) immediately if ReadInt(&val) returns 0, skipping both Eval and WriteInt. Returns -99 (0xffffff9d) if WriteInt returns 0, or 0 on success.
 */

#include "je_common.h"

struct CTargetObj {
    int Eval(int val);
};

struct CContextA0 {
    CTargetObj* GetObj();
};

struct CStream9C {
    int ReadInt(int* out);
    int WriteInt(int val);
};

struct CGameGlobal {
    uint8_t pad[0x9c];
    CStream9C* m_p9c;
    CContextA0* m_pA0;
};

extern CGameGlobal* g_pGameGlobal;

int __stdcall sub_004845c0(int a1, int a2) {
    CContextA0* ctx = g_pGameGlobal->m_pA0;
    CStream9C* stream = g_pGameGlobal->m_p9c;
    CTargetObj* obj = ctx->GetObj();
    int val;
    if (!stream->ReadInt(&val)) {
        return -100;
    }
    return stream->WriteInt(obj->Eval(val)) ? 0 : -99;
}
