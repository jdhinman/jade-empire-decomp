// Function: je_crt_005132f0
// Address:  0x005132f0 (266 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:04:08.770Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005132f0
/*
 * Notes:
 * CGuiModelViewport::SetupModel (VA 0x005132f0, 266 bytes) initializes or refreshes a 3D GUI portrait/model viewport control (__thiscall) by either binding the renderer's active target texture or attaching the target game object's visual root model to the viewport scene.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, preserved in `esi`): `CGuiModelViewport*`:
 *   - `+0x0c`: `Vector3 m_vCameraOffset` (camera framing offset passed to `ConfigureCamera`)
 *   - `+0x3c`: `uint32_t m_nObjectId` (Aurora game object ID whose 3D model should be displayed)
 *   - `+0x4c`: `void* m_pCamera` (viewport camera configured against the model)
 *   - `+0x50`: `CPortraitScene* m_pScene` (offscreen scene graph receiving the model and its render attribute)
 *   - `+0x5c`: `int32_t m_bInitialized` (set to 1 once configured; short-circuits redundant calls when `bForceRefresh == 0`)
 *   - `+0x88`: `int32_t m_bNeedsRedraw` (dirty flag set to 1 before calling `RefreshViewport`)
 *   - `+0x130`: `CPortraitTexture* m_pTexture` (texture bound to `pRenderer->m_pRenderTarget` at `+0x1c8` in static-texture mode)
 *   - `+0x134`: `int32_t m_bUseStaticTexture` (switches between live render-target texture mode and live 3D object model mode)
 * - `bForceRefresh` (`[esp+0x4]`): if zero and `m_bInitialized` is non-zero, returns 1 immediately.
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns 1 when `!bForceRefresh && m_bInitialized`.
 * 2. In static-texture mode (`m_bUseStaticTexture != 0`), if `m_pTexture` is valid, queries `g_pAppManager->m_pClientExoApp->GetSceneRenderer()` (0x004246d0) and calls `m_pTexture->BindRenderTarget(pRenderer->m_pRenderTarget)` (vtable `+0x08`).
 * 3. Otherwise copies `m_nObjectId` to a local and resolves `CGameObjectVisual*` via `GetClientExoApp()->GetGameObject(&nObjectId)` (0x00461950), retrieves `GetVisualRoot()` (vtable `+0xcc`) and child node `0xff` (vtable `+0x0c`), configures `m_pCamera` (0x00512d70), transfers `pModel->GetRenderAttribute(3)` (vtable `+0x180`) to `m_pScene->SetRenderAttribute` (vtable `+0x8c`), and attaches `pModel` under `"root"` via `m_pScene->AttachModelNode` (vtable `+0x90`).
 * 4. Sets `m_bInitialized = 1`, `m_bNeedsRedraw = 1`, calls `RefreshViewport()` (0x00513000), and returns 1.
 * 
 * Compiler Codegen Notes:
 * - Calling `g_pAppManager->GetClientExoApp()` via an inline getter shifts the MSVC 7.1 scratch-register phase so `g_pAppManager` loads into `edx` and `&nObjectId` into `eax`, matching all 86 instructions with `nObjectId` overlaid onto the dead `bForceRefresh` parameter slot `[esp+0xc]`.
 */

#include "je_common.h"

struct CVisualNode {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CVisualNode* GetChildNode(int32_t nIndex);
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual void VFunc11C();
    virtual void VFunc120();
    virtual void VFunc124();
    virtual void VFunc128();
    virtual void VFunc12C();
    virtual void VFunc130();
    virtual void VFunc134();
    virtual void VFunc138();
    virtual void VFunc13C();
    virtual void VFunc140();
    virtual void VFunc144();
    virtual void VFunc148();
    virtual void VFunc14C();
    virtual void VFunc150();
    virtual void VFunc154();
    virtual void VFunc158();
    virtual void VFunc15C();
    virtual void VFunc160();
    virtual void VFunc164();
    virtual void VFunc168();
    virtual void VFunc16C();
    virtual void VFunc170();
    virtual void VFunc174();
    virtual void VFunc178();
    virtual void VFunc17C();
    virtual void* GetRenderAttribute(int32_t nSlot);
};

struct CGameObjectVisual {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual CVisualNode* GetVisualRoot();
};

struct CPortraitTexture {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void BindRenderTarget(void* pTarget);
};

struct CPortraitScene {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void SetRenderAttribute(void* pAttr);
    virtual void AttachModelNode(CVisualNode* pNode, const char* szRootName, int32_t nArg3, int32_t nArg4);
};

struct CSceneRenderer {
    uint8_t m_pad00[0x1c8];
    void* m_pRenderTarget;
};

struct CClientExoApp {
    CSceneRenderer* GetSceneRenderer();
    CGameObjectVisual* GetGameObject(uint32_t* pObjectId);
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CClientExoApp* m_pClientExoApp;
    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

struct CGuiModelViewport {
    uint8_t m_pad00[0x0c];
    Vector3 m_vCameraOffset;
    uint8_t m_pad18[0x24];
    uint32_t m_nObjectId;
    uint8_t m_pad40[0x0c];
    void* m_pCamera;
    CPortraitScene* m_pScene;
    uint8_t m_pad54[0x08];
    int32_t m_bInitialized;
    uint8_t m_pad60[0x28];
    int32_t m_bNeedsRedraw;
    uint8_t m_pad8c[0xa4];
    CPortraitTexture* m_pTexture;
    int32_t m_bUseStaticTexture;

    void ConfigureCamera(void* pCamera, CVisualNode* pModel, Vector3* pOffset);
    void RefreshViewport();
    int32_t SetupModel(int32_t bForceRefresh);
};

int32_t CGuiModelViewport::SetupModel(int32_t bForceRefresh) {
    if (!bForceRefresh && m_bInitialized) {
        return 1;
    }

    if (m_bUseStaticTexture) {
        if (m_pTexture) {
            CSceneRenderer* pRenderer = g_pAppManager->m_pClientExoApp->GetSceneRenderer();
            m_pTexture->BindRenderTarget(pRenderer->m_pRenderTarget);
        }
    } else {
        uint32_t nObjectId = m_nObjectId;
        CGameObjectVisual* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(&nObjectId);
        if (pObject && pObject->GetVisualRoot()) {
            CVisualNode* pModel = pObject->GetVisualRoot()->GetChildNode(0xff);
            if (pModel) {
                if (m_pCamera) {
                    ConfigureCamera(m_pCamera, pModel, &m_vCameraOffset);
                }
                if (m_pScene) {
                    m_pScene->SetRenderAttribute(pModel->GetRenderAttribute(3));
                    m_pScene->AttachModelNode(pModel, "root", 0, 0);
                }
            }
        }
    }

    m_bInitialized = 1;
    m_bNeedsRedraw = 1;
    RefreshViewport();
    return 1;
}
