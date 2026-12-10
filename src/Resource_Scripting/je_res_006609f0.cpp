// Function: je_res_006609f0
// Address:  0x006609f0 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:11:40.807Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006609f0
/*
 * Notes:
 * Subsystem: Resource & Scripting / BIF/ERF Resource Archive Stream Reader (Resource_Scripting.cpp).
 * Role: CResFileArchive::ReadResource(unsigned long nResId, void* pBuffer, unsigned long nMaxSize, int nUnused) locates an entry inside an open Aurora resource archive using the low 14 bits of nResId, seeks the underlying file stream to its byte offset, and reads up to nMaxSize bytes into pBuffer.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CResFileArchive*.
 *   - +0x18: CExoFileStream* m_pStream (Seek(__int64, int) at 0x65ba20, Read(void*, unsigned long, unsigned long) at 0x65b750).
 *   - +0x20: int m_bIsOpen (guard flag; returns 0 if closed).
 *   - +0x28: CResFileHeader* m_pHeader (+0x08 holds unsigned long m_nEntryCount).
 *   - +0x2c: CResFileEntry* m_pEntries (16-byte entry array: +0x04 int m_nOffset, +0x08 unsigned long m_nSize).
 * - nResId: packed resource ID whose low 14 bits (nResId & 0x3fff) index into m_pEntries.
 * - pBuffer: destination buffer (returns 0 if NULL).
 * - nMaxSize: maximum byte count to read; nUnused: 4th stack argument cleaned via ret 0x10.
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0 immediately if m_bIsOpen == 0, pBuffer == NULL, or (nResId & 0x3fff) >= m_pHeader->m_nEntryCount.
 * 2. Seeks m_pStream to sign-extended 64-bit offset `(__int64)m_pEntries[nIndex].m_nOffset` from SEEK_SET (0).
 * 3. Reads min(m_pEntries[nIndex].m_nSize, nMaxSize) bytes in 1 chunk via m_pStream->Read(pBuffer, nBytes, 1) and returns its read count.
 * 
 * Edge Cases & Modding Notes:
 * - Clamps reads to nMaxSize to prevent buffer overflow when loading truncated or custom-patched archive entries; note the signed 32-bit offset (`cdq`) caps archive entry offsets at 2 GB.
 * - Compiler codegen: explicit `if (nEntrySize > nMaxSize) return Read(..., nMaxSize, 1); return Read(..., nEntrySize, 1);` produces MSVC 7.1's exact hoisted `push 1` and dual epilogue across all 49 instructions verbatim.
 */

class CExoFileStream {
public:
    void Seek(__int64 nOffset, int nOrigin);
    unsigned long Read(void* pBuffer, unsigned long nSize, unsigned long nCount);
};

struct CResFileHeader {
    unsigned char m_pad00[0x08];
    unsigned long m_nEntryCount;
};

struct CResFileEntry {
    unsigned long m_nResId;
    int m_nOffset;
    unsigned long m_nSize;
    unsigned long m_nFlags;
};

class CResFileArchive {
public:
    unsigned char m_pad00[0x18];
    CExoFileStream* m_pStream;
    unsigned char m_pad1c[0x04];
    int m_bIsOpen;
    unsigned char m_pad24[0x04];
    CResFileHeader* m_pHeader;
    CResFileEntry* m_pEntries;

    unsigned long ReadResource(unsigned long nResId, void* pBuffer, unsigned long nMaxSize, int nUnused);
};

unsigned long CResFileArchive::ReadResource(unsigned long nResId, void* pBuffer, unsigned long nMaxSize, int nUnused) {
    if (m_bIsOpen == 0 || pBuffer == 0) {
        return 0;
    }

    unsigned long nIndex = nResId & 0x3fff;
    if (nIndex >= m_pHeader->m_nEntryCount) {
        return 0;
    }

    m_pStream->Seek((__int64)m_pEntries[nIndex].m_nOffset, 0);
    unsigned long nEntrySize = m_pEntries[nIndex].m_nSize;
    if (nEntrySize > nMaxSize) {
        return m_pStream->Read(pBuffer, nMaxSize, 1);
    }
    return m_pStream->Read(pBuffer, nEntrySize, 1);
}
