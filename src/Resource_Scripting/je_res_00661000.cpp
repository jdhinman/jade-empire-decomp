// Function: je_res_00661000
// Address:  0x00661000 (206 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:36:29.549Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00661000
/*
 * Notes:
 * CExoEncapsulatedFile::ReadResource reads resource payload bytes from an open Aurora ERF/MOD/RIM encapsulated archive into a caller-supplied buffer. Key fields on CExoEncapsulatedFile are m_pFile (+0x18, backing CExoFile stream), m_bOpen (+0x20), m_pHeader (+0x34, with m_nEntryCount at +0x10), and m_pEntries (+0x38, array of 8-byte {int m_nOffset, unsigned int m_nSize} resource table entries).
 * 
 * It returns 0 immediately if the file is not open, pBuffer is null, or the masked resource index (nResId & 0x3fff) is at least m_pHeader->m_nEntryCount. Otherwise, it sign-extends the entry's 32-bit offset to __int64 and calls m_pFile->Seek(offset, 0). If the resource's stored byte size exceeds the caller's buffer capacity nSize, it reads nSize bytes (1 element of nSize) and logs a truncated-read failure to g_pExoBase->m_pDebug (exoresfile.cpp line 0xd51) if the actual read count differs from nSize. Otherwise, it reads the full entry size and logs a full-read failure (exoresfile.cpp line 0xd5a) if the returned count mismatches m_pEntries[nIndex].m_nSize. It returns the byte count reported by CExoFile::Read. Using a single return nRead after the if/else causes MSVC 7.1 to hoist push 1 above the size branch and tail-duplicate the epilogue after the first error log.
 */

struct SResFileEntry {
    int m_nOffset;
    unsigned int m_nSize;
};

struct SEncapsulatedHeader {
    unsigned char m_pad00[0x10];
    unsigned int m_nEntryCount;
};

class CExoFile {
public:
    void Seek(__int64 nOffset, int nOrigin);
    unsigned int Read(void* pBuffer, unsigned int nSize, unsigned int nCount);
};

class CExoDebug {
public:
    void LogError(int nLine, const char* pFile, const char* pMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoEncapsulatedFile {
public:
    unsigned char m_pad00[0x18];
    CExoFile* m_pFile;
    unsigned char m_pad1c[0x4];
    int m_bOpen;
    unsigned char m_pad24[0x10];
    SEncapsulatedHeader* m_pHeader;
    SResFileEntry* m_pEntries;

    unsigned int ReadResource(unsigned int nResId, void* pBuffer, unsigned int nSize, unsigned int nUnused);
};

unsigned int CExoEncapsulatedFile::ReadResource(unsigned int nResId, void* pBuffer, unsigned int nSize, unsigned int nUnused) {
    if (!m_bOpen || !pBuffer) {
        return 0;
    }

    unsigned int nIndex = nResId & 0x3fff;
    if (nIndex >= m_pHeader->m_nEntryCount) {
        return 0;
    }

    m_pFile->Seek((__int64)m_pEntries[nIndex].m_nOffset, 0);

    unsigned int nRead;
    if (m_pEntries[nIndex].m_nSize > nSize) {
        nRead = m_pFile->Read(pBuffer, nSize, 1);
        if (nRead != nSize) {
            g_pExoBase->m_pDebug->LogError(0xd51, ".\\exoresfile.cpp", "CExoEncapsulatedFile::ReadResource(): Failed to fill buffer with truncated resource data.");
        }
    } else {
        nRead = m_pFile->Read(pBuffer, m_pEntries[nIndex].m_nSize, 1);
        if (nRead != m_pEntries[nIndex].m_nSize) {
            g_pExoBase->m_pDebug->LogError(0xd5a, ".\\exoresfile.cpp", "CExoEncapsulatedFile::ReadResource(): Failed to read in entire resource data.");
        }
    }
    return nRead;
}
