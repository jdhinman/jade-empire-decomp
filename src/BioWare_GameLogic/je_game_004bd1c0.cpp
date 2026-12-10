// Function: je_game_004bd1c0
// Address:  0x004bd1c0 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:06:58.453Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004bd1c0
/*
 * Notes:
 * Subsystem: Creature Combat Style Management (BioWare_GameLogic.cpp / `.\ccreature.cpp` line 0x2684).
 * Role: Returns the integer style identifier (`m_nStyleId`) of the creature's currently selected combat style, clamping any negative style index to `0` and firing debug assertions if the creature's style list is empty or the index is out of bounds.
 * 
 * Parameters & Key Struct Offsets (`CCreature*` in `ecx`):
 * - `+0x464`: `CExoArrayList<CCombatStyleEntry*> m_aStyles`:
 *   - `+0x464`: `int m_nNum` (number of known combat styles).
 *   - `+0x468`: `int m_nAlloc`.
 *   - `+0x46c`: `CCombatStyleEntry** m_pElements` (each entry starts with `int m_nStyleId` at `+0x00`).
 * - `+0x584`: `int m_nCurrentStyleIndex` (active index into `m_aStyles`; clamped to `0` if `< 0`).
 * - Global `g_pExoBase` (`0x76c588`) -> `m_pDebug` (`+0x08`): debug reporter whose `Assert(line, file, msg)` (`0x6531f0`) logs failed assertions.
 * 
 * Algorithm & Assertions:
 * First clamps `m_nCurrentStyleIndex < 0` to `0`. Next verifies `m_aStyles.m_nNum > 0`, otherwise invoking `g_pExoBase->m_pDebug->Assert(0x2684, ".\\ccreature.cpp", "This creature knows no styles.")`. Finally indexes `m_aStyles[m_nCurrentStyleIndex]` through the bounds-checked `CExoArrayList::operator[]` (which asserts `0 <= nIndex < m_nNum` at line `0x72b` of `c:\backup\bioware\jadepc\commoninclude\exobase.h` with null message) and returns `m_pElements[nIndex]->m_nStyleId`. Modders adding custom martial arts styles should ensure newly spawned creatures populate `+0x464` before combat AI queries `GetCurrentStyleId`.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;              // +0x8
};

extern CExoBase* g_pExoBase;

struct CCombatStyleEntry {
    int m_nStyleId;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;                       // +0x0
    int m_nAlloc;                     // +0x4
    T* m_pElements;                   // +0x8

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CCreature {
public:
    unsigned char m_pad00[0x464];
    CExoArrayList<CCombatStyleEntry*> m_aStyles; // +0x464 (m_nNum +0x464, m_pElements +0x46c)
    unsigned char m_pad470[0x114];
    int m_nCurrentStyleIndex;         // +0x584

    int GetCurrentStyleId();
};

int CCreature::GetCurrentStyleId() {
    if (m_nCurrentStyleIndex < 0) {
        m_nCurrentStyleIndex = 0;
    }
    if (m_aStyles.m_nNum <= 0) {
        g_pExoBase->m_pDebug->Assert(0x2684, ".\\ccreature.cpp", "This creature knows no styles.");
    }
    return m_aStyles[m_nCurrentStyleIndex]->m_nStyleId;
}
