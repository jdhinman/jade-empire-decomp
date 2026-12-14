// Function: je_res_00656c40
// Address:  0x00656c40 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:20:33.360Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00656c40
/*
 * Notes:
 * Role & Subsystem:
 * CRes::Request (VA 0x00656C40, 51 bytes, Resource_Scripting.cpp / originally `exoresman.cpp`) is a convenience wrapper on the BioWare Aurora `CRes` resource handle class that requests asynchronous/cached loading of the resource through the global resource manager singleton `g_pExoResMan`.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): Pointer to the `CRes` resource object being requested.
 * - `g_pExoResMan` (VA 0x0076AD7C): Global `CExoResMan*` singleton pointer.
 * - `g_pExoBase` (VA 0x0076C588): Global `CExoBase*` pointer; offset `+0x08` stores `CExoDebug* m_pExoDebug`.
 * - Returns `int` (EAX): Status/success code forwarded directly from `CExoResMan::Request(CRes*)` (VA 0x00655F10).
 * 
 * Algorithm & Edge Cases:
 * Checks whether `g_pExoResMan` is null. If null, it fires BioWare's debug assertion `g_pExoBase->m_pExoDebug->Assert(1250, ".\\exoresman.cpp", 0)` (VA 0x005A3290) before proceeding unconditionally to invoke `g_pExoResMan->Request(this)`. Inside `CExoResMan::Request`, if the resource is valid, not flagged as busy/invalid (`!(m_nFlags & 4)`), and already has an active request count (`m_nRequests > 0` at `+0x06`), the reference count is incremented and `1` is returned; otherwise it dispatches to the underlying loader.
 * 
 * Compiler Codegen:
 * Under MSVC .NET 2003 `/O2`, `cmp DWORD PTR [g_pExoResMan], 0` is scheduled before `push esi; mov esi, ecx`, preserving `this` in `esi` across the conditional `Assert` call. Because `CExoResMan::Request` takes `this` as a stack argument (`ret 4`), the final call cannot be sibling tail-called and executes `mov ecx, [g_pExoResMan]; push esi; call; pop esi; ret`.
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
    int Request(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;
extern CExoBase* g_pExoBase;

class CRes {
public:
    int Request();
};

int CRes::Request() {
    if (!g_pExoResMan) {
        g_pExoBase->m_pExoDebug->Assert(1250, ".\\exoresman.cpp", 0);
    }
    return g_pExoResMan->Request(this);
}
