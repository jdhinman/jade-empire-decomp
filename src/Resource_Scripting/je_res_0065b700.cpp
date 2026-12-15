// Function: je_res_0065b700
// Address:  0x0065b700 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:08:31.982Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065b700
/*
 * Notes:
 * Role & Subsystem:
 * CExoFile::GetSizeSectorAligned (VA 0x0065b700, 66 bytes) is a __thiscall file I/O query in Resource_Scripting.cpp (originally `exofile.cpp`) that returns the sector-aligned file size for buffered/sector-backed Aurora files, or asserts and falls back to the raw Win32 file size when invoked on an unbuffered handle. Callers include 0x0065b820 and 0x00661270.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, no stack arguments, plain `ret`): pointer to CExoFile:
 *   - `+0x04`: `HANDLE m_hFile` (Win32 file handle, `INVALID_HANDLE_VALUE` = -1 when closed)
 *   - `+0x0C`: `CExoFileInternal* m_pInternal` (pointer to sector-aligned wrapper; `int m_nSizeSectorAligned` sits at `[m_pInternal+0x4]`)
 * 
 * Algorithm & Side Effects:
 * - Checks `m_pInternal == NULL`. If non-null, immediately returns `m_pInternal->m_nSizeSectorAligned`.
 * - If null, fires `g_pExoBase->m_pExoDebug->Assert(0x28d, ".\\exofile.cpp", "CExoFile::GetSizeSectorAligned() Only valid for ...")` (VA 0x006531f0) and falls back to `GetSize()`, which returns `-1` if `m_hFile == INVALID_HANDLE_VALUE` or `GetFileSize(m_hFile, NULL)` via `KERNEL32.dll!GetFileSize`.
 * 
 * Compiler Codegen:
 * Inlining `CExoFile::GetSize()` keeps `m_hFile` allocated in EAX instead of clobbering ESI, allowing MSVC 7.1 `/O2` to emit `cmp eax, -1; jne; or eax, eax` for the `-1` return path.
 */

#include "je_common.h"
#include <windows.h>

class CExoDebug
{
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase
{
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoFileInternal
{
    unsigned char m_pad00[0x4];
    int m_nSizeSectorAligned;
};

class CExoFile
{
public:
    unsigned char m_pad00[0x4];
    HANDLE m_hFile;
    unsigned char m_pad08[0x4];
    CExoFileInternal* m_pInternal;

    inline int GetSize()
    {
        if (m_hFile == INVALID_HANDLE_VALUE)
        {
            return -1;
        }
        return GetFileSize(m_hFile, 0);
    }

    int GetSizeSectorAligned();
};

int CExoFile::GetSizeSectorAligned()
{
    if (m_pInternal == 0)
    {
        g_pExoBase->m_pExoDebug->Assert(0x28d, ".\\exofile.cpp", "CExoFile::GetSizeSectorAligned() Only valid for ...");
        return GetSize();
    }

    return m_pInternal->m_nSizeSectorAligned;
}
