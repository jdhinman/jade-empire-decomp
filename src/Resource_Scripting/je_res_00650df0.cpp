// Function: je_res_00650df0
// Address:  0x00650df0 (498 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:55:46.621Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00650df0
/*
 * Notes:
 * CResGFF::ReadFromFile loads a BioWare Aurora Engine GFF (Generic File Format) binary file from disk into a temporary buffer, validates its 4-byte version tag, fixes up the six GFF section base pointers, initializes the object for writing, and frees the temporary read buffer.
 * 
 * Parameters and key fields:
 * - szFileName ([esp+0x04]): null-terminated path to the GFF file (e.g., scratch savegame file).
 * - this+0x40 (m_pFileHeader): pointer to the 0x38-byte CResGFFFileHeader (must be NULL on entry, otherwise logs an error and returns 4).
 * - this+0x44 (m_pStructs), +0x4c (m_pFields), +0x54 (m_pLabels), +0x5c (m_pFieldData), +0x64 (m_pFieldIndices), +0x70 (m_pListIndices): resolved section pointers computed as pBuf + offset when each section's count is non-zero.
 * - this+0x98 (m_bLoaded): set to 1 prior to calling InitializeForWriting (0x6506b0).
 * - Returns 0 on success, 1 on open/ftell failure, 2 on fread failure, or 4 on pre-existing header / invalid GFF version.
 * 
 * Algorithm and side effects:
 * 1. Guards against m_pFileHeader != NULL (returns 4).
 * 2. Opens szFileName with fopen(szFileName, "rb") and seeks to SEEK_END to query file size via ftell; if ftell returns -1, logs an error, closes the handle, retries fopen("r+b") (noting the original engine bug where the returned FILE* is not reassigned to pFile), and re-checks ftell.
 * 3. Allocates a byte buffer via operator new[], seeks to SEEK_SET, reads the full file via fread, and closes the file.
 * 4. Packs the 4-byte global version string g_szGFFVersion into a little-endian uint32 and compares against m_pFileHeader->m_nFileVersion; on mismatch, clears m_pFileHeader, asserts in .\resgff.cpp line 0x46a, frees the buffer, and returns 4.
 * 5. Resolves all six GFF section pointers, sets m_bLoaded = 1, calls InitializeForWriting(), frees pBuf, and returns 0.
 * 
 * Compiler codegen notes:
 * Packing g_szGFFVersion[3..0] via nested 8-bit shifts reproduces MSVC 7.1's exact movzx/ch/cl/shl/or sequence with zero stack frame and 174/174 exact instructions.
 */

#include <stdio.h>

struct CExoDebug {
    void LogAssert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

struct CResGFFFileHeader {
    unsigned int m_nFileType;           // +0x00
    unsigned int m_nFileVersion;        // +0x04
    unsigned int m_nStructOffset;       // +0x08
    unsigned int m_nStructCount;        // +0x0c
    unsigned int m_nFieldOffset;        // +0x10
    unsigned int m_nFieldCount;         // +0x14
    unsigned int m_nLabelOffset;        // +0x18
    unsigned int m_nLabelCount;         // +0x1c
    unsigned int m_nFieldDataOffset;    // +0x20
    unsigned int m_nFieldDataCount;     // +0x24
    unsigned int m_nFieldIndicesOffset; // +0x28
    unsigned int m_nFieldIndicesCount;  // +0x2c
    unsigned int m_nListIndicesOffset;  // +0x30
    unsigned int m_nListIndicesCount;   // +0x34
};

extern CExoBase* g_pExoBase;
extern const unsigned char* g_szGFFVersion;
extern int g_nScratchFileError;

extern "C" {
    void __cdecl LogScratchError(const char* szFmt, ...);
}

struct CResGFF {
    unsigned char m_pad00[0x40];
    CResGFFFileHeader* m_pFileHeader;   // +0x40
    unsigned char* m_pStructs;          // +0x44
    unsigned char m_pad48[0x4];
    unsigned char* m_pFields;           // +0x4c
    unsigned char m_pad50[0x4];
    unsigned char* m_pLabels;           // +0x54
    unsigned char m_pad58[0x4];
    unsigned char* m_pFieldData;        // +0x5c
    unsigned char m_pad60[0x4];
    unsigned char* m_pFieldIndices;     // +0x64
    unsigned char m_pad68[0x8];
    unsigned char* m_pListIndices;      // +0x70
    unsigned char m_pad74[0x24];
    int m_bLoaded;                      // +0x98

    void InitializeForWriting();
    int ReadFromFile(const char* szFileName);
};

int CResGFF::ReadFromFile(const char* szFileName) {
    if (m_pFileHeader != 0) {
        LogScratchError("Scratch (%s) file header is bad\n", szFileName);
        return 4;
    }

    FILE* pFile = fopen(szFileName, "rb");
    if (pFile == 0) {
        LogScratchError("Scratch (%s) file is not opened(%i)\n", szFileName, g_nScratchFileError);
        return 1;
    }

    fseek(pFile, 0, SEEK_END);
    int nSize = ftell(pFile);
    if (nSize == -1) {
        LogScratchError("Scratch Save.sav file size is -1(%i)\n", g_nScratchFileError);
        fclose(pFile);
        fopen(szFileName, "r+b");
        fseek(pFile, 0, SEEK_END);
        nSize = ftell(pFile);
        if (nSize == -1) {
            LogScratchError("Scratch Save.sav file size is -1(%i) - 2\n", g_nScratchFileError);
            return 1;
        }
    }

    unsigned char* pBuf = new unsigned char[nSize];
    fseek(pFile, 0, SEEK_SET);
    if (fread(pBuf, nSize, 1, pFile) != 1) {
        delete[] pBuf;
        fclose(pFile);
        return 2;
    }

    fclose(pFile);
    m_pFileHeader = (CResGFFFileHeader*)pBuf;

    unsigned int nExpectedVersion =
        ((((((unsigned int)g_szGFFVersion[3] << 8) | g_szGFFVersion[2]) << 8) | g_szGFFVersion[1]) << 8) | g_szGFFVersion[0];
    if (m_pFileHeader->m_nFileVersion != nExpectedVersion) {
        m_pFileHeader = 0;
        g_pExoBase->m_pDebug->LogAssert(0x46a, ".\\resgff.cpp", "CResGFF::GetFileData() GFF is invalid version");
        delete[] pBuf;
        return 4;
    }

    if (m_pFileHeader->m_nStructCount != 0) {
        m_pStructs = pBuf + m_pFileHeader->m_nStructOffset;
    }
    if (m_pFileHeader->m_nFieldCount != 0) {
        m_pFields = pBuf + m_pFileHeader->m_nFieldOffset;
    }
    if (m_pFileHeader->m_nLabelCount != 0) {
        m_pLabels = pBuf + m_pFileHeader->m_nLabelOffset;
    }
    if (m_pFileHeader->m_nFieldDataCount != 0) {
        m_pFieldData = pBuf + m_pFileHeader->m_nFieldDataOffset;
    }
    if (m_pFileHeader->m_nFieldIndicesCount != 0) {
        m_pFieldIndices = pBuf + m_pFileHeader->m_nFieldIndicesOffset;
    }
    if (m_pFileHeader->m_nListIndicesCount != 0) {
        m_pListIndices = pBuf + m_pFileHeader->m_nListIndicesOffset;
    }

    m_bLoaded = 1;
    InitializeForWriting();
    delete[] pBuf;
    return 0;
}
