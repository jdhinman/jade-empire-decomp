// Function: je_render_005c80a0
// Address:  0x005c80a0 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:13.413Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c80a0
/*
 * Notes:
 * D3D9 cdecl helper that takes a buffer or resource handle. Handle -1 is a no-op and returns immediately, which lets callers pass an unbound slot without touching the device. Otherwise the function caches GetD3DManager() in a function-local static using the MSVC 7.1 guard bit and SEH rollback, then forwards the handle to the manager method at 0063e280. This sits next to Lock/Unlock vertex-buffer wrappers that cache the same singleton. Modders who recreate the D3D manager must also clear this function's guard bit or the wrapper keeps forwarding to the stale pointer. Passing -1 remains safe after shutdown because the manager is never loaded on that path.
 */

#include "je_common.h"
class CD3DManager80 {
public:
    void Method(int nId);
};
extern CD3DManager80* __cdecl GetD3DManager();
void __cdecl sub_005c80a0(int nId) {
    if (nId == -1) {
        return;
    }
    static CD3DManager80* s_pManager = GetD3DManager();
    s_pManager->Method(nId);
}
