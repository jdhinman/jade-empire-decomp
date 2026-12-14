// Function: je_crt_004e4b90
// Address:  0x004e4b90 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:00:50.070Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e4b90
/*
 * Notes:
 * Subsystem & Role:
 * Aurora gameplay limit/tracker check method (`CCooldownTracker::HasExceededLimit`). Scans the object's bounds-checked array of 16-byte entry records at offset `+0x44` and returns `1` as soon as any entry's current value (`+0x04`) exceeds its limit (`+0x08`), or `0` if all entries are within bounds.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `esi`): `CCooldownTracker` instance.
 *   - `+0x44`: `CEntryLimitArray m_aEntries` (`m_nNum` at `+0x44`, `m_nArraySize` at `+0x48`, `SEntryLimit* m_pElement` at `+0x4C`).
 * - `SEntryLimit` (16 bytes): `m_nId` at `+0x00`, `m_nCurrent` at `+0x04`, `m_nLimit` at `+0x08`, `m_nFlags` at `+0x0C`.
 * - `g_pExoBase` (`0x76C588`): `m_pAssertHandler` at `+0x08` (`ReportAssertionFailure` at `0x6531F0`).
 * 
 * Algorithm & Side Effects:
 * 1. Loops `i` from `0` to `m_aEntries.m_nNum - 1`.
 * 2. Evaluates `m_aEntries[i].m_nCurrent > m_aEntries[i].m_nLimit` using the bounds-checked `operator[]`, which validates `0 <= i < m_nNum` before each element access (reporting line `0x72B` of `exobase.h` on failure).
 * 3. Returns `1` immediately on the first entry where `m_nCurrent > m_nLimit`; otherwise returns `0`.
 * 
 * Compiler Codegen Details:
 * - MSVC strength-reduces `i * 16` into `ebx` (`add ebx, 0x10` per iteration alongside `add edi, 1`), tests `ebx < 0` (`test ebx, ebx; jl`) as the sign-equivalent of `i < 0` in both inlined `operator[]` checks, and compares `[eax+ebx+4]` against `[edx+ebx+8]`.
 */

class CAssertHandler {
public:
    void ReportAssertionFailure(int nLine, const char* pszFile, const char* pszMsg);
};

struct CExoBaseSystem {
    unsigned char m_pad00[0x08];
    CAssertHandler* m_pAssertHandler;
};

extern CExoBaseSystem* g_pExoBase;

struct SEntryLimit {
    int m_nId;
    int m_nCurrent;
    int m_nLimit;
    int m_nFlags;
};

class CEntryLimitArray {
public:
    int m_nNum;
    int m_nArraySize;
    SEntryLimit* m_pElement;

    SEntryLimit& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pAssertHandler->ReportAssertionFailure(
                0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

class CCooldownTracker {
public:
    unsigned char m_pad00[0x44];
    CEntryLimitArray m_aEntries;

    int HasExceededLimit();
};

int CCooldownTracker::HasExceededLimit() {
    for (int i = 0; i < m_aEntries.m_nNum; i++) {
        if (m_aEntries[i].m_nCurrent > m_aEntries[i].m_nLimit) {
            return 1;
        }
    }
    return 0;
}
