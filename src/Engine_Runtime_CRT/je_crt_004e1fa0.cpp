// Function: je_crt_004e1fa0
// Address:  0x004e1fa0 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:28:16.511Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e1fa0
/*
 * Notes:
 * Subsystem: BioWare Aurora Engine Core Containers (`CExoArrayList<CInventoryEntry>`, `exobase.h`).
 * 
 * Role: `CExoArrayList<CInventoryEntry>::Insert(const CInventoryEntry& elem, int nPos)` (`__thiscall`, 2 stack parameters) inserts an 8-byte `CInventoryEntry` element at index `nPos`, growing the list via `Add` and shifting trailing entries up by one slot.
 * 
 * Parameters & Key Struct Offsets (`CExoArrayList<CInventoryEntry>`):
 * - `this` (`ecx`, preserved in `ebx`): Target array list instance.
 *   - `+0x0`: `int m_nNum` — current element count.
 *   - `+0x4`: `int m_nAllocated` — allocated capacity.
 *   - `+0x8`: `CInventoryEntry* m_pElements` — backing array of 8-byte entries.
 * - `elem` (`[esp+0x10]`, cached in `ebp`): Const reference to the 8-byte entry to insert.
 * - `nPos` (`[esp+0x14]`, cached in `edi`): Target insertion index (`0 <= nPos <= m_nNum`).
 * 
 * Algorithm & Side Effects:
 * 1. Validates `0 <= nPos < m_nNum + 1`; if out of range, logs an assertion via `g_pExoBase->m_pDebug->AssertFailure(0x838, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)` (`0x6531f0`).
 * 2. Captures `int i = m_nNum` (`esi`) prior to appending, then calls `Add(elem)` (`0x4e17e0`) to ensure capacity and increment `m_nNum`.
 * 3. Shifts elements `[nPos .. i-1]` up by one slot in reverse order (`while (i > nPos) { m_pElements[i] = m_pElements[i - 1]; --i; }`).
 * 4. Asserts `i == nPos` (`exobase.h` line `0x840`) to catch invalid post-shift indices, then copies both dwords of `elem` into `m_pElements[nPos]`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` delays `push esi` until after the initial range check, reloads `m_pElements` inside the shift loop, and reuses the `cmp esi, edi` flags across `pop esi` directly for the `je` skipping the second assertion.
 */

struct CExoDebug {
    void AssertFailure(int nLine, const char* szFile, int bFatal);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CInventoryEntry {
    int m_nItemID;
    int m_nCount;
};

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    void Add(const T& elem);
    void Insert(const T& elem, int nPos);
};

template <typename T>
void CExoArrayList<T>::Insert(const T& elem, int nPos) {
    if (nPos < 0 || nPos >= m_nNum + 1) {
        g_pExoBase->m_pDebug->AssertFailure(
            0x838, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    int i = m_nNum;
    Add(elem);

    while (i > nPos) {
        m_pElements[i] = m_pElements[i - 1];
        --i;
    }

    if (i != nPos) {
        g_pExoBase->m_pDebug->AssertFailure(
            0x840, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    m_pElements[nPos] = elem;
}

template void CExoArrayList<CInventoryEntry>::Insert(const CInventoryEntry& elem, int nPos);
