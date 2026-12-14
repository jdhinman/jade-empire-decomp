// Function: je_crt_00500010
// Address:  0x00500010 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:44:23.930Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00500010
/*
 * Notes:
 * Default no-op virtual handler returning 0 after destroying its by-value CExoString parameter (CNWSObjectBase::HandleNamedAction, Engine_Runtime_CRT.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall member function taking `this` in ECX and 0x14 (20) bytes of stack arguments (`ret 0x14`):
 *   - [esp+0x04]: int nParam0 (4 bytes)
 *   - [esp+0x08]: CExoString sName passed by value (8 bytes: char* m_sString, uint32_t m_nBufferLength)
 *   - [esp+0x10]: int nParam2 (4 bytes)
 *   - [esp+0x14]: int nParam3 (4 bytes)
 * - Returns 0 (false/unhandled) in EAX.
 * 
 * Algorithm & Codegen Notes:
 * - Because sName is passed by value with a non-trivial destructor, the callee is responsible for destroying it on return: MSVC 7.1 computes `lea ecx, [esp+0x8]`, invokes CExoString::~CExoString (0x005a1a50), zeroes EAX via `xor eax, eax`, and cleans all 20 bytes of parameters with `ret 0x14`.
 */

class CExoStringVal {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    ~CExoStringVal();
};

class CNWSObjectBase {
public:
    int HandleNamedAction(int nParam0, CExoStringVal sName, int nParam2, int nParam3);
};

int CNWSObjectBase::HandleNamedAction(int nParam0, CExoStringVal sName, int nParam2, int nParam3) {
    return 0;
}
