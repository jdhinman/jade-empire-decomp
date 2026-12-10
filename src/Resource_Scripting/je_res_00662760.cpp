// Function: je_res_00662760
// Address:  0x00662760 (1971 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:04:52.927Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00662760
/*
 * Notes:
 * Subsystem & Role: Resource Management (`exoresfile.cpp`) — `CExoKeyTable::AddKeyTableContents(int bUseCache)` opens and parses a BioWare Aurora `.key` archive index file, populates the BIF file descriptor table, allocates the resource hash table, and registers every resource key entry into the table.
 * 
 * Parameters & Key Struct Fields:
 * - `this` (`CExoKeyTable*` in ECX): `+0x00 m_bLoaded`, `+0x18 m_nHashTableSize`, `+0x1c m_pHashTable`, `+0x2c m_sName` (`CExoString` archive path including alias prefix before `:`), `+0x48 m_nBifCount`, `+0x4c m_pBifFiles` (`CExoPackedFile**`).
 * - `bUseCache` (`int` at `[esp+4]`): forwarded to `CExoKeyTable::AddKey(const CResRef&, unsigned short, unsigned int, int)`.
 * - `CKeyFileHeader` (24 bytes): `nFileType` (`'KEY '` = `0x2059454b`), `nFileVersion` (`'V1  '` = `0x20203156`), `nBIFCount`, `nKeyCount`, `nOffsetToFileTable`, `nOffsetToKeyTable`.
 * - `CExoPackedFile` (`0x30` bytes): vtable `+0x00` (virtual dtor at `+0x00`, `OpenFile()` at `+0x28`), `m_sName` at `+0x04`, `m_nDrives` (`uint16_t`) at `+0x10`, `m_nFileSize` (`uint32_t`) at `+0x14`.
 * 
 * Algorithm & Side Effects:
 * 1. Validates `g_pExoBase`, constructs `CExoFile` for `m_sName` using global read access mode (`0x80000000`), and verifies `m_hFile != -1`.
 * 2. Reads the 24-byte `CKeyFileHeader`, checks `'KEY '` and `'V1  '` signatures and ensures at least one BIF or key exists.
 * 3. Computes `m_nHashTableSize` as `(uint32_t)(nKeyCount * 1.1f)` when `nKeyCount > 256` else `(uint32_t)(nKeyCount * 1.5f)`, forces odd sizing via `(size / 2) * 2 == size`, and calls `AllocateTable`.
 * 4. Reads the BIF file table (`nOffsetToKeyTable - nOffsetToFileTable` bytes), extracts the directory alias before `:`, allocates `m_pBifFiles`, instantiates each `CExoPackedFile`, converts relative filename offsets, strips extensions at `.`, assigns `sAlias + ":" + sStem`, and calls virtual `OpenFile()`.
 * 5. Allocates `22 * nKeyCount` bytes with `malloc`, reads all 22-byte packed key records (`16B` resref + `2B` type + `4B` resID), converts each resref via `CResRef::operator=`, calls `AddKey`, and frees temporary buffers.
 * 
 * Edge Cases & Codegen Notes:
 * - All failure paths clean up partially constructed `CExoPackedFile` instances, heap buffers, and `CExoFile`, resetting `m_bLoaded = 0` and returning `0`.
 * - Compiles under MSVC 7.1 `/O2 /G7 /GS /EHsc` with 11 EH unwind states, `/GS` stack cookie guarding `CResRef` and `CKeyEntryRaw`, function-scope `keyEntry` preventing overlap with temporary `CExoString` slots (`sub esp, 0xa8`), inline `fnstcw`/`fldcw`/`fistp` conversions, and separate signature `if` checks preserving the canonical `L71` failure block and shared `L498` epilogue.
 */

extern "C" void* malloc(unsigned int n);
extern "C" void free(void* p);
extern "C" void* memcpy(void* dst, const void* src, unsigned int n);

struct CExoDebug {
    void Warning(int nLine, const char* szFile, const char* szMsg);
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};
extern CExoBase* g_pExoBase;
extern unsigned int g_nFileReadAccess;

struct CExoString {
    char* m_sString;
    int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    CExoString& operator=(const char* szStr);
    CExoString operator+(const CExoString& other) const;
    int Find(const CExoString& sSub) const;
    CExoString SubString(int nStart, int nCount) const;
};

struct CResRef {
    char m_resRef[16];

    CResRef();
    CResRef operator=(const char* szStr);
};

