// Function: je_anim_0056dc90
// Address:  0x0056dc90 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T04:56:31.732Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0056dc90
/*
 * Notes:
 * Behaviour: per-frame skeleton update. If the attachment pointer at 0xff4 is set, it notifies that attachment and asks the model interface (object at this+0x16c, interface at +0x60) for the attachment position, filled as a Vec3 through interface slot 0x28. If the offset object at 0xff8 is set, the Z of that position is shifted by the float at offset+0x18, interface slot 0x90 is called with -1 and the same offset float is written into the returned object at +0x68, then the adjusted position is transformed into an output Vec3 through slot 0x20. Inputs: this only, no stack arguments, ret. Invariants: all three interface calls go through the same +0x60 subobject; the 0xff8 branch runs even when the 0xff4 branch did not, so the Vec3 may be consumed uninitialized on that path - a faithful quirk of the original binary. The struct definitions are offset-mapped with padding because engine headers are not available; Interface declares only the three used virtual slots at their real byte offsets (0x20, 0x28, 0x90). A planner-relevant detail: the duplicate load of offset+0x18 is deliberate; it is what makes the original spill the value across the call instead of reloading the pointer.
 */

struct Vec3 { float x, y, z; };

struct Result {
    char pad[0x68];
    float f68;
};

struct FieldObj {
    char pad[0x18];
    float f18;
};

struct Interface {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20(Vec3*, Vec3);
    virtual void v24();
    virtual void v28(Vec3*);
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8c();
    virtual Result* v90(int);
};

struct VObj {
    char pad[0x60];
    Interface* pIface;
    void SomeMethod(void*);
};

struct Anim {
    char pad0[0x16c];
    VObj* pVObj;
    char pad1[0xff4 - 0x170];
    void* fFF4;
    FieldObj* fFF8;
    void Func();
};

void Anim::Func() {
    Vec3 v;
    Vec3 out;
    if (fFF4) {
        pVObj->SomeMethod(fFF4);
        pVObj->pIface->v28(&v);
    }
    if (FieldObj* f = fFF8) {
        v.z += f->f18;
        Interface* pi = pVObj->pIface;
        float t = f->f18;
        Result* r = pi->v90(-1);
        r->f68 = t;
        pVObj->pIface->v20(&out, v);
    }
}
