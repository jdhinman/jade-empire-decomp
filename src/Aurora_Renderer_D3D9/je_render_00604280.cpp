// Function: je_render_00604280
// Address:  0x00604280 (712 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:17:19.544Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00604280
/*
 * Notes:
 * CAurController::EvaluateLipSyncVector (0x00604280) evaluates a 3-component vector animation controller (typically facial/lip-sync bone position or morph delta) by combining a primary keyframe blend between two 24-fps frame indices with a weighted sum of phoneme/pose deltas packed as (time, weight) byte pairs.
 * 
 * Parameters & Layout:
 * - this (CAurController*): m_nNumKeys (+0x06, uint16), m_nTimeOffset (+0x08, uint16), m_nDataOffset (+0x0A, uint16 float-array base index into CAurAnimData::m_pData), and m_nFlags (+0x0C, uint8; low nibble must equal 2 for 3-float vector data, otherwise returns 0).
 * - pWeights (const uint8_t*): buffer of nWeightBytes / 2 pairs where byte [2*i] encodes sample time in [0,1] (scaled by 1/255) and byte [2*i+1] encodes pose weight in [0,1] (scaled by 1/255).
 * - pAnimData (CAurAnimData*): holds uint16_t* m_pTimeKeys (+0x4C) and float* m_pData (+0x54).
 * - nFrameA, nFrameB (int): discrete 24-fps keyframe indices converted to seconds via * (1.0f / 24.0f).
 * - pOutVec (CVec3*): receives the evaluated delta vector; fBlend (float): interpolation factor applied when fBlend < 1.0f.
 * 
 * Algorithm & Codegen Notes:
 * The function samples the rest pose vBase at t=0.0f, then vFrameA and vFrameB at nFrameA/24 and nFrameB/24 via same-TU binary search CAurController::FindKeyframe (0x005FFA00). For each weight pair, it samples vKey and accumulates (vKey - vBase) * fWeight into vAccum. If fBlend < 1.0f, vFrameA is linearly blended as (1.0f - fBlend) * vFrameB + vFrameA * fBlend before writing *pOutVec = (vFrameA - vBase) + vAccum and returning 1. Having CAurController::FindKeyframe defined in the same translation unit lets MSVC 7.1 (/O2 /G7) prove m_nDataOffset is unmodified across calls, CSEing it in edi across the three initial lookups and rematerializing [ebx+0xA] inside the loop without spilling.
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;

    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    __forceinline CVec3 operator-(const CVec3& rhs) const {
        return CVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    __forceinline CVec3 operator+(const CVec3& rhs) const {
        return CVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    __forceinline CVec3 operator*(float s) const {
        return CVec3(x * s, y * s, z * s);
    }

    __forceinline CVec3& operator+=(const CVec3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

static __forceinline CVec3 operator*(float s, const CVec3& v) {
    return CVec3(v.x * s, s * v.y, s * v.z);
}

struct CAurAnimData {
    uint8_t m_pad00[0x4C];
    uint16_t* m_pTimeKeys; // +0x4C
    uint8_t m_pad50[0x04];
    float* m_pData;        // +0x54
};

struct CAurController {
    uint8_t m_pad00[0x06];
    uint16_t m_nNumKeys;    // +0x06
    uint16_t m_nTimeOffset; // +0x08
    uint16_t m_nDataOffset; // +0x0A
    uint8_t m_nFlags;       // +0x0C

    __declspec(noinline) void FindKeyframe(float fTime, CAurAnimData* pAnimData, int* pOutIdx, float* pOutFrac);
    int EvaluateLipSyncVector(const uint8_t* pWeights, CAurAnimData* pAnimData, int nWeightBytes, int nFrameA, int nFrameB, CVec3* pOutVec, float fBlend);
};

__declspec(noinline) void CAurController::FindKeyframe(float fTime, CAurAnimData* pAnimData, int* pOutIdx, float* pOutFrac) {
    uint16_t* pTimes = pAnimData->m_pTimeKeys + m_nTimeOffset;
    uint16_t nTarget = (uint16_t)(int)((fTime - 1e-5f) * 256.0f);
    uint16_t nCount = m_nNumKeys;
    if (nCount == 0 || pTimes[0] >= nTarget) {
        *pOutIdx = 0;
        *pOutFrac = 1.0f;
        return;
    }
    int nHigh = nCount;
    if (pTimes[nHigh - 1] < nTarget) {
        *pOutIdx = nHigh;
        *pOutFrac = 1.0f;
        return;
    }
    int nLow = 1;
    int nHi = nHigh - 1;
    while (nLow < nHi) {
        int nMid = (nHi + nLow) >> 1;
        if (pTimes[nMid] < nTarget) {
            nLow = nMid + 1;
        } else if (pTimes[nMid - 1] < nTarget) {
            nLow = nMid;
            break;
        } else {
            nHi = nMid;
        }
    }
    *pOutIdx = nLow;
    float fSpan = (float)((int)pTimes[nLow] - (int)pTimes[nLow - 1]) * (1.0f / 256.0f);
    if (fSpan < 1e-10f) {
        *pOutFrac = 0.0f;
        return;
    }
    *pOutFrac = (float)((int)nTarget - (int)pTimes[nLow - 1]) / (fSpan * 256.0f);
}

int CAurController::EvaluateLipSyncVector(const uint8_t* pWeights, CAurAnimData* pAnimData, int nWeightBytes, int nFrameA, int nFrameB, CVec3* pOutVec, float fBlend) {
    if ((m_nFlags & 0x0f) != 2) {
        return 0;
    }

    float fFrac;
    int nKeyIdx;
    CVec3 vAccum(0.0f, 0.0f, 0.0f);
    FindKeyframe(0.0f, pAnimData, &nKeyIdx, &fFrac);
    float* pData = pAnimData->m_pData;
    int nIdx = m_nDataOffset + nKeyIdx * 3;
    CVec3 vBase;
    vBase.x = pData[nIdx++];
    vBase.y = pData[nIdx++];
    vBase.z = pData[nIdx];

    FindKeyframe((float)nFrameA * (1.0f / 24.0f), pAnimData, &nKeyIdx, &fFrac);
    nIdx = m_nDataOffset + nKeyIdx * 3;
    CVec3 vFrameA;
    vFrameA.x = pData[nIdx++];
    vFrameA.y = pData[nIdx++];
    vFrameA.z = pData[nIdx];

    FindKeyframe((float)nFrameB * (1.0f / 24.0f), pAnimData, &nKeyIdx, &fFrac);
    nIdx = m_nDataOffset + nKeyIdx * 3;
    CVec3 vFrameB;
    vFrameB.x = pData[nIdx++];
    vFrameB.y = pData[nIdx++];
    vFrameB.z = pData[nIdx];

    int nPairs = nWeightBytes / 2;
    for (int i = 0; i < nPairs; i++) {
        float fWeight = (float)pWeights[i * 2 + 1] * (1.0f / 255.0f);
        FindKeyframe((float)pWeights[i * 2] * (1.0f / 255.0f), pAnimData, &nKeyIdx, &fFrac);
        int nKeyOff = m_nDataOffset + nKeyIdx * 3;
        CVec3 vKey;
        vKey.x = pData[nKeyOff++];
        vKey.y = pData[nKeyOff++];
        vKey.z = pData[nKeyOff];
        vAccum += (vKey - vBase) * fWeight;
    }

    if (fBlend < 1.0f) {
        vFrameA = (1.0f - fBlend) * vFrameB + vFrameA * fBlend;
    }

    *pOutVec = (vFrameA - vBase) + vAccum;
    return 1;
}
