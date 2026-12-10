// Function: je_render_005f4910
// Address:  0x005f4910 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:40:46.874Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f4910
/*
 * Notes:
 * Subsystem: Aurora D3D9 mesh material management (Aurora_Renderer_D3D9 / CAurMeshRenderer).
 * Role: CAurMeshRenderer::ReplaceMaterial(const char* sMatName) swaps the renderer's active material handle to a newly acquired material by name while preserving the previous material's enabled and visibility states.
 * Parameters and struct layout:
 * - this (ecx): CAurMeshRenderer with m_pMaterial (+0x3C) pointing to CAurMaterial.
 * - sMatName ([esp+0x04]): NUL-terminated material resource name passed to AcquireMaterialHandle.
 * - CAurMaterial vtable: SetEnabled(bool) at +0x08, IsEnabled() at +0x24, IsLocked() at +0x34, IsVisible() at +0x48, SetVisible(bool) at +0x4C.
 * Algorithm and side effects:
 * If m_pMaterial is null or m_pMaterial->IsLocked() returns true, returns immediately without modifying state. Otherwise caches bWasEnabled = m_pMaterial->IsEnabled() on the stack and bWasHidden = !m_pMaterial->IsVisible() in bl, releases the old material via ReleaseMaterialHandle(m_pMaterial), acquires the replacement via AcquireMaterialHandle(sMatName), stores it into m_pMaterial, restores SetVisible(false) when bWasHidden is true, and tail-calls SetEnabled(true) when bWasEnabled is true.
 * Modding hooks and codegen details:
 * Texture/shader swap mods can hook material replacements here or toggle IsLocked() (+0x34) to protect custom materials. MSVC 7.1 allocates a 4-byte stack slot for bWasEnabled, computes `!IsVisible()` with `sete bl`, and tail-jumps into SetEnabled(true) at vtable +0x08.
 */

#include "je_common.h"

class CAurMaterial {
public:
    virtual void v00();
    virtual void v04();
    virtual void SetEnabled(bool bEnable);
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual bool IsEnabled();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual bool IsLocked();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual bool IsVisible();
    virtual void SetVisible(bool bVisible);
};

extern "C" void __cdecl ReleaseMaterialHandle(CAurMaterial* pMat);
extern "C" CAurMaterial* __cdecl AcquireMaterialHandle(const char* sMatName);

class CAurMeshRenderer {
public:
    unsigned char m_pad00[0x3c];
    CAurMaterial* m_pMaterial;

    void ReplaceMaterial(const char* sMatName);
};

void CAurMeshRenderer::ReplaceMaterial(const char* sMatName) {
    if (m_pMaterial == 0 || m_pMaterial->IsLocked()) {
        return;
    }
    bool bWasEnabled = m_pMaterial->IsEnabled();
    bool bWasHidden = !m_pMaterial->IsVisible();
    ReleaseMaterialHandle(m_pMaterial);
    m_pMaterial = AcquireMaterialHandle(sMatName);
    if (bWasHidden) {
        m_pMaterial->SetVisible(false);
    }
    if (bWasEnabled) {
        m_pMaterial->SetEnabled(true);
    }
}
