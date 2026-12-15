// Function: je_res_00657cd0
// Address:  0x00657cd0 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:47:02.888Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657cd0
/*
 * Notes:
 * CRes::DemandPartial (VA 0x00657CD0, 63 bytes) is a __thiscall resource-management wrapper in exoresman.cpp that forwards a partial resource demand/read request from a CRes instance to the global CExoResMan singleton (`g_pExoResMan` at 0x0076AD7C). It is invoked by callers at 0x00640E90 and 0x00641450.
 * 
 * Parameters: `this` (CRes* in ECX), `unsigned int nOffset` ([esp+0x04]), and `unsigned int nSize` ([esp+0x08]).
 * 
 * Algorithm and side effects: First verifies that `g_pExoResMan` is non-null; if null, triggers `g_pExoBase->m_pExoDebug->Assert(1127, ".\\exoresman.cpp", NULL)` via `g_pExoBase` (0x0076C588, `m_pExoDebug` at +0x08). It then reloads `g_pExoResMan` into ECX and calls `CExoResMan::DemandPartial(this, nOffset, nSize)` at 0x00657C70, which dispatches across four storage backends based on the top two bits of `pRes->m_nFlags` (`[pRes+0x08] >> 30`), returning the resulting buffer pointer (or NULL) in EAX.
 * 
 * Edge cases and compiler codegen: Requires `g_pExoResMan` to be initialized (the assert does not early-return, so a null singleton would dereference inside the callee). Under MSVC .NET 2003 (/O2 /Oy), `esi` preserves `this` across the conditional assert, and the three-argument call cannot be tail-called from a two-argument wrapper, producing a clean `pop esi; ret 0x8` epilogue with zero stack delta.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CRes;

class CExoResMan {
public:
    void* DemandPartial(CRes* pRes, unsigned int nOffset, unsigned int nSize);
};

extern CExoResMan* g_pExoResMan;

class CRes {
public:
    void* DemandPartial(unsigned int nOffset, unsigned int nSize);
};

void* CRes::DemandPartial(unsigned int nOffset, unsigned int nSize)
{
    if (!g_pExoResMan) {
        g_pExoBase->m_pExoDebug->Assert(1127, ".\\exoresman.cpp", 0);
    }
    return g_pExoResMan->DemandPartial(this, nOffset, nSize);
}
