// Function: je_crt_0052d6d0
// Address:  0x0052d6d0 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:33:46.386Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052d6d0
/*
 * Notes:
 * Runtime/CRT helper function sub_0052d6d0 (VA 0x0052D6D0, 79 bytes, Engine_Runtime_CRT.cpp) takes zero stack arguments and returns void. It dereferences a global manager pointer g_pGlobalMgr to read a subsystem pointer at struct offset +0xB4 (m_pSub), then calls SubMgr::Get(0x44) (__thiscall, this in ECX, 1 stack arg) to query entry/slot 0x44 (68). If the returned TargetObj* pointer in EAX is null, the function returns immediately (L6 je->L21). Otherwise, it re-fetches g_pGlobalMgr->m_pSub->Get(0x44) twice—reloading the global pointer into ECX and EDX across calls since MSVC /O2 assumes calls may alias globals—and invokes TargetObj::Call(1) followed by TargetObj::Call(2) (__thiscall, argument pushed before evaluating the receiver expression). Edge cases: assumes g_pGlobalMgr and g_pGlobalMgr->m_pSub are non-null whenever called, while safely guarding against a null TargetObj* returned for ID 0x44.
 */

#include "je_common.h"

struct TargetObj {
    void Call(int32_t arg);
};

struct SubMgr {
    TargetObj *Get(int32_t id);
};

struct GlobalMgr {
    uint8_t pad[0xb4];
    SubMgr *m_pSub;
};

extern GlobalMgr *g_pGlobalMgr;

void sub_0052d6d0() {
    if (g_pGlobalMgr->m_pSub->Get(0x44) != 0) {
        g_pGlobalMgr->m_pSub->Get(0x44)->Call(1);
        g_pGlobalMgr->m_pSub->Get(0x44)->Call(2);
    }
}
