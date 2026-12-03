// Function: je_render_005a1110
// Address:  0x005a1110 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:44.820Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1110
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method at VA 0x005a1110 (88 bytes, ret 0x20). Purpose: looks up a renderer item/entry by 32-bit identifier via virtual slot 98 (vtable offset +0x188) and updates its 3-component vector and 4-component vector/quaternion fields before flagging it active/dirty. Struct layout on the returned object: +0x08..+0x10 holds a 12-byte Vector3 (three 32-bit floats), +0x14..+0x20 holds a 16-byte Vector4 (four 32-bit floats), and +0x3c holds a 32-bit integer status/dirty flag set to 1. ABI and codegen rationale: passing Vector3 and Vector4 by value yields 1 + 3 + 4 = 8 stack DWORDs (0x20 bytes, ret 0x20). Assigning the POD Vector3 and Vector4 members causes MSVC /O2 to emit `lea ecx, [eax+0x8]` and `lea ecx, [eax+0x14]` field-by-field DWORD copies, with `[eax+0x3c] = 1` scheduled right before the final DWORD write to `[ecx+0xc]`. Edge cases: if vtable slot +0x188 returns null, the function immediately executes `ret 0x20` with EAX=0 (returning 0) without touching memory; no NaN or range checks are performed on the vector components.
 */

#include "je_common.h"

struct RenderItem {
    uint32_t pad00;
    uint32_t pad04;
    Vector3 v1;
    Vector4 v2;
    uint32_t pad24[6];
    int32_t active;
};

struct RendererD3D9 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8c();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9c();
    virtual void va0();
    virtual void va4();
    virtual void va8();
    virtual void vac();
    virtual void vb0();
    virtual void vb4();
    virtual void vb8();
    virtual void vbc();
    virtual void vc0();
    virtual void vc4();
    virtual void vc8();
    virtual void vcc();
    virtual void vd0();
    virtual void vd4();
    virtual void vd8();
    virtual void vdc();
    virtual void ve0();
    virtual void ve4();
    virtual void ve8();
    virtual void vec();
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfc();
    virtual void v100();
    virtual void v104();
    virtual void v108();
    virtual void v10c();
    virtual void v110();
    virtual void v114();
    virtual void v118();
    virtual void v11c();
    virtual void v120();
    virtual void v124();
    virtual void v128();
    virtual void v12c();
    virtual void v130();
    virtual void v134();
    virtual void v138();
    virtual void v13c();
    virtual void v140();
    virtual void v144();
    virtual void v148();
    virtual void v14c();
    virtual void v150();
    virtual void v154();
    virtual void v158();
    virtual void v15c();
    virtual void v160();
    virtual void v164();
    virtual void v168();
    virtual void v16c();
    virtual void v170();
    virtual void v174();
    virtual void v178();
    virtual void v17c();
    virtual void v180();
    virtual void v184();
    virtual RenderItem *GetItem(uint32_t id);

    int32_t sub_005a1110(uint32_t id, Vector3 v1, Vector4 v2);
};

int32_t RendererD3D9::sub_005a1110(uint32_t id, Vector3 v1, Vector4 v2) {
    RenderItem *item = GetItem(id);
    if (!item) {
        return 0;
    }
    item->v1 = v1;
    item->v2 = v2;
    item->active = 1;
    return 1;
}
