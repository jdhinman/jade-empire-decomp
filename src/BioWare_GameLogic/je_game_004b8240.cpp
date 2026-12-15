// Function: je_game_004b8240
// Address:  0x004b8240 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:28:03.865Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8240
/*
 * Notes:
 * CSWCreature::SetAISkillLevel (BioWare_GameLogic.cpp) sets and clamps a creature's unsigned 16-bit AI skill level and synchronizes the updated value into its attached AI controller.
 * 
 * Parameters and struct layout:
 * - Uses __thiscall (this pointer in ECX, single 16-bit stack argument promoted to 32-bit slot and cleaned via ret 0x4).
 * - nLevel (uint16_t): Requested AI skill tier (valid range 0 through 9).
 * - CSWCreature::m_nAISkillLevel (uint16_t) resides at offset 0x4F0.
 * - CSWCreature::m_pAIController (CSWAIController*) resides at offset 0x620; CSWAIController::m_nAISkillLevel (int) resides at offset 0x7C.
 * 
 * Algorithm and side effects:
 * - Performs an unsigned comparison of nLevel against 9 (`cmp ax, 9; jbe`).
 * - If nLevel > 9, clamps and writes 9 to m_nAISkillLevel; otherwise writes nLevel directly.
 * - Propagates the stored uint16_t m_nAISkillLevel (zero-extended to 32-bit) into m_pAIController->m_nAISkillLevel at offset 0x7C.
 * 
 * Edge cases and invariants:
 * - Assumes m_pAIController at +0x620 is non-null; no null check is performed before dereferencing it.
 * - Any value above 9 is clamped to 9 via unsigned comparison, so values 0..9 pass through unchanged.
 * 
 * Compiler codegen details:
 * - MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy) tail-duplicates the final assignment to m_pAIController->m_nAISkillLevel and `ret 0x4` into both branches of the if/else. Because the constant store to memory in the clamped branch is not forward-propagated across the member write, that branch reloads `WORD PTR [ecx+0x4f0]` via `movzx`, whereas the unclamped branch zero-extends `ax` directly.
 */

#include "je_common.h"

struct CSWAIController {
    unsigned char m_pad000[0x7C];
    int m_nAISkillLevel;
};

class CSWCreature {
public:
    unsigned char m_pad000[0x4F0];
    uint16_t m_nAISkillLevel;
    unsigned char m_pad4F2[0x12E];
    CSWAIController* m_pAIController;

    void SetAISkillLevel(uint16_t nLevel);
};

void CSWCreature::SetAISkillLevel(uint16_t nLevel) {
    if (nLevel > 9) {
        m_nAISkillLevel = 9;
    } else {
        m_nAISkillLevel = nLevel;
    }
    m_pAIController->m_nAISkillLevel = m_nAISkillLevel;
}
