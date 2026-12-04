// Function: je_render_005efb10
// Address:  0x005efb10 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T19:07:36.431Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005efb10
/*
 * Notes:
 * Aurora Engine raycast/collision hit-result reset method (`CAABBHitInfo::Reset`) in `Aurora_Renderer_D3D9.cpp` (153 bytes, `__thiscall`). Resets all collision hit-state fields on the query result object before or after a ray/sweep intersection test: clears `m_bHit` (`+0x5c`), releases the tracked weak-reference pointer `m_pMeshNode` (`+0x7c`) by unregistering `&m_pMeshNode` from the target mesh node's intrusive reference list (`+0x04`, via `0x0042157e`) if non-null before zeroing `m_pMeshNode`, zeroes the three result vectors `m_vHitPos` (`+0x84`), `m_vNormal` (`+0x60`), and `m_vOther` (`+0x6c`), clears auxiliary hit fields at `+0x78`, `+0x90`, `+0x94`, `+0x98`, and resets `m_nFaceIndex` (`+0x80`) to `-1`.
 * 
 * Called by AABB collision traversers (`0x005a4040`, `0x005a4670`) and collision query managers (`0x005efbb0`, `0x00618420`, `0x00635390`). Modding note: never zero `m_pMeshNode` (`+0x7c`) directly with `memset`—always call `Reset()` so the mesh node's weak-ref list does not retain a dangling pointer to this `CAABBHitInfo` instance.
 */

struct CMeshRefList { void RemoveRef(void** ppRef); };
struct CMeshNode { int m_nHeader; CMeshRefList m_RefList; };
struct CWeakNodePtr {
    CMeshNode* m_pNode;
    void Clear() {
        if (m_pNode != 0) {
            void* pRef = (void*)this;
            m_pNode->m_RefList.RemoveRef(&pRef);
        }
        m_pNode = 0;
    }
};
struct CVector {
    float x, y, z;
    CVector() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
struct CAABBHitInfo {
    unsigned char m_pad00[0x5c];
    int m_bHit;
    CVector m_vNormal;
    CVector m_vOther;
    int m_nField78;
    CWeakNodePtr m_pMeshNode;
    int m_nFaceIndex;
    CVector m_vHitPos;
    int m_nField90;
    int m_nField94;
    int m_nField98;
    void Reset();
};

void CAABBHitInfo::Reset()
{
    CVector vZero;
    m_bHit = 0;
    m_pMeshNode.Clear();
    m_vHitPos = vZero;
    m_vNormal = vZero;
    m_vOther = vZero;
    m_nField78 = 0;
    m_nField90 = 0;
    m_nField94 = 0;
    m_nField98 = 0;
    m_nFaceIndex = -1;
}
