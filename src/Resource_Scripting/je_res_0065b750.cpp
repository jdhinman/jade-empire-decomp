// Function: je_res_0065b750
// Address:  0x0065b750 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:17:07.542Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065b750
/*
 * Notes:
 * Subsystem: Aurora Engine Low-Level File I/O (Resource_Scripting.cpp / `.\exofile.cpp` line 0x2b6).
 * Role: Reads up to `nSize * nCount` bytes synchronously from an open Win32 file handle owned by `CExoFile` into a caller-supplied buffer, returning the exact byte count read or `0` on invalid handle, unsupported async mode, or OS read failure.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CExoFile*` in `ecx`):
 *   - `+0x04`: `void* m_hFile` (Win32 `HANDLE`; `-1` / `INVALID_HANDLE_VALUE` returns `0`).
 *   - `+0x0c`: `int m_bAsyncMode` (if non-zero, fires assertion `0x2b6` in `.\exofile.cpp`: `"CExoFile::Read() Aynchronous reading not implemented for partial file reading"` and returns `0`).
 *   - `+0x10`: `CExoFileError m_errorState` (`RecordLastError()` at `0x653f10` invoked when `ReadFile` fails).
 * - `pBuffer`, `nSize`, `nCount`: destination buffer, element size, and element count (`ret 0xc`).
 * 
 * Algorithm & Side Effects:
 * Validates `m_hFile != INVALID_HANDLE_VALUE` and `!m_bAsyncMode`. Multiplies `nSize * nCount` and invokes imported Win32 `ReadFile(m_hFile, pBuffer, nSize * nCount, &nBytesRead, NULL)` (`0x6e1178`). On failure (`0`), records the error state via `m_errorState.RecordLastError()` and returns `0`; on success, returns `nBytesRead` (not element count, unlike ANSI `fread`). Modders hooking asset loading can intercept `CExoFile::Read` to redirect or patch loose resource streams.
 */

extern "C" __declspec(dllimport) int __stdcall ReadFile(void* hFile, void* lpBuffer, unsigned long nNumberOfBytesToRead,
                                                         unsigned long* lpNumberOfBytesRead, void* lpOverlapped);

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoFileError {
public:
    void RecordLastError();
};

class CExoFile {
public:
    unsigned char m_pad00[0x4];
    void* m_hFile;                    // +0x4
    unsigned char m_pad08[0x4];
    int m_bAsyncMode;                 // +0xc
    CExoFileError m_errorState;       // +0x10

    unsigned long Read(void* pBuffer, unsigned long nSize, unsigned long nCount);
};

unsigned long CExoFile::Read(void* pBuffer, unsigned long nSize, unsigned long nCount) {
    if (m_hFile == (void*)-1) {
        return 0;
    }
    if (m_bAsyncMode != 0) {
        g_pExoBase->m_pDebug->Assert(0x2b6, ".\\exofile.cpp",
            "CExoFile::Read() Aynchronous reading not implemented for partial file reading");
        return 0;
    }
    unsigned long nBytesRead = 0;
    if (!ReadFile(m_hFile, pBuffer, nSize * nCount, &nBytesRead, 0)) {
        m_errorState.RecordLastError();
        return 0;
    }
    return nBytesRead;
}
