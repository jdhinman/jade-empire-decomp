// Function: je_crt_00653650
// Address:  0x00653650 (169 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:19:35.058Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653650
/*
 * Notes:
 * CExoString::CExoString(int nValue) (VA 0x00653650, 169 bytes) is the integer-formatting constructor for BioWare Aurora's CExoString in Engine_Runtime_CRT.cpp.
 * 
 * Object Layout (12 bytes):
 * - +0x00: char* m_sString (heap-allocated NUL-terminated ASCII string, or NULL on budget overflow)
 * - +0x04: int m_nBufferLength (allocated byte count including NUL terminator, or 0 on failure)
 * - +0x08: int m_nAllocTag (memory tracker tag captured at construction time, or -1)
 * 
 * Algorithm & Side Effects:
 * 1. Initializes m_nAllocTag: if g_nExoMemTrackActive (0x007ee6bc) == 1, consumes g_nExoMemTrackTag (0x00769d5c) and resets the flag to 0; otherwise stores -1.
 * 2. Formats nValue into a 36-byte stack buffer via sprintf(sBuffer, "%i", nValue) and stores length + 1 in m_nBufferLength.
 * 3. Checks remaining string heap budget (0x12c0000 - g_nExoStringAllocatedBytes >= m_nBufferLength, ~18.75 MiB cap against 0x007ee6b4). If space suffices, allocates m_sString via operator new[] and copies sBuffer with intrinsic memcpy; otherwise zeros m_nBufferLength and m_sString.
 * 
 * Compiler Notes:
 * MSVC 7.1 (/O2 /GS) emits a 0x28-byte frame (36-byte buffer + 4-byte cookie) and returns this in eax (__thiscall, ret 0x4). Unifying m_nAllocTag via an inline helper in the initializer list aligns the shared store and scratch register phase.
 */

#include <string.h>

extern "C" int sprintf(char* pDest, const char* pFormat, ...);

extern int g_nExoMemTrackActive;
extern int g_nExoMemTrackTag;
extern int g_nExoStringAllocatedBytes;

inline int GetNextExoAllocTag() {
    if (g_nExoMemTrackActive == 1) {
        int nTag = g_nExoMemTrackTag;
        g_nExoMemTrackActive = 0;
        return nTag;
    }
    return -1;
}

class CExoString {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nAllocTag;

    CExoString(int nValue);
};

CExoString::CExoString(int nValue) : m_nAllocTag(GetNextExoAllocTag()) {
    char sBuffer[36];
    m_nBufferLength = sprintf(sBuffer, "%i", nValue) + 1;
    if (0x12c0000 - g_nExoStringAllocatedBytes >= m_nBufferLength) {
        m_sString = new char[m_nBufferLength];
        memcpy(m_sString, sBuffer, m_nBufferLength);
    } else {
        m_nBufferLength = 0;
        m_sString = 0;
    }
}
