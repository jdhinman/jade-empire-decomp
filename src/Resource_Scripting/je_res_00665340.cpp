// Function: je_res_00665340
// Address:  0x00665340 (373 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:46:50.203Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00665340
/*
 * Notes:
 * CPackFileSystem::ReadStream reads arbitrary byte spans across non-contiguous fixed-size sectors from a packed virtual stream in the Aurora resource/file-system layer.
 * 
 * Parameters: void* pDest (destination buffer), int nElemSize and int nCount (multiplied to compute nBytesToRead), and SPackStream* pStream.
 * 
 * Key SPackStream fields: m_pFile (offset +0x00, underlying FILE* handle), m_nTotalSize (+0x38), m_nLogicalPos (+0x3C), m_nPhysicalPos (+0x40, cached file offset to skip redundant fseek calls), m_nBlockCount (+0x4C), and m_bLargeBlock (+0x54, selects 512-byte sectors when non-zero or 64-byte sectors otherwise).
 * 
 * Algorithm: clamps nBytesToRead against m_nTotalSize - m_nLogicalPos, computes the starting sector index nBlockIdx = m_nLogicalPos / nBlockSize and intra-sector offset nOffsetInBlock = m_nLogicalPos % nBlockSize. When nBlockIdx < m_nBlockCount and nBytesToRead > 0, it splits the transfer into up to three stages: (1) an initial partial sector of up to nBlockSize - nOffsetInBlock bytes (calling GetBlockOffset(pStream, nBlockIdx) + nOffsetInBlock and seeking via fseek only if m_nPhysicalPos differs), (2) a loop of nFullBlocks full sectors via GetBlockOffset + fseek + fread of min(nBytesToRead - nBytesRead, nBlockSize) bytes, and (3) a trailing partial sector of nRemainder bytes if non-zero. Finally it advances m_nLogicalPos by nBytesRead and returns nBytesRead. Under MSVC 7.1 /O2, pStream->m_bLargeBlock ? 512 : 64 compiles to neg/sbb/and 0x1C0/add 0x40 and the three-stage read reproduces all 142 instructions including exact stack slots and loop alignment with zero stack delta.
 */

#include <stdio.h>

struct SPackStream {
    FILE* m_pFile;
    int m_nPad4[13];
    int m_nTotalSize;
    int m_nLogicalPos;
    int m_nPhysicalPos;
    int m_nPad44[2];
    int m_nBlockCount;
    int m_nPad50;
    int m_bLargeBlock;
};

class CPackFileSystem {
public:
    int GetBlockOffset(SPackStream* pStream, int nBlockIndex);
    int ReadStream(void* pDest, int nElemSize, int nCount, SPackStream* pStream);
};

int CPackFileSystem::ReadStream(void* pDest, int nElemSize, int nCount, SPackStream* pStream) {
    int nBytesToRead = nElemSize * nCount;
    int nBytesRead = 0;
    if (pStream->m_nLogicalPos + nBytesToRead > pStream->m_nTotalSize) {
        nBytesToRead = pStream->m_nTotalSize - pStream->m_nLogicalPos;
    }
    int nBlockSize = pStream->m_bLargeBlock ? 512 : 64;
    int nBlockIdx = pStream->m_nLogicalPos / nBlockSize;
    int nOffsetInBlock = pStream->m_nLogicalPos % nBlockSize;
    if (nBlockIdx < pStream->m_nBlockCount && nBytesToRead > 0) {
        int nFirstChunk = nBlockSize - nOffsetInBlock;
        int nFullBlocks = 0;
        int nRemainder = 0;
        if (nFirstChunk < nBytesToRead) {
            nFullBlocks = (nBytesToRead - nFirstChunk) / nBlockSize;
            nRemainder = (nBytesToRead - nFirstChunk) % nBlockSize;
        }
        int nSeekPos = GetBlockOffset(pStream, nBlockIdx) + nOffsetInBlock;
        if (pStream->m_nPhysicalPos != nSeekPos) {
            pStream->m_nPhysicalPos = nSeekPos;
            fseek(pStream->m_pFile, nSeekPos, 0);
        }
        if (nBytesToRead < nFirstChunk) {
            nFirstChunk = nBytesToRead;
        }
        nBytesRead = (int)fread(pDest, 1, nFirstChunk, pStream->m_pFile);
        pStream->m_nPhysicalPos += nBytesRead;
        for (int i = 0; i < nFullBlocks; ++i) {
            ++nBlockIdx;
            int nPos = GetBlockOffset(pStream, nBlockIdx);
            pStream->m_nPhysicalPos = nPos;
            fseek(pStream->m_pFile, nPos, 0);
            int nChunk = nBytesToRead - nBytesRead;
            if (nChunk >= nBlockSize) {
                nChunk = nBlockSize;
            }
            int nRead = (int)fread((char*)pDest + nBytesRead, 1, nChunk, pStream->m_pFile);
            pStream->m_nPhysicalPos += nRead;
            nBytesRead += nRead;
        }
        if (nRemainder > 0) {
            ++nBlockIdx;
            int nPos = GetBlockOffset(pStream, nBlockIdx);
            pStream->m_nPhysicalPos = nPos;
            fseek(pStream->m_pFile, nPos, 0);
            int nRead = (int)fread((char*)pDest + nBytesRead, 1, nRemainder, pStream->m_pFile);
            nBytesRead += nRead;
            pStream->m_nPhysicalPos += nRead;
        }
    }
    pStream->m_nLogicalPos += nBytesRead;
    return nBytesRead;
}
