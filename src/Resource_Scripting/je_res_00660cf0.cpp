// Function: je_res_00660cf0
// Address:  0x00660cf0 (780 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:49:42.410Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660cf0
/*
 * Notes:
 * Role & Subsystem:
 * CExoEncapsulatedFile::OpenFile (Resource_Scripting.cpp / `.\exoresfile.cpp`) opens and validates a BioWare Aurora Engine ERF/MOD archive (`"MOD "` / `"V1.0"`), reads its 160-byte header, skips/parses its localized description string table, and loads the 8-byte-per-entry resource offset/size table into memory.
 * 
 * Parameters & Key Struct Layout:
 * - __thiscall taking `this` (CExoEncapsulatedFile*) in ECX, returning 1 on success and 0 on failure.
 * - CExoEncapsulatedFile fields: virtual `OpenFileInternal()` (+0x04), virtual `CloseFile()` (+0x0c), `uint32_t m_nFileSize` (+0x14), `CExoFile* m_pFile` (+0x18), `int32_t m_nOpenCount` (+0x1c), `int32_t m_bIsOpen` (+0x24), `CEncapsulatedFileHeader* m_pHeader` (+0x34), `CEncapsulatedResourceEntry* m_pResourceList` (+0x38).
 * - CEncapsulatedFileHeader (0xa0 = 160 bytes): `m_nFileType` (+0x00, expects `0x20444f4d` = `"MOD "`), `m_nFileVersion` (+0x04, expects `0x302e3156` = `"V1.0"`), `m_nLanguageCount` (+0x08), `m_nLocalizedStringSize` (+0x0c), `m_nEntryCount` (+0x10), signed `m_nOffsetToLocalizedString` (+0x14), `m_nOffsetToKeyList` (+0x18), signed `m_nOffsetToResourceList` (+0x1c).
 * - CEncapsulatedResourceEntry (8 bytes): `uint32_t m_nOffset` (+0x00) and `uint32_t m_nSize` (+0x04).
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs local `CExoString sLocStr` (SEH state 0). If `m_bIsOpen` is already non-zero, returns 1 immediately.
 * 2. Calls virtual `OpenFileInternal()`; if `m_pFile == NULL`, decrements `m_nOpenCount` and returns 0.
 * 3. Queries `m_nFileSize = m_pFile->GetSize()`, allocates `m_pHeader` (0xa0 bytes), and reads 160 bytes. On short read logs error line 0xc53, frees `m_pHeader` and `m_pFile`, and returns 0.
 * 4. Validates `"MOD "` and `"V1.0"` magic tags (closing and freeing on mismatch), seeks to `m_nOffsetToLocalizedString`, and if `m_nLocalizedStringSize != 0`, allocates a temporary buffer, reads the localized string block (logging line 0xcb7 on short read), iterates `m_nLanguageCount` entries constructing `CExoString(pCur, nStrLen)` (SEH state 1), and frees the buffer.
 * 5. Allocates `m_pResourceList` (`m_nEntryCount * 8` bytes), seeks to `m_nOffsetToResourceList`, reads all entries (logging line 0xd09 and cleaning up on short read), sets `m_bIsOpen = 1`, and returns 1.
 * 
 * Compiler Codegen:
 * - Storing `uint32_t nBytesRead = m_pFile->Read(...)` before comparing against `m_pHeader->m_nLocalizedStringSize` prevents MSVC 7.1 from hoisting `m_pHeader` into EBP across the read, shrink-wrapping `push ebp`/`pop ebp` tightly around the localized string loop and auto-tail-merging all error cleanup blocks identically.
 */

struct CExoErrorHandler {
    void LogError(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoErrorHandler* m_pErrorHandler; // +0x08
};

extern CExoBase* g_pExoBase;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nStringLength;

    CExoString();
    CExoString(const char* szStr, int32_t nLength);
    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
};

struct CExoFile {
    unsigned char m_data[0x10];

    ~CExoFile();
    uint32_t GetSize();
    uint32_t Read(void* pBuffer, uint32_t nElementSize, uint32_t nCount);
    void Seek(int64_t nOffset, int32_t nOrigin);
};

struct CEncapsulatedFileHeader {
    uint32_t m_nFileType;               // +0x00
    uint32_t m_nFileVersion;            // +0x04
    uint32_t m_nLanguageCount;          // +0x08
    uint32_t m_nLocalizedStringSize;    // +0x0c
    uint32_t m_nEntryCount;             // +0x10
    int32_t m_nOffsetToLocalizedString; // +0x14
    int32_t m_nOffsetToKeyList;         // +0x18
    int32_t m_nOffsetToResourceList;    // +0x1c
    unsigned char m_pad20[0x80];        // size = 0xa0
};

