// Function: je_res_00657890
// Address:  0x00657890 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:20:40.908Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657890
/*
 * Notes:
 * CRes::CancelRequest (0x00657890, 51 bytes, Resource_Scripting.cpp / exoresman.cpp) is a __thiscall method on the BioWare Aurora Engine base resource handle (`CRes`) that cancels a pending asynchronous resource load request through the global resource manager.
 * 
 * Parameters & Globals:
 * - `this` (ECX): `CRes*` resource object whose pending request is being cancelled.
 * - `g_pExoResMan` (`0x0076ad7c`): global `CExoResManInternal*` singleton managing queued and cached resources.
 * - `g_pExoBase` (`0x0076c588`): global `CExoBase*` singleton; `[g_pExoBase + 0x8]` holds `CExoDebug* m_pExoDebug`.
 * 
 * Algorithm & Side Effects:
 * - Checks whether `g_pExoResMan` is null. If null, invokes `g_pExoBase->m_pExoDebug->Assert(0x448, ".\\exoresman.cpp", 0)` (line 1096 of `exoresman.cpp`) before continuing.
 * - Reloads `g_pExoResMan` and calls `CExoResManInternal::CancelRequest(this)` (`0x00656fe0`), returning its `int` (BOOL) status directly in EAX.
 * 
 * Edge Cases & Compiler Codegen:
 * - Does not early-return after the assertion failure, so a null `g_pExoResMan` will still dereference in `CancelRequest` if execution continues past the assert handler.
 * - Under MSVC .NET 2003 (`/O2 /Oy`), `this` is preserved in `esi` across the optional `Assert` call, `g_pExoResMan` is tested with `cmp DWORD PTR ds:<addr>, 0` before the `push esi; mov esi, ecx; jne` sequence, and reloaded into `ecx` before the non-tail call to `CExoResManInternal::CancelRequest`.
 */

#include "je_common.h"

class CRes;

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

class CExoResManInternal {
public:
    int CancelRequest(CRes* pRes);
};

extern CExoResManInternal* g_pExoResMan;
extern CExoBase* g_pExoBase;

class CRes {
public:
    int CancelRequest();
};

int CRes::CancelRequest() {
    if (g_pExoResMan == 0) {
        g_pExoBase->m_pExoDebug->Assert(0x448, ".\\exoresman.cpp", 0);
    }
    return g_pExoResMan->CancelRequest(this);
}
