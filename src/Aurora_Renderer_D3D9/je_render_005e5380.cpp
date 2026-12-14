// Function: je_render_005e5380
// Address:  0x005e5380 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:07:54.271Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e5380
/*
 * Notes:
 * `qsort` comparator (`CompareRenderables`) sorting Aurora `CRenderable*` pointers for rendering: opaque objects sort before translucent objects, opaque objects sort front-to-back (ascending sort depth), and translucent objects sort back-to-front (descending sort depth).
 * 
 * Parameters & Key Virtuals:
 * - `pElemA`, `pElemB` (`const void*`): Pointers to `CRenderable*` elements in the render queue array.
 * - `CRenderable::IsTranslucent()` (vtable `+0x1c`, slot 7): Returns `bool` indicating translucent vs opaque pass.
 * - `CRenderable::GetSortDepth()` (vtable `+0x20`, slot 8): Returns `float` camera distance / sort key.
 * 
 * Algorithm & Side Effects:
 * 1. Queries `bTransA = pA->IsTranslucent()` and `bTransB = pB->IsTranslucent()`.
 * 2. If `bTransA && !bTransB`, returns `1` (opaque sorts before translucent).
 * 3. If `!bTransA && bTransB`, returns `-1`.
 * 4. If both are opaque (`!bTransA`), returns `1` when `pA->GetSortDepth() > pB->GetSortDepth()`, else `-1` (front-to-back).
 * 5. If both are translucent (`bTransA`), returns `-1` when `pA->GetSortDepth() > pB->GetSortDepth()`, else `1` (back-to-front).
 */

struct CRenderable {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual bool IsTranslucent();
    virtual float GetSortDepth();
};

int __cdecl CompareRenderables(const void* pElemA, const void* pElemB) {
    CRenderable* pA = *(CRenderable**)pElemA;
    CRenderable* pB = *(CRenderable**)pElemB;

    bool bTransA = pA->IsTranslucent();
    bool bTransB = pB->IsTranslucent();

    if (bTransA && !bTransB) {
        return 1;
    }
    if (!bTransA && bTransB) {
        return -1;
    }
    if (bTransA && bTransB) {
        if (pA->GetSortDepth() > pB->GetSortDepth()) {
            return -1;
        }
        return 1;
    }
    if (pA->GetSortDepth() > pB->GetSortDepth()) {
        return 1;
    }
    return -1;
}
