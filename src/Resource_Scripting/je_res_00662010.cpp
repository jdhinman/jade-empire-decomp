// Function: je_res_00662010
// Address:  0x00662010 (1079 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:20:24.525Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00662010
/*
 * Notes:
 * Resource_Scripting.cpp CExoKeyTable::AddEncapsulatedContents (VA 0x00662010, 1079 bytes, __thiscall ret 0x4). Loads a BioWare ERF/MOD V1.0 encapsulated resource archive into this CExoKeyTable instance and registers every key entry. Key CExoKeyTable struct offsets: +0x00 m_bLoaded (cleared to 0 on early open/header/table failures), +0x18 m_nTableSize (hash bucket count), +0x1C m_pTable (allocated hash table pointer), +0x2C m_sName (CExoString archive name), +0x44 m_nTableId (10-bit table index packed into resource IDs), +0x48 m_nNumPackedFiles (set to 1), and +0x4C m_ppPackedFiles (heap array of 1 CExoPackedFile* pointing to a newly allocated 0x3C-byte CExoEncapsulatedFile whose m_sFileName at +0x04 is assigned m_sName before invoking virtual OpenFile() at vtable +0x28). Behavior and format details: asserts global resource/alias manager non-null (line 0x137), opens a 0x1C-byte CExoFile with resource type 0x7DB (MOD), verifies handle at +0x04 != -1, reads the 0xA0-byte ERF header (asserting line 0x154 on short read), and validates file type 0x20444F4D ('MOD '), version 0x302E3156 ('V1.0'), and m_nEntryCount > 0 via three separate checks. Computes m_nTableSize as (int32_t)(count * 1.1f) when count > 256 else (int32_t)(count * 1.5f), increments to odd when non-zero and even via (n / 2) * 2 == n, allocates the table, seeks to int64_t m_nOffsetToKeyList (+0x18), reads count * 0x18-byte key entries (asserting line 0x1B5 if bytes read is neither count*24 nor 24), and inserts each entry via AddKey after packing ResID as 0x80000000 | ((m_nTableId & 0x3FF) << 20) | (resId & 0xFFFFF). ABI/codegen rationale: MSVC .NET 2003 /O2 /GS /EHsc (/G7) emits a 0xE4 local frame with /GS cookie protecting the 16-byte ResRef and its by-value operator= return temporary while placing ErfHeader (no char[] array) below them; four SEH unwind states cover two 12-byte RAII guards and two throwing operator new calls; three separate header validation if-statements preserve exact esi/edi register allocation and tail-merging at the handle-check failure block.
 */

#include "je_common.h"

struct ExoDebugLogger {
    void Report(int32_t line, const char *file, const char *expr) ;
};

struct ExoDebugSystem {
    uint32_t m_nPad00;
    uint32_t m_nPad04;
    ExoDebugLogger *m_pLogger;
};

struct LocalGuard {
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;
    LocalGuard();
    ~LocalGuard() ;
};

struct ExoString {
    char *m_sString;
    uint32_t m_nBufferLength;
    ExoString &operator=(const ExoString &other) ;
};

struct ResRef {
    char m_resRef[16];
    ResRef();
    ResRef operator=(const char *szSrc) ;
};

struct ErfHeader {
    uint32_t m_nFileType;
    uint32_t m_nVersion;
    uint32_t m_nLanguageCount;
    uint32_t m_nLocalizedStringSize;
    uint32_t m_nEntryCount;
    uint32_t m_nOffsetToLocalizedString;
    int32_t  m_nOffsetToKeyList;
    uint32_t m_nOffsetToResourceList;
    uint32_t m_nBuildYear;
    uint32_t m_nBuildDay;
    uint32_t m_nDescriptionStrRef;
    uint32_t m_pReserved[29];
};

struct ErfKeyEntry {
    char     m_szResRef[16];
    uint32_t m_nResId;
    uint16_t m_nResType;
    uint16_t m_nUnused;
};

struct CExoFile {
    uint32_t m_nField00;
    int32_t  m_nHandle;
    uint32_t m_nPad[5];
    CExoFile(ExoString *pName, uint16_t nResType, const char *szMode, uint32_t nArg4, uint32_t nArg5);
    ~CExoFile() ;
    uint32_t Read(void *pBuffer, uint32_t nSize, uint32_t nCount) ;
    int32_t Seek(int64_t nOffset, int32_t nOrigin) ;
};

struct CExoPackedFile {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual int32_t OpenFile() ;
    ExoString m_sFileName;
    uint32_t m_nPad[12];
    CExoPackedFile();
};

