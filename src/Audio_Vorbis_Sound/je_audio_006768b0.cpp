// Function: je_audio_006768b0
// Address:  0x006768b0 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T01:46:35.498Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006768b0
/*
 * Notes:
 * ABI: __thiscall member (this in ECX, one stack argument SoundObject* in ESI, ret 4, frame 0x1c). The listener this object carries its position as a Vec3 at offset +0x14 (+0x14/+0x18/+0x1c are subtracted component-wise). A global audio structure pointer is loaded first; its int gate at +0x260 must be nonzero and the stack argument must be non-null, otherwise the function returns 0 (the first early-out block has no pop esi because esi is not saved yet, the second does). When both gates pass it sets a local int flag to 1 (MSVC reuses the dead argument home slot at [esp+0x24] for it), copies the reference position Vec3 at global+0x268 into locals (loaded through GP registers), computes r = refPos - listenerPos with the x87 fld/fsub/fstp idiom, and calls a free cdecl helper CalcLength(&r) (lea ecx,&r; push ecx; call; add esp,4). It then calls the __thiscall SoundObject::GetDistance with this=the original argument and &flag, which cleans its own stack argument. The returned distance is compared against len with fcomp/test ah,0x41/jnp; the function returns 1 only when the distance is strictly greater than len, else 0. The <= early-return phrasing is what makes MSVC 7.1 emit exactly this x87 compare idiom and the shared early return-0 block layout instead of the jne/fucompp variants produced by ==, > or ternary phrasings.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
};

float CalcLength(Vec3* pVec);

struct AudioGlobal {
    char pad0[0x260];
    int field260;
    char pad264[4];
    Vec3 vec268;
};

struct SoundObject {
    float GetDistance(int* pFlag);
};

struct ListenerObject {
    char pad0[0x14];
    Vec3 pos;
    int Foo(SoundObject* pSound);
};

extern AudioGlobal* g_audioGlobal;

int ListenerObject::Foo(SoundObject* pSound)
{
    if (g_audioGlobal->field260 == 0)
        return 0;
    if (pSound == 0)
        return 0;

    int nFlag = 1;

    Vec3 gv = g_audioGlobal->vec268;
    Vec3 r;
    r.x = gv.x - pos.x;
    r.y = gv.y - pos.y;
    r.z = gv.z - pos.z;

    float len = CalcLength(&r);
    if (pSound->GetDistance(&nFlag) <= len)
        return 0;
    return 1;
}
