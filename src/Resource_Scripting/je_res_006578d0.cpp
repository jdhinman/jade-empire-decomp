// Function: je_res_006578d0
// Address:  0x006578d0 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:21:23.352Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006578d0
/*
 * Notes:
 * Role & Subsystem:
 * CRes::Demand (VA 0x006578D0, 51 bytes, Resource_Scripting.cpp / originally `exoresman.cpp`) is a convenience wrapper on the BioWare Aurora `CRes` base resource handle that synchronously demands (loads or pins) the resource's underlying data buffer via the global `g_pExoResMan` singleton.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): Pointer to the `CRes` resource instance to demand.
 * - `g_pExoResMan` (VA 0x0076AD7C): Global `CExoResMan*` resource manager singleton pointer.
 * - `g_pExoBase` (VA 0x0076C588): Global `CExoBase*` pointer; offset `+0x08` stores `CExoDebug* m_pExoDebug`.
 * - Returns `void*` (EAX): Pointer to the loaded resource payload returned by `CExoResMan::Demand(CRes*)` (VA 0x006570F0), or null if the resource handle or its ID at `+0x08` is invalid (`-1`).
 * 
 * Algorithm & Edge Cases:
 * Verifies that `g_pExoResMan` is non-null; if null, it invokes `g_pExoBase->m_pExoDebug->Assert(1112, ".\\exoresman.cpp", 0)` (line `0x458`, VA 0x005A3290) before unconditionally forwarding `this` to `g_pExoResMan->Demand(this)`. Callers include animation, gameplay, and resource loaders (`je_anim_004a7190`, `je_game_004ad2d0`, `je_res_006501b0`).
 * 
 * Compiler Codegen:
 * Under MSVC .NET 2003 `/O2`, the global null check `cmp DWORD PTR [g_pExoResMan], 0` precedes `push esi; mov esi, ecx` to preserve `this` across the conditional `Assert` call. Because `CExoResMan::Demand` is a `__thiscall` method taking `CRes*` on the stack (`ret 4`), the final call is not sibling tail-called and finishes with `mov ecx, [g_pExoResMan]; push esi; call; pop esi; ret`.
 */

#include "je_common.h"

class CRes;

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

class CExoResMan {
public:
    void* Demand(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;
extern CExoBase* g_pExoBase;

class CRes {
public:
    void* Demand();
};

void* CRes::Demand() {
    if (!g_pExoResMan) {
        g_pExoBase->m_pExoDebug->Assert(1112, ".\\exoresman.cpp", 0);
    }
    return g_pExoResMan->Demand(this);
}
