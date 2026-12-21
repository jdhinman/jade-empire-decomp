// Function: je_render_005a2c40
// Address:  0x005a2c40 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T01:31:37.428Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a2c40
/*
 * Notes:
 * RenderOwner::ClearItems is a reference-release sweep on an Aurora renderer object. Fields: this+0x2c is a dynamically allocated array of element pointers (RenderItem**), and this+0x30 is the element count. The method saves ESI and EDI, keeps this in EDI and a copy of the count in ESI, and only enters the loop when the count is non-zero. Each iteration reloads m_pItems from the object before indexing because the element release call may alias or mutate the owner; it loads element n-1 into ECX as the this pointer, decrements n, and calls the element method at 0x005ab830. After the loop drains to zero it decrements the global renderer reference counter at the ds:<addr> slot exactly once. If the count is zero the function returns immediately without touching the global, so it is safe to call repeatedly on an already-cleared owner. This is the classic clean-up-and-unregister idiom used when renderer resources are flushed or an owner is destroyed.
 */

#include "je_common.h"

struct RenderItem {
    void Notify();
};

extern int g_nRenderRefCount;

struct RenderOwner {
    char m_pad00[0x2c];
    RenderItem** m_pItems;
    int m_nItemCount;

    void ClearItems();
};

void RenderOwner::ClearItems() {
    int n = m_nItemCount;
    if (n != 0) {
        do {
            RenderItem* item = m_pItems[n - 1];
            n--;
            item->Notify();
        } while (n != 0);
        --g_nRenderRefCount;
    }
}
