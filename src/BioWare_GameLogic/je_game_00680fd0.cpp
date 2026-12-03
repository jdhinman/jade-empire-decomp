// Function: je_game_00680fd0
// Address:  0x00680fd0 (1390 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:39:39.953Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00680fd0
/*
 * Notes:
 * Parses a BioWare LTR (V1.0) random-name-generator letter-frequency resource into 1D, 2D, and 3D Markov probability tables (typically CResLTR::OnResourceServiced). Struct layout on this (ECX, __thiscall, 0 stack args): +0x00 vtable (slot +0x10 invoked to release/cancel on header mismatch), +0x10 m_pData (raw resource buffer), +0x18 m_nSize (raw buffer length), +0x28/+0x2c/+0x30 m_pTripleStart/Mid/End (float***), +0x34/+0x38/+0x3c m_pDoubleStart/Mid/End (float**), +0x40/+0x44/+0x48 m_pSingleStart/Mid/End (float*), +0x4c m_pLTRHeader (9-byte header: 4-byte file type "LTR " = 0x2052544c, 4-byte version "V1.0" = 0x302e3156, 1-byte uint8_t m_nNumLetters), +0x50 m_pLTRData (m_pData + 9), +0x54 m_nLTRDataSize (m_nSize - 9), +0x58 m_bLoaded. ABI/codegen rationale: declaring function-scoped uint8_t i, j and a local uint8_t* pData before the allocation and copy loops reproduces the exact 12-byte local stack frame (0xc) with pData at [esp+0x18] (-0x4), scaled-index spills at [esp+0x14] (-0x8), and loop bytes at [esp+0x12]/[esp+0x13], while keeping pData unaliased across intrinsic memcpy (rep movsd/movsb) calls as m_pLTRHeader is reloaded each step. Edge cases for modders: returns 0 if m_pData is null and 1 immediately if m_bLoaded is already set; header magic/version mismatch triggers virtual slot +0x10 before returning 0; allocation failure mid-way returns 0 without freeing earlier tables; and the size check (nOffset > m_nLTRDataSize) occurs only after all 3*(N + N^2 + N^3)*4 bytes are copied, so custom .ltr files must include the full payload matching m_nNumLetters (usually 28) to avoid out-of-bounds reads.
 */

#include "je_common.h"
#include <string.h>

struct CResLTRHeader {
    char m_cFileType[4];
    char m_cFileVersion[4];
    uint8_t m_nNumLetters;
};

class CResLTR {
public:
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual void vslot3() = 0;
    virtual void ReleaseResourceData() = 0;

    uint8_t m_pad04[0x0c];
    void* m_pData;
    uint32_t m_pad14;
    uint32_t m_nSize;
    uint8_t m_pad1c[0x0c];
    float*** m_pTripleStart;
    float*** m_pTripleMid;
    float*** m_pTripleEnd;
    float** m_pDoubleStart;
    float** m_pDoubleMid;
    float** m_pDoubleEnd;
    float* m_pSingleStart;
    float* m_pSingleMid;
    float* m_pSingleEnd;
    CResLTRHeader* m_pLTRHeader;
    uint8_t* m_pLTRData;
    uint32_t m_nLTRDataSize;
    int32_t m_bLoaded;

    int32_t sub_00680fd0();
};

