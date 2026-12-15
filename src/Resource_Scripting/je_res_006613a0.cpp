// Function: je_res_006613a0
// Address:  0x006613a0 (349 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:01:23.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006613a0
/*
 * Notes:
 * Loads a resource archive file image completely into memory for CExoResFile::LoadFile in the BioWare ExoBase resource subsystem (exoresfile.cpp).
 * 
 * Parameters & Key Offsets:
 * - Implicit this (CExoResFile* in ECX):
 *   - +0x04: CExoString m_sFileName (12-byte path string)
 *   - +0x14: unsigned int m_nImageSize (loaded byte size)
 *   - +0x18: CExoFile* m_pFile (0x1c-byte file wrapper; Win32 handle m_hFile at +0x04)
 *   - +0x20: int m_bLoaded (non-zero if already loaded)
 *   - +0x30: unsigned char* m_pImageData (heap-allocated file contents)
 * 
 * Algorithm & Side Effects:
 * 1. Returns 1 immediately if m_bLoaded is already non-zero.
 * 2. Allocates a CExoFile via operator new with (m_sFileName, 0xbba, g_nDefaultOpenFlags, 1, 0). Returns 0 on allocation failure, or deletes m_pFile and returns 0 if m_pFile->m_hFile == -1.
 * 3. Queries nFileSize = m_pFile->GetSize() and allocates m_pImageData = new unsigned char[nFileSize]. On failure, logs "Could not allocate space for resource image." via g_pExoBase->m_pDebug->LogError (line 0xf94), deletes m_pFile, and returns 0.
 * 4. Calls m_pFile->Read(m_pImageData, nFileSize, 1); if fewer than nFileSize bytes are read, logs "Entire resource image not loaded." (line 0xf9e), deletes m_pFile, and returns 0.
 * 5. Stores m_nImageSize and sets m_bLoaded = 1, deletes and nulls m_pFile, and returns 1.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) protects the CExoFile new-expression with SEH state 0, tail-merges the two error-logging paths, and threads the m_hFile == -1 branch directly into the non-virtual ~CExoFile() + operator delete sequence.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nUnk;
};

struct CExoFile {
    unsigned int m_nUnk00;
    int m_hFile;
    unsigned char m_pad08[0x14];

    CExoFile(CExoString& sFileName, unsigned short nResType, unsigned int nFlags, int bArg3, int bArg4);
    ~CExoFile();
    unsigned int GetSize();
    unsigned int Read(void* pBuffer, unsigned int nSize, unsigned int nCount);
};

struct CExoDebug {
    void LogError(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;
extern unsigned int g_nDefaultOpenFlags;

class CExoResFile {
public:
    unsigned int m_nUnk00;
    CExoString m_sFileName;
    unsigned int m_nUnk10;
    unsigned int m_nImageSize;
    CExoFile* m_pFile;
    unsigned int m_nUnk1c;
    int m_bLoaded;
    unsigned char m_pad24[0x0c];
    unsigned char* m_pImageData;

    int LoadFile();
};

int CExoResFile::LoadFile() {
    if (m_bLoaded) {
        return 1;
    }

    m_pFile = new CExoFile(m_sFileName, 0xbba, g_nDefaultOpenFlags, 1, 0);
    if (m_pFile == 0) {
        return 0;
    }

    if (m_pFile->m_hFile == -1) {
        delete m_pFile;
        m_pFile = 0;
        return 0;
    }

    unsigned int nFileSize = m_pFile->GetSize();
    m_pImageData = new unsigned char[nFileSize];
    if (m_pImageData == 0) {
        g_pExoBase->m_pDebug->LogError(0xf94, ".\\exoresfile.cpp", "Could not allocate space for resource image.");
        delete m_pFile;
        m_pFile = 0;
        return 0;
    }

    if (m_pFile->Read(m_pImageData, nFileSize, 1) != nFileSize) {
        g_pExoBase->m_pDebug->LogError(0xf9e, ".\\exoresfile.cpp", "Entire resource image not loaded.");
        delete m_pFile;
        m_pFile = 0;
        return 0;
    }

    m_nImageSize = nFileSize;
    m_bLoaded = 1;
    delete m_pFile;
    m_pFile = 0;
    return 1;
}
