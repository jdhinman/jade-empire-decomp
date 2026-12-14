// Function: je_res_00657d90
// Address:  0x00657d90 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:21:32.538Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657d90
/*
 * Notes:
 * Resource request cancellation wrapper `CRes::CancelRequest()` in the Aurora resource manager subsystem (`Resource_Scripting.cpp`, originating from `.\exoresman.cpp` line 1236 / `0x4D4`).
 * 
 * Parameters and global state:
 * - `this` (`ECX`, preserved in `ESI`): pointer to the `CRes` instance whose pending asynchronous/queued resource request should be cancelled (`__thiscall`, 0 stack arguments).
 * - `g_pExoResMan` (global pointer at VA `0x0076AD7C`): singleton `CExoResMan*` resource manager instance.
 * - `g_pExoBase` (global pointer at VA `0x0076C588`): singleton `CExoBase*` whose `+0x08` field holds `CExoDebug* m_pExoDebug`.
 * 
 * Algorithm and side effects:
 * 1. Checks whether `g_pExoResMan == NULL`. If null, triggers the Aurora debug assertion `g_pExoBase->m_pExoDebug->Assert(1236, ".\\exoresman.cpp", NULL)` (VA `0x005A3290`).
 * 2. Reloads `g_pExoResMan` into `ECX` and forwards to `g_pExoResMan->CancelRequest(this)` (VA `0x00657B60`), which checks the resource state bits at `this+0x08` and returns an integer status code (`-1` on null) in `EAX`.
 * 
 * Compiler codegen notes:
 * Compiled under MSVC .NET 2003 (`/O2 /Oy`), the null check `cmp DWORD PTR ds:<addr>, 0` is scheduled before `push esi; mov esi, ecx; jne` so `this` is saved while flags from the global comparison remain live, followed by a direct `call` and `pop esi; ret`.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

class CRes;

class CExoResMan {
public:
    int CancelRequest(CRes* pRes);
};

extern CExoBase* g_pExoBase;
extern CExoResMan* g_pExoResMan;

class CRes {
public:
    int CancelRequest();
};

int CRes::CancelRequest() {
    if (g_pExoResMan == 0) {
        g_pExoBase->m_pExoDebug->Assert(0x4D4, ".\\exoresman.cpp", 0);
    }
    return g_pExoResMan->CancelRequest(this);
}
