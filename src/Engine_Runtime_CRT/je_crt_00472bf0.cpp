// Function: je_crt_00472bf0
// Address:  0x00472bf0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:41:26.067Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00472bf0
/*
 * Notes:
 * Role & Subsystem: Typed variable setter for type ID 1 (integer) in an Aurora script/local variable table (modeled as CScriptVarTable::SetIntValue in Engine_Runtime_CRT.cpp), part of a sibling family with 0x00472c10 (type 2) and 0x00472c60 (type 4).
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX forwarded to FindOrCreateEntry; 3 stack arguments: sName at [esp+0x4], nScope at [esp+0x8], nValue at [esp+0xC]; callee cleans 12 bytes via ret 0xC).
 * - Callee: CScriptVarTable::FindOrCreateEntry at 0x00472810 (__thiscall, 4 stack args: sName, nScope, nType=1, bCreate=1; returns CScriptParam* in EAX).
 * - CScriptParam::m_nValue at offset +0x08 (4 B).
 * 
 * Algorithm & Side Effects:
 * 1. Calls FindOrCreateEntry(sName, nScope, 1, 1) to locate or allocate a type-1 variable slot.
 * 2. Writes nValue into the returned entry's payload field at [eax+0x08].
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Assumes FindOrCreateEntry with bCreate=1 always returns a valid non-null entry pointer.
 * - MSVC 7.1 (/O2) forwards ECX untouched, pushes (1, 1, nScope, sName), and reads nValue from [esp+0xC] after the callee cleans its 16-byte argument frame.
 */

#include "je_common.h"

struct CScriptParam {
    uint32_t m_pad00[2];
    uint32_t m_nValue;
};

class CScriptVarTable {
public:
    CScriptParam* FindOrCreateEntry(const char* sName, int nScope, int nType, int bCreate);
    void SetIntValue(const char* sName, int nScope, uint32_t nValue);
};

void CScriptVarTable::SetIntValue(const char* sName, int nScope, uint32_t nValue) {
    CScriptParam* pEntry = FindOrCreateEntry(sName, nScope, 1, 1);
    pEntry->m_nValue = nValue;
}