int32_t CResLTR::sub_00680fd0() {
    uint8_t i, j;
    uint8_t* pData;
    uint32_t nOffset;

    if (!m_pData) {
        return 0;
    }
    if (m_bLoaded) {
        return 1;
    }

    m_nLTRDataSize = m_nSize - 9;
    m_pLTRHeader = (CResLTRHeader*)m_pData;

    if (*(uint32_t*)m_pLTRHeader->m_cFileType != 0x2052544c) {
        ReleaseResourceData();
        return 0;
    }
    if (*(uint32_t*)m_pLTRHeader->m_cFileVersion != 0x302e3156) {
        ReleaseResourceData();
        return 0;
    }

    m_pSingleStart = new float[m_pLTRHeader->m_nNumLetters];
    m_pSingleMid = new float[m_pLTRHeader->m_nNumLetters];
    m_pSingleEnd = new float[m_pLTRHeader->m_nNumLetters];
    if (!m_pSingleStart || !m_pSingleMid || !m_pSingleEnd) {
        return 0;
    }

    m_pDoubleStart = new float*[m_pLTRHeader->m_nNumLetters];
    m_pDoubleMid = new float*[m_pLTRHeader->m_nNumLetters];
    m_pDoubleEnd = new float*[m_pLTRHeader->m_nNumLetters];
    if (!m_pDoubleStart || !m_pDoubleMid || !m_pDoubleEnd) {
        return 0;
    }

    for (i = 0; i < m_pLTRHeader->m_nNumLetters; i++) {
        m_pDoubleStart[i] = new float[m_pLTRHeader->m_nNumLetters];
        m_pDoubleMid[i] = new float[m_pLTRHeader->m_nNumLetters];
        m_pDoubleEnd[i] = new float[m_pLTRHeader->m_nNumLetters];
        if (!m_pDoubleStart[i] || !m_pDoubleMid[i] || !m_pDoubleEnd[i]) {
            return 0;
        }
    }

    m_pTripleStart = new float**[m_pLTRHeader->m_nNumLetters];
    m_pTripleMid = new float**[m_pLTRHeader->m_nNumLetters];
    m_pTripleEnd = new float**[m_pLTRHeader->m_nNumLetters];
    if (!m_pTripleStart || !m_pTripleMid || !m_pTripleEnd) {
        return 0;
    }

    for (i = 0; i < m_pLTRHeader->m_nNumLetters; i++) {
        m_pTripleStart[i] = new float*[m_pLTRHeader->m_nNumLetters];
        m_pTripleMid[i] = new float*[m_pLTRHeader->m_nNumLetters];
        m_pTripleEnd[i] = new float*[m_pLTRHeader->m_nNumLetters];
        if (!m_pTripleStart[i] || !m_pTripleMid[i] || !m_pTripleEnd[i]) {
            return 0;
        }
        for (j = 0; j < m_pLTRHeader->m_nNumLetters; j++) {
            m_pTripleStart[i][j] = new float[m_pLTRHeader->m_nNumLetters];
            m_pTripleMid[i][j] = new float[m_pLTRHeader->m_nNumLetters];
            m_pTripleEnd[i][j] = new float[m_pLTRHeader->m_nNumLetters];
            if (!m_pTripleStart[i][j] || !m_pTripleMid[i][j] || !m_pTripleEnd[i][j]) {
                return 0;
            }
        }
    }

    pData = (uint8_t*)m_pData + 9;
    m_pLTRData = pData;
    nOffset = 0;

    memcpy(m_pSingleStart, pData + nOffset, m_pLTRHeader->m_nNumLetters * sizeof(float));
    nOffset += m_pLTRHeader->m_nNumLetters * sizeof(float);
    memcpy(m_pSingleMid, pData + nOffset, m_pLTRHeader->m_nNumLetters * sizeof(float));
    nOffset += m_pLTRHeader->m_nNumLetters * sizeof(float);
    memcpy(m_pSingleEnd, pData + nOffset, m_pLTRHeader->m_nNumLetters * sizeof(float));
    nOffset += m_pLTRHeader->m_nNumLetters * sizeof(float);

    for (i = 0; i < m_pLTRHeader->m_nNumLetters; i++) {
        memcpy(m_pDoubleStart[i], pData + nOffset, m_pLTRHeader->m_nNumLetters * sizeof(float));
        nOffset += m_pLTRHeader->m_nNumLetters * sizeof(float);
        memcpy(m_pDoubleMid[i], pData + nOffset, m_pLTRHeader->m_nNumLetters * sizeof(float));
        nOffset += m_pLTRHeader->m_nNumLetters * sizeof(float);
        memcpy(m_pDoubleEnd[i], pData + nOffset, m_pLTRHeader->m_nNumLetters * sizeof(float));
        nOffset += m_pLTRHeader->m_nNumLetters * sizeof(float);
    }

    for (i = 0; i < m_pLTRHeader->m_nNumLetters; i++) {
        for (j = 0; j < m_pLTRHeader->m_nNumLetters; j++) {
            memcpy(m_pTripleStart[i][j], pData + nOffset, m_pLTRHeader->m_nNumLetters * sizeof(float));
            nOffset += m_pLTRHeader->m_nNumLetters * sizeof(float);
            memcpy(m_pTripleMid[i][j], pData + nOffset, m_pLTRHeader->m_nNumLetters * sizeof(float));
            nOffset += m_pLTRHeader->m_nNumLetters * sizeof(float);
            memcpy(m_pTripleEnd[i][j], pData + nOffset, m_pLTRHeader->m_nNumLetters * sizeof(float));
            nOffset += m_pLTRHeader->m_nNumLetters * sizeof(float);
        }
    }

    if (nOffset > m_nLTRDataSize) {
        return 0;
    }

    m_bLoaded = 1;
    return 1;
}