extern const char *g_pExoBase;
extern ExoDebugLogger *g_pFallbackLogger;
extern ExoDebugSystem *g_pAssertSystem;
extern const char *g_szReadMode;
extern const char g_szAssertFile[];
extern const char g_szAssertExpr1[];
extern const char g_szAssertExpr2[];
extern const char g_szAssertExpr3[];

struct CExoKeyTable {
    uint32_t m_bLoaded;
    uint32_t m_nPad04[5];
    uint32_t m_nTableSize;
    void *m_pTable;
    uint32_t m_nPad20[3];
    ExoString m_sName;
    uint32_t m_nPad34[4];
    uint32_t m_nTableId;
    uint32_t m_nNumPackedFiles;
    CExoPackedFile **m_ppPackedFiles;

    void *AllocateTable(uint32_t nSize) ;
    void AddKey(ResRef *pResRef, uint16_t nResType, uint32_t nResId, uint32_t nArg4) ;
    int32_t sub_00662010(uint32_t nArg4);
};

int32_t CExoKeyTable::sub_00662010(uint32_t nArg4) {
    LocalGuard guard1;
    LocalGuard guard2;
    ResRef cResRef;

    if (g_pExoBase == 0) {
        g_pFallbackLogger->Report(0x137, g_szAssertFile, 0);
    }

    CExoFile *pFile = new CExoFile(&m_sName, 0x7db, g_pExoBase, 1, 0);
    if (pFile == 0) {
        m_bLoaded = 0;
        return 0;
    }
    if (pFile->m_nHandle == -1) {
        m_bLoaded = 0;
        delete pFile;
        return 0;
    }

    ErfHeader header;
    if (pFile->Read(&header, 0xa0, 1) != 0xa0) {
        g_pAssertSystem->m_pLogger->Report(0x154, g_szAssertFile, g_szAssertExpr1);
        m_bLoaded = 0;
        delete pFile;
        return 0;
    }

    if (header.m_nFileType != 0x20444f4d) {
        m_bLoaded = 0;
        delete pFile;
        return 0;
    }
    if (header.m_nVersion != 0x302e3156) {
        m_bLoaded = 0;
        delete pFile;
        return 0;
    }
    if (header.m_nEntryCount <= 0) {
        m_bLoaded = 0;
        delete pFile;
        return 0;
    }

    if (header.m_nEntryCount > 0x100) {
        m_nTableSize = (int32_t)(header.m_nEntryCount * 1.1f);
    } else {
        m_nTableSize = (int32_t)(header.m_nEntryCount * 1.5f);
    }

    if (m_nTableSize != 0 && m_nTableSize == (m_nTableSize / 2) * 2) {
        m_nTableSize += 1;
    }

    m_pTable = AllocateTable(m_nTableSize);
    if (m_pTable == 0) {
        m_bLoaded = 0;
        delete pFile;
        return 0;
    }

    pFile->Seek(header.m_nOffsetToKeyList, 0);
    ErfKeyEntry *pKeys = new ErfKeyEntry[header.m_nEntryCount];
    uint32_t nBytesRead = pFile->Read(pKeys, sizeof(ErfKeyEntry), header.m_nEntryCount);
    if (nBytesRead != header.m_nEntryCount * sizeof(ErfKeyEntry) && nBytesRead != sizeof(ErfKeyEntry)) {
        g_pAssertSystem->m_pLogger->Report(0x1b5, g_szAssertFile, g_szAssertExpr2);
    }

    for (uint32_t i = 0; i < header.m_nEntryCount; ++i) {
        cResRef = pKeys[i].m_szResRef;
        uint32_t nResId = (pKeys[i].m_nResId & 0xfffff) | ((m_nTableId & 0x3ff) << 20) | 0x80000000;
        pKeys[i].m_nResId = nResId;
        AddKey(&cResRef, pKeys[i].m_nResType, nResId, nArg4);
    }

    delete pFile;
    delete[] pKeys;

    m_nNumPackedFiles = 1;
    m_ppPackedFiles = new CExoPackedFile*[1];
    if (m_ppPackedFiles == 0) {
        return 0;
    }

    m_ppPackedFiles[0] = new CExoPackedFile();
    if (m_ppPackedFiles[0] == 0) {
        delete[] m_ppPackedFiles;
        m_ppPackedFiles = 0;
        return 0;
    }

    m_ppPackedFiles[0]->m_sFileName = m_sName;
    if (!m_ppPackedFiles[0]->OpenFile()) {
        g_pAssertSystem->m_pLogger->Report(0x1e6, g_szAssertFile, g_szAssertExpr3);
    }

    return 1;
}
