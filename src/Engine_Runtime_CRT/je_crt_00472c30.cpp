// Function: je_crt_00472c30
// Address:  0x00472c30 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:42:47.604Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00472c30
/*
 * Notes:
 * Role & Subsystem:
 * Local script string variable setter (CScriptVarTable::SetLocalString) in the BioWare Aurora scripting/variable table runtime (Engine_Runtime_CRT.cpp). Looks up or creates a type-3 (string) local variable entry by index and name, then assigns the caller's CExoString value into the entry's string slot.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the owning CScriptVarTable instance.
 * - nIndex ([esp+0x4]): Variable scope/slot index passed to FindOrCreateVar (0x472810).
 * - szName ([esp+0x8]): Variable name string pointer passed to FindOrCreateVar.
 * - pValue ([esp+0xc]): Const pointer to the source CExoString (CGameString) value to copy.
 * - SScriptVarEntry: Returned by FindOrCreateVar(nIndex, szName, 3, 1); holds CGameString* m_pStringValue at offset +0x08.
 * 
 * Algorithm & Side Effects:
 * Calls FindOrCreateVar(nIndex, szName, 3, 1) (type 3 = string, create flag = 1) to retrieve or allocate the variable record, dereferences its string pointer at [entry + 0x08], and invokes CExoString::operator= (0x653700) to deep-copy *pValue into the stored string.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) pushes arguments (1, 3, szName, nIndex) and calls FindOrCreateVar, then loads pValue from [esp+0xc] (callee-cleaned stack), pushes it, loads ECX from [eax+0x8], calls CExoString::operator= (0x653700), and returns via ret 0xc.
 */

class CGameString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CGameString& operator=(const CGameString& other);
};

struct SScriptVarEntry {
    unsigned int m_nReserved00;
    unsigned int m_nReserved04;
    CGameString* m_pStringValue;
};

class CScriptVarTable {
public:
    SScriptVarEntry* FindOrCreateVar(int nIndex, const char* szName, int nType, int bCreate);
    void SetLocalString(int nIndex, const char* szName, const CGameString* pValue);
};

void CScriptVarTable::SetLocalString(int nIndex, const char* szName, const CGameString* pValue) {
    SScriptVarEntry* pEntry = FindOrCreateVar(nIndex, szName, 3, 1);
    *pEntry->m_pStringValue = *pValue;
}
