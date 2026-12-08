// Function: je_ai_004deba0
// Address:  0x004deba0 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T02:54:46.414Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004deba0
/*
 * Notes:
 * Purpose: frameless __thiscall method on an AI pathing object. It looks up a global registry entry (global->fieldB4->Get(0x18)); if the lookup is non-zero and its field at +0x6b0 equals this object's vtable slot 2, it invokes fieldB4->MethodSwitch(0x18) and this->SomeMethod(). It then unconditionally calls global->fieldA8->Helper, passing this object's vtable pointer (*this). Inputs: implicit this in ECX. Output: none (void). Calling convention: __thiscall (this in ECX, no stack args, ret). Register mapping: ESI=this across the whole function; global loaded into EAX then ECX/EAX as needed; Get() result in EAX; helper argument is the vtable pointer (*this), not this. Struct offsets: Global at ds:<addr> with fieldA8 at +0xa8 and fieldB4 at +0xb4; FieldB4::Get reads an int array at +0x8c indexed by its argument (returns pointer to a GetResult-like object whose value lives at +0x6b0); FieldB4::MethodSwitch is a switch on the same index (0x18); FieldA8::Helper takes a void*. Edge cases: when Get(0x18) returns 0 or its +0x6b0 field differs from vtable slot 2, the conditional block is skipped but Helper still runs. Compiler quirks: Get is called twice (no CSE across extern calls); the +0x6b0 dereference is expressed via a typed struct field to avoid raw byte-offset casts; this remains in ESI because fieldB4 is never cached in a local.
 */

struct FieldB4 {
    int Get(int idx);
    void MethodSwitch(int idx);
};

struct FieldA8 {
    void Helper(void* arg);
};

struct GetResult {
    char _pad[0x6b0];
    int value;
};

struct Global {
    char _pad0[0xa8];
    FieldA8* fieldA8;
    char _pad1[0x8];
    FieldB4* fieldB4;
};

extern Global* g_Global;

struct OurClass {
    void SomeMethod();
    void Target();
};

void OurClass::Target() {
    int x = g_Global->fieldB4->Get(0x18);
    if (x != 0) {
        GetResult* y = (GetResult*)g_Global->fieldB4->Get(0x18);
        int* vt = *(int**)this;
        if (y->value == vt[2]) {
            g_Global->fieldB4->MethodSwitch(0x18);
            this->SomeMethod();
        }
    }
    g_Global->fieldA8->Helper(*(void**)this);
}
