// Function: je_render_005b28d0
// Address:  0x005b28d0 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:44:56.768Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b28d0
/*
 * Notes:
 * Renderer factory that heap-allocates a 0x80-byte derived object. The method is __thiscall with this as the owner and a plain ret. operator new is asked for 0x80 bytes; if it returns null the constructor is skipped and the pointer stays null. Otherwise the inlined derived constructor calls the base constructor with the owner, then stores the derived vtable. The factory next issues a virtual call through slot +0xbc on the new object and returns the pointer in EAX. The EH frame covers the constructor inside new. Mods that change the derived size must keep the allocation immediate at 0x80. Because the virtual call is made even though a null allocation is theoretically possible, a custom allocator that returns null would crash here; the original code assumes new succeeds or that the null path is unreachable in practice after the compiler's null check around construction.
 */

class Owner_005b28d0;
class Base_005b28d0 {
public:
    Base_005b28d0(Owner_005b28d0* pOwner);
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
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void SlotBC();
    unsigned char pad[0x7c];
};
class Derived_005b28d0 : public Base_005b28d0 {
public:
    Derived_005b28d0(Owner_005b28d0* pOwner) : Base_005b28d0(pOwner) {}
};
class Owner_005b28d0 {
public:
    Derived_005b28d0* Create();
};
Derived_005b28d0* Owner_005b28d0::Create() {
    Derived_005b28d0* p = new Derived_005b28d0(this);
    p->SlotBC();
    return p;
}
