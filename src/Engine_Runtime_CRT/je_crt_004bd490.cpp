// Function: je_crt_004bd490
// Address:  0x004bd490 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:53:32.067Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bd490
/*
 * Notes:
 * CCombatStatCalculator::HasEnoughResource (0x004BD490, 94 bytes, Engine_Runtime_CRT.cpp) checks whether an actor's current floating-point resource pool is sufficient to pay the computed integer cost of an ability.
 * 
 * Parameters & Layout:
 * - this (CCombatStatCalculator*): combat/character stats component storing float m_fCurrentResource at offset +0x478.
 * - nAbilityId (int): ability or action identifier passed to ComputeAbilityCost (0x004B7EA0).
 * - nUnusedFlag (int): unused second stack argument (cleaned via ret 0x8); MSVC 7.1 reuses its stack slot [esp+0x10] to save the x87 FPU control word during float-to-int truncation.
 * 
 * Algorithm & Side Effects:
 * Initializes a local output parameter nDiscount = 0 and calls ComputeAbilityCost(nAbilityId, 1, &nDiscount) (0x004B7EA0) to compute the required integer cost. It then truncates m_fCurrentResource (+0x478) to a signed 32-bit integer via the standard MSVC 7.1 fnstcw / or ah, 0x0C / fldcw / fistp / fldcw sequence and compares the truncated value against nRequired. Returns 0 if (int)m_fCurrentResource < nRequired, otherwise returns 1.
 * 
 * Modding & Codegen Notes:
 * Controls ability resource gating (e.g., Chi/Focus checks before executing martial styles or techniques). Hooking ComputeAbilityCost or patching the comparison lets combat balance mods relax resource requirements or allow fractional thresholds.
 */

#include "je_common.h"

class CCombatStatCalculator {
public:
    unsigned char m_pad00[0x478];
    float m_fCurrentResource;

    int ComputeAbilityCost(int nAbilityId, int bApplyModifiers, int* pnOutDiscount);
    int HasEnoughResource(int nAbilityId, int nUnusedFlag);
};

int CCombatStatCalculator::HasEnoughResource(int nAbilityId, int nUnusedFlag) {
    int nDiscount = 0;
    int nResult = 1;
    int nRequired = ComputeAbilityCost(nAbilityId, nResult, &nDiscount);
    if ((int)m_fCurrentResource < nRequired) {
        nResult = 0;
    }
    return nResult;
}
