// Function: je_res_00660850
// Address:  0x00660850 (403 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:53:24.905Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660850
/*
 * Notes:
 * CExoResFile::OpenFile (0x00660850, 403 B) in exoresfile.cpp (Resource_Scripting.cpp) opens a BioWare BIFF V1 resource archive, validates its 20-byte header signature and version, and loads the entire variable resource table into memory.
 * 
 * Parameters & Key Struct Offsets (CExoResFile):
 * - this (ECX -> ESI): CExoResFile* instance (vtable +0x04 OpenRawFile, +0x0c CloseFile).
 * - +0x14 (unsigned long m_nFileSize): total file length returned by CExoFile::GetSize (0x0065b6e0).
 * - +0x18 (CExoFile* m_pFile): underlying file handle (~CExoFile 0x0065b670, Read 0x0065b750, Seek 0x0065ba20).
 * - +0x1c (int m_nRefCount): decremented if OpenRawFile fails to populate m_pFile.
 * - +0x24 (int m_bOpened): guard flag set to 1 once opened.
 * - +0x28 (CBiffHeader* m_pHeader): 20-byte BIFF header (+0x00 'BIFF' 0x46464942, +0x04 'V1  ' 0x20203156, +0x08 m_nVarResCount, +0x10 m_nVarTableOffset).
 * - +0x2c (CBiffVarResEntry* m_pResEntries): array of m_nVarResCount 16-byte resource table entries.
 * 
 * Algorithm & Side Effects:
 * - Returns 1 immediately if already open (m_bOpened != 0).
 * - Calls OpenRawFile(); if m_pFile is NULL, decrements m_nRefCount and returns 0.
 * - Queries file size, allocates CBiffHeader (0x14 bytes), and reads 20 bytes; on short read asserts at exoresfile.cpp:0xa4a, frees header and m_pFile, and returns 0.
 * - Verifies 'BIFF' and 'V1  '; on mismatch cleans up header, calls CloseFile(), and returns 0.
 * - Allocates m_nVarResCount * 16 bytes for m_pResEntries (returning 0 via CloseFile() if count == 0 or OOM), seeks to (__int64)m_nVarTableOffset, and reads all entries. On short read asserts at exoresfile.cpp:0xa97, frees table/header/m_pFile, and returns 0.
 * - Sets m_bOpened = 1 and returns 1.
 * 
 * Compiler Codegen & Modding Notes:
 * - Using new CBiffHeader / new CBiffVarResEntry[count] with standard delete cleanup reproduces all 146 instructions, shared cleanup tail-merging, and 64-bit cdq Seek sign extension on first attempt.
 * - Modders inspecting BIFF V1 loading or adding custom archive versions can patch the 'BIFF'/'V1  ' magic checks or trace OOM/short-read failures here.
 */

class CDebugAssertLogger {
public:
    void ReportAssertion(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x8];
    CDebugAssertLogger* m_pLogger;
};

extern CExoBaseGlobals* g_pExoBaseGlobals;

class CExoFile {
public:
    ~CExoFile();
    unsigned long GetSize();
    unsigned long Read(void* pBuffer, unsigned long nSize, unsigned long nCount);
    int Seek(__int64 nOffset, int nOrigin);
};

struct CBiffHeader {
    unsigned long m_nSignature;
    unsigned long m_nVersion;
    unsigned long m_nVarResCount;
    unsigned long m_nFixedResCount;
    int m_nVarTableOffset;
};

struct CBiffVarResEntry {
    unsigned long m_nId;
    unsigned long m_nOffset;
    unsigned long m_nFileSize;
    unsigned long m_nResType;
};

class CExoResFile {
public:
    virtual void Pad00();
    virtual void OpenRawFile();
    virtual void Pad02();
    virtual void CloseFile();

    unsigned char m_pad04[0x10];
    unsigned long m_nFileSize;
    CExoFile* m_pFile;
    int m_nRefCount;
    unsigned char m_pad20[0x4];
    int m_bOpened;
    CBiffHeader* m_pHeader;
    CBiffVarResEntry* m_pResEntries;

    int OpenFile();
};

int CExoResFile::OpenFile() {
    if (m_bOpened != 0) {
        return 1;
    }

    OpenRawFile();

    if (m_pFile == 0) {
        m_nRefCount--;
        return 0;
    }

    m_nFileSize = m_pFile->GetSize();
    m_pHeader = new CBiffHeader;

    if (m_pFile->Read(m_pHeader, 0x14, 1) != 0x14) {
        g_pExoBaseGlobals->m_pLogger->ReportAssertion(0xa4a, ".\\exoresfile.cpp", "CExoResFile::OpenFile(): Failed to read BIFF header");
        m_nFileSize = 0;
        delete m_pHeader;
        m_pHeader = 0;
        if (m_pFile != 0) {
            delete m_pFile;
        }
        m_pFile = 0;
        return 0;
    }

    if (m_pHeader->m_nSignature != 0x46464942 || m_pHeader->m_nVersion != 0x20203156) {
        m_nFileSize = 0;
        delete m_pHeader;
        m_pHeader = 0;
        CloseFile();
        return 0;
    }

    m_pResEntries = 0;
    if (m_pHeader->m_nVarResCount != 0) {
        m_pResEntries = new CBiffVarResEntry[m_pHeader->m_nVarResCount];
    }

    if (m_pResEntries == 0) {
        m_nFileSize = 0;
        delete m_pHeader;
        m_pHeader = 0;
        CloseFile();
        return 0;
    }

    m_pFile->Seek((__int64)m_pHeader->m_nVarTableOffset, 0);
    if (m_pFile->Read(m_pResEntries, 0x10, m_pHeader->m_nVarResCount) != m_pHeader->m_nVarResCount * 0x10) {
        g_pExoBaseGlobals->m_pLogger->ReportAssertion(0xa97, ".\\exoresfile.cpp", "CExoResFile::OpenFile: Failed to read in entire resource table");
        delete[] m_pResEntries;
        m_pResEntries = 0;
        m_nFileSize = 0;
        delete m_pHeader;
        m_pHeader = 0;
        if (m_pFile != 0) {
            delete m_pFile;
        }
        m_pFile = 0;
        return 0;
    }

    m_bOpened = 1;
    return 1;
}
