// Function: je_res_00663510
// Address:  0x00663510 (201 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:14:37.149Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00663510
/*
 * Notes:
 * Member function CGffChunkReader::ReadChunk(void* pFile, int* pOutType, int* pOutSize) in the resource/file stream parsing subsystem (0x00663510, 201 bytes, __thiscall, 0-byte local frame).
 * 
 * Role and Algorithm:
 * Reads a 4-byte chunk header (two 16-bit little-endian fields: chunk type and payload size) and its variable-length payload into this->m_szChunkBuffer (offset 0x278, capacity 0x4650 = 18,000 bytes) via the embedded CExoFileStream m_Stream at offset 0x08.
 * 1. Zero-initializes *pOutType and *pOutSize, then reads two 2-byte elements via m_Stream.Read(aHeader, 2, 2, pFile) (0x00665340) and verifies 4 bytes were read and m_Stream.HasError(pFile) (0x00664f60) returns 0; otherwise returns 0.
 * 2. Decodes *pOutType = (pBytes[1] << 8) | pBytes[0] and *pOutSize = (pBytes[3] << 8) | pBytes[2].
 * 3. If nSize < 0 or nSize >= 0x4650, marks *pOutType = -1 and returns 1.
 * 4. Otherwise, null-terminates m_szChunkBuffer[nSize] = 0, and if *pOutSize != 0 reads *pOutSize bytes via m_Stream.Read(m_szChunkBuffer, 1, nReadSize, pFile), returning 0 on short read or 1 on success.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 reuses the dead pOutType argument slot [esp+0x18] for aHeader[2]. Structuring the range check as if (nSize < 0) { *pOutType = -1; } else if (nSize >= 0x4650) { *pOutType = -1; } else { ... } followed by a shared return 1 causes MSVC to tail-duplicate the -1 return epilogue inline right after jge and jump the >= 0x4650 branch back to it.
 */

class CExoFileStream {
public:
    int Read(void* pDest, int nElemSize, int nCount, void* pFile);
    int HasError(void* pFile);
};

class CGffChunkReader {
public:
    unsigned char m_pad00[0x8];
    CExoFileStream m_Stream;
    unsigned char m_pad09[0x26f];
    char m_szChunkBuffer[0x4650];

    int ReadChunk(void* pFile, int* pOutType, int* pOutSize);
};

int CGffChunkReader::ReadChunk(void* pFile, int* pOutType, int* pOutSize) {
    unsigned short aHeader[2];
    *pOutType = 0;
    *pOutSize = 0;

    if (m_Stream.Read(aHeader, 2, 2, pFile) == 4 && m_Stream.HasError(pFile) == 0) {
        unsigned char* pBytes = (unsigned char*)aHeader;
        *pOutType = (pBytes[1] << 8) | pBytes[0];
        int nSize = (pBytes[3] << 8) | pBytes[2];
        *pOutSize = nSize;

        if (nSize < 0) {
            *pOutType = -1;
        } else if (nSize >= 0x4650) {
            *pOutType = -1;
        } else {
            m_szChunkBuffer[nSize] = 0;
            int nReadSize = *pOutSize;
            if (nReadSize != 0 && m_Stream.Read(m_szChunkBuffer, 1, nReadSize, pFile) != nReadSize) {
                return 0;
            }
        }
        return 1;
    }

    return 0;
}
