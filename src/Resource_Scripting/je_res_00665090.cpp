// Function: je_res_00665090
// Address:  0x00665090 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:11:03.022Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00665090
/*
 * Notes:
 * Subsystem & Role:
 * `CResourceFileReader::Open` (`Resource_Scripting.cpp`, VA `0x00665090`, 50 bytes) is a `__thiscall` file-opening method on a resource/script reader object (called from `0x00663f80`) that resets any previously open state and opens a file in binary read mode via the C runtime `fopen`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, preserved in `esi`): `CResourceFileReader*` instance.
 *   - `+0x00`: `const char* m_pszFilename` — pointer to the filename string, updated only when `fopen` succeeds.
 *   - `+0x04`: `void* m_pFile` — `FILE*` handle returned by `fopen` (`0x006b2b00`).
 * - `const char* pszFilename` (`[esp+0x4]`, saved in `edi`): null-terminated path passed to `fopen(pszFilename, "rb")` (mode string `"rb"` at `0x006e2b48`).
 * 
 * Algorithm & Edge Cases:
 * 1. Calls `Close()` (`0x00664ed0`) to release any previously open stream/buffers on `this`.
 * 2. Invokes `fopen(pszFilename, "rb")` and stores the resulting handle in `m_pFile`.
 * 3. If `m_pFile` is non-null, stores `pszFilename` in `m_pszFilename` (shallow pointer copy; caller owns the string lifetime). If `fopen` fails, `m_pszFilename` is left unmodified by this routine.
 * 4. Returns `1` if `m_pFile != 0`, or `0` on failure (`ret 0x4`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 (`/O2`) keeps the `fopen` return value live in `eax` across the conditional store to `[esi]`, then materializes `m_pFile != 0` as `xor ecx, ecx; test eax, eax; setne cl; pop edi; pop esi; mov eax, ecx; ret 0x4`.
 */

#include "je_common.h"

extern "C" void* __cdecl fopen(const char* pszFilename, const char* pszMode);

class CResourceFileReader {
public:
    const char* m_pszFilename;
    void* m_pFile;

    void Close();
    int Open(const char* pszFilename);
};

int CResourceFileReader::Open(const char* pszFilename) {
    Close();
    m_pFile = fopen(pszFilename, "rb");
    if (m_pFile != 0) {
        m_pszFilename = pszFilename;
    }
    return m_pFile != 0;
}
