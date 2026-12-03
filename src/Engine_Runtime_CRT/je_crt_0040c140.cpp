// Function: je_crt_0040c140
// Address:  0x0040c140 (619 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:19:20.167Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040c140
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall method sub_0040c140 (VA 0x0040C140, 619 bytes, 0 stack args, /EHsc SEH frame with 0x8 local bytes) on the render/scene controller object (this in ECX). First checks three early-out guards: this->IsReady() (je_render_00597c60), a global DWORD render flag, and this+0x48 (m_bActive); if any is zero it returns immediately before pushing EBX/EBP/ESI. Otherwise it queries SceneState via this+0xA0 (m_pObjectMgr)->je_game_00424700: when SceneState+0x1180 is non-zero and SceneState+0x117C->(+0x28)->(+0x50) is zero, it invokes je_crt_004ed2b0 on SceneState+0x117C and clears SceneState+0x1180. Next it fetches the current area via m_pObjectMgr->je_game_004246d0, obtains the area ID from the subobject at +0x08 (je_crt_0040aad0), and iterates two entity lists via m_pObjectMgr->GetEntityByType(areaId, type, idx). For type 2 entities whose flag at +0x588 is set and whose appearance (vtable +0xCC) contains layer 0xFF (vtable +0x0C), it temporarily hides layer 0xFF and optional layer 0xFE via vtable +0x40(0), resets the visual component (vtable +0x84 -> je_crt_004e43e0) if present, and restores visibility via vtable +0x40(1). For type 9 entities, it resets any non-null visual component via vtable +0x84 -> je_crt_004e43e0. Finally, a scoped 4-byte polymorphic local object (inline ctor and empty virtual dtor driving the fs:0 EH state 0 -> -1 transitions at [esp+0x10]) invokes je_crt_00519880 before this+0xAC->je_crt_00434430 completes post-processing. Using inline getters AreaObject::GetHandle() and SubSystem::GetConfig()/SubConfig::GetState() reproduces both the lea ecx,[eax+0x8] addressing and the exact MSVC .NET 2003 eax/edx register allocation across all 192 instructions.
 */

#include "je_common.h"

struct VisualObject {
    void ResetVisual();
};

struct RenderLayer {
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
    virtual void SetVisible(int32_t visible);
};

struct RenderAppearance {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual RenderLayer *GetLayer(int32_t layerId);
};

struct GameEntity {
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
    virtual VisualObject *GetVisual();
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
    virtual RenderAppearance *GetAppearance();

    uint8_t m_pad04[0x584];
    uint32_t m_bVisibleFlag;
};

struct SubConfig {
    uint8_t m_pad00[0x50];
    uint32_t m_nState;
    uint32_t GetState() const { return m_nState; }
};

struct SubSystem {
    uint8_t m_pad00[0x28];
    SubConfig *m_pConfig;

    SubConfig *GetConfig() const { return m_pConfig; }
    void ResetState();
};

struct SceneState {
    uint8_t m_pad00[0x117c];
    SubSystem *m_pSubSystem;
    uint32_t m_bDirtyFlag;
};

struct AreaHandle {
    uint32_t m_nId;
    uint32_t GetAreaId();
};

struct AreaObject {
    uint32_t m_pad00;
    uint32_t m_pad04;
    AreaHandle m_handle;

    AreaHandle *GetHandle() { return &m_handle; }
};

struct ObjectManager {
    SceneState *GetSceneState();
    AreaObject *GetCurrentArea();
    GameEntity *GetEntityByType(uint32_t areaId, int32_t typeId, int32_t index);
};

struct PostProcessor {
    void Finalize();
};

struct ScopedRenderFlush {
    ScopedRenderFlush() {}
    virtual ~ScopedRenderFlush() {}
    void Execute();
};

extern uint32_t g_nRenderFlag;

struct RenderController {
    uint8_t m_pad00[0x48];
    uint32_t m_bActive;
    uint8_t m_pad4C[0x54];
    ObjectManager *m_pObjectMgr;
    uint8_t m_padA4[0x08];
    PostProcessor *m_pPostProcessor;

    bool IsReady();
    void sub_0040c140();
};

void RenderController::sub_0040c140() {
    if (IsReady() && g_nRenderFlag && m_bActive) {
        SceneState *pScene = m_pObjectMgr->GetSceneState();
        if (pScene->m_bDirtyFlag && !pScene->m_pSubSystem->GetConfig()->GetState()) {
            pScene->m_pSubSystem->ResetState();
            pScene->m_bDirtyFlag = 0;
        }

        ObjectManager *pMgr = m_pObjectMgr;
        uint32_t nAreaId = pMgr->GetCurrentArea()->GetHandle()->GetAreaId();

        int32_t i = 0;
        GameEntity *pEnt = pMgr->GetEntityByType(nAreaId, 2, i);
        while (pEnt) {
            if (pEnt->m_bVisibleFlag) {
                if (pEnt->GetAppearance() && pEnt->GetAppearance()->GetLayer(0xff)) {
                    pEnt->GetAppearance()->GetLayer(0xff)->SetVisible(0);
                    if (pEnt->GetAppearance()->GetLayer(0xfe)) {
                        pEnt->GetAppearance()->GetLayer(0xfe)->SetVisible(0);
                    }
                    if (pEnt->GetVisual()) {
                        pEnt->GetVisual()->ResetVisual();
                    }
                    pEnt->GetAppearance()->GetLayer(0xff)->SetVisible(1);
                    if (pEnt->GetAppearance()->GetLayer(0xfe)) {
                        pEnt->GetAppearance()->GetLayer(0xfe)->SetVisible(1);
                    }
                }
            }
            ++i;
            pEnt = pMgr->GetEntityByType(nAreaId, 2, i);
        }

        i = 0;
        pEnt = pMgr->GetEntityByType(nAreaId, 9, i);
        while (pEnt) {
            if (pEnt->GetVisual()) {
                pEnt->GetVisual()->ResetVisual();
            }
            ++i;
            pEnt = pMgr->GetEntityByType(nAreaId, 9, i);
        }

        {
            ScopedRenderFlush flusher;
            flusher.Execute();
        }
        m_pPostProcessor->Finalize();
    }
}
