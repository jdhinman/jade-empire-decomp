// Function: je_crt_00653f10
// Address:  0x00653f10 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:45:18.596Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653f10
/*
 * Notes:
 * CExoString::CStr returns a guaranteed non-null C-string pointer for a BioWare Aurora Engine CExoString object.
 * 
 * Parameters and key fields:
 * - this (ecx): pointer to the const CExoString instance.
 * - this+0x00 (m_sString): heap-allocated null-terminated char* buffer, which may be NULL for an empty or default-constructed CExoString.
 * 
 * Algorithm and side effects:
 * Loads m_sString into eax and tests whether it is non-null. If non-null, returns the buffer pointer directly; if NULL, substitutes a pointer to a static empty string literal ("") in .rdata so callers can safely pass the result to standard C string functions without null-checking.
 * 
 * Compiler codegen notes:
 * Compiles under MSVC 7.1 /O2 /Oy __thiscall to five instructions (mov eax,[ecx]; test eax,eax; jne done; mov eax,<empty_str>; ret), totaling 12 bytes with zero stack usage.
 */

struct CTextBuffer {
    char* m_sString;

    const char* CStr() const;
};

const char* CTextBuffer::CStr() const {
    return (m_sString != 0) ? m_sString : "";
}
