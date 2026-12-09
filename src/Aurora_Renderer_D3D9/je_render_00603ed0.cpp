// Function: je_render_00603ed0
// Address:  0x00603ed0 (931 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:37:04.779Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00603ed0
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraController::EvalVec3 (Aurora_Renderer_D3D9.cpp) evaluates an Aurora model animation controller that outputs a 3-component vector (such as node position or RGB color) at a given playback timestamp, supporting both linear keyframe interpolation and cubic Bezier spline interpolation with per-keyframe in/out tangents.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CAuroraController* in ECX): controller header with m_nType (+0x00, type 8 = position controller scaled by g_fPositionScale), m_nKeyCount (+0x06, uint16_t), m_nDataOffset (+0x0a, uint16_t float index into CControllerData::m_pValues), and m_nFlags (+0x0c: low nibble == 2 identifies 3-float vector data; bits 0x30 == 0x10 enables Bezier spline mode).
 * - fTime (float, stack +0x04): evaluation timestamp; overwritten in-place with the normalized inter-keyframe interpolation fraction by FindKeyFrame().
 * - pData (CControllerData*, stack +0x08): controller payload container holding float* m_pValues at +0x54.
 * - pOut (GameVec3*, stack +0x0c): output 3D vector receiving the scaled interpolated value.
 * 
 * Algorithm & Side Effects:
 * 1. Validates (m_nFlags & 0xf) == 2; returns 0 immediately for non-vec3 controllers.
 * 2. Calls FindKeyFrame(fTime, pData, &nKeyIndex, &fTime) to locate the active keyframe bracket and normalized alpha [0, 1].
 * 3. Lazily initializes two function-static GameVec3 scratch vectors (s_vStart, s_vEnd) via MSVC one-time init guard bits; sets fScale = (m_nType == 8) ? g_fPositionScale : 1.0f; selects stride 9 floats/key for Bezier or 3 floats/key for linear.
 * 4. Clamps before the first keyframe (nKeyIndex == 0) or at/after the last keyframe (nKeyIndex == m_nKeyCount) by reading 3 sequential floats from m_pValues, multiplying by fScale, and returning 1.
 * 5. For intermediate Bezier keyframes, reads s_vStart (offsets +0..+2), s_vEnd (+9..+11), vOutTan (+6..+8), and vInTan (+12..+14), evaluates VectorBezierInterp(s_vStart, s_vEnd, s_vStart + vOutTan, s_vEnd + vInTan, fTime), scales by fScale, and returns 1.
 * 6. For intermediate linear keyframes, reads 6 sequential floats into s_vStart and s_vEnd, evaluates VectorLerp(s_vStart, s_vEnd, fTime), scales by fScale, and returns 1.
 * 
 * Compiler & Codegen Details (MSVC 7.1 /O2):
 * Local frame is 0x34 bytes; MSVC reuses arg1's stack slot for fScale and shrink-wraps push/pop ebx around the m_nKeyCount comparison. Constructing local vOutTan and vInTan by field assignment (rather than a 3-float constructor) keeps their x/y components in a 4-deep x87 stack beneath s_vEnd + vInTan and s_vStart + vOutTan, matching every fld/fadd/fstp instruction identically.
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    GameVec3 operator+(const GameVec3& rhs) const {
        return GameVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

inline GameVec3 operator*(float fScale, const GameVec3& v) {
    return GameVec3(fScale * v.x, fScale * v.y, fScale * v.z);
}

extern "C" GameVec3 __cdecl VectorBezierInterp(const GameVec3& vStart, const GameVec3& vEnd, const GameVec3& vCtrl1, const GameVec3& vCtrl2, float fAlpha);
extern "C" GameVec3 __cdecl VectorLerp(const GameVec3& vStart, const GameVec3& vEnd, float fAlpha);

extern float g_fPositionScale;

struct CControllerData {
    uint8_t m_pad00[0x54];
    float* m_pValues; // +0x54
};

class CAuroraController {
public:
    uint32_t m_nType;       // +0x00
    uint16_t m_nPad04;      // +0x04
    uint16_t m_nKeyCount;   // +0x06
    uint16_t m_nTimeOffset; // +0x08
    uint16_t m_nDataOffset; // +0x0a
    uint8_t m_nFlags;       // +0x0c

    void FindKeyFrame(float fTime, CControllerData* pData, int* pOutIndex, float* pOutAlpha);
    int EvalVec3(float fTime, CControllerData* pData, GameVec3* pOut);
};

int CAuroraController::EvalVec3(float fTime, CControllerData* pData, GameVec3* pOut) {
    if ((m_nFlags & 0xf) != 2) {
        return 0;
    }

    int nKeyIndex;
    FindKeyFrame(fTime, pData, &nKeyIndex, &fTime);

    static GameVec3 s_vStart(0.0f, 0.0f, 0.0f);
    static GameVec3 s_vEnd(0.0f, 0.0f, 0.0f);

    float fScale = 1.0f;
    if (m_nType == 8) {
        fScale = g_fPositionScale;
    }

    bool bBezier = ((m_nFlags & 0x30) == 0x10);
    int nStride = bBezier ? 9 : 3;

    if (nKeyIndex == 0) {
        int nIdx = m_nDataOffset;
        pOut->x = pData->m_pValues[nIdx++];
        pOut->y = pData->m_pValues[nIdx++];
        pOut->z = pData->m_pValues[nIdx];
        *pOut = fScale * (*pOut);
        return 1;
    }

    if (nKeyIndex == m_nKeyCount) {
        int nIdx = m_nDataOffset + (nKeyIndex - 1) * nStride;
        pOut->x = pData->m_pValues[nIdx++];
        pOut->y = pData->m_pValues[nIdx++];
        pOut->z = pData->m_pValues[nIdx];
        *pOut = fScale * (*pOut);
        return 1;
    }

    if (bBezier) {
        int nBase = m_nDataOffset + (nKeyIndex - 1) * nStride;
        s_vStart.x = pData->m_pValues[nBase];
        s_vStart.y = pData->m_pValues[nBase + 1];
        s_vStart.z = pData->m_pValues[nBase + 2];
        s_vEnd.x = pData->m_pValues[nBase + 9];
        s_vEnd.y = pData->m_pValues[nBase + 10];
        s_vEnd.z = pData->m_pValues[nBase + 11];

        float* pVals = pData->m_pValues;
        GameVec3 vOutTan;
        vOutTan.x = pVals[nBase + 6];
        vOutTan.y = pVals[nBase + 7];
        vOutTan.z = pVals[nBase + 8];
        GameVec3 vInTan;
        vInTan.x = pVals[nBase + 12];
        vInTan.y = pVals[nBase + 13];
        vInTan.z = pVals[nBase + 14];
        *pOut = fScale * VectorBezierInterp(s_vStart, s_vEnd, s_vStart + vOutTan, s_vEnd + vInTan, fTime);
        return 1;
    } else {
        int nIdx = m_nDataOffset + (nKeyIndex - 1) * nStride;
        s_vStart.x = pData->m_pValues[nIdx++];
        s_vStart.y = pData->m_pValues[nIdx++];
        s_vStart.z = pData->m_pValues[nIdx++];
        s_vEnd.x = pData->m_pValues[nIdx++];
        s_vEnd.y = pData->m_pValues[nIdx++];
        s_vEnd.z = pData->m_pValues[nIdx];
        *pOut = fScale * VectorLerp(s_vStart, s_vEnd, fTime);
        return 1;
    }
}
