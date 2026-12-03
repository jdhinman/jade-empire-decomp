// Function: je_res_0069c450
// Address:  0x0069c450 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:16:49.101Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069c450
/*
 * Notes:
 * Purpose: resource/script lookup by string key with two integer outputs. Inputs: key (const char*), o1/o2 (int* out params), this->m_p (Inner* at +8, object with vtable). Flow: build 16B stack key object from key, call Mgr::Helper(&keyObj,0) to resolve, call m_p->v1() virtual slot +4 to validate; if zero return -44 (0xFFFFFFD4, NOT_FOUND); else *o1=m_p->GetA() via 00664da0, *o2=m_p->GetB() via 0065e600, return 0. ABI: thiscall frameless no EBP (/Oy), this in ECX/ESI, 3 stack args ret 0xC, local frame 0x10, no GS cookie (no char buffer). Engine role: Resource_Scripting string-to-ids query used by 0069b7f0. Edge: virtual call [edx+4] must be preserved as second vtable slot.
 */

#include "je_common.h"
struct Str8 { char* s; uint32_t len; uint32_t _u; void* _v; Str8(const char* p); };
class Inner {
public:
    virtual int v0();
    virtual int v1();
    int GetA();
    int GetB();
};
class Mgr {
public:
    void* _a;
    void* _b;
    Inner* m_p;
    void Helper(Str8* r, int x);
    int sub_0069c450(const char* key, int* o1, int* o2);
};
int Mgr::sub_0069c450(const char* key, int* o1, int* o2) {
    Str8 s(key);
    Helper(&s, 0);
    if (m_p->v1() == 0)
        return -44;
    *o1 = m_p->GetA();
    *o2 = m_p->GetB();
    return 0;
}
