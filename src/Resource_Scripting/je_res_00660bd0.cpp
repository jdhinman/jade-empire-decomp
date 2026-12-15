// Function: je_res_00660bd0
// Address:  0x00660bd0 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:39:57.302Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660bd0
/*
 * Notes:
 * Subsystem & Role:
 * Resource_Scripting.cpp (`.\exoresfile.cpp`, line 3029 / `0xbd5`) — `CExoEncapsulatedFile::Initialize()`, sister archive initializer to `CExoResFile::Initialize()` that resets the packed/encapsulated resource archive metadata and file-handle fields to zero prior to opening an archive.
 * 
 * Parameters & Object Layout:
 * - `this` (ECX, `__thiscall`, 0 stack args): `CExoEncapsulatedFile` (derived `CExoPackedFile` / `CExoResFile` archive reader) instance.
 * - `+0x10`: `unsigned short m_nFileType` — 16-bit archive type tag, cleared to 0 (`mov WORD PTR [esi+0x10], di`).
 * - `+0x14`: `unsigned int m_nFileSize` — archive size in bytes, cleared to 0.
 * - `+0x18`: `unsigned int m_nNumResources` — resource entry count, cleared to 0.
 * - `+0x1c`: `void* m_pResourceEntries` — pointer to parsed resource entry table, cleared to nullptr.
 * - `+0x20`: `void* m_pFile` — active file handle; asserted null before resetting and cleared to nullptr.
 * - `+0x34`: `void* m_pHeader` — pointer to encapsulated archive header/index buffer, cleared to nullptr.
 * - `+0x38`: `unsigned int m_nHeaderSize` — encapsulated header size/count, cleared to 0.
 * - `g_pExoBase` (`CExoBase*`): Global base services singleton with `CExoDebug* m_pExoDebug` at `+0x08`.
 * 
 * Algorithm & Side Effects:
 * 1. If `m_pFile` (`+0x20`) is non-null, fires an assertion via `g_pExoBase->m_pExoDebug->Assert(0xbd5, ".\\exoresfile.cpp", "CExoResFile::Initialize(): A file is already loaded.")`.
 * 2. Zeroes `m_nNumResources`, `m_nFileType`, `m_nFileSize`, `m_pResourceEntries`, `m_pFile`, `m_pHeader`, and `m_nHeaderSize` in that order.
 * 3. Returns `1` (TRUE).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 hoists `xor edi, edi` above the `m_pFile` guard and reuses callee-saved `edi`/`di` across all seven zero stores after the conditional `Assert` call.
 */

struct CExoDebug {
    void Assert(int nLine, const char* sFileName, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoEncapsulatedFile {
public:
    unsigned char m_pad00[0x10];
    unsigned short m_nFileType;
    unsigned char m_pad12[0x2];
    unsigned int m_nFileSize;
    unsigned int m_nNumResources;
    void* m_pResourceEntries;
    void* m_pFile;
    unsigned char m_pad24[0x10];
    void* m_pHeader;
    unsigned int m_nHeaderSize;

    int Initialize();
};

int CExoEncapsulatedFile::Initialize()
{
    if (m_pFile != 0) {
        g_pExoBase->m_pExoDebug->Assert(
            0xbd5,
            ".\\exoresfile.cpp",
            "CExoResFile::Initialize(): A file is already loaded."
        );
    }
    m_nNumResources = 0;
    m_nFileType = 0;
    m_nFileSize = 0;
    m_pResourceEntries = 0;
    m_pFile = 0;
    m_pHeader = 0;
    m_nHeaderSize = 0;
    return 1;
}
