// Function: je_render_006188b0
// Address:  0x006188b0 (351 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:40:22.206Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006188b0
/*
 * Notes:
 * PackSkinVertexData (Aurora_Renderer_D3D9.cpp, 0x006188b0, 351 bytes) packs four bone indices and four skinning blend weights per vertex into either compressed integer or uncompressed floating-point D3D9 vertex buffer streams and returns a 64-bit packed hash key.
 * 
 * Parameters (__cdecl):
 * - pSrcIndices (int16_t*): Input array of 4 signed 16-bit bone indices (negative indices encode special/remapped palette entries).
 * - pSrcWeights (float*): Input array of 4 normalized blend weights.
 * - pDstIndices (void*): Destination buffer written as uint8_t[4] when byte indices are enabled, or int16_t[4] otherwise.
 * - pDstWeights (void*): Destination buffer written as int16_t[4] (scaled by 32767.0f) when short weights are enabled, or float[4] otherwise.
 * - bRemapMode (int): Non-zero when applying palette index offset remapping (disables byte-index packing and applies -18 / -45 offsets).
 * 
 * Algorithm and side effects:
 * 1. Evaluates bByteIndices = (g_bEnableCompressedSkin && (g_pRenderDevice->m_nSkinCaps & 0x5) != 0 && bRemapMode == 0) and bShortWeights = (g_bEnableCompressedSkin && (g_pRenderDevice->m_nSkinCaps & 0xA) != 0).
 * 2. Loops i = 0..3:
 *    - Converts weight to int16_t(pSrcWeights[i] * 32767.0f) if bShortWeights, else copies float weight directly.
 *    - For non-negative pSrcIndices[i], writes uint8_t or int16_t bone index, subtracting 18 if bRemapMode != 0.
 *    - For negative pSrcIndices[i], adds 190 (0xBE); if bRemapMode != 0, subtracts 45 (0x2D) and writes int16_t, else writes uint8_t/int16_t.
 *    - Quantizes weight to uint8_t(pSrcWeights[i] * 255.0f) and ORs it into bits (i*8 + 32)..(i*8 + 39) of the 64-bit return key, and ORs the output bone index low byte into bits (i*8)..(i*8 + 7).
 * 3. Returns the 64-bit hash key in edx:eax.
 * 
 * Compiler codegen notes:
 * Indexing pSrcIndices[i] directly in the if (pSrcIndices[i] >= 0) branch (instead of hoisting into a local int16_t) reproduces the exact mov cl, al byte store, keeps nKey on the stack ([esp+0x18]/[esp+0x1c]), keeps pSrcIndices - pDstIndices in ebx, and matches the 0x10-byte stack frame across all 111 instructions.
 */

class CRenderDevice {
public:
    uint32_t m_pad00[0x568 / 4];
    uint8_t m_nSkinCaps; // +0x568
};

extern uint8_t g_bEnableCompressedSkin;
extern CRenderDevice* g_pRenderDevice;

uint64_t PackSkinVertexData(int16_t* pSrcIndices, float* pSrcWeights, void* pDstIndices, void* pDstWeights, int bRemapMode)
{
    uint64_t nKey = 0;
    bool bByteIndices = (g_bEnableCompressedSkin != 0 && (g_pRenderDevice->m_nSkinCaps & 0x5) != 0 && bRemapMode == 0);
    bool bShortWeights = (g_bEnableCompressedSkin != 0 && (g_pRenderDevice->m_nSkinCaps & 0xA) != 0);

    uint8_t* pDstByteIdx = (uint8_t*)pDstIndices;
    int16_t* pDstShortIdx = (int16_t*)pDstIndices;
    int16_t* pDstShortWgt = (int16_t*)pDstWeights;
    float* pDstFloatWgt = (float*)pDstWeights;

    for (int i = 0; i < 4; ++i) {
        if (bShortWeights) {
            pDstShortWgt[i] = (int16_t)(int)(pSrcWeights[i] * 32767.0f);
        } else {
            pDstFloatWgt[i] = pSrcWeights[i];
        }

        if (pSrcIndices[i] >= 0) {
            if (bByteIndices) {
                pDstByteIdx[i] = (uint8_t)pSrcIndices[i];
            } else {
                pDstShortIdx[i] = pSrcIndices[i];
            }
            if (bRemapMode != 0) {
                pDstShortIdx[i] -= 18;
            }
        } else {
            int16_t nBone = pSrcIndices[i] + 190;
            if (bRemapMode != 0) {
                pDstShortIdx[i] = nBone - 45;
            } else if (bByteIndices) {
                pDstByteIdx[i] = (uint8_t)nBone;
            } else {
                pDstShortIdx[i] = nBone;
            }
        }

        uint8_t nQuantWeight = (uint8_t)(int)(pSrcWeights[i] * 255.0f);
        nKey |= ((uint64_t)nQuantWeight) << (i * 8 + 32);
        if (bByteIndices) {
            nKey |= ((uint64_t)pDstByteIdx[i]) << (i * 8);
        } else {
            nKey |= ((uint64_t)(uint8_t)pDstShortIdx[i]) << (i * 8);
        }
    }

    return nKey;
}
