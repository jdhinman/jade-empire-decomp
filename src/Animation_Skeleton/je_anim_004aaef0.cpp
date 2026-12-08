// Function: je_anim_004aaef0
// Address:  0x004aaef0 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T19:54:33.245Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aaef0
/*
 * Notes:
 * This is a thin boolean predicate from Animation_Skeleton.cpp (Jade Empire SE, MSVC .NET 2003, /O2 /Ob2 /Oi /Oy). Semantics: given a polymorphic animation object, it forwards to virtual slot 29 (vtable byte offset 0x74) and collapses the callee's integer result to 0/1. The neg/sbb/neg idiom is MSVC's branchless `value != 0` normalization: neg sets CF when the value is non-zero, sbb eax,eax turns CF into 0 or -1, and the second neg maps that to 0 or 1. The object's vtable pointer is its first field, standard for BioWare Odyssey/Aurora polymorphic classes; the callee is __thiscall and receives the same this in ECX that the wrapper received. There is no stack frame and no stack argument, so the wrapper is 12 bytes. The exact meaning of the slot (probably an animation state/flag query) lives in the callee, not here; to reimplement it in a mod, one only needs the vtable layout of the animation class and can call slot 29 directly.
 */

#include "je_common.h"

struct AnimBase {
    virtual int m00();
    virtual int m01();
    virtual int m02();
    virtual int m03();
    virtual int m04();
    virtual int m05();
    virtual int m06();
    virtual int m07();
    virtual int m08();
    virtual int m09();
    virtual int m10();
    virtual int m11();
    virtual int m12();
    virtual int m13();
    virtual int m14();
    virtual int m15();
    virtual int m16();
    virtual int m17();
    virtual int m18();
    virtual int m19();
    virtual int m20();
    virtual int m21();
    virtual int m22();
    virtual int m23();
    virtual int m24();
    virtual int m25();
    virtual int m26();
    virtual int m27();
    virtual int m28();
    virtual int m29();
    int sub_004aaef0();
};

int AnimBase::sub_004aaef0() {
    return m29() != 0;
}
