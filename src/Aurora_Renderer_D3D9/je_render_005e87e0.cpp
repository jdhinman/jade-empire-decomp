// Function: je_render_005e87e0
// Address:  0x005e87e0 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:41:06.434Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e87e0
/*
 * Notes:
 * CAurSceneRenderer::RenderVisibleLights submits every currently visible scene light to the renderer's light manager and invokes each light node's post-render callback.
 * 
 * Parameters: None (implicit this in ECX).
 * 
 * Key globals and fields: g_aVisibleLights (CAurLightNode** m_pElements and int m_nCount), g_nActiveLightCount (mirrors the visible light count for renderer diagnostics/passes), g_fDefaultLightParam (float constant 0.1f loaded as a raw DWORD parameter), and CAurSceneRenderer::m_pLightManager (+0x440, vtable +0x18 SubmitLight). Each CAurLightNode holds its position vector at +0x78, float m_fRadius at +0x1E8, and PostRenderLight at vtable +0x1C4.
 * 
 * Algorithm: Copies g_aVisibleLights.m_nCount into g_nActiveLightCount. For i from 0 to g_aVisibleLights.m_nCount - 1, fetches pLight = g_aVisibleLights.m_pElements[i], calls m_pLightManager->SubmitLight(pLight->m_vPos, pLight->m_fRadius, g_fDefaultLightParam, 3, 0, 0), then reloads g_aVisibleLights.m_pElements[i] and invokes its PostRenderLight() virtual method.
 * 
 * Compiler codegen details: MSVC 7.1 shrink-wraps push/pop ebx inside the count > 0 guard and transfers both float arguments as raw 32-bit integer loads through ebx without touching the x87 FPU.
 */

class CLightManager {
public:
    virtual void V00(); virtual void V04(); virtual void V08();
    virtual void V0C(); virtual void V10(); virtual void V14();
    virtual void SubmitLight(void* pPos, float fRadius, float fDefaultParam, int nMode, int nArg5, int nArg6);
};

class CAurLightNode {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0(); virtual void VC4(); virtual void VC8(); virtual void VCC();
    virtual void VD0(); virtual void VD4(); virtual void VD8(); virtual void VDC();
    virtual void VE0(); virtual void VE4(); virtual void VE8(); virtual void VEC();
    virtual void VF0(); virtual void VF4(); virtual void VF8(); virtual void VFC();
    virtual void V100(); virtual void V104(); virtual void V108(); virtual void V10C();
    virtual void V110(); virtual void V114(); virtual void V118(); virtual void V11C();
    virtual void V120(); virtual void V124(); virtual void V128(); virtual void V12C();
    virtual void V130(); virtual void V134(); virtual void V138(); virtual void V13C();
    virtual void V140(); virtual void V144(); virtual void V148(); virtual void V14C();
    virtual void V150(); virtual void V154(); virtual void V158(); virtual void V15C();
    virtual void V160(); virtual void V164(); virtual void V168(); virtual void V16C();
    virtual void V170(); virtual void V174(); virtual void V178(); virtual void V17C();
    virtual void V180(); virtual void V184(); virtual void V188(); virtual void V18C();
    virtual void V190(); virtual void V194(); virtual void V198(); virtual void V19C();
    virtual void V1A0(); virtual void V1A4(); virtual void V1A8(); virtual void V1AC();
    virtual void V1B0(); virtual void V1B4(); virtual void V1B8(); virtual void V1BC();
    virtual void V1C0();
    virtual void PostRenderLight();

    int m_nPad4[29];
    float m_vPos[3];
    int m_nPad84[89];
    float m_fRadius;
};

struct CLightArray {
    CAurLightNode** m_pElements;
    int m_nCount;
};

extern CLightArray g_aVisibleLights;
extern int g_nActiveLightCount;
extern float g_fDefaultLightParam;

class CAurSceneRenderer {
public:
    int m_nPad0[272];
    CLightManager* m_pLightManager;

    void RenderVisibleLights();
};

void CAurSceneRenderer::RenderVisibleLights() {
    g_nActiveLightCount = g_aVisibleLights.m_nCount;
    for (int i = 0; i < g_aVisibleLights.m_nCount; ++i) {
        CAurLightNode* pLight = g_aVisibleLights.m_pElements[i];
        m_pLightManager->SubmitLight(pLight->m_vPos, pLight->m_fRadius, g_fDefaultLightParam, 3, 0, 0);
        g_aVisibleLights.m_pElements[i]->PostRenderLight();
    }
}
