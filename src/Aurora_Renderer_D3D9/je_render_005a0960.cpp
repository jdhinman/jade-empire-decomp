// Function: je_render_005a0960
// Address:  0x005a0960 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:33.600Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a0960
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method at VA 0x005A0960 (84 bytes, ret 0x10, 4 stack parameters). Purpose: Resolves a resource handle/subresource from the passed target object and dispatches a rendering/binding operation on the D3D9 renderer, falling back to a state reset when either the target or its subresource is null. Struct/vtable offsets: `this` (AuroraRendererD3D9*, kept in `esi`) uses vtable slot +0x94 (index 37, taking 4 args: `target`, resolved subresource pointer, `arg2`, `arg3`, returning 32-bit `int32_t`/`BOOL`) and vtable slot +0x98 (index 38, taking `(0, 1)`). `target` (kept in `edi`) uses vtable slot +0x188 (index 98, taking `arg1` and returning a pointer checked for null). ABI/codegen rationale: Initializing `int32_t result = 0;` before the short-circuiting `if (target != 0 && (subres = target->GetSubResource(arg1)) != 0)` with an `else` calling `ClearState(0, 1)` and a single `return result;` induces MSVC .NET 2003 `/O2` to allocate `ebx` for `result` (`xor ebx, ebx` in prologue, `mov eax, ebx` after `ClearState`), keep `esi`/`edi` for `this`/`target`, and tail-duplicate the epilogue after `ApplyResource` so `eax` is returned directly. Edge cases: null `target` short-circuits before calling vtable +0x188; null subresource skips vtable +0x94; both failure paths execute vtable +0x98(0, 1) and return 0.
 */

#include "je_common.h"

struct RenderTargetObj {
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
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual void vfn_c0();
    virtual void vfn_c4();
    virtual void vfn_c8();
    virtual void vfn_cc();
    virtual void vfn_d0();
    virtual void vfn_d4();
    virtual void vfn_d8();
    virtual void vfn_dc();
    virtual void vfn_e0();
    virtual void vfn_e4();
    virtual void vfn_e8();
    virtual void vfn_ec();
    virtual void vfn_f0();
    virtual void vfn_f4();
    virtual void vfn_f8();
    virtual void vfn_fc();
    virtual void vfn_100();
    virtual void vfn_104();
    virtual void vfn_108();
    virtual void vfn_10c();
    virtual void vfn_110();
    virtual void vfn_114();
    virtual void vfn_118();
    virtual void vfn_11c();
    virtual void vfn_120();
    virtual void vfn_124();
    virtual void vfn_128();
    virtual void vfn_12c();
    virtual void vfn_130();
    virtual void vfn_134();
    virtual void vfn_138();
    virtual void vfn_13c();
    virtual void vfn_140();
    virtual void vfn_144();
    virtual void vfn_148();
    virtual void vfn_14c();
    virtual void vfn_150();
    virtual void vfn_154();
    virtual void vfn_158();
    virtual void vfn_15c();
    virtual void vfn_160();
    virtual void vfn_164();
    virtual void vfn_168();
    virtual void vfn_16c();
    virtual void vfn_170();
    virtual void vfn_174();
    virtual void vfn_178();
    virtual void vfn_17c();
    virtual void vfn_180();
    virtual void vfn_184();
    virtual void *GetSubResource(uint32_t param);
};

struct AuroraRendererD3D9 {
    virtual void rfn_00();
    virtual void rfn_04();
    virtual void rfn_08();
    virtual void rfn_0c();
    virtual void rfn_10();
    virtual void rfn_14();
    virtual void rfn_18();
    virtual void rfn_1c();
    virtual void rfn_20();
    virtual void rfn_24();
    virtual void rfn_28();
    virtual void rfn_2c();
    virtual void rfn_30();
    virtual void rfn_34();
    virtual void rfn_38();
    virtual void rfn_3c();
    virtual void rfn_40();
    virtual void rfn_44();
    virtual void rfn_48();
    virtual void rfn_4c();
    virtual void rfn_50();
    virtual void rfn_54();
    virtual void rfn_58();
    virtual void rfn_5c();
    virtual void rfn_60();
    virtual void rfn_64();
    virtual void rfn_68();
    virtual void rfn_6c();
    virtual void rfn_70();
    virtual void rfn_74();
    virtual void rfn_78();
    virtual void rfn_7c();
    virtual void rfn_80();
    virtual void rfn_84();
    virtual void rfn_88();
    virtual void rfn_8c();
    virtual void rfn_90();
    virtual int32_t ApplyResource(RenderTargetObj *target, void *subres, uint32_t arg2, uint32_t arg3);
    virtual void ClearState(uint32_t arg0, uint32_t arg1);

    int32_t sub_005a0960(RenderTargetObj *target, uint32_t arg1, uint32_t arg2, uint32_t arg3);
};

int32_t AuroraRendererD3D9::sub_005a0960(RenderTargetObj *target, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    int32_t result = 0;
    void *subres;
    if (target != 0 && (subres = target->GetSubResource(arg1)) != 0) {
        result = ApplyResource(target, subres, arg2, arg3);
    } else {
        ClearState(0, 1);
    }
    return result;
}
