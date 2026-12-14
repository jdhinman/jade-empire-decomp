// Function: je_game_00409640
// Address:  0x00409640 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:40:11.640Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00409640
/*
 * Notes:
 * CSaveGameFilter::IsSaveNamePrefixMatch (BioWare_GameLogic.cpp, VA 0x00409640, 35 bytes) tests whether the string held by a `CExoString` starts with the 4-character prefix `"Msav"`, returning `1` on match and `0` otherwise.
 * 
 * Role & Subsystem:
 * Belongs to the Jade Empire save-game / module management subsystem (`BioWare_GameLogic.cpp`). Used to identify save-game directory or file identifiers carrying the `"Msav"` prefix (master/module save prefix).
 * 
 * Parameters & Return Value:
 * - `this` (ECX, unused): pointer to the owning filter/manager object.
 * - `pName` (`[esp+0x4]`, 4 bytes, callee-cleaned via `ret 0x4`): pointer to a `CExoString` whose underlying C-string is queried via `CExoString::CStr()` (`0x00653f10`).
 * - Returns `int` in EAX: `1` if the first 4 characters match `"Msav"` (via CRT `_strnicmp` / `strncmp` at `0x006c165e`), `0` otherwise.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `pName` into ECX, pushes `4` and `"Msav"` (0x006e2918), and calls `pName->CStr()` (`0x00653f10`).
 * 2. Pushes the returned `const char*` and calls `_strnicmp(pName->CStr(), "Msav", 4)` (`0x006c165e`), then cleans the 12-byte cdecl frame (`add esp, 0xc`).
 * 3. Converts `result == 0` into `1` and non-zero into `0`, returning with `ret 0x4`. Pure read-only predicate.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. Interleaves pushing the constant arguments `4` and `"Msav"` before calling `CStr()`, then emits the branchless `neg eax; sbb eax, eax; add eax, 1` idiom for `eax == 0`.
 */

extern "C" int _strnicmp(const char* pszA, const char* pszB, unsigned int nCount);

class CExoStringRef {
public:
    const char* CStr();
};

class CSaveGameFilter {
public:
    int IsSaveNamePrefixMatch(CExoStringRef* pName);
};

int CSaveGameFilter::IsSaveNamePrefixMatch(CExoStringRef* pName) {
    return _strnicmp(pName->CStr(), "Msav", 4) == 0;
}
