// Function: je_res_0065ba20
// Address:  0x0065ba20 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:32:06.058Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065ba20
/*
 * Notes:
 * 64-bit file seek wrapper (`CExoFile::Seek`) in `Resource_Scripting.cpp` (VA 0x0065ba20, 40 bytes), called across six resource-loading and AI/scripting I/O paths (0x00427720, 0x00428350, 0x0065a180, 0x00660850, 0x006609f0, and 0x00660a70) to reposition an open file handle via Win32 `KERNEL32.dll!SetFilePointerEx`.
 * 
 * Calling convention & layout: Standard `__thiscall` (`this` in `ECX`) taking an 8-byte `LARGE_INTEGER liDistanceToMove` (`[esp+0x4]` low dword, `[esp+0x8]` high dword) and a 4-byte `DWORD dwMoveMethod` (`[esp+0xc]`, e.g., `FILE_BEGIN`, `FILE_CURRENT`, `FILE_END`), cleaning 12 bytes on return (`ret 0xc`). Reads the Win32 `HANDLE m_hFile` stored at `this + 0x4`.
 * 
 * Algorithm & side effects: Checks whether `m_hFile == INVALID_HANDLE_VALUE` (`0xffffffff`). If the file handle is invalid, returns `FALSE` (`0`) immediately without invoking Win32. Otherwise forwards `(m_hFile, liDistanceToMove, NULL, dwMoveMethod)` directly to `KERNEL32.dll!SetFilePointerEx` (IAT entry 0x006e1194), updating the OS file pointer and returning its `BOOL` result in `EAX`.
 * 
 * Edge cases & invariants: Safe to call on a closed or uninitialized `CExoFile` whose `m_hFile` is `INVALID_HANDLE_VALUE` (returns `0`). Does not request or return the new file position (`lpNewFilePointer` is always `NULL`).
 * 
 * Compiler codegen: Under MSVC 7.1 (`/O2 /Ob2 /Oy`), the invalid-handle early return stays inline (`xor eax, eax; ret 0xc`), while the valid path loads `dwMoveMethod` (`ecx`), `liDistanceToMove.HighPart` (`edx`), and `liDistanceToMove.LowPart` (`ecx` after the first `push`), pushes `NULL` (`0`), and issues an indirect IAT call `call DWORD PTR ds:<__imp__SetFilePointerEx@20>`.
 */

#include <windows.h>
#include "je_common.h"

extern "C" __declspec(dllimport) BOOL __stdcall SetFilePointerEx(
    HANDLE hFile,
    LARGE_INTEGER liDistanceToMove,
    PLARGE_INTEGER lpNewFilePointer,
    DWORD dwMoveMethod);

class CExoFile {
public:
    uint32_t m_nReserved;
    HANDLE m_hFile;

    BOOL Seek(LARGE_INTEGER liDistanceToMove, DWORD dwMoveMethod);
};

BOOL CExoFile::Seek(LARGE_INTEGER liDistanceToMove, DWORD dwMoveMethod) {
    if (m_hFile == INVALID_HANDLE_VALUE) {
        return 0;
    }
    return SetFilePointerEx(m_hFile, liDistanceToMove, 0, dwMoveMethod);
}
