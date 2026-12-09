// Function: je_render_005eb7f0
// Address:  0x005eb7f0 (181 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:41:59.818Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb7f0
/*
 * Notes:
 * CSceneArea::AttachRenderNode attaches a render node to one of the scene area's render buckets, registers geometry with the scene renderer when present, and tracks dynamic nodes or propagates area scene flags to static nodes.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CSceneArea`, containing:
 *   - `CRenderNodeList<CRenderNode*> m_aDynamicNodes` at `+0x3c` (`T* m_pData`, `int m_nCount`, `int m_nCapacity`)
 *   - `CRenderNodeList<CRenderNode*> m_aRenderBuckets[4]` starting at `+0x408` (12-byte stride: `0x102 * 4 = 0x408`)
 *   - `CSceneRenderer* m_pRenderer` at `+0x448` (virtual `RegisterGeometryNode(CRenderNode*)` at vtable `+0xc`, slot 3)
 *   - `int m_nSceneFlags` at `+0x4b4`.
 * - `CRenderNode` stores `void* m_pRenderGeometry` at `+0x44`, virtual `SetSceneFlags(int, int)` at vtable `+0x1d8` (slot 118), and virtual `IsDynamicNode()` at vtable `+0x214` (slot 133).
 * - Stack arguments (`__thiscall`, `ret 0xc`): `CRenderNode* pNode`, `int nBucketIndex`, `int nFlags`.
 * 
 * Algorithm & Side Effects:
 * - If `pNode->m_pRenderGeometry != 0`, invokes `m_pRenderer->RegisterGeometryNode(pNode)`.
 * - Appends `pNode` to `m_aRenderBuckets[nBucketIndex]` via `PushBack`, growing capacity via `Reserve(m_nCapacity ? m_nCapacity * 2 : 8)` when full.
 * - Calls `pNode->IsDynamicNode()`: if true, appends `pNode` to `m_aDynamicNodes`; otherwise, if `(nFlags & 1) != 0`, propagates area flags via `pNode->SetSceneFlags(m_nSceneFlags, 1)`.
 * 
 * Compiler Codegen:
 * - Inline `CRenderNodeList::PushBack` reproduces both `test eax, eax / add eax, eax / mov eax, 8` growth paths and bucket indexing `lea ecx, [eax+eax*2+0x102]` (`66/66`).
 */

#include "je_common.h"

