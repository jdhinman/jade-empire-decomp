// Function: je_game_004758c0
// Address:  0x004758c0 (906 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:03:06.579Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004758c0
/*
 * Notes:
 * CLipSyncData::ParseText parses an ASCII lip-sync facial animation stream (pBuffer..pEnd) into quantized byte viseme/expression tracks (m_pPackedData, +0x10) and floating-point head/eye pose tracks (m_pFloatData, +0x14). Struct header fields are m_fDuration (+0x00), m_nSampleRate (+0x04), m_nStartFrame (+0x08), and m_nEndFrame (+0x0C).
 * 
 * Algorithm:
 * 1. If pBuffer is NULL, returns 1 immediately via the fast exit path.
 * 2. Advances through header lines using GetNextLine(pCursor, pEnd, &nLineLen), scanning m_fDuration ("%f"), two unused header integers ("%d"), and "%d %d %d" for (m_nSampleRate, m_nStartFrame, m_nEndFrame).
 * 3. Computes nNumFrames = m_nEndFrame - m_nStartFrame and allocates m_pPackedData = new uint8_t[nNumFrames * 9] and m_pFloatData = new float[nNumFrames * 7].
 * 4. For each frame, reads 1 integer frame index plus 15 phoneme weights (aWeights) and 11 auxiliary floats (aExtra) via 27-argument sscanf.
 * 5. Calls FindTopThreeWeights(aWeights, aTopIndices) and packs 9 bytes per frame: 3 pairs of (uint8_t)(((float)idx + 6.0f) * 10.625f) and (uint8_t)(aWeights[idx] * 255.0f), followed by aExtra[0]*255, aExtra[1]*255, and ((aExtra[2] + aExtra[3]) * 0.5f) * 255.
 * 6. Copies 7 floats per frame into m_pFloatData in order aExtra[6, 4, 5, 7, 9, 8, 10] and returns 1.
 * 
 * Codegen: Declaring nFrameIdx, nDummy2, nDummy1, aWeights, aExtra, and aTopIndices before if (pBuffer) reproduces the exact 0x8C-byte stack layout and dual return epilogue.
 */

#include "je_common.h"

extern "C" {
    int sscanf(const char* buf, const char* fmt, ...);
}

struct CLipSyncData {
    float m_fDuration;       // +0x00
    int m_nSampleRate;       // +0x04
    int m_nStartFrame;       // +0x08
    int m_nEndFrame;         // +0x0C
    uint8_t* m_pPackedData;  // +0x10
    float* m_pFloatData;     // +0x14

    char* GetNextLine(char* pCursor, char* pEnd, int* pLineLen);
    void FindTopThreeWeights(float* pWeights, uint8_t* pOutIndices);
    int ParseText(char* pBuffer, char* pEnd);
};

int CLipSyncData::ParseText(char* pBuffer, char* pEnd) {
    int nLineLen = 0;
    int nFrameIdx;
    int nDummy2;
    int nDummy1;
    float aWeights[15];
    float aExtra[11];
    uint8_t aTopIndices[3];

    if (pBuffer) {
        char* pLine = GetNextLine(pBuffer, pEnd, &nLineLen);
        pLine = GetNextLine(pLine + nLineLen, pEnd, &nLineLen);
        sscanf(pLine, "%f", &m_fDuration);

        pLine = GetNextLine(pLine + nLineLen, pEnd, &nLineLen);
        pLine = GetNextLine(pLine + nLineLen, pEnd, &nLineLen);
        sscanf(pLine, "%d", &nDummy1);

        pLine = GetNextLine(pLine + nLineLen, pEnd, &nLineLen);
        pLine = GetNextLine(pLine + nLineLen, pEnd, &nLineLen);
        sscanf(pLine, "%d", &nDummy2);

        pLine = GetNextLine(pLine + nLineLen, pEnd, &nLineLen);
        pLine = GetNextLine(pLine + nLineLen, pEnd, &nLineLen);
        sscanf(pLine, "%d %d %d", &m_nSampleRate, &m_nStartFrame, &m_nEndFrame);

        int nNumFrames = m_nEndFrame - m_nStartFrame;
        m_pPackedData = new uint8_t[nNumFrames * 9];
        m_pFloatData = new float[nNumFrames * 7];

        int nByteIdx = 0;
        int nFloatIdx = 0;
        for (int i = 0; i < nNumFrames; i++) {
            pLine = GetNextLine(pLine + nLineLen, pEnd, &nLineLen);
            sscanf(pLine,
                "%d %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f",
                &nFrameIdx,
                &aWeights[0], &aWeights[1], &aWeights[2], &aWeights[3], &aWeights[4],
                &aWeights[5], &aWeights[6], &aWeights[7], &aWeights[8], &aWeights[9],
                &aWeights[10], &aWeights[11], &aWeights[12], &aWeights[13], &aWeights[14],
                &aExtra[0], &aExtra[1], &aExtra[2], &aExtra[3], &aExtra[4], &aExtra[5],
                &aExtra[6], &aExtra[7], &aExtra[8], &aExtra[9], &aExtra[10]);

            FindTopThreeWeights(aWeights, aTopIndices);
            for (int j = 0; j < 3; j++) {
                int nIdx = aTopIndices[j];
                m_pPackedData[nByteIdx] = (uint8_t)(((float)nIdx + 6.0f) * 10.625f);
                m_pPackedData[nByteIdx + 1] = (uint8_t)(aWeights[nIdx] * 255.0f);
                nByteIdx += 2;
            }
            m_pPackedData[nByteIdx++] = (uint8_t)(aExtra[0] * 255.0f);
            m_pPackedData[nByteIdx++] = (uint8_t)(aExtra[1] * 255.0f);
            m_pPackedData[nByteIdx++] = (uint8_t)(((aExtra[2] + aExtra[3]) * 0.5f) * 255.0f);

            m_pFloatData[nFloatIdx++] = aExtra[6];
            m_pFloatData[nFloatIdx++] = aExtra[4];
            m_pFloatData[nFloatIdx++] = aExtra[5];
            m_pFloatData[nFloatIdx++] = aExtra[7];
            m_pFloatData[nFloatIdx++] = aExtra[9];
            m_pFloatData[nFloatIdx++] = aExtra[8];
            m_pFloatData[nFloatIdx++] = aExtra[10];
        }
    }

    return 1;
}
