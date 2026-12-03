// Function: je_crt_004063c0
// Address:  0x004063c0 (92 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:03.073Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004063c0
/*
 * Notes:
 * Purpose: sub_004063c0 (je_crt_004063c0, 92 bytes) remaps index 3 to 0, checks bounds against g_nCount, logs error 0x72b on out-of-range indices, and queries g_ppTables[idx] via je_res_00658500, returning the out-parameter result.
 * Struct Offsets: CEntry+0x04 holds m_nKey (passed as arg1 to Lookup) and CEntry+0x18 holds signed int32_t m_nIndex. CGlobalState+0x08 holds m_pHandler, whose __thiscall method (je_res_006531f0) takes (0x72b, string, 0).
 * ABI & Codegen Rationale: Implemented as a non-static member function of CTarget so MSVC emits __thiscall (ret 0x8 for two stack args; this in ecx is unused). Placing `if (idx == 3) idx = 0;` before `if (idx < 0 || idx >= g_nCount)` lets MSVC bypass the `test esi, esi; jl` check on the idx == 3 branch via a direct `jmp` to `cmp esi, g_nCount`. Caching pEntry in edi frees stack slot [esp+0xc] for the local `res` (&res) without adding frame allocation.
 * Edge Cases: Out-of-bounds indices (< 0 except 3, or >= g_nCount) trigger the error report and still fall through to index g_ppTables[idx] if execution continues.
 */

#include "je_common.h"

struct CErrorHandler {
    void Report(int32_t code, const char* file, int32_t flag);
};

struct CGlobalState {
    uint32_t pad[2];
    CErrorHandler* m_pHandler;
};

struct CResourceTable {
    int32_t Lookup(int32_t key, int32_t arg2, int32_t* pOut);
};

struct CEntry {
    uint32_t unk0;
    int32_t m_nKey;
    uint32_t unk8[4];
    int32_t m_nIndex;
};

extern CGlobalState* g_pState;
extern int32_t g_nCount;
extern CResourceTable** g_ppTables;

struct CTarget {
    int32_t sub_004063c0(CEntry* pEntry, int32_t arg2);
};

int32_t CTarget::sub_004063c0(CEntry* pEntry, int32_t arg2) {
    int32_t idx = pEntry->m_nIndex;
    if (idx == 3) {
        idx = 0;
    }
    if (idx < 0 || idx >= g_nCount) {
        g_pState->m_pHandler->Report(0x72b, "crt", 0);
    }
    int32_t res;
    g_ppTables[idx]->Lookup(pEntry->m_nKey, arg2, &res);
    return res;
}
