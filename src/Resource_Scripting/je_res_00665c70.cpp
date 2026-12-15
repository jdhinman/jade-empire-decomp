// Function: je_res_00665c70
// Address:  0x00665c70 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:08:04.126Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00665c70
/*
 * Notes:
 * State-clearing method `CScriptRuntime::ClearContext(int nParam1, int nParam2)` (`0x00665c70`) in `Resource_Scripting.cpp`, zeroing the 32-bit field at offset `+0xd370` in the script/resource runtime object.
 * 
 * ABI and layout: `__thiscall` member function taking `this` in `ecx` and two unused 32-bit stack arguments, cleaning 8 bytes on return (`ret 0x8`). Writes `0` to `m_nActiveContext` at `[this+0xd370]` with no return value.
 * 
 * Algorithm and edge cases: Unconditionally resets `[this+0xd370] = 0` regardless of the two parameters (matching a virtual/callback interface signature where this implementation ignores both arguments). Assumes `this` is non-null and performs no other side effects.
 * 
 * Codegen details: Under MSVC 7.1 `/O2`, compiles to a 2-instruction, 13-byte sequence (`mov DWORD PTR [ecx+0xd370], 0x0`, `ret 0x8`) with no stack frame or register spills.
 */

#include "je_common.h"

class CScriptRuntime {
public:
    uint8_t m_pad0[0xd370];
    uint32_t m_nActiveContext;

    void ClearContext(int nParam1, int nParam2);
};

void CScriptRuntime::ClearContext(int nParam1, int nParam2) {
    m_nActiveContext = 0;
}
