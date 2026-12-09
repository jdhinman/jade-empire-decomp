// Function: je_render_0060ac20
// Address:  0x0060ac20 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:17:19.369Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060ac20
/*
 * Notes:
 * Filters a list of candidate render objects against a render pass context and reference timestamp, appending all passing objects to an output pointer array.
 * 
 * Subsystem & Role:
 * Part of the rendering visibility/culling pipeline (`CRenderVisibilityFilter::CollectActiveRenderObjects`). Prepares the destination `CExoArrayList`-style pointer array to hold up to the input list's count, resets its active element count to zero, and evaluates each candidate object's virtual pass-filter predicate.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CRenderVisibilityFilter*` with `SRenderSceneOwner* m_pOwner` at `+0x04` (which holds `void* m_pWorldState` at `+0x44`).
 * - `pOutList`: destination `CRenderPtrArray<CRenderObject*>*` (`+0x00` data, `+0x04` count, `+0x08` capacity).
 * - `pInList`: source `CRenderPtrArray<CRenderObject*>*`.
 * - `pPassContext`: opaque pass/frustum context forwarded as argument 1 to each object's virtual filter.
 * - `fReferenceTime`: reference timestamp subtracted from each object's `GetLastUpdateTime()`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `pWorldState = m_pOwner->m_pWorldState`.
 * 2. Ensures `pOutList` capacity is at least `pInList->m_nCount` by doubling from 8 (or current capacity) via `Allocate` (`0x59a2d0`), then sets `pOutList->m_nCount = 0`.
 * 3. Iterates `i` from `0` to `pInList->m_nCount - 1`: computes `pObj->GetLastUpdateTime() - fReferenceTime`, invokes virtual method at vtable `+0xd4` (`FilterForRenderPass`), and appends `pObj` to `pOutList` if it returns true.
 * 
 * Edge Cases & Invariants:
 * - Empty input lists (`m_nCount <= 0`) clear `pOutList->m_nCount` to 0 and return immediately without allocating.
 * 
 * Compiler Codegen:
 * MSVC 7.1 spills `pWorldState` into a single 4-byte frame slot (`push ecx`), inlines both `Reserve` and `Add` with geometric doubling starting at 8, and uses x87 `fsub` followed by `push ecx; fstp DWORD PTR [esp]` to pass the float elapsed time.
 */

class CRenderObject {
public:
    float GetLastUpdateTime();

    virtual void V00() = 0; virtual void V04() = 0; virtual void V08() = 0; virtual void V0C() = 0;
    virtual void V10() = 0; virtual void V14() = 0; virtual void V18() = 0; virtual void V1C() = 0;
    virtual void V20() = 0; virtual void V24() = 0; virtual void V28() = 0; virtual void V2C() = 0;
    virtual void V30() = 0; virtual void V34() = 0; virtual void V38() = 0; virtual void V3C() = 0;
    virtual void V40() = 0; virtual void V44() = 0; virtual void V48() = 0; virtual void V4C() = 0;
    virtual void V50() = 0; virtual void V54() = 0; virtual void V58() = 0; virtual void V5C() = 0;
    virtual void V60() = 0; virtual void V64() = 0; virtual void V68() = 0; virtual void V6C() = 0;
    virtual void V70() = 0; virtual void V74() = 0; virtual void V78() = 0; virtual void V7C() = 0;
    virtual void V80() = 0; virtual void V84() = 0; virtual void V88() = 0; virtual void V8C() = 0;
    virtual void V90() = 0; virtual void V94() = 0; virtual void V98() = 0; virtual void V9C() = 0;
    virtual void VA0() = 0; virtual void VA4() = 0; virtual void VA8() = 0; virtual void VAC() = 0;
    virtual void VB0() = 0; virtual void VB4() = 0; virtual void VB8() = 0; virtual void VBC() = 0;
    virtual void VC0() = 0; virtual void VC4() = 0; virtual void VC8() = 0; virtual void VCC() = 0;
    virtual void VD0() = 0;
    virtual bool FilterForRenderPass(void* pPassContext, void* pWorldState, float fElapsedTime) = 0;
};

template <typename T>
class CRenderPtrArray {
public:
    T* m_pElements;
    int m_nCount;
    int m_nCapacity;

    void Allocate(int nCapacity);

    void Reserve(int nNeeded) {
        if (nNeeded > m_nCapacity) {
            int nNewCap = (m_nCapacity != 0) ? (m_nCapacity * 2) : 8;
            while (nNewCap < nNeeded) {
                nNewCap *= 2;
            }
            Allocate(nNewCap);
        }
    }

    void Add(T elem) {
        if (m_nCount == m_nCapacity) {
            Allocate(m_nCapacity ? (m_nCapacity * 2) : 8);
        }
        m_pElements[m_nCount++] = elem;
    }
};

struct SRenderSceneOwner {
    unsigned char m_pad00[0x44];
    void* m_pWorldState;
};

class CRenderVisibilityFilter {
public:
    unsigned char m_pad00[0x4];
    SRenderSceneOwner* m_pOwner;

    void CollectActiveRenderObjects(
        CRenderPtrArray<CRenderObject*>* pOutList,
        CRenderPtrArray<CRenderObject*>* pInList,
        void* pPassContext,
        float fReferenceTime);
};

void CRenderVisibilityFilter::CollectActiveRenderObjects(
    CRenderPtrArray<CRenderObject*>* pOutList,
    CRenderPtrArray<CRenderObject*>* pInList,
    void* pPassContext,
    float fReferenceTime) {
    void* pWorldState = m_pOwner->m_pWorldState;
    pOutList->Reserve(pInList->m_nCount);
    pOutList->m_nCount = 0;

    for (int i = 0; i < pInList->m_nCount; ++i) {
        CRenderObject* pObj = pInList->m_pElements[i];
        if (pObj->FilterForRenderPass(pPassContext, pWorldState, pObj->GetLastUpdateTime() - fReferenceTime)) {
            pOutList->Add(pObj);
        }
    }
}
