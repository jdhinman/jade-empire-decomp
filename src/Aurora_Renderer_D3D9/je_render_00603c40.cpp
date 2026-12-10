// Function: je_render_00603c40
// Address:  0x00603c40 (281 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:08:52.345Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00603c40
/*
 * Notes:
 * CMdlController::EvaluateFloatController evaluates a 1-channel Aurora MDL animation controller at timestamp `fTime`, supporting clamped endpoint keys, linear interpolation, and cubic Bezier tangent curves.
 * 
 * Parameters and struct layout:
 * - `this` (`CMdlController*`, ECX): MDL controller header with `uint16_t m_nRowCount` at `+0x06`, `uint16_t m_nTimeOffset` at `+0x08`, `uint16_t m_nDataOffset` at `+0x0A`, and `uint8_t m_nColumnCount` at `+0x0C` (low nibble = channel count, bits `0x30` = interpolation mode where `0x10` indicates Bezier keys with stride 3).
 * - `fTime` (`float`, stack arg 1): animation sample time.
 * - `pNode` (`CMdlNodeData*`, stack arg 2): node containing `float* m_pControllerData` at `+0x54`.
 * - `pOutValue` (`float*`, stack arg 3): destination pointer for the sampled float.
 * 
 * Algorithm and side effects:
 * 1. Validates `(m_nColumnCount & 0x0F) == 1`; returns `0` if this is not a single-float controller.
 * 2. Calls `FindKeyFrame(fTime, pNode, &nKeyIndex, &fFraction)` (`0x5ffa00`) to locate the enclosing keyframe interval and fractional weight.
 * 3. Sets `bBezier = ((nColFlags & 0x30) == 0x10)` and `nStride = bBezier ? 3 : 1`.
 * 4. If `nKeyIndex == 0`, returns the first key `m_pControllerData[m_nDataOffset]`; if `nKeyIndex == m_nRowCount`, clamps to the last key `m_pControllerData[(nKeyIndex - 1) * nStride + m_nDataOffset]`.
 * 5. For interior keyframes, evaluates either `EvalCubicBezierFloat(v0, v1, v0 + outTan, v1 + inTan, fFraction)` (`0x5c2bd0`) when `bBezier` is true, or linear `(1.0f - fFraction) * pKey[0] + fFraction * pKey[1]` otherwise, and returns `1`.
 * 
 * Compiler codegen notes:
 * - Caching `m_nColumnCount` in a local `uint8_t nColFlags` keeps it in `bl` across `FindKeyFrame`, while inlining `(nKeyIndex - 1) * nStride` inside each branch allocates `nStride` to `ecx` and `m_nRowCount` to `ebx` under `/G7` tuning.
 * - Both `nKeyIndex` and `fFraction` overlay the dead `fTime` and `pNode` stack argument slots (`[esp+0x10]` / `[esp+0x14]`), eliminating any prologue `sub esp`.
 */

typedef signed int int32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

extern "C" float __cdecl EvalCubicBezierFloat(float fP0, float fP1, float fTangent0, float fTangent1, float fT);

class CMdlNodeData {
public:
    unsigned char m_pad00[0x54];
    float* m_pControllerData;
};

class CMdlController {
public:
    unsigned char m_pad00[0x06];
    uint16_t m_nRowCount;
    uint16_t m_nTimeOffset;
    uint16_t m_nDataOffset;
    uint8_t m_nColumnCount;

    void FindKeyFrame(float fTime, CMdlNodeData* pNode, int32_t* pOutKeyIndex, float* pOutFraction);
    int32_t EvaluateFloatController(float fTime, CMdlNodeData* pNode, float* pOutValue);
};

int32_t CMdlController::EvaluateFloatController(float fTime, CMdlNodeData* pNode, float* pOutValue) {
    uint8_t nColFlags = m_nColumnCount;
    if ((nColFlags & 0x0F) != 1) {
        return 0;
    }

    int32_t nKeyIndex;
    float fFraction;
    FindKeyFrame(fTime, pNode, &nKeyIndex, &fFraction);

    bool bBezier = ((nColFlags & 0x30) == 0x10);
    int32_t nStride = bBezier ? 3 : 1;

    if (nKeyIndex == 0) {
        *pOutValue = pNode->m_pControllerData[m_nDataOffset];
        return 1;
    }

    if (nKeyIndex == m_nRowCount) {
        *pOutValue = pNode->m_pControllerData[(nKeyIndex - 1) * nStride + m_nDataOffset];
        return 1;
    }

    if (bBezier) {
        int32_t nIndex = (nKeyIndex - 1) * nStride + m_nDataOffset;
        float* pData = pNode->m_pControllerData;
        *pOutValue = EvalCubicBezierFloat(
            pData[nIndex],
            pData[nIndex + 2],
            pData[nIndex + 3] + pData[nIndex],
            pData[nIndex + 4] + pData[nIndex + 2],
            fFraction);
        return 1;
    }

    float* pKey = &pNode->m_pControllerData[(nKeyIndex - 1) * nStride + m_nDataOffset];
    *pOutValue = (1.0f - fFraction) * pKey[0] + fFraction * pKey[1];
    return 1;
}
