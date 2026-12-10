// Function: je_game_006540c0
// Address:  0x006540c0 (276 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:53:52.101Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006540c0
/*
 * Notes:
 * CAuroraString::InsertOverwrite (CExoString splice/overwrite helper) replaces a substring starting at byte index `nPos` with `sInsert` inside a freshly allocated heap buffer and frees the previous string buffer.
 * 
 * Parameters and struct layout:
 * - `this` (`CAuroraString*`, ECX): Aurora string wrapper holding `char* m_sString` at `+0x00` and `uint32_t m_nBufferLength` at `+0x04`.
 * - `sInsert` (`const CAuroraString&`, stack arg 1): source string whose contents are spliced into `this`.
 * - `nPos` (`int32_t`, stack arg 2): zero-based character offset in `this->m_sString` where `sInsert` begins.
 * 
 * Algorithm and side effects:
 * 1. Returns immediately if `sInsert.m_sString` is null.
 * 2. Computes `nInsertLen = strlen(sInsert.m_sString)` and `nThisLen = m_sString ? strlen(m_sString) : 0`.
 * 3. Returns early if `nInsertLen == 0`, `nPos < 0`, or `nThisLen <= (uint32_t)nPos`.
 * 4. Allocates `sNew = new char[nThisLen + nInsertLen + 1]` via `operator new[]`, sets `sNew[0] = '\0'`, saves `sOld = m_sString`, and installs `m_sString = sNew`.
 * 5. Copies the prefix `sOld[0..nPos-1]` via `strncpy(m_sString, sOld, nPos)` if `sOld` is non-null, null-terminates `m_sString[nPos] = '\0'`, appends `sInsert.m_sString` via `strcat`, and appends the remainder `sOld + nInsertLen + nPos` via a second `strcat` (skipping `nInsertLen` characters of the old buffer).
 * 6. Frees `sOld` with `delete[] sOld` if non-null. Note that `m_nBufferLength` is not updated by this helper, and callers must ensure `nPos + nInsertLen <= nThisLen` so the tail pointer does not read past the old terminator.
 * 
 * Compiler codegen notes:
 * - Writing `nThisLen <= (uint32_t)nPos` produces `cmp eax, ebx; jbe` matching the target's exact operand order.
 * - Under `/O2 /Oi`, MSVC 7.1 inlines both `strlen` and both `strcat` calls (emitting `rep movsd` / `rep movsb`) while calling the CRT `strncpy` function directly, and overlays `sOld` onto the dead `sInsert` parameter slot (`[esp+0x18]`).
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

extern "C" {
    unsigned int __cdecl strlen(const char* s);
    char* __cdecl strcat(char* dst, const char* src);
    char* __cdecl strncpy(char* dst, const char* src, unsigned int count);
}

class CAuroraString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    void InsertOverwrite(const CAuroraString& sInsert, int32_t nPos);
};

void CAuroraString::InsertOverwrite(const CAuroraString& sInsert, int32_t nPos) {
    if (!sInsert.m_sString) {
        return;
    }

    uint32_t nInsertLen = (uint32_t)strlen(sInsert.m_sString);
    uint32_t nThisLen = m_sString ? (uint32_t)strlen(m_sString) : 0;

    if (nInsertLen == 0) {
        return;
    }
    if (nPos < 0 || nThisLen <= (uint32_t)nPos) {
        return;
    }

    char* sNew = new char[nThisLen + nInsertLen + 1];
    sNew[0] = '\0';
    char* sOld = m_sString;
    m_sString = sNew;

    if (sOld) {
        strncpy(m_sString, sOld, nPos);
    }
    m_sString[nPos] = '\0';
    strcat(m_sString, sInsert.m_sString);
    strcat(m_sString, sOld + nInsertLen + nPos);

    if (sOld) {
        delete[] sOld;
    }
}
