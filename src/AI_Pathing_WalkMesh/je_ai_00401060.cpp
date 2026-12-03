// Function: je_ai_00401060
// Address:  0x00401060 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T05:12:59.582Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401060
/*
 * Notes:
 * Purpose: polymorphic value setter (je_ai_00401060, 30 bytes) — companion of the landed query method je_ai_00401040 on the same Holder class: guards on virtual getThing() (vtable slot +0x7C), and when the Thing exists, RE-invokes getThing() and writes the caller-supplied int32 into Thing+0x4. When the Thing is absent the set silently no-ops (no allocation, no error return). ABI: __thiscall (this in ECX) with one 32-bit stack argument and ret 0x4. this is pinned in ESI across both virtual calls (mov esi,ecx ... mov ecx,esi before call 2) because the first vcall clobbers ECX; the vtable pointer is re-fetched (mov edx,[esi]) before each call rather than cached — C2 reload style across opaque calls. The argument is loaded from [esp+0x8] (return slot above the pushed ESI) AFTER call 2, keeping the register pressure of the double-vcall path clean. Invariants: overrides of getThing must be side-effect free / idempotent — the guard call and the store call are two separate invocations; writing to a Thing that vanishes between calls is caller hazard. v must be fully constructed int32; no range checks. Codegen notes (MSVC .NET 2003 /O2): write the guard and the store through the getter expression twice; a single cached local merges the calls and breaks the byte match. Same slot-31 vtable padding (dtor + 30 undefined virtuals) as the query twin lands the +0x7c offset.
 */

#include "je_common.h"
struct Thing {
    uint8_t hdr[0x4];
    int32_t value;    // +0x4
};
struct Holder {
    virtual ~Holder();
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual Thing* getThing();
    void setThingValue(int32_t v);
};
void Holder::setThingValue(int32_t v) {
    if (getThing() != 0) {
        getThing()->value = v;
}}
