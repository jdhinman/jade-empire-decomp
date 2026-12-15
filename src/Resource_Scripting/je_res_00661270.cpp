// Function: je_res_00661270
// Address:  0x00661270 (297 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:43:41.738Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00661270
/*
 * Notes:
 * Resource file image loader (`CExoResFile::LoadFile`, `__thiscall`, `ret 0x4`) from `exoresfile.cpp` that opens the backing `CExoFile` if needed and caches the entire resource image into a heap-allocated buffer.
 * 
 * Parameters & Key Offsets:
 * - `bUnused` (`int32_t`): single stack argument unused in release builds (`ret 0x4`).
 * - `m_sFileName` (`+0x04`, 12-byte `CExoStringEx`): path passed to `CExoFile` constructor with resource type `0xbba`, read access flag (`g_nExoFileAccessRead`, `0x80000000`), and flags `(1, 1)`.
 * - `m_nImageSize` (`+0x14`), `m_pFile` (`+0x18`, 28-byte `CExoFile*` with file handle `m_hFile` at `+0x04`), `m_bPacked` (`+0x20`), `m_bImageLoaded` (`+0x2c`), `m_pImageBuffer` (`+0x30`).
 * 
 * Algorithm & Codegen:
 * - Returns `1` immediately if `m_bPacked` or `m_bImageLoaded` is already set. Otherwise clears `m_bPacked = 0` and lazily allocates `new CExoFile(...)` under MSVC 7.1 `/EHsc` state `0` (protecting operator `new` if the constructor throws).
 * - Fails with `0` if `m_pFile` is null, or deletes and clears `m_pFile` if `m_pFile->m_hFile == -1`.
 * - Queries `nSize = m_pFile->GetSize()`, allocates `m_pImageBuffer = new uint8_t[nSize]`, and on allocation failure logs an assertion at `exoresfile.cpp:0xf2c` (`"Could not allocate space for resource image."`) before deleting `m_pFile` and returning `0`. MSVC 7.1 tail-merges both `delete m_pFile; m_pFile = 0; return 0;` failure paths.
 * - On success, calls `m_pFile->ReadImage(m_pImageBuffer)`, records `m_nImageSize = nSize`, sets `m_bImageLoaded = 1`, and returns `1`.
 */

#include "je_common.h"

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocatorId;
};

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;
extern uint32_t g_nExoFileAccessRead;

struct CExoFile {
    uint32_t m_nFlags;
    int32_t m_hFile;
    uint8_t m_pad08[0x14];

    CExoFile(CExoStringEx* pFileName, uint32_t nResType, uint32_t nAccessMode, int32_t bCreate, int32_t bShare);
    ~CExoFile();

    uint32_t GetSize();
    void ReadImage(void* pBuffer);
};

struct CExoResFile {
    uint32_t m_nVtblOrHeader;
    CExoStringEx m_sFileName;
    uint32_t m_nUnknown10;
    uint32_t m_nImageSize;
    CExoFile* m_pFile;
    uint32_t m_nUnknown1c;
    int32_t m_bPacked;
    uint32_t m_nUnknown24;
    uint32_t m_nUnknown28;
    int32_t m_bImageLoaded;
    uint8_t* m_pImageBuffer;

    int32_t LoadFile(int32_t bUnused);
};

int32_t CExoResFile::LoadFile(int32_t bUnused) {
    if (m_bPacked || m_bImageLoaded) {
        return 1;
    }

    m_bPacked = 0;

    if (!m_pFile) {
        m_pFile = new CExoFile(&m_sFileName, 0xbba, g_nExoFileAccessRead, 1, 1);
    }

    if (!m_pFile) {
        return 0;
    }

    if (m_pFile->m_hFile == -1) {
        delete m_pFile;
        m_pFile = 0;
        return 0;
    }

    uint32_t nSize = m_pFile->GetSize();
    m_pImageBuffer = new uint8_t[nSize];
    if (!m_pImageBuffer) {
        g_pExoBase->m_pDebug->Assert(0xf2c, ".\\exoresfile.cpp", "Could not allocate space for resource image.");
        if (m_pFile) {
            delete m_pFile;
            m_pFile = 0;
        }
        return 0;
    }

    m_pFile->ReadImage(m_pImageBuffer);
    m_nImageSize = nSize;
    m_bImageLoaded = 1;
    return 1;
}
