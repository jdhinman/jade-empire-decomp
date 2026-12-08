// Function: je_crt_00532160
// Address:  0x00532160 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:21:01.412Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00532160
/*
 * Notes:
 * sub_00532160 is a 5-byte non-virtual __thiscall forwarder that sits 0x10 bytes after its sibling sub_00532150. It takes no stack arguments and dispatches to the 22nd virtual function (slot index 21, byte offset 0x54) of the same object. MSVC 7.1 /O2 turns 'return VirtualMethod();' into a tail jump: the vptr is loaded into EAX and control jumps through [eax+0x54] with ECX still holding 'this', so the callee's EAX return value flows straight back to the original caller. The pair (slots 24 and 21) looks like out-of-line copies of inline non-virtual wrappers from a single class header, emitted because their addresses were taken (e.g. stored in a function-pointer table or callback map) or because they were not inlined at one call site. Modders who want to change behaviour for every caller should patch vtable slot 21 on the concrete classes; this stub only covers callers that go through the non-virtual entry point. Vtable slot 21 (+0x54) also appears as the dispatch target in the free-function adapter sub_004744e0, so it is probably the same interface method reached through different entry points.
 */

#define PAD1(a) virtual void Pad##a();
#define PAD10(a) PAD1(a##0) PAD1(a##1) PAD1(a##2) PAD1(a##3) PAD1(a##4) PAD1(a##5) PAD1(a##6) PAD1(a##7) PAD1(a##8) PAD1(a##9)

struct CEngineObject
{
    PAD10(a) PAD10(b)
    PAD1(c0)
    virtual int Update();

    int ForwardUpdate();
};

int CEngineObject::ForwardUpdate()
{
    return Update();
}
