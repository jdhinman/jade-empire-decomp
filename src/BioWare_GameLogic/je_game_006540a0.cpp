// Function: je_game_006540a0
// Address:  0x006540a0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:27:13.422Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006540a0
/*
 * Notes:
 * Role & Subsystem:
 * String length accessor method (BioWare Aurora engine CExoString::GetLength, modeled here as CGameString::GetLength) in the core engine string utility subsystem (BioWare_GameLogic.cpp). Widely called across game logic, AI, and runtime helpers whenever a heap-backed engine string's character length is required.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Const pointer to the Aurora string object.
 *   - Offset +0x00 (m_sString): Pointer to the null-terminated heap-allocated char buffer, or NULL for an uninitialized/empty string.
 *   - Offset +0x04 (m_nBufferLength): Allocated capacity in bytes (not read by this method).
 * 
 * Algorithm & Side Effects:
 * Pure read-only query with no side effects. Loads m_sString from [ECX]. If the buffer pointer is non-null, scans forward until the terminating NUL byte via strlen and returns the character count in EAX. If m_sString is NULL, returns 0 safely without dereferencing.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 (/O2 /Ob2 /Oi /Oy /G7). With /Oi enabled, strlen is expanded inline as a tight byte-scanning loop using lea edx,[eax+1], 7-byte loop alignment padding (lea esp,[esp+0x0]), mov cl,[eax] / add eax,1 / test cl,cl / jne, followed by sub eax,edx. The null check branches forward via je to the fallback xor eax,eax / ret epilogue.
 */

#include <string.h>

class CGameString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    int GetLength() const;
};

int CGameString::GetLength() const {
    if (m_sString != 0) {
        return (int)strlen(m_sString);
    }
    return 0;
}
