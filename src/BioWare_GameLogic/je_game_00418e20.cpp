// Function: je_game_00418e20
// Address:  0x00418e20 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:50:38.401Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00418e20
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method (VA 0x00418E20, 89 bytes, ret 0x4, called by je_game_0041c4f0) that computes a scaled float metric from a GameEntity's attached render sub-object or falls back to 0.45f. The method ignores its own this pointer (ecx) and takes one stack argument (GameEntity *entity at [esp+0x8] after pushing esi). It dispatches three virtual methods on entity: vtable +0x94 (slot 37), vtable +0x18 (slot 6, returning InnerObj *), and vtable +0x28 (slot 10). When vfn_94() is non-zero and either vfn_18() or vfn_28() is non-zero, it re-fetches vfn_18() and traverses InnerObj+0x37c -> Node37C+0x14 -> Node14+0x28 (RenderSubObj *). If the final RenderSubObj pointer is non-null, it invokes RenderSubObj::je_render_005e1570() (__thiscall in ecx) and multiplies the x87 ST(0) float result by single-precision 3.0f (fmul DWORD PTR). Any failed predicate or null RenderSubObj pointer branches to return 0.45f (fld DWORD PTR). Edge cases: short-circuit evaluation skips vfn_28() when vfn_18() is non-null, whereas if vfn_18() initially returns null and vfn_28() succeeds, vfn_18() is queried again and dereferenced at +0x37c.
 */

#include "je_common.h"

struct RenderSubObj {
    float je_render_005e1570();
};

struct Node14 {
    uint8_t pad00[0x28];
    RenderSubObj *m_pRenderSub;
};

struct Node37C {
    uint8_t pad00[0x14];
    Node14 *m_pNode14;
};

struct InnerObj {
    uint8_t pad00[0x37c];
    Node37C *m_pNode37c;
};

struct GameEntity {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual InnerObj *vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual int32_t vfn_28();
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
    virtual int32_t vfn_94();
};

struct GameManager {
    float sub_00418e20(GameEntity *entity);
};

float GameManager::sub_00418e20(GameEntity *entity) {
    if (entity->vfn_94() && (entity->vfn_18() || entity->vfn_28())) {
        RenderSubObj *sub = entity->vfn_18()->m_pNode37c->m_pNode14->m_pRenderSub;
        if (sub) {
            return sub->je_render_005e1570() * 3.0f;
        }
    }
    return 0.45f;
}
