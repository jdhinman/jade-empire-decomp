// Function: je_crt_00670600
// Address:  0x00670600 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:52:40.692Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00670600
/*
 * Notes:
 * Role & Subsystem:
 * StreamSeekCallback (Engine_Runtime_CRT.cpp, VA 0x00670600, 55 bytes) is a Win32 file-seeking callback matching the Ogg Vorbis `ov_callbacks::seek_func` signature (`int (*)(void*, int64_t, int)`). It translates standard C `SEEK_SET`/`SEEK_CUR`/`SEEK_END` origin constants into Win32 `SetFilePointer` move methods and seeks the underlying Win32 `HANDLE`.
 * 
 * Parameters & Layout:
 * - `__cdecl` free function taking three parameters:
 *   - `void* pDatasource` (`[esp+0x4]`): pointer to a struct/slot whose first 4 bytes hold a Win32 `HANDLE`.
 *   - `int64_t nOffset` (`[esp+0x8..0xf]`): 64-bit byte offset; only the low 32 bits (`[esp+0x8]`) are passed to `SetFilePointer` (`lpDistanceToMoveHigh` is NULL).
 *   - `int nOrigin` (`[esp+0x10]`): seek origin (`0` = `SEEK_SET`, `1` = `SEEK_CUR`, other = `SEEK_END`).
 * 
 * Algorithm & Side Effects:
 * 1. Maps `nOrigin` to Win32 `dwMoveMethod`: `0` -> `FILE_BEGIN` (0), `1` -> `FILE_CURRENT` (1), anything else -> `FILE_END` (2).
 * 2. Calls `KERNEL32.dll!SetFilePointer(*(HANDLE*)pDatasource, (LONG)nOffset, NULL, dwMoveMethod)`.
 * 3. Returns `0` on success or `-1` if `SetFilePointer` returns `0xFFFFFFFF` (`INVALID_SET_FILE_POINTER`).
 * 
 * Codegen Notes:
 * MSVC 7.1 (`/O2`) branchlessly computes `FILE_CURRENT`/`FILE_END` via `cmp eax, 1; setne cl; add ecx, 1` when `nOrigin != 0`. Inlining `*(HANDLE*)pDatasource` directly in the `SetFilePointer` call preserves right-to-left argument scheduling (`nOffset` loaded into `edx` before `push eax`, `pDatasource` loaded after). The ternary `(dwPos == 0xFFFFFFFF) ? -1 : 0` lowers to the branchless `sub eax, -1; neg eax; sbb eax, eax; neg eax; sub eax, 1` sequence.
 */

#include <windows.h>
#include "je_common.h"

int StreamSeekCallback(void* pDatasource, int64_t nOffset, int nOrigin) {
    DWORD dwMoveMethod;
    if (nOrigin == 0) {
        dwMoveMethod = FILE_BEGIN;
    } else if (nOrigin == 1) {
        dwMoveMethod = FILE_CURRENT;
    } else {
        dwMoveMethod = FILE_END;
    }

    DWORD dwPos = SetFilePointer(*(HANDLE*)pDatasource, (LONG)nOffset, 0, dwMoveMethod);
    return (dwPos == 0xFFFFFFFF) ? -1 : 0;
}
