// Function: je_game_00474b50
// Address:  0x00474b50 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:13:16.202Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00474b50
/*
 * Notes:
 * CFSM::FindState (VA 0x00474b50, 68 bytes, BioWare_GameLogic.cpp / fsm.cpp) is the sister __thiscall lookup method to CFSM::FindEvent (0x00474b00) on BioWare's Finite State Machine class CFSM (implemented in ".\fsm.cpp"). Whereas FindEvent searches the event table at `+0x14` bounded by `+0x08`, FindState searches the state table at `+0x10` bounded by `+0x04` (called e.g. from CArtPlaceable logic at 0x004a9c80).
 * 
 * Parameters & Layout:
 * - Implicit `this` pointer in ECX (`CFSM*`).
 * - `const char* szName` (`[esp+0x4]`): state name string to search for (compared up to 24 characters).
 * - `+0x04` (`int m_nNumStates`), `+0x08` (`int m_nNumEvents`), `+0x10` (`CFSMEntry* m_pStates`, array of 24-byte name entries), `+0x14` (`CFSMEntry* m_pEvents`).
 * - Returns the 0-based state index in EAX, or `-1` if no matching state is found.
 * 
 * Algorithm & Codegen:
 * Initializes `int i = 0` (`esi`) before `int nIndex = -1` (`ebx`) to match the exact prologue sequence (`xor esi, esi; or ebx, -1; mov ebp, ecx; xor edi, edi`), then iterates `while (nIndex == -1 && i < m_nNumStates)`, comparing each 24-byte state name via `_strnicmp(szName, m_pStates[i].m_szName, 24)` (`0x6b2c80`) with a strength-reduced stride (`edi += 0x18`). Compiled under MSVC 7.1 `/O2 /G7`, producing `add esi, 0x1` and the 3-byte `lea ecx, [ecx+0x0]` loop-alignment NOP.
 */

#include "je_common.h"

extern "C" int _strnicmp(const char* s1, const char* s2, size_t n);

struct CFSMEntry {
    char m_szName[24];
};

class CFSM {
public:
    unsigned char m_pad00[0x04];
    int m_nNumStates;
    int m_nNumEvents;
    unsigned char m_pad0C[0x04];
    CFSMEntry* m_pStates;
    CFSMEntry* m_pEvents;

    int FindState(const char* szName);
};

int CFSM::FindState(const char* szName) {
    int i = 0;
    int nIndex = -1;
    while (nIndex == -1 && i < m_nNumStates) {
        if (_strnicmp(szName, m_pStates[i].m_szName, 24) == 0) {
            nIndex = i;
        }
        i++;
    }
    return nIndex;
}
