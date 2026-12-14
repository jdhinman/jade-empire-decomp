// Function: je_crt_00472a40
// Address:  0x00472a40 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:36:37.134Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00472a40
/*
 * Notes:
 * CScriptVariableTable::GetFloat looks up a floating-point variable entry in a script variable table and returns its stored value, or 0.0f if not found (Engine_Runtime_CRT.cpp / script variable runtime).
 * 
 * Parameters & Layout:
 * - `this` (ECX): `CScriptVariableTable*` instance passed directly through to `FindVariable`.
 * - `nKeyA` (`[esp+0x4]`), `nKeyB` (`[esp+0x8]`): Two 32-bit lookup key parameters identifying the variable entry.
 * - `CScriptVariableEntry`: Returned record holding the 32-bit IEEE-754 float value (`m_fValue`) at offset `+0x8`.
 * - Return value (`ST(0)`): 32-bit `float` loaded onto the x87 FPU stack.
 * 
 * Behavior & Side Effects:
 * - Initializes a local `float fResult = 0.0f`.
 * - Calls `FindVariable(nKeyA, nKeyB, 2, 0)` (`0x00472810`), where `2` is the 16-bit type code for float variables and `0` (`bCreate = FALSE`) disables automatic insertion when missing.
 * - If a matching `CScriptVariableEntry*` is returned, returns `pEntry->m_fValue` (`fld DWORD PTR [eax+0x8]`); otherwise returns the default `0.0f`.
 * 
 * Codegen Notes:
 * - Declaring `float fResult = 0.0f;` before the call causes MSVC 7.1 to allocate a 4-byte stack slot via `push ecx`, zero it with `mov DWORD PTR [esp+0x10], 0`, and emit `fld DWORD PTR [esp]` on the null path rather than `fldz`, matching all 17 instructions with `ret 0x8`.
 */

#include "je_common.h"

struct CScriptVariableEntry {
    uint32_t m_pad00;
    uint32_t m_pad04;
    float m_fValue;
};

class CScriptVariableTable {
public:
    CScriptVariableEntry* FindVariable(int nKeyA, int nKeyB, uint16_t nType, int bCreate);
    float GetFloat(int nKeyA, int nKeyB);
};

float CScriptVariableTable::GetFloat(int nKeyA, int nKeyB) {
    float fResult = 0.0f;
    CScriptVariableEntry* pEntry = FindVariable(nKeyA, nKeyB, 2, 0);
    if (pEntry != 0) {
        fResult = pEntry->m_fValue;
    }
    return fResult;
}
