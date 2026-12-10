// Function: je_render_005ffa00
// Address:  0x005ffa00 (268 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:03:39.422Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ffa00
/*
 * Notes:
 * CKeyframeController::FindKeyFrame locates the bracketing keyframe index and interpolation fraction for a given animation timestamp over a sorted array of 8.8 fixed-point quantized uint16 timestamps.
 * 
 * Parameters & Layout:
 * - this (ECX): CKeyframeController* holding m_nNumKeys (uint16_t at +0x06) and m_nKeyOffset (uint16_t at +0x08).
 * - fTime ([esp+4]): float query time in seconds.
 * - pTrack ([esp+8]): CAnimTrackData* containing uint16_t* m_pTimeKeys at +0x4C.
 * - pOutKeyIndex ([esp+0xC]): int32_t* receiving the resolved upper key index.
 * - pOutFraction ([esp+0x10]): float* receiving the interpolation factor in [0.0, 1.0].
 * 
 * Algorithm & Side Effects:
 * 1. Computes pKeys = &pTrack->m_pTimeKeys[m_nKeyOffset] and quantizes nTarget = (uint16_t)(int32_t)((fTime - 1e-5f) * 256.0f).
 * 2. If m_nNumKeys == 0 or pKeys[0] >= nTarget, outputs (*pOutKeyIndex = 0, *pOutFraction = 1.0f) and returns.
 * 3. If pKeys[m_nNumKeys - 1] < nTarget, outputs (*pOutKeyIndex = m_nNumKeys, *pOutFraction = 1.0f) and returns.
 * 4. Binary-searches [1, m_nNumKeys - 1] using mid = (low + high) >> 1 until pKeys[mid - 1] < nTarget <= pKeys[mid], writing *pOutKeyIndex = low.
 * 5. Computes fDelta = (float)(pKeys[low] - pKeys[low - 1]) * (1.0f / 256.0f). If fDelta >= 1e-10f, writes *pOutFraction = (float)(nTarget - pKeys[low - 1]) / (fDelta * 256.0f); otherwise writes 0.0f.
 * 
 * Codegen Details:
 * Using signed shift (nLow + nHigh) >> 1 for sar eax, 1 and structuring the zero-delta guard as if (fDelta >= 1e-10f) matches the exact fcom / test ah, 1; jne test and all 87 instructions.
 */

struct CAnimTrackData {
    uint8_t m_pad00[0x4C];
    uint16_t* m_pTimeKeys;
};

class CKeyframeController {
public:
    uint8_t m_pad00[0x6];
    uint16_t m_nNumKeys;
    uint16_t m_nKeyOffset;

    void FindKeyFrame(float fTime, CAnimTrackData* pTrack, int32_t* pOutKeyIndex, float* pOutFraction);
};

void CKeyframeController::FindKeyFrame(float fTime, CAnimTrackData* pTrack, int32_t* pOutKeyIndex, float* pOutFraction) {
    uint16_t* pKeys = &pTrack->m_pTimeKeys[m_nKeyOffset];
    uint16_t nTarget = (uint16_t)(int32_t)((fTime - 1.0e-5f) * 256.0f);

    if (m_nNumKeys == 0 || pKeys[0] >= nTarget) {
        *pOutKeyIndex = 0;
        *pOutFraction = 1.0f;
        return;
    }

    if (pKeys[m_nNumKeys - 1] < nTarget) {
        *pOutKeyIndex = m_nNumKeys;
        *pOutFraction = 1.0f;
        return;
    }

    int32_t nLow = 1;
    int32_t nHigh = m_nNumKeys - 1;
    while (nLow < nHigh) {
        int32_t nMid = (nLow + nHigh) >> 1;
        if (pKeys[nMid] < nTarget) {
            nLow = nMid + 1;
        } else if (pKeys[nMid - 1] < nTarget) {
            nLow = nMid;
            break;
        } else {
            nHigh = nMid;
        }
    }

    *pOutKeyIndex = nLow;
    float fDelta = (float)(pKeys[nLow] - pKeys[nLow - 1]) * (1.0f / 256.0f);
    if (fDelta >= 1.0e-10f) {
        *pOutFraction = (float)(nTarget - pKeys[nLow - 1]) / (fDelta * 256.0f);
    } else {
        *pOutFraction = 0.0f;
    }
}
