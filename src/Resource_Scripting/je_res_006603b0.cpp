// Function: je_res_006603b0
// Address:  0x006603b0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:21:13.796Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006603b0
/*
 * Notes:
 * Virtual handler readiness predicate `CScriptContext::IsActiveHandlerReady` (VA `0x006603b0`, 30 bytes) in the Aurora resource/scripting subsystem.
 * 
 * Parameters and calling convention:
 * - Uses `__thiscall` (`ecx` = `this`), takes no stack arguments, returns `int` (`1` if active handler is present and ready, `0` otherwise), with zero local stack frame and no callee-saved registers.
 * 
 * Algorithm and side effects:
 * 1. Loads the handler holder pointer `m_pHolder` from `[ecx+0x4c]` into `eax`.
 * 2. Compares `m_pHolder->m_pHandler` (`[eax+0x0]`) against `0` via `cmp DWORD PTR [eax], 0x0`; if null, returns `0` (`xor eax, eax; ret`).
 * 3. Moves `eax` into `ecx`, dereferences `[ecx]` to obtain the `CScriptHandler*`, loads its vtable into `edx`, and dispatches virtual method slot 14 (`IsReady` at vtable offset `+0x38`).
 * 4. Tests the return value (`test eax, eax`); returns `1` if non-zero, or `0` if zero.
 * 
 * Edge cases and codegen notes:
 * - Assumes `m_pHolder` (`+0x4c`) is non-null when called, while guarding against a null `m_pHandler` pointer inside the holder.
 * - Writing `m_pHolder->m_pHandler` directly in both operands of `&&` without caching a local pointer causes MSVC 7.1 `/O2 /Oy` to emit the exact `cmp DWORD PTR [eax], 0; je; mov ecx, eax; mov ecx, [ecx]` sequence (13/13 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

class CScriptHandler {
public:
    virtual void Pad00(); virtual void Pad01(); virtual void Pad02(); virtual void Pad03();
    virtual void Pad04(); virtual void Pad05(); virtual void Pad06(); virtual void Pad07();
    virtual void Pad08(); virtual void Pad09(); virtual void Pad10(); virtual void Pad11();
    virtual void Pad12(); virtual void Pad13();
    virtual int IsReady(); // 0x38 (slot 14)
};

class CScriptHandlerHolder {
public:
    CScriptHandler* m_pHandler;
    int HasHandler() const { return m_pHandler != 0; }
    CScriptHandler* GetHandler() const { return m_pHandler; }
};

class CScriptContext {
public:
    unsigned char m_pad000[0x4c];
    CScriptHandlerHolder* m_pHolder; // +0x4c
    int IsActiveHandlerReady();
};

int CScriptContext::IsActiveHandlerReady() {
    if (m_pHolder->m_pHandler != 0 && m_pHolder->m_pHandler->IsReady() != 0) {
        return 1;
    }
    return 0;
}
