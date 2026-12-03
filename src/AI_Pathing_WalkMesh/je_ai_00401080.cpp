// Function: je_ai_00401080
// Address:  0x00401080 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T05:13:25.513Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401080
/*
 * Notes:
 * Purpose: third member of the Holder virtual-accessor trio (after je_ai_00401040 query and je_ai_00401060 value setter) — guards on virtual getThing() (vtable slot +0x7C), then re-invokes getThing() and writes the caller int32 into the field at Thing+0x58 instead of +0x4. Same optional-Thing no-op semantics: absent Thing means the write is skipped silently. ABI: __thiscall (this in ECX), one 32-bit stack arg, ret 0x4, void return. ESI pins this across the two vcalls; each call reloads the vtable pointer ([esi] into eax/edx) and ecx is restored with mov ecx,esi before the second call; the argument is fetched from [esp+0x8] only after call 2 completes, so the incoming value never occupies a register the vcalls clobber. Invariants: getThing overrides must stay idempotent (invoked twice per call); the +0x58 field is written as a plain dword with no bounds or aliasing assumptions; Thing must be at least 0x5c bytes. Codegen notes (MSVC .NET 2003 /O2): byte-identical twin of the landed setter except the store displacement — statement shape 'if (getThing() != 0) { getThing()->value = v; }' with the same slot-31 vtable padding (dtor + 30 undefined virtuals) lands 100 on the first compile; only the struct padding (0x58) changes between family members, letting the whole accessor family be mined from one template.
 */

#include "je_common.h"
struct Thing {
    uint8_t hdr[0x58];
    int32_t value;    // +0x58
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
    void setThingField58(int32_t v);
};
void Holder::setThingField58(int32_t v) {
    if (getThing() != 0) {
        getThing()->value = v;
    }
}
