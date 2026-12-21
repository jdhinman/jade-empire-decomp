// Function: je_ui_0056fb70
// Address:  0x0056fb70 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T01:51:18.008Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0056fb70
/*
 * Notes:
 * This UI method drives a menu or panel transition. It first notifies the global UI state object at field +0xB4 with commands 12 and 7 through its Update(int) method, then inspects the state field at offset +0x88. When that field is zero it calls Reset(8, 0) on the same object; otherwise the reset is skipped. The method then loads the object referenced by its own field at +0x28, invokes virtual slot 0 to obtain a manager, resolves slot 0x6A through the manager's table getter, and calls Apply(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, 1) on the subobject at offset +0x80. The two stack arguments are not read by the method and remain part of a shared UI message or event callback signature. The global object pointer is reloaded between the Update calls because those calls could mutate the global state; within the zero-check branch the receiver remains in ECX from the compare.
 */

#include "je_common.h"

struct TargetAt80 {
    float f0;
    float f1;
    void Apply(float a2, float a3, float a4, float a5, float a6, int a7);
};

struct ResultObj {
    char pad_0[0x80];
    TargetAt80 m_target;
};

struct Acquired {
    ResultObj* Get(int id);
};

struct V0 {
    virtual Acquired* Get();
};

struct MapObj {
    char pad_0[0x88];
    int m_flag;
    void Update(int);
    void Reset(int, int);
};

struct RootObj {
    char pad_0[0xB4];
    MapObj* m_map;
};

extern RootObj* g_root;

struct Outer {
    char pad_0[0x28];
    V0* m_v0;
    void Method(int, int);
};

void Outer::Method(int, int)
{
    g_root->m_map->Update(12);
    g_root->m_map->Update(7);
    if (g_root->m_map->m_flag == 0)
        g_root->m_map->Reset(8, 0);
    V0* v = this->m_v0;
    Acquired* a = v->Get();
    ResultObj* r = a->Get(0x6a);
    r->m_target.Apply(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, 1);
}
