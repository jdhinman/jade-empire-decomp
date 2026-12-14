// Function: je_crt_00472b10
// Address:  0x00472b10 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:14:15.075Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00472b10
/*
 * Notes:
 * CScriptVarTable::GetObject (0x00472b10, 51 bytes, Engine_Runtime_CRT.cpp) looks up a script-local object variable (type 4) by name and index in a BioWare Aurora/Odyssey script variable table and returns its `CObjectID` by value, defaulting to the global invalid object sentinel `g_oidInvalid` (`0x0075b394`, value `0xffffffff`) if the variable is absent.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, __thiscall): Pointer to the `CScriptVarTable` instance.
 * - Hidden return-value pointer (`__$ReturnUdt`, [esp+0x4]): Because `CObjectID` defines a non-trivial copy constructor (`if (this != &rhs) m_nId = rhs.m_nId;`), MSVC passes a hidden destination pointer as stack arg 1 and returns that pointer in EAX.
 * - `sName` ([esp+0x8]): Reference to the `CExoString` variable name.
 * - `nIndex` ([esp+0xc]): Integer variable index forwarded to `FindVariable`.
 * - `CScriptVariable` (returned by `FindVariable` at `0x00472810`): Stores the 32-bit object ID payload at offset `+0x08` (`m_nValue`).
 * 
 * Algorithm & Codegen:
 * Initializes local `oidResult` from `g_oidInvalid`, calls `this->FindVariable(sName, nIndex, 4, 0)` (type 4 = object, `bCreate = 0`), and if found, assigns `pVar->m_nValue` to `oidResult`. On return, the inlined `CObjectID` copy constructor compares the hidden return pointer (`[esp+0x8]`) against `&oidResult`. Under MSVC 7.1 `/O2`, `nIndex`'s dead stack slot (`[esp+0x10]`) is reused as `oidResult`'s home address (`lea ecx, [esp+0x10]`), matching all 19 instructions and 51 bytes with `ret 0xc`.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nId;

    CObjectID() {}
    CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }
    CObjectID& operator=(uint32_t nId) {
        m_nId = nId;
        return *this;
    }
};

extern CObjectID g_oidInvalid;

struct CScriptVariable {
    uint32_t m_nReserved0;
    uint32_t m_nReserved4;
    uint32_t m_nValue;
};

class CScriptVarTable {
public:
    CScriptVariable* FindVariable(const CExoString& sName, int nIndex, int nType, int bCreate);
    CObjectID GetObject(const CExoString& sName, int nIndex);
};

CObjectID CScriptVarTable::GetObject(const CExoString& sName, int nIndex) {
    CObjectID oidResult(g_oidInvalid);
    CScriptVariable* pVar = FindVariable(sName, nIndex, 4, 0);
    if (pVar) {
        oidResult = pVar->m_nValue;
    }
    return oidResult;
}
