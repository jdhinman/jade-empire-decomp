// Function: je_game_00436d40
// Address:  0x00436d40 (967 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:24:17.438Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00436d40
/*
 * Notes:
 * CBalanceNormalizer::NormalizeWeights(int nCount, float* pValues) (0x00436D40, 967 bytes) is a static __stdcall utility in BioWare_GameLogic.cpp called from 0x00439D90 that balances an array of signed floating-point weights so that the sum of positive entries and the magnitude of the sum of negative entries are equalized and capped to [-100.0, +100.0].
 * 
 * Algorithm & Parameters:
 * - nCount (esp+0x4): number of float elements in pValues.
 * - pValues (esp+0x8): in/out array of nCount floats.
 * 1. Accumulation pass: Iterates i = 0..nCount-1, summing strictly positive elements into fPosSum and strictly negative elements into fNegSum.
 * 2. Degenerate/already-balanced early exits: If fPosSum == 0.0f or fNegSum == 0.0f, all nCount entries are zeroed (compiled to rep stosd when nCount > 0) and the function returns. If fPosSum == -fNegSum, the array is already balanced and returns unchanged.
 * 3. Target range selection: Defaults to fPosTarget = 100.0f and fNegTarget = -100.0f. When both sums exceed 100 in magnitude (fNegSum < -100.0f && fPosSum > 100.0f), the +/-100.0f caps are kept. Otherwise, if fNegSum >= -100.0f and either fPosSum > 100.0f or -fNegSum > fPosSum, both sides target the negative magnitude (fPosTarget = -fNegSum, fNegTarget = fNegSum). If the positive side is smaller within the cap ((fNegSum < -100.0f && fPosSum <= 100.0f) || (fNegSum >= -100.0f && fPosSum <= 100.0f && -fNegSum < fPosSum)), both sides target fPosSum (fPosTarget = fPosSum, fNegTarget = -fPosSum).
 * 4. Rescaling passes: First scales all negative entries by (pValues[i] / fNegSum) * fNegTarget, then scales all positive entries by (pValues[i] / fPosSum) * fPosTarget.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oi /Oy) automatically 4x-unrolls all three float array loops with scalar tail loops, reuses the dead stack parameter slots [esp+0x10] and [esp+0x14] for fPosTarget and -fNegSum while keeping nCount in ecx and pValues in edi, and keeps fPosSum/fNegSum/fNegTarget resident on the x87 FPU stack.
 */

class CBalanceNormalizer {
public:
    static void __stdcall NormalizeWeights(int nCount, float* pValues);
};

void __stdcall CBalanceNormalizer::NormalizeWeights(int nCount, float* pValues) {
    float fPosSum = 0.0f;
    float fNegSum = 0.0f;

    int i;
    for (i = 0; i < nCount; i++) {
        if (pValues[i] > 0.0f) {
            fPosSum += pValues[i];
        } else if (pValues[i] < 0.0f) {
            fNegSum += pValues[i];
        }
    }

    if (fPosSum == 0.0f || fNegSum == 0.0f) {
        for (i = 0; i < nCount; i++) {
            pValues[i] = 0.0f;
        }
        return;
    }

    if (fPosSum == -fNegSum) {
        return;
    }

    float fPosTarget = 100.0f;
    float fNegTarget = -100.0f;

    if (fNegSum < -100.0f && fPosSum > 100.0f) {
        fPosTarget = 100.0f;
        fNegTarget = -100.0f;
    } else {
        if ((fNegSum >= -100.0f && fPosSum > 100.0f) || (fNegSum >= -100.0f && -fNegSum > fPosSum)) {
            fPosTarget = -fNegSum;
            fNegTarget = fNegSum;
        }
        if ((fNegSum < -100.0f && fPosSum <= 100.0f) || (fNegSum >= -100.0f && fPosSum <= 100.0f && -fNegSum < fPosSum)) {
            fPosTarget = fPosSum;
            fNegTarget = -fPosSum;
        }
    }

    for (i = 0; i < nCount; i++) {
        if (pValues[i] < 0.0f) {
            pValues[i] = (pValues[i] / fNegSum) * fNegTarget;
        }
    }

    for (i = 0; i < nCount; i++) {
        if (pValues[i] > 0.0f) {
            pValues[i] = (pValues[i] / fPosSum) * fPosTarget;
        }
    }
}
