// Function: je_game_00436c30
// Address:  0x00436c30 (270 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:52:31.678Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00436c30
/*
 * Notes:
 * CWeightNormalizer::NormalizeWeights (0x00436C30, 270 bytes, BioWare_GameLogic.cpp) normalizes an array of floating-point weights in place so that their sum equals 1.0, falling back to a uniform distribution when the total weight is near zero.
 * 
 * Parameters & Key Offsets:
 * - this (CWeightNormalizer*, ecx unused; __thiscall / __stdcall ret 0x8).
 * - nCount (int32_t, [esp+0x4] -> ecx): number of float weights in pWeights.
 * - pWeights (float*, [esp+0x10] -> edi): contiguous float array modified in place.
 * 
 * Algorithm & Side Effects:
 * 1. Sums all nCount entries of pWeights into fSum starting from 0.0f.
 * 2. If fSum is already within [0.999f, 1.001f] (i.e., skips work unless fSum < 0.999f || fSum > 1.001f), returns without modifying pWeights.
 * 3. If fSum <= 0.0001f: when nCount > 0, computes fUniform = 1.0f / (float)nCount and fills all nCount elements with fUniform.
 * 4. Otherwise divides each element pWeights[i] by fSum.
 * 
 * Codegen Details:
 * - MSVC 7.1 auto-unrolls both the summation loop and the division loop by 4 (hoisting 1.0f / fSum into a reciprocal multiply), optimizes the uniform fill into rep stosd, and guarding 1.0f / nCount with if (nCount > 0) makes jle jump directly to the trailing epilogue at 0x00436D39 without extra loop-alignment padding.
 */

typedef signed int int32_t;

class CWeightNormalizer {
public:
    void NormalizeWeights(int32_t nCount, float* pWeights);
};

void CWeightNormalizer::NormalizeWeights(int32_t nCount, float* pWeights) {
    float fSum = 0.0f;
    for (int32_t i = 0; i < nCount; i++) {
        fSum += pWeights[i];
    }

    if (fSum < 0.999f || fSum > 1.001f) {
        if (fSum <= 0.0001f) {
            if (nCount > 0) {
                float fUniform = 1.0f / (float)nCount;
                for (int32_t i = 0; i < nCount; i++) {
                    pWeights[i] = fUniform;
                }
            }
        } else {
            for (int32_t i = 0; i < nCount; i++) {
                pWeights[i] /= fSum;
            }
        }
    }
}
