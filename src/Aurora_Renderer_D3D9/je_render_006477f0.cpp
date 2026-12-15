// Function: je_render_006477f0
// Address:  0x006477f0 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:51:32.717Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006477f0
/*
 * Notes:
 * CAuroraFontManager::FindFont (Aurora_Renderer_D3D9.cpp) performs a case-insensitive linear search through the font manager's registered font name table and returns the matching slot index or `-1` if not found.
 * 
 * Parameters and layout:
 * - Implicit `this` in `ECX` (`__thiscall`, 1 stack arg `const char* szFontName`, callee cleans 4 bytes via `ret 4`).
 * - `this+0x40` (`char m_aFontNames[8][16]`): fixed-stride 16-byte (`0x10`) array of null-terminated font names.
 * - `this+0xc0` (`int m_nFontCount`): number of active font entries registered in the manager (also used by `GetFont` and `GetFontName`).
 * 
 * Algorithm and side effects:
 * 1. Iterates `i` from `0` while `i < m_nFontCount`.
 * 2. Compares `m_aFontNames[i]` against `szFontName` via CRT `_stricmp`.
 * 3. Returns `i` in `EAX` on the first zero result; otherwise returns `-1` (`0xffffffff`). Read-only with no state mutations.
 * 
 * Edge cases and codegen:
 * - Returns `-1` immediately if `m_nFontCount <= 0`; assumes `szFontName` is non-null when `m_nFontCount > 0`.
 * - MSVC 7.1 (`/O2 /G7`) saves `ebx`/`ebp`/`esi`/`edi`, keeps `this` in `ebx`, index `i` in `esi`, `szFontName` in `ebp`, and strength-reduces `&m_aFontNames[i]` into `edi` (`add edi, 0x10`, `add esi, 1`), reloading `m_nFontCount` each iteration because `_stricmp` is an external call.
 */

#include "je_common.h"

extern "C" int __cdecl _stricmp(const char* s1, const char* s2);

class CAuroraFontManager {
public:
    unsigned char m_pad00[0x40];
    char m_aFontNames[8][16];
    int m_nFontCount;

    int FindFont(const char* szFontName);
};

int CAuroraFontManager::FindFont(const char* szFontName) {
    for (int i = 0; i < m_nFontCount; ++i) {
        if (_stricmp(m_aFontNames[i], szFontName) == 0) {
            return i;
        }
    }
    return -1;
}
