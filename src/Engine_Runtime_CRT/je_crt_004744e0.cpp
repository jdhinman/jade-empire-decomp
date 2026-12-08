// Function: je_crt_004744e0
// Address:  0x004744e0 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:08:49.436Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004744e0
/*
 * Notes:
 * sub_004744e0 is a tiny __cdecl free-function trampoline in the runtime/CRT TU. It has two stack arguments: arg0 (esp+4) is a 32-bit value and arg1 (esp+8) is a pointer to a polymorphic object. It loads the object's vtable and calls the 22nd virtual (slot index 21, byte offset 0x54) as __thiscall with ECX = object and a single pushed argument, the forwarded value. The callee pops its own argument (thiscall), so the wrapper needs no stack fixup and returns with a plain ret, leaving the callee's EAX as its own return value. This shape is typical of a C callback adapter that lets C-style code (e.g. a registered callback table or an enum/visitor-style API) reach a C++ interface method. Modders can hook the interface's slot 21 to intercept every call routed through this adapter; the argument order (value first, object second) matches a C callback signature (context pointer last).
 */

// Free-function trampoline that forwards one argument to a virtual method
// (vtable slot 21, offset 0x54) on a polymorphic object passed as the second
// argument. __cdecl, caller cleans stack, return value passed through EAX.

struct IHandler
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual int  Dispatch(int nValue) = 0;
};

int DispatchToHandler(int nValue, IHandler* pHandler)
{
    return pHandler->Dispatch(nValue);
}
