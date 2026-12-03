// Function: je_anim_004a8e30
// Address:  0x004a8e30 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:14.849Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a8e30
/*
 * Notes:
 * Purpose: Cleans up or detaches a pending animation skeleton handle/resource stored at CAnimSkeleton+0x3f0, likely invoked as a notification or timer/callback hook from Animation_Skeleton.cpp. Struct offsets: CAnimSkeleton has vptr at +0x0 (virtual slot 51 at vtable +0xcc returning CAnimSub1*), flag/state at +0x3e0 (set to 1 when +0x42c is non-zero), handle/pointer at +0x3f0 (cleared to NULL after passing it to CAnimSub2::v26), and condition field at +0x42c. CAnimSub1 has virtual slot 3 at vtable +0xc taking (0xff) and returning CAnimSub2*; CAnimSub2 has virtual slot 26 at vtable +0x68 taking the +0x3f0 pointer. ABI & codegen rationale: Uses __cdecl with two unused 32-bit parameters before skel so that after `push esi`, skel is loaded from `[esp+0x10]`, and chained virtual calls reproduce MSVC 7.1's argument pre-load (`mov ecx, [esi+0x3f0]` before `mov edx, [eax]`). Edge cases: Early returns safely when `skel == nullptr` or `skel->m_3f0 == nullptr`.
 */

#include "je_common.h"

struct CAnimSub2 {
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26(void* p);
};

struct CAnimSub1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual CAnimSub2* v3(int flag);
};

struct CAnimSkeleton {
    uint8_t pad0[0x3e0 - 4];
    int m_3e0;
    uint8_t pad3e4[0x3f0 - 0x3e4];
    void* m_3f0;
    uint8_t pad3f4[0x42c - 0x3f4];
    int m_42c;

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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual CAnimSub1* v51();
};

void __cdecl sub_004a8e30(int unused1, int unused2, CAnimSkeleton* skel)
{
    if (!skel || !skel->m_3f0) {
        return;
    }
    if (skel->m_42c != 0) {
        skel->m_3e0 = 1;
    }
    skel->v51()->v3(0xff)->v26(skel->m_3f0);
    skel->m_3f0 = 0;
}
