// Function: je_game_004b56e0
// Address:  0x004b56e0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:41:37.387Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b56e0
/*
 * Notes:
 * Role & Subsystem: Value-returning string getter on a BioWare Aurora game object (modeled as CNamedGameObject::GetNameCopy in BioWare_GameLogic.cpp) that returns a copy of its embedded CExoString member at offset +0x00 by value.
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX, hidden return buffer pointer __$ReturnUdt at [esp+0xC] after prologue pushes; returns __$ReturnUdt in EAX; callee cleans 4 bytes via ret 0x4).
 * - +0x00 (8 B): m_sName (CAuroraString / CExoString).
 * - Callee: CExoString copy constructor at 0x00653540 (__thiscall, takes const CExoString&).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes the compiler-generated UDT-construction guard slot on the stack to 0.
 * 2. Invokes the CExoString copy constructor at 0x00653540 with this = __$ReturnUdt (ESI) and argument = &this->m_sName (original ECX).
 * 3. Returns __$ReturnUdt in EAX.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Because CExoString has a non-trivial destructor (~CExoString), MSVC 7.1 allocates a 4-byte local return-flag slot (push ecx) and clears it to 0 before calling the copy constructor; marking the copy constructor/destructor throw() omits the SEH fs:[0] frame.
 */

#include "je_common.h"

struct CAuroraString {
    char* m_sString;
    uint32_t m_nBufferLength;

    CAuroraString(const CAuroraString& rhs) throw();
    ~CAuroraString() throw();
};

class CNamedGameObject {
public:
    CAuroraString m_sName;

    CAuroraString GetNameCopy();
};

CAuroraString CNamedGameObject::GetNameCopy() {
    return m_sName;
}
