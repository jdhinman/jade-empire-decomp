// Function: je_crt_00472c10
// Address:  0x00472c10 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:41:27.239Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00472c10
/*
 * Notes:
 * Role & Subsystem: Typed variable setter for type ID 2 (float) in an Aurora script/local variable table (modeled as CScriptVarTable::SetFloatValue in Engine_Runtime_CRT.cpp), sibling of 0x00472bf0 (type 1) and 0x00472c60 (type 4).
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX forwarded to FindOrCreateEntry; 3 stack arguments: sName at [esp+0x4], nScope at [esp+0x8], fValue at [esp+0xC]; callee cleans 12 bytes via ret 0xC).
 * - Callee: CScriptVarTable::FindOrCreateEntry at 0x00472810 (__thiscall, 4 stack args: sName, nScope, nType=2, bCreate=1; returns CScriptParam* in EAX).
 * - CScriptParam::m_fValue at offset +0x08 (4 B).
 * 
 * Algorithm & Side Effects:
 * 1. Calls FindOrCreateEntry(sName, nScope, 2, 1) to locate or allocate a type-2 variable slot.
 * 2. Stores the 32-bit float value into the returned entry's payload field at [eax+0x08].
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Assumes FindOrCreateEntry with bCreate=1 always returns a valid non-null entry pointer.
 * - MSVC 7.1 (/O2) transfers the float payload using integer mov ecx, [esp+0xC] / mov [eax+0x08], ecx, avoiding unnecessary x87 FPU loads.
 */

#include "je_common.h"

struct CScriptParam {
    uint32_t m_pad00[2];
    float m_fValue;
};

class CScriptVarTable {
public:
    CScriptParam* FindOrCreateEntry(const char* sName, int nScope, int nType, int bCreate);
    void SetFloatValue(const char* sName, int nScope, float fValue);
};

void CScriptVarTable::SetFloatValue(const char* sName, int nScope, float fValue) {
    CScriptParam* pEntry = FindOrCreateEntry(sName, nScope, 2, 1);
    pEntry->m_fValue = fValue;
}
