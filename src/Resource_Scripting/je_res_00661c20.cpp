// Function: je_res_00661c20
// Address:  0x00661c20 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:39:25.167Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00661c20
/*
 * Notes:
 * CResFile::ReadDefaultHeader (0x00661c20, 18 B) is a null-guarded resource wrapper that forwards a default-flag (`0`) call to an underlying stream/handler object stored at offset +0x18, returning 0 if the stream pointer is null.
 * 
 * Parameters & struct layout:
 * - `__thiscall` taking no arguments and returning `int` (`this` in `ecx`, `ret` with 0 stack cleanup).
 * - `CResFile`: holds `CResStream* m_pStream` at offset `+0x18`.
 * - `CResStream::ReadHeader(int)` (`0x0065b930`): `__thiscall` returning `int` and taking a single `int` parameter (callee cleans 4 bytes).
 * 
 * Algorithm & side effects:
 * 1. Loads `ecx = m_pStream` (`mov ecx, DWORD PTR [ecx+0x18]`) and tests `ecx != NULL`.
 * 2. If null, returns `0` (`xor eax, eax; ret`).
 * 3. If non-null, pushes `0` and calls `CResStream::ReadHeader(0)`, propagating its integer return value in `eax`.
 * 
 * Codegen notes:
 * Checking `m_pStream == 0` with an early `return 0` produces the exact `test ecx, ecx; jne; xor eax, eax; ret; push 0; call; ret` 18-byte layout under MSVC 7.1 `/O2`.
 */

struct CResStream {
    int ReadHeader(int nFlags);
};

struct CResFile {
    unsigned char m_pad00[0x18];
    CResStream* m_pStream; // +0x18

    int ReadDefaultHeader();
};

int CResFile::ReadDefaultHeader() {
    if (m_pStream == 0) {
        return 0;
    }
    return m_pStream->ReadHeader(0);
}
