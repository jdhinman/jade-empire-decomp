// Function: je_game_00421300
// Address:  0x00421300 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:35:35.483Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00421300
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall member method sub_00421300 (VA 0x00421300, 80 bytes, ret 0x4, 12-byte local frame) returning int32_t 1. Struct offsets: +0x3c holds SubInterface *m_pSub (vtable slot +0x9c, index 39) and +0x50 holds uint32_t m_nFlag50. Edge case: when m_nFlag50 is 0, the function skips all computation and returns 1 immediately. When non-zero, it allocates a single 12-byte Vector3 tmp on the stack, calls je_game_0041f2c0(&tmp, arg1) which returns Vector3* in eax, saves that pointer in v, and calls m_pSub->vfn_9c(&tmp, *v) passing &tmp and a 12-byte by-value Vector3 copy. Codegen rationale: capturing v in a separate statement before m_pSub->vfn_9c causes MSVC 2003 /O2 to load m_pSub into ecx before sub esp, 0xc and use esi as the stack copy pointer (mov esi, esp), avoiding a second [esi+0x3c] load; sharing tmp across both calls keeps the local frame at 0xc bytes rather than 0x18.
 */

#include "je_common.h"

struct SubInterface {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c(Vector3 *out, Vector3 v);
};

struct GameEntity {
    uint32_t pad00[15];
    SubInterface *m_pSub;
    uint32_t pad40[4];
    uint32_t m_nFlag50;

    Vector3 *ComputeVec(Vector3 *out, int32_t arg1);
    int32_t sub_00421300(int32_t arg1);
};

int32_t GameEntity::sub_00421300(int32_t arg1) {
    if (m_nFlag50 != 0) {
        Vector3 tmp;
        Vector3 *v = ComputeVec(&tmp, arg1);
        m_pSub->vfn_9c(&tmp, *v);
    }
    return 1;
}
