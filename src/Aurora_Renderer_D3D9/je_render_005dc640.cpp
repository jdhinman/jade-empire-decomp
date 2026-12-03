// Function: je_render_005dc640
// Address:  0x005dc640 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:47.240Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dc640
/*
 * Notes:
 * Virtual dispatch tail-call thunk in Aurora_Renderer_D3D9.cpp (VA 0x005dc640, 5 bytes). Uses MSVC .NET 2003 (cl.exe 13.10.3077) __thiscall convention with `this` in ECX. Loads the object vtable pointer from `[ecx]` into EAX and performs a tail-call jump `jmp DWORD PTR [eax+0x24]`, invoking virtual method slot 9 (offset +0x24 in the vtable, 36 bytes from the base of the vtable). Under `/O2`, VC7.1 optimizes a direct non-virtual wrapper around a virtual method call with matching signature into a 5-byte tail jump (also typical of compiler-generated `vcall` thunks for pointer-to-member-function invocation). Modders overriding or hooking vtable slot 9 on this Aurora D3D9 renderer interface will intercept calls routed through this thunk.
 */

#include "je_common.h"

class AuroraRenderInterface {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void DispatchRenderAction() = 0;

    void sub_005dc640();
};

void AuroraRenderInterface::sub_005dc640() {
    DispatchRenderAction();
}
