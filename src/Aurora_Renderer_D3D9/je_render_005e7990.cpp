// Function: je_render_005e7990
// Address:  0x005e7990 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:17:33.052Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7990
/*
 * Notes:
 * CAurPart::AttachToParent(CAurPart* pParent, int bKeepWorldPos) (Aurora_Renderer_D3D9.cpp, __thiscall, 25 bytes) is a convenience wrapper around `CAurPart::SetParent(CAurPart*, int, int)` that reparents a scene-graph part with the update flag fixed to `1` and unconditionally returns `1`.
 * 
 * Parameters & Downstream Behavior:
 * - `this` (`CAurPart*`, passed in `ecx`): child scene-graph part whose current parent pointer resides at `+0x68`.
 * - `pParent` (`CAurPart*`, `[esp+0x4]`): new parent part (or NULL to detach).
 * - `bKeepWorldPos` (`int`, `[esp+0x8]`): flag forwarded as the third argument to `SetParent`.
 * - Callee `CAurPart::SetParent` (at 0x005a09c0): if `pParent != m_pParent`, detaches `this` from its previous parent via virtual call `+0x114` and attaches to `pParent`.
 * - Returns (`int`, in `eax`): always `1`.
 * 
 * Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, the compiler loads `bKeepWorldPos` into `eax` and `pParent` into `edx`, pushes `(bKeepWorldPos, 1, pParent)`, calls `SetParent` with `ecx` unchanged, sets `eax = 1`, and returns via `ret 0x8`.
 */

class CAurPart {
public:
    void SetParent(CAurPart* pParent, int bUpdate, int bKeepWorldPos);
    int AttachToParent(CAurPart* pParent, int bKeepWorldPos);
};

int CAurPart::AttachToParent(CAurPart* pParent, int bKeepWorldPos) {
    SetParent(pParent, 1, bKeepWorldPos);
    return 1;
}
