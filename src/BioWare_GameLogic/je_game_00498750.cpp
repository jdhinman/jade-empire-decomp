// Function: je_game_00498750
// Address:  0x00498750 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:50:23.112Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00498750
/*
 * Notes:
 * Purpose: Queries an output state integer from g_pGameManager->m_subA (via je_crt_006948f0) and returns -100 (0xffffff9c) if the query returns 0. On success, checks whether g_pGameManager->m_subB->m_count is greater than 0; if so, invokes m_subB->SetFlag (je_crt_00426200) with (value != 0) and returns 0.
 * 
 * Struct Offsets: GameManager stores SubSystemA* m_subA at +0x9c and SubSystemB* m_subB at +0xa0. SubSystemB stores an unsigned 32-bit count field (uint32_t m_count) at +0x1ec, confirmed by the unsigned jbe comparison against 0.
 * 
 * ABI & Codegen Rationale: sub_00498750 is a __thiscall member method taking two 4-byte stack arguments (callee cleanup, ret 0x8) with this unused. Both callees are __thiscall methods taking one 4-byte stack argument (this in ecx, callee-cleaned). Declaring int32_t value, loading g_pGameManager->m_subA into a local pointer, and then assigning value = 0 matches MSVC .NET 2003 register assignment (eax for global pointer, edx for stack address and setne dl) and instruction scheduling (mov [esp+0x4], 0x0 after push edx). Passing (value != 0) to an int32_t parameter yields xor edx, edx; cmp [esp], edx; setne dl; push edx.
 * 
 * Edge Cases: When QueryState(&value) returns 0, the function exits early with -100 without dereferencing m_subB. When m_subB->m_count is 0, SetFlag is skipped and 0 is returned. Assumes g_pGameManager, m_subA, and m_subB are valid non-null pointers.
 */

#include "je_common.h"

struct SubSystemA {
    int32_t QueryState(int32_t* outValue);
};

struct SubSystemB {
    uint8_t pad[0x1ec];
    uint32_t m_count;
    void SetFlag(int32_t flag);
};

struct GameManager {
    uint8_t pad0[0x9c];
    SubSystemA* m_subA;
    SubSystemB* m_subB;
};

extern GameManager* g_pGameManager;

struct GameLogicHandler {
    int32_t sub_00498750(int32_t arg1, int32_t arg2);
};

int32_t GameLogicHandler::sub_00498750(int32_t arg1, int32_t arg2) {
    int32_t value;
    SubSystemA* subA = g_pGameManager->m_subA;
    value = 0;
    if (!subA->QueryState(&value)) {
        return -100;
    }
    if (g_pGameManager->m_subB->m_count > 0) {
        g_pGameManager->m_subB->SetFlag(value != 0);
    }
    return 0;
}
