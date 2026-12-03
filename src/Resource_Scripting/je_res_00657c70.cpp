// Function: je_res_00657c70
// Address:  0x00657c70 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:55:55.402Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657c70
/*
 * Notes:
 * Purpose: CResourceScripting::sub_00657c70 dispatches a script resource header to one of four type-specific handlers based on a 2-bit tag stored in the upper two bits of a 32-bit flags/tag field. Struct offsets: ScriptHeader+0x8 (m_nFlags, 32-bit unsigned integer; bits 30..31 extracted via unsigned shr esi, 0x1e, also equivalent to a 2-bit unsigned bitfield after a 30-bit bitfield). ABI & codegen rationale: Both sub_00657c70 and the four target helpers (helper0..helper3) are non-static __thiscall member functions on CResourceScripting taking three 4-byte stack arguments (ret 0xc). Because ecx carries the live `this` pointer into each tail-called helper (jmp <rel>) and eax is pre-initialized to 0 (`int result = 0;`) before the switch range check (`xor eax, eax; cmp esi, 0x3; ja`), only edx is free among caller-saved registers to hold pObj (`mov edx, [esp+0x4]`), forcing the compiler to spill/preserve esi (`push esi` / `pop esi`) for the shifted 2-bit switch index and write edx back to `[esp+0x4]` prior to each tail-call jump. Edge cases: Although an unsigned 32-bit shift by 30 (`>> 30`) mathematically yields values 0..3, MSVC still emits the unsigned bounds check (`cmp esi, 0x3; ja`) which falls through to `pop esi; ret 0xc` returning 0 in eax; a NULL `pObj` pointer is not checked and would fault when reading `[edx+0x8]`.
 */

#include "je_common.h"

struct ScriptHeader {
    uint32_t m_nField0;
    uint32_t m_nField4;
    uint32_t m_nFlags;
};

class CResourceScripting {
public:
    int helper0(ScriptHeader* pObj, uint32_t a2, uint32_t a3);
    int helper1(ScriptHeader* pObj, uint32_t a2, uint32_t a3);
    int helper2(ScriptHeader* pObj, uint32_t a2, uint32_t a3);
    int helper3(ScriptHeader* pObj, uint32_t a2, uint32_t a3);
    int sub_00657c70(ScriptHeader* pObj, uint32_t a2, uint32_t a3);
};

int CResourceScripting::sub_00657c70(ScriptHeader* pObj, uint32_t a2, uint32_t a3) {
    int result = 0;
    switch (pObj->m_nFlags >> 30) {
    case 0: result = helper0(pObj, a2, a3); break;
    case 1: result = helper1(pObj, a2, a3); break;
    case 2: result = helper2(pObj, a2, a3); break;
    case 3: result = helper3(pObj, a2, a3); break;
    }
    return result;
}
