// Function: je_render_00607b40
// Address:  0x00607b40 (159 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:46:38.288Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00607b40
/*
 * Notes:
 * Subsystem: Rendering / Camera Collision Solver (`CCameraCollider::SelectClosestNode`).
 * 
 * Role:
 * Selects and returns the `CSurfaceNode*` in a `CExoArrayList<CSurfaceNode*>` that has the minimum distance to a query point `pPoint`, evaluating each node's virtual `ComputeDistance(pPoint, pNode->GetScale())` method. Returns `NULL` if the list is empty.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX`, unused).
 * - `CExoArrayList<CSurfaceNode*>* pList` (`[esp+0x4]` saved in `EBX`):
 *   - `+0x00`: `CSurfaceNode** m_pElements` — contiguous pointer array.
 *   - `+0x04`: `int m_nNum` — active element count.
 * - `Vector3* pPoint` (`[esp+0x8]`): query 3D point passed to `ComputeDistance`.
 * - `CSurfaceNode`:
 *   - `GetScale()` (`0x5e15a0`): returns `float` scale factor on x87 `ST(0)`.
 *   - vtable `+0xdc` (slot 55): `float ComputeDistance(Vector3* pPoint, float fScale)`.
 * 
 * Algorithm & Side Effects:
 * 1. Returns `0` immediately if `pList->m_nNum == 0`.
 * 2. Evaluates element `0` as the initial best (`nBestIdx = 0`, `fBestDist = pFirst->ComputeDistance(pPoint, pFirst->GetScale())`).
 * 3. Iterates `i = 1 .. pList->m_nNum - 1`, computing `fDist` for each node and updating `(fBestDist, nBestIdx)` whenever `fDist < fBestDist`.
 * 4. Returns `pList->m_pElements[nBestIdx]`. Pure read-only query.
 * 
 * Edge Cases & Codegen:
 * - Handles 0-element and 1-element lists cleanly (skipping the `ebp`-saved loop when `m_nNum <= 1`).
 * - MSVC 7.1 `/O2` emits `fcom; fnstsw ax; test ah, 5; jp` for `fDist < fBestDist` and `fstp [esp]` to pass the `GetScale()` return value directly as the second stack argument.
 */

struct Vector3 {
    float x;
    float y;
    float z;
};

class CSurfaceNode {
public:
    virtual void Pad00(); virtual void Pad01(); virtual void Pad02(); virtual void Pad03();
    virtual void Pad04(); virtual void Pad05(); virtual void Pad06(); virtual void Pad07();
    virtual void Pad08(); virtual void Pad09(); virtual void Pad0a(); virtual void Pad0b();
    virtual void Pad0c(); virtual void Pad0d(); virtual void Pad0e(); virtual void Pad0f();
    virtual void Pad10(); virtual void Pad11(); virtual void Pad12(); virtual void Pad13();
    virtual void Pad14(); virtual void Pad15(); virtual void Pad16(); virtual void Pad17();
    virtual void Pad18(); virtual void Pad19(); virtual void Pad1a(); virtual void Pad1b();
    virtual void Pad1c(); virtual void Pad1d(); virtual void Pad1e(); virtual void Pad1f();
    virtual void Pad20(); virtual void Pad21(); virtual void Pad22(); virtual void Pad23();
    virtual void Pad24(); virtual void Pad25(); virtual void Pad26(); virtual void Pad27();
    virtual void Pad28(); virtual void Pad29(); virtual void Pad2a(); virtual void Pad2b();
    virtual void Pad2c(); virtual void Pad2d(); virtual void Pad2e(); virtual void Pad2f();
    virtual void Pad30(); virtual void Pad31(); virtual void Pad32(); virtual void Pad33();
    virtual void Pad34(); virtual void Pad35(); virtual void Pad36();
    virtual float ComputeDistance(Vector3* pPoint, float fScale);

    float GetScale();
};

template <typename T>
struct CExoArrayList {
    T* m_pElements;
    int m_nNum;
    int m_nAlloc;
};

class CCameraCollider {
public:
    CSurfaceNode* SelectClosestNode(CExoArrayList<CSurfaceNode*>* pList, Vector3* pPoint);
};

CSurfaceNode* CCameraCollider::SelectClosestNode(CExoArrayList<CSurfaceNode*>* pList, Vector3* pPoint) {
    if (pList->m_nNum == 0) {
        return 0;
    }

    int nBestIdx = 0;
    CSurfaceNode* pFirst = pList->m_pElements[0];
    float fBestDist = pFirst->ComputeDistance(pPoint, pFirst->GetScale());

    for (int i = 1; i < pList->m_nNum; ++i) {
        CSurfaceNode* pNode = pList->m_pElements[i];
        float fDist = pNode->ComputeDistance(pPoint, pNode->GetScale());
        if (fDist < fBestDist) {
            fBestDist = fDist;
            nBestIdx = i;
        }
    }

    return pList->m_pElements[nBestIdx];
}
