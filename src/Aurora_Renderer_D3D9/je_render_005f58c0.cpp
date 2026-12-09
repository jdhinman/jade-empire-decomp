// Function: je_render_005f58c0
// Address:  0x005f58c0 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:08:55.675Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f58c0
/*
 * Notes:
 * RenderShadowPass (0x005f58c0, 183 B) executes a render pass with an override material in pass mode 3 using either the active camera orientation or an identity quaternion to construct the world transform matrix.
 * 
 * Parameters & Layout:
 * - __cdecl (2 stack args): pNode (CRenderNode*, vtable +0x1C returns bool IsRenderable()) and pOverrideMat (void*).
 * - Stack frame (0x50 bytes): QuatWXYZ qIdentity (16 bytes at [esp+0x00]) and Matrix4 matWorld (64 bytes at [esp+0x10]).
 * - Globals: g_pOverrideMaterial (0x0076f88c), g_nRenderPassMode (0x0075d3c8), g_pActiveCamera (0x0079e0e0, quaternion at +0x88), g_vCameraOrigin (0x0079e2a8).
 * 
 * Algorithm & Side Effects:
 * 1. Checks IsShadowPassEnabled() (0x0061d300) and pNode->IsRenderable() (vtable +0x1C); exits immediately if either is false.
 * 2. Installs g_pOverrideMaterial = pOverrideMat and g_nRenderPassMode = 3, then calls BeginShadowPass() (0x005c8f20).
 * 3. Builds a 4x4 transform matrix via BuildTransformMatrix (0x005c2970) from g_vCameraOrigin and either g_pActiveCamera->m_qOrientation (+0x88) when g_pActiveCamera is non-null, or an identity quaternion (w=1, x=y=z=0) otherwise.
 * 4. Submits the transform via SetWorldTransform (0x005c7920), flushes pass 3 via FlushRenderPass(3) (0x005c9ac0), and restores g_nRenderPassMode = 2 and g_pOverrideMaterial = nullptr.
 * 
 * Codegen Notes:
 * - Calling BuildTransformMatrix in both if/else branches triggers MSVC 7.1 tail-merging of the call via jmp, and initializing qIdentity fields in reverse z/y/x/w order matches all 43 instructions byte-for-byte.
 */

#include "je_common.h"

struct QuatWXYZ {
    float w, x, y, z;
};

class CCameraTransform {
public:
    uint8_t m_pad00[0x88];
    QuatWXYZ m_qOrientation; // +0x88
};

class CRenderNode {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual bool IsRenderable(); // +0x1C
};

extern void* g_pOverrideMaterial;
extern int g_nRenderPassMode;
extern CCameraTransform* g_pActiveCamera;
extern Vector3 g_vCameraOrigin;

extern int __cdecl IsShadowPassEnabled();
extern void __cdecl BeginShadowPass();
extern void __cdecl BuildTransformMatrix(Matrix4* pOutMat, const Vector3* pPos, const QuatWXYZ* pQuat);
extern void __cdecl SetWorldTransform(const Matrix4* pMat);
extern void __cdecl FlushRenderPass(int nPassMode);

void __cdecl RenderShadowPass(CRenderNode* pNode, void* pOverrideMat) {
    if (IsShadowPassEnabled() && pNode->IsRenderable()) {
        g_pOverrideMaterial = pOverrideMat;
        g_nRenderPassMode = 3;
        BeginShadowPass();

        Matrix4 matWorld;
        if (g_pActiveCamera != 0) {
            BuildTransformMatrix(&matWorld, &g_vCameraOrigin, &g_pActiveCamera->m_qOrientation);
        } else {
            QuatWXYZ qIdentity;
            qIdentity.z = 0.0f;
            qIdentity.y = 0.0f;
            qIdentity.x = 0.0f;
            qIdentity.w = 1.0f;
            BuildTransformMatrix(&matWorld, &g_vCameraOrigin, &qIdentity);
        }

        SetWorldTransform(&matWorld);
        FlushRenderPass(3);
        g_nRenderPassMode = 2;
        g_pOverrideMaterial = 0;
    }
}
