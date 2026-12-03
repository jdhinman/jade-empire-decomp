// Function: je_game_004c6550
// Address:  0x004c6550 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:49:42.571Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c6550
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall setter/update method (VA 0x004C6550, 86 bytes, ret 0x4) on a GameLogic object. Purpose: marks an active flag at +0x7B8 (set to 1), records the 32-bit argument at +0x7BC, asserts that the linked TargetObject pointer at +0x1C is non-null, and mirrors the same 32-bit value into TargetObject offset +0xDC. Struct offsets: GameLogic::m_pTarget (+0x1C), GameLogic::m_nFlag (+0x7B8), GameLogic::m_nValue (+0x7BC), TargetObject::m_nFieldDC (+0xDC), and AssertSystem::logger (+0x08). ABI & codegen rationale: defining sub_004c6550 as a non-static member function yields __thiscall (this in ECX, callee-cleaned 4-byte stack arg). Under MSVC .NET 2003 /O2, the compiler hoists the null comparison on [esi+0x1C] before writing +0x7B8/+0x7BC and duplicates the trailing m_pTarget->m_nFieldDC write across both branches (ecx on fallthrough after Report, edx on jne). Edge cases: if m_pTarget is null, the assert logger Report(0x41e, file, expr) is invoked at line 1054, after which execution still unconditionally dereferences [esi+0x1C]+0xDC and will fault unless the assert handler aborts.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];
extern const char g_szAssertExpr[];

struct TargetObject {
    uint8_t pad00[0xdc];
    int32_t m_nFieldDC;
};

struct GameLogic {
    uint8_t pad00[0x1c];
    TargetObject *m_pTarget;
    uint8_t pad20[0x7b8 - 0x20];
    int32_t m_nFlag;
    int32_t m_nValue;

    void sub_004c6550(int32_t value);
};

void GameLogic::sub_004c6550(int32_t value) {
    m_nFlag = 1;
    m_nValue = value;
    if (m_pTarget == 0) {
        g_pAssertSystem->logger->Report(0x41e, g_szAssertFile, g_szAssertExpr);
    }
    m_pTarget->m_nFieldDC = value;
}
