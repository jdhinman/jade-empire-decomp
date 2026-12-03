// Function: je_ai_00401040
// Address:  0x00401040 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T05:11:59.825Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401040
/*
 * Notes:
 * Purpose: polymorphic value query (je_ai_00401040, 29 bytes) — asks the object's own virtual getThing() (vtable slot +0x7C) for the associated Thing; when it returns null the method yields the -1 invalid sentinel, otherwise it RE-invokes getThing() and returns the dword at Thing+0x4. The double virtual call is a macro artifact of the original source (guard then deref through a repeated getter expression), which is exactly why ESI is pinned: this must survive call 1 and be restored via mov ecx,esi for call 2. ABI: __thiscall (this in ECX), 0 stack args, plain ret, int32 return in EAX. Vtable discipline: getThing must sit at byte offset 0x7C — reconstructed as destructor (slot 0) followed by thirty declared-undefined virtuals (slots 1..30) then getThing at slot 31; any other slot placement breaks every call site. Invariants: -1 is only returned for the null-Thing case; Thing+0x4 must be a valid int32 field of whatever the override allocates; overrides with side effects fire twice per query (callers must keep getThing idempotent). Codegen notes (MSVC .NET 2003 /O2): `if (getThing() == 0) return -1; return getThing()->value;` compiles to the guard-call / test / jne-hot pattern with the or eax,0xFFFFFFFF sentinel materialization on the cold path and vtable reload (mov edx,[esi]) before the success-path call — caching the result in a local instead emits ONE call and loses 53 points.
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
    int32_t queryValue();
};
int32_t Holder::queryValue() {
    if (getThing() == 0) {
        return -1;
    }
    return getThing()->value;
}
