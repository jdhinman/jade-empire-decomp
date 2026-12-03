// Function: je_anim_004ff2f0
// Address:  0x004ff2f0 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:02.881Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ff2f0
/*
 * Notes:
 * Computes a duration in milliseconds from Animation_Skeleton.cpp (VA 0x004ff2f0, 84 B). Using __thiscall (this in ECX, 1 stack arg cleaned via ret 0x4), it calls this->vfunc_0x28(arg) (vtable slot 10) to obtain an internal identifier id. It then checks the pointer at this+0x40 (m_pData); if null, it branches directly to return 0.0f. Otherwise it calls m_pData->vfunc_0x24(id, &a, &b) (vtable slot 9). Because arg is dead after the first virtual call, MSVC .NET 2003 (/O2 /Oy) coalesces float local b into the dead parameter slot [esp+0xc] and allocates a via a single push ecx slot. If b > 0.0f (fcomp 0.0f, fnstsw ax, test ah, 0x41), it returns b * 1000.0f (seconds to milliseconds); if m_pData is null, b <= 0.0f, or b is NaN/unordered, it shares the 0.0f return path.
 */

#include "je_common.h"

struct CAnimData {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(int id, float* outA, float* outB);
};

struct CAnimSkeleton {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int v10(int arg);

    uint8_t pad[0x3C];
    CAnimData* m_pData;

    float sub_004ff2f0(int arg);
};

float CAnimSkeleton::sub_004ff2f0(int arg) {
    int id = v10(arg);
    if (!m_pData) {
        return 0.0f;
    }
    float a;
    float b;
    m_pData->v9(id, &a, &b);
    if (b > 0.0f) {
        return b * 1000.0f;
    }
    return 0.0f;
}