struct CExoFile {
    unsigned char m_pad00[0x04];
    int m_hFile;
    unsigned char m_pad08[0x14];

    CExoFile(const CExoString& sFile, int nType, unsigned int nAccess, int nShare, int nCreate);
    ~CExoFile();
    unsigned int Read(void* pBuf, unsigned int nSize, unsigned int nCount);
    int Seek(__int64 nOffset, int nOrigin);
};

struct CExoPackedFile {
    virtual ~CExoPackedFile();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual int OpenFile();

    CExoString m_sName;       // +0x04
    unsigned short m_nDrives; // +0x10
    unsigned short m_pad12;
    unsigned int m_nFileSize; // +0x14
    unsigned char m_pad18[0x18];

    CExoPackedFile();
};

struct CKeyFileHeader {
    unsigned int nFileType;
    unsigned int nFileVersion;
    int nBIFCount;
    unsigned int nKeyCount;
    int nOffsetToFileTable;
    int nOffsetToKeyTable;
};

struct CBifTableEntry {
    unsigned int nFileSize;
    unsigned int nFilenameOffset;
    unsigned short nFilenameSize;
    unsigned short nDrives;
};

struct CKeyEntryRaw {
    char szResRef[16];
    unsigned short nResType;
    unsigned int nResID;
};

struct CExoKeyTable {
    int m_bLoaded;                 // +0x00
    unsigned char m_pad04[0x14];
    unsigned int m_nHashTableSize; // +0x18
    void* m_pHashTable;            // +0x1c
    unsigned char m_pad20[0x0c];
    CExoString m_sName;            // +0x2c
    unsigned char m_pad38[0x10];
    int m_nBifCount;               // +0x48
    CExoPackedFile** m_pBifFiles;  // +0x4c

    void* AllocateTable(unsigned int nSize);
    int AddKey(const CResRef& resRef, unsigned short nType, unsigned int nID, int bUseCache);
    int AddKeyTableContents(int bUseCache);
};

