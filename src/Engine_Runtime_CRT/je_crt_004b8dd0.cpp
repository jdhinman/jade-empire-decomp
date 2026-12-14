// Function: je_crt_004b8dd0
// Address:  0x004b8dd0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:28:54.626Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b8dd0
/*
 * Notes:
 * CCreatureController::SetOverrideTarget (VA 0x004b8dd0, 27 bytes) is a `__thiscall` setter in `Engine_Runtime_CRT.cpp` that stores an override target pointer at offset +0x4D8 and then tail-calls the virtual method at vtable offset +0x154 (`SetDefaultActive`) with a boolean indicating whether the override pointer is NULL.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the polymorphic controller instance. Offset +0x000 is the vtable pointer (with `SetDefaultActive(bool)` at vtable slot 85 / offset +0x154), and offset +0x4D8 holds `m_pOverrideTarget`.
 * - `pOverrideTarget` (`[esp+0x4]`, `void*`): New override target pointer, or NULL to clear the override and re-enable default behavior.
 * 
 * Algorithm and Side Effects:
 * 1. Writes `pOverrideTarget` to `this+0x4D8`.
 * 2. Evaluates `pOverrideTarget == NULL` (`test eax, eax; sete al`), overwrites the incoming stack argument slot `[esp+0x4]` with the boolean result, and performs a virtual tail-jump via `jmp DWORD PTR [edx+0x154]`.
 * 
 * Edge Cases and Compiler Codegen:
 * Because `SetDefaultActive` takes a single `bool` parameter (matching the caller's 4-byte stack argument frame), MSVC 7.1 `/O2 /Oy` optimizes the virtual call into a tail jump (`jmp DWORD PTR [edx+0x154]`) without saving registers or touching the stack pointer, leaving upper bits of `eax` unmasked since only `al` is read by the callee.
 */

class CCreatureController {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB4() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC4() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncCC() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD4() = 0;
    virtual void VFuncD8() = 0;
    virtual void VFuncDC() = 0;
    virtual void VFuncE0() = 0;
    virtual void VFuncE4() = 0;
    virtual void VFuncE8() = 0;
    virtual void VFuncEC() = 0;
    virtual void VFuncF0() = 0;
    virtual void VFuncF4() = 0;
    virtual void VFuncF8() = 0;
    virtual void VFuncFC() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc104() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc10C() = 0;
    virtual void VFunc110() = 0;
    virtual void VFunc114() = 0;
    virtual void VFunc118() = 0;
    virtual void VFunc11C() = 0;
    virtual void VFunc120() = 0;
    virtual void VFunc124() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc12C() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc134() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc13C() = 0;
    virtual void VFunc140() = 0;
    virtual void VFunc144() = 0;
    virtual void VFunc148() = 0;
    virtual void VFunc14C() = 0;
    virtual void VFunc150() = 0;
    virtual void SetDefaultActive(bool bActive) = 0; // +0x154

    unsigned char m_pad04[0x4d4];
    void* m_pOverrideTarget; // +0x4d8

    void SetOverrideTarget(void* pOverrideTarget);
};

void CCreatureController::SetOverrideTarget(void* pOverrideTarget) {
    m_pOverrideTarget = pOverrideTarget;
    SetDefaultActive(pOverrideTarget == 0);
}
