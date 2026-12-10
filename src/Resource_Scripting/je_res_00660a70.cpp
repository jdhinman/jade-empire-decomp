// Function: je_res_00660a70
// Address:  0x00660a70 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:59:23.349Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660a70
/*
 * Notes:
 * CBifFile::ReadResourceData seeks to and reads a resource payload from an open Aurora BIF archive into a caller-supplied buffer, clamped to nMaxSize bytes. Parameters: implicit this pointer in ecx, packed resource ID nResId, destination pointer pBuffer, buffer limit nMaxSize, and unused flag nReserved (__thiscall, ret 0x10). It returns immediately if m_bIsOpen (+0x20) is zero or pBuffer is NULL. It extracts the 14-bit table index (nResId & 0x3fff) and verifies it is strictly less than m_pHeader (+0x28)->m_nNumResources (+0x8). On a valid index, it sign-extends m_pEntries[nIndex].m_nOffset (+0x4 in 16-byte stride entry) to 64 bits and seeks m_pFile (+0x18) from origin 0 (0x65ba20), then reads min(m_nFileSize, nMaxSize) bytes via m_pFile->Read (0x5a3290).
 */

struct CExoFileHandle {
    void Seek(__int64 nOffset, int nOrigin);
    void Read(void* pDst, unsigned int nSize, int nCount);
};

struct CBifHeader {
    unsigned int m_pad00[2];
    unsigned int m_nNumResources;
};

struct CBifResourceEntry {
    unsigned int m_nResId;
    int m_nOffset;
    unsigned int m_nFileSize;
    unsigned int m_nResType;
};

struct CBifFile {
    unsigned int m_pad00[6];
    CExoFileHandle* m_pFile;
    unsigned int m_pad1C;
    int m_bIsOpen;
    unsigned int m_pad24;
    CBifHeader* m_pHeader;
    CBifResourceEntry* m_pEntries;

    void ReadResourceData(unsigned int nResId, void* pBuffer, unsigned int nMaxSize, int nReserved);
};

void CBifFile::ReadResourceData(unsigned int nResId, void* pBuffer, unsigned int nMaxSize, int nReserved) {
    if (m_bIsOpen == 0 || pBuffer == 0) {
        return;
    }
    unsigned int nIndex = nResId & 0x3fff;
    if (nIndex >= m_pHeader->m_nNumResources) {
        return;
    }
    m_pFile->Seek(m_pEntries[nIndex].m_nOffset, 0);
    unsigned int nEntrySize = m_pEntries[nIndex].m_nFileSize;
    if (nEntrySize > nMaxSize) {
        m_pFile->Read(pBuffer, nMaxSize, 1);
    } else {
        m_pFile->Read(pBuffer, nEntrySize, 1);
    }
}
