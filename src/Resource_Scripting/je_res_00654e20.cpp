// Function: je_res_00654e20
// Address:  0x00654e20 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:02:45.947Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00654e20
/*
 * Notes:
 * CExoResRef::CopyToString (CResRef::CopyToString in Aurora's resource/scripting core, Resource_Scripting.cpp) converts a fixed-length 16-byte resource reference (char m_resRef[16], which is not guaranteed to be NUL-terminated when all 16 characters are populated) into a heap-backed CExoString via __thiscall (this in ECX, single CExoString& parameter on the stack cleaned with ret 4).
 * 
 * Algorithm and codegen:
 * - Allocates a 17-byte stack buffer (char szBuffer[17]) inside a 0x18-byte stack frame (20 bytes padded for szBuffer plus 4 bytes for the MSVC 7.1 /GS security cookie at [esp+0x14]).
 * - Copies all 16 bytes of m_resRef into szBuffer using intrinsic memcpy, which MSVC 7.1 (/O2 /Oi) lowers into four interleaved 32-bit dword loads from [ecx+0x0..0xc] and four dword stores to [esp+0x0..0xc].
 * - Explicitly writes a NUL terminator at szBuffer[16] (mov BYTE PTR [esp+0x14], 0x0 after pushing the buffer pointer) so 16-character resrefs never read past the end of the array.
 * - Assigns the NUL-terminated C string into the destination CExoString via CExoString::operator=(const char*) at 0x006537b0 (which computes strlen, reallocates m_sString if m_nBufferLength is insufficient, and copies the text).
 * - Validates the stack cookie via __security_check_cookie (0x006b2a40) before releasing the 0x18-byte frame and returning.
 * 
 * Edge cases and invariants:
 * - Embedded NUL bytes inside m_resRef naturally terminate the resulting CExoString early during operator='s strlen scan, while full 16-byte resrefs are safely bounded by szBuffer[16] = '\0'.
 * - The source CResRef is read-only and unmodified; only the target CExoString's buffer is updated.
 */

#include "je_common.h"

extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned int nBytes);

class CExoStringBuffer {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    CExoStringBuffer& operator=(const char* szSource);
};

class CExoResRef {
public:
    char m_resRef[16];

    void CopyToString(CExoStringBuffer& sTarget) const;
};

void CExoResRef::CopyToString(CExoStringBuffer& sTarget) const {
    char szBuffer[17];
    memcpy(szBuffer, m_resRef, 16);
    szBuffer[16] = '\0';
    sTarget = szBuffer;
}
