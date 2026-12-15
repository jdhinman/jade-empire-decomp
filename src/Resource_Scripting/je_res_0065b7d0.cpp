// Function: je_res_0065b7d0
// Address:  0x0065b7d0 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:05:17.146Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065b7d0
/*
 * Notes:
 * Role & Subsystem:
 * CExoAsyncFileStream::CancelPendingIo (VA 0x0065b7d0, 77 bytes, Resource_Scripting.cpp) cancels any outstanding overlapped Win32 file I/O on an asynchronous resource stream and, when the handle/buffer is not marked persistent or shared, closes the Win32 HANDLE and releases the overlapped control buffer.
 * 
 * Parameters & Struct Layout (__thiscall, 0 stack args):
 * - this (ECX -> ESI): CExoAsyncFileStream instance
 *   - +0x00 (int m_bKeepOpen): non-zero flag preventing handle closure and buffer deallocation (e.g., for pooled/shared or externally owned file handles).
 *   - +0x04 (HANDLE m_hFile): Win32 file handle (`INVALID_HANDLE_VALUE` / `0xFFFFFFFF` when closed).
 *   - +0x08 (uint32_t m_nReserved): unused in this method.
 *   - +0x0C (void* m_pOverlapped): heap-allocated overlapped I/O state / buffer pointer; NULL when no async operation is active.
 * 
 * Algorithm & Side Effects:
 * 1. If `m_pOverlapped` is non-NULL, calls `KERNEL32!CancelIo(m_hFile)` to abort pending overlapped operations on the current thread.
 * 2. Reloads `m_hFile`; if `m_hFile != INVALID_HANDLE_VALUE` and `m_bKeepOpen == 0`, calls `KERNEL32!CloseHandle(m_hFile)` and resets `m_hFile = INVALID_HANDLE_VALUE`.
 * 3. If `m_bKeepOpen == 0`, frees `m_pOverlapped` via CRT `free`/`operator delete` (`0x006b2306`) and nulls `m_pOverlapped`.
 * 4. Always returns 1 (`TRUE`).
 * 
 * Edge Cases & Invariants:
 * When `m_pOverlapped` is NULL, the function is a no-op returning 1 without touching `m_hFile`. When `m_bKeepOpen != 0`, `CancelIo` still executes if an overlapped buffer exists, while both `CloseHandle` and buffer deallocation are skipped.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC 7.1 `/O2`: preserves `this` in ESI across the Win32 `__stdcall` IAT calls (`CancelIo`, `CloseHandle`) and the `__cdecl` deallocator (`add esp, 4`). Because `m_bKeepOpen` is tested before `CloseHandle`, MSVC jump-threads the `m_bKeepOpen != 0` branch directly to the `mov eax, 1` epilogue, while still re-checking `[esi]` after `CloseHandle` due to external call aliasing.
 */

#include <windows.h>
#include "je_common.h"

extern "C" void __cdecl FreeAsyncIoBuffer(void* pBlock);

class CExoAsyncFileStream {
public:
    int m_bKeepOpen;
    HANDLE m_hFile;
    unsigned int m_nReserved;
    void* m_pOverlapped;

    int CancelPendingIo();
};

int CExoAsyncFileStream::CancelPendingIo() {
    if (m_pOverlapped != 0) {
        CancelIo(m_hFile);
        if (m_hFile != INVALID_HANDLE_VALUE && m_bKeepOpen == 0) {
            CloseHandle(m_hFile);
            m_hFile = INVALID_HANDLE_VALUE;
        }
        if (m_bKeepOpen == 0) {
            FreeAsyncIoBuffer(m_pOverlapped);
            m_pOverlapped = 0;
        }
    }
    return 1;
}
