// Function: je_render_005a3a10
// Address:  0x005a3a10 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:47:41.945Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a3a10
/*
 * Notes:
 * Tests a 3D ray segment against all child collision objects in a scene collision group (`CSceneCollisionGroup::IntersectChildrenRay`), optionally filtering to solid/collidable mesh nodes, and records the first hit object and intersection point.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CSceneCollisionGroup` with `CCollisionChild** m_pChildren` at `+0x170` and `int m_nNumChildren` at `+0x174`.
 * - `vStart`, `vEnd` (by-value `Vec3`, 12 bytes each): ray start and end coordinates.
 * - `pHitPos`: `Vec3*` receiving the intersection position from the child's virtual `IntersectRay` (vtable `+0xcc`).
 * - `bFilterCollidable`: `bool`; when true, checks `pChild->IsSolid()` (safe-casting `pChild->m_pNodeData` at `+0x04` using bitmask `(m_nTypeFlags & 0x2001) == 0x2001` and testing byte `m_bCollidable` at `+0x51`).
 * - `pResult`: `CRayHitResult*` receiving `m_pHitObject` at `+0x90` (from child's `GetObject()` at vtable `+0x04`) and `m_vHitPos` at `+0x60`.
 * 
 * Algorithm and edge cases:
 * - Iterates `i` from `0` while `!bHit && i < m_nNumChildren`, skipping null child entries.
 * - Stops after the first intersecting child and returns `bHit` in `al`.
 * 
 * Compiler codegen notes:
 * - Ordering `!bHit && i < m_nNumChildren` produces the top `cmp esi, [edi+0x174]; jge` and bottom `test bl, bl; je` loop structure without shrink-wrapping `ebp`.
 * - Encapsulating the masked cast and `m_bCollidable` check in `CCollisionChild::IsSolid()` shifts MSVC 7.1's scratch register phase so `edx` holds `m_pNodeData`, `eax` holds the branchless mask expression (`and/sub/neg/sbb/not/and`), and `ecx` is coalesced at `m_pChildren[i]->GetObject()`.
 */

struct Vec3 {
    float x;
    float y;
    float z;
};

struct CNodeData {
    unsigned int m_nTypeFlags;
    unsigned char m_pad04[0x4d];
    unsigned char m_bCollidable;
};

struct CCollisionChild {
    virtual void Destroy();
    virtual void* GetObject();
    virtual void Init();
    virtual void Shutdown();
    virtual void Reset();
    virtual void Update();
    virtual void Render();
    virtual void PreRender();
    virtual void PostRender();
    virtual void Bind();
    virtual void Unbind();
    virtual void Lock();
    virtual void Unlock();
    virtual void Load();
    virtual void Unload();
    virtual void Validate();
    virtual void Invalidate();
    virtual void Flush();
    virtual void Clear();
    virtual void Refresh();
    virtual void Prepare();
    virtual void Acquire();
    virtual void Release();
    virtual void Enable();
    virtual void Disable();
    virtual void Show();
    virtual void Hide();
    virtual void Activate();
    virtual void Deactivate();
    virtual void Attach();
    virtual void Detach();
    virtual void GetParent();
    virtual void SetParent();
    virtual void GetChildCount();
    virtual void GetChild();
    virtual void AddChild();
    virtual void RemoveChild();
    virtual void GetBounds();
    virtual void SetBounds();
    virtual void GetWorldBounds();
    virtual void GetLocalMatrix();
    virtual void SetLocalMatrix();
    virtual void GetWorldMatrix();
    virtual void UpdateTransform();
    virtual void MarkDirty();
    virtual void IsDirty();
    virtual void GetFlags();
    virtual void SetFlags();
    virtual void ClearFlags();
    virtual void TestFlags();
    virtual void GetLayer();
    virtual bool IntersectRay(Vec3* pStart, Vec3* pEnd, Vec3* pHitPos, int bExact);

    CNodeData* m_pNodeData;

    bool IsSolid() const {
        CNodeData* p = ((m_pNodeData->m_nTypeFlags & 0x2001) == 0x2001) ? m_pNodeData : 0;
        return p->m_bCollidable != 0;
    }
};

struct CRayHitResult {
    unsigned char m_pad00[0x60];
    Vec3 m_vHitPos;
    unsigned char m_pad6c[0x24];
    void* m_pHitObject;
};

class CSceneCollisionGroup {
public:
    unsigned char m_pad00[0x170];
    CCollisionChild** m_pChildren;
    int m_nNumChildren;

    bool IntersectChildrenRay(Vec3 vStart, Vec3 vEnd, Vec3* pHitPos, bool bFilterCollidable, CRayHitResult* pResult);
};

bool CSceneCollisionGroup::IntersectChildrenRay(
    Vec3 vStart,
    Vec3 vEnd,
    Vec3* pHitPos,
    bool bFilterCollidable,
    CRayHitResult* pResult
) {
    bool bHit = false;
    for (int i = 0; !bHit && i < m_nNumChildren; ++i) {
        CCollisionChild* pChild = m_pChildren[i];
        if (pChild) {
            if (!bFilterCollidable || pChild->IsSolid()) {
                if (pChild->IntersectRay(&vStart, &vEnd, pHitPos, 1)) {
                    pResult->m_pHitObject = m_pChildren[i]->GetObject();
                    pResult->m_vHitPos = *pHitPos;
                    bHit = true;
                }
            }
        }
    }
    return bHit;
}
