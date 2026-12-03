// Function: je_crt_00580da0
// Address:  0x00580da0 (181 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:29.411Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00580da0
/*
 * Notes:
 * Function `je_crt_00580da0` (`sub_00580da0`, 181 bytes) is a `__thiscall` member function (`ret 0x10`, 16 bytes of stack parameters) that resolves a 12-byte ref-counted resource handle via the global resource manager and forwards both handles together with an internal member pointer to a helper method (`je_crt_00580610`). Parameters: `this` (`ecx`, saved to `esi`), a 32-bit identifier/key (`id` at `[esp+0x24]` / `+0x4` on entry), and a 12-byte non-trivial value object (`handle` at `[esp+0x28]` / `+0x8` on entry, destroyed on exit via `je_render_005a1a50`). Struct offsets: the global engine singleton pointer `g_pEngine` holds a `CResourceManager*` at offset `+0xbc`; the receiver object exposes a member at offset `+0x1400` whose address (`&this->m_field1400`) is passed as the third argument to `je_crt_00580610`. ABI and codegen rationale: hoisting `CResourceManager* pResMgr = g_pEngine->m_pResMgr;` into a local variable before invoking `pResMgr->GetResource(id, 1, 0)` (`je_res_0065b310`, returning the 12-byte handle via hidden sret pointer into the 12-byte stack local at `-0x18`) forces MSVC .NET 2003 `/O2 /EHsc` to load `g_pEngine` into `eax`, `id` into `edx`, and `m_pResMgr` into `ecx` prior to argument pushes, cascading the exact register allocation (`eax` for sret, `ecx` for `&this->m_field1400`). The `/EHsc` unwind table tracks states 0 (`handle` live), 1 (`local` live), 2 (copy-constructed by-value `handle` argument live on the call stack via `je_crt_00653540`), back to 1 (callee ownership transfer to `je_crt_00580610`), 0 (`local` destroyed), and -1 (`handle` destroyed). Edge cases: `g_pEngine` and `g_pEngine->m_pResMgr` are dereferenced without null checks, and any exception thrown during copy construction of the second by-value argument cleanly unwinds the already-constructed first argument and locals.
 */

#include "je_common.h"

struct CResourceHandle {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    CResourceHandle(const CResourceHandle& other);
    ~CResourceHandle();
};

struct CResourceManager {
    CResourceHandle GetResource(uint32_t id, uint32_t flag1, uint32_t flag2);
};

struct CEngineGlobal {
    uint8_t m_pad00[0xbc];
    CResourceManager* m_pResMgr;
};

extern CEngineGlobal* g_pEngine;

struct CTargetSystem {
    uint8_t m_pad0000[0x1400];
    uint32_t m_field1400;

    void Helper(CResourceHandle resA, CResourceHandle resB, void* pTarget);
    void sub_00580da0(uint32_t id, CResourceHandle handle);
};

void CTargetSystem::sub_00580da0(uint32_t id, CResourceHandle handle) {
    CResourceManager* pResMgr = g_pEngine->m_pResMgr;
    CResourceHandle local = pResMgr->GetResource(id, 1, 0);
    Helper(local, handle, &m_field1400);
}
