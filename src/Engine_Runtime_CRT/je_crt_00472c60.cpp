// Function: je_crt_00472c60
// Address:  0x00472c60 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:41:28.305Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00472c60
/*
 * Notes:
 * Role & Subsystem: Typed variable setter for type ID 4 (object ID) in an Aurora script/local variable table (modeled as CScriptVarTable::SetObjectValue in Engine_Runtime_CRT.cpp), sibling of 0x00472bf0 (type 1) and 0x00472c10 (type 2).
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX forwarded to FindOrCreateEntry; 3 stack arguments: sName at [esp+0x4], nScope at [esp+0x8], nObjectId at [esp+0xC]; callee cleans 12 bytes via ret 0xC).
 * - Callee: CScriptVarTable::FindOrCreateEntry at 0x00472810 (__thiscall, 4 stack args: sName, nScope, nType=4, bCreate=1; returns CScriptParam* in EAX).
 * - CScriptParam::m_nObjectId at offset +0x08 (4 B).
 * 
 * Algorithm & Side Effects:
 * 1. Calls FindOrCreateEntry(sName, nScope, 4, 1) to locate or allocate a type-4 variable slot.
 * 2. Stores nObjectId into the returned entry's payload field at [eax+0x08].
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Assumes FindOrCreateEntry with bCreate=1 always returns a valid non-null entry pointer.
 * - MSVC 7.1 (/O2) forwards ECX directly, pushes (1, 4, nScope, sName), and stores the 32-bit object ID into [eax+0x08] with zero local stack frame.
 */

#include "je_common.h"

struct CScriptParam {
    uint32_t m_pad00[2];
    uint32_t m_nObjectId;
};

class CScriptVarTable {
public:
    CScriptParam* FindOrCreateEntry(const char* sName, int nScope, int nType, int bCreate);
    void SetObjectValue(const char* sName, int nScope, uint32_t nObjectId);
};

void CScriptVarTable::SetObjectValue(const char* sName, int nScope, uint32_t nObjectId) {
    CScriptParam* pEntry = FindOrCreateEntry(sName, nScope, 4, 1);
    pEntry->m_nObjectId = nObjectId;
}
