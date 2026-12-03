// Function: je_crt_00469f40
// Address:  0x00469f40 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:07.875Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00469f40
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __stdcall lookup helper (VA 0x00469F40, 89 bytes, ret 0x4). Takes a 32-bit argument `val` on the stack (`[esp+0x8]` after `push esi`), extracts its low byte `(uint8_t)val` as a zero-extended row index (`movzx esi, BYTE PTR [esp+0x8]`), and queries table ID `0x96` (150) via `g_pMgr->m_pSub` (`+0x00` dereference) calling `GetTable(0x96)` (`je_crt_0065e030`). Struct offsets: the returned `TableObj*` embeds a polymorphic subobject `InnerList` at offset `+0x1C` (`pad[7]`, 28 bytes); calling `GetInner()->GetCount()` dispatches vtable slot `+0x08` (3rd virtual method) with `ECX = table + 0x1C`. ABI/codegen rationale: declaring `int32_t idx = (uint8_t)val` after `GetTable(0x96)` and calling `GetInner()->GetCount()` keeps `mov edx, [eax+0x1c]` before `movzx esi` and avoids a two-step `dl` load. Re-fetching `pTable2` before `Lookup(idx, 0, &val)` (`je_res_00658500`, `this` in `ECX`) prevents early `&val` evaluation, reuses `[esp+0x8]` with zero extra locals, and emits branchless `neg eax; sbb eax, eax; and eax, [esp+0x8]`. Edge cases: indices wrap modulo 256; if `idx >= GetCount()` (signed `jl` guard), returns `0x7FFFFFFF` (`INT_MAX`); if `Lookup` returns 0, returns `0`.
 */

#include "je_common.h"

struct InnerList {
    virtual void vfn0();
    virtual void vfn1();
    virtual int32_t GetCount();
};

struct TableObj {
    uint32_t pad[7];
    InnerList inner;

    InnerList* GetInner() { return &inner; }
    int32_t Lookup(int32_t idx, int32_t arg2, int32_t* outVal);
};

struct SubSystem {
    TableObj* GetTable(int32_t id);
};

struct GlobalMgr {
    SubSystem* m_pSub;
};

extern GlobalMgr* g_pMgr;

int32_t __stdcall sub_00469f40(int32_t val) {
    TableObj* pTable = g_pMgr->m_pSub->GetTable(0x96);
    int32_t idx = (uint8_t)val;
    if (idx >= pTable->GetInner()->GetCount()) {
        return 0x7fffffff;
    }
    TableObj* pTable2 = g_pMgr->m_pSub->GetTable(0x96);
    return pTable2->Lookup(idx, 0, &val) ? val : 0;
}
