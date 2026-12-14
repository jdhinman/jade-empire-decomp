// Function: je_ui_004375a0
// Address:  0x004375a0 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:58:04.123Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_004375a0
/*
 * Notes:
 * SelectWeightedIndex (VA 0x004375a0, Aurora_UI_Menus.cpp) is a __stdcall (2 stack args, ret 0x8) weighted random bucket selector that samples a uniform positive float in (0, 1] and locates the matching interval in a cumulative probability/weight array.
 * 
 * Parameters & Return Value:
 * - pCumWeights (esp+0x4): pointer to an array of nCount cumulative floating-point weight thresholds.
 * - nCount (esp+0x8): number of buckets in pCumWeights.
 * - Returns the 0-based index of the selected bucket, defaulting to 0 if fRoll <= pCumWeights[0] or if no bucket matches.
 * 
 * Algorithm & Edge Cases:
 * 1. Loops calling rand() (VA 0x006b2cc3) and scaling by 1.0f / 32767.0f (0x6e2480, 3.05185e-5f) until fRoll > 0.0f (rejecting zero rolls via fcomp 0.0f; test ah, 0x41; jnp).
 * 2. If fRoll <= pCumWeights[0], returns 0 immediately.
 * 3. Otherwise iterates i from 1 to nCount - 1, returning i as soon as fRoll > pCumWeights[i - 1] && fRoll <= pCumWeights[i]. Falls back to returning 0 if the loop terminates without a match.
 * 
 * Codegen Notes:
 * Matches 42/42 instructions (stack_delta=0) on the first pass under MSVC 7.1 (/O2 /G7), including shrink-wrapped push esi after the do-while rejection loop and separate epilogues for return 0 and return i.
 */

extern "C" int rand();

int __stdcall SelectWeightedIndex(const float* pCumWeights, int nCount) {
    float fRoll;
    do {
        fRoll = (float)rand() * (1.0f / 32767.0f);
    } while (fRoll <= 0.0f);

    if (fRoll <= pCumWeights[0]) {
        return 0;
    }

    for (int i = 1; i < nCount; ++i) {
        if (fRoll > pCumWeights[i - 1] && fRoll <= pCumWeights[i]) {
            return i;
        }
    }
    return 0;
}
