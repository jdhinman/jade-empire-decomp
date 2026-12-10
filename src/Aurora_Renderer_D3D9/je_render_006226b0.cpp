// Function: je_render_006226b0
// Address:  0x006226b0 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:48:51.427Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006226b0
/*
 * Notes:
 * CStdBasicString::Erase (0x006226b0, 115 B) in Aurora_Renderer_D3D9.cpp is the MSVC 7.1 Dinkumware std::basic_string<char>::erase(size_type _Off, size_type _Count) template instantiation, removing up to nCount characters starting at offset nOff while preserving small-string optimization (SSO) buffer invariants.
 * 
 * Parameters & Key Struct Layout (MSVC 7.1 std::string, 28 bytes):
 * - this (ECX -> ESI): CStdBasicString* instance.
 * - nOff (unsigned int, [esp+4] -> EBP): starting character offset.
 * - nCount (unsigned int, [esp+8] -> EDI): number of characters to erase.
 * - +0x00 (int): allocator base pad; +0x04 (union m_bx): 16-byte inline char buffer m_szBuf[16] or heap char* m_pPtr; +0x14 (unsigned int m_nSize): current string length; +0x18 (unsigned int m_nRes): reserved capacity (>= 16 indicates heap pointer, < 16 indicates inline SSO buffer).
 * 
 * Algorithm & Side Effects:
 * - If m_nSize < nOff, invokes std::_String_base::_Xran() (0x006c15d7) to throw std::out_of_range.
 * - Clamps nCount to m_nSize - nOff if the requested count exceeds remaining characters.
 * - If nCount > 0, resolves the active data pointer via MyPtr() (checking m_nRes >= 0x10), calls memmove (0x006b3d80) to shift m_nSize - nOff - nCount trailing bytes left from (ptr + nOff + nCount) to (ptr + nOff), decrements m_nSize by nCount, and writes the NUL terminator at MyPtr()[nNewSize].
 * - Returns *this in EAX.
 * 
 * Compiler Codegen & Modding Notes:
 * - Matching the exact Dinkumware layout (allocator pad + 16-byte SSO union + m_nSize + m_nRes) and inline MyPtr() helper reproduces all 51 instructions including shrink-wrapped push ebx and three inline SSO checks byte-for-byte on first attempt.
 * - Useful for symbolication and debugging of STL string manipulation in renderer shader/material path utilities.
 */

extern "C" void* __cdecl memmove(void* dst, const void* src, unsigned int count);
extern "C" void __cdecl ThrowStringOutOfRange();

class CStdBasicString {
public:
    int m_nAllocatorPad;
    union {
        char m_szBuf[16];
        char* m_pPtr;
    } m_bx;
    unsigned int m_nSize;
    unsigned int m_nRes;

    char* MyPtr() {
        return (m_nRes >= 16) ? m_bx.m_pPtr : m_bx.m_szBuf;
    }

    CStdBasicString& Erase(unsigned int nOff, unsigned int nCount);
};

CStdBasicString& CStdBasicString::Erase(unsigned int nOff, unsigned int nCount) {
    if (m_nSize < nOff) {
        ThrowStringOutOfRange();
    }
    if (m_nSize - nOff < nCount) {
        nCount = m_nSize - nOff;
    }
    if (0 < nCount) {
        memmove(MyPtr() + nOff, MyPtr() + nOff + nCount, m_nSize - nOff - nCount);
        unsigned int nNewSize = m_nSize - nCount;
        m_nSize = nNewSize;
        MyPtr()[nNewSize] = '\0';
    }
    return *this;
}
