// Function: je_game_0048bb20
// Address:  0x0048bb20 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-22T13:02:39.735Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048bb20
/*
 * Notes:
 * Purpose: a thin logic-layer bridge that asks the scene system for a position vector (a fallback returning (-1,-1,-1) when no scene is active) and forwards that Vector3 to a manager service located at offset 0x9c of the global logic manager (ds:0x76c924). Inputs: two unused stack arguments (calling convention __stdcall with ret 8, matching the surrounding GameLogic API helpers), no object state. Output: 0 when the service accepts the vector, -99 when it rejects it; the return value is computed with the standard boolean mask ((x!=0)?-1:0)&0x63 - 99. ABI details: the getter is a plain cdecl free function taking a Vector3* out pointer and returning the same pointer; the service method is __thiscall taking a 12-byte Vector3 by value and returning int, cleaning 12 bytes itself. Codegen invariants: local frame is 0xc bytes, ESI holds the service pointer across the getter call, the getter call does not add esp,4 because its pushed argument slot is intentionally consumed by the subsequent sub esp,8 plus 12-byte struct copy, and the returned pointer is dereferenced before passing so the copy loads the three dwords from the pointer in EAX. Engine role: part of the BioWare Odyssey/Aurora gameplay scripting/logic glue, likely turning scene coordinates into a queued game action.
 */

#include "je_common.h"

struct Service {
    int Send(Vector3 v);
};

struct CLogicMgr {
    char pad000[0x9c];
    Service* m_pService;
};

extern CLogicMgr* g_pLogicMgr;

Vector3* GetSceneVector(Vector3* out);

int __stdcall sub_0048bb20(int a, int b)
{
    Vector3 v;
    Service* pService = g_pLogicMgr->m_pService;
    Vector3* r = GetSceneVector(&v);
    int s = pService->Send(*r);
    return s ? 0 : -99;
}