class CRenderNode {
public:
    virtual ~CRenderNode();
    virtual void OnInitialize();
    virtual void OnShutdown();
    virtual void OnReset();
    virtual void OnUpdate();
    virtual void OnPreRender();
    virtual void OnRender();
    virtual void OnPostRender();
    virtual void OnAttach();
    virtual void OnDetach();
    virtual void OnShow();
    virtual void OnHide();
    virtual void OnEnable();
    virtual void OnDisable();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual void OnSerialize();
    virtual void OnDeserialize();
    virtual void OnClone();
    virtual void OnMerge();
    virtual void SetPosition();
    virtual void GetPosition();
    virtual void SetOrientation();
    virtual void GetOrientation();
    virtual void SetScale();
    virtual void GetScale();
    virtual void SetTransform();
    virtual void GetTransform();
    virtual void GetWorldTransform();
    virtual void GetLocalTransform();
    virtual void InvalidateTransform();
    virtual void UpdateTransform();
    virtual void SetParent();
    virtual void GetParent();
    virtual void AddChild();
    virtual void RemoveChild();
    virtual void GetChildCount();
    virtual void GetChild();
    virtual void FindChild();
    virtual void SetName();
    virtual void GetName();
    virtual void SetTag();
    virtual void GetTag();
    virtual void SetBounds();
    virtual void GetBounds();
    virtual void GetWorldBounds();
    virtual void UpdateBounds();
    virtual void InvalidateBounds();
    virtual void SetBoundingSphere();
    virtual void GetBoundingSphere();
    virtual void TestVisibility();
    virtual void TestFrustum();
    virtual void TestPortal();
    virtual void TestOcclusion();
    virtual void SetLodLevel();
    virtual void GetLodLevel();
    virtual void ComputeLodDistance();
    virtual void SetMaterial();
    virtual void GetMaterial();
    virtual void SetShader();
    virtual void GetShader();
    virtual void SetTexture();
    virtual void GetTexture();
    virtual void SetTintColor();
    virtual void GetTintColor();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void SetEmissive();
    virtual void GetEmissive();
    virtual void SetSpecular();
    virtual void GetSpecular();
    virtual void SetShadowCast();
    virtual void GetShadowCast();
    virtual void SetShadowReceive();
    virtual void GetShadowReceive();
    virtual void SetLightMask();
    virtual void GetLightMask();
    virtual void AddLight();
    virtual void RemoveLight();
    virtual void ClearLights();
    virtual void UpdateLighting();
    virtual void SetAnimation();
    virtual void GetAnimation();
    virtual void PlayAnimation();
    virtual void StopAnimation();
    virtual void PauseAnimation();
    virtual void AdvanceAnimation();
    virtual void EvaluateAnimation();
    virtual void SetSkinMatrix();
    virtual void GetSkinMatrix();
    virtual void UpdateSkinning();
    virtual void SetMeshData();
    virtual void GetMeshData();
    virtual void BuildVertexBuffer();
    virtual void BuildIndexBuffer();
    virtual void LockBuffers();
    virtual void UnlockBuffers();
    virtual void ReleaseBuffers();
    virtual void RestoreBuffers();
    virtual void OnDeviceLost();
    virtual void OnDeviceReset();
    virtual void SetSortKey();
    virtual void GetSortKey();
    virtual void SetRenderPass();
    virtual void GetRenderPass();
    virtual void SetRenderLayer();
    virtual void GetRenderLayer();
    virtual void SetClipPlane();
    virtual void GetClipPlane();
    virtual void SetFogState();
    virtual void GetFogState();
    virtual void SetBlendMode();
    virtual void GetBlendMode();
    virtual void SetDepthWrite();
    virtual void GetDepthWrite();
    virtual void SetCullMode();
    virtual void GetCullMode();
    virtual void SetWireframe();
    virtual void SetSceneFlags(int nFlags, int bRecursive);
    virtual void GetSceneFlags();
    virtual void ClearSceneFlags();
    virtual void SetAreaIndex();
    virtual void GetAreaIndex();
    virtual void SetRoomIndex();
    virtual void GetRoomIndex();
    virtual void SetVisibilityMask();
    virtual void GetVisibilityMask();
    virtual void SetCollisionMask();
    virtual void GetCollisionMask();
    virtual void SetPhysicsBody();
    virtual void GetPhysicsBody();
    virtual void SyncPhysics();
    virtual void SetStaticHint();
    virtual int IsDynamicNode();

    unsigned char m_pad[0x40];
    void* m_pRenderGeometry;
};

class CSceneRenderer {
public:
    virtual ~CSceneRenderer();
    virtual void OnInit();
    virtual void OnShutdown();
    virtual void RegisterGeometryNode(CRenderNode* pNode);
};

template <class T>
class CRenderNodeList {
public:
    T* m_pData;
    int m_nCount;
    int m_nCapacity;

    void Reserve(int nNewCapacity);

    void PushBack(T elem) {
        if (m_nCount == m_nCapacity) {
            Reserve(m_nCapacity != 0 ? m_nCapacity * 2 : 8);
        }
        m_pData[m_nCount++] = elem;
    }
};

class CSceneArea {
public:
    void AttachRenderNode(CRenderNode* pNode, int nBucketIndex, int nFlags);

    unsigned char m_padA[0x3c];
    CRenderNodeList<CRenderNode*> m_aDynamicNodes;
    unsigned char m_padB[0x3c0];
    CRenderNodeList<CRenderNode*> m_aRenderBuckets[4];
    unsigned char m_padC[0x10];
    CSceneRenderer* m_pRenderer;
    unsigned char m_padD[0x68];
    int m_nSceneFlags;
};

void CSceneArea::AttachRenderNode(CRenderNode* pNode, int nBucketIndex, int nFlags) {
    if (pNode->m_pRenderGeometry != 0) {
        m_pRenderer->RegisterGeometryNode(pNode);
    }

    m_aRenderBuckets[nBucketIndex].PushBack(pNode);

    if (pNode->IsDynamicNode()) {
        m_aDynamicNodes.PushBack(pNode);
    } else if (nFlags & 1) {
        pNode->SetSceneFlags(m_nSceneFlags, 1);
    }
}
