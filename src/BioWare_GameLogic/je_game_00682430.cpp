// Function: je_game_00682430
// Address:  0x00682430 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:22:53.946Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00682430
/*
 * Notes:
 * CGamePauseController::IncrementPauseDepth increments a nested pause/lock reference counter and triggers a state-lock call on the global CGameEngine singleton on the 0-to-1 transition (thiscall, 0 stack parameters, void return).
 * 
 * Parameters:
 * - this (ECX): Pointer to the CGamePauseController instance.
 * 
 * Key struct layout & globals:
 * - CGamePauseController+0x2AC24: m_nPauseDepth (int32_t reference counter tracking nested pause requests).
 * - g_pGameEngine (global CGameEngine* singleton):
 *   - +0x2F2: m_nCurrentState (uint16_t current engine state/area identifier).
 *   - PushStateLock(uint16_t nState, int32_t bArg1, int32_t bArg2) (__thiscall, 3 stack args).
 * 
 * Algorithm & side effects:
 * Checks whether m_nPauseDepth is currently 0. On the initial transition from 0, loads g_pGameEngine, reads its 16-bit m_nCurrentState at +0x2F2, and calls g_pGameEngine->PushStateLock(m_nCurrentState, 0, 0). Unconditionally increments m_nPauseDepth by 1 afterward so nested pause/unpause calls remain balanced.
 * 
 * Compiler codegen notes:
 * Declaring PushStateLock's first parameter as uint16_t causes MSVC 7.1 (/O2 /Oy /G7) to emit `mov ax, WORD PTR [ecx+0x2f2]` followed directly by `push eax` without zero-extension, while `/G7` lowers `m_nPauseDepth++` to `add DWORD PTR [esi+0x2ac24], 1` (13 instructions, 44 bytes).
 */

#include "je_common.h"

class CGameEngine {
public:
    uint8_t m_pad00[0x2F2];
    uint16_t m_nCurrentState; // +0x2F2

    void PushStateLock(uint16_t nState, int32_t bArg1, int32_t bArg2);
};

extern CGameEngine* g_pGameEngine;

class CGamePauseController {
public:
    uint8_t m_pad00[0x2AC24];
    int32_t m_nPauseDepth; // +0x2AC24

    void IncrementPauseDepth();
};

void CGamePauseController::IncrementPauseDepth() {
    if (this->m_nPauseDepth == 0) {
        g_pGameEngine->PushStateLock(g_pGameEngine->m_nCurrentState, 0, 0);
    }
    this->m_nPauseDepth++;
}
