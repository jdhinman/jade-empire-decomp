// Function: je_crt_00532150
// Address:  0x00532150 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:21:00.937Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00532150
/*
 * Notes:
 * sub_00532150 is a 5-byte non-virtual __thiscall forwarder in the runtime/CRT TU. It takes no stack arguments and dispatches to the 25th virtual function (slot index 24, byte offset 0x60) of the same object. Because caller and callee have identical signatures (thiscall, no args), MSVC 7.1 /O2 emits a sibling tail call: mov eax,[ecx] loads the vtable pointer, and jmp [eax+0x60] transfers control without a new frame, so the callee returns directly to the original caller with its EAX result. Patterns like this come from inline-expanded helper methods or from non-virtual 'public' entry points that wrap protected virtual implementations (the non-virtual-interface idiom). For modders: hooking this address only catches callers that use the non-virtual entry point. To intercept every dispatch, patch vtable slot 24 of the concrete classes instead. Sibling sub_00532160 does the same for slot 21, which suggests these sit next to each other in the same class's out-of-line inline-function block.
 */

#define PAD1(a) virtual void Pad##a();
#define PAD10(a) PAD1(a##0) PAD1(a##1) PAD1(a##2) PAD1(a##3) PAD1(a##4) PAD1(a##5) PAD1(a##6) PAD1(a##7) PAD1(a##8) PAD1(a##9)

struct CEngineObject
{
    PAD10(a) PAD10(b)
    PAD1(c0) PAD1(c1) PAD1(c2) PAD1(c3)
    virtual int GetState();

    int ForwardGetState();
};

int CEngineObject::ForwardGetState()
{
    return GetState();
}
