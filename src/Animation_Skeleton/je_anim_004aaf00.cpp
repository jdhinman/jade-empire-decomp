// Function: je_anim_004aaf00
// Address:  0x004aaf00 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:25:22.064Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aaf00
/*
 * Notes:
 * je_anim_004aaf00 is a __thiscall predicate on an animation skeleton object. It reads the object's vtable, invokes the virtual method at byte offset 0x78, and converts a nonzero return value to boolean true; a zero return produces false. The matching shape declares a local class with one virtual at slot zero, twenty-nine padding slots, and the queried virtual at slot thirty, then implements slot zero as queryAtSlot30() != 0. No object layout beyond the implicit vtable pointer is required. MSVC .NET 2003 emits mov eax,[ecx]; call dword ptr [eax+0x78]; the sequence neg eax; sbb eax,eax; neg eax normalizes any nonzero EAX value to one. In the checked vtable, the callee at slot +0x78 is a zero-argument predicate returning whether the field at this+0x3c0 is nonzero. This adapter introduces no extra registers, stack arguments, globals, or side effects.
 */

class SkeletonState {
public:
    virtual int query();
    virtual void pad01();
    virtual void pad02();
    virtual void pad03();
    virtual void pad04();
    virtual void pad05();
    virtual void pad06();
    virtual void pad07();
    virtual void pad08();
    virtual void pad09();
    virtual void pad10();
    virtual void pad11();
    virtual void pad12();
    virtual void pad13();
    virtual void pad14();
    virtual void pad15();
    virtual void pad16();
    virtual void pad17();
    virtual void pad18();
    virtual void pad19();
    virtual void pad20();
    virtual void pad21();
    virtual void pad22();
    virtual void pad23();
    virtual void pad24();
    virtual void pad25();
    virtual void pad26();
    virtual void pad27();
    virtual void pad28();
    virtual void pad29();
    virtual int queryAtSlot30();
};

int SkeletonState::query() {
    return queryAtSlot30() != 0;
}
