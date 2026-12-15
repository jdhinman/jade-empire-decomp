// Function: je_crt_00670550
// Address:  0x00670550 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:02:45.458Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00670550
/*
 * Notes:
 * Custom Ogg/Vorbis `ov_callbacks::seek_func`-compatible `__cdecl` stream-seek callback (`AudioStreamSeek(void* pDataSource, int64_t nOffset, int nWhence)`) for seeking inside a sub-range of a Win32 archive/pack file. The `CAudioFileStream` descriptor passed as `pDataSource` holds the Win32 `HANDLE m_hFile` at `+0x0`, the sub-stream start byte offset `m_dwStartOffset` at `+0x4`, the sub-stream end byte offset `m_dwEndOffset` at `+0x8`, and the cached file position `m_dwCurrentPos` at `+0x10`. Only the low 32 bits of the 64-bit `nOffset` parameter are used. Translates POSIX `whence` into Win32 `SetFilePointer` arguments: `SEEK_SET` (`0`) seeks with `FILE_BEGIN` (`0`) to `m_dwStartOffset + (DWORD)nOffset`; `SEEK_CUR` (`1`) seeks with `FILE_CURRENT` (`1`) by `(LONG)nOffset`; any other value (`SEEK_END`, `2`) seeks with `FILE_BEGIN` (`0`) to `m_dwEndOffset + (DWORD)nOffset`. Calls `KERNEL32!SetFilePointer(m_hFile, lDistance, NULL, dwMoveMethod)`, writes the returned file position into `m_dwCurrentPos` at `+0x10`, and returns `0` on success or `-1` if `SetFilePointer` returned `0xFFFFFFFF`. Compiler codegen: MSVC 7.1 `/O2` merges the shared `add eax, [esp+0xc]` between the `SEEK_SET` and `SEEK_END` branches and lowers `(dwResult != 0xFFFFFFFF) ? 0 : -1` branchlessly into `xor ecx, ecx; cmp eax, -1; setne cl; ...; sub ecx, 1; mov eax, ecx`.
 */

#include "je_common.h"
#include <windows.h>

struct CAudioFileStream {
    HANDLE m_hFile;
    DWORD m_dwStartOffset;
    DWORD m_dwEndOffset;
    DWORD m_dwReserved;
    DWORD m_dwCurrentPos;
};

int AudioStreamSeek(void* pDataSource, int64_t nOffset, int nWhence) {
    CAudioFileStream* pStream = (CAudioFileStream*)pDataSource;
    DWORD dwMoveMethod = FILE_BEGIN;
    LONG lDistance;

    if (nWhence == 0) {
        lDistance = (LONG)(pStream->m_dwStartOffset + (DWORD)nOffset);
    } else if (nWhence == 1) {
        dwMoveMethod = FILE_CURRENT;
        lDistance = (LONG)nOffset;
    } else {
        lDistance = (LONG)(pStream->m_dwEndOffset + (DWORD)nOffset);
    }

    DWORD dwResult = SetFilePointer(pStream->m_hFile, lDistance, 0, dwMoveMethod);
    pStream->m_dwCurrentPos = dwResult;
    return (dwResult != 0xFFFFFFFF) ? 0 : -1;
}
