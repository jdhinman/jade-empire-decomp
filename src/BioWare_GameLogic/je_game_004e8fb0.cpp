// Function: je_game_004e8fb0
// Address:  0x004e8fb0 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:24:43.155Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e8fb0
/*
 * Notes:
 * Role & Subsystem:
 * CCombatStyleIcons::EnsureIconsLoaded (VA 0x004e8fb0, 129 bytes, BioWare_GameLogic.cpp) lazily ensures that seven cached game resource pointers (IDs `0x106E` through `0x1074`) are populated on the object by calling `LoadResourceById` (`0x004e8d00`) for any slot that is currently NULL.
 * 
 * Parameters & Struct Layout (__thiscall, 0 stack args):
 * - this (ECX -> ESI): CCombatStyleIcons instance
 *   - +0x10 (void* m_pIcon106F): cached handle/pointer for resource ID `0x106F` (4207).
 *   - +0x14 (void* m_pIcon106E): cached handle/pointer for resource ID `0x106E` (4206).
 *   - +0x18 (void* m_pIcon1071): cached handle/pointer for resource ID `0x1071` (4209).
 *   - +0x1C (void* m_pIcon1070): cached handle/pointer for resource ID `0x1070` (4208).
 *   - +0x20 (void* m_pIcon1073): cached handle/pointer for resource ID `0x1073` (4211).
 *   - +0x24 (void* m_pIcon1074): cached handle/pointer for resource ID `0x1074` (4212).
 *   - +0x28 (void* m_pIcon1072): cached handle/pointer for resource ID `0x1072` (4210).
 * 
 * Algorithm & Side Effects:
 * Sequentially tests the seven pointer slots in the order `+0x24`, `+0x1C`, `+0x10`, `+0x18`, `+0x14`, `+0x20`, `+0x28`. Whenever a slot is NULL, invokes `this->LoadResourceById(id)` (`0x004e8d00`, `__thiscall`, 1 int arg) with the corresponding resource ID (`0x1074`, `0x1070`, `0x106F`, `0x1071`, `0x106E`, `0x1073`, `0x1072`). Already-populated slots are skipped without redundant loads.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC 7.1 `/O2 /G7`: saves `this` in ESI, uses direct memory comparisons `cmp DWORD PTR [esi+0xNN], 0` (emitted under `/G7` instead of `mov eax, [esi+0xNN]; test eax, eax`), omits redundant `mov ecx, esi` before the first call since ECX still holds `this`, and reloads `mov ecx, esi` before each subsequent call.
 */

#include "je_common.h"

class CCombatStyleIcons {
public:
    unsigned char m_pad00[0x10];
    void* m_pIcon106F; // +0x10
    void* m_pIcon106E; // +0x14
    void* m_pIcon1071; // +0x18
    void* m_pIcon1070; // +0x1C
    void* m_pIcon1073; // +0x20
    void* m_pIcon1074; // +0x24
    void* m_pIcon1072; // +0x28

    void LoadResourceById(int nResourceId);
    void EnsureIconsLoaded();
};

void CCombatStyleIcons::EnsureIconsLoaded() {
    if (m_pIcon1074 == 0) {
        LoadResourceById(0x1074);
    }
    if (m_pIcon1070 == 0) {
        LoadResourceById(0x1070);
    }
    if (m_pIcon106F == 0) {
        LoadResourceById(0x106F);
    }
    if (m_pIcon1071 == 0) {
        LoadResourceById(0x1071);
    }
    if (m_pIcon106E == 0) {
        LoadResourceById(0x106E);
    }
    if (m_pIcon1073 == 0) {
        LoadResourceById(0x1073);
    }
    if (m_pIcon1072 == 0) {
        LoadResourceById(0x1072);
    }
}