struct CEncapsulatedResourceEntry {
    uint32_t m_nOffset; // +0x00
    uint32_t m_nSize;   // +0x04 (size = 8)
};

struct CExoEncapsulatedFile {
    virtual void VFunc00() {}
    virtual void OpenFileInternal(); // +0x04
    virtual void VFunc08() {}
    virtual void CloseFile();        // +0x0c

    unsigned char m_pad04[0x10];
    uint32_t m_nFileSize;                        // +0x14
    CExoFile* m_pFile;                           // +0x18
    int32_t m_nOpenCount;                        // +0x1c
    unsigned char m_pad20[0x04];
    int32_t m_bIsOpen;                           // +0x24
    unsigned char m_pad28[0x0c];
    CEncapsulatedFileHeader* m_pHeader;          // +0x34
    CEncapsulatedResourceEntry* m_pResourceList; // +0x38

    int32_t OpenFile();
};

int32_t CExoEncapsulatedFile::OpenFile() {
    CExoString sLocStr;
    if (m_bIsOpen != 0) {
        return 1;
    }

    OpenFileInternal();
    if (m_pFile == 0) {
        m_nOpenCount--;
        return 0;
    }

    m_nFileSize = m_pFile->GetSize();
    m_pHeader = new CEncapsulatedFileHeader;
    if (m_pHeader == 0) {
        delete m_pFile;
        m_pFile = 0;
        return 0;
    }

    if (m_pFile->Read(m_pHeader, 0xa0, 1) != 0xa0) {
        g_pExoBase->m_pErrorHandler->LogError(
            0xc53,
            ".\\exoresfile.cpp",
            "CExoEncapsulatedFile::OpenFile(): Failed to read Encapsulated File header."
        );
        m_nFileSize = 0;
        delete m_pHeader;
        m_pHeader = 0;
        delete m_pFile;
        m_pFile = 0;
        return 0;
    }

    if (m_pHeader->m_nFileType != 0x20444f4d || m_pHeader->m_nFileVersion != 0x302e3156) {
        m_nFileSize = 0;
        delete m_pHeader;
        m_pHeader = 0;
        CloseFile();
        return 0;
    }

    m_pFile->Seek(m_pHeader->m_nOffsetToLocalizedString, 0);

    if (m_pHeader->m_nLocalizedStringSize != 0) {
        char* pLocBuf = new char[m_pHeader->m_nLocalizedStringSize];
        if (pLocBuf == 0) {
            m_nFileSize = 0;
            delete m_pHeader;
            m_pHeader = 0;
            CloseFile();
            return 0;
        }

        uint32_t nBytesRead = m_pFile->Read(pLocBuf, 1, m_pHeader->m_nLocalizedStringSize);
        if (nBytesRead != m_pHeader->m_nLocalizedStringSize) {
            g_pExoBase->m_pErrorHandler->LogError(
                0xcb7,
                ".\\exoresfile.cpp",
                "CExoEncapsulatedFile::OpenFile(): Failed to read localized string data."
            );
            delete[] pLocBuf;
            m_nFileSize = 0;
            delete m_pHeader;
            m_pHeader = 0;
            CloseFile();
            return 0;
        }

        char* pCur = pLocBuf;
        for (uint32_t i = 0; i < m_pHeader->m_nLanguageCount; i++) {
            pCur += 4;
            uint32_t nStrLen = *(uint32_t*)pCur;
            pCur += 4;
            sLocStr = CExoString(pCur, nStrLen);
            pCur += nStrLen;
        }

        delete[] pLocBuf;
    }

    m_pResourceList = new CEncapsulatedResourceEntry[m_pHeader->m_nEntryCount];
    if (m_pResourceList == 0) {
        m_nFileSize = 0;
        delete m_pHeader;
        m_pHeader = 0;
        CloseFile();
        return 0;
    }

    m_pFile->Seek(m_pHeader->m_nOffsetToResourceList, 0);
    if (m_pFile->Read(m_pResourceList, 8, m_pHeader->m_nEntryCount) != m_pHeader->m_nEntryCount * 8) {
        g_pExoBase->m_pErrorHandler->LogError(
            0xd09,
            ".\\exoresfile.cpp",
            "CExoEncapsulatedFile::OpenFile: Failed to read in entire resource list."
        );
        delete[] m_pResourceList;
        m_pResourceList = 0;
        m_nFileSize = 0;
        delete m_pHeader;
        m_pHeader = 0;
        delete m_pFile;
        m_pFile = 0;
        return 0;
    }

    m_bIsOpen = 1;
    return 1;
}
