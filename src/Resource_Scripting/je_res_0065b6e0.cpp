// Function: je_res_0065b6e0
// Address:  0x0065b6e0 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:47:19.550Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065b6e0
/*
 * Notes:
 * BioWare Aurora Engine Win32 file wrapper `CExoFileHandle::GetFileLength()` (21 bytes, `__thiscall`, `ret`).
 * 
 * Role & Subsystem:
 * Returns the 32-bit byte size of an open file managed by a `CExoFileHandle`-style wrapper using `kernel32!GetFileSize`, or `INVALID_FILE_SIZE` (`0xFFFFFFFF`) if the handle is `INVALID_HANDLE_VALUE` (`-1`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CExoFileHandle*` instance.
 *   - `+0x04`: `void* m_hFile` — Win32 `HANDLE` (`INVALID_HANDLE_VALUE` = `-1` when closed).
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_hFile` from `[ecx+0x04]` into `eax` and compares it against `-1` (`0xFFFFFFFF`).
 * 2. If equal, returns `-1` (`0xFFFFFFFF`) directly without calling the OS API.
 * 3. Otherwise pushes `NULL` (`0`) and `m_hFile` and calls `kernel32!GetFileSize` via IAT slot `0x006E1170`, returning the file length in `eax`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits `or eax, -1; ret` on the invalid-handle fast path and calls `__imp__GetFileSize@8` on the valid path.
 */

extern "C" __declspec(dllimport) unsigned long __stdcall GetFileSize(void* hFile, unsigned long* lpFileSizeHigh);

class CExoFileHandle
{
public:
    void* m_pVTableOrHeader;
    void* m_hFile;
    unsigned long GetFileLength();
};
unsigned long CExoFileHandle::GetFileLength()
{
    if (m_hFile == (void*)-1)
    {
        return (unsigned long)-1;
    }
    return GetFileSize(m_hFile, 0);
}
