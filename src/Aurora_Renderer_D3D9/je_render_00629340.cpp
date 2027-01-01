// Function: je_render_00629340
// Address:  0x00629340 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:44:57.646Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00629340
/*
 * Notes:
 * Second renderer factory with the same instruction stream as 0x005b28d0. It allocates a 0x80-byte derived object, constructs it with the current owner, writes the derived vtable, invokes virtual slot +0xbc, and returns the new pointer. The method is __thiscall and returns with a plain ret. EH state 0 covers the constructor inside the new-expression. The two factories likely instantiate the same template or share a common helper that was emitted twice in Aurora_Renderer_D3D9.cpp. Mods should treat them as a pair: changing one object's size or the virtual slot used for post-construct initialization requires the same change here. The returned pointer is the sole output; the owner itself is not mutated by this function.
 */

class Owner_00629340;
class Base_00629340 {
public:
    Base_00629340(Owner_00629340* pOwner);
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
class Derived_00629340 : public Base_00629340 {
public:
    Derived_00629340(Owner_00629340* pOwner) : Base_00629340(pOwner) {}
};
class Owner_00629340 {
public:
    Derived_00629340* Create();
};
Derived_00629340* Owner_00629340::Create() {
    Derived_00629340* p = new Derived_00629340(this);
    p->SlotBC();
    return p;
}
