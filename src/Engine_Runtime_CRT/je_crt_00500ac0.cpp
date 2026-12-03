// Function: je_crt_00500ac0
// Address:  0x00500ac0 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:46:21.693Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00500ac0
/*
 * Notes:
 * Function sub_00500ac0 (0x00500ac0, 86 bytes) is a __thiscall member method (ECX = this, 0 stack args) on a polymorphic class whose vptr resides at offset +0x00. Layout offsets observed: +0x00 vtable pointer, +0x6c CResRef (16-byte resource reference copied by value in 4-dword chunks onto the stack), and +0x90 32-bit integer flag or pointer. Edge case: when [this+0x90] is zero/null, the method returns 0 immediately without touching the vtable. Otherwise, it caches the vtable pointer in EDI, pushes 0xfe and 0, copies the 16-byte CResRef at +0x6c onto ESP, and relies on implicit conversion from a string literal to construct the first 16-byte ResRef parameter directly in-place on the outgoing stack via __thiscall constructor je_res_00656c00 (no local stack frame is allocated, allowing the final member call to compile as a tail jump). Note on MSVC 2003 codegen: writing an explicit temporary triggers a 16-byte local stack spill and blocks the tail jmp, whereas implicit conversion matches the 33-instruction binary identically.
 */

#include "je_common.h"

struct ResRef16 {
    char m_data[16];
    ResRef16(const char* name);
};

class Obj {
public:
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void vc();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c(ResRef16 a, CResRef b, int c, int d);

    uint8_t pad1[0x68];
    CResRef m_res;
    uint8_t pad2[0x14];
    int m_flag;

    int tail_fn();
    int sub_00500ac0();
};

int Obj::sub_00500ac0() {
    if (m_flag == 0) {
        return 0;
    }
    v1c("default", m_res, 0, 0xfe);
    return tail_fn();
}
