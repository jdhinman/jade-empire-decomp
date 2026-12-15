// Function: je_res_00660730
// Address:  0x00660730 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:38:36.254Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660730
/*
 * Notes:
 * Subsystem & Role:
 * Resource_Scripting.cpp (`.\exoresfile.cpp`, line 2527 / `0x9df`) — `CExoResFile::Initialize()`, which resets all metadata and file-handle fields of an Aurora Engine resource archive object (`CExoResFile`, base for BIF/ERF/RIM archive readers) to zero prior to opening a file.
 * 
 * Parameters & Object Layout:
 * - `this` (ECX, `__thiscall`, 0 stack args): `CExoResFile` instance.
 * - `+0x10`: `unsigned short m_nFileType` — 16-bit archive type tag, cleared to 0 (`mov WORD PTR [esi+0x10], di`).
 * - `+0x14`: `unsigned int m_nFileSize` — archive size in bytes, cleared to 0.
 * - `+0x18`: `unsigned int m_nNumResources` — resource entry count, cleared to 0.
 * - `+0x1c`: `void* m_pResourceEntries` — pointer to parsed resource entry table, cleared to nullptr.
 * - `+0x20`: `void* m_pFile` — active file handle (`CExoFile*` / `FILE*`); checked before reset and cleared to nullptr.
 * - `+0x28`: `void* m_pDirectory` — pointer to archive directory/index buffer, cleared to nullptr.
 * - `+0x2c`: `unsigned int m_nDirectorySize` — directory buffer size, cleared to 0.
 * - `g_pExoBase` (`CExoBase*`): Global base services singleton with `CExoDebug* m_pExoDebug` at `+0x08`.
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether `m_pFile` (`+0x20`) is already non-null; if so, logs an assertion via `g_pExoBase->m_pExoDebug->Assert(0x9df, ".\\exoresfile.cpp", "CExoResFile::Initialize(): A file is already loaded.")`.
 * 2. Zeroes `m_nNumResources`, `m_nFileType`, `m_nFileSize`, `m_pResourceEntries`, `m_pFile`, `m_pDirectory`, and `m_nDirectorySize` in that exact order.
 * 3. Returns `1` (TRUE).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 hoists `xor edi, edi` before the `m_pFile` null check and reuses `edi`/`di` across all seven zero-initialization stores, surviving the conditional `Assert` call because EDI is callee-saved.
 */

struct CExoDebug {
    void Assert(int nLine, const char* sFileName, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoResFile {
public:
    unsigned char m_pad00[0x10];
    unsigned short m_nFileType;
    unsigned char m_pad12[0x2];
    unsigned int m_nFileSize;
    unsigned int m_nNumResources;
    void* m_pResourceEntries;
    void* m_pFile;
    unsigned char m_pad24[0x4];
    void* m_pDirectory;
    unsigned int m_nDirectorySize;

    int Initialize();
};

int CExoResFile::Initialize()
{
    if (m_pFile != 0) {
        g_pExoBase->m_pExoDebug->Assert(
            0x9df,
            ".\\exoresfile.cpp",
            "CExoResFile::Initialize(): A file is already loaded."
        );
    }
    m_nNumResources = 0;
    m_nFileType = 0;
    m_nFileSize = 0;
    m_pResourceEntries = 0;
    m_pFile = 0;
    m_pDirectory = 0;
    m_nDirectorySize = 0;
    return 1;
}
