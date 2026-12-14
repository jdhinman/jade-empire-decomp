// Function: je_res_00661240
// Address:  0x00661240 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:44:43.441Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00661240
/*
 * Notes:
 * Role & Subsystem:
 * Asynchronous resource file completion barrier (`CExoAsyncFileRequest::WaitForAsyncRead`) in the Aurora resource/file I/O subsystem (`Resource_Scripting.cpp`, interacting with `exofile.cpp`). Ensures any in-flight asynchronous read on the backing `CExoFile` finishes before callers consume the loaded buffer.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): `CExoAsyncFileRequest` (or `CExoResFile` async request wrapper) instance:
 *   - `+0x18` (`CExoFile* m_pFile`): underlying Aurora file handle.
 *   - `+0x20` (`int m_bAsyncReadCompleted`): non-zero once the async read has completed.
 *   - `+0x2C` (`int m_bAsyncReadPending`): non-zero while an async read request is currently in flight.
 * 
 * Algorithm & Side Effects:
 * Checks if an async read is pending (`m_bAsyncReadPending != 0`) and not yet completed (`m_bAsyncReadCompleted == 0`). When both hold, calls `CExoFile::ReadAsyncComplete(1)` (0x0065B930, blocking wait), clears `m_bAsyncReadPending` (`+0x2C`) to `0`, and sets `m_bAsyncReadCompleted` (`+0x20`) to `1`. Always returns `1`.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) preserves `this` in `esi`, short-circuits both flag checks directly to the `mov eax, 1; pop esi; ret` epilogue, and emits direct immediate memory stores (`mov DWORD PTR [esi+0x2C], 0` and `mov DWORD PTR [esi+0x20], 1`) after the call.
 */

#include "je_common.h"

class CExoFile {
public:
    int ReadAsyncComplete(int bWait);
};

class CExoAsyncFileRequest {
public:
    unsigned char m_pad00[0x18];
    CExoFile* m_pFile;
    uint32_t m_nReserved1C;
    int m_bAsyncReadCompleted;
    uint32_t m_nReserved24;
    uint32_t m_nReserved28;
    int m_bAsyncReadPending;

    int WaitForAsyncRead();
};

int CExoAsyncFileRequest::WaitForAsyncRead() {
    if (m_bAsyncReadPending && !m_bAsyncReadCompleted) {
        m_pFile->ReadAsyncComplete(1);
        m_bAsyncReadPending = 0;
        m_bAsyncReadCompleted = 1;
    }
    return 1;
}
