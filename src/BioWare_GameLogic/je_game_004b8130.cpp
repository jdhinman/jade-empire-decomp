// Function: je_game_004b8130
// Address:  0x004b8130 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:22:56.797Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8130
/*
 * Notes:
 * CSWCreature::SetAIBehaviorWeights (BioWare_GameLogic.cpp) copies a six-element floating-point AI behavior weight array into a creature instance.
 * 
 * Parameters and struct layout:
 * - Uses __thiscall (this pointer in ECX, single stack parameter cleaned via ret 0x4).
 * - pWeights (const float*): Pointer to an array of 6 contiguous 32-bit IEEE-754 floats.
 * - CSWCreature::m_fAIBehaviorWeights[6] occupies offsets 0x4FC through 0x510 (24 bytes total).
 * 
 * Algorithm, caller context, and side effects:
 * - Copies elements 0 through 5 sequentially from pWeights into m_fAIBehaviorWeights[0..5].
 * - Paired with the adjacent bounds-checked getter directly before it, which returns 0.0f for indices outside [0, 6) and otherwise returns m_fAIBehaviorWeights[index].
 * - Called from an NWScript command handler that pops an object ID and six float values from the script VM stack, resolves the object to a valid non-player creature, updates its six behavior weights, and notifies the creature's AI controller at offset 0x620.
 * 
 * Edge cases and invariants:
 * - No null check is performed on pWeights, and individual float values are not clamped or normalized; callers must supply a valid 6-float buffer.
 * 
 * Compiler codegen details:
 * - Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy), the fixed 6-iteration loop is fully unrolled into raw 32-bit integer register moves (avoiding x87 FPU loads/stores), transferring the first five dwords through EDX and reusing EAX for the final dword once the source pointer is dead.
 */

#include "je_common.h"

class CSWCreature {
public:
    unsigned char m_pad000[0x4FC];
    float m_fAIBehaviorWeights[6];

    void SetAIBehaviorWeights(const float* pWeights);
};

void CSWCreature::SetAIBehaviorWeights(const float* pWeights) {
    for (int i = 0; i < 6; ++i) {
        m_fAIBehaviorWeights[i] = pWeights[i];
    }
}
