// Function: je_game_0047a450
// Address:  0x0047a450 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:28:07.290Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a450
/*
 * Notes:
 * CGameObject::IsInOpenState checks whether a game object's current action/animation state name contains the substring "OPEN" (thiscall, 0 stack parameters, returns int32_t 1 or 0 in EAX).
 * 
 * Parameters:
 * - this (ECX): Pointer to the CGameObject instance (must have a valid non-null m_pStyleData pointer).
 * 
 * Key struct layout & callees:
 * - CGameObject+0x28C: m_nCurrentStateId (int32_t, index/identifier of the current state).
 * - CGameObject+0x3CC: m_pStyleData (CActionStyleData*, pointer to style/state definition table).
 * - CActionStyleData+0xA0: m_stateTable (embedded CActionStateTable exposing __thiscall const char* GetStateName(int32_t)).
 * - strstr (CRT __cdecl): Substring search checking whether "OPEN" appears inside the returned state name string.
 * 
 * Algorithm & side effects:
 * Pure read-only query. Looks up the name of m_nCurrentStateId via m_pStyleData->m_stateTable.GetStateName(m_nCurrentStateId), searches it for "OPEN" using strstr, and returns 1 if found (non-null pointer) or 0 otherwise.
 * 
 * Compiler codegen notes:
 * Under MSVC 7.1 (/O2 /Oy), right-to-left argument evaluation pushes the string literal "OPEN" before invoking the inner __thiscall GetStateName (which cleans its own 4-byte argument), then pushes EAX and calls strstr followed by `add esp, 8`. The `!= 0` boolean-to-int32 conversion lowers to the branchless `neg eax; sbb eax, eax; neg eax` idiom (13 instructions, 45 bytes).
 */

#include "je_common.h"

class CActionStateTable {
public:
    const char* GetStateName(int32_t nStateId);
};

class CActionStyleData {
public:
    uint8_t m_pad00[0xA0];
    CActionStateTable m_stateTable; // +0xA0
};

class CGameObject {
public:
    uint8_t m_pad00[0x28C];
    int32_t m_nCurrentStateId;      // +0x28C
    uint8_t m_pad290[0x13C];
    CActionStyleData* m_pStyleData; // +0x3CC

    int32_t IsInOpenState();
};

int32_t CGameObject::IsInOpenState() {
    return strstr(this->m_pStyleData->m_stateTable.GetStateName(this->m_nCurrentStateId), "OPEN") != 0;
}
