// Function: je_res_00657af0
// Address:  0x00657af0 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T18:03:54.818Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657af0
/*
 * Notes:
 * This is a __thiscall bookkeeping method (ret 4) on a manager-like object C. It first resolves a handle by id: p = this->GetP(arg) (callee 0x655510), returning 0 when the lookup fails. On success it calls virtual slot 3 on the interface object held at p+0x4c (a wrapper W whose first member points to polymorphic object I), then releases one reference: it decrements I::m_refcount at +0x28, and when that count reaches zero it also decrements an owner-side counter at this+0x7c. It returns 1 early if the object reports no pending work: p->m_c (+0xc) is zero, or p->m_8 (+0x8) is positive, or I::m_1c (+0x1c) is positive. Otherwise it calls this->Cleanup(arg) (callee 0x657860) and returns 1. Layout facts pinned by the asm: p+0x8 and p+0xc are ints, p+0x4c is the wrapper pointer, I has a vptr plus data at +0x1c and a refcount at +0x28, and C has a counter at +0x7c. The decrement idiom is the standard MSVC release pattern (if (--ref == 0) owner--), which c2 lowers to a memory RMW plus a flags test.
 */

struct I {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    char pad0[0x1c - 4];
    int m_1c;
    char pad1[0x28 - 0x20];
    int m_28;
};

struct W { I* m_pI; };

struct P {
    char pad8[8];
    int m_8;
    int m_c;
    char pad[0x4c - 0x10];
    W* m_pW;
};

class C {
public:
    char pad[0x7c];
    int m_7c;
    P* GetP(int arg);
    void Cleanup(int arg);
    int Func(int arg);
};

int C::Func(int arg) {
    P* p = GetP(arg);
    if (p) {
        p->m_pW->m_pI->v3();
        I* i = p->m_pW->m_pI;
        if (--i->m_28 == 0) m_7c--;
        if (p->m_c == 0) return 1;
        if (p->m_8 > 0) return 1;
        if (p->m_pW->m_pI->m_1c > 0) return 1;
        Cleanup(arg);
        return 1;
    }
    return 0;
}
