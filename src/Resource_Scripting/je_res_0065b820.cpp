// Function: je_res_0065b820
// Address:  0x0065b820 (266 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:51:15.540Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065b820
/*
 * Notes:
 * CExoFileInternal::ReadAsync initiates a Win32 overlapped asynchronous file read in the Aurora Engine file I/O subsystem (`exofile.cpp`), validating async initialization, buffer alignment, and 512-byte sector alignment.
 * 
 * Parameters and struct layout:
 * - `this` (`CExoFileInternal*`):
 *   - `+0x04` (`HANDLE m_hFile`): Win32 file handle (`INVALID_HANDLE_VALUE` when closed).
 *   - `+0x0c` (`CExoAsyncReadState* m_pAsyncState`): asynchronous transfer state block containing `int32_t m_bReadComplete` (`+0x00`), `uint32_t m_nBytesToRead` (`+0x04`), `uint32_t m_nBytesRead` (`+0x08`), and embedded Win32 `OVERLAPPED m_overlapped` (`+0x0c`, with `Offset` at `+0x14`, `OffsetHigh` at `+0x18`, and `hEvent` at `+0x1c`).
 *   - `+0x10` (`CExoFileError m_errorState`): embedded error/status subobject reset on fatal read errors (`0x653f10`).
 * - `pBuffer` (`void*`, `[esp+0x44]` after prologue): destination memory buffer for the asynchronous read.
 * 
 * Algorithm and side effects:
 * If `m_pAsyncState` is null, asserts via `g_pExoBase->m_pDebug->AssertFail(0x31c, ".\\exofile.cpp", "CExoFile::ReadAsync() File not opened for Asynch")` (`0x6531f0`) and returns. Otherwise resets `m_nBytesRead = 0` and sets `m_bReadComplete = 1`. If `m_hFile == INVALID_HANDLE_VALUE`, returns early. Validates 4-byte alignment of `pBuffer` (`assert` at line `0x32b`), queries `GetFileInformationByHandle(m_hFile, &fileInfo)`, and verifies that `GetOffset()` (`0x65b700`) is a multiple of 512 bytes (`assert` at line `0x342`, required for unbuffered async disk reads). Zeroes `m_overlapped.Offset`, `OffsetHigh`, and `hEvent`, then calls Win32 `ReadFile(m_hFile, pBuffer, m_nBytesToRead, 0, &m_overlapped)`. If `ReadFile` returns `FALSE`, inspects `GetLastError()`: for `ERROR_IO_PENDING` (`0x3e5`) or `ERROR_IO_INCOMPLETE` (`0x3e4`), clears `m_bReadComplete = 0` to mark the I/O in flight; for any other error, invokes `m_errorState.Reset()`.
 * 
 * Compiler codegen notes:
 * Allocating `BY_HANDLE_FILE_INFORMATION fileInfo` on the stack produces the exact `0x34`-byte stack frame, while signed `GetOffset() % 512` emits the exact `and eax, 0x800001ff; jns; dec eax; or eax, 0xfffffe00; inc eax` remainder sequence across all 88 instructions.
 */

#include "je_common.h"
#include <windows.h>

struct CExoDebug {
    void AssertFail(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoAsyncReadState {
    int32_t m_bReadComplete;
    uint32_t m_nBytesToRead;
    uint32_t m_nBytesRead;
    OVERLAPPED m_overlapped;
};

struct CExoFileError {
    void Reset();
};

struct CExoFileInternal {
    uint32_t m_nReserved;
    HANDLE m_hFile;
    uint32_t m_nFlags;
    CExoAsyncReadState* m_pAsyncState;
    CExoFileError m_errorState;

    int32_t GetOffset();
    void ReadAsync(void* pBuffer);
};

void CExoFileInternal::ReadAsync(void* pBuffer) {
    if (!m_pAsyncState) {
        g_pExoBase->m_pDebug->AssertFail(
            0x31c,
            ".\\exofile.cpp",
            "CExoFile::ReadAsync() File not opened for Asynch");
        return;
    }

    m_pAsyncState->m_nBytesRead = 0;
    m_pAsyncState->m_bReadComplete = 1;

    if (m_hFile == INVALID_HANDLE_VALUE) {
        return;
    }

    if (((uint32_t)pBuffer & 0x3) != 0) {
        g_pExoBase->m_pDebug->AssertFail(0x32b, ".\\exofile.cpp", 0);
    }

    BY_HANDLE_FILE_INFORMATION fileInfo;
    GetFileInformationByHandle(m_hFile, &fileInfo);

    if ((GetOffset() % 512) != 0) {
        g_pExoBase->m_pDebug->AssertFail(0x342, ".\\exofile.cpp", 0);
    }

    m_pAsyncState->m_overlapped.Offset = 0;
    m_pAsyncState->m_overlapped.OffsetHigh = 0;
    m_pAsyncState->m_overlapped.hEvent = 0;

    if (!ReadFile(m_hFile, pBuffer, m_pAsyncState->m_nBytesToRead, 0, &m_pAsyncState->m_overlapped)) {
        DWORD dwError = GetLastError();
        if (dwError == ERROR_IO_PENDING || dwError == ERROR_IO_INCOMPLETE) {
            m_pAsyncState->m_bReadComplete = 0;
        } else {
            m_errorState.Reset();
        }
    }
}
