// Function: je_crt_00473510
// Address:  0x00473510 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:45:58.589Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00473510
/*
 * Notes:
 * Purpose: Queries a nested sub-object accessed through the global application singleton (g_pApp->m_pSub at offset +0xa0), retrieves the active GameObj via je_game_004246d0, checks the embedded InnerObj sub-component at GameObj+0x20 with je_crt_006538e0(0), and returns the result of the zero-argument getter on InnerObj when the check returns 0.
 * 
 * Struct Offsets: GlobalApp+0xa0 holds SubMgr* m_pSub; SubMgr::GetObj() (je_game_004246d0) returns GameObj*; GameObj+0x20 embeds InnerObj m_inner.
 * 
 * ABI & Codegen Rationale: sub_00473510 is a 0-stack-arg __thiscall (or __fastcall/__cdecl) method returning a 32-bit int/pointer in EAX and ending with a plain ret (or tail-call jmp to InnerObj::Get). Writing three separate early-return if statements preserves the exact basic-block ordering where the xor eax,eax; ret block precedes the tail-call block (L18-L22), with both earlier null guards branching into it. Accessing InnerObj through an inline GameObj::GetInner() method returning &m_inner causes MSVC to emit lea ecx,[eax+0x20] directly rather than mov ecx,eax; add ecx,0x20.
 * 
 * Edge Cases: Returns 0 if g_pApp->m_pSub is null, if GetObj() returns null, or if InnerObj::Check(0) returns non-zero. Note that g_pApp->m_pSub->GetObj() is re-evaluated on each step because global/heap aliasing across calls prevents caching across je_game_004246d0 and je_crt_006538e0.
 */

#include "je_common.h"

struct InnerObj {
    uint32_t m_a;
    int Check(int arg);
    int Get();
};

struct GameObj {
    uint8_t pad[0x20];
    InnerObj m_inner;
    InnerObj* GetInner() { return &m_inner; }
};

struct SubMgr {
    GameObj* GetObj();
};

struct GlobalApp {
    uint8_t pad[0xa0];
    SubMgr* m_pSub;
};

extern GlobalApp* g_pApp;

struct TargetClass {
    int sub_00473510();
};

int TargetClass::sub_00473510() {
    if (!g_pApp->m_pSub) {
        return 0;
    }
    if (!g_pApp->m_pSub->GetObj()) {
        return 0;
    }
    if (g_pApp->m_pSub->GetObj()->GetInner()->Check(0)) {
        return 0;
    }
    return g_pApp->m_pSub->GetObj()->GetInner()->Get();
}
