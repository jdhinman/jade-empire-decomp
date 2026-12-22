// Function: je_anim_004557b0
// Address:  0x004557b0 (360 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-22T12:59:41.872Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004557b0
/*
 * Notes:
 * CAnimateVector evaluator for blend types 100..104 (m_blendType is an unsigned short at offset 0x18 of CAnimateVector). It calls the sink object at offset 0x1c8 of the object returned by g_app->mgr->Get() (CModule::GetCurrentArea via global 0x76c924 + 0xa0). Case 0 passes the caller Vector3 pointer directly to vtable slot 0x10. Case 1 passes the first two vector components to vtable slot 0xd4. Case 2 calls vtable slot 0x04 (Reset), fills a local Vector3 plus a spare float w through helper 0x5d4c20 (four output pointers), calls Reset again, then stores the caller's three components and w through helper 0x5d4c10 (four floats by value). Case 3 passes a Vector3 by value to helper 0x5eb190; case 4 passes two floats by value to helper 0x5eb260. Any other blend type logs line 0x28e (654) from cengineanimation.cpp with the Possible invalid Float Identifier in CAnimateVector! message through the global log sink at 0x76c588+8. The function is void __thiscall with one pointer argument (ret 0x4); splitting the getter chain into Mid* m and Inner* in locals is needed for the MSVC 6.0 register allocator to keep the sink in ECX and the global app pointer as the target does.
 */

#include "je_common.h"

struct Inner {
    virtual int s00();
    virtual int s01();
    virtual int s02();
    virtual int s03();
    virtual void s04(void* p);
    virtual int s05();
    virtual int s06();
    virtual int s07();
    virtual int s08();
    virtual int s09();
    virtual int s10();
    virtual int s11();
    virtual int s12();
    virtual int s13();
    virtual int s14();
    virtual int s15();
    virtual int s16();
    virtual int s17();
    virtual int s18();
    virtual int s19();
    virtual int s20();
    virtual int s21();
    virtual int s22();
    virtual int s23();
    virtual int s24();
    virtual int s25();
    virtual int s26();
    virtual int s27();
    virtual int s28();
    virtual int s29();
    virtual int s30();
    virtual int s31();
    virtual int s32();
    virtual int s33();
    virtual int s34();
    virtual int s35();
    virtual int s36();
    virtual int s37();
    virtual int s38();
    virtual int s39();
    virtual int s40();
    virtual int s41();
    virtual int s42();
    virtual int s43();
    virtual int s44();
    virtual int s45();
    virtual int s46();
    virtual int s47();
    virtual int s48();
    virtual int s49();
    virtual int s50();
    virtual int s51();
    virtual int s52();
    virtual void s53(float a, float b);
};

struct Mid {
    char pad[0x1c8];
    Inner* inner;
};

struct Mgr {
    Mid* Get();
};

struct App {
    char pad[0xa0];
    Mgr* mgr;
};

extern App* g_app;

struct ErrObj {
    void Error(int line, const char* file, const char* msg);
};

struct ErrGlobal {
    char pad[8];
    ErrObj* err;
};

extern ErrGlobal* g_errGlobal;

extern "C" void HelperA(float* x, float* y, float* z, float* w);
extern "C" void HelperB(float x, float y, float z, float w);
extern "C" void HelperC(Vector3 v);
extern "C" void HelperD(float x, float y);

struct CAnimateVector {
    char pad[0x18];
    unsigned short m_blendType;
    void DoInterpolation(Vector3* arg);
};

void CAnimateVector::DoInterpolation(Vector3* arg) {
    float w;
    Vector3 v = {0.0f, 0.0f, 0.0f};
    switch (m_blendType - 100) {
    case 0: {
        Mid* m = g_app->mgr->Get();
        Inner* in = m->inner;
        in->s04(arg);
        break;
    }
    case 1: {
        Mid* m = g_app->mgr->Get();
        Inner* in = m->inner;
        in->s53(arg->x, arg->y);
        break;
    }
    case 2: {
        Mid* m = g_app->mgr->Get();
        Inner* in = m->inner;
        in->s01();
        HelperA(&v.x, &v.y, &v.z, &w);
        m = g_app->mgr->Get();
        in = m->inner;
        in->s01();
        HelperB(arg->x, arg->y, arg->z, w);
        break;
    }
    case 3: {
        HelperC(*arg);
        break;
    }
    case 4: {
        HelperD(arg->x, arg->y);
        break;
    }
    default:
        g_errGlobal->err->Error(0x28e, ".\\cengineanimation.cpp",
                                "Possible invalid Float Identifier in CAnimateVector!");
        break;
    }
}
