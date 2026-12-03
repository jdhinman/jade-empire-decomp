// Function: je_game_004c64f0
// Address:  0x004c64f0 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:45:48.265Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c64f0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall setter method (VA 0x004C64F0, 86 bytes, ret 0x4) taking one 32-bit stack argument (`value`, [esp+0xC] after saving esi/edi). Unconditionally sets the state/dirty flag at this+0x7B0 to 1 and stores `value` at this+0x7B4. It then checks the sub-object pointer at this+0x1C; if null, it dispatches an assertion report for line 0x41D (1053) through `[g_pAssertSystem+0x8]` (`je_res_006531f0`). Finally, it writes `value` to `[m_pSubObject+0xD8]`. Under MSVC 2003 /O2, the compiler hoists `cmp DWORD PTR [esi+0x1C], 0` ahead of the +0x7B0/+0x7B4 stores and tail-duplicates the post-branch `[esi+0x1C]+0xD8` store and `pop edi; pop esi; ret 0x4` epilogue across both paths (using ecx after the call and edx on the non-null fast path). Edge case: if `m_pSubObject` remains null after the assertion logger returns, the subsequent write to `+0xD8` will dereference a null pointer.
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

struct SubObject {
    uint8_t pad00[0xd8];
    int32_t m_nValue;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];
extern const char g_szAssertExpr[];

struct GameEntity {
    uint8_t pad00[0x1c];
    SubObject *m_pSubObject;
    uint8_t pad20[0x790];
    int32_t m_nFlag7B0;
    int32_t m_nValue7B4;

    void sub_004c64f0(int32_t value);
};

void GameEntity::sub_004c64f0(int32_t value) {
    m_nFlag7B0 = 1;
    m_nValue7B4 = value;
    if (m_pSubObject == 0) {
        g_pAssertSystem->logger->Report(0x41d, g_szAssertFile, g_szAssertExpr);
    }
    m_pSubObject->m_nValue = value;
}
