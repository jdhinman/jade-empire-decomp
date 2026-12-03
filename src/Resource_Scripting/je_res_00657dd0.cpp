// Function: je_res_00657dd0
// Address:  0x00657dd0 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:26:38.332Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657dd0
/*
 * Notes:
 * Function je_res_00657dd0 (sub_00657dd0, 141 bytes, Resource_Scripting.cpp) is a CExoResMan member method (__thiscall, 1 stack parameter CRes* pRes, callee cleanup ret 0x4, unused this pointer) that releases a demand reference on a managed CRes resource object.
 * 
 * Struct offsets accessed:
 * - CExoBase::m_pDebug at +0x08 (accessed via global CExoBase* pointer) to invoke a 3-argument __thiscall assertion/warning logger Assert(int line, const char* file, const char* msg) at source lines 0xf5e (3934) and 0xf6d (3949).
 * - CRes::m_nRequests (uint16_t) at +0x04: active async request count; if > 0 when demands hit zero, logs an assertion at line 0xf6d and aborts unloading.
 * - CRes::m_nFlags (uint32_t) at +0x0c: resource state flags; bit 0x8 (tested via test al, 0x8) triggers setting bit 0x200 (via or ah, 0x2) after dumping.
 * - CRes::m_pKeyEntry (CKeyTableEntry*) at +0x14: optional back-pointer to the key table entry whose CRes* m_pRes field at +0x10 is cleared to NULL before dumping.
 * - CRes::m_nDemands (uint32_t) at +0x1c: active demand reference count.
 * 
 * ABI and codegen notes:
 * - Keeping ecx=0 across the entry null-check allows MSVC 7.1 (/O2 /Oy) to reuse ecx for pushing the NULL message on the line-0xf5e assert, clearing m_nDemands to 0, comparing uint16_t m_nRequests > 0 (cmp word ptr [esi+4], cx / jbe with the zero-store scheduled between cmp and jbe), and clearing m_pKeyEntry->m_pRes.
 * - Unsigned uint32_t comparison m_nDemands > 1 emits cmp eax, 1 / jbe followed by add eax, -1 and early return of the decremented count.
 * - Calling CRes::Dump(1) maps directly to je_res_00657d10 with ecx=pRes and stack arg 1.
 * 
 * Edge cases:
 * - Passing NULL logs an assertion at line 0xf5e and returns 0 safely.
 * - If m_nDemands is 0 or 1, it is clamped to 0 rather than underflowing before checking m_nRequests.
 * - If m_nRequests > 0 while demands reach 0, the resource is not detached or dumped; an assertion is raised at line 0xf6d and 0 is returned.
 * - Modders hooking resource unloading or lifetime tracking should note that bit 0x200 is only set on resources whose 0x8 flag bit is already set after je_res_00657d10(1) completes.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int line, const char* file, const char* msg);
};

struct CExoBase {
    uint32_t pad0[2];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CKeyTableEntry {
    uint32_t pad0[4];
    void* m_pRes;
};

struct CRes {
    void* vtable;
    uint16_t m_nRequests;
    uint16_t pad6;
    uint32_t pad8;
    uint32_t m_nFlags;
    uint32_t pad10;
    CKeyTableEntry* m_pKeyEntry;
    uint32_t pad18;
    uint32_t m_nDemands;

    void Dump(int bRemoveFromCache);
};

struct CExoResMan {
    uint32_t sub_00657dd0(CRes* pRes);
};

uint32_t CExoResMan::sub_00657dd0(CRes* pRes) {
    if (pRes == 0) {
        g_pExoBase->m_pDebug->Assert(0xf5e, "Resource_Scripting.cpp", 0);
        return 0;
    }
    if (pRes->m_nDemands > 1) {
        return --pRes->m_nDemands;
    }
    pRes->m_nDemands = 0;
    if (pRes->m_nRequests > 0) {
        g_pExoBase->m_pDebug->Assert(0xf6d, "Resource_Scripting.cpp", "pRes->m_nRequests > 0");
        return 0;
    }
    if (pRes->m_pKeyEntry != 0) {
        pRes->m_pKeyEntry->m_pRes = 0;
    }
    pRes->Dump(1);
    if (pRes->m_nFlags & 0x8) {
        pRes->m_nFlags |= 0x200;
    }
    return 0;
}
