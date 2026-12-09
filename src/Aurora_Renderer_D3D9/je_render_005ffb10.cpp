// Function: je_render_005ffb10
// Address:  0x005ffb10 (229 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:35:53.080Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ffb10
/*
 * Notes:
 * Extracts an orientation keyframe quaternion from a BioWare Aurora MDL animation controller block (Aurora_Renderer_D3D9.cpp), supporting 64-bit compressed, 32-bit compressed, and uncompressed 4-float quaternion encodings as well as linear vs. Bezier keyframe strides.
 * 
 * Parameters and Struct Layout (CAnimControllerKey::GetQuaternionValue, __thiscall, ret 0xc):
 * - this: +0x6 uint16_t m_nNumRows, +0x8 uint16_t m_nTimeOffset, +0xa uint16_t m_nDataOffset, +0xc uint8_t m_nFlags (bits 0..3 = encoding format, bits 4..5 == 0x10 selects Bezier 3-tuple stride).
 * - nKeyIndex (int, [esp+0x4]): requested keyframe index, clamped to [0, m_nNumRows - 1].
 * - pModelData (CAnimModelData*, [esp+0x8]): +0x54 float* m_pControllerData backing array.
 * - pOutQuat (CQuat*, [esp+0xc]): destination quaternion in Aurora { w (+0x0), x (+0x4), y (+0x8), z (+0xc) } layout.
 * 
 * Algorithm and Side Effects:
 * - Clamps nKeyIndex to [0, m_nNumRows - 1] and computes nStride = ((m_nFlags & 0x30) == 0x10) ? 3 : 1.
 * - Dispatches on nFormat = m_nFlags & 0xf:
 *   - Format 5: reads two 32-bit words at m_nDataOffset + (nStride * nKeyIndex) * 2 and unpacks via DecompressQuat64 (0x005b6f50, sret CQuat).
 *   - Format 4: reads one 32-bit word at m_nDataOffset + nStride * nKeyIndex and unpacks via DecompressQuat32 (0x005b6e60, sret CQuat).
 *   - Format 3: reads four sequential floats (x, y, z, w) from m_nDataOffset + (nStride * nKeyIndex) * 4 into pOutQuat->{x, y, z, w}.
 * 
 * Compiler Codegen Notes:
 * - Declaring nFormat = m_nFlags & 0xf before pData = pModelData->m_pControllerData causes MSVC 7.1 (/O2) to emit mov edx, [esp+0x8]; mov edx, [edx+0x54] at the entry, branchless sete cl; lea ecx, [ecx+ecx+1] for the stride, and shared sret copy epilogue for formats 5 and 4.
 */

struct CQuat {
    float w, x, y, z;
};

struct CAnimModelData {
    unsigned char m_pad00[0x54];
    float* m_pControllerData; // +0x54
};

extern CQuat DecompressQuat64(uint32_t nLow, uint32_t nHigh);
extern CQuat DecompressQuat32(uint32_t nPacked);

struct CAnimControllerKey {
    unsigned char m_pad00[0x6];
    uint16_t m_nNumRows;     // +0x6
    uint16_t m_nTimeOffset;  // +0x8
    uint16_t m_nDataOffset;  // +0xa
    uint8_t m_nFlags;        // +0xc

    void GetQuaternionValue(int nKeyIndex, CAnimModelData* pModelData, CQuat* pOutQuat);
};

void CAnimControllerKey::GetQuaternionValue(int nKeyIndex, CAnimModelData* pModelData, CQuat* pOutQuat)
{
    int nFormat = m_nFlags & 0xf;
    float* pData = pModelData->m_pControllerData;

    if (nKeyIndex < 0) {
        nKeyIndex = 0;
    } else if (nKeyIndex > (int)m_nNumRows - 1) {
        nKeyIndex = (int)m_nNumRows - 1;
    }

    int nStride = ((m_nFlags & 0x30) == 0x10) ? 3 : 1;

    if (nFormat == 5) {
        int nOffset = m_nDataOffset + (nStride * nKeyIndex) * 2;
        uint32_t* pPacked = (uint32_t*)pData;
        *pOutQuat = DecompressQuat64(pPacked[nOffset], pPacked[nOffset + 1]);
    } else if (nFormat == 4) {
        int nOffset = m_nDataOffset + nStride * nKeyIndex;
        uint32_t* pPacked = (uint32_t*)pData;
        *pOutQuat = DecompressQuat32(pPacked[nOffset]);
    } else if (nFormat == 3) {
        int nOffset = m_nDataOffset + (nStride * nKeyIndex) * 4;
        pOutQuat->x = pData[nOffset++];
        pOutQuat->y = pData[nOffset++];
        pOutQuat->z = pData[nOffset++];
        pOutQuat->w = pData[nOffset];
    }
}
