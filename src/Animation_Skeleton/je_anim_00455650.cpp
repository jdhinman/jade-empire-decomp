// Function: je_anim_00455650
// Address:  0x00455650 (732 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:20:35.332Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00455650
/*
 * Notes:
 * CAnimateVector::DoInterpolation blends an animation vector by a blend-type tag. The object layout used here: +0x18 unsigned short m_blendType (encoded 100..104), the return Vector3 comes back through a hidden destination pointer because the method is __thiscall returning a struct by value (ret 4). A global app singleton holds a manager at +0xa0; manager->Get() resolves an owner object whose interface pointer sits at +0x1c8. That interface is polymorphic: slot +0x0c fills a Vector3 out-param and returns its address, slot +0xac writes x and y through float references, slot +0x04 is a no-argument state update. Case 2 additionally calls a helper writing four floats (x, y, z and a spare w), which explains the extra float local below v in the frame. Cases 3 and 4 call two other helpers that fill caller buffers and return their address. The default arm reports 'Possible invalid Float Identifier in CAnimateVector!' at line 0x261 together with the source file name. The epilogue is an inlined three-dword struct copy into the sret buffer; MSVC forwards the last component in eax on paths where the stack store would be dead, which is why some arms jump straight to the copy and others go through a reload of v.z. Useful for modders: changing the case set means editing the jump table extent (cmp eax,4), and the blend tag is a plain 16-bit field, so new blend types can be added by extending both the tag range and the switch.
 */

#include "je_common.h"

// Vtable model for the object at Mid::inner. Slots in declaration order:
// +0x00 s00, +0x04 s01, +0x08 s02, +0x0c s03, ... +0xac s43.
struct Inner {
    virtual int s00();
    virtual int s01();
    virtual int s02();
    virtual Vector3* s03(Vector3* p);
    virtual int s04();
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
    virtual void s43(float& x, float& y);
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
extern "C" Vector3* HelperB(Vector3* out);
extern "C" Vector3* HelperC(Vector3* out);

struct CAnimateVector {
    char pad[0x18];
    unsigned short m_blendType;
    Vector3 DoInterpolation();
};

Vector3 CAnimateVector::DoInterpolation() {
    float w;
    Vector3 v = {0.0f, 0.0f, 0.0f};
    Vector3 tmp0;
    Vector3 tmp3;
    Vector3 tmp4;
    switch (m_blendType - 100) {
    case 0: {
        Mid* m = g_app->mgr->Get();
        Inner* in = m->inner;
        Vector3* r = in->s03(&tmp0);
        v = *r;
        break;
    }
    case 1: {
        Mid* m = g_app->mgr->Get();
        Inner* in = m->inner;
        in->s43(v.x, v.y);
        break;
    }
    case 2: {
        Mid* m = g_app->mgr->Get();
        Inner* in = m->inner;
        in->s01();
        HelperA(&v.x, &v.y, &v.z, &w);
        break;
    }
    case 3: {
        Vector3* r = HelperB(&tmp3);
        v = *r;
        break;
    }
    case 4: {
        Vector3* r = HelperC(&tmp4);
        v = *r;
        break;
    }
    default:
        g_errGlobal->err->Error(0x261, ".\\cengineanimation.cpp",
                                "Possible invalid Float Identifier in CAnimateVector!");
        break;
    }
    return v;
}
