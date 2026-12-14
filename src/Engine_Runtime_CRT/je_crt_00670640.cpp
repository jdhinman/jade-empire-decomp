// Function: je_crt_00670640
// Address:  0x00670640 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:46:14.097Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00670640
/*
 * Notes:
 * BioWare Aurora Engine Win32 file I/O helper `GetCurrentFilePosition(void** pFileHandle)` (20 bytes, `__cdecl`, `ret`).
 * 
 * Role & Subsystem:
 * Queries the current byte offset of an open Win32 file handle wrapped in a pointer-to-handle structure by calling `kernel32!SetFilePointer` with `lDistanceToMove = 0` and `dwMoveMethod = FILE_CURRENT` (`1`).
 * 
 * Parameters & Key Struct Offsets:
 * - `pFileHandle` (`[esp+0x4]`): Pointer to the `HANDLE` (`void*`) stored at offset `+0x00`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `pFileHandle` from `[esp+0x4]` into `eax` and dereferences the Win32 `HANDLE` into `ecx`.
 * 2. Pushes `FILE_CURRENT` (`1`), `NULL` (`0`), `0`, and `hFile` in `__stdcall` right-to-left order.
 * 3. Calls `SetFilePointer` via the IAT slot (`0x006E1180`) and returns the resulting 32-bit file offset in `eax` (`INVALID_SET_FILE_POINTER` on failure).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` generates a frameless 8-instruction `__cdecl` wrapper calling `__imp__SetFilePointer@16` directly.
 */

extern "C" __declspec(dllimport) unsigned long __stdcall SetFilePointer(void* hFile, long lDistanceToMove, long* lpDistanceToMoveHigh, unsigned long dwMoveMethod);

unsigned long GetCurrentFilePosition(void** pFileHandle)
{
    return SetFilePointer(*pFileHandle, 0, 0, 1);
}
