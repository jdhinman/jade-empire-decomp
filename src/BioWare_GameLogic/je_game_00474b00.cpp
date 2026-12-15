// Function: je_game_00474b00
// Address:  0x00474b00 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:12:44.383Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00474b00
/*
 * Notes:
 * CFSM::FindEvent (VA 0x00474b00, 68 bytes, BioWare_GameLogic.cpp / fsm.cpp) is a __thiscall linear search method on BioWare's Finite State Machine class CFSM (referenced alongside ".\fsm.cpp" in neighboring CFSM::GetPrevState at 0x00474a16, and called by CArtPlaceable::Use at 0x004a9676 to resolve placeable transition events).
 * 
 * Parameters & Layout:
 * - Implicit `this` pointer in ECX (`CFSM*`).
 * - `const char* szName` (`[esp+0x4]`): event name string to look up (compared up to 24 characters).
 * - `+0x04` (`int m_nNumStates`), `+0x08` (`int m_nNumEvents`), `+0x10` (`CFSMEntry* m_pStates`), `+0x14` (`CFSMEntry* m_pEvents`, 24-byte fixed-width name entries).
 * - Returns the 0-based event index in EAX, or `-1` if no matching event exists.
 * 
 * Algorithm & Codegen:
 * Initializes `int i = 0` (`esi`) and `int nIndex = -1` (`ebx`) in that exact order, then loops `while (nIndex == -1 && i < m_nNumEvents)`, calling `_strnicmp(szName, m_pEvents[i].m_szName, 24)` (`0x6b2c80`) with a strength-reduced byte offset (`edi += 0x18`). When `_strnicmp` returns 0, `nIndex` is assigned `i` and the loop exits at the bottom check (`cmp ebx, -1; je`). Compiled under MSVC 7.1 `/O2 /G7`, emitting `add esi, 0x1` instead of `inc esi` and a 3-byte `lea ecx, [ecx+0x0]` loop-alignment NOP.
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

    int FindEvent(const char* szName);
};

int CFSM::FindEvent(const char* szName) {
    int i = 0;
    int nIndex = -1;
    while (nIndex == -1 && i < m_nNumEvents) {
        if (_strnicmp(szName, m_pEvents[i].m_szName, 24) == 0) {
            nIndex = i;
        }
        i++;
    }
    return nIndex;
}
