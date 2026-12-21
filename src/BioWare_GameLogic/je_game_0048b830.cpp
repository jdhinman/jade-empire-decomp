// Function: je_game_0048b830
// Address:  0x0048b830 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T00:45:33.989Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048b830
/*
 * Notes:
 * sub_48B830 is a __stdcall wrapper with two unused stack arguments (ret 8) that operates through a global application object at dword_76C924. It reads the area manager pointer at global+0xa0, calls AreaManager::GetArea (sub_4246D0), and invokes virtual slot 1 (vtable offset +4) on the sink pointer stored at area+0x1c8; this is the Reset operation on the vector/float-identifier sink. It then calls the cdecl helper sub_5D4C20 with pointers to four floats, which fills a constant vector (three floats from global constants) and a fourth float/kind value. The three vector components are copied into a Vector3 local and passed by value to the thiscall helper sub_694A70 on the object at global+0x9c; that helper reserves space with sub_693F50 and appends the three dwords to a dynamic array. The final return value uses the Boolean materialization pattern (neg/sbb/and 0x63/add -99), which is 0 when Append returns non-zero and -99 when it returns zero. The key codegen detail is loading the +0x9c object pointer into a local before the area lookup, so MSVC keeps it in ESI across the calls and loads the global only once into EAX.
 */

#include "je_common.h"

struct IVecSink
{
    virtual void v00();
    virtual void Reset();
    virtual void v02();
};

struct AreaTarget
{
    char m_pad00[0x1c8];
    IVecSink* m_pSink;
};

struct AreaManager
{
    AreaTarget* GetArea();
};

struct VectorSink
{
    int Append(Vector3 v);
};

struct AppGlobal
{
    char m_pad00[0x9c];
    VectorSink* m_pObj9c;    // +0x9c
    AreaManager* m_pMgr;     // +0xa0
};

extern AppGlobal* dword_76C924;

extern "C" void sub_5D4C20(float* px, float* py, float* pz, float* pw);

int __stdcall sub_48B830(int a1, int a2)
{
    AppGlobal* g = dword_76C924;
    VectorSink* pSink = g->m_pObj9c;
    AreaTarget* pArea = g->m_pMgr->GetArea();
    pArea->m_pSink->Reset();

    float x, y, z, w;
    sub_5D4C20(&x, &y, &z, &w);

    Vector3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    return pSink->Append(v) ? 0 : -99;
}
