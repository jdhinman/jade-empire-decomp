// Function: je_game_0068b200
// Address:  0x0068b200 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:01:13.454Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068b200
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall initialization/activation wrapper (VA 0x0068B200, 139 bytes, 4 stack args, ret 0x10, 0x20-byte local frame) on a visual/effect game object. Struct layout: +0x10 holds the pointer to the render visual interface (invoked at vtable slot 40 / offset +0xA0), +0xDC holds a 1-byte active flag set to 1 on success, and +0x150 stores the 32-bit float angle/orientation parameter (`arg4`) unconditionally before delegating base setup. Execution flow: saves `arg4` to `[this+0x150]` and calls the 5-argument __thiscall helper `je_game_0068a4b0(arg1, arg2, 0, arg3, 0)`. If that helper returns 0, the method skips activation and returns 0 (`xor eax, eax`), leaving `[this+0xDC]` untouched while `[this+0x150]` already holds `arg4`. When base setup succeeds (non-zero return), it sets `[this+0xDC] = 1`, calls `__cdecl je_render_005c4cc0(&tmp, arg4, 0.0f, 0.0f)` to construct a 16-byte Quaternion in the first local slot (`esp-0x20`), and passes `&out` (`esp-0x10`) plus the returned Quaternion by value to `[this+0x10]->vfn_a0`, returning 1. ABI/codegen rationale: typing `arg4` as `float` prevents MSVC 2003 from enregistering it into `edi` across the first call, matching the dual stack loads at `[esp+0x10]` and `[esp+0x38]`; using explicit `Quaternion*` out parameters causes MSVC to reuse the 16-byte `__cdecl` argument area directly for the by-value 16-byte Quaternion copy (`mov ecx, esp`) and reload `ecx` from `[esi+0x10]` before the virtual call.
 */

#include "je_common.h"

Quaternion * __cdecl MakeRotation(Quaternion *out, float angle, float unused1, float unused2);

struct RenderVisualInterface {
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
    virtual void vfn_9c();
    virtual void ApplyRotation(Quaternion *out, Quaternion rot);
};

struct GameVisualEffect {
    uint8_t m_pad00[0x10];
    RenderVisualInterface *m_pRenderObj;
    uint8_t m_pad14[0xc8];
    uint8_t m_bActive;
    uint8_t m_padDD[0x73];
    float m_fAngle;

    int32_t InitEffect(uint32_t arg1, uint32_t arg2, int32_t arg3, uint32_t arg4, int32_t arg5);
    int32_t sub_0068b200(uint32_t arg1, uint32_t arg2, uint32_t arg3, float arg4);
};

int32_t GameVisualEffect::sub_0068b200(uint32_t arg1, uint32_t arg2, uint32_t arg3, float arg4) {
    m_fAngle = arg4;
    if (InitEffect(arg1, arg2, 0, arg3, 0)) {
        m_bActive = 1;
        Quaternion tmp;
        Quaternion out;
        m_pRenderObj->ApplyRotation(&out, *MakeRotation(&tmp, arg4, 0.0f, 0.0f));
        return 1;
    }
    return 0;
}