int CExoKeyTable::AddKeyTableContents(int bUseCache) {
    CExoString sAlias;
    CExoString sBifName;
    CResRef resRef;

    if (!g_pExoBase) {
        g_pExoBase->m_pDebug->Warning(0x4d1, ".\\exoresfile.cpp", 0);
    }

    CExoFile* pKeyFile = new CExoFile(m_sName, 9999, g_nFileReadAccess, 1, 0);
    if (!pKeyFile) {
        m_bLoaded = 0;
        return 0;
    }

    if (pKeyFile->m_hFile == -1) {
        m_bLoaded = 0;
        delete pKeyFile;
        return 0;
    }

    CKeyFileHeader header;
    if (pKeyFile->Read(&header, sizeof(CKeyFileHeader), 1) != sizeof(CKeyFileHeader)) {
        g_pExoBase->m_pDebug->Warning(0x4ed, ".\\exoresfile.cpp",
            "CExoKeyTable::AddKeyTableContents(): Failed to read in entire header.");
        m_bLoaded = 0;
        delete pKeyFile;
        return 0;
    }

    if (header.nFileType != 0x2059454b) {
        m_bLoaded = 0;
        delete pKeyFile;
        return 0;
    }

    if (header.nFileVersion != 0x20203156) {
        m_bLoaded = 0;
        delete pKeyFile;
        return 0;
    }

    if ((unsigned int)header.nBIFCount <= 0 && header.nKeyCount <= 0) {
        m_bLoaded = 0;
        delete pKeyFile;
        return 0;
    }

    if (header.nKeyCount > 256) {
        m_nHashTableSize = (unsigned int)((float)header.nKeyCount * 1.1f);
    } else {
        m_nHashTableSize = (unsigned int)((float)header.nKeyCount * 1.5f);
    }

    if (m_nHashTableSize != 0 && m_nHashTableSize == (m_nHashTableSize / 2) * 2) {
        m_nHashTableSize++;
    }

    m_pHashTable = AllocateTable(m_nHashTableSize);
    if (!m_pHashTable) {
        m_bLoaded = 0;
        delete pKeyFile;
        return 0;
    }

    int nFileTableSize = header.nOffsetToKeyTable - header.nOffsetToFileTable;
    unsigned char* pFileTable = new unsigned char[nFileTableSize];
    if (!pFileTable) {
        m_bLoaded = 0;
        delete[] m_pHashTable;
        m_pHashTable = 0;
        delete pKeyFile;
        return 0;
    }

    pKeyFile->Seek(header.nOffsetToFileTable, 0);
    if (pKeyFile->Read(pFileTable, nFileTableSize, 1) != (unsigned int)nFileTableSize) {
        g_pExoBase->m_pDebug->Warning(0x580, ".\\exoresfile.cpp",
            "CExoKeyTable::AddKeyTableContents(): Failed to read in Resource List.");
    }

    int nColon = m_sName.Find(":");
    if (nColon <= 0) {
        g_pExoBase->m_pDebug->Warning(0x586, ".\\exoresfile.cpp",
            "CExoKeyTable::AddKeyTableContents() Filename does not contain an alias.");
        delete[] m_pHashTable;
        m_pHashTable = 0;
        delete[] pFileTable;
        delete pKeyFile;
        m_bLoaded = 0;
        return 0;
    }

    sAlias = m_sName.SubString(0, nColon);

    m_nBifCount = header.nBIFCount;
    m_pBifFiles = new CExoPackedFile*[header.nBIFCount];
    if (!m_pBifFiles) {
        m_nBifCount = 0;
        m_pBifFiles = 0;
        delete[] m_pHashTable;
        m_pHashTable = 0;
        delete[] pFileTable;
        delete pKeyFile;
        m_bLoaded = 0;
        return 0;
    }

    CBifTableEntry* pEntry = (CBifTableEntry*)pFileTable;
    for (int i = 0; i < header.nBIFCount; i++) {
        m_pBifFiles[i] = new CExoPackedFile();
        if (!m_pBifFiles[i]) {
            i--;
            goto cleanup_bifs;
        }

        m_pBifFiles[i]->m_nDrives = pEntry[i].nDrives;
        m_pBifFiles[i]->m_nFileSize = pEntry[i].nFileSize;
        pEntry[i].nFilenameOffset -= header.nOffsetToFileTable;
        sBifName = (char*)((int)pFileTable + pEntry[i].nFilenameOffset);

        int nDot = sBifName.Find(".");
        if (nDot < 0) {
            g_pExoBase->m_pDebug->Warning(0x5dc, ".\\exoresfile.cpp",
                "CExoKeyTable::AddKeyTableContents() No filename extension.");
        cleanup_bifs:
            for (; i >= 0; i--) {
                delete m_pBifFiles[i];
            }
            delete[] m_pBifFiles;
            m_nBifCount = 0;
            m_pBifFiles = 0;
            delete[] m_pHashTable;
            m_pHashTable = 0;
            delete[] pFileTable;
            delete pKeyFile;
            m_bLoaded = 0;
            return 0;
        }

        m_pBifFiles[i]->m_sName = sAlias + ":" + sBifName.SubString(0, nDot);
        m_pBifFiles[i]->OpenFile();
    }

    unsigned char* pKeyEntryReadBuffer = (unsigned char*)malloc(22 * header.nKeyCount);
    if (!pKeyEntryReadBuffer) {
        g_pExoBase->m_pDebug->Assert(0x613, ".\\exoresfile.cpp",
            "CExoKeyTable::AddKeyTableContents : pKeyEntryReadBuffer malloc error\n");
    }

    pKeyFile->Seek(header.nOffsetToKeyTable, 0);
    unsigned int nBytesRead = pKeyFile->Read(pKeyEntryReadBuffer, 22, header.nKeyCount);
    unsigned int nKeysRead = nBytesRead / 22;
    if (nKeysRead != header.nKeyCount) {
        g_pExoBase->m_pDebug->Assert(0x61d, ".\\exoresfile.cpp",
            "CExoKeyTable::AddKeyTableContents : nKeysRead != header.nKeys\n");
    }

    unsigned char* pCursor = pKeyEntryReadBuffer;
    CKeyEntryRaw keyEntry;
    for (unsigned int k = 0; k < header.nKeyCount; k++) {
        memcpy(keyEntry.szResRef, pCursor, 16);
        pCursor += 16;
        keyEntry.nResType = *(unsigned short*)pCursor;
        pCursor += 2;
        keyEntry.nResID = *(unsigned int*)pCursor;
        pCursor += 4;

        resRef = keyEntry.szResRef;
        AddKey(resRef, keyEntry.nResType, keyEntry.nResID, bUseCache);
    }

    free(pKeyEntryReadBuffer);
    delete pKeyFile;
    delete[] pFileTable;
    return 1;
}
