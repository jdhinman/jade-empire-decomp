// Function: je_crt_005301b0
// Address:  0x005301b0 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:06:28.874Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005301b0
/*
 * Notes:
 * Purpose: MainObj::sub_005301b0 is a guarded event/state transition handler (__thiscall, 2 stack arguments, callee-cleanup ret 0x8) that exits early when the second signed 32-bit parameter arg2 is less than 1 (the first stack parameter arg1 is unused in this function). When arg2 >= 1, it calls a global subsystem manager method (je_ui_0051bf00) with argument 1, dispatches an optional member-function callback on an embedded sub-context, and finally notifies the same global subsystem manager (je_crt_005613a0) with constant argument 0x12.
 * 
 * Struct offsets & layout:
 * - GlobalSys+0xb4: InnerObj *m_pInner (receives both Method1(1) and Method2(0x12) via __thiscall).
 * - MainObj+0xe3e4: SubContext m_sub (passed by pointer as &m_sub via add esi, 0xe3e4; push esi).
 * - SubContext+0x20 (MainObj+0xe404): CallbackTarget *m_pTarget (receiver object pointer for the callback).
 * - SubContext+0x2c (MainObj+0xe410): void (CallbackTarget::*m_pCallback)(SubContext *) (4-byte single-inheritance MSVC pointer-to-member-function).
 * 
 * ABI & codegen rationale: Under MSVC .NET 2003 (/O2 /Oy), defining CallbackTarget as a complete single-inheritance struct yields a 4-byte PMF representation. Invoking (m_sub.m_pTarget->*m_sub.m_pCallback)(&m_sub) forces the compiler to load m_pTarget into ecx prior to the null check (test ecx, ecx) so it stays live as the __thiscall this pointer across the m_pCallback null check (mov eax, [esi+0xe410]; test eax, eax) and indirect call (call eax), while callee cleanup eliminates any post-call stack adjustment.
 * 
 * Edge cases: If arg2 < 1, neither global subsystem call nor the callback executes. If either m_pTarget or m_pCallback is null, the callback is safely skipped while both global subsystem calls (argument 1 and argument 0x12) still run in order.
 */

#include "je_common.h"

struct InnerObj {
    void Method1(int32_t a);
    void Method2(int32_t a);
};

struct GlobalSys {
    uint8_t pad00[0xb4];
    InnerObj *m_pInner;
};

extern GlobalSys *g_pGlobalSys;

struct SubContext;

struct CallbackTarget {
    uint8_t dummy;
};

struct SubContext {
    uint8_t pad00[0x20];
    CallbackTarget *m_pTarget;
    uint8_t pad24[0x08];
    void (CallbackTarget::*m_pCallback)(SubContext *);
};

struct MainObj {
    uint8_t pad00[0xe3e4];
    SubContext m_sub;

    void sub_005301b0(int32_t arg1, int32_t arg2);
};

void MainObj::sub_005301b0(int32_t arg1, int32_t arg2) {
    if (arg2 < 1) {
        return;
    }
    g_pGlobalSys->m_pInner->Method1(1);
    if (m_sub.m_pTarget != 0 && m_sub.m_pCallback != 0) {
        (m_sub.m_pTarget->*m_sub.m_pCallback)(&m_sub);
    }
    g_pGlobalSys->m_pInner->Method2(0x12);
}
