// Function: je_res_006610d0
// Address:  0x006610d0 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:25:23.080Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006610d0
/*
 * Notes:
 * Role & Subsystem:
 * CResBifFile::ReadFixedResource reads a resource payload directly from an open disk-backed BIF archive file in the BioWare Aurora Engine resource manager (Resource_Scripting). It validates archive open state and resource index bounds, seeks to the entry's file offset, and reads up to nMaxSize bytes into the caller's destination buffer.
 * 
 * Parameters & Key Struct Layout:
 * - this (CResBifFile*, ecx): BIF archive reader storing CExoFile* m_pFile (+0x18), int m_bOpened (+0x20), SBifFileHeader* m_pHeader (+0x34, with m_nNumResources at +0x10), and SBifVarEntry* m_pEntries (+0x38, 8-byte stride: int m_nOffset, unsigned long m_nSize).
 * - nResId (unsigned long): Packed resource ID whose low 14 bits (nResId & 0x3fff) index m_pEntries.
 * - pDest (void*): Destination output buffer; null triggers early return.
 * - nMaxSize (unsigned long): Maximum byte count to read.
 * - nUnused (unsigned long): Unused fourth stack parameter (ret 0x10).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_bOpened == 0, pDest == 0, or (nResId & 0x3fff) >= m_pHeader->m_nNumResources.
 * 2. Sign-extends m_pEntries[nIndex].m_nOffset to 64-bit via cdq and calls m_pFile->Seek(offset, 0).
 * 3. Reads m_pEntries[nIndex].m_nSize; if greater than nMaxSize calls m_pFile->Read(pDest, nMaxSize, 1), otherwise calls m_pFile->Read(pDest, nSize, 1).
 * 
 * Compiler Codegen Details:
 * Declaring void return eliminates early-return xor eax, eax blocks and lets MSVC 7.1 (/O2) hoist push 1 above the jbe branch while splitting only the final push/call/epilogue, matching all 43 instructions with stack_delta == 0.
 */

class CExoFile {
public:
    void Seek(__int64 nOffset, int nOrigin);
    void Read(void* pBuffer, unsigned long nSize, unsigned long nCount);
};

struct SBifFileHeader {
    int m_nPad0[4];
    unsigned long m_nNumResources;
};

struct SBifVarEntry {
    int m_nOffset;
    unsigned long m_nSize;
};

class CResBifFile {
public:
    int m_nPad0[6];
    CExoFile* m_pFile;
    int m_nPad1C;
    int m_bOpened;
    int m_nPad24[4];
    SBifFileHeader* m_pHeader;
    SBifVarEntry* m_pEntries;

    void ReadFixedResource(unsigned long nResId, void* pDest, unsigned long nMaxSize, unsigned long nUnused);
};

void CResBifFile::ReadFixedResource(unsigned long nResId, void* pDest, unsigned long nMaxSize, unsigned long nUnused) {
    if (m_bOpened == 0 || pDest == 0) {
        return;
    }
    unsigned long nIndex = nResId & 0x3fff;
    if (nIndex >= m_pHeader->m_nNumResources) {
        return;
    }
    m_pFile->Seek((__int64)m_pEntries[nIndex].m_nOffset, 0);
    unsigned long nSize = m_pEntries[nIndex].m_nSize;
    if (nSize > nMaxSize) {
        m_pFile->Read(pDest, nMaxSize, 1);
    } else {
        m_pFile->Read(pDest, nSize, 1);
    }
}
