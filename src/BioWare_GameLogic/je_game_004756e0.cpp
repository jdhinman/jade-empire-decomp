// Function: je_game_004756e0
// Address:  0x004756e0 (467 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:29:59.263Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004756e0
/*
 * Notes:
 * CBlendWeightSorter::SelectTopThreeIndices(const float* pWeights, unsigned char* pOutIndices) copies a 15-element floating-point weight array onto the stack alongside an array of 15 byte indices (0..14), sorts both arrays in descending weight order using a bubble sort, and writes the top 3 indices to pOutIndices via a 3-byte memcpy (emitted as a 16-bit word store plus an 8-bit byte store). Because the 15-byte aIndices buffer triggers MSVC 7.1's /GS stack security check, the function allocates a 0x50-byte frame with aWeights at [esp+0x00..0x3b], aIndices at [esp+0x3c..0x4a], and the security cookie at [esp+0x4c] validated via __security_check_cookie before ret 0x8. Under /O2 /G7, MSVC splits the combined initialization loop into an unrolled 15-element sequential dword copy followed by a tight byte-index loop, and 4x-unrolls the inner bubble-sort loop with x87 fld/fcomp/fnstsw/test ah,5/jp comparisons.
 */

#include <string.h>

class CBlendWeightSorter {
public:
    void SelectTopThreeIndices(const float* pWeights, unsigned char* pOutIndices);
};

void CBlendWeightSorter::SelectTopThreeIndices(const float* pWeights, unsigned char* pOutIndices) {
    float aWeights[15];
    unsigned char aIndices[15];

    for (int i = 0; i < 15; ++i) {
        aWeights[i] = pWeights[i];
        aIndices[i] = (unsigned char)i;
    }

    for (int i = 14; i >= 0; --i) {
        for (int j = 0; j < i; ++j) {
            if (aWeights[j] < aWeights[j + 1]) {
                float fTmp = aWeights[j];
                aWeights[j] = aWeights[j + 1];
                aWeights[j + 1] = fTmp;

                unsigned char nTmp = aIndices[j];
                aIndices[j] = aIndices[j + 1];
                aIndices[j + 1] = nTmp;
            }
        }
    }

    memcpy(pOutIndices, aIndices, 3);
}
