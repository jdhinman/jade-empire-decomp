// Function: je_game_00509980
// Address:  0x00509980 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-03T23:39:45.339Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00509980
/*
 * Notes:
 * Purpose: BioWare effect-list handler helper (module ceffectlisthandlereffects.cpp, sub_00509980). Given a source object 'a' and a target creature 'b', it resolves a derived effect object via a->GetThing(); when that is null it logs 'pObject MUST be the player creature!' through g_ptr->field_8->Bar(0x1001, file, msg) (an assert-style reporter, empty body in retail) and returns the default status g_ret (1). Otherwise it adjusts the derived object's field at +0x70c by subtracting b->m_d8 (+0xd8), calling the slot-0x28 getter twice because the compiler will not common-subexpression-eliminate virtual calls. Invariants: b must be non-null (null b returns g_ret without touching state); the two Method() calls may return different pointers and both must be issued in order; field offsets 0xd8 and 0x70c are fixed by the engine's struct layout. Modding: changing the subtracted quantity or the adjusted field requires editing both the getter and the field offset together; the assert path is effectively dead in retail (reporter body empty) but still executes its loads, so do not remove it when recompiling or the codegen diverges.
 */

#include "je_common.h"

static int g_ret = 1;
struct Foo { void Bar(int a, const char* b, const char* c); };
struct GPtr { char pad[8]; Foo* field_8; };
static GPtr* g_ptr = 0;

struct EsiObj {
    virtual void d0(); virtual void d1(); virtual void d2();
    virtual void d3(); virtual void d4(); virtual void d5();
    virtual void* GetThing();
    virtual void d7(); virtual void d8(); virtual void d9();
    virtual void* Method();
};
void* EsiObj::GetThing() { return 0; }
void* EsiObj::Method() { return 0; }
void EsiObj::d0(){} void EsiObj::d1(){} void EsiObj::d2(){}
void EsiObj::d3(){} void EsiObj::d4(){} void EsiObj::d5(){}
void EsiObj::d7(){} void EsiObj::d8(){} void EsiObj::d9(){}

struct ZRetObj { char pad[0x70c]; int m_70c; };
struct ZArg1 { char pad[0xd8]; int m_d8; };

struct ZGame {
    int HandleEffects(EsiObj* a, ZArg1* b);
};

int ZGame::HandleEffects(EsiObj* a, ZArg1* b) {
    if (b == 0) return g_ret;
    EsiObj* esi = (EsiObj*)a->GetThing();
    if (esi == 0) {
        if (esi->Method() == 0) {
            Foo* f = g_ptr->field_8;
            f->Bar(0x1001, "/ceffectlisthandlereffects.cpp", "pObject MUST be the player creature!");
            return g_ret;
        }
    }
    int ebx = b->m_d8;
    void* p = esi->Method();
    int edi = ((ZRetObj*)p)->m_70c;
    p = esi->Method();
    edi = edi - ebx;
    ((ZRetObj*)p)->m_70c = edi;
    return g_ret;
}
